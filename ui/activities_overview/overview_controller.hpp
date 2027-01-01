#pragma once
#include "application_grid.hpp"
#include "overview_host.hpp"

namespace gwin::ui {

enum class OverviewIntent { refresh, topology, evaluate, activate_fixture, selection_changed, applications, closed };

struct OverviewMetrics {
    std::chrono::microseconds project{}, ready{}, close{}, transfer{};
    size_t transfers{};
    bool rolled_back{};
};

class OverviewController {
public:
    using Dispatch = void (*)(void*, OverviewIntent, HWND);
    OverviewController(void* owner, Dispatch dispatch, bool fallback, bool experimental_previews,
                       bool fixtures_only, bool creation_fault, bool interaction, bool pilot,
                       const State& state, windows::DwmPreviews& previews)
        : owner_(owner), dispatch_(dispatch), force_fallback_(fallback), experimental_previews_(experimental_previews),
          fixtures_only_(fixtures_only), creation_fault_(creation_fault), interaction_(interaction), pilot_(pilot),
          state_(state), previews_(previews) {}
    ~OverviewController();
    OverviewController(const OverviewController&) = delete;
    OverviewController& operator=(const OverviewController&) = delete;

    bool open(HWND inspector, const Snapshot&, bool spanish, HWND origin = nullptr);
    void update(const Snapshot&, bool spanish);
    void revoke();
    void foreground_changed();
    bool keyboard(MSG&);
    bool visible() const { return model_.lifecycle() == overview::Lifecycle::visible; }
    Id opening() const { return visible() ? model_.generation() : 0; }
    std::optional<Token> selection() const { return visible() ? model_.selection() : std::nullopt; }
    void assessment(const std::wstring& text);
    bool placeholders() const { return visible() && !experimental_previews_; }
    const OverviewMetrics& metrics() const { return metrics_; }
    std::span<const std::unique_ptr<OverviewHost>> hosts() const { return hosts_; }
    ApplicationGrid& applications() { return grid_; }
    const ApplicationGrid& applications() const { return grid_; }

private:
    friend class OverviewHost;
    void notify(OverviewIntent intent, HWND host = nullptr) { dispatch_(owner_, intent, host); }
    void close();
    void destroy();
    void surface_lost();
    void check_foreground(Id generation);
    bool owns_foreground(HWND) const;
    void open_applications(OverviewHost&, std::wstring_view query = {});
    void sync_dash();
    void back_from_applications();
    void topology_changed();
    void select(OverviewHost&, size_t);
    void select_workspace(OverviewHost&, overview::GroupKey);
    void navigate(OverviewHost&, HWND, overview::Direction);
    bool tab(OverviewHost&, HWND, bool backwards);
    bool activate(OverviewHost& from, OverviewHost& to);
    bool bind_previews(OverviewHost&);
    bool unbind_previews(OverviewHost&);
    bool updating_previews(OverviewHost&, std::span<const previews::Request>,
                           windows::DwmPreviews::Statuses&, bool allow_new);

    void* owner_;
    Dispatch dispatch_;
    bool force_fallback_{}, experimental_previews_{}, fixtures_only_{}, creation_fault_{}, interaction_{}, pilot_{}, retiring_{};
    const State& state_;
    windows::DwmPreviews& previews_;
    overview::Model model_;
    std::vector<std::unique_ptr<OverviewHost>> hosts_;
    OverviewHost* entry_{};
    OverviewHost* grid_host_{};
    HWND dash_menu_{};
    ApplicationLibrary library_;
    ApplicationGrid grid_{library_, this, [](void* controller) {
        static_cast<OverviewController*>(controller)->back_from_applications();
    }, [](void* controller) {
        static_cast<OverviewController*>(controller)->sync_dash();
    }, [](void* controller) {
        static_cast<OverviewController*>(controller)->foreground_changed();
    }};
    OverviewHost* preview_host_{};
    Id previous_destination_{};
    std::chrono::microseconds last_retirement_{};
    previews::Stamp stamp_;
    previews::Lease lease_;
    OverviewMetrics metrics_;
    bool foreground_check_pending_{};
};

} // namespace gwin::ui
