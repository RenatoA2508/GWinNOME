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
    unsigned subscriptions{}, events{}, controllersCreated{};
    Gesture gesture;
    // All callbacks execute in the pumped apartment. Never keep pointer data.
    using Sink = void (*)(void*, Generation, std::optional<Command>, long long);
    Touchpad();
    ~Touchpad();
    Touchpad(const Touchpad&) = delete;
    Touchpad& operator=(const Touchpad&) = delete;
    void probe();
    void start(HWND surface, Generation generation, Sink sink, void* context, bool enable);
    void stop();
    void cancel();
private:
    struct Device;
    struct Impl;
    std::unique_ptr<Device> device;
    std::shared_ptr<Impl> impl;
    bool apartment{};
};
}
