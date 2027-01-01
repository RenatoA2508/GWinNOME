#pragma once
#include "core/state.hpp"
#include <span>

namespace gwin::overview {

enum class Desktop { unknown, current, other, restricted, inconsistent, stale };
enum class Visual { placeholder, minimized, uncertain, protected_window };
enum class Lifecycle { closed, opening, visible, revoking, closing };
enum class GroupKind { local, current_without_id, observed };
enum class Foreground { unknown, session, outside };

struct GroupKey {
    GroupKind kind{};
    workspace::WorkspaceId id{};
    bool operator==(const GroupKey&) const = default;
};

struct Group {
    GroupKey key;
    bool active{};
};

struct Card {
    Token token;
    Freshness freshness{};
    Eligibility eligibility{};
    Show show{};
    std::optional<Rect> bounds;
    std::optional<Id> monitor, owner;
    bool has_owner{}, dialog{}, owner_disabled{}, disabled{}, fixture{};
    Desktop desktop{};
    Visual visual{};
    bool selectable{};
    bool operator==(const Card&) const = default;
};

bool can_open(const Snapshot&);

class Model {
public:
    bool open(const Snapshot&, Id monitor, bool show_protected = false, bool fixtures_only = false);
    bool show(Id generation);
    bool update(const Snapshot&);
    bool select(Token, Id generation);
    bool select_group(GroupKey, const Snapshot&);
    bool dismiss_for_foreground(Foreground);
    void revoke();
    void close();
    void finish();

    Lifecycle lifecycle() const { return lifecycle_; }
    Id generation() const { return generation_; }
    std::span<const MonitorView> displays() const { return displays_; }
    Id surface_for(Id observed) const;
    std::span<const Card> cards(Id surface) const;
    std::span<const Group> groups() const { return groups_; }
    GroupKey selected_group() const { return selected_group_; }
    Provider workspace_provider() const { return workspace_provider_; }
    Freshness workspace_freshness() const { return workspace_freshness_; }
    const std::optional<Token>& selection() const { return selection_; }

private:
    void project(const Snapshot&);
    void retire(Lifecycle);

    Lifecycle lifecycle_{};
    Id generation_{}, revision_{}, epoch_{}, topology_{}, provider_{}, monitor_{};
    std::vector<MonitorView> topology_reading_, displays_;
    std::map<Id, Id> surface_ids_;
    std::map<Id, std::vector<Card>> cards_;
    std::vector<Group> groups_;
    GroupKey selected_group_, preferred_group_;
    Provider workspace_provider_{};
    Freshness workspace_freshness_{};
    std::optional<Token> selection_;
    bool show_protected_{}, fixtures_only_{}, had_foreground_{};
};

} // namespace gwin::overview
