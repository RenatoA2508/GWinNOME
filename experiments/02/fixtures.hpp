#pragma once
#include "native.hpp"

namespace render {

class Fixtures {
public:
    Fixtures(HWND notify, Counters& counts) : notify_(notify), counts_(counts) {}
    void configure(unsigned count, bool capture = false, bool minimized_first = false);
    void clear();
    void resize_first();
    void minimize_first();
    void close(unsigned index, UINT generation);
    bool protect_first();
    HWND eligible(unsigned index, bool allow_minimized = false) const;
    UINT generation(unsigned index) const { return entries_.at(index).generation; }
    static constexpr UINT changed = WM_APP+1;
    static constexpr UINT close_requested = WM_APP+3;
private:
    struct Entry {
        Fixtures* owner{};
        Window window;
        HWND identity{};
        unsigned index{}, tick{}, generation{};
        bool protected_or_uncertain{};
    };
    static LRESULT CALLBACK proc(HWND, UINT, WPARAM, LPARAM);
    std::array<Entry, max_cards> entries_{};
    HWND notify_;
    Counters& counts_;
};

class Thumbnails {
public:
    ~Thumbnails() { clear(); }
    HRESULT clear() noexcept;
    void update(HWND target, const Fixtures& fixtures, const Scene& scene, UINT dpi, bool crop);
    unsigned count() const;
    HRESULT last_error() const { return last_error_; }
private:
    struct Relation { HTHUMBNAIL handle{}; UINT generation{}; };
    HRESULT release(Relation& relation) noexcept;
    std::array<Relation, max_cards> relations_{};
    HRESULT last_error_{S_OK};
};
} // namespace render
