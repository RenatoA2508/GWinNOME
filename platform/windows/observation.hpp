#pragma once
#include "core/interaction.hpp"
#include <windows.h>
#include <memory>

namespace gwin::windows {

inline constexpr auto workspace_fixture_class = L"GWinNOME.WorkspaceFixture";

struct CloseHandleDeleter { void operator()(void* h) const { CloseHandle(h); } };
using Handle = std::unique_ptr<void, CloseHandleDeleter>;

bool standard_user();
bool readable_session();
std::optional<DWORD> session_display_status(LPARAM);

class ActivationObservation {
public:
    static interaction::Reason admitted(const State&, Token, NativeKey, Kind);
    static interaction::Reason continuity(const State&, Token);
    static interaction::Reason read(const State&, Token, Id monitor);
private:
    friend class FixtureActivation;
    static HWND resolve(const State&, Token);
};
bool workspace_target(HWND window, const Fingerprint& expected);

class InventoryReader {
public:
    Inventory read(const Scan&) const;
};

class EventSource {
public:
    using Admit = void (*)(void*, NativeKey, Kind);
    EventSource() = default;
    ~EventSource() { stop(); }
    EventSource(const EventSource&) = delete;
    EventSource& operator=(const EventSource&) = delete;
    bool start(void* consumer, Admit admit);
    void stop();
    unsigned error() const { return error_; }

private:
    static void CALLBACK event(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD);
    static thread_local EventSource* owner_; // Callback routing on the installing thread.
    std::array<HWINEVENTHOOK, 10> hooks_{};
    void* consumer_{};
    Admit admit_{};
    unsigned error_{};
};

class SessionWatch {
public:
    ~SessionWatch() { stop(); }
    SessionWatch() = default;
    SessionWatch(const SessionWatch&) = delete;
    SessionWatch& operator=(const SessionWatch&) = delete;
    bool start(HWND);
    void stop();
    unsigned error() const { return error_; }
    bool observes_display() const { return power_ != nullptr; }

private:
    HWND window_{};
    HPOWERNOTIFY power_{};
    unsigned error_{};
};

} // namespace gwin::windows
