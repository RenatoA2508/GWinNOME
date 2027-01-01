#include "overview_controller.hpp"
#include "platform/windows/observation.hpp"

namespace gwin::ui {
namespace {
using namespace overview;

Tick now() { return std::chrono::steady_clock::now(); }
auto elapsed(Tick start) { return std::chrono::duration_cast<std::chrono::microseconds>(now() - start); }
Rect rectangle(RECT r) {
    return {static_cast<int>(r.left), static_cast<int>(r.top), static_cast<int>(r.right), static_cast<int>(r.bottom)};
}
} // namespace

OverviewController::~OverviewController() {
    model_.close();
    destroy();
}

bool OverviewController::open(HWND inspector, const Snapshot& snapshot, bool spanish, HWND origin) {
    if (retiring_) return false;
    if (visible()) {
        if (const auto grid = grid_.window()) {
            if (IsIconic(grid)) ShowWindow(grid, SW_RESTORE);
            SetActiveWindow(grid);
            return true;
        }
        if (IsIconic(entry_->host_)) ShowWindow(entry_->host_, SW_RESTORE);
        if (!visible()) return false;
        SetActiveWindow(entry_->host_);
        return visible();
    }
    if (model_.lifecycle() != Lifecycle::closed) return false;
    MONITORINFO info{sizeof(info)};
    const auto native = MonitorFromWindow(origin ? origin : inspector, MONITOR_DEFAULTTONULL);
    if (!native || !GetMonitorInfoW(native, &info)) return false;
    const auto display = std::ranges::find_if(snapshot.displays, [&](const MonitorView& d) {
        return d.bounds == rectangle(info.rcMonitor) && d.work == rectangle(info.rcWork);
    });
    if (display == snapshot.displays.end()) return false;

    const auto start = now();
    const bool fallback = force_fallback_ || snapshot.safe;
    if (!model_.open(snapshot, display->identity, experimental_previews_ && !snapshot.safe, fixtures_only_))
        return false;
    metrics_ = {};
    metrics_.project = elapsed(start);
    lease_ = {start};
    stamp_ = {snapshot.epoch, snapshot.topology, model_.generation()};
    previous_destination_ = 0;
    last_retirement_ = {};
    hosts_.clear();
    entry_ = nullptr;
    const auto entry_id = model_.surface_for(display->identity);
    for (const auto& monitor : model_.displays()) {
        const bool fail = creation_fault_ && hosts_.size() + 1 == model_.displays().size();
        if (fail) creation_fault_ = false;
        auto& host = hosts_.emplace_back(std::make_unique<OverviewHost>(
            *this, monitor, fallback, experimental_previews_ && !fallback, spanish, start, fail));
        if (monitor.identity == entry_id) {
            entry_ = host.get();
            if (!snapshot.safe) host->dash_.emplace();
        }
        if (!host->create(inspector)) {
            metrics_.rolled_back = true;
            revoke();
            return false;
        }
    }
    if (!model_.show(stamp_.generation)) { revoke(); return false; }
    for (const auto& host : hosts_) {
        if (host.get() != entry_) ShowWindow(host->host_, SW_SHOWNOACTIVATE);
        if (!visible()) return false;
    }
    ShowWindow(entry_->host_, SW_SHOWNORMAL);
    if (!visible()) return false;
    for (const auto& host : hosts_) {
        if (!host->placement_current() || !IsWindowVisible(host->host_)) {
            topology_changed();
            return false;
        }
    }
    if (GetActiveWindow() == entry_->host_) entry_->focus_edge(false);
    metrics_.ready = elapsed(start);
    entry_->sync_previews();
    if (!visible()) return false;
    if (entry_->dash_) grid_.begin_overview(inspector, *entry_->dash_);
    for (const auto& host : hosts_) UpdateWindow(host->host_);
    foreground_changed();
    return visible();
}

bool OverviewController::owns_foreground(HWND window) const {
    return window && (window == grid_.window() || std::ranges::any_of(hosts_,
        [window](const auto& host) { return window == host->host_; }));
}

void OverviewController::foreground_changed() {
    if (!visible() || retiring_ || !entry_) return;
    if (owns_foreground(GetForegroundWindow())) model_.dismiss_for_foreground(Foreground::session);
    if (foreground_check_pending_) return;
    foreground_check_pending_ = PostMessageW(entry_->host_, OverviewHost::foreground_check,
                                             model_.generation(), 0) != FALSE;
}

void OverviewController::check_foreground(Id generation) {
    if (generation != model_.generation()) return;
    foreground_check_pending_ = false;
    if (!visible() || retiring_) return;
    if (dash_menu_) return; // TrackPopupMenuEx owns the temporary menu loop.
    const auto foreground = GetForegroundWindow();
    const auto observed = owns_foreground(foreground) ? Foreground::session :
        (foreground && IsWindowVisible(foreground) && !IsIconic(foreground)) ? Foreground::outside :
        Foreground::unknown;
    if (model_.dismiss_for_foreground(observed)) close();
}

void OverviewController::update(const Snapshot& snapshot, bool spanish) {
    if (!visible()) return;
    const auto prior_group = model_.selected_group();
    const auto prior_selection = model_.selection();
    const bool changed = model_.update(snapshot);
    if (model_.lifecycle() == Lifecycle::revoking) {
        if (interaction_ || pilot_) notify(OverviewIntent::closed);
        destroy();
        return;
    }
    const bool group_changed = prior_group != model_.selected_group();
    if ((interaction_ || pilot_) && (group_changed || prior_selection != model_.selection()))
        notify(OverviewIntent::selection_changed);
    if (group_changed && preview_host_) preview_host_->clear_previews();
    if (!visible()) return;
    const bool grid_language_changed = grid_host_ && grid_host_->spanish_ != spanish;
    for (const auto& host : hosts_) {
        const bool language_changed = spanish != host->spanish_;
        if (language_changed) {
            host->spanish_ = spanish;
            host->labels();
        }
        if ((changed || language_changed) && !host->relayout(group_changed ? 0 : host->page_.number)) return;
    }
    if (grid_language_changed) grid_.language(spanish);
}

void OverviewController::revoke() {
    if (visible() && (interaction_ || pilot_)) notify(OverviewIntent::closed);
    model_.revoke();
    destroy();
}

void OverviewController::close() {
    if (visible() && (interaction_ || pilot_)) notify(OverviewIntent::closed);
    model_.close();
    destroy();
}

void OverviewController::destroy() {
    if (retiring_ || model_.lifecycle() == Lifecycle::closed) return;
    retiring_ = true;
    if (dash_menu_) EndMenu();
    const auto start = now();
    grid_.end_overview();
    grid_host_ = nullptr;
    if (preview_host_) unbind_previews(*preview_host_);
    for (const auto& host : hosts_) host->destroy();
    foreground_check_pending_ = false;
    model_.finish();
    metrics_.close = elapsed(start);
    retiring_ = false;
}

void OverviewController::surface_lost() {
    if (visible()) revoke();
}

void OverviewController::topology_changed() {
    notify(OverviewIntent::topology);
}

bool OverviewController::keyboard(MSG& message) {
    if (!visible()) return false;
    if (grid_host_) return grid_.keyboard(message);
    for (const auto& host : hosts_)
        if (host->keyboard(message)) return true;
    return false;
}

void OverviewController::sync_dash() {
    if (!visible() || retiring_ || grid_host_ || !entry_ || !entry_->visible() || !entry_->dash_) return;
    auto& dash = *entry_->dash_;
    if (!dash.icon_pixels()) return;
    auto slots = dash.update(library_, entry_->spanish_);
    grid_.dash_icons(dash.icon_pixels(), std::move(slots));
}

void OverviewController::open_applications(OverviewHost& host, std::wstring_view query) {
    const auto snapshot = state_.snapshot();
    if (grid_host_ || snapshot->safe || !host.available() || !windows::readable_session()) return;
    if (dash_menu_) EndMenu();
    grid_.leave_dash();
    grid_host_ = &host;
    if (interaction_ || pilot_) notify(OverviewIntent::applications);
    if (preview_host_) preview_host_->clear_previews();
    if (!visible()) return;
    for (const auto& surface : hosts_) EnableWindow(surface->host_, FALSE);
    if (!grid_.open(host.host_, host.spanish_, query)) { back_from_applications(); return; }
    if (!query.empty()) SetWindowTextW(host.search_, L"");
}

void OverviewController::back_from_applications() {
    if (!grid_host_) return;
    if (!windows::readable_session()) { revoke(); return; }
    auto& host = *grid_host_;
    const auto focus = grid_.overview_search() ? host.search_ : host.applications_;
    const bool restore_focus = GetActiveWindow() == grid_.window() || GetActiveWindow() == host.host_;
    for (const auto& surface : hosts_) EnableWindow(surface->host_, TRUE);
    grid_.close();
    grid_host_ = nullptr;
    if (visible() && entry_->dash_) grid_.begin_overview(GetWindow(host.host_, GW_OWNER), *entry_->dash_);
    if (restore_focus && visible()) {
        SetActiveWindow(host.host_);
        if (GetActiveWindow() == host.host_) SetFocus(focus);
    }
    if (visible()) host.sync_previews();
}

void OverviewController::assessment(const std::wstring& text) {
    if (!visible() || (!interaction_ && !pilot_)) return;
    for (const auto& host : hosts_) {
        if (host->assessment_text_ == text) continue;
        host->assessment_text_ = text;
        SetWindowTextW(host->assessment_, host->assessment_text_.c_str());
    }
}

void OverviewController::select(OverviewHost& host, size_t slot) {
    if (grid_host_) return;
    const auto prior = model_.selection();
    if (!host.navigable(slot) || !model_.select(host.buttons_[slot].token, model_.generation())) return;
    if ((interaction_ || pilot_) && prior != model_.selection()) notify(OverviewIntent::selection_changed);
    if (GetActiveWindow() == host.host_) host.focus_card(slot);
    for (const auto& surface : hosts_)
        if (!surface->relayout(surface->page_.number)) return;
}

void OverviewController::select_workspace(OverviewHost& host, GroupKey group) {
    if (grid_host_ || !model_.select_group(group, *state_.snapshot())) return;
    if (interaction_ || pilot_) notify(OverviewIntent::selection_changed);
    if (preview_host_) preview_host_->clear_previews();
    if (!visible()) return;
    for (const auto& surface : hosts_)
        if (!surface->relayout(0)) return;
    if (GetActiveWindow() == host.host_) host.focus_workspace();
}

bool OverviewController::activate(OverviewHost& from, OverviewHost& to) {
    if (&from == &to) return true;
    if (GetForegroundWindow() != from.host_ || !to.available()) return false;
    SetActiveWindow(to.host_); // Explicit local keyboard action on an owned top-level window.
    return visible() && GetActiveWindow() == to.host_ && GetForegroundWindow() == to.host_;
}

void OverviewController::navigate(OverviewHost& from, HWND control, Direction direction) {
    const auto origin = from.center(control);
    if (!origin) return;
    struct Target { OverviewHost* host; size_t slot; };
    std::vector<Target> targets;
    std::vector<Point> centers;
    for (const auto& host : hosts_) {
        if (!host->available()) continue;
        for (size_t i = 0; i < host->page_.slots.size(); ++i) {
            if (!host->navigable(i)) continue;
            if (const auto point = host->center(host->buttons_[i].window)) {
                targets.push_back({host.get(), i});
                centers.push_back(*point);
            }
        }
    }
    if (const auto target = overview::navigate(centers, *origin, direction)) {
        const auto [host, slot] = targets[*target];
        if (activate(from, *host)) select(*host, slot);
    }
}

bool OverviewController::tab(OverviewHost& from, HWND control, bool backwards) {
    if (hosts_.size() < 2 || control != from.tab_edge(!backwards)) return false;
    const auto start = std::ranges::find_if(hosts_, [&](const auto& h) { return h.get() == &from; });
    auto index = static_cast<size_t>(start - hosts_.begin());
    for (size_t visited = 1; visited < hosts_.size(); ++visited) {
        index = backwards ? (index + hosts_.size() - 1) % hosts_.size() : (index + 1) % hosts_.size();
        auto& target = *hosts_[index];
        if (!target.available()) continue;
        if (!activate(from, target)) return false;
        target.focus_edge(backwards);
        return true;
    }
    return false;
}

bool OverviewController::bind_previews(OverviewHost& host) {
    if (!visible() || grid_host_ || GetForegroundWindow() != host.host_ || !lease_.permits(now()) ||
        !previews::current(*state_.snapshot(), stamp_) || !windows::readable_session()) return false;
    if (preview_host_ == &host) return true;
    if (preview_host_) {
        preview_host_->clear_previews();
        if (!visible()) return false;
    }
    const auto start = now();
    if (!previews_.begin(host.host_, stamp_, lease_)) return false;
    preview_host_ = &host;
    if (previous_destination_ && previous_destination_ != host.display_.identity) {
        ++metrics_.transfers;
        metrics_.transfer += last_retirement_ + elapsed(start);
    }
    return true;
}

bool OverviewController::unbind_previews(OverviewHost& host) {
    if (preview_host_ != &host) return true;
    const auto start = now();
    const bool clean = previews_.end();
    last_retirement_ = elapsed(start);
    previous_destination_ = host.display_.identity;
    preview_host_ = nullptr;
    return clean;
}

bool OverviewController::updating_previews(OverviewHost& host, std::span<const previews::Request> requests,
                                           windows::DwmPreviews::Statuses& statuses, bool allow_new) {
    return preview_host_ == &host && previews_.update(state_, stamp_.generation, requests, statuses, allow_new);
}

} // namespace gwin::ui
