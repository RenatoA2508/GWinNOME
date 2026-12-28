#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace render {

enum class Variant { a, b, c, d };
enum class Failure { none, initialization, surface, allocation, present, recreate, removed, reset, rebuild, close_init };
enum class Content { own, thumbnail, capture };
constexpr unsigned max_cards = 20;
constexpr unsigned max_captures = 2;
constexpr unsigned pool_buffers = 2;
constexpr unsigned max_capture_edge = 1600;

struct Rect {
    float x{}, y{}, w{}, h{};
};
struct PixelRect {
    int left{}, top{}, right{}, bottom{};
};
inline float scale(unsigned dpi) { return static_cast<float>(dpi) / 96.f; }
inline PixelRect pixels(Rect r, unsigned dpi, int origin_x = 0, int origin_y = 0) {
    const float s = scale(dpi);
    return {origin_x + static_cast<int>(std::lround(r.x*s)),
            origin_y + static_cast<int>(std::lround(r.y*s)),
            origin_x + static_cast<int>(std::lround((r.x+r.w)*s)),
            origin_y + static_cast<int>(std::lround((r.y+r.h)*s))};
}
inline Rect fit(float width, float height, Rect area) {
    if (width <= 0 || height <= 0 || area.w <= 0 || area.h <= 0) return {};
    const float s = std::min(area.w / width, area.h / height);
    return {area.x + (area.w-width*s)/2, area.y + (area.h-height*s)/2, width*s, height*s};
}

struct Generation {
    std::uint64_t value{1};
    void advance() { ++value; }
    bool accepts(std::uint64_t token) const { return value == token; }
};
struct Card {
    unsigned id{};
    std::uint64_t generation{};
    Rect box{};
    float opacity{1};
    bool visible{};
    Content content{Content::own};
};
struct Scene {
    Generation generation;
    bool visible{}, alpha{true}, clip{true}, dark{true}, moved{};
    unsigned count{5};
    std::array<Card, max_cards> cards{};
    void layout(float width, float height, Content content) {
        const unsigned columns = count == 1 ? 1u : (count <= 5 ? 3u : 5u);
        const unsigned rows = (count + columns - 1) / columns;
        const float dx = width / static_cast<float>(columns);
        const float dy = (height-34.f) / static_cast<float>(rows);
        for (unsigned i = 0; i < cards.size(); ++i) {
            cards[i] = {i+1, generation.value,
                {static_cast<float>(i % columns)*dx + (moved ? 19.f : 8.f),
                 static_cast<float>(i / columns)*dy + 38.f,
                 std::max(0.f, dx-28.f), std::max(0.f, dy-12.f)},
                alpha && count > 1 ? (i % 3 == 0 ? 1.f : (i % 3 == 1 ? .55f : 0.f)) : 1.f,
                visible && i < count && dy >= 42.f && dx >= 70.f, content};
        }
    }
};
struct Motion {
    static constexpr double duration = .38;
    float from{}, to{};
    double start{};
    bool active{};
    float at(double now) const {
        if (!active) return to;
        const float p = static_cast<float>(std::clamp((now-start)/duration, 0., 1.));
        return from + (to-from)*p;
    }
    void reverse(double now, bool reduced) {
        from = at(now);
        to = to == 0.f ? 1.f : 0.f;
        start = now;
        active = !reduced && from != to;
    }
    void settle(float value) { from = to = value; active = false; }
};
constexpr unsigned long long pool_bytes(int width, int height) {
    if (width <= 0 || height <= 0) return 0;
    return 4ull * pool_buffers * static_cast<unsigned>(width) * static_cast<unsigned>(height);
}
struct Resources {
    unsigned thumbnails{}, captures{}, animations{};
    unsigned long long pool{};
    bool quiescent() const { return !(thumbnails || captures || animations || pool); }
};

} // namespace render
