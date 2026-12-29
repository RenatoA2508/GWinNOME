#include "interaction.hpp"

namespace gwin::interaction {

Context context(const Snapshot& snapshot, Id opening, Power power, bool session_readable) {
    return {{snapshot.epoch, snapshot.identity_generation, opening, snapshot.topology, snapshot.inventory,
             snapshot.provider_generation, snapshot.request, snapshot.provider, snapshot.workspace_freshness}, power, session_readable};
}

Reason surface_context(const Snapshot& snapshot, const Context& value) {
    if (snapshot.session == Session::suspended) return Reason::power;
    if (!value.session_readable || snapshot.safe || snapshot.session == Session::blocked ||
        snapshot.session == Session::safe || snapshot.session == Session::stopping ||
        snapshot.session_watch != Capability::available) return Reason::session;
    if (value.power != Power::on) return Reason::power;
    if (!value.stamp.opening || snapshot.monitor_freshness != Freshness::current) return Reason::topology;
    if (snapshot.session != Session::active || snapshot.events != Capability::available ||
        snapshot.freshness != Freshness::current || snapshot.awaiting_resync) return Reason::inventory;
    if (value.stamp != context(snapshot, value.stamp.opening, value.power, value.session_readable).stamp)
        return Reason::context_changed;
    return Reason::ready;
}

Reason candidate(const Snapshot& snapshot, const Context& value, std::optional<Token> token, Reason native) {
    const auto observed = observed_candidate(snapshot, value, token);
    if (observed != Reason::ready) return observed;
    return native == Reason::ready ? desktop(snapshot, token) : native;
}

Reason observed_candidate(const Snapshot& snapshot, const Context& value, std::optional<Token> token) {
    if (!token) return Reason::no_selection;
    if (!token->instance || !token->generation || !token->epoch) return Reason::unknown_identity;
    if (token->epoch != snapshot.epoch) return Reason::stale_identity;
    if (const auto status = surface_context(snapshot, value); status != Reason::ready) return status;
    const auto row = std::ranges::find(snapshot.windows, *token, &WindowView::token);
    if (row == snapshot.windows.end()) return Reason::stale_identity;
    if (row->freshness != Freshness::current) return Reason::stale_identity;
    if (row->protected_preview) return Reason::protected_window;
    if (row->access != Access::known) return Reason::restricted;
    if (row->show == Show::minimized) return Reason::minimized;
    if (row->enabled != true || row->dialog_role != false || !row->owner_known || row->has_owner)
        return Reason::modality;
    if (!row->monitor || std::ranges::find(snapshot.displays, *row->monitor, &MonitorView::identity)
                            == snapshot.displays.end()) return Reason::topology;
    if ((row->show != Show::normal && row->show != Show::maximized) ||
        row->eligibility != Eligibility::candidate || row->visible != true || row->cloaked != false)
        return Reason::unavailable;
    return Reason::ready;
}

Reason desktop(const Snapshot& snapshot, std::optional<Token> token) {
    if (!token) return Reason::no_selection;
    const auto row = std::ranges::find(snapshot.windows, *token, &WindowView::token);
    if (row == snapshot.windows.end()) return Reason::stale_identity;
    if (snapshot.freshness != Freshness::current || row->freshness != Freshness::current ||
        snapshot.workspace_freshness != Freshness::current || snapshot.provider != Provider::ready ||
        !row->guid_observed || !row->workspace) return Reason::desktop_unknown;
    if (row->membership == workspace::Membership::other) return Reason::other_desktop;
    if (row->membership != workspace::Membership::current) return Reason::desktop_unknown;
    return Reason::ready;
}

Reason fixture_desktop(const Snapshot& snapshot, std::optional<Token> token) {
    // A completed partial publication can contain a coherent reading for this
    // exact row. Preserve the aggregate degraded status and reject pending work.
    if (snapshot.provider != Provider::partial) return desktop(snapshot, token);
    if (!token) return Reason::no_selection;
    const auto row = std::ranges::find(snapshot.windows, *token, &WindowView::token);
    if (row == snapshot.windows.end()) return Reason::stale_identity;
    if (snapshot.request || snapshot.freshness != Freshness::current ||
        snapshot.workspace_freshness != Freshness::degraded || row->freshness != Freshness::current ||
        !row->guid_observed || !row->workspace) return Reason::desktop_unknown;
    if (row->membership == workspace::Membership::other) return Reason::other_desktop;
    return row->membership == workspace::Membership::current ? Reason::ready : Reason::desktop_unknown;
}

std::optional<Intent> Gate::record(const Snapshot& snapshot, const Context& value,
                                   std::optional<Token> token, Tick now, Reason* admission,
                                   std::chrono::milliseconds lifetime) {
    if (pending_) revoke();
    const auto reject = [admission](Reason reason) -> std::optional<Intent> {
        if (admission) *admission = reason;
        return {};
    };
    if (!token) return reject(Reason::no_selection);
    if (const auto status = surface_context(snapshot, value); status != Reason::ready) return reject(status);
    if (token->epoch != snapshot.epoch) return reject(Reason::stale_identity);
    if (!token->instance || !token->generation) return reject(Reason::unknown_identity);
    const auto row = std::ranges::find(snapshot.windows, *token, &WindowView::token);
    if (row == snapshot.windows.end() || row->freshness != Freshness::current) return reject(Reason::stale_identity);
    pending_ = Intent{++next_, revocation_, *token, value.stamp, now + lifetime};
    if (admission) *admission = Reason::ready;
    return pending_;
}

Reason Gate::validity(const Intent& intent, const Snapshot& snapshot, const Context& value,
                      std::optional<Token> selection, Tick now) const {
    if (intent.revocation != revocation_) return Reason::context_changed;
    if (now >= intent.until) return Reason::expired;
    if (!pending_ || intent != *pending_) return Reason::consumed;
    if (const auto status = surface_context(snapshot, value); status != Reason::ready) return status;
    // A complete reconciliation may advance the inventory counter while
    // preserving the target and every authority-relevant generation.
    auto current = value.stamp;
    current.inventory = intent.stamp.inventory;
    if (intent.target != selection || intent.stamp != current) return Reason::context_changed;
    const auto row = std::ranges::find(snapshot.windows, intent.target, &WindowView::token);
    if (row == snapshot.windows.end() || row->freshness != Freshness::current) return Reason::stale_identity;
    return Reason::ready;
}

bool Gate::consume(const Intent& intent, const Snapshot& snapshot, const Context& value,
                   std::optional<Token> selection, Tick now) {
    if (validity(intent, snapshot, value, selection, now) != Reason::ready) return false;
    pending_.reset();
    return true;
}

bool Gate::revoke() {
    ++revocation_;
    const bool had_pending = pending_.has_value();
    pending_.reset();
    return had_pending;
}

} // namespace gwin::interaction
