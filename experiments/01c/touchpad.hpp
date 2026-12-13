#pragma once
#include "input.hpp"
#include <memory>
#include <windows.h>

namespace input {
struct Touchpad {
    enum class Status { NoSdk, Off, NoContract, NoController, NoRecognizer, Unsupported,
                        NoDevice, Ready, Active, Failed };
    Status status{Status::NoSdk};
    long error{};
    unsigned subscriptions{}, events{};
    Gesture gesture;
    // All callbacks execute in the pumped apartment. Never keep pointer data.
    using Sink = void (*)(void*, Generation, std::optional<Command>, long long);
    Touchpad();
    ~Touchpad();
    void probe();
    void start(HWND surface, Generation generation, Sink sink, void* context, bool enable);
    void stop();
    void cancel();
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
    bool apartment{};
};
}
