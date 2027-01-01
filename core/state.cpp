#include "state.hpp"

namespace gwin {
namespace {
bool same_workspace_inputs(const Facts& a, const Facts& b) {
    return a.visible == b.visible && a.cloaked == b.cloaked && a.show == b.show &&
        a.own == b.own && a.auxiliary == b.auxiliary && a.shell_cloaked == b.shell_cloaked;
}
Eligibility eligibility(const Facts& f) {
    if (f.access != Access::known) return Eligibility::uncertain;
    if (f.own) return Eligibility::own;
    if (f.visible == false) return Eligibility::hidden;
    if (f.cloaked == true) return Eligibility::cloaked;
    if (f.auxiliary) return Eligibility::auxiliary;
    if (f.owner.value_or(0)) return Eligibility::owned;
    return f.visible && f.cloaked && f.owner ? Eligibility::candidate : Eligibility::uncertain;
}

bool shell_cloaked_placeholder(const Facts& f) {
    return f.shell_cloaked && f.cloaked == true && f.visible == true &&
        !f.own && !f.auxiliary && f.owner == NativeKey{};
}
}

State::State(size_t capacity) : queue_(capacity) { publish({}); }

void State::admit(NativeKey key, Kind kind, Tick now) noexcept {
    if (readable_ && status_.session != Session::stopping && kind != Kind::count) {
        ++status_.counters.admissions[static_cast<size_t>(kind)];
        queue_.push(key, kind, now.time_since_epoch().count());
    }
}

void State::subscriptions(bool events, bool session, unsigned event_error, unsigned session_error, Tick now) {
    status_.events = events ? Capability::available : Capability::degraded;
    status_.session_watch = session ? (session_error ? Capability::degraded : Capability::available)
                                  : Capability::restricted;
    status_.subscription_error = session_error ? session_error : event_error;
    publish(now);
}

void State::provider_enabled(bool available, std::int32_t error, Tick now) {
    invalidate_membership();
    workspace_enabled_ = available && !status_.safe;
    status_.provider = workspace_enabled_ ? Provider::unknown :
        (status_.safe ? Provider::disabled : Provider::unavailable);
    status_.provider_error = error;
    publish(now);
}

void State::invalidate_membership(bool disable) {
    status_.workspace_observation.reset();
    if (request_) {
        request_.reset();
        requested_targets_.clear();
        ++status_.counters.cancelled;
    }
    if (status_.workspace_freshness != Freshness::unknown)
        status_.workspace_freshness = Freshness::stale;
    if (status_.provider == Provider::pending || status_.provider == Provider::ready ||
        status_.provider == Provider::partial) status_.provider = Provider::unknown;
    if (disable) {
        ++status_.provider_generation;
        workspace_enabled_ = false;
        status_.provider = Provider::disabled;
    }
}

void State::break_identity() {
    focus_.reset();
    ++status_.identity_generation;
    ++status_.counters.identities[static_cast<size_t>(IdentityChange::global_barrier)];
    for (auto& [key, row] : registry_) {
        row.present = false;
        row.token = {};
        row.facts = {};
    }
    membership_.clear();
    groups_.clear();
    status_.workspace_observation.reset();
    status_.freshness = Freshness::stale;
}

void State::session_barrier(Session why, Tick now) {
    readable_ = false;
    status_.session = why;
    ++status_.epoch;
    ++status_.topology;
    ++status_.provider_generation;
    invalidate_membership();
    break_identity();
    registry_.clear();
    topology_.clear();
    monitor_ids_.clear();
    queue_.events.clear();
    queue_.overflow = false;
    queue_.barrier = true;
    force_ = topology_dirty_ = true;
    recovery_ = true;
    status_.freshness = status_.workspace_freshness = status_.monitor_freshness = Freshness::withheld;
    publish(now);
}

void State::open_session(Tick now) {
    if (status_.session == Session::stopping) return;
    readable_ = true;
    status_.session = status_.safe ? Session::safe : Session::revalidating;
    force_ = topology_dirty_ = true;
    publish(now);
}

void State::safe_mode(Tick now, bool readable) {
    status_.safe = true;
    status_.events = Capability::owner_blocked;
    session_barrier(Session::safe, now);
    invalidate_membership(true);
    if (readable) open_session(now);
    else publish(now);
}

void State::mark_topology(Tick now) {
    if (!readable_) return;
    ++status_.topology;
    topology_dirty_ = force_ = true;
    status_.monitor_freshness = status_.freshness = Freshness::stale;
    invalidate_membership();
    publish(now);
}

void State::refresh() {
    if (readable_) force_ = topology_dirty_ = true;
}

bool State::pending() const {
    return readable_ && (force_ || queue_.overflow || !queue_.events.empty());
}

std::optional<Scan> State::plan(Tick now) {
    if (!pending() || scanning_) return {};
    scanning_ = true;
    if (queue_.overflow) {
        break_identity();
        recovery_ = true;
        force_ = true;
    }
    if (force_ && status_.events != Capability::available)
        break_identity(); // A manual-only inventory has no lifecycle evidence between reads.
    Scan scan{queue_.received, status_.epoch, status_.topology,
              force_ || recovery_ || status_.freshness != Freshness::current, topology_dirty_,
              recovery_, {}, {}};
    auto reason = recovery_ ? FullReason::recovery : force_ ? FullReason::requested :
        scan.full ? FullReason::stale : FullReason::count;
    scan.preserve_workspace = !scan.full;
    for (const auto& e : queue_.events) {
        if (e.kind == Kind::create || e.kind == Kind::destroy) scan.barriers.insert(e.key);
        scan.preserve_workspace &= e.kind == Kind::location || e.kind == Kind::moveEnd ||
            e.kind == Kind::reorder || e.kind == Kind::state;
        if (!scan.full) {
            if (e.kind == Kind::create || e.kind == Kind::destroy) reason = FullReason::lifecycle;
            else if (e.kind == Kind::foreground || e.kind == Kind::app_activation) reason = FullReason::foreground;
            else if (e.kind == Kind::desktop) reason = FullReason::desktop;
            else if (e.kind == Kind::minimize || e.kind == Kind::restore) reason = FullReason::placement;
            else if (!registry_.contains(e.key)) reason = FullReason::unknown_key;
            scan.full = reason != FullReason::count;
        }
        if (!scan.full) scan.keys.insert(e.key);
    }
    if (!scan.full) {
        size_t previous{};
        do {
            previous = scan.keys.size();
            for (const auto& [key, row] : registry_) {
                const auto owner = row.facts.owner.value_or(0);
                if (owner && scan.keys.contains(key) && registry_.contains(owner)) scan.keys.insert(owner);
                if (owner && scan.keys.contains(owner)) scan.keys.insert(key);
            }
        } while (scan.keys.size() <= 64 && scan.keys.size() != previous);
        scan.full = scan.keys.size() > 64;
        if (scan.full) reason = FullReason::group_limit;
    }
    queue_.events.clear();
    queue_.overflow = false;
    queue_.barrier = true;
    force_ = false;
    if (scan.full) {
        ++status_.counters.full;
        ++status_.counters.full_reasons[static_cast<size_t>(reason)];
        scan.preserve_workspace = false;
    }
    else ++status_.counters.incremental;
    if (scan.recovery) ++status_.counters.resyncs;
    for (auto key : scan.barriers) if (auto it = registry_.find(key); it != registry_.end()) {
        it->second.token = {};
        it->second.present = false;
        it->second.facts = {};
    }
    if (!scan.preserve_workspace) invalidate_membership();
    if (scan.recovery) publish(now);
    return scan;
}

bool State::increment_valid(const Scan& scan, const Inventory& inventory) const {
    if (!inventory.complete || inventory.foreground != focus_ || inventory.rows.size() != scan.keys.size())
        return false;
    for (const auto& [key, facts] : inventory.rows) {
        const auto it = registry_.find(key);
        if (!scan.keys.contains(key) || it == registry_.end() || !it->second.present ||
            facts.access != it->second.facts.access || facts.access == Access::unstable ||
            (facts.access == Access::known && (!facts.fingerprint.complete() ||
                it->second.facts.fingerprint != facts.fingerprint || it->second.facts.owner != facts.owner)))
            return false;
    }
    return true;
}

bool State::commit(const Scan& scan, Inventory inventory, Tick now, std::chrono::microseconds elapsed) {
    scanning_ = false;
    if (!readable_ || scan.epoch != status_.epoch) return false;
    if (scan.admission != queue_.received || scan.topology != status_.topology || force_ ||
        (!scan.full && !increment_valid(scan, inventory))) {
        // A rejected delta cannot hide a witnessed disappearance or fingerprint break.
        for (const auto key : scan.keys) {
            auto old = registry_.find(key);
            auto next = inventory.rows.find(key);
            if (old != registry_.end() && (next == inventory.rows.end() ||
                next->second.access != Access::known ||
                next->second.fingerprint != old->second.facts.fingerprint)) {
                old->second = {};
            }
        }
        invalidate_membership();
        force_ = true;
        ++status_.counters.abandoned;
        status_.freshness = Freshness::stale;
        if (queue_.overflow) { break_identity(); recovery_ = true; }
        publish(now);
        return false;
    }
    if (scan.topology_read) {
        std::ranges::sort(inventory.monitors, {}, &MonitorReading::key);
        if (topology_ != inventory.monitors) ++status_.topology;
        std::map<std::wstring, Id> ids;
        for (const auto& display : inventory.monitors) {
            auto old = monitor_ids_.find(display.key);
            ids.emplace(display.key, old == monitor_ids_.end() ? ++monitor_serial_ : old->second);
        }
        topology_ = std::move(inventory.monitors);
        monitor_ids_ = std::move(ids);
        topology_dirty_ = false;
        status_.monitor_freshness = inventory.monitors_complete ? Freshness::current : Freshness::degraded;
    }

    if (scan.full) {
        for (auto it = registry_.begin(); it != registry_.end();) {
            if (inventory.rows.contains(it->first)) ++it;
            else if (inventory.complete) it = registry_.erase(it);
            else { it->second.present = false; ++it; }
        }
    }
    const bool preserve = scan.preserve_workspace && std::ranges::all_of(inventory.rows, [&](const auto& entry) {
        return same_workspace_inputs(entry.second, registry_.at(entry.first).facts);
    });
    if (scan.preserve_workspace && !preserve) invalidate_membership();
    if (preserve && attempted_inventory_ == status_.inventory) ++attempted_inventory_;
    for (auto& [key, facts] : inventory.rows) {
        if (!registry_.contains(key) && registry_.size() >= inventory_limit) {
            inventory.complete = false;
            continue;
        }
        const bool existed = registry_.contains(key);
        auto& row = registry_[key];
        ++status_.counters.access_reads[static_cast<size_t>(facts.access)];
        const bool same = row.present && row.token.instance && facts.access == Access::known &&
            facts.fingerprint.complete() && row.facts.access == Access::known &&
            row.facts.fingerprint == facts.fingerprint;
        if (facts.access != Access::known || !facts.fingerprint.complete()) {
            if (row.token.instance) {
                ++status_.identity_generation;
                ++status_.counters.identities[static_cast<size_t>(IdentityChange::revoked)];
            }
            row.token = {};
        } else if (!same) {
            const auto reason = !existed ? IdentityChange::new_key :
                row.token.instance && row.facts.fingerprint != facts.fingerprint ?
                    IdentityChange::fingerprint : IdentityChange::renewed;
            ++status_.counters.identities[static_cast<size_t>(reason)];
            row.token = {status_.epoch, ++status_.identity_generation, ++serial_};
        }
        row.present = facts.access != Access::unstable;
        row.facts = std::move(facts);
    }
    focus_ = inventory.foreground;
    ++status_.inventory;
    if (preserve && status_.workspace_observation)
        status_.workspace_observation->inventory = status_.inventory;
    if (scan.full && inventory.complete) recovery_ = false;
    status_.freshness = inventory.complete && !recovery_ ? Freshness::current : Freshness::degraded;
    status_.session = status_.safe ? Session::safe :
        (status_.freshness == Freshness::current && status_.monitor_freshness == Freshness::current &&
            status_.events == Capability::available ? Session::active : Session::degraded);
    status_.native_error = inventory.error;
    status_.reconcile_time = elapsed;
    publish(now);
    return true;
}

std::optional<WorkspaceJob> State::workspace_job(Tick now, std::span<const Token> priority) {
    if (!workspace_enabled_ || !readable_ || pending() || scanning_ || recovery_ || request_ ||
        status_.freshness != Freshness::current || attempted_inventory_ == status_.inventory) return {};
    attempted_inventory_ = status_.inventory;
    WorkspaceJob job{{++next_request_, status_.inventory, status_.epoch, status_.topology,
                      status_.provider_generation}, {}, now + std::chrono::seconds(2)};
    const auto eligible = [](const Record& row) {
        return row.present && row.facts.access == Access::known && row.facts.fingerprint.complete() &&
            !row.facts.own && !row.facts.auxiliary;
    };
    const auto append = [&](NativeKey key, const Record& row) {
        job.targets.push_back({key, row.token, row.facts.fingerprint});
        requested_targets_.emplace(row.token.instance, row.token);
    };
    for (const auto token : priority) {
        if (job.targets.size() == workspace_limit) break;
        const auto row = std::ranges::find_if(registry_, [&](const auto& entry) { return entry.second.token == token; });
        if (row != registry_.end() && eligible(row->second) && !requested_targets_.contains(token.instance))
            append(row->first, row->second);
    }
    const auto append_scope = [&](bool prefer_cards) {
        for (const auto& [key, row] : registry_) {
            if (!eligible(row) || requested_targets_.contains(row.token.instance)) continue;
            if (prefer_cards && !shell_cloaked_placeholder(row.facts) &&
                eligibility(row.facts) != Eligibility::candidate &&
                eligibility(row.facts) != Eligibility::owned) continue;
            if (job.targets.size() == workspace_limit) { job.partial = true; return; }
            append(key, row);
        }
    };
    // Keep pilot priority and the existing bound. Give the observed cards
    // a chance before incidental windows consume the remaining budget.
    append_scope(true);
    if (!job.partial) append_scope(false);
    request_ = job.stamp;
    scope_partial_ = job.partial;
    deadline_ = job.deadline;
    status_.provider = Provider::pending;
    publish(now);
    return job;
}

bool State::workspace_result(WorkspaceResult result, Tick now) {
    expire_workspace(now);
    if (!request_ || *request_ != result.stamp || pending() || scanning_ || !readable_) {
        if (request_ && *request_ == result.stamp) {
            invalidate_membership();
            attempted_inventory_ = 0;
        }
        ++status_.counters.discarded;
        publish(now);
        return false;
    }
    request_.reset();
    std::vector<WorkspaceRow> rows;
    const auto eligible = std::exchange(requested_targets_, {});
    bool partial = scope_partial_ || result.partial || result.rows.size() != eligible.size();
    std::map<Id, size_t> row_indices;
    for (const auto& value : result.rows) {
        const auto it = eligible.find(value.token.instance);
        if (it == eligible.end() || it->second != value.token) {
            ++status_.counters.discarded;
            partial = true;
            continue;
        }
        const auto [index, unique] = row_indices.try_emplace(value.token.instance, rows.size());
        if (unique) rows.push_back(value);
        else {
            rows[index->second].reading.inconsistent = true;
            ++status_.counters.discarded;
            partial = true;
        }
    }
    workspace::check_coherence(rows);
    std::map<Id, workspace::Reading> accepted;
    for (const auto& item : rows) {
        const auto& r = item.reading;
        accepted.emplace(item.token.instance, r);
        partial |= !r.guid || !r.current || r.denied || r.inconsistent;
    }
    if (result.available) {
        groups_.update(rows);
        membership_ = std::move(accepted);
        status_.workspace_observation = result.stamp;
        // A preserving delta can advance inventory while this job is in flight.
        status_.workspace_observation->inventory = status_.inventory;
    } else {
        invalidate_membership();
    }
    status_.provider = result.available ? (partial ? Provider::partial : Provider::ready) : Provider::unavailable;
    status_.workspace_freshness = result.available ? (partial ? Freshness::degraded : Freshness::current)
        : Freshness::stale;
    status_.provider_error = result.error;
    status_.provider_time = result.elapsed;
    publish(now);
    return true;
}

bool State::expire_workspace(Tick now) {
    if (!request_ || now < deadline_) return false;
    quarantine_workspace(now);
    return true;
}

void State::quarantine_workspace(Tick now) {
    invalidate_membership();
    status_.workspace_freshness = Freshness::stale;
    workspace_enabled_ = false;
    ++status_.provider_generation;
    status_.provider = Provider::quarantined;
    status_.provider_error = static_cast<std::int32_t>(0x800705B4u); // HRESULT_FROM_WIN32(ERROR_TIMEOUT)
    publish(now);
}

void State::publish(Tick now) {
    ++status_.revision;
    status_.updated = now;
    status_.request = request_ ? request_->request : 0;
    status_.awaiting_resync = recovery_;
    status_.observation = !readable_ ? Capability::restricted :
        (status_.freshness == Freshness::current ? Capability::available : Capability::degraded);
    status_.monitors = !readable_ ? Capability::restricted :
        (status_.monitor_freshness == Freshness::current ? Capability::available : Capability::degraded);
    status_.workspaces = !readable_ ? Capability::restricted :
        (status_.provider == Provider::ready ? Capability::available :
        status_.provider == Provider::partial ? Capability::degraded :
        status_.provider == Provider::disabled ? Capability::owner_blocked :
        status_.provider == Provider::unavailable || status_.provider == Provider::quarantined ?
            Capability::unavailable : Capability::unknown);
    status_.counters.received = queue_.received;
    status_.counters.grouped = queue_.merged;
    status_.counters.lost = queue_.lost;
    status_.counters.overflows = queue_.overflows;

    auto next = std::make_shared<Snapshot>(status_);
    if (readable_) {
        const bool observed = next->has_workspace_observation();
        std::map<workspace::WorkspaceId, bool> shown_groups;
        for (const auto& [key, row] : registry_) {
            const auto& f = row.facts;
            WindowView view{};
            view.token = row.token;
            view.access = f.access;
            view.freshness = row.present ? status_.freshness : Freshness::stale;
            view.eligibility = eligibility(f);
            view.protected_preview = row.present && f.protected_preview;
            if (f.access == Access::known) {
                view.fixture = f.fixture && row.present && row.token.instance != 0;
                view.show = f.show;
                view.bounds = f.bounds;
                view.visible = f.visible;
                view.cloaked = f.cloaked;
                view.enabled = f.enabled;
                view.dialog_role = f.dialog_role;
                view.owner_disabled = f.owner_disabled;
                view.dpi = f.dpi;
                if (focus_ && row.present) view.focused = focus_ == key;
                view.owner_known = f.owner.has_value();
                view.has_owner = f.owner.value_or(0) != 0;
                view.shell_cloaked_placeholder = shell_cloaked_placeholder(f);
                if (const auto it = registry_.find(f.owner.value_or(0));
                    row.present && it != registry_.end() && it->second.present &&
                    it->second.facts.access == Access::known && it->second.token.instance)
                    view.owner = it->second.token.instance;
                if (const auto it = monitor_ids_.find(f.monitor_key); it != monitor_ids_.end() &&
                    status_.monitor_freshness == Freshness::current && row.present) view.monitor = it->second;
            }
            if (const auto it = membership_.find(row.token.instance); observed && row.present && it != membership_.end()) {
                view.membership = it->second.membership();
                if (it->second.guid && !it->second.inconsistent && !it->second.denied) {
                    view.guid_observed = true;
                    if (const auto group = groups_.groups().find(*it->second.guid);
                        group != groups_.groups().end() &&
                        (view.membership == workspace::Membership::current || view.membership == workspace::Membership::other)) {
                        view.workspace = group->second;
                        shown_groups[group->second] |= view.membership == workspace::Membership::current;
                    }
                }
            }
            next->windows.push_back(view);
        }
        for (const auto& [id, active] : shown_groups) next->workspace_groups.push_back({id, active});
        for (const auto& m : topology_)
            next->displays.push_back({monitor_ids_.at(m.key), m.bounds, m.work, m.dpi, m.primary});
        std::ranges::stable_sort(next->windows, {}, [](const WindowView& w) {
            return std::pair{!w.fixture, w.token.instance == 0 ? ~Id{} : w.token.instance};
        });
    }
    published_ = std::move(next);
}

} // namespace gwin
