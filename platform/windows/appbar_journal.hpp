#pragma once

#include "core/appbar_policy.hpp"

#include <windows.h>
#include <memory>
#include <string>

namespace gwin::appbar {

struct CloseHandleResource {
    void operator()(void* handle) const { if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle); }
};
using Handle = std::unique_ptr<void, CloseHandleResource>;

struct Identity {
    std::uint64_t created{};
    DWORD pid{}, session{};
    explicit operator bool() const { return created && pid; }
    bool operator==(const Identity&) const = default;
};

enum class Stage : unsigned { prepared, applied, removed, verified, conflict };
enum class Cause : unsigned { none, cancel, shell, display, fullscreen, negotiation, storage, restore };

struct Record {
    std::uint64_t generation{};
    Identity owner{}, shell{};
    Snapshot baseline{};
    Box requested{}, granted{};
    Stage stage{};
    Cause cause{};
    unsigned magic{0x42323747}, version{1}, checksum{};
    unsigned reserved{};
};

enum class Read { absent, valid, invalid };

class Journal {
public:
    explicit Journal(std::wstring path);
    Read read(Record&) const;
    bool save(Record) const;
private:
    std::wstring path_;
};

struct Channel {
    const wchar_t* owner = L"Local\\GWinNOME.072.Owner.v1";
    const wchar_t* release = L"Local\\GWinNOME.072.Release.v1";
    const wchar_t* ack = L"Local\\GWinNOME.072.Ack.v1";
    const wchar_t* recovery = L"Local\\GWinNOME.072.Recovery.v1";
};
inline constexpr Channel live_channel;

Handle exclusive_event(const wchar_t* name);
bool recovery_idle();
std::wstring journal_path();
std::wstring module_path();
Identity identity(HANDLE);
Identity explorer_identity();
bool console_session();
Snapshot snapshot();
bool restored(const Record&);
bool verify_in_peer(std::uint64_t generation);
int verify_record(std::uint64_t generation);
int recover_journal(const Journal&, const Channel&, bool spanish, bool allow_termination);
int recover(bool spanish, bool allow_termination);

} // namespace gwin::appbar
