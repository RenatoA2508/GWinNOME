#pragma once

#include "../../core/application_catalog.hpp"
#include "observation.hpp"

#include <atomic>
#include <mutex>
#include <thread>

namespace gwin::windows {

// Windows supplies collation data. Fold invariant case and decomposed Latin
// accents for ES/EN search, preserving other scripts and the original label.
std::wstring application_search_key(std::wstring_view);

enum class CatalogFault { none, unavailable, slow_once, empty };
constexpr std::size_t icon_batch_limit = 8;
constexpr int icon_pixel_limit = 96;
inline const catalog::Identity launch_fixture_identity{catalog::IdentityKind::launch_fixture, L"GWinNOME.062A.Fixture"};
constexpr auto launch_fixture_slot = static_cast<std::size_t>(-1);

struct CatalogJob {
    std::uint64_t serial{};
    catalog::Generation generation{};
    Tick deadline{};
    int pixels{}; // Zero means enumerate the catalog.
    std::vector<std::size_t> slots;
    bool include_launch_fixture{};
};

struct AppIcon {
    std::size_t slot{};
    int width{}, height{};
    std::vector<std::uint32_t> pixels; // Top-down BGRA, no native ownership.
};

struct CatalogResult {
    CatalogJob job;
    std::shared_ptr<const catalog::Snapshot> snapshot;
    std::vector<AppIcon> icons;
    std::chrono::microseconds elapsed{};
    bool expired{};
};

class ApplicationSource {
public:
    ~ApplicationSource();
    ApplicationSource() = default;
    ApplicationSource(const ApplicationSource&) = delete;
    ApplicationSource& operator=(const ApplicationSource&) = delete;

    bool submit(CatalogJob, CatalogFault);
    void invalidate(bool clear_locators = true);
    void park();
    void stop();
    void reap();
    std::optional<CatalogResult> take();

    HANDLE result_event() const { return ready_.get(); }
    HANDLE thread_handle() { return worker_.joinable() ? worker_.native_handle() : nullptr; }
    bool busy() const { return busy_; }
    bool retiring() const { return retiring_.load(); }

private:
    bool start(CatalogFault);
    void run(CatalogFault);
    Handle wake_, ready_;
    std::mutex mutex_;
    std::thread worker_;
    std::optional<CatalogJob> job_;
    std::optional<CatalogResult> result_;
    std::atomic<std::uint64_t> wanted_{};
    std::atomic<bool> purge_{}, retiring_{};
    bool busy_{}, stopping_{};
};

} // namespace gwin::windows
