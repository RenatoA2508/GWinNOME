#pragma once

#include "core/launch.hpp"
#include "core/launch_registry.hpp"
#include "observation.hpp"
#include <array>

namespace gwin::windows {

enum class LaunchMode { disabled, fixture, win32, integrated
#ifdef GWIN_ACTIVATION_TEST
    , test_error, test_slow, test_hold, test_pilot, win32_check, win32_stale, win32_slow, win32_pilot,
    package_check, package_stale, package_slow, package_pilot, registry_check, registry_pilot
#endif
};

struct LaunchReport {
    enum class Update { validating, ready, denied, revoked, dispatched, returned, error, unknown, observed };
    Update update{};
    std::uint64_t gesture{};
    DWORD error{}, pid{};
    HRESULT activation_hr{};
    launch::Target target{};
    bool new_process{}, reused_process{}, activation_returned{};
    long long validation_us{}, dispatch_us{}, api_us{}, observation_us{};
    unsigned dispatches{}, returns{};
    launch::Clock::time_point dispatched_at{};
    bool finished{};
};

class ControlledLaunch {
public:
    enum class Availability { excluded, pending, unavailable, review, eligible };
    static constexpr std::size_t worker_slots = 3;
    bool configure(LaunchMode);
    bool enabled() const { return mode_ != LaunchMode::disabled; }
    bool commercial() const;
    bool fixture_enabled() const { return static_cast<bool>(target_); }
    void discover(std::uint64_t generation);
    launch::Target lookup(std::wstring_view identity) const;
    Availability availability(launch::Target, std::uint64_t generation) const;
    bool reviewable(launch::Target, std::uint64_t generation) const;
    void toggle_review(launch::Target);
    void clear_reviews() { reviewed_ = {}; }
    std::wstring policy_report(std::uint64_t generation) const;
    bool eligible(launch::Target, std::uint64_t generation) const;
    long long discovery_us() const { return discovery_us_; }
    bool busy() const { return static_cast<bool>(job_); }
    bool injected_input() const;
    HANDLE event(std::size_t slot) const;
    bool start(launch::Target, std::uint64_t generation, std::uint64_t gesture,
               HWND surface, DWORD session, launch::Clock::time_point deadline);
    bool approve();
    bool revoke();
    LaunchReport report(std::size_t slot);

private:
    struct Target;
    struct Job;
    static void run(const std::shared_ptr<Job>&);
    static bool submit(const std::shared_ptr<Job>&, std::shared_ptr<Job>& slot);
    static constexpr auto target_slots = launch::profile_limit + 2;
    std::shared_ptr<const Target> target_;
    std::array<std::shared_ptr<const Target>, target_slots> installed_;
    std::array<bool, target_slots> reviewed_{};
    std::array<std::uint64_t, 2> discovered_{};
    std::array<bool, 2> unavailable_{};
    std::array<std::shared_ptr<Job>, 2> discovery_;
    long long discovery_us_{};
    std::shared_ptr<Job> job_;
    LaunchMode mode_{};
};

} // namespace gwin::windows
