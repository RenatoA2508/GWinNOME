#pragma once

#include "core/launch.hpp"
#include "observation.hpp"

namespace gwin::windows {

enum class LaunchMode { disabled, fixture
#ifdef GWIN_ACTIVATION_TEST
    , test_error, test_slow, test_hold, test_pilot
#endif
};

struct LaunchReport {
    enum class Update { validating, ready, denied, revoked, dispatched, returned, error, unknown, observed };
    Update update{};
    std::uint64_t gesture{};
    DWORD error{}, pid{};
    long long validation_us{}, dispatch_us{}, api_us{}, observation_us{};
    unsigned dispatches{}, returns{};
    launch::Clock::time_point dispatched_at{};
    bool finished{};
};

class ControlledLaunch {
public:
    bool configure(LaunchMode);
    bool enabled() const { return static_cast<bool>(target_); }
    bool busy() const { return static_cast<bool>(job_); }
    bool injected_input() const;
    HANDLE event() const;
    bool start(std::uint64_t gesture, HWND surface, DWORD session, launch::Clock::time_point deadline);
    bool approve();
    bool revoke();
    LaunchReport report();

private:
    struct Target;
    struct Job;
    static void run(const std::shared_ptr<Job>&);
    std::shared_ptr<const Target> target_;
    std::shared_ptr<Job> job_;
    LaunchMode mode_{};
};

} // namespace gwin::windows
