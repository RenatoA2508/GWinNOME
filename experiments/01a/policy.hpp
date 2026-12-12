#pragma once

#include <cstdint>

namespace preview {

struct Size { int width{}, height{}; };
struct Box { int x{}, y{}, width{}, height{}; };
Box fit(Size source, Box area);

struct WindowFacts {
    bool visible{}, top_level{}, own_process{}, shell_surface{}, cloaked{};
    bool tool{}, no_activate{}, owned{}, app_window{};
};
enum class Reason { allowed, destroyed, hidden, child, own_process, shell, cloaked, tool,
                    no_activate, owned, dimensions, unreadable, count };
enum class Protection { unknown, none_known, detected };
Reason listing(WindowFacts facts);
bool eligible(WindowFacts window);
Box grid_cell(int index, int count, Box area);

struct Error {
    const wchar_t* operation{};
    std::uint32_t code{};
    explicit operator bool() const { return operation != nullptr; }
};

using Source = std::uintptr_t;
enum class Status { empty, hidden, minimized, unavailable, restricted, unknown_affinity, ready, submitted, api_error };

struct Eligibility {
    bool list{}, overview{};
    Status dynamic{Status::unavailable};
};
Eligibility evaluate(Reason reason, bool dimensions, bool minimized, Protection protection);

class Provider {
public:
    virtual ~Provider() = default;
    virtual Error attach(Source source) = 0;
    virtual Error place(Box area) = 0;
    virtual Error release() = 0;
};

struct Result {
    Status status{};
    Error error{};
    Error cleanup_error{};
};

// The caller supplies a freshly validated source. Only a successful placement
// advances the state from ready to submitted. Pixels remain unobserved.
class Session {
public:
    Result sync(Provider& provider, Source source, Status desired, Box area);
    Source bound() const { return bound_; }
private:
    Source bound_{};
    Error detach(Provider& provider);
};

} // namespace preview
