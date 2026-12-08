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
bool eligible(WindowFacts window);

struct Error {
    const wchar_t* operation{};
    std::uint32_t code{};
    explicit operator bool() const { return operation != nullptr; }
};

using Source = std::uintptr_t;
enum class Status { empty, hidden, minimized, unavailable, restricted, ready, submitted, api_error };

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
