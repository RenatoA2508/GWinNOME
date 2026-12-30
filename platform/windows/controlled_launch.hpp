#pragma once

#include "core/launch.hpp"
#include "observation.hpp"
#include <array>

namespace gwin::windows {

enum class LaunchMode { disabled, fixture, win32, integrated
#ifdef GWIN_ACTIVATION_TEST
    , test_error, test_slow, test_hold, test_pilot, win32_check, win32_stale, win32_slow, win32_pilot,
    package_check, package_stale, package_slow, package_pilot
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
    bool configure(LaunchMode);
    bool enabled() const { return mode_ != LaunchMode::disabled; }
    bool commercial() const;
    bool fixture_enabled() const { return static_cast<bool>(target_); }
    void discover(std::uint64_t generation);
    bool eligible(launch::Target, std::uint64_t generation) const;
    long long discovery_us() const { return discovery_us_; }
    bool busy() const { return static_cast<bool>(job_); }
    bool injected_input() const;
    HANDLE event() const;
    bool start(launch::Target, std::uint64_t generation, std::uint64_t gesture,
               HWND surface, DWORD session, launch::Clock::time_point deadline);
    bool approve();
    bool revoke();
    LaunchReport report();

private:
    struct Target;
    struct Job;
    static void run(const std::shared_ptr<Job>&);
    bool submit(const std::shared_ptr<Job>&);
    std::shared_ptr<const Target> target_;
    std::array<std::shared_ptr<const Target>, launch::target_slots> installed_;
    std::uint64_t discovered_{};
    long long discovery_us_{};
    std::shared_ptr<Job> job_;
    LaunchMode mode_{};
};

} // namespace gwin::windows
