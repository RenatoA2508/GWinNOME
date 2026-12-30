#include "indexed_search.hpp"

#include <oledb.h>
#include <oledberr.h>
#include <msdasc.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wrl/client.h>

#include <array>
#include <cstddef>
#include <mutex>
#include <thread>
#include <utility>

namespace gwin::windows {
namespace {
using Microsoft::WRL::ComPtr;
using Clock = std::chrono::steady_clock;
using Status = IndexedSearch::Status;

std::wstring local_profile() {
    PWSTR raw{};
    const auto hr = SHGetKnownFolderPath(FOLDERID_Profile, KF_FLAG_DONT_VERIFY, nullptr, &raw);
    const std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> path(raw, CoTaskMemFree);
    if (FAILED(hr) || !path) return {};
    std::wstring value(path.get());
    if (value.size() < 4 || value[1] != L':' || value[2] != L'\\' ||
        GetDriveTypeW(value.substr(0, 3).c_str()) != DRIVE_FIXED) return {};
    if (value.back() != L'\\') value += L'\\';
    return value;
}

std::wstring file_query(std::wstring_view profile, const std::vector<std::wstring>& tokens) {
    std::wstring scope;
    for (auto c : profile) {
        if (c == L'\'') scope += c;
        scope += c == L'\\' ? L'/' : c;
    }
    std::wstring sql = L"SELECT TOP " + std::to_wstring(search::file_limit) +
        L" System.FileName,System.ItemUrl FROM SystemIndex WHERE SCOPE='file:" + scope +
        L"' AND System.ItemType <> 'Directory'";
    for (std::size_t i = 0; i < tokens.size(); ++i)
        sql += (i == 0 ? L" AND System.FileName LIKE '" : L" AND System.FileName LIKE '%") + tokens[i] + L"%'";
    return sql;
}

HRESULT rowset(std::wstring_view sql, ComPtr<IRowset>& rows) {
    ComPtr<IDataInitialize> initialize;
    HRESULT hr = CoCreateInstance(CLSID_MSDAINITIALIZE, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(initialize.GetAddressOf()));
    if (FAILED(hr)) return hr;
    ComPtr<IDBInitialize> source;
    hr = initialize->GetDataSource(nullptr, CLSCTX_INPROC_SERVER,
        L"provider=Search.CollatorDSO.1;EXTENDED PROPERTIES=\"Application=Windows\"",
        IID_IDBInitialize, reinterpret_cast<IUnknown**>(source.GetAddressOf()));
    if (FAILED(hr)) return hr;
    hr = source->Initialize();
    if (FAILED(hr)) return hr;
    ComPtr<IDBCreateSession> factory;
    hr = source.As(&factory);
    if (FAILED(hr)) return hr;
    ComPtr<IDBCreateCommand> session;
    hr = factory->CreateSession(nullptr, IID_IDBCreateCommand, reinterpret_cast<IUnknown**>(session.GetAddressOf()));
    if (FAILED(hr)) return hr;
    ComPtr<ICommandText> command;
    hr = session->CreateCommand(nullptr, IID_ICommandText, reinterpret_cast<IUnknown**>(command.GetAddressOf()));
    if (FAILED(hr)) return hr;
    hr = command->SetCommandText(DBGUID_DBSQL, sql.data());
    if (FAILED(hr)) return hr;
    return command->Execute(nullptr, IID_IRowset, nullptr, nullptr, reinterpret_cast<IUnknown**>(rows.GetAddressOf()));
}

template<std::size_t N>
struct Column {
    DBSTATUS status{};
    wchar_t text[N]{};
};

struct Row { Column<260> name; Column<1024> path; };

DBBINDING column(DBORDINAL ordinal, DBBYTEOFFSET status, DBBYTEOFFSET value, DBLENGTH size) {
    DBBINDING result{};
    result.iOrdinal = ordinal;
    result.obStatus = status;
    result.obValue = value;
    result.dwPart = DBPART_STATUS | DBPART_VALUE;
    result.dwMemOwner = DBMEMOWNER_CLIENTOWNED;
    result.eParamIO = DBPARAMIO_NOTPARAM;
    result.cbMaxLen = size;
    result.wType = DBTYPE_WSTR;
    return result;
}

HRESULT collect(IRowset& rows, std::wstring_view scope, IndexedSearch::Result& result, Clock::time_point start) {
    ComPtr<IAccessor> accessor;
    auto hr = rows.QueryInterface(IID_PPV_ARGS(accessor.GetAddressOf()));
    if (FAILED(hr)) return hr;
    const std::array bindings{
        column(1, offsetof(Row, name) + offsetof(Column<260>, status), offsetof(Row, name) + offsetof(Column<260>, text), sizeof(Row{}.name.text)),
        column(2, offsetof(Row, path) + offsetof(Column<1024>, status), offsetof(Row, path) + offsetof(Column<1024>, text), sizeof(Row{}.path.text))
    };
    HACCESSOR handle{};
    hr = accessor->CreateAccessor(DBACCESSOR_ROWDATA, bindings.size(), bindings.data(), sizeof(Row), &handle, nullptr);
    if (FAILED(hr)) return hr;
    struct ReleaseAccessor {
        IAccessor& accessor;
        HACCESSOR handle;
        ~ReleaseAccessor() { accessor.ReleaseAccessor(handle, nullptr); }
    } release{*accessor.Get(), handle};
    for (std::size_t i = 0; i < search::file_limit; ++i) {
        DBCOUNTITEM count{};
        HROW* item{};
        hr = rows.GetNextRows(DB_NULL_HCHAPTER, 0, 1, &count, &item);
        const std::unique_ptr<HROW, decltype(&CoTaskMemFree)> storage(item, CoTaskMemFree);
        if (FAILED(hr)) return hr;
        if (!count) return S_OK;
        result.provider_rows += count;
        struct ReleaseRows {
            IRowset& rows;
            DBCOUNTITEM count;
            HROW* handles;
            ~ReleaseRows() { rows.ReleaseRows(count, handles, nullptr, nullptr, nullptr); }
        } release_rows{rows, count, item};
        Row value{};
        if (FAILED(rows.GetData(item[0], handle, &value)) || value.name.status != DBSTATUS_S_OK ||
            value.path.status != DBSTATUS_S_OK) continue;
        value.name.text[std::size(value.name.text) - 1] = L'\0';
        value.path.text[std::size(value.path.text) - 1] = L'\0';
        std::array<wchar_t, 1024> decoded{};
        auto size = static_cast<DWORD>(decoded.size());
        if (!std::wstring_view(value.path.text).starts_with(L"file:") ||
            FAILED(PathCreateFromUrlW(value.path.text, decoded.data(), &size, 0))) continue;
        const std::wstring_view path(decoded.data());
        if (path.size() <= scope.size() || CompareStringOrdinal(path.data(), static_cast<int>(scope.size()),
            scope.data(), static_cast<int>(scope.size()), TRUE) != CSTR_EQUAL ||
            path.find(L"\\..\\") != path.npos || path.find(L"\\.\\") != path.npos ||
            path.find(L':', 2) != path.npos) continue;
        if (!result.first_us) result.first_us = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
        result.files.push_back({std::wstring(path), value.name.text});
    }
    return S_OK;
}

struct Request {
    std::uint64_t generation{};
    std::vector<std::wstring> tokens;
    IndexedSearch::TestMode mode{};
};

IndexedSearch::Result find(const Request& request) {
    IndexedSearch::Result result{request.generation};
    const auto start = Clock::now();
    using Mode = IndexedSearch::TestMode;
    if (request.mode != Mode::system) {
        if (request.mode == Mode::slow) std::this_thread::sleep_for(std::chrono::milliseconds(750));
        result.status = request.mode == Mode::denied ? Status::denied :
            request.mode == Mode::unavailable ? Status::unavailable : Status::ready;
        result.provider_result = result.status == Status::ready ? S_OK :
            result.status == Status::denied ? E_ACCESSDENIED : E_FAIL;
    } else if (SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        struct Apartment { ~Apartment() { CoUninitialize(); } } apartment;
        const auto scope = local_profile();
        if (!scope.empty()) {
            ComPtr<IRowset> rows;
            auto hr = rowset(file_query(scope, request.tokens), rows);
            if (SUCCEEDED(hr)) hr = collect(*rows.Get(), scope, result, start);
            result.provider_result = hr;
            result.status = hr == E_ACCESSDENIED || hr == DB_SEC_E_AUTH_FAILED ? Status::denied :
                SUCCEEDED(hr) || !result.files.empty() ? Status::ready : Status::unavailable;
        }
    }
    result.complete_us = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
    return result;
}
}

struct IndexedSearch::State {
    Handle signal{CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    std::mutex mutex;
    std::optional<Request> pending;
    std::optional<Result> result;
    std::uint64_t wanted{};
    bool running{};

    void run() {
        for (;;) {
            Request work;
            {
                std::lock_guard guard(mutex);
                if (!pending) { running = false; return; }
                work = std::move(*std::exchange(pending, std::nullopt));
            }
            Result completed{work.generation};
            try { completed = find(work); } catch (...) {}
            std::lock_guard guard(mutex);
            if (wanted == work.generation) {
                result = std::move(completed);
                SetEvent(signal.get());
            }
        }
    }
};

bool IndexedSearch::request(std::uint64_t generation, std::wstring_view normalized_query) {
    auto tokens = search::filename_tokens(normalized_query);
    if (tokens.empty()) return false;
    if (!state_) state_ = std::make_shared<State>();
    if (!state_->signal) return false;
    std::lock_guard guard(state_->mutex);
    state_->wanted = generation;
    state_->pending = Request{generation, std::move(tokens), mode_};
    state_->result.reset();
    ResetEvent(state_->signal.get());
    if (state_->running) return true;
    try {
        state_->running = true;
        std::thread([state = state_] { state->run(); }).detach();
        return true;
    } catch (...) {
        state_->running = false;
        state_->pending.reset();
        return false;
    }
}

void IndexedSearch::cancel() {
    if (!state_) return;
    std::lock_guard guard(state_->mutex);
    state_->wanted = 0;
    state_->pending.reset();
    state_->result.reset();
    ResetEvent(state_->signal.get());
}

HANDLE IndexedSearch::event() const { return state_ ? state_->signal.get() : nullptr; }

std::optional<IndexedSearch::Result> IndexedSearch::take() {
    if (!state_) return {};
    std::lock_guard guard(state_->mutex);
    ResetEvent(state_->signal.get());
    return std::exchange(state_->result, std::nullopt);
}
} // namespace gwin::windows
