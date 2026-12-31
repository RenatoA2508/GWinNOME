#include "application_source.hpp"

#include <shlobj.h>
#include <propkey.h>
#include <wrl/client.h>

#include <algorithm>
#include <cwchar>

namespace gwin::windows {
namespace {
using Microsoft::WRL::ComPtr;
using Clock = std::chrono::steady_clock;
struct ShellIdDeleter {
    using pointer = PIDLIST_ABSOLUTE;
    void operator()(pointer value) const { ILFree(value); }
};
using ShellId = std::unique_ptr<ITEMIDLIST, ShellIdDeleter>;
using TaskString = std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)>;

struct Apartment {
    HRESULT code{CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE)};
    ~Apartment() { if (SUCCEEDED(code)) CoUninitialize(); }
};

void pump() {
    MSG message{};
    for (unsigned n = 0; n < 32 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE); ++n) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

std::wstring bounded(TaskString text, std::size_t limit) {
    if (!text) return {};
    const auto count = wcsnlen(text.get(), limit + 1);
    return count <= limit ? std::wstring(text.get(), count) : std::wstring{};
}

std::wstring display_name(IShellItem& item, SIGDN kind, std::size_t limit) {
    PWSTR text{};
    const auto hr = item.GetDisplayName(kind, &text);
    TaskString owned(text, CoTaskMemFree);
    return SUCCEEDED(hr) ? bounded(std::move(owned), limit) : std::wstring{};
}

catalog::Identity identity(IShellItem& item) {
    ComPtr<IShellItem2> detail;
    PWSTR text{};
    if (SUCCEEDED(item.QueryInterface(IID_PPV_ARGS(detail.GetAddressOf())))) {
        const auto hr = detail->GetString(PKEY_AppUserModel_ID, &text);
        TaskString owned(text, CoTaskMemFree);
        if (SUCCEEDED(hr)) {
            auto value = bounded(std::move(owned), catalog::identity_limit);
            if (!value.empty()) return {catalog::IdentityKind::app_model, std::move(value)};
        }
    }
    return {catalog::IdentityKind::shell_item,
            display_name(item, SIGDN_DESKTOPABSOLUTEPARSING, catalog::identity_limit)};
}

class ShellCatalog {
public:
    void clear() {
        locators_.clear();
        generation_ = 0;
    }

    void enumerate(CatalogResult& result, const auto& cancelled) {
        using catalog::Coverage;
        ComPtr<IShellItem> folder;
        ComPtr<IEnumShellItems> items;
        if (FAILED(SHGetKnownFolderItem(FOLDERID_AppsFolder, KF_FLAG_DEFAULT, nullptr,
                                        IID_PPV_ARGS(folder.GetAddressOf()))) || cancelled() ||
            FAILED(folder->BindToHandler(nullptr, BHID_EnumItems, IID_PPV_ARGS(items.GetAddressOf())))) return;
        auto coverage = Coverage::complete;
        std::vector<catalog::Entry> rows;
        std::vector<ShellId> locators;
        for (std::size_t i = 0; !cancelled(); ++i) {
            // Leave time to sort and publish a partial snapshot after yielding between calls.
            if (i == catalog::entry_limit - result.job.include_launch_fixture ||
                Clock::now() + std::chrono::milliseconds(180) >= result.job.deadline) {
                coverage = Coverage::partial;
                break;
            }
            ComPtr<IShellItem> item;
            const auto hr = items->Next(1, item.GetAddressOf(), nullptr);
            if (hr == S_FALSE) break;
            if (hr != S_OK || !item) {
                coverage = rows.empty() ? Coverage::unavailable : Coverage::partial;
                break;
            }
            if (cancelled()) return;
            auto name = display_name(*item.Get(), SIGDN_NORMALDISPLAY, catalog::name_limit);
            if (cancelled()) return;
            auto id = identity(*item.Get());
            if (cancelled()) return;
            auto key = application_search_key(name);
            if (id.value.empty() || name.empty() || key.empty()) {
                coverage = Coverage::partial;
                continue;
            }
            PIDLIST_ABSOLUTE raw{};
            const auto pidl_status = SHGetIDListFromObject(item.Get(), &raw);
            ShellId pidl(raw);
            if (FAILED(pidl_status) || (pidl && ILGetSize(pidl.get()) > 8192)) pidl.reset();
            rows.push_back({std::move(id), std::move(name), std::move(key), locators.size()});
            locators.push_back(std::move(pidl));
            pump();
        }
        if (cancelled()) return;
        items.Reset();
        folder.Reset();
        if (cancelled()) return;
        if (result.job.include_launch_fixture && coverage != Coverage::unavailable)
            rows.push_back({launch_fixture_identity, L"GWinNOME Launch Fixture", L"gwinnome launch fixture",
                            launch_fixture_slot});
        result.snapshot = catalog::prepare(result.job.generation, coverage, std::move(rows));
        if (coverage != Coverage::unavailable) {
            generation_ = result.job.generation;
            locators_ = std::move(locators);
        }
    }

    void icons(CatalogResult& result, const auto& cancelled) const {
        if (result.job.generation != generation_) return;
        for (const auto slot : result.job.slots) {
            if (cancelled()) return;
            if (slot < locators_.size() && locators_[slot]) {
                if (auto value = icon(locators_[slot].get(), slot, result.job.pixels, cancelled))
                    result.icons.push_back(std::move(*value));
            }
            pump();
        }
    }

private:
    static std::optional<AppIcon> icon(PCIDLIST_ABSOLUTE pidl, std::size_t slot, int size, const auto& cancelled) {
        ComPtr<IShellItemImageFactory> factory;
        if (FAILED(SHCreateItemFromIDList(pidl, IID_PPV_ARGS(factory.GetAddressOf()))) || cancelled()) return {};
        HBITMAP raw{};
        const auto hr = factory->GetImage({size, size}, SIIGBF_ICONONLY, &raw);
        const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&DeleteObject)> bitmap(raw, DeleteObject);
        if (FAILED(hr) || !bitmap || cancelled()) return {};
        BITMAP info{};
        if (GetObjectW(bitmap.get(), sizeof(info), &info) != sizeof(info) ||
            info.bmWidth <= 0 || info.bmWidth > size || info.bmHeight <= 0 || info.bmHeight > size) return {};
        AppIcon value{slot, static_cast<int>(info.bmWidth), static_cast<int>(info.bmHeight), {}};
        value.pixels.resize(static_cast<std::size_t>(value.width) * value.height);
        BITMAPINFO dib{};
        dib.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        dib.bmiHeader.biWidth = value.width;
        dib.bmiHeader.biHeight = -value.height;
        dib.bmiHeader.biPlanes = 1;
        dib.bmiHeader.biBitCount = 32;
        const auto dc = CreateCompatibleDC(nullptr);
        if (!dc) return {};
        const auto lines = GetDIBits(dc, bitmap.get(), 0, value.height, value.pixels.data(), &dib, DIB_RGB_COLORS);
        DeleteDC(dc);
        if (lines != value.height) return {};
        if (std::ranges::none_of(value.pixels, [](auto p) { return (p >> 24) != 0; }))
            for (auto& pixel : value.pixels) pixel |= 0xff000000;
        return value;
    }

    catalog::Generation generation_{};
    std::vector<ShellId> locators_;
};

} // namespace

std::wstring application_search_key(std::wstring_view text) {
    const auto first = text.find_first_not_of(L" \t\r\n");
    if (first == text.npos || text.size() > catalog::name_limit) return {};
    text = text.substr(first, text.find_last_not_of(L" \t\r\n") - first + 1);
    const auto length = static_cast<int>(text.size());
    const int capacity = NormalizeString(NormalizationD, text.data(), length, nullptr, 0);
    if (capacity <= 0 || capacity > 4096) return std::wstring(text);
    std::wstring decomposed(capacity, L'\0');
    const auto actual = NormalizeString(NormalizationD, text.data(), length, decomposed.data(), capacity);
    if (actual <= 0) return std::wstring(text);
    const auto lower_capacity = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
        decomposed.data(), actual, nullptr, 0, nullptr, nullptr, 0);
    if (lower_capacity <= 0 || lower_capacity > 4096) return std::wstring(text);
    std::wstring key(lower_capacity, L'\0');
    const auto mapped = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
        decomposed.data(), actual, key.data(), lower_capacity, nullptr, nullptr, 0);
    if (mapped <= 0) return std::wstring(text);
    key.resize(mapped);
    bool latin = false;
    auto out = key.begin();
    for (const auto c : key) {
        const bool mark = c >= 0x0300 && c <= 0x036f;
        if (latin && mark) continue;
        if (!mark) latin = c >= L'a' && c <= L'z';
        *out++ = c;
    }
    key.erase(out, key.end());
    return key;
}

ApplicationSource::~ApplicationSource() {
    stop();
    // The app waits on the native handle with its message pump before destruction.
    if (worker_.joinable()) worker_.join();
}

bool ApplicationSource::start(CatalogFault fault) {
    wake_.reset(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    ready_.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!wake_ || !ready_ || stopping_) return false;
    try { worker_ = std::thread([this, fault] { run(fault); }); }
    catch (const std::system_error&) { return false; }
    return true;
}

bool ApplicationSource::submit(CatalogJob job, CatalogFault fault) {
    if (busy_ || stopping_ || retiring_.load() || !job.serial || !job.generation ||
        job.pixels < 0 || job.pixels > icon_pixel_limit || job.slots.size() > icon_batch_limit) return false;
    if (!worker_.joinable() && !start(fault)) return false;
    const std::lock_guard lock(mutex_);
    wanted_.store(job.serial);
    job_ = std::move(job);
    busy_ = SetEvent(wake_.get()) != FALSE;
    return busy_;
}

void ApplicationSource::invalidate(bool clear_locators) {
    wanted_.store(0);
    if (clear_locators) purge_.store(true);
    if (wake_) SetEvent(wake_.get());
}

void ApplicationSource::park() {
    if (!worker_.joinable()) return;
    retiring_.store(true);
    invalidate();
}

void ApplicationSource::stop() {
    stopping_ = true;
    park();
}

void ApplicationSource::reap() {
    if (worker_.joinable()) worker_.join();
    job_.reset();
    result_.reset();
    wake_.reset();
    ready_.reset();
    retiring_.store(false);
    busy_ = false;
}

std::optional<CatalogResult> ApplicationSource::take() {
    const std::lock_guard lock(mutex_);
    ResetEvent(ready_.get());
    busy_ = false;
    return std::exchange(result_, {});
}

void ApplicationSource::run(CatalogFault fault) {
    const Apartment apartment;
    ShellCatalog source;
    const HANDLE wake = wake_.get();
    while (!retiring_.load()) {
        const auto signal = MsgWaitForMultipleObjectsEx(1, &wake, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (signal == WAIT_OBJECT_0 + 1) {
            pump();
            continue;
        }
        if (signal != WAIT_OBJECT_0 || retiring_.load()) break;
        if (purge_.exchange(false)) source.clear();
        CatalogResult result;
        {
            const std::lock_guard lock(mutex_);
            if (!job_) continue;
            result.job = std::move(*job_);
            job_.reset();
        }
        const auto begun = Clock::now();
        auto cancelled = [&] { return wanted_.load() != result.job.serial || Clock::now() >= result.job.deadline; };
        try {
            if (fault == CatalogFault::slow_once && !result.job.pixels) {
                fault = CatalogFault::none;
                Sleep(4200); // Finite stand-in for a call that ignores logical withdrawal.
            }
            if (SUCCEEDED(apartment.code) && fault != CatalogFault::unavailable && !cancelled() && readable_session()) {
                if (result.job.pixels) source.icons(result, cancelled);
                else if (fault == CatalogFault::empty)
                    result.snapshot = catalog::prepare(result.job.generation, catalog::Coverage::complete, {});
                else source.enumerate(result, cancelled);
            }
        } catch (...) {
            result.snapshot.reset();
            result.icons.clear();
        }
        result.expired = cancelled();
        if (result.expired) {
            result.snapshot.reset();
            result.icons.clear();
        }
        result.elapsed = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - begun);
        if (retiring_.load()) break;
        const std::lock_guard lock(mutex_);
        result_ = std::move(result);
        SetEvent(ready_.get());
    }
}

} // namespace gwin::windows
