#pragma once
#include "cost.hpp"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <type_traits>
#include <vector>

namespace observation {
using Key = std::uintptr_t;
using Id = std::uint64_t;
using Tick = std::int64_t;
enum class Kind { create, destroy, show, hide, location, cloak, uncloak,
                  foreground, minimize, restore, moveStart, moveEnd };
struct Event {
    Key key;
    Kind kind;
    Tick first, last;
    Id sequence, count, lastSequence;
    Tick joined{}; // T2 of a bounded second intake before fallback.
};

struct Queue {
    explicit Queue(std::size_t capacity) : limit(capacity) {
        if (!capacity || capacity > 65536) throw std::invalid_argument("capacity");
        events.reserve(limit);
    }
    const std::size_t limit;
    std::vector<Event> events;
    Id received{}, merged{}, lost{}, overflows{}, peak{};
    bool overflow{}, barrier{};

    std::size_t segment{};
    // Scan a bounded suffix of one uninterrupted geometry segment. Preserve admission order.
    void push(Key key, Kind kind, Tick now) noexcept {
        ++received;
        const bool separate = std::exchange(barrier,false);
        if (events.empty() || separate) segment = events.size();
        if (kind != Kind::location) segment = events.size()+1;
        else if (!overflow) {
            for (auto i=events.size(); i>segment && events.size()-i<64; ) {
                auto& prior = events[--i];
                if (prior.key != key) continue;
                prior.last = now;
                prior.lastSequence = received;
                ++prior.count;
                ++merged;
                return;
            }
        }
        if (events.size() == limit) {
            if (!overflow) ++overflows;
            overflow = true;
            ++lost;
            return;
        }
        events.push_back({key,kind,now,now,received,1,received});
        peak = std::max<Id>(peak, events.size());
    }
};

enum class Show { normal, minimized, maximized };
enum class Access { known, denied, unavailable, unstable };
enum class Life { present, uncertain };
// Describes evidence at this publication. No evidence state authorizes native operations.
enum class Evidence { provisional, discovered, created, revalidated, replaced, invalid };
enum class Reason { candidate, own, child, hidden, cloaked, tool, owned, noActivate, unknown };
enum class Preview { unqueried };
struct Rect {
    int left, top, right, bottom;
    bool operator==(const Rect&) const = default;
};
struct Fingerprint {
    Id pid{}, tid{}, birth{}, atom{};
    bool operator==(const Fingerprint&) const = default;
};
struct Observation {
    Fingerprint identity;
    Access access{Access::unavailable};
    unsigned error{};
    std::optional<bool> visible, root, tool, noActivate;
    std::optional<unsigned> cloak;
    std::optional<Key> owner;
    std::optional<Show> show;
    std::optional<Rect> bounds;
    bool own{};
    unsigned synthetic{}; // Instrumentation only.
    bool operator==(const Observation&) const = default;
    bool complete() const {
        return access == Access::known && visible && root && tool && noActivate &&
               cloak && owner && show && bounds;
    }
    Reason eligibility() const {
        if (own) return Reason::own;
        if (root == false) return Reason::child;
        if (visible == false) return Reason::hidden;
        if (cloak && *cloak) return Reason::cloaked;
        if (tool == true) return Reason::tool;
        if (owner && *owner) return Reason::owned;
        if (noActivate == true) return Reason::noActivate;
        return complete() ? Reason::candidate : Reason::unknown;
    }
};
struct Snapshot {
    std::map<Key,Observation> rows;
    std::optional<Key> foreground;
    bool complete{true}; // membership only
    unsigned error{};
    std::set<Key> absent; // Only explicit membership checks may remove a row in a delta.
};
struct Token {
    Id session{}, generation{}, instance{};
    bool operator==(const Token&) const = default;
};
struct Row {
    Observation facts;
    Token token;
    Life life{Life::present};
    Preview preview{Preview::unqueried};
    Evidence evidence{Evidence::provisional};
};
struct Work {
    Key key;
    Token token;
    Id version;
};
struct Registry {
    std::map<Key,Row> rows;
    std::optional<Key> foreground;
    Id session{1}, version{}, serial{}, generation{}, unknown{}, denied{};
    bool degraded{true};

    bool accepts(Work w) const {
        auto it = rows.find(w.key);
        return !degraded && version == w.version && it != rows.end() &&
            it->second.life == Life::present && it->second.facts.complete() &&
            it->second.token == w.token && w.token.session == session;
    }
    Id differences(const Snapshot& s, bool delta = false) const {
        Span span{Stage::compare};
        Id n = foreground != s.foreground;
        for (const auto& [k,v] : s.rows) {
            auto it = rows.find(k);
            n += it == rows.end() || it->second.life != Life::present || it->second.facts != v;
        }
        if (delta) {
            for (auto k : s.absent) n += rows.contains(k);
        } else {
            for (const auto& [k,v] : rows) n += !s.rows.contains(k);
        }
        return n;
    }
    void invalidate() {
        degraded = true;
        foreground.reset();
        unknown = rows.size();
        denied = 0;
        for (auto& [key,row] : rows) {
            row.life = Life::uncertain;
            row.facts = {};
            row.token = {};
            row.evidence = Evidence::invalid;
        }
    }
    void apply(const Snapshot& s, const std::set<Key>& barriers, bool reset, bool delta, const std::set<Key>& creates) {
        Span span{Stage::apply};
        std::map<Key,Row> next;
        if (!delta) unknown = denied = 0;
        for (const auto& [key,facts] : s.rows) {
            const auto old = rows.find(key);
            Token token{};
            if (facts.access == Access::known) {
                if (!reset && !barriers.contains(key) && old != rows.end() &&
                    old->second.facts.access == Access::known &&
                    old->second.facts.identity == facts.identity)
                    token = old->second.token;
                else token = {session,++generation,++serial};
            }
            unknown += !facts.complete();
            denied += facts.access == Access::denied;
            const auto life = facts.access == Access::unstable ? Life::uncertain : Life::present;
            auto& row = next.emplace(key,Row{facts,token,life}).first->second;
            if (life == Life::uncertain) row.evidence = Evidence::invalid;
            else if (facts.complete()) {
                if (old != rows.end() && old->second.token == token)
                    row.evidence = Evidence::revalidated;
                else if (creates.contains(key)) row.evidence = Evidence::created;
                else if (old != rows.end()) row.evidence = Evidence::replaced;
                else row.evidence = Evidence::discovered;
            }
        }
        if (delta) {
            // All allocations and native reads finished. No callbacks during commit.
            auto remove = [&](Key key) {
                if (auto it = rows.find(key); it != rows.end()) {
                    unknown -= !it->second.facts.complete();
                    denied -= it->second.facts.access == Access::denied;
                    rows.erase(it);
                }
            };
            for (auto key : s.absent) remove(key);
            for (const auto& [key,row] : next) remove(key);
            rows.merge(next);
        } else rows.swap(next);
        foreground = s.foreground;
        degraded = false;
    }
};

// Only a small connected component of the last observed ownership graph is eligible.
// New dependencies and inconsistent reads require a fresh authoritative snapshot.
struct Selection {
    std::set<Key> keys, creates, destroys;
    bool membership{};
    static constexpr std::size_t limit = 64;
    bool plan(const Registry& r, const std::vector<Event>& events, std::optional<Key> focus) {
        if (!focus || !r.foreground || !r.rows.contains(*focus)) return false;
        // Lifecycle trials exposed changes outside the owner graph on activation.
        if (focus != r.foreground) return false;
        for (const auto& e : events) {
            if (!e.key || keys.size() > limit || e.kind == Kind::foreground ||
                e.kind == Kind::minimize || e.kind == Kind::restore) return false;
            keys.insert(e.key);
            if (e.kind == Kind::create) {
                if (r.rows.contains(e.key) || !creates.insert(e.key).second) return false;
            }
            if (e.kind == Kind::destroy) destroys.insert(e.key);
            if (e.kind == Kind::create || e.kind == Kind::destroy || !r.rows.contains(e.key))
                membership = true;
        }
        for (auto k : creates) if (destroys.contains(k)) return false;
        std::size_t previous{};
        do {
            if (keys.size() > limit) return false;
            previous = keys.size();
            for (const auto& [k,row] : r.rows) {
                auto owner = row.facts.owner.value_or(0);
                if (owner && keys.contains(owner)) keys.insert(k);
                if (owner && keys.contains(k)) {
                    if (!r.rows.contains(owner)) return false;
                    keys.insert(owner);
                }
            }
        } while (previous != keys.size());
        return true;
    }
    bool valid(const Registry& r, const Snapshot& s, std::optional<Key> focus) const {
        if (!s.complete || focus != s.foreground || s.rows.size()+s.absent.size()!=keys.size())
            return false;
        for (auto k : keys) {
            const auto old = r.rows.find(k);
            if (s.absent.contains(k)) {
                if (!membership || k == focus || (old != r.rows.end() && !destroys.contains(k))) return false;
                continue;
            }
            auto it = s.rows.find(k);
            if (it == s.rows.end() || destroys.contains(k)) return false;
            const auto& f = it->second;
            if (!f.complete() || !*f.root) return false;
            if (old == r.rows.end()) {
                if (!creates.contains(k) || *f.owner) return false;
            } else if (old->second.facts.access != Access::known ||
                       old->second.facts.identity != f.identity || old->second.facts.owner != f.owner ||
                       (*f.owner && !s.rows.contains(*f.owner))) return false;
        }
        return true;
    }
};

inline bool observeControl(Kind event, Key source, Key edit) noexcept {
    return !edit || source != edit || event == Kind::foreground;
}

struct Health {
    Id intervalMs{}, deadline{~Id{}};
    explicit Health(unsigned seconds, Id now) : intervalMs(1000ULL*seconds) { arm(now); }
    void arm(Id now) { if (intervalMs) deadline = now + intervalMs; }
    void suspend() { deadline = ~Id{}; }
    bool due(Id now) const { return now >= deadline; }
};

struct Model {
    explicit Model(std::size_t capacity) : queue(capacity) { batch.reserve(capacity); }
    Queue queue;
    std::vector<Event> batch;
    Registry registry;
    Id epoch{}, resyncs{}, failures{}, full{}, deltas{}, escalations{}, processedLoss{};
    bool incremental{}, escalated{};
    unsigned retries{}, lastError{};
    bool sessionPending{}, overflowBatch{}, busy{};
    Tick t2{}, t3{};
    std::optional<Id> before, after;

    void sessionChange() noexcept { ++epoch; sessionPending = queue.barrier = true; }
    bool pending() const { return sessionPending || queue.overflow || !queue.events.empty(); }
    bool accepts(Work work) const { return !busy && !pending() && registry.accepts(work); }

    template<class Provider, class Clock, class Local = std::nullptr_t>
    bool reconcile(Provider&& read, Clock&& clock, Local local = nullptr, bool force = false) {
        if (busy) return false;
        busy = true;
        struct Guard { bool& flag; ~Guard() { flag = false; } } guard{busy};
        t2 = clock();
        Span run{Stage::reconcile};
        const auto start = stamp();
        batch.clear();
        batch.swap(queue.events);
        overflowBatch = std::exchange(queue.overflow,false);
        const bool session = std::exchange(sessionPending,false);
        if (session) {
            registry.session = epoch + 1;
            registry.rows.clear();
            registry.foreground.reset();
        }
        if (overflowBatch || session || retries) ++resyncs;
        std::set<Key> barriers, creates;
        for (const auto& e : batch) {
            if (e.kind == Kind::create) creates.insert(e.key);
            if (e.kind == Kind::create || e.kind == Kind::destroy) barriers.insert(e.key);
        }
        cost(Stage::classify).sample(start,stamp());
        if (timer) for (const auto& event : batch) cost(Stage::queue).sample(event.first,t2);
        Snapshot snapshot;
        incremental = escalated = false;
        bool checkArrivals = false;
        if constexpr (!std::is_same_v<Local,std::nullptr_t>) {
            if (!force && !overflowBatch && !session && !registry.degraded && !batch.empty()) {
                const auto planStart = stamp();
                Selection selection;
                const auto focus = local.foreground();
                const bool planned = selection.plan(registry,batch,focus);
                cost(Stage::classify).sample(planStart,stamp());
                if (planned) {
                    snapshot = local.read(selection);
                    incremental = selection.valid(registry,snapshot,focus);
                    if (!incremental) {
                        checkArrivals = !selection.creates.empty();
                        // A subsequent full read cannot undo a witnessed identity break.
                        if (snapshot.complete) for (auto key : selection.keys) {
                            auto prior = registry.rows.find(key);
                            auto found = snapshot.rows.find(key);
                            if (prior != registry.rows.end() &&
                                (found == snapshot.rows.end() || found->second.access != Access::known ||
                                 found->second.identity != prior->second.facts.identity))
                                barriers.insert(key);
                        }
                    }
                }
                if (!incremental) { escalated = true; ++escalations; }
            }
        }
        if (incremental) ++deltas;
        else {
            if (sessionPending) snapshot.complete = false;
            else {
                ++full;
                snapshot = read();
            }
        }
        if constexpr (!std::is_same_v<Local,std::nullptr_t>) {
            // A full walk may discover a new window while CREATE is in transit.
            // Check once before commit, without waiting. Any joined notifications
            // require a fresh authoritative read, with all original barriers intact.
            if (checkArrivals && snapshot.complete && !pending()) {
                count(Stage::intake);
                local.dispatch();
                auto& extra = queue.events;
                if (!sessionPending && !queue.overflow && !extra.empty() &&
                    extra.size() <= queue.limit-batch.size()) {
                    const auto started = clock();
                    for (auto& event : extra) {
                        event.joined = started;
                        if (timer) cost(Stage::queue).sample(event.first,started);
                        if (event.kind == Kind::create) creates.insert(event.key);
                        if (event.kind == Kind::create || event.kind == Kind::destroy)
                            barriers.insert(event.key);
                        batch.push_back(event);
                        count(Stage::joined);
                    }
                    extra.clear();
                    // Preserve identity breaks witnessed in either walk.
                    for (const auto& [key,row] : registry.rows) {
                        const auto it = snapshot.rows.find(key);
                        if (it == snapshot.rows.end() || it->second.access != Access::known ||
                            it->second.identity != row.facts.identity) barriers.insert(key);
                    }
                    ++full;
                    snapshot = read();
                }
            }
        }
        if (overflowBatch) ++processedLoss;
        lastError = snapshot.error;
        before.reset();
        after.reset();
        // A nested callback can invalidate the reading before publication.
        if (!snapshot.complete || pending()) {
            registry.invalidate();
            ++failures;
            retries = std::min(4u,retries+1);
        } else {
            before = registry.differences(snapshot,incremental);
            registry.apply(snapshot,barriers,overflowBatch || session,incremental,creates);
            after = registry.differences(snapshot,incremental);
            const bool unstable = std::any_of(snapshot.rows.begin(),snapshot.rows.end(),
                [](const auto& entry) { return entry.second.access == Access::unstable; });
            if (unstable) {
                ++failures;
                retries = std::min(4u,retries+1);
                registry.degraded = true;
            } else retries = 0;
        }
        Span publish{Stage::publish};
        ++registry.version;
        t3 = clock();
        return !registry.degraded;
    }
    unsigned retryDelay() const {
        constexpr unsigned delay[]{0,25,75,200,0};
        return delay[retries];
    }
};
} // namespace observation
