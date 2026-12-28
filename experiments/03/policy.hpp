#pragma once

#include "model.hpp"

namespace workspace {

enum class Hold : unsigned { pending = 1, dialog = 2, transition = 4 };

struct DemoSpace {
    WorkspaceId id{};
    unsigned cards{}, pinned{}, protections{};
    bool occupied() const { return cards > pinned; }
};

class DynamicPolicy {
public:
    static constexpr unsigned card_limit = 20;
    DynamicPolicy() { reset(); }

    const auto& spaces() const { return spaces_; }
    WorkspaceId active() const { return active_; }

    void reset() {
        spaces_.clear();
        active_ = append();
        reconcile();
    }

    bool select(WorkspaceId id) {
        if (find(id) == spaces_.end()) return false;
        active_ = id;
        reconcile();
        return true;
    }

    bool add(WorkspaceId id, bool pinned = false) {
        auto slot = find(id);
        if (slot == spaces_.end() || count_ >= card_limit) return false;
        ++slot->cards;
        if (pinned) ++slot->pinned;
        reconcile();
        return true;
    }

    bool remove(WorkspaceId id, bool pinned = false) {
        auto slot = find(id);
        if (slot == spaces_.end() || (pinned ? !slot->pinned : !slot->occupied())) return false;
        --slot->cards;
        if (pinned) --slot->pinned;
        reconcile();
        return true;
    }

    bool protect(WorkspaceId id, Hold reason, bool enabled) {
        auto slot = find(id);
        if (slot == spaces_.end()) return false;
        const auto bit = static_cast<unsigned>(reason);
        if (enabled) slot->protections |= bit;
        else slot->protections &= ~bit;
        reconcile();
        return true;
    }

private:
    using Slots = std::vector<DemoSpace>;
    Slots spaces_;
    WorkspaceId last_{}, active_{};
    unsigned count_{};

    Slots::iterator find(WorkspaceId id) {
        return std::ranges::find(spaces_, id, &DemoSpace::id);
    }

    WorkspaceId append() {
        spaces_.push_back({++last_});
        return last_;
    }

    void reconcile() {
        if (spaces_.back().occupied() || spaces_.back().protections) append();
        const auto spare = spaces_.back().id;
        std::erase_if(spaces_, [&](const DemoSpace& slot) {
            return slot.id != active_ && slot.id != spare && !slot.cards && !slot.protections;
        });
        if (spaces_.size() < 2) append();
        count_ = 0;
        for (const auto& slot : spaces_) count_ += slot.cards;
    }
};

} // namespace workspace
