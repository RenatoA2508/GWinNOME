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
    else if (argc == 1) { lifecycle(); identity(); overflow(); recovery(); silent(); }
    else return 2;
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
