#pragma once

#include "policy.hpp"
#include <windows.h>
#include <dwmapi.h>
#include <chrono>
#include <array>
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
    Reason reason{Reason::unreadable};
    Protection protection{Protection::unknown};
    bool minimized{}, overview{};
    DWORD affinity{}, affinity_error{};
};
const wchar_t* reason_text(Reason reason);
Inspection inspect(HWND hwnd, bool fixture_inventory = false);
struct InventoryNotes {
    long long enum_us{}, eligibility_us{};
    std::array<unsigned, static_cast<size_t>(Reason::count)> reasons{};
    unsigned unreadable{};
    Error first_error{};
};
Error enumerate(std::vector<Entry>& entries, InventoryNotes& notes, bool fixture_inventory = false);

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
    std::uint64_t failed_register{}, failed_update{}, failed_release{}, updates{};
    long long last_register_us{}, last_update_us{}, register_us_total{}, update_us_total{};
    bool pending_release{};
    Size last_source_size{};
    Box last_destination{};
private:
    HWND destination_;
    HTHUMBNAIL handle_{};
};

} // namespace preview
