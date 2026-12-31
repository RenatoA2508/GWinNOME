#pragma once
#include "core/state.hpp"
#include <span>

namespace gwin::overview {

enum class Desktop { unknown, current, other, restricted, inconsistent, stale };
enum class Visual { placeholder, minimized, uncertain, protected_window };
enum class Lifecycle { closed, opening, visible, revoking, closing };

struct GroupView {
    workspace::WorkspaceId id{};      // identidad lógica del grupo (orden horizontal de presentación)
    bool active{};                    // grupo activo confirmado por la observación correlacionada
    bool selected{};                  // selección local de la interfaz (un único modelo global)
    std::uint32_t windows{};          // miembros observados del grupo
    bool complete{};                  // cobertura del grupo válida en esta observación
    bool operator==(const GroupView&) const = default;
};

struct Card {
    Token token;
    Freshness freshness{};
    Eligibility eligibility{};
    Show show{};
    std::optional<Rect> bounds;
    std::optional<Id> monitor, owner;
    std::optional<workspace::WorkspaceId> workspace; // grupo observado al que pertenece la ventana, si se conoce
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
    bool select_group(workspace::WorkspaceId, Id generation);
    void revoke();
    void close();
    void finish();

    Lifecycle lifecycle() const { return lifecycle_; }
    Id generation() const { return generation_; }
    std::span<const MonitorView> displays() const { return displays_; }
    Id surface_for(Id observed) const;
    std::span<const Card> cards(Id surface) const;
    std::span<const GroupView> groups(Id surface) const;
    std::size_t group_count(Id surface) const { return groups(surface).size(); }
    const std::optional<Token>& selection() const { return selection_; }
    std::optional<workspace::WorkspaceId> selected_group() const { return selected_group_; }
    std::optional<workspace::WorkspaceId> active_group() const { return active_group_; }

private:
    void project(const Snapshot&);
    void project_groups(const Snapshot&);
    void retire(Lifecycle);

    Lifecycle lifecycle_{};
    Id generation_{}, revision_{}, epoch_{}, topology_{}, provider_{}, monitor_{};
    std::vector<MonitorView> topology_reading_, displays_;
    std::map<Id, Id> surface_ids_;
    std::map<Id, std::vector<Card>> cards_;
    std::map<Id, std::vector<GroupView>> groups_;
    std::optional<Token> selection_;
    std::optional<workspace::WorkspaceId> selected_group_;
    std::optional<workspace::WorkspaceId> active_group_;
    bool show_protected_{}, fixtures_only_{};
};

} // namespace gwin::overview
