#include "policy.hpp"

#include <array>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <string_view>

using namespace preview;

namespace {
void expect(bool actual, const char* message) {
    if (!actual) {
        std::cerr << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void geometry() {
    const auto wide = fit({1920, 1080}, {11, 20, 400, 400});
    expect(wide.x == 11 && wide.y == 107 && wide.width == 400 && wide.height == 225,
           "Landscape letterbox and odd-pixel centering");
    const auto tall = fit({600, 1200}, {30, 40, 800, 400});
    expect(tall.x == 330 && tall.y == 40 && tall.width == 200 && tall.height == 400,
           "Portrait pillarbox");
    expect(fit({1920, 1080}, {0, 0, 1, 1}).height == 1, "At least one visible pixel");
    expect(fit({INT_MAX, INT_MAX}, {0, 0, INT_MAX, INT_MAX}).height == INT_MAX, "Wide product");
    expect(!fit({0, 1}, {0, 0, 60, 60}).width, "Missing source");
    expect(!fit({1, 1}, {0, 0, 60, -1}).height, "Invalid destination");
    for (auto count : {1, 5, 10, 20}) {
        for (int i = 0; i < count; ++i) {
            auto cell = grid_cell(i, count, {0, 0, 719, 483});
            auto image = fit({480, 300}, cell);
            expect(image.width > 0 && image.height > 0 && image.x >= cell.x && image.y >= cell.y &&
                   image.x + image.width <= cell.x + cell.width &&
                   image.y + image.height <= cell.y + cell.height, "Image inside cell");
            for (int j = 0; j < i; ++j) {
                auto other = grid_cell(j, count, {0, 0, 719, 483});
                expect(other.x + other.width <= cell.x || other.y + other.height <= cell.y,
                       "Distinct row-major tiles");
            }
        }
    }
}

void filtering() {
    WindowFacts w{};
    w.visible = w.top_level = true;
    expect(eligible(w), "Ordinary top-level");
    w.owned = true;
    expect(!eligible(w), "Owned popup");
    w.app_window = true;
    expect(eligible(w), "Explicit application window");
    for (auto flag : {&WindowFacts::tool, &WindowFacts::no_activate, &WindowFacts::cloaked,
                      &WindowFacts::own_process, &WindowFacts::shell_surface}) {
        w.*flag = true;
        expect(!eligible(w), "Excluded even with APPWINDOW");
        w.*flag = false;
    }
    w.visible = false;
    expect(!eligible(w), "Hidden source");
    w.visible = true;
    w.top_level = false;
    expect(!eligible(w), "Child window");
    expect(listing(w) == Reason::child, "Reason retained");
    for (auto reason : {Reason::destroyed, Reason::hidden, Reason::own_process, Reason::cloaked,
                        Reason::unreadable, Reason::tool, Reason::owned}) {
        auto decision = evaluate(reason, true, false, Protection::none_known);
        expect(!decision.list && !decision.overview && decision.dynamic != Status::ready, "Filtered");
    }
    auto empty = evaluate(Reason::allowed, false, false, Protection::none_known);
    expect(empty.list && !empty.overview && empty.dynamic == Status::unavailable, "Missing bounds");
    auto iconic = evaluate(Reason::allowed, false, true, Protection::none_known);
    expect(iconic.list && iconic.overview && iconic.dynamic == Status::minimized, "Iconic placeholder");
    expect(evaluate(Reason::allowed, true, false, Protection::unknown).dynamic ==
           Status::unknown_affinity, "Unknown affinity withheld");
    expect(evaluate(Reason::allowed, true, true, Protection::detected).dynamic ==
           Status::restricted, "Restriction retained even when iconic");
}

class Probe final : public Provider {
public:
    Source current{};
    int registrations{}, releases{}, placements{};
    bool fail_attach{}, fail_place{}, fail_release{};
    Error attach(Source source) override {
        expect(!current && source, "Double registration or null source");
        if (fail_attach) return {L"register", 1};
        current = source;
        ++registrations;
        return {};
    }
    Error release() override {
        expect(current != 0, "Released nonexistent source");
        if (fail_release) return {L"release", 2};
        current = 0;
        ++releases;
        return {};
    }
    Error place(Box area) override {
        expect(current && area.width > 0 && area.height > 0, "Invalid placement");
        ++placements;
        return fail_place ? Error{L"update", 3} : Error{};
    }
};

void lifecycle() {
    Probe backend;
    Session s;
    const Box area{2, 4, 60, 120};
    auto sync = [&](Source src, Status status) { return s.sync(backend, src, status, area); };
    expect(sync(0, Status::empty).status == Status::empty, "Initial state");
    for (int i = 0; i < 30; ++i) {
        expect(sync(1, Status::ready).status == Status::submitted, "Submit");
        expect(s.bound() == 1, "Bound identity");
        expect(sync(1, Status::ready).status == Status::submitted, "Resize same source");
        expect(sync(2, Status::ready).status == Status::submitted, "Switch source");
        expect(sync(2, Status::hidden).status == Status::hidden, "Hide");
        expect(!s.bound(), "No hidden relationship");
    }
    expect(backend.registrations == 60 && backend.releases == 60 && backend.placements == 90,
           "Balanced registration counts after 30 cycles");
    for (auto state : {Status::minimized, Status::unavailable, Status::restricted, Status::empty}) {
        sync(1, Status::ready);
        expect(sync(1, state).status == state && !backend.current, "Withdraw unavailable content");
    }
    backend.fail_attach = true;
    expect(sync(1, Status::ready).error.code == 1 && !s.bound(), "Failed registration");
    backend.fail_attach = false;
    backend.fail_place = true;
    expect(sync(1, Status::ready).error.code == 3 && !s.bound(), "Rollback failed placement");
    backend.fail_release = true;
    auto failed = sync(1, Status::ready);
    expect(failed.error.code == 3 && failed.cleanup_error.code == 2, "Both errors preserved");
    backend.fail_place = false;
    expect(sync(2, Status::ready).cleanup_error.code == 2 && backend.current == 1,
           "Failed release prevents replacement");
    backend.fail_release = false;
    expect(s.sync(backend, 1, Status::ready, {}).status == Status::unavailable &&
           !s.bound(), "Empty preview area releases");
    expect(sync(0, Status::ready).status == Status::unavailable, "No null source registration");
    expect(backend.registrations == backend.releases, "All handles accounted for");
}
void partial_failure() {
    std::array<Probe, 5> backends;
    std::array<Session, 5> slots;
    auto sync = [&](size_t i, Status status) {
        return slots[i].sync(backends[i], i+1, status, {0,0,100,60});
    };
    backends[1].fail_attach = true;
    for (size_t i = 0; i < slots.size(); ++i)
        expect(sync(i, Status::ready).status == (i == 1 ? Status::api_error : Status::submitted),
               "Registration failure isolated to one slot");
    backends[1].fail_attach = false;
    expect(sync(1, Status::ready).status == Status::submitted, "Individual retry");
    backends[2].fail_place = true; // Source disappears between inspection and geometry submission.
    expect(sync(2, Status::ready).status == Status::api_error && !slots[2].bound(), "Stale source cleanup");
    for (size_t i = 0; i < slots.size(); ++i) {
        expect((slots[i].bound() != 0) == (i != 2), "Other slots retain their relationship");
        sync(i, Status::hidden);
        expect(backends[i].registrations == backends[i].releases, "Ends balanced");
    }
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) return EXIT_FAILURE;
    const std::string_view suite(argv[1]);
    if (suite == "geometry") geometry();
    else if (suite == "eligibility") filtering();
    else if (suite == "lifecycle") lifecycle();
    else if (suite == "partial") partial_failure();
    else return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
