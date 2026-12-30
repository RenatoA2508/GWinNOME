#include "application_catalog.hpp"

#include <algorithm>
#include <tuple>

namespace gwin::catalog {

std::shared_ptr<const Snapshot> prepare(Generation generation, Coverage coverage, std::vector<Entry> rows) {
    if (coverage == Coverage::unavailable) rows.clear();
    std::set<Identity> seen;
    std::vector<Entry> entries;
    entries.reserve(std::min(rows.size(), entry_limit));
    for (auto& row : rows) {
        if (entries.size() == entry_limit) {
            coverage = Coverage::partial;
            break;
        }
        if (row.identity.value.empty() || row.identity.value.size() > identity_limit ||
            row.name.empty() || row.name.size() > name_limit || row.search_key.empty()) {
            coverage = Coverage::partial;
            continue;
        }
        if (seen.insert(row.identity).second) entries.push_back(std::move(row));
    }
    std::ranges::sort(entries, [](const Entry& a, const Entry& b) {
        return std::tie(a.search_key, a.name, a.identity) < std::tie(b.search_key, b.name, b.identity);
    });
    return std::make_shared<const Snapshot>(Snapshot{generation, coverage, std::move(entries)});
}

std::vector<std::size_t> filter(const Snapshot& snapshot, std::wstring_view key, const std::set<Identity>& favorites) {
    std::vector<std::size_t> matches;
    matches.reserve(snapshot.entries.size());
    for (bool favorite : {true, false}) {
        for (std::size_t i = 0; i < snapshot.entries.size(); ++i) {
            const auto& row = snapshot.entries[i];
            if (favorites.contains(row.identity) == favorite && row.search_key.find(key) != std::wstring::npos)
                matches.push_back(i);
        }
    }
    return matches;
}

Generation Model::request() { return pending_ = ++generation_; }

bool Model::publish(std::shared_ptr<const Snapshot> snapshot) {
    if (!snapshot || !pending_ || snapshot->generation != pending_) return false;
    pending_ = 0;
    // Retain a usable prior view on failure. Its generation and contents stay paired.
    if (snapshot_ && snapshot->coverage == Coverage::unavailable) return true;
    auto contains = [&](const Identity& id) {
        return std::ranges::find(snapshot->entries, id, &Entry::identity) != snapshot->entries.end();
    };
    if (selection_ && !contains(*selection_)) selection_.reset();
    if (snapshot->coverage == Coverage::complete)
        std::erase_if(favorites_, [&](const auto& id) { return !contains(id); });
    snapshot_ = std::move(snapshot);
    return true;
}

void Model::cancel() { pending_ = 0; }

void Model::close() {
    cancel();
    snapshot_.reset();
    // Revalidate the selected identity on the next publication.
}

bool Model::select(Generation generation, std::size_t row) {
    if (!snapshot_ || snapshot_->generation != generation || row >= snapshot_->entries.size()) return false;
    selection_ = snapshot_->entries[row].identity;
    return true;
}

bool Model::toggle_favorite() {
    if (!snapshot_ || !selection_ ||
        std::ranges::find(snapshot_->entries, *selection_, &Entry::identity) == snapshot_->entries.end()) return false;
    if (favorites_.erase(*selection_)) return true;
    if (favorites_.size() == entry_limit) return false;
    favorites_.insert(*selection_);
    return true;
}

} // namespace gwin::catalog
