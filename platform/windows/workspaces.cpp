#include "workspaces.hpp"

#include <shobjidl.h>
#include <wrl/client.h>
#include <cstring>

namespace gwin::windows {
namespace {
using Microsoft::WRL::ComPtr;

class Apartment {
public:
    const HRESULT code = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    ~Apartment() { if (SUCCEEDED(code)) CoUninitialize(); }
};

void pump() {
    MSG msg{};
    // Yield back to the stop/admission checks even under sustained STA messages.
    for (unsigned n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++n) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

WorkspaceResult read(const WorkspaceJob& job, HRESULT apartment, WorkspaceFault fault,
                     const std::atomic<Id>& wanted) {
    const auto clock = std::chrono::steady_clock::now;
    const auto start = clock();
    WorkspaceResult result;
    result.stamp = job.stamp;
    result.partial = job.partial;
    result.error = apartment;
    auto cancelled = [&] {
        return wanted.load() != job.stamp.request || clock() >= job.deadline;
    };
    struct Timing {
        WorkspaceResult& value;
        Tick start;
        ~Timing() {
            value.elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - start);
        }
    };
    // Simulate a finite, physically non-cancellable call using synthetic timing only.
    if (fault == WorkspaceFault::slow) Sleep(4500);
    ComPtr<IVirtualDesktopManager> provider;
    {
        Timing timing{result, start};
        if (fault == WorkspaceFault::unavailable) result.error = E_FAIL;
        else if (SUCCEEDED(apartment) && !cancelled() && readable_session())
            result.error = CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER,
                IID_PPV_ARGS(provider.GetAddressOf()));
        else if (SUCCEEDED(apartment)) result.error = E_ABORT;

        if (provider) {
            bool any_success = job.targets.empty();
            for (const auto& item : job.targets) {
                if (cancelled()) break;
                const auto hwnd = reinterpret_cast<HWND>(item.key);
                workspace::Reading reading;
                if (!workspace_target(hwnd, item.fingerprint)) {
                    result.partial = true;
                    continue;
                }
                GUID guid{};
                reading.guid_code = provider->GetWindowDesktopId(hwnd, &guid);
                if (cancelled()) break;
                if (!workspace_target(hwnd, item.fingerprint)) { result.partial = true; continue; }
                BOOL current{};
                reading.current_code = provider->IsWindowOnCurrentVirtualDesktop(hwnd, &current);
                if (cancelled()) break;
                if (!workspace_target(hwnd, item.fingerprint)) { result.partial = true; continue; }
                if (reading.guid_code == S_OK && !IsEqualGUID(guid, GUID_NULL)) {
                    workspace::NativeDesktopId id{};
                    static_assert(sizeof(guid) == sizeof(id));
                    std::memcpy(id.data(), &guid, sizeof(guid));
                    reading.guid = id;
                }
                if (reading.current_code == S_OK) reading.current = current != FALSE;
                reading.denied = !reading.current && !reading.guid &&
                    (reading.guid_code == E_ACCESSDENIED || reading.current_code == E_ACCESSDENIED);
                any_success |= reading.guid_code == S_OK || reading.current_code == S_OK;
                if (result.error == S_OK) {
                    if (FAILED(reading.guid_code)) result.error = reading.guid_code;
                    else if (FAILED(reading.current_code)) result.error = reading.current_code;
                }
                result.rows.push_back({item.token, reading});
                pump();
            }
            result.available = any_success && !cancelled() && readable_session();
            if (!result.available) result.rows.clear();
            // Release is itself part of the physical job and may call COM.
            provider.Reset();
        }
    }
    return result;
}

} // namespace

Workspaces::~Workspaces() {
    stop();
    // App keeps pumping until the thread handle is signaled.
    if (worker_.joinable()) worker_.join();
}

bool Workspaces::start(WorkspaceFault fault) {
    wake_.reset(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    ready_.reset(CreateEventW(nullptr, TRUE, FALSE, nullptr));
    if (!wake_ || !ready_) return false;
    try { worker_ = std::thread([this, fault] { run(fault); }); }
    catch (const std::system_error&) { return false; }
    return true;
}

void Workspaces::stop() {
    stopping_.store(true);
    invalidate();
    if (wake_) SetEvent(wake_.get());
}

void Workspaces::invalidate() { wanted_.store(0); }

bool Workspaces::submit(WorkspaceJob job) {
    if (busy_ || !worker_.joinable() || stopping_.load()) return false;
    const std::lock_guard lock(mutex_);
    wanted_.store(job.stamp.request);
    job_ = std::move(job);
    busy_ = SetEvent(wake_.get()) != FALSE;
    return busy_;
}

std::optional<WorkspaceResult> Workspaces::take() {
    const std::lock_guard lock(mutex_);
    ResetEvent(ready_.get());
    busy_ = false;
    return std::exchange(result_, {});
}

void Workspaces::reap() {
    if (worker_.joinable()) worker_.join(); // Called after wait reports thread completion.
    busy_ = false;
}

void Workspaces::run(WorkspaceFault fault) {
    const Apartment apartment;
    const HANDLE wake = wake_.get();
    while (!stopping_.load()) {
        const auto signal = MsgWaitForMultipleObjectsEx(1, &wake, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (signal == WAIT_OBJECT_0 + 1) {
            pump();
            continue;
        }
        if (signal != WAIT_OBJECT_0 || stopping_.load()) break;
        std::optional<WorkspaceJob> job;
        {
            const std::lock_guard lock(mutex_);
            job = std::exchange(job_, {});
        }
        if (!job) continue;
        WorkspaceResult value;
        try { value = read(*job, apartment.code, fault, wanted_); }
        catch (...) {
            value.stamp = job->stamp;
            value.error = E_FAIL;
        }
        if (stopping_.load()) break;
        const std::lock_guard lock(mutex_);
        result_ = std::move(value);
        SetEvent(ready_.get());
    }
}

} // namespace gwin::windows
