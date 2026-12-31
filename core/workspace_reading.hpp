#pragma once

#include <algorithm>
#include <array>
#include <compare>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace workspace {

using WorkspaceId = std::uint64_t;
using NativeDesktopId = std::array<std::uint8_t, 16>;

struct Stamp {
    std::uint64_t revision{}, session{}, topology{};
    auto operator<=>(const Stamp&) const = default;
};

struct WindowInstanceId {
    std::uint64_t revision{};
    unsigned number{};
    auto operator<=>(const WindowInstanceId&) const = default;
};

enum class Membership { unknown, current, other, denied, inconsistent };
enum class Capability { available, unavailable, unknown, owner_blocked, safety_blocked };
enum class Freshness { empty, stale, current, degraded };

// Pertenencia de una ventana observada. Una pertenencia al escritorio actual
// confirmada (current == true) se conserva aunque el GUID nativo falte: el
// escritorio actual es una afirmación de la observación, no del identificador.
struct Reading {
    std::optional<NativeDesktopId> guid;
    std::optional<bool> current;
    bool denied{}, inconsistent{};
    std::int32_t guid_code{}, current_code{};

    Membership membership() const {
        if (inconsistent) return Membership::inconsistent;
        if (denied) return Membership::denied;
        if (!current) return Membership::unknown;
        if (*current) return Membership::current; // confirmada aunque falte el GUID
        return guid ? Membership::other : Membership::unknown;
    }
};

// Un grupo es una identidad lógica de presentación: secuencial, estable y
// nunca un GUID nativo fabricado. El orden de presentación es propio y se
// separa del orden nativo desconocido del mapa indexado por GUID.
struct Group {
    WorkspaceId id{};               // identidad lógica de presentación (secuencial, nunca un GUID nativo)
    std::optional<NativeDesktopId> guid; // respaldo nativo observado; puede faltar
    bool active{};                  // grupo activo confirmado por la observación correlacionada
    bool active_confirmed{};        // la afirmación de activo está cubierta por la observación correlacionada
    std::uint32_t windows{};        // miembros observados del grupo (la cobertura puede ser parcial)
    bool complete{};                // cobertura del grupo válida en esta observación
    bool operator==(const Group&) const = default;
};

// Una contradicción es evidencia de un snapshot ambiguo, posiblemente con
// ventanas fijadas o un cambio en vuelo. Ni una explicación ni la otra se afirma.
inline void check_coherence(auto& windows) {
    std::map<NativeDesktopId, unsigned> flags;
    unsigned current_groups{};
    for (const auto& window : windows) {
        const auto& r = window.reading;
        if (!r.guid || !r.current || r.denied || r.inconsistent) continue;
        auto& mask = flags[*r.guid];
        if (*r.current && !(mask & 1)) ++current_groups;
        mask |= *r.current ? 1 : 2;
    }
    for (auto& window : windows) {
        auto& r = window.reading;
        if (r.guid && (flags[*r.guid] == 3 || (current_groups > 1 && r.current == true)))
            r.inconsistent = true;
    }
}

class Publication {
public:
    Stamp stamp() const { return stamp_; }
    Freshness freshness() const { return freshness_; }

    void invalidate(bool session = false, bool topology = false) {
        ++stamp_.revision;
        if (session) ++stamp_.session;
        if (topology) ++stamp_.topology;
        if (freshness_ != Freshness::empty) freshness_ = Freshness::stale;
    }

    bool publish(Stamp received, bool degraded) {
        if (received != stamp_ || published_ == received) return false;
        published_ = received;
        freshness_ = degraded ? Freshness::degraded : Freshness::current;
        return true;
    }

private:
    Stamp stamp_{1, 1, 1};
    std::optional<Stamp> published_;
    Freshness freshness_{Freshness::empty};
};

class ObservedGroups {
public:
    const auto& groups() const { return groups_; }
    void clear() {
        groups_.clear();
        by_id_.clear();
        order_.clear();
        counts_.clear();
        active_ = 0;
        active_confirmed_ = false;
        presentation_.clear();
    }

    // Reconstruye los grupos observados a partir de las lecturas del proveedor.
    // correlated indica si la publicación del proveedor está vigente y
    // coherente (freshness current/degraded con provider ready/partial).
    void update(const auto& windows, bool correlated) {
        std::map<WorkspaceId, std::uint32_t> counts;
        WorkspaceId active{};
        bool saw_current{};
        for (const auto& w : windows) {
            const auto& r = w.reading;
            if (!r.guid || r.denied || r.inconsistent) continue;
            // Identidad lógica estable: un GUID ya observado conserva su
            // identificador aunque desaparezca temporalmente y reaparezca.
            WorkspaceId id;
            const auto old = groups_.find(*r.guid);
            if (old == groups_.end()) {
                id = ++last_;
                groups_.emplace(*r.guid, id);
                by_id_.emplace(id, *r.guid);
                order_.push_back(id);
            }
            else {
                id = old->second;
            }
            counts[id] += 1;
            if (*r.current && !saw_current) {
                active = id;
                saw_current = true;
            }
        }
        counts_ = std::move(counts);
        active_ = active;
        active_confirmed_ = saw_current && correlated;
        build_presentation();
    }

    // Orden horizontal de presentación: lógico, estable, independiente del
    // orden nativo desconocido del mapa indexado por GUID.
    const auto& presentation() const { return presentation_; }
    WorkspaceId active() const { return active_; } // 0 cuando no hay grupo activo confirmado
    bool active_confirmed() const { return active_confirmed_; }
    bool empty() const { return groups_.empty(); }

private:
    void build_presentation() {
        presentation_.clear();
        for (const WorkspaceId id : order_) {
            const auto wc = counts_.find(id);
            if (wc == counts_.end() || wc->second == 0) continue; // sin miembros observados en esta publicación
            Group g;
            g.id = id;
            if (const auto it = by_id_.find(id); it != by_id_.end()) g.guid = it->second;
            g.windows = wc->second;
            g.active = active_confirmed_ && id == active_;
            g.active_confirmed = active_confirmed_ && id == active_;
            g.complete = active_confirmed_; // cobertura válida solo mientras la observación esté correlacionada
            presentation_.push_back(g);
        }
    }

    std::map<NativeDesktopId, WorkspaceId> groups_;   // orden nativo desconocido (clave GUID); persistente entre publicaciones para estabilidad de identificadores lógicos
    std::map<WorkspaceId, NativeDesktopId> by_id_;    // índice inverso para la presentación
    std::vector<WorkspaceId> order_;                  // orden de primera observación (presentación horizontal)
    std::map<WorkspaceId, std::uint32_t> counts_;     // solo miembros observados en la publicación vigente
    WorkspaceId last_{};
    WorkspaceId active_{};
    bool active_confirmed_{};
    std::vector<Group> presentation_;
};

} // namespace workspace
