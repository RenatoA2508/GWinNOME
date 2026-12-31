#include "platform/windows/appbar_journal.hpp"

#include <iostream>
#include <string_view>
#include <thread>

using namespace gwin::appbar;

namespace {

struct TempJournal {
    std::wstring path;
    TempJournal() {
        wchar_t folder[MAX_PATH]{}, name[MAX_PATH]{};
        const auto size = GetTempPathW(MAX_PATH, folder);
        if (size && size < MAX_PATH && GetTempFileNameW(folder, L"gw7", 0, name)) path = name;
    }
    ~TempJournal() { if (!path.empty()) DeleteFileW(path.c_str()); }
};

Record sample() {
    Record record{};
    record.generation = 1;
    record.owner = identity(GetCurrentProcess());
    record.shell = explorer_identity();
    record.baseline = snapshot();
    const auto& primary = record.baseline.displays.front();
    auto edge = primary.bounds;
    edge.top = primary.work.top;
    if (const auto requested = strip(primary, edge)) record.requested = *requested;
    return record;
}

bool journal_checks(Record record) {
    TempJournal temp;
    if (temp.path.empty() || !DeleteFileW(temp.path.c_str())) return false;
    const Journal journal(temp.path);
    Record check{};
    if (journal.read(check) != Read::absent || !journal.save(record) ||
        journal.read(check) != Read::valid || check.owner != record.owner || check.shell != record.shell ||
        check.requested != record.requested || check.baseline != record.baseline || check.stage != Stage::prepared)
        return false;
    record.stage = Stage::applied;
    record.granted = record.requested;
    if (!journal.save(record)) return false;
    record.stage = Stage::removed;
    if (!journal.save(record)) return false;
    record.stage = Stage::conflict;
    record.cause = Cause::display;
    if (!journal.save(record) || journal.read(check) != Read::valid || check.cause != Cause::display) return false;
    record.stage = Stage::verified;
    if (!journal.save(record)) return false;
    {
        Handle corrupt(CreateFileW(temp.path.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr));
        DWORD bytes{}, zero{};
        if (corrupt.get() == INVALID_HANDLE_VALUE ||
            !WriteFile(corrupt.get(), &zero, sizeof(zero), &bytes, nullptr) || bytes != sizeof(zero)) return false;
    }
    return journal.read(check) == Read::invalid;
}

bool recovery_checks(Record record) {
    const auto start = GetTickCount64();
    if (!restored(record) || GetTickCount64() - start < verification_interval) return false;
    ++record.owner.session;
    if (restored(record)) return false;
    auto slot = exclusive_event(L"Local\\GWinNOME.072.NativeTest");
    if (!slot || exclusive_event(L"Local\\GWinNOME.072.NativeTest")) return false;
    slot.reset();
    return static_cast<bool>(exclusive_event(L"Local\\GWinNOME.072.NativeTest"));
}

bool cooperative(Record record) {
    TempJournal temp;
    if (temp.path.empty()) return false;
    const Journal journal(temp.path);
    const auto prefix = L"Local\\GWinNOME.072.Test." + std::to_wstring(GetCurrentProcessId());
    const auto slot_name = prefix + L".Owner", request_name = prefix + L".Release",
               ack_name = prefix + L".Ack", gate_name = prefix + L".Recovery";
    const Channel channel{slot_name.c_str(), request_name.c_str(), ack_name.c_str(), gate_name.c_str()};
    auto owner = exclusive_event(channel.owner);
    auto request = exclusive_event(channel.release);
    auto ack = exclusive_event(channel.ack);
    if (!owner || !request || !ack || !journal.save(record)) return false;
    {
        auto recovery = exclusive_event(channel.recovery);
        if (!recovery || recover_journal(journal, channel, false, false) != 3 ||
            WaitForSingleObject(request.get(), 0) != WAIT_TIMEOUT) return false;
    }
    std::jthread peer([&] {
        if (WaitForSingleObject(request.get(), 2500) == WAIT_OBJECT_0) SetEvent(ack.get());
    });
    Record check{};
    return recover_journal(journal, channel, false, false) == 0 &&
        journal.read(check) == Read::valid && check.stage == Stage::verified && check.generation == record.generation;
}

} // namespace

int main(int argc, char** argv) {
    const std::string_view test = argc == 2 ? argv[1] : "";
    const auto record = sample();
    if (!record.shell || !record.baseline.count || !console_session()) return 77;
    const bool ok = test == "journal" ? journal_checks(record) :
                    test == "cooperative" ? cooperative(record) :
                    test == "recovery-readback" && recovery_checks(record);
    std::cout << test << (ok ? " PASS\n" : " FAIL\n");
    return ok ? 0 : 1;
}
