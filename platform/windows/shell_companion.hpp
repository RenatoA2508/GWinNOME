#pragma once

#include "appbar_journal.hpp"

#include <atomic>
#include <mutex>

namespace gwin::appbar {

enum class Status { off, starting, active, withdrawing, verified, denied, conflict };
enum class TrayStatus { off, pending, on, unavailable };

const wchar_t* label(Status, bool spanish);

class ShellCompanion {
public:
    static constexpr UINT changed = WM_APP + 40;
    static constexpr UINT bar_activities = WM_APP + 41;
    static constexpr UINT tray_action = WM_APP + 42;
    static constexpr UINT bar_inspector = WM_APP + 43;

    ~ShellCompanion();
    void reserve(HWND inspector, bool spanish);
    void withdraw(Cause cause = Cause::cancel);
    void tray(HWND inspector, bool spanish);
    void remove_tray();
    void language(bool spanish);
    void focus_bar();
    void return_tray_focus();
    void stop();
    void reap();
    bool admits(HWND origin, std::uint64_t generation) const;
    Status status() const { return status_; }
    TrayStatus tray_status() const { return tray_status_; }
    bool tray_requested() const;
    HANDLE thread() const { return thread_.get(); }
    bool busy() const;

private:
    class Owner;
    static DWORD WINAPI worker(void*);
    bool start(HWND inspector);
    void notify() const { PostMessageW(inspector_, changed, 0, 0); }

    HWND inspector_{};
    Handle wake_, thread_;
    mutable std::mutex lock_;
    Intent intent_;
    Cause cause_{};
    std::uint64_t reserve_deadline_{};
    bool spanish_{}, tray_wanted_{}, tray_dirty_{}, language_dirty_{}, focus_{}, tray_focus_{};
    std::atomic<Status> status_{Status::off};
    std::atomic<TrayStatus> tray_status_{TrayStatus::off};
    std::atomic<HWND> published_bar_{};
    std::atomic<std::uint64_t> published_generation_{};
};

} // namespace gwin::appbar
