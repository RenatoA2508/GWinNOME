#include "state.hpp"
#include <iostream>
#include <string_view>
using namespace observation;
namespace {
#define CHECK(expr) do { if (!(expr)) throw std::runtime_error(#expr); } while(false)
struct Lab {
    Model m{4};
    Registry& r = m.registry;
    Snapshot source;
    Observation& a = source.rows[7];
    Tick time{};
    Lab() {
        a.identity = {1,2,3,4};
        a.access = Access::known;
        a.visible = a.root = true;
        a.tool = a.noActivate = false;
        a.show = Show::normal;
        a.cloak = 0;
        a.owner = 0;
        a.bounds = Rect{0,0,40,50};
        source.foreground = 7;
    }
    void emit(Kind k) { m.queue.push(7,k,++time); }
    void sync() {
        CHECK(m.reconcile([&]{ return source; },[&]{return ++time;}));
        CHECK(m.after == 0 && m.t3 > m.t2);
    }
    Work work() const { return {7,r.rows.at(7).token,r.version}; }
};

void lifecycle() {
    Lab l;
    l.emit(Kind::create);
    l.sync();
    auto initial = l.work();
    CHECK(l.m.accepts(initial));
    for (auto s : {Show::minimized,Show::maximized,Show::normal}) {
        l.a.show = s;
        l.emit(Kind::location);
        l.sync();
        CHECK(l.r.rows.at(7).facts.show == s && initial.token == l.work().token);
        CHECK(!l.m.accepts(initial));
    }
    l.a.visible = false;
    l.emit(Kind::show);
    l.emit(Kind::hide);
    l.emit(Kind::show);
    l.sync();
    CHECK(l.r.rows.at(7).facts.eligibility() == Reason::hidden);
    l.a.visible = true;
    l.source.foreground.reset();
    for (unsigned value : {1u,2u,4u,0u}) {
        l.a.cloak = value;
        l.sync();
        CHECK(!l.r.foreground && l.r.rows.at(7).facts.eligibility() ==
              (value ? Reason::cloaked : Reason::candidate));
    }
    l.a.cloak.reset();
    l.sync();
    CHECK(l.r.unknown == 1 && l.a.eligibility() == Reason::unknown);
    l.a.tool = true;
    CHECK(l.a.eligibility() == Reason::tool);
    l.a.tool = false;
    l.a.owner = 8;
    CHECK(l.a.eligibility() == Reason::owned);
    l.source.rows.clear();
    l.emit(Kind::destroy);
    l.sync();
    CHECK(l.r.rows.empty() && !l.m.accepts(initial));
}
void identity() {
    Lab l;
    l.sync();
    for (int i=0; i<1000; ++i) {
        auto old = l.work();
        l.emit(Kind::destroy);
        l.emit(Kind::create);
        l.emit(Kind::create);
        CHECK(!l.m.accepts(old));
        l.sync();
        CHECK(l.r.rows.size() == 1 && old.token != l.work().token);
        auto current = l.work();
        l.emit(Kind::destroy); // late notification, source already replaced
        l.sync();
        CHECK(l.r.rows.size() == 1 && !l.m.accepts(current));
        CHECK(current.token != l.work().token);
        current.version = l.r.version;
        CHECK(!l.m.accepts(current));
    }
    for (auto p : {&Fingerprint::pid,&Fingerprint::tid,&Fingerprint::birth,&Fingerprint::atom}) {
        auto old = l.work();
        ++(l.a.identity.*p);
        l.sync();
        CHECK(old.token != l.work().token);
    }
}
void overflow() {
    Lab l;
    l.sync();
    auto first = l.work();
    for (int i=0; i<3; ++i) {
        l.emit(Kind::location);
        l.emit(Kind::location);
        l.emit(Kind::destroy);
        l.emit(Kind::location);
        l.emit(Kind::create);
        l.emit(Kind::destroy);
        l.emit(Kind::location);
        CHECK(l.m.queue.overflow && !l.m.accepts(first));
        l.sync();
        CHECK(l.m.batch.size() == 4 && l.m.batch[0].count == 2 &&
              l.m.batch[0].last > l.m.batch[0].first);
        CHECK(l.work().token != first.token);
        first = l.work();
    }
    CHECK(l.m.queue.lost == 6 && l.m.queue.overflows == 3 && l.m.queue.merged == 3);
    CHECK(l.m.resyncs == 3 && l.m.queue.peak == 4);
    l.emit(Kind::location);
    l.m.sessionChange();
    l.emit(Kind::location);
    CHECK(l.m.queue.events.size() == 2);
    l.sync();
    CHECK(l.work().token.session != first.token.session);
}
void recovery() {
    Lab l;
    auto clock = [&]{return ++l.time;};
    auto fail = [&]{ Snapshot s; s.complete=false; s.error=5; return s; };
    CHECK(!l.m.reconcile(fail,clock) && l.r.degraded && l.m.lastError == 5);
    l.sync();
    auto first = l.work();
    for (int i=0; i<4; ++i) {
        CHECK(!l.m.reconcile(fail,clock));
        CHECK(l.r.rows.at(7).life == Life::uncertain && !l.m.accepts(first));
        CHECK((i<3) == (l.m.retryDelay()!=0));
    }
    l.sync();
    CHECK(l.work().token != first.token);
    first = l.work();
    l.source.rows[42].access = Access::unstable;
    CHECK(!l.m.reconcile([&]{return l.source;},clock));
    CHECK(l.m.retryDelay() && l.r.rows.at(42).life == Life::uncertain);
    CHECK(!l.m.accepts(first) && l.r.unknown == 1);
    l.source.rows.erase(42);
    l.sync();
    CHECK(l.work().token == first.token && l.r.rows.size() == 1);
    for (auto access : {Access::denied,Access::unavailable}) {
        l.a.access = access;
        l.sync();
        CHECK(!l.m.accepts(l.work()) && !l.work().token.instance && l.r.unknown == 1);
    }
    l.a.access = Access::known;
    l.sync();
    auto read = [&]{
        CHECK(!l.m.reconcile(fail,clock));
        for (int i=0; i<7; ++i) l.emit(Kind::destroy);
        return l.source;
    };
    CHECK(!l.m.reconcile(read,clock) && !l.m.reconcile(read,clock));
    l.sync();
    first = l.work();
    CHECK(!l.m.reconcile([&]{ l.m.sessionChange(); return l.source; },clock));
    l.sync();
    CHECK(!l.m.accepts(first) && first.token.session != l.work().token.session);
}
struct Replay {
    Lab& lab;
    bool overflow{}, mismatch{}, fail{};
    Key incoming{};
    void dispatch() {
        if (incoming) lab.m.queue.push(incoming,Kind::create,++lab.time);
    }
    auto foreground() const { return lab.source.foreground; }
    Snapshot read(const Selection& selection) const {
        Snapshot result;
        result.foreground = foreground();
        for (auto key : selection.keys) {
            if (lab.source.rows.contains(key)) result.rows[key] = lab.source.rows.at(key);
            else result.absent.insert(key);
        }
        if (overflow) for (unsigned i=0; i<7; ++i) lab.emit(Kind::destroy);
        if (mismatch) ++result.rows.at(7).identity.birth;
        if (fail) result.complete = false;
        return result;
    }
};
bool step(Lab& l, Replay local, bool force=false) {
    return l.m.reconcile([&]{return l.source;},[&]{return ++l.time;},local,force);
}
void incremental() {
    Lab l;
    l.source.rows[9] = l.source.rows[8] = l.a;
    l.source.rows[8].owner = 7;
    l.source.rows[9].own = true;
    l.source.rows[10].access = Access::denied;
    l.sync();
    auto initial = l.work();
    auto other = &l.r.rows.at(10);
    for (auto kind : {Kind::location,Kind::moveStart,Kind::moveEnd,Kind::minimize,Kind::restore,
                      Kind::show,Kind::hide,Kind::cloak,Kind::uncloak,Kind::foreground}) {
        l.emit(kind);
        ++l.a.bounds->left;
        l.a.show = kind == Kind::minimize ? Show::minimized : kind == Kind::moveEnd ?
            Show::maximized : Show::normal;
        l.a.visible = kind != Kind::hide;
        l.source.rows.at(8).visible = l.a.visible;
        l.a.cloak = kind == Kind::cloak ? 4u : 0u;
        l.source.foreground = kind == Kind::foreground ? 9 : 7;
        const bool broad = kind == Kind::minimize || kind == Kind::restore || kind == Kind::foreground;
        CHECK(step(l,{l}) && l.m.incremental != broad && l.m.after == 0);
        CHECK(l.r.differences(l.source) == 0 && l.work().token == initial.token);
        CHECK(l.r.denied == 1 && l.r.unknown == 1);
        if (!broad) CHECK(&l.r.rows.at(10) == other);
        other = &l.r.rows.at(10);
        CHECK(!l.m.accepts(initial));
    }
    CHECK(l.r.foreground == 9 && l.r.rows.at(9).facts.own);
    CHECK(observeControl(Kind::foreground,42,42) && !observeControl(Kind::location,42,42));
    l.m.queue.push(100,Kind::create,++l.time); // child outside EnumWindows
    CHECK(step(l,{l}) && l.m.incremental && !l.r.rows.contains(100));
    l.source.rows.at(8).owner = 0;
    l.emit(Kind::show);
    CHECK(step(l,{l}) && l.m.escalated && !l.r.rows.at(8).facts.owner.value());
    l.source.rows[8].bounds->left = 99; // lost unrelated event
    l.emit(Kind::location);
    CHECK(step(l,{l}) && l.m.incremental && l.m.after == 0 && l.r.differences(l.source)==1);
    CHECK(step(l,{l},true) && !l.m.incremental && l.m.before==1 && l.r.differences(l.source)==0);
    l.emit(Kind::location);
    CHECK(step(l,{l,false,false,true}) && l.m.escalated);
    l.emit(Kind::location);
    CHECK(step(l,{l,false,true}) && l.m.escalated && initial.token != l.work().token);
    l.a.cloak.reset();
    l.emit(Kind::cloak);
    CHECK(step(l,{l}) && l.m.escalated && !l.m.accepts(l.work()));
    l.source.foreground.reset();
    l.emit(Kind::foreground);
    CHECK(step(l,{l}) && !l.m.incremental && !l.r.foreground);
}
void delayed() {
    Lab l;
    l.sync();
    CHECK(l.r.rows.at(7).evidence == Evidence::discovered);
    auto old = l.work();
    for (auto kind : {Kind::create,Kind::create,Kind::destroy}) {
        l.emit(kind);
        CHECK(step(l,{l}) && !l.m.accepts(old) && l.work().token != old.token);
        old.version = l.r.version;
        CHECK(!l.m.accepts(old));
        old = l.work();
    }
    for (int change : {0,1}) {
        l.a.identity.atom += change;
        for (int i=0;i<2;++i) { l.emit(Kind::destroy); l.emit(Kind::create); }
        CHECK(step(l,{l}) && l.m.escalated && old.token != l.work().token);
        old = l.work();
    }
    l.a.access = Access::unavailable;
    l.emit(Kind::create);
    CHECK(step(l,{l}) && !l.m.accepts(old) && !l.work().token.instance);
    CHECK(l.r.rows.at(7).evidence == Evidence::provisional);
    l.a.access = Access::known;
    l.emit(Kind::show);
    CHECK(step(l,{l}) && old.token != l.work().token);
    l.source.foreground = 8;
    l.source.rows[8] = l.a;
    l.sync();
    l.source.rows.erase(7);
    l.emit(Kind::destroy);
    CHECK(step(l,{l}) && l.m.incremental && !l.r.rows.contains(7));
    l.emit(Kind::create); // stale CREATE after destruction
    CHECK(step(l,{l}) && !l.r.rows.contains(7));
    l.source.rows[7] = l.source.rows[8];
    l.emit(Kind::create);
    CHECK(step(l,{l}) && l.m.incremental && l.r.rows.at(7).evidence == Evidence::created);
    old = l.work();
    CHECK(step(l,{l},true) && old.token == l.work().token && !l.m.accepts(old));
    l.emit(Kind::location);
    CHECK(!step(l,{l,true}) && l.m.queue.overflow && !l.m.accepts(old));
    CHECK(step(l,{l}) && l.m.overflowBatch && !l.m.incremental && l.work().token != old.token);
    CHECK(!l.m.reconcile([&] {
        l.emit(Kind::create);
        l.emit(Kind::destroy);
        return l.source;
    },[&]{return ++l.time;}));
    CHECK(step(l,{l}) && !l.m.incremental && !l.m.accepts(old));
}
void intake() {
    Lab l;
    l.sync();
    auto old = l.work();
    l.source.rows[8] = l.a;
    l.source.rows[8].owner = 7;
    l.m.queue.push(8,Kind::create,++l.time);
    const auto walks = l.m.full;
    CHECK(step(l,{l,false,false,false,7}) && l.m.escalated && l.m.batch.size()==2);
    CHECK(l.m.full == walks+2);
    CHECK(l.m.batch.back().joined > l.m.batch.back().first && l.m.batch.back().joined < l.m.t3);
    CHECK(!l.m.pending() && old.token != l.work().token && !l.m.accepts(old));
    l.source.rows[9] = l.source.rows[8];
    l.m.queue.push(9,Kind::create,++l.time);
    for (int i=0;i<3;++i) l.emit(Kind::show);
    CHECK(!step(l,{l,false,false,false,7}) && l.m.pending() && l.m.batch.size()==4);
    CHECK(step(l,{l}) && !l.m.pending());
}

void interleaved() {
    Queue q(4);
    q.push(1,Kind::location,1);
    q.push(2,Kind::location,2);
    q.push(1,Kind::location,3);
    CHECK(q.merged==1 && q.events[0].lastSequence==3 && q.events[0].sequence==1);
    q.push(2,Kind::hide,4);
    q.push(1,Kind::location,5);
    q.push(2,Kind::location,6);
    CHECK(q.events.back().first==5 && q.overflow && q.lost==1 && q.peak==4);
    for (auto seconds : {1u,5u,10u,30u}) {
        Lab l;
        l.sync();
        Health h(seconds,0);
        ++l.a.bounds->left;
        CHECK(!h.due(seconds*1000-1) && h.due(seconds*1000) && l.r.differences(l.source)==1);
        l.emit(Kind::location);
        CHECK(step(l,{l},true) && l.m.before==1 && !l.m.incremental && l.m.after==0);
    }
}

void silent() {
    Lab l;
    l.sync();
    const auto first = l.work();
    l.a.bounds->left = 11; // notification suppressed
    Health reactive(0,l.time), periodic(5,l.time);
    l.time += 4999;
    CHECK(!periodic.due(l.time) && !l.m.pending() && l.r.differences(l.source) == 1);
    ++l.time;
    CHECK(!reactive.due(l.time) && periodic.due(l.time));
    periodic.arm(l.time);
    l.sync();
    CHECK(!periodic.due(l.time));
    CHECK(l.m.before == 1 && l.m.after == 0);
    // No observable change to the fingerprint or lifecycle signals.
    l.sync();
    CHECK(first.token == l.work().token && l.m.before == 0);
    std::cout << "Silent loss: 1 before health, 0 after. Identical unseen reuse undetectable.\n";
}
}
int main(int argc, char** argv) try {
    const std::string_view suite = argc == 2 ? argv[1] : "";
    if (suite == "identity") identity();
    else if (suite == "lifecycle") lifecycle();
    else if (suite == "overflow") overflow();
    else if (suite == "recovery") recovery();
    else if (suite == "silent") silent();
    else if (suite == "incremental") incremental();
    else if (suite == "delayed") delayed();
    else if (suite == "intake") intake();
    else if (suite == "interleaved") interleaved();
    else if (argc == 1) { intake(); incremental(); delayed(); interleaved(); lifecycle(); identity(); overflow(); recovery(); silent(); }
    else return 2;
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
