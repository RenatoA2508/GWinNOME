#pragma once
#include "overview_layout.hpp"
#include "platform/windows/previews/dwm_thumbnail.hpp"
#include "ui/rendering/cards.hpp"

namespace gwin::ui {

enum class OverviewIntent { refresh, topology };

struct OverviewMetrics {
    std::chrono::microseconds create{}, project{}, layout{}, first_paint{}, first_draw{}, ready{};
    size_t visible{};
    bool painted{}, drew{}, accelerated{};
};

class OverviewHost {
public:
    using Dispatch = void (*)(void*, OverviewIntent);
    OverviewHost(void* owner, Dispatch dispatch, bool fallback, bool experimental_previews, bool fixtures_only,
                 const State& state, windows::DwmPreviews& previews)
        : owner_(owner), dispatch_(dispatch), force_fallback_(fallback),
          experimental_previews_(experimental_previews), fixtures_only_(fixtures_only), state_(state), previews_(previews),
          renderer_(fallback, true) {}
    ~OverviewHost();
    OverviewHost(const OverviewHost&) = delete;
    OverviewHost& operator=(const OverviewHost&) = delete;

    bool open(HWND inspector, const Snapshot&, bool spanish);
    void update(const Snapshot&, bool spanish);
    void revoke();
    bool keyboard(MSG&);
    const OverviewMetrics& metrics() const { return metrics_; }
    bool visible() const { return host_ && model_.lifecycle() == overview::Lifecycle::visible; }

private:
    struct Button {
        HWND window{};
        Token token;
        RECT bounds{};
        Rect content;
        std::wstring label;
        std::wstring accessible;
        bool enabled{};
    };

    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    LRESULT message(UINT, WPARAM, LPARAM);
    bool controls();
    HWND make_control(const wchar_t* type, DWORD style, int id);
    void labels();
    void font();
    void layout(size_t page);
    void select(size_t slot);
    void close();
    void destroy();
    void focus_card(size_t slot);
    void turn_page(bool next);
    void sync_previews(bool allow_new = true);
    void clear_previews();
    void paint_content(HDC);
    void announce_previews();

    void* owner_;
    Dispatch dispatch_;
    bool force_fallback_{}, fallback_{}, spanish_{}, experimental_previews_{}, fixtures_only_{}, preview_layout_{}, checking_{},
         destroying_{};
    const State& state_;
    windows::DwmPreviews& previews_;
    windows::DwmPreviews::Statuses preview_status_{};
    Tick preview_deadline_{};
    HWND host_{}, status_{}, previous_{}, next_{}, exit_{};
    HFONT font_{};
    HBRUSH background_{};
    UINT dpi_{96};
    Rect monitor_;
    RECT client_{};
    std::wstring status_text_;
    overview::Model model_;
    overview::Page page_;
    std::array<Button, overview::page_limit> buttons_{};
    workspace::Cards renderer_;
    Tick started_{};
    OverviewMetrics metrics_;
};

} // namespace gwin::ui
