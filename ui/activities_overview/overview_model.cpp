#include "overview_model.hpp"
#include <tuple>

namespace gwin::overview {
namespace {

bool usable(const Rect& r) {
    return r.left < r.right && r.top < r.bottom &&
        std::int64_t{r.right} - r.left <= INT32_MAX && std::int64_t{r.bottom} - r.top <= INT32_MAX;
}

bool usable_display(const MonitorView& m) {
    return m.identity && m.dpi && *m.dpi && usable(m.bounds) && usable(m.work) &&
        m.work.left >= m.bounds.left && m.work.top >= m.bounds.top &&
        m.work.right <= m.bounds.right && m.work.bottom <= m.bounds.bottom;
}

bool intersects(const Rect& a, const Rect& b) {
    return a.left < b.right && a.right > b.left && a.top < b.bottom && a.bottom > b.top;
}

Desktop desktop(bool observed, Freshness freshness, const WindowView& w) {
    if (freshness == Freshness::stale || freshness == Freshness::withheld)
        return Desktop::stale;
    if (!observed || w.freshness != Freshness::current)
        return Desktop::unknown;
    switch (w.membership) {
    case workspace::Membership::current: return Desktop::current;
    case workspace::Membership::other: return w.workspace && w.guid_observed ? Desktop::other : Desktop::unknown;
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
        std::ranges::any_of(s.displays, usable_display) &&
        (s.freshness == Freshness::current || s.freshness == Freshness::degraded) &&
        (s.session == Session::active || s.session == Session::degraded || s.session == Session::safe);
}

bool Model::open(const Snapshot& s, Id monitor, bool show_protected, bool fixtures_only) {
    if (lifecycle_ != Lifecycle::closed || !can_open(s)) return false;
    auto ordered = s.displays;
    std::ranges::sort(ordered, {}, [](const MonitorView& m) {
        return std::tuple{m.bounds.top, m.bounds.left, !m.primary, m.identity};
    });
    std::map<Id, Id> surfaces;
    std::vector<MonitorView> displays;
    for (const auto& display : ordered) {
        if (!usable_display(display)) continue;
        const auto clone = std::ranges::find(displays, display.bounds, &MonitorView::bounds);
        if (clone != displays.end() && (clone->work != display.work || clone->dpi != display.dpi)) return false;
        if (!surfaces.emplace(display.identity, clone == displays.end() ? display.identity : clone->identity).second)
            return false;
        if (clone == displays.end()) displays.push_back(display);
    }
    if (!surfaces.contains(monitor)) return false;
    monitor_ = surfaces.at(monitor);
    surface_ids_ = std::move(surfaces);
    displays_ = std::move(displays);
    topology_reading_ = s.displays;
    ++generation_;
    lifecycle_ = Lifecycle::opening;
    epoch_ = s.epoch;
    topology_ = s.topology;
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
        s.displays != topology_reading_ || (s.session != Session::active && s.session != Session::degraded &&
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
    if (provider_ != s.provider_generation) preferred_group_ = {};
    provider_ = s.provider_generation;
    workspace_provider_ = s.provider;
    const bool observed = s.has_workspace_observation();
    workspace_freshness_ = !observed && (s.provider == Provider::ready || s.provider == Provider::partial)
        ? Freshness::stale : s.workspace_freshness;

    std::map<Id, size_t> occurrence;
    for (const auto& w : s.windows)
        if (w.token.instance) ++occurrence[w.token.instance];
    const auto identified = [&](const WindowView& w) {
        return w.token.instance && w.token.epoch == s.epoch && w.token.generation &&
            w.token.generation <= s.identity_generation && occurrence.at(w.token.instance) == 1;
    };

    groups_.clear();
    groups_.push_back({{}, false});
    GroupKey active;
    if (observed) {
        for (const auto& group : s.workspace_groups) {
            const GroupKey key{GroupKind::observed, group.id};
            groups_.push_back({key, group.active});
            if (group.active) active = key;
        }
        if (!active.id && std::ranges::any_of(s.windows, [&](const WindowView& w) {
            return identified(w) && w.access == Access::known && !w.guid_observed &&
                desktop(observed, workspace_freshness_, w) == Desktop::current;
        })) {
            active = {GroupKind::current_without_id};
            groups_.insert(groups_.begin() + 1, {active, true});
        }
    }
    const auto next_group = std::ranges::find(groups_, preferred_group_, &Group::key) == groups_.end()
        ? GroupKey{} : preferred_group_;
    if (observed || s.provider == Provider::unavailable || s.provider == Provider::quarantined ||
        s.provider == Provider::disabled) preferred_group_ = next_group;
    if (selected_group_ != next_group) selection_.reset();
    selected_group_ = next_group;

    cards_.clear();
    if (s.freshness == Freshness::current || s.freshness == Freshness::degraded) {
        for (const auto& w : s.windows) {
            if (selected_group_.kind == GroupKind::local && show_protected_ &&
                w.protected_preview && w.access == Access::restricted &&
                w.freshness == Freshness::current) {
                Card card{};
                card.visual = Visual::protected_window;
                cards_[monitor_].push_back(card);
                continue;
            }
            if ((fixtures_only_ && !w.fixture) ||
                (w.token.instance && occurrence.at(w.token.instance) > 1) ||
                (w.freshness != Freshness::current && w.freshness != Freshness::degraded))
                continue;
            const bool current = s.freshness == Freshness::current && w.freshness == Freshness::current &&
                !s.awaiting_resync;
            const bool has_identity = identified(w);
            const auto membership = has_identity ? desktop(observed, workspace_freshness_, w) : Desktop::unknown;
            const bool other = membership == Desktop::other;
            if (other) {
                if (!w.workspace || selected_group_ != GroupKey{GroupKind::observed, *w.workspace} ||
                    selected_group_ == active || !current || w.access != Access::known || w.protected_preview ||
                    w.visible != true || !w.owner_known || w.has_owner ||
                    !((w.shell_cloaked_placeholder && w.eligibility == Eligibility::cloaked && w.cloaked == true) ||
                      (eligible(w) && w.eligibility == Eligibility::candidate)))
                    continue;
            } else if (!eligible(w) ||
                (selected_group_.kind != GroupKind::local &&
                    (membership != Desktop::current || selected_group_ != active ||
                     (w.workspace && active.id != *w.workspace)))) continue;

            auto surface = current && has_identity && w.monitor ? surface_for(*w.monitor) : Id{};
            if (surface && w.show != Show::minimized && w.bounds) {
                const auto display = std::ranges::find(displays_, surface, &MonitorView::identity);
                if (!usable(*w.bounds) || !intersects(display->bounds, *w.bounds)) surface = 0;
            }
            cards_[surface ? surface : monitor_].push_back({
                has_identity ? w.token : Token{}, w.freshness, w.eligibility, w.show,
                other ? std::nullopt : w.bounds, surface ? std::optional{surface} : std::nullopt,
                has_identity ? w.owner : std::nullopt,
                w.has_owner, w.dialog_role == true, w.owner_disabled == true, w.enabled == false, w.fixture,
                membership, w.show == Show::minimized ? Visual::minimized :
                    current && has_identity && w.show != Show::unknown ? Visual::placeholder : Visual::uncertain,
                current && has_identity && !other});
        }
    }
    bool selected = false;
    for (auto& [id, cards] : cards_) {
        std::ranges::stable_sort(cards, {}, [](const Card& c) {
            return c.token.instance ? c.token.instance : ~Id{};
        });
        selected |= std::ranges::any_of(cards, [&](const Card& c) {
            return c.selectable && c.token == selection_;
        });
    }
    if (!selected) selection_.reset();
}

Id Model::surface_for(Id observed) const {
    const auto found = surface_ids_.find(observed);
    return found == surface_ids_.end() ? Id{} : found->second;
}

std::span<const Card> Model::cards(Id surface) const {
    const auto found = cards_.find(surface);
    return found == cards_.end() ? std::span<const Card>{} : std::span<const Card>{found->second};
}

bool Model::select(Token token, Id generation) {
    if (lifecycle_ != Lifecycle::visible || generation != generation_) return false;
    for (const auto& [id, cards] : cards_) {
        if (std::ranges::any_of(cards, [&](const Card& c) { return c.selectable && c.token == token; })) {
            selection_ = token;
            return true;
        }
    }
    return false;
}

bool Model::select_group(GroupKey key, const Snapshot& s) {
    if (lifecycle_ != Lifecycle::visible || s.revision != revision_ || key == selected_group_ ||
        std::ranges::find(groups_, key, &Group::key) == groups_.end()) return false;
    preferred_group_ = key;
    project(s);
    return true;
}

bool Model::dismiss_for_foreground(Foreground foreground) {
    if (lifecycle_ != Lifecycle::visible) return false;
    if (foreground == Foreground::session) had_foreground_ = true;
    return had_foreground_ && foreground == Foreground::outside;
}

void Model::retire(Lifecycle next) {
    if (lifecycle_ != Lifecycle::opening && lifecycle_ != Lifecycle::visible) return;
    lifecycle_ = next;
    had_foreground_ = false;
    selection_.reset();
    groups_.clear();
    selected_group_ = preferred_group_ = {};
    workspace_provider_ = {};
    workspace_freshness_ = {};
    cards_.clear();
    topology_reading_.clear();
    displays_.clear();
    surface_ids_.clear();
}

void Model::revoke() { retire(Lifecycle::revoking); }
void Model::close() { retire(Lifecycle::closing); }
void Model::finish() {
    if (lifecycle_ == Lifecycle::closing || lifecycle_ == Lifecycle::revoking)
        lifecycle_ = Lifecycle::closed;
}

} // namespace gwin::overview
