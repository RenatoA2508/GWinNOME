#pragma once
#include "event_queue.hpp"
#include "workspace_reading.hpp"

#include <chrono>
#include <memory>
#include <set>
#include <span>
#include <string>

namespace gwin {

namespace windows { class PreviewSource; class ActivationObservation; }

using NativeKey = observation::Key; // Adapter-supplied opaque key. Never published.
using Id = std::uint64_t;
using Tick = std::chrono::steady_clock::time_point;
using Kind = observation::Kind;
constexpr size_t inventory_limit = 1024;
constexpr size_t workspace_limit = 128;

struct Rect {
    int left{}, top{}, right{}, bottom{};
    bool operator==(const Rect&) const = default;
};
struct Fingerprint {
    Id pid{}, tid{}, birth{}, atom{};
    bool operator==(const Fingerprint&) const = default;
    bool complete() const { return pid && tid && birth && atom; }
};
enum class Access { known, restricted, unknown, unstable };
enum class Show { unknown, normal, minimized, maximized };
enum class Session { starting, active, degraded, blocked, suspended, revalidating, safe, stopping };
enum class Freshness { unknown, current, stale, degraded, withheld };
enum class Capability { available, degraded, unknown, unavailable, restricted,
                        unsupported, owner_blocked, safety_blocked };
enum class Provider { unknown, pending, ready, partial, unavailable, quarantined, disabled };
enum class Eligibility { candidate, hidden, cloaked, auxiliary, owned, own, uncertain };
enum class Intent { refresh, change_language, safe_mode, close, export_diagnostics,
                    activate_external, mutate_external, manage_desktops, integrate_global, capture };
enum class Decision { local, owner_blocked, safety_blocked };
constexpr Decision authorize(Intent intent) {
    switch (intent) {
    case Intent::refresh: case Intent::change_language: case Intent::safe_mode:
    case Intent::close: case Intent::export_diagnostics: return Decision::local;
    case Intent::activate_external: case Intent::mutate_external: return Decision::safety_blocked;
    default: return Decision::owner_blocked;
    }
}

struct Facts {
    Fingerprint fingerprint;
    Access access{Access::unknown};
    Show show{};
    std::optional<bool> visible, cloaked, enabled, dialog_role, owner_disabled;
    std::optional<NativeKey> owner; // Zero means observed without an owner.
    std::optional<Rect> bounds;
    std::wstring monitor_key; // Platform device key, withheld from presentation.
    std::optional<unsigned> dpi;
    bool auxiliary{}, own{}, fixture{}, protected_preview{}, shell_cloaked{};
};

struct MonitorReading {
    std::wstring key;
    Rect bounds, work;
    std::optional<unsigned> dpi;
    bool primary{};
    bool operator==(const MonitorReading&) const = default;
};

struct Inventory {
    std::map<NativeKey, Facts> rows;
    std::vector<MonitorReading> monitors;
    std::optional<NativeKey> foreground;
    bool complete{}, monitors_complete{};
    unsigned error{};
};

struct Token {
    Id epoch{}, generation{}, instance{};
    bool operator==(const Token&) const = default;
};

struct WindowView {
    Token token;
    Freshness freshness{};
    Access access{};
    Show show{};
    Eligibility eligibility{};
    std::optional<bool> visible, cloaked, enabled, dialog_role, owner_disabled, focused;
    bool owner_known{}, has_owner{};
    std::optional<Id> owner, monitor, workspace;
    std::optional<Rect> bounds;
    std::optional<unsigned> dpi;
    workspace::Membership membership{};
    bool guid_observed{}, fixture{}, protected_preview{}, shell_cloaked_placeholder{};
};

struct MonitorView {
    Id identity{};
    Rect bounds, work;
    std::optional<unsigned> dpi;
    bool primary{};
    bool operator==(const MonitorView&) const = default;
};

enum class FullReason { requested, recovery, stale, lifecycle, foreground, placement, desktop,
                        unknown_key, group_limit, count };
enum class IdentityChange { new_key, renewed, fingerprint, revoked, global_barrier, count };
struct Counters {
    Id received{}, grouped{}, lost{}, overflows{}, full{}, incremental{}, resyncs{},
       abandoned{}, cancelled{}, discarded{};
    std::array<Id, static_cast<size_t>(Kind::count)> admissions{};
    std::array<Id, static_cast<size_t>(FullReason::count)> full_reasons{};
    std::array<Id, static_cast<size_t>(IdentityChange::count)> identities{};
    std::array<Id, 4> access_reads{};
};

struct RequestStamp {
    Id request{}, inventory{}, epoch{}, topology{}, provider{};
    bool operator==(const RequestStamp&) const = default;
};

struct WorkspaceGroup {
    workspace::WorkspaceId id{};
    bool active{};
};

struct Snapshot {
    Id revision{}, epoch{1}, identity_generation{}, topology{1}, provider_generation{1};
    Id inventory{}, request{};
    Session session{Session::starting};
    Freshness freshness{Freshness::unknown}, monitor_freshness{Freshness::unknown},
              workspace_freshness{Freshness::unknown};
    Provider provider{};
    Capability observation{}, monitors{}, events{}, session_watch{}, workspaces{};
    Counters counters;
    std::vector<WindowView> windows;
    std::vector<MonitorView> displays;
    Tick updated{};
    std::chrono::microseconds reconcile_time{}, provider_time{};
    unsigned native_error{}, subscription_error{};
    std::int32_t provider_error{};
    bool safe{}, awaiting_resync{};
    std::optional<RequestStamp> workspace_observation;
    std::vector<WorkspaceGroup> workspace_groups;

    bool has_workspace_observation() const {
        return !safe && inventory && workspace_observation && workspace_observation->request &&
            workspace_observation->inventory == inventory && workspace_observation->epoch == epoch &&
            workspace_observation->topology == topology && workspace_observation->provider == provider_generation &&
            !request && !awaiting_resync && freshness == Freshness::current &&
            ((provider == Provider::ready && workspace_freshness == Freshness::current) ||
             (provider == Provider::partial && workspace_freshness == Freshness::degraded));
    }
};

struct Scan {
    Id admission{}, epoch{}, topology{};
    bool full{}, topology_read{}, recovery{};
    std::set<NativeKey> keys, barriers;
    bool preserve_workspace{};
};

struct Target { NativeKey key{}; Token token; Fingerprint fingerprint; };
struct WorkspaceJob { RequestStamp stamp; std::vector<Target> targets; Tick deadline; bool partial{}; };
struct WorkspaceRow { Token token; workspace::Reading reading; };
struct WorkspaceResult {
    RequestStamp stamp;
    std::vector<WorkspaceRow> rows;
    std::int32_t error{};
    std::chrono::microseconds elapsed{};
    bool available{}, partial{};
};

class State {
public:
    explicit State(size_t queue_capacity = 512);
    void admit(NativeKey key, Kind kind, Tick now) noexcept;
    void mark_topology(Tick now);
    void session_barrier(Session why, Tick now);
    void open_session(Tick now);
    void safe_mode(Tick now, bool readable);
    void subscriptions(bool events, bool session, unsigned event_error, unsigned session_error, Tick now);
    void provider_enabled(bool available, std::int32_t error, Tick now);
    void refresh();
    bool pending() const;
    bool readable() const { return readable_; }
    std::optional<Scan> plan(Tick now);
    bool commit(const Scan&, Inventory, Tick now, std::chrono::microseconds elapsed);
    std::optional<WorkspaceJob> workspace_job(Tick now, std::span<const Token> priority = {});
    bool workspace_result(WorkspaceResult, Tick now);
    bool expire_workspace(Tick now);
    void quarantine_workspace(Tick now);
    std::shared_ptr<const Snapshot> snapshot() const { return published_; }

private:
    friend class windows::PreviewSource;
    friend class windows::ActivationObservation;
    struct Record { Token token; Facts facts; bool present{}; };
    void invalidate_membership(bool disable = false);
    void break_identity();
    void publish(Tick now);
    bool increment_valid(const Scan&, const Inventory&) const;

    observation::Queue queue_;
    Snapshot status_;
    std::shared_ptr<const Snapshot> published_;
    std::map<NativeKey, Record> registry_;
    std::vector<MonitorReading> topology_;
    std::map<std::wstring, Id> monitor_ids_;
    std::optional<NativeKey> focus_;
    std::optional<RequestStamp> request_;
    std::map<Id, Token> requested_targets_;
    std::map<Id, workspace::Reading> membership_;
    workspace::ObservedGroups groups_;
    Tick deadline_{};
    Id serial_{}, monitor_serial_{}, next_request_{}, attempted_inventory_{};
    bool readable_{}, force_{true}, topology_dirty_{true}, recovery_{},
         scanning_{}, workspace_enabled_{}, scope_partial_{};
};

} // namespace gwin
