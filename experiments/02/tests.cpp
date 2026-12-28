#include "scene.hpp"
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    using namespace render;
    if (argc != 2) return 2;
    const std::string_view name = argv[1];
    bool ok = false;
    if (name == "geometry") {
        ok = true;
        for (const unsigned dpi : {96u, 120u, 144u, 192u}) {
            const auto p = pixels({-8, 8, 96, 48}, dpi, -1920);
            ok &= p.left < -1920 && p.top > 0 && p.right-p.left == static_cast<int>(dpi)
                && p.bottom-p.top == static_cast<int>(dpi/2);
        }
        const auto fitted = fit(400, 200, {10, 12, 100, 100});
        ok &= fitted.x == 10 && fitted.y == 37 && fitted.w == 100 && fitted.h == 50
            && fit(0, 4, {0, 0, 1, 1}).w == 0;
        Scene scene;
        scene.count = 20;
        scene.visible = true;
        scene.layout(800, 520, Content::own);
        ok &= scene.cards[19].visible && scene.cards[19].id == 20;
        scene.visible = false;
        scene.layout(800, 520, Content::own);
        ok &= !scene.cards[0].visible;
    } else if (name == "generations") {
        Generation session, graphics;
        const auto old = session.value;
        const auto live = graphics.value;
        session.advance();
        Resources resources{20, 2, 1, 2*pool_bytes(640, 480)};
        ok = !session.accepts(old) && graphics.accepts(live) && !resources.quiescent()
            && resources.pool == 4'915'200 && pool_bytes(-1, 2) == 0;
        resources = {};
        ok &= resources.quiescent();
    } else if (name == "motion") {
        Motion motion;
        motion.reverse(1., false);
        const float middle = motion.at(1.19);
        motion.reverse(1.19, false);
        ok = std::abs(middle-.5f) < .001f && motion.at(1.19) == middle
            && motion.at(2.) == 0.f;
        motion.settle(0);
        motion.reverse(2.1, true);
        ok &= !motion.active && motion.at(2.1) == 1.f;
    }
    std::cout << name << " verified=" << ok << '\n';
    return ok ? 0 : 1;
}
