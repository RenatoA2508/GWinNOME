#include "input.hpp"
#include <cstdio>
#include <limits>
#include <string_view>
#ifdef _WIN32
#include "hotkeys.hpp"
#include "touchpad.hpp"
#include <process.h>
#include <psapi.h>
#endif

using namespace input;
#define CHECK(...) do { if (!(__VA_ARGS__)) { std::printf("failure L%d: %s\n", __LINE__, #__VA_ARGS__); return 1; } } while (false)

static int portable(std::string_view name) {
    Model m;
    m.session.observed = true;
    if (name == "C01") {
        CHECK(valid(defaults) && valid(Bindings{}));
        CHECK(!valid({defaults[0],defaults[0]}));
        for (unsigned key : {0u, 0x5bu, 0x5cu, 0x1bu, 0x7bu, 0x09u, 0x2eu, 0x73u})
            CHECK(!input::Chord{modifiers,key}.valid());
        for (unsigned mod : {0u,1u,2u,4u,8u,14u}) CHECK(!input::Chord{mod,0x78}.valid());
        m.session.safe = true;
        CHECK(!m.accepts({Command::Toggle,Source::Hotkey,1}));
        CHECK(m.accepts({Command::Show,Source::Panel,1}));
    } else if (name == "C02") {
        const auto local = [&](Command c) {
            if (!m.accepts({c,Source::Keyboard,1})) return false;
            m.apply(c);
            return true;
        };
        CHECK(m.accepts({Command::Toggle,Source::Hotkey,1}));
        CHECK(m.accepts({Command::Suspend,Source::Hotkey,1}));
        CHECK(!m.accepts({Command::Confirm,Source::Hotkey,1}));
        m.apply(Command::Toggle);
        CHECK(m.visible && !local(Command::Up));
        m.focused = true;
        CHECK(!local(static_cast<Command>(88)));
        CHECK(local(Command::Left) && m.selected == 4 && local(Command::Right) && m.selected == 0);
        CHECK(local(Command::Down) && local(Command::Confirm) && m.confirmed == 1);
        CHECK(local(Command::Up) && local(Command::Cancel) && !m.visible && !local(Command::Down));
        m.apply(Command::Show);
        m.apply(Command::Dismiss);
        CHECK(!m.visible);
    } else if (name == "C03") {
        CHECK(!repeated(1) && repeated(0x40000001));
        Intent old{Command::Toggle,Source::Hotkey,1};
        CHECK(m.accepts(old));
        m.invalidate();
        CHECK(!m.accepts(old));
        CHECK(m.accepts({Command::Toggle,Source::Hotkey,2}));
        CHECK(!m.accepts({Command::Down,Source::Gesture,2}));
    } else if (name == "C05") {
        Gesture g;
        CHECK(!g.begin(1,2) && g.begin(1,3));
        g.move(1,1,1);
        CHECK(g.phase == Gesture::Phase::Pending && !g.finish(1));
        CHECK(g.begin(2,3));
        g.move(2,30,30);
        CHECK(!g.finish(2));
        CHECK(g.begin(3,3));
        g.move(3,6,1);
        CHECK(g.horizontal && g.progress == .5f && !g.finish(2));
        g.move(3,-42,0);
        CHECK(g.progress == -1 && g.finish(3) == Command::Left && !g.finish(3));
        for (auto c : {Command::Right,Command::Down,Command::Up}) {
            CHECK(g.begin(4,3));
            g.move(4,c == Command::Right ? 20.f : 0.f,c == Command::Right ? 0.f : c == Command::Down ? -24.f : 24.f);
            CHECK(g.finish(4) == c);
        }
        CHECK(g.begin(5,3));
        g.move(5,0,20);
        g.cancel();
        g.move(5,0,22);
        CHECK(!g.finish(5));
        CHECK(g.begin(6,3));
        g.move(5,0,24);
        CHECK(!g.finish(5) && g.phase == Gesture::Phase::Pending);
        g.cancel();
        m.visible = m.focused = true;
        Intent late{Command::Down,Source::Gesture,m.generation};
        CHECK(m.accepts(late));
        ++m.generation;
        CHECK(!m.accepts(late));
        CHECK(g.begin(6,3));
        g.move(6,24,0);
        g.move(6,24,24);
        CHECK(!g.finish(6));
        CHECK(g.begin(7,3));
        g.move(7,std::numeric_limits<float>::infinity(),0);
        CHECK(!g.finish(7));
    } else if (name == "C06") {
        m.apply(Command::Show);
        m.apply(Command::Suspend);
        CHECK(!m.visible && !m.session.global());
        auto& s = m.session;
        s.locked = s.sleeping = s.disconnected = true;
        s.sleeping = false;
        CHECK(!s.interactive());
        s.locked = false;
        CHECK(!s.interactive());
        s.disconnected = false;
        CHECK(s.interactive() && !s.global());
        s.manual = false;
        CHECK(s.global());
        s.uncertain = true;
        CHECK(!s.global() && m.accepts({Command::Show,Source::Panel,m.generation}));
        s.uncertain = false;
        s.observed = false;
        CHECK(!s.global());
    } else return 2;
    return 0;
}

#ifdef _WIN32
static int conflict() {
    Hotkeys h(nullptr);
    CHECK(h.change(0, defaults[0]) == ERROR_HOTKEY_ALREADY_REGISTERED);
    CHECK(!h.change(1, defaults[1]) && h.active() == 1);
    CHECK(h.change(0, defaults[1]) == ERROR_INVALID_PARAMETER);
    CHECK(!h.change(0, {modifiers, firstKey}));
    const int keep = h.id(0);
    CHECK(h.change(0, defaults[0]) == ERROR_HOTKEY_ALREADY_REGISTERED);
    CHECK(h.id(0) == keep && h.binding(0).key == firstKey && h.active() == 2);
    Model m;
    CHECK(m.accepts({Command::Show,Source::Panel,1}));
    h.clear();
    CHECK(!h.active());
    CHECK(h.change(0,defaults[0]) == ERROR_HOTKEY_ALREADY_REGISTERED && !h.active());
    return 0;
}

static int collision() {
    wchar_t path[MAX_PATH]{};
    auto n = GetModuleFileName(nullptr,path,MAX_PATH);
    CHECK(n && n < MAX_PATH);
    Hotkeys owner(nullptr);
    CHECK(!owner.change(0,defaults[0]));
    CHECK(_wspawnl(_P_WAIT,path,path,L"conflict",nullptr) == 0);
    owner.clear();
    Hotkeys h(nullptr);
    CHECK(!h.change(0,defaults[0]) && !h.change(1,defaults[1]));
    const auto old = h.id(0);
    auto message = MAKELPARAM(modifiers, defaults[0].key);
    Sleep(32); // Cross the conservative same-tick configuration barrier.
    CHECK(h.resolve(old,message,GetTickCount()) == Command::Toggle);
    CHECK(h.resolve(h.id(1),MAKELPARAM(modifiers, defaults[1].key),GetTickCount()) == Command::Suspend);
    CHECK(!h.change(0,defaults[0]) && h.id(0) == old);
    CHECK(!h.change(0,{modifiers,firstKey}) && h.id(0) != old);
    CHECK(!h.resolve(old,message,GetTickCount()) && !h.resolve(h.id(0),message,GetTickCount()));
    CHECK(!h.change(0,{}) && h.active() == 1);
    h.clear();
    CHECK(!h.active());
    return 0;
}

static void snapshot() {
    DWORD handles{};
    PROCESS_MEMORY_COUNTERS_EX mem{};
    if (GetProcessHandleCount(GetCurrentProcess(), &handles) &&
        GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&mem), sizeof mem))
        std::printf("handles=%lu ws=%zu privateBytes=%zu\n",handles,mem.WorkingSetSize,mem.PrivateUsage);
    else std::puts("resources NOT MEASURED");
}

static int cycles() {
    Hotkeys keys(nullptr);
    snapshot();
    for (int i = 0; i < 30; ++i) {
        CHECK(!keys.change(0,defaults[0]) && !keys.change(1,defaults[1]));
        CHECK(keys.active() == 2);
        keys.clear();
        CHECK(!keys.active() && !keys.cleanupError());
    }
    snapshot();
    std::puts("cycles=30 remaining=0");
    return 0;
}

static int provider() {
    Touchpad pad;
    pad.probe();
    std::printf("probe=%d hr=%ld\n",static_cast<int>(pad.status),pad.error);
    pad.start(nullptr,1,nullptr,nullptr,false); // No enabled controller or input.
    std::printf("create=%d hr=%ld subscriptions=%u\n",static_cast<int>(pad.status),pad.error,pad.subscriptions);
    CHECK(pad.status != Touchpad::Status::Active);
    if (pad.status == Touchpad::Status::Ready) {
        CHECK(pad.subscriptions == 5 && pad.controllersCreated == 1);
        CHECK(pad.gesture.begin(1,3));
        pad.gesture.move(1,0,-24);
        pad.stop();
        CHECK(!pad.subscriptions && !pad.gesture.finish(1));
        pad.start(nullptr,2,nullptr,nullptr,false);
        CHECK(pad.status == Touchpad::Status::Ready && pad.subscriptions == 5);
        CHECK(pad.controllersCreated == 1 && !pad.gesture.finish(1));
        std::printf("reconnect controllers=%u subscriptions=%u\n", pad.controllersCreated, pad.subscriptions);
        pad.cancel();
    }
    else CHECK(!pad.subscriptions);
    pad.stop();
    std::printf("after stop=%u\n",pad.subscriptions);
    CHECK(!pad.subscriptions);
    return 0;
}
#endif

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::string_view name(argv[1]);
#ifdef _WIN32
    if (name == "conflict") return conflict();
    if (name == "C04") return collision();
    if (name == "C06_native") return cycles();
    if (name == "C06_provider") return provider();
#endif
    return portable(name);
}
