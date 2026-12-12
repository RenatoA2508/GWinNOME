#include "native.hpp"

#include <iostream>

using namespace preview;
namespace {
// Fault injection only at the documented register/query boundary, using our own HWNDs.
class DestroyOnPlacement final : public Provider {
public:
    DestroyOnPlacement(HWND dest, HWND source) : thumbnail(dest), source_(source) {}
    Error attach(Source source) override { return thumbnail.attach(source); }
    Error place(Box box) override {
        if (source_) {
            DestroyWindow(source_);
            source_ = nullptr;
        }
        return thumbnail.place(box);
    }
    Error release() override { return thumbnail.release(); }
    Thumbnail thumbnail;
private:
    HWND source_;
};
}

int main() {
    auto make = [](DWORD style, HWND parent) {
        return CreateWindowExW(0, L"STATIC", L"01A native test", style, 10, 10, 100, 80,
                               parent, nullptr, GetModuleHandleW(nullptr), nullptr);
    };
    auto dest = make(WS_OVERLAPPEDWINDOW, nullptr);
    auto good = make(WS_OVERLAPPEDWINDOW, nullptr);
    auto doomed = make(WS_OVERLAPPEDWINDOW, nullptr);
    auto child = make(WS_CHILD, good);
    if (!dest || !good || !doomed || !child) return 1;
    Thumbnail stable(dest), invalid(dest);
    DestroyOnPlacement race(dest, doomed);
    Session a,b,c;
    Box box{0,0,80,60};
    auto first = a.sync(stable, reinterpret_cast<Source>(good), Status::ready, box);
    auto bad = b.sync(invalid, reinterpret_cast<Source>(child), Status::ready, box);
    auto lost = c.sync(race, reinterpret_cast<Source>(doomed), Status::ready, box);
    // The compositor may invalidate immediately or accept a last placement.
    auto cleared = c.sync(race, 0, Status::unavailable, box);
    auto still_good = a.sync(stable, reinterpret_cast<Source>(good), Status::ready, box);
    auto finish = a.sync(stable, 0, Status::hidden, box);
    std::cout << "child registration error=" << bad.error.code << " geometry after destroy="
              << lost.error.code << " invalidations=" << race.thumbnail.invalidated << '\n';
    bool ok = first.status == Status::submitted && bad.error && !b.bound() && !IsWindow(doomed) &&
              invalid.failed_register == 1 && !cleared.cleanup_error && !c.bound() &&
              race.thumbnail.registrations == race.thumbnail.releases + race.thumbnail.invalidated &&
              still_good.status == Status::submitted && finish.status == Status::hidden && !a.bound();
    DestroyWindow(good);
    DestroyWindow(dest);
    return ok ? 0 : 1;
}
