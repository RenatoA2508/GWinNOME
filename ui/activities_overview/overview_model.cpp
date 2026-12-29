#include "overview_model.hpp"

namespace gwin::overview {
namespace {

bool has_monitor(const Snapshot& s, Id monitor) {
    return monitor && std::ranges::find(s.displays, monitor, &MonitorView::identity) != s.displays.end();
}

Desktop desktop(const Snapshot& s, const WindowView& w) {
    if (s.workspace_freshness == Freshness::stale || s.workspace_freshness == Freshness::withheld)
        return Desktop::stale;
    const bool correlated =
        (s.workspace_freshness == Freshness::current && s.provider == Provider::ready) ||
        (s.workspace_freshness == Freshness::degraded && s.provider == Provider::partial);
    if (!correlated || s.freshness != Freshness::current || w.freshness != Freshness::current)
        return Desktop::unknown;
    switch (w.membership) {
    case workspace::Membership::current: return Desktop::current;
    case workspace::Membership::other: return Desktop::other;
    case workspace::Membership::denied: return Desktop::restricted;
    case workspace::Membership::inconsistent: return Desktop::inconsistent;
    default: return Desktop::unknown;
    }
}

bool eligible(const WindowView& w) {
    return w.access == Access::known && w.visible == true && w.cloaked == false &&
        (w.eligibility == Eligibility::candidate || w.eligibility == Eligibility::owned);
}

} // namespace

bool can_open(const Snapshot& s) {
    return s.inventory && s.monitor_freshness == Freshness::current &&
        (s.freshness == Freshness::current || s.freshness == Freshness::degraded) &&
        (s.session == Session::active || s.session == Session::degraded || s.session == Session::safe);
}

bool Model::open(const Snapshot& s, Id monitor, bool show_protected, bool fixtures_only) {
    if (lifecycle_ != Lifecycle::closed || !can_open(s) || !has_monitor(s, monitor)) return false;
    ++generation_;
    lifecycle_ = Lifecycle::opening;
    epoch_ = s.epoch;
    topology_ = s.topology;
    monitor_ = monitor;
    show_protected_ = show_protected;
    fixtures_only_ = fixtures_only;
    project(s);
    return true;
}

bool Model::show(Id generation) {
    if (lifecycle_ != Lifecycle::opening || generation != generation_) return false;
    lifecycle_ = Lifecycle::visible;
    return true;
}

bool Model::update(const Snapshot& s) {
    if ((lifecycle_ != Lifecycle::visible && lifecycle_ != Lifecycle::opening) ||
        s.revision <= revision_) return false;
    if (s.epoch != epoch_ || s.topology != topology_ || s.monitor_freshness != Freshness::current ||
        !has_monitor(s, monitor_) || (s.session != Session::active && s.session != Session::degraded &&
                                    s.session != Session::safe)) {
        revoke();
        return true;
    }
    if (s.provider_generation < provider_) return false;
    project(s);
    return true;
}

void Model::project(const Snapshot& s) {
    revision_ = s.revision;
    provider_ = s.provider_generation;
    cards_.clear();
    if (s.freshness == Freshness::current || s.freshness == Freshness::degraded) {
        for (const auto& w : s.windows) {
            if (show_protected_ && w.protected_preview && w.access == Access::restricted &&
                w.freshness == Freshness::current) {
                Card card{};
                card.visual = Visual::protected_window;
                cards_.push_back(card);
                continue;
            }
            if ((fixtures_only_ && !w.fixture) || !eligible(w) ||
                (w.freshness != Freshness::current && w.freshness != Freshness::degraded))
                continue;
            const bool current = s.freshness == Freshness::current && w.freshness == Freshness::current &&
                !s.awaiting_resync;
            const bool identified = w.token.instance && w.token.epoch == s.epoch &&
                w.token.generation && w.token.generation <= s.identity_generation;
            cards_.push_back({identified ? w.token : Token{}, w.freshness, w.eligibility, w.show,
                w.bounds, w.monitor, w.owner, w.has_owner, w.dialog_role == true,
                w.owner_disabled == true, w.enabled == false, w.fixture, desktop(s, w),
                w.show == Show::minimized ? Visual::minimized :
                    current && identified && w.show != Show::unknown ? Visual::placeholder : Visual::uncertain,
                current && identified});
        }
    }
    std::ranges::stable_sort(cards_, {}, [](const Card& c) {
        return c.token.instance ? c.token.instance : ~Id{};
    });
    if (selection_ && std::ranges::none_of(cards_, [&](const Card& c) {
        return c.selectable && c.token == *selection_;
    })) selection_.reset();
}

bool Model::select(Token token, Id generation) {
    if (lifecycle_ != Lifecycle::visible || generation != generation_) return false;
    if (std::ranges::none_of(cards_, [&](const Card& c) { return c.selectable && c.token == token; }))
        return false;
    selection_ = token;
    return true;
}

void Model::retire(Lifecycle next) {
    if (lifecycle_ != Lifecycle::opening && lifecycle_ != Lifecycle::visible) return;
    lifecycle_ = next;
    selection_.reset();
    cards_.clear();
}

void Model::revoke() { retire(Lifecycle::revoking); }
void Model::close() { retire(Lifecycle::closing); }
void Model::finish() {
    if (lifecycle_ == Lifecycle::closing || lifecycle_ == Lifecycle::revoking)
        lifecycle_ = Lifecycle::closed;
}

} // namespace gwin::overview
