#pragma once
#include "policy.hpp"
#include <windows.h>
#include <array>
#include <string>
namespace explorer {
struct Handle {
    HANDLE value{};
    explicit Handle(HANDLE h = nullptr) : value(h == INVALID_HANDLE_VALUE ? nullptr : h) {}
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    ~Handle() { if (value) CloseHandle(value); }
};
struct Display {
    Box monitor{}, work{};
    UINT dpi{};
    bool operator==(const Display&) const = default;
};
struct Snapshot {
    unsigned count{};
    std::array<Display,8> screens{}; // primary first, then sorted by origin
    bool operator==(const Snapshot&) const = default;
};
enum class Stage : unsigned { prepared, applied, removed, verified, conflict };
struct Record {
    unsigned magic{0x44303147}, version{1};
    unsigned long long generation{};
    Stage stage{Stage::prepared};
    Snapshot baseline{};
    Box granted{};
    unsigned checksum{};
};
enum class Read { absent, valid, invalid };
Box box(RECT r);
RECT rect(Box b);
Snapshot snapshot();
bool standard();
bool console();
DWORD shellProcess();
HANDLE exclusiveEvent(const wchar_t* name, bool manual=false);
Read readRecord(Record&);
bool saveRecord(Record);
int recover();
std::wstring format(Box b);
inline constexpr auto releaseName=L"Local\\GWinNOME.01D.Release.v1";
inline constexpr auto watchName=L"Local\\GWinNOME.01D.Observer.v1";
inline constexpr auto instanceName=L"Local\\GWinNOME.01D.Instance.v1";
inline constexpr auto ackName=L"Local\\GWinNOME.01D.Ack.v1";
inline constexpr auto barClass=L"GWinNOME.01D.Bar";
inline constexpr auto demoClass=L"GWinNOME.01D.Demo";
inline constexpr auto panelClass=L"GWinNOME.01D.Panel";
}
