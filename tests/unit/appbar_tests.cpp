#include "core/appbar_policy.hpp"

#include <iostream>
#include <string_view>

using namespace gwin::appbar;

namespace {

bool geometry() {
    const Display primary{{0, 0, 1920, 1080}, {0, 24, 1920, 1032}, {}, 120};
    const auto queried = strip(primary, {36, 24, 1920, 1080});
    if (queried != Box{36, 24, 1920, 77} || strip(primary, {36, 25, 1920, 1080}) ||
        strip(primary, {-1, 24, 1920, 1080}) ||
        grant_matches({36, 24, 1920, 78}, *queried, primary) ||
        !grant_matches({40, 24, 1920, 77}, *queried, primary)) return false;

    Snapshot base{};
    base.count = 2;
    base.displays[0] = primary;
    base.displays[1] = {{-1440, -200, 0, 700}, {-1440, -200, 0, 652}, {}, 96};
    const auto expected = with_reservation(base, *queried);
    return expected.displays[0].work == Box{0, 77, 1920, 1032} && expected.displays[1] == base.displays[1];
}

bool cancellation() {
    Intent intent{};
    if (!intent.submit(Command::reserve)) return false;
    const auto during_native_call = intent.generation;
    intent.pending = Command::idle;
    if (!intent.current(during_native_call) || intent.submit(Command::reserve) ||
        !intent.submit(Command::withdraw) || intent.submit(Command::reserve) ||
        intent.current(during_native_call)) return false;
    if (!intent.submit(Command::stop) || intent.pending != Command::stop ||
        intent.submit(Command::withdraw) || intent.submit(Command::reserve)) return false;
    return !intent.current(during_native_call);
}

bool restoration() {
    Stability evidence;
    return !evidence.observe(true, 0) && !evidence.observe(true, 249) &&
           !evidence.observe(false, 250) && !evidence.observe(true, 251) &&
           !evidence.observe(true, 500) && evidence.observe(true, 501);
}

} // namespace

int main(int argc, char** argv) {
    const std::string_view test = argc == 2 ? argv[1] : "";
    const bool ok = test == "geometry" ? geometry() :
                    test == "cancellation" ? cancellation() : test == "restoration" && restoration();
    std::cout << test << (ok ? " PASS\n" : " FAIL\n");
    return ok ? 0 : 1;
}
