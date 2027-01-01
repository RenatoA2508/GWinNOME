#pragma once
#include "overview_layout.hpp"
#include "favorites_dash.hpp"
#include "platform/windows/previews/dwm_thumbnail.hpp"
#include "ui/rendering/cards.hpp"

namespace gwin::ui {

class OverviewController;

struct OverviewHostMetrics {
    std::chrono::microseconds create{}, layout{}, first_paint{}, first_draw{};
    size_t visible{};
    bool painted{}, drew{}, accelerated{};
};

class OverviewHost {
public:
    static constexpr UINT foreground_check = WM_APP + 21;
    OverviewHost(OverviewController& owner, MonitorView display, bool fallback, bool preview_layout,
                 bool spanish, Tick started, bool creation_fault)
        : owner_(owner), display_(display), fallback_(fallback), spanish_(spanish),
          preview_layout_(preview_layout), creation_fault_(creation_fault), renderer_(fallback, true), started_(started) {}
    ~OverviewHost();
    OverviewHost(const OverviewHost&) = delete;
    OverviewHost& operator=(const OverviewHost&) = delete;

    const OverviewHostMetrics& metrics() const { return metrics_; }

private:
    friend class OverviewController;
    struct Button {
        HWND window{};
        Token token;
        RECT bounds{}, card{};
        Rect content;
        std::wstring label;
        std::wstring accessible;
        bool enabled{};
    };
    struct WorkspaceButton {
        HWND window{};
        std::optional<overview::GroupKey> key;
        RECT bounds{};
        std::wstring label;
        bool checked{};
    };

    static LRESULT CALLBACK procedure(HWND, UINT, WPARAM, LPARAM);
    static LRESULT CALLBACK search_control(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
    LRESULT message(UINT, WPARAM, LPARAM);
    bool create(HWND inspector);
    bool placement_current() const;
    bool available() const;
    bool visible() const;
    bool keyboard(MSG&);
    void dash_context(FavoritesDash::Removal);
    bool controls();
    HWND make_control(const wchar_t* type, DWORD style, int id);
    void labels();
    void font();
    bool layout(size_t page);
    void layout_workspaces(RECT);
    bool relayout(size_t page);
    void destroy();
    bool navigable(size_t slot) const;
    std::optional<overview::Point> center(HWND control) const;
    void focus_card(size_t slot);
    HWND tab_edge(bool backwards) const;
    void focus_edge(bool backwards);
    void turn_page(bool next);
    void focus_workspace();
    void step_workspace(WPARAM key, std::optional<overview::GroupKey> from = {});
    void sync_previews(bool allow_new = true);
    void clear_previews();
    void paint_content(HDC);
    void announce_previews();

    OverviewController& owner_;
    MonitorView display_;
    bool fallback_{}, spanish_{}, preview_layout_{}, creation_fault_{}, checking_{}, destroying_{};
    windows::DwmPreviews::Statuses preview_status_{};
    HWND host_{}, status_{}, previous_{}, next_{}, exit_{}, evaluate_{}, assessment_{}, activate_{}, applications_{};
    HWND search_label_{}, search_{};
    HWND workspace_status_{}, workspace_previous_{}, workspace_next_{};
    HWND empty_view_{};
    std::array<WorkspaceButton, 5> workspaces_{};
    std::wstring workspace_status_text_;
    bool composing_{}, search_posted_{};
    bool activation_input_{};
    HFONT font_{};
    HBRUSH background_{};
    UINT dpi_{96};
    RECT client_{};
    std::wstring status_text_, assessment_text_;
    overview::Page page_;
    std::array<Button, overview::page_limit> buttons_{};
    std::optional<FavoritesDash> dash_;
    bool dash_double_{};
    workspace::Cards renderer_;
    Tick started_{};
    OverviewHostMetrics metrics_;
};

} // namespace gwin::ui
