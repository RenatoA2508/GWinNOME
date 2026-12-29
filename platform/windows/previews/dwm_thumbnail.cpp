#include "dwm_thumbnail.hpp"
#include "../observation.hpp"

namespace gwin::windows {
namespace {
using previews::Status;

Tick now() { return std::chrono::steady_clock::now(); }
auto elapsed(Tick start) { return std::chrono::duration_cast<std::chrono::microseconds>(now() - start); }

DWM_THUMBNAIL_PROPERTIES visibility(bool visible) {
    DWM_THUMBNAIL_PROPERTIES properties{};
    properties.dwFlags = DWM_TNP_VISIBLE;
    properties.fVisible = visible ? TRUE : FALSE;
    return properties;
}
}

DwmPreviews::Thumbnail::~Thumbnail() {
    if (handle) DwmUnregisterThumbnail(handle);
}

DwmPreviews::~DwmPreviews() { clear(); }

bool DwmPreviews::begin(HWND destination, previews::Stamp stamp, previews::Lease lease) {
    if (destination_ || quarantine_ || !stamp.generation ||
        !lease.can_attach(now(), metrics_.active, metrics_.uncertain) || GetForegroundWindow() != destination)
        return false;
    destination_ = destination;
    if (!destination_valid()) {
        destination_ = nullptr;
        return false;
    }
    stamp_ = stamp;
    if (lease.opened != lease_.opened) {
        metrics_.first_link = {};
        started_ = lease.opened;
    }
    lease_ = lease;
    return true;
}

bool DwmPreviews::destination_valid() const {
    DWORD pid{};
    return destination_ && GetWindowThreadProcessId(destination_, &pid) == GetCurrentThreadId() &&
        pid == GetCurrentProcessId() && GetAncestor(destination_, GA_ROOT) == destination_;
}

void DwmPreviews::count() {
    metrics_.active = std::ranges::count_if(relations_, [](const auto& relation) {
        return relation.thumbnail.handle && relation.linked && !relation.uncertain;
    });
    metrics_.uncertain = std::ranges::count_if(relations_, &Relation::uncertain);
    metrics_.peak = std::max(metrics_.peak, metrics_.active + metrics_.uncertain);
}

bool DwmPreviews::retire(Relation& relation) {
    if (!relation.thumbnail.handle) return true;
    const auto start = now();
    if (relation.linked || relation.uncertain) {
        const auto hidden = visibility(false);
        if (FAILED(DwmUpdateThumbnailProperties(relation.thumbnail.handle, &hidden))) ++metrics_.errors;
    }
    auto result = DwmUnregisterThumbnail(relation.thumbnail.handle);
    if (FAILED(result) && result != E_INVALIDARG) {
        ++metrics_.errors;
        ++metrics_.retries;
        result = DwmUnregisterThumbnail(relation.thumbnail.handle);
    }
    metrics_.removal_time += elapsed(start);
    relation.linked = false;
    if (SUCCEEDED(result) || result == E_INVALIDARG) {
        if (result == E_INVALIDARG) ++metrics_.invalidated;
        else ++metrics_.removals;
        relation.thumbnail.handle = nullptr;
        relation.uncertain = false;
        relation.destination = {};
    } else {
        ++metrics_.errors;
        relation.uncertain = true;
        quarantine_ = true;
    }
    return !relation.uncertain;
}

bool DwmPreviews::clear() {
    bool clean = true;
    for (auto& relation : relations_) clean &= retire(relation);
    count();
    return clean;
}

bool DwmPreviews::end() {
    const bool clean = clear();
    destination_ = nullptr;
    stamp_ = {};
    return clean; // Preserve uncertain handles and keep the transport quarantined.
}

bool DwmPreviews::admitted(const State& state, NativeKey key, Kind kind) {
    if (!destination_) return true;
    if (kind == Kind::desktop || !PreviewSource::continuous(state)) return clear();
    if (!previews::invalidates_source(kind)) return true;
    bool clean = true;
    for (auto& relation : relations_) if (relation.key == key) clean &= retire(relation);
    count();
    return clean;
}

bool DwmPreviews::render(const State& state, Relation& relation, const PreviewSource::Observation& source,
                        const previews::Request& request) {
    if (!relation.thumbnail.handle) {
        const auto start = now();
        const auto result = registration_fault_ ? E_FAIL :
            DwmRegisterThumbnail(destination_, reinterpret_cast<HWND>(source.key), &relation.thumbnail.handle);
        metrics_.registration_time += elapsed(start);
        if (FAILED(result) || !relation.thumbnail.handle) return false;
        ++metrics_.registrations;
        relation.token = request.token;
        relation.key = source.key;
    }

    SIZE size{};
    if (FAILED(DwmQueryThumbnailSourceSize(relation.thumbnail.handle, &size))) return false;
    const auto fitted = previews::fit(request.content, static_cast<int>(size.cx), static_cast<int>(size.cy));
    if (!fitted) return false;
    if (relation.linked && relation.destination == *fitted) return true;
    // Recheck the source between creating a hidden relationship and making it visible.
    const auto latest = PreviewSource::resolve(state, request.token);
    if (!latest || latest->key != source.key || latest->fingerprint != source.fingerprint ||
        PreviewSource::verify(*latest) != Status::eligible || !destination_valid() ||
        GetForegroundWindow() != destination_ || !readable_session()) return false;

    auto properties = visibility(true);
    properties.dwFlags |= DWM_TNP_RECTDESTINATION;
    properties.rcDestination = {fitted->left, fitted->top, fitted->right, fitted->bottom};
    const auto start = now();
    const auto result = DwmUpdateThumbnailProperties(relation.thumbnail.handle, &properties);
    metrics_.update_time += elapsed(start);
    if (FAILED(result)) return false;
    ++metrics_.updates;
    if (!metrics_.first_link.count()) metrics_.first_link = elapsed(started_);
    relation.linked = true;
    relation.destination = *fitted;
    return true;
}

bool DwmPreviews::update(const State& state, Id generation, std::span<const previews::Request> requests,
                         Statuses& statuses, bool allow_new) {
    statuses.fill(Status::disabled);
    if (!destination_) return true;
    const auto snapshot = state.snapshot();
    if (quarantine_ || !lease_.permits(now()) || generation != stamp_.generation ||
        !destination_valid() || !IsWindowVisible(destination_) ||
        IsIconic(destination_) || GetForegroundWindow() != destination_ ||
        !previews::current(*snapshot, stamp_) || !PreviewSource::continuous(state) ||
        !readable_session()) return clear();

    RECT client{};
    if (!GetClientRect(destination_, &client)) return clear();
    statuses.fill(Status::unavailable);
    const auto count_requests = std::min(requests.size(), statuses.size());
    std::array<std::optional<PreviewSource::Observation>, previews::relation_limit> sources{};
    for (size_t i = 0; i < count_requests; ++i) {
        const auto& request = requests[i];
        if (request.content.left < 0 || request.content.top < 0 ||
            request.content.right > client.right || request.content.bottom > client.bottom ||
            request.content.right <= request.content.left || request.content.bottom <= request.content.top) continue;
        const auto row = std::ranges::find(snapshot->windows, request.token, &WindowView::token);
        if (row == snapshot->windows.end()) {
            statuses[i] = request.token.instance ? Status::stale : Status::identity;
            continue;
        }
        if (fixtures_only_ && !row->fixture) continue;
        statuses[i] = previews::eligible(*snapshot, *row, stamp_);
        if (statuses[i] != Status::eligible) continue;
        auto source = PreviewSource::resolve(state, request.token);
        statuses[i] = source ? PreviewSource::verify(*source) : Status::stale;
        if (statuses[i] == Status::eligible) sources[i] = source;
    }

    // Retire a prior page or an ineligible source before consuming any free slots.
    bool clean = true;
    for (auto& relation : relations_) {
        if (!relation.thumbnail.handle) continue;
        bool keep = false;
        for (size_t i = 0; i < count_requests; ++i) {
            if (sources[i] && requests[i].token == relation.token && sources[i]->key == relation.key) {
                keep = true;
                break;
            }
        }
        if (!keep) clean &= retire(relation);
    }
    if (!clean) { count(); return false; }

    for (size_t i = 0; i < count_requests; ++i) {
        if (!sources[i]) continue;
        const auto& request = requests[i];
        auto relation = std::ranges::find_if(relations_, [&](const auto& item) {
            return item.thumbnail.handle && item.token == request.token;
        });
        if (relation == relations_.end()) {
            if (!allow_new) { statuses[i] = Status::unavailable; continue; }
            relation = std::ranges::find_if(relations_, [](const auto& item) { return !item.thumbnail.handle; });
        }
        if (relation == relations_.end()) { statuses[i] = Status::limit; continue; }
        if (!render(state, *relation, *sources[i], request)) {
            ++metrics_.errors;
            statuses[i] = Status::error;
            if (!retire(*relation)) { count(); return false; }
        } else statuses[i] = Status::linked;
    }
    count();
    return true;
}

} // namespace gwin::windows
