#pragma once

#include "policy.hpp"
#include <windows.h>
#include <dwmapi.h>
#include <chrono>
#include <string>
#include <vector>

#if !defined(_M_X64) && !defined(__x86_64__)
#error Phase 01A requires an x86-64 Windows target.
#endif

namespace preview {

inline constexpr wchar_t protected_class[] = L"GWinNOME.01A.RestrictedCounter";
using Clock = std::chrono::steady_clock;
inline auto elapsed_us(Clock::time_point start) {
    return std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
}
inline Error win_error(const wchar_t* operation) { return {operation, GetLastError()}; }
std::wstring describe(Error error);
void debug_error(Error error);

struct Identity {
    HWND hwnd{};
    DWORD pid{}, tid{};
    unsigned long long process_start{};
    ULONG_PTR class_atom{};
    bool operator==(const Identity&) const = default;
};
struct Entry {
    Identity id;
    std::wstring label;
};
struct Inspection {
    Identity id;
    Status status{Status::unavailable};
    Error error{};
};
Inspection inspect(HWND hwnd);
struct InventoryNotes {
    unsigned unreadable{};
    Error first_error{};
};
Error enumerate(std::vector<Entry>& entries, InventoryNotes& notes);

class EventHook {
public:
    EventHook() = default;
    EventHook(const EventHook&) = delete;
    EventHook& operator=(const EventHook&) = delete;
    ~EventHook() { reset(); }
    Error install(DWORD first, DWORD last, WINEVENTPROC callback, DWORD pid = 0, DWORD tid = 0);
    void reset();
private:
    HWINEVENTHOOK hook_{};
};

class Thumbnail final : public Provider {
public:
    explicit Thumbnail(HWND destination) : destination_(destination) {}
    Thumbnail(const Thumbnail&) = delete;
    Thumbnail& operator=(const Thumbnail&) = delete;
    ~Thumbnail() override { debug_error(release()); }
    Error attach(Source source) override;
    Error place(Box area) override;
    Error release() override;
    std::uint64_t registrations{}, releases{}, invalidated{};
    long long last_register_us{};
private:
    HWND destination_;
    HTHUMBNAIL handle_{};
};

} // namespace preview
