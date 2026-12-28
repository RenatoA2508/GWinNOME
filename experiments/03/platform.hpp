#pragma once

#include "model.hpp"

#include <windows.h>
#include <wrl/client.h>

#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <thread>

namespace workspace {

using Clock = std::chrono::steady_clock;
using UniqueHandle = std::unique_ptr<void, decltype(&CloseHandle)>;
using Microsoft::WRL::ComPtr;

enum class Show { normal, minimized, maximized, unknown };
enum class Owner { none, observed, unknown };

struct WindowRow {
    WindowInstanceId id;
    Reading reading;
    Show show{Show::unknown};
    Owner owner{Owner::unknown};
    std::optional<WindowInstanceId> owner_id;
    std::optional<unsigned> monitor;
    std::optional<bool> cloaked;
    bool fixture{}, dialog{};
};

struct MonitorRow {
    std::wstring device;
    RECT bounds{};
    std::optional<UINT> dpi;
    bool primary{};
};

struct Snapshot {
    Stamp stamp;
    std::vector<WindowRow> windows;
    std::vector<MonitorRow> monitors;
    Capability provider{Capability::unknown};
    HRESULT provider_code{};
    unsigned restricted{}, skipped{}, vanished{};
    bool partial{}, monitors_complete{};
    std::chrono::microseconds elapsed{};

    bool degraded() const {
        return partial || !monitors_complete || provider != Capability::available ||
            restricted || vanished || std::ranges::any_of(windows, [](const auto& w) {
                return !w.reading.guid || w.reading.membership() == Membership::inconsistent ||
                       w.reading.membership() == Membership::denied ||
                       w.reading.membership() == Membership::unknown;
            });
    }
};

inline constexpr auto fixture_class = L"GWinNOME.WorkspaceFixture";
bool standard_user();
bool readable_session();
Snapshot observe(Stamp stamp, HRESULT apartment, const std::atomic<std::uint64_t>& wanted);

class Observer {
public:
    Observer();
    ~Observer();
    Observer(const Observer&) = delete;
    Observer& operator=(const Observer&) = delete;

    HANDLE ready() const;
    bool available() const;
    void request(Stamp stamp);
    void invalidate(Stamp stamp);
    std::optional<Snapshot> take();

private:
    struct Mailbox;
    std::shared_ptr<Mailbox> mailbox_;
    std::thread thread_;
};

} // namespace workspace
