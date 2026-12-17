#include "touchpad.hpp"

#ifdef GWIN_TOUCHPAD
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Metadata.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>

namespace input {
using namespace winrt::Windows::UI::Input;
using winrt::Windows::Foundation::Metadata::ApiInformation;
using Controller = TouchpadGesturesController;
using Recognizer = PhysicalGestureRecognizer;

// Windows may still dispatch a queued pointer move after deactivation.
// Keep this one disabled controller alive until the message pump has ended.
struct Touchpad::Device {
    Controller controller{Controller::CreateForProcess()};
};

// Each focus interval owns fresh subscriptions and a recognizer. Delegates
// weakly reference this C++ object, never the WinRT controller.
struct Touchpad::Impl : std::enable_shared_from_this<Impl> {
    Touchpad& owner;
    HWND surface;
    Generation generation;
    Sink sink;
    void* context;
    Controller controller;
    Recognizer recognizer{nullptr};
    // Keep source objects alive through explicit revocation. The installed
    // controller faults in the weak-reference path used by auto_revoke.
    std::optional<winrt::event_token> pressed, moved, released, updated, completed;
    ~Impl() {
        if (released) controller.PointerReleased(*released);
        if (moved) controller.PointerMoved(*moved);
        if (pressed) controller.PointerPressed(*pressed);
        if (completed) recognizer.ManipulationCompleted(*completed);
        if (updated) recognizer.ManipulationUpdated(*updated);
        owner.subscriptions -= static_cast<unsigned>(pressed.has_value() + moved.has_value() +
            released.has_value() + updated.has_value() + completed.has_value());
    }
    unsigned fingers{};
    bool accepting{}, cancelling{};
    std::optional<Command> result;

    Impl(Touchpad& pad, HWND window, Generation g, Sink callback, void* state)
        : owner(pad), surface(window), generation(g), sink(callback), context(state),
          controller(pad.device->controller) {}

    bool current() const {
        return accepting && !cancelling && owner.impl.get() == this;
    }
    bool allowed() const {
        return current() && IsWindowVisible(surface) && GetForegroundWindow() == surface;
    }
    void cancel() {
        // CompleteGesture can synchronously raise ManipulationCompleted.
        owner.gesture.cancel();
        result.reset();
        fingers = 0;
        cancelling = true;
        if (recognizer && recognizer.IsActive()) recognizer.CompleteGesture();
        cancelling = false;
    }
    void pointer(const winrt::Windows::UI::Core::PointerEventArgs& args, int delta) noexcept {
        LARGE_INTEGER t{};
        QueryPerformanceCounter(&t);
        if (!current()) return;
        ++owner.events;
        try {
            auto point = args.CurrentPoint();
            const bool cancelled = point.Properties().IsCanceled();
            if (!current()) return;
            if (!allowed() || cancelled) {
                cancel();
            } else if (delta > 0) {
                if (++fingers > 3) cancel();
                else {
                    if (fingers == 3) owner.gesture.begin(generation, fingers);
                    recognizer.ProcessDownEvent(point);
                }
            } else if (fingers && delta == 0) {
                recognizer.ProcessMoveEvents(args.GetIntermediatePoints());
            } else if (fingers) {
                recognizer.ProcessUpEvent(point);
                if (!current() || !fingers) return;
                --fingers;
                if (!fingers && owner.gesture.phase != Gesture::Phase::Completed) cancel();
            }
        } catch (...) {
            if (owner.impl.get() != this) return;
            owner.error = winrt::to_hresult().value;
            owner.status = Status::Failed;
            accepting = false;
            owner.gesture.cancel();
            result.reset();
            try { controller.Enabled(false); } catch (...) {}
        }
        if (owner.impl.get() != this || !sink) return;
        const auto command = allowed() ? result : std::nullopt;
        result.reset();
        try {
            sink(context, generation, command, t.QuadPart);
        } catch (...) {
            if (owner.impl.get() != this) return;
            owner.error = winrt::to_hresult().value;
            owner.status = Status::Failed;
            owner.stop();
        }
    }
    void connect(bool enable) {
        const auto weak = weak_from_this();
        if (!controller) throw winrt::hresult_error(E_POINTER);
        controller.Enabled(false);
        controller.SupportedGestures(TouchpadGlobalGestureKinds::ThreeFingerManipulations);
        if (controller.SupportedGestures() != TouchpadGlobalGestureKinds::ThreeFingerManipulations)
            throw winrt::hresult_error(E_NOTIMPL);
        recognizer = Recognizer();
        recognizer.GestureSettings(GestureSettings::ManipulationTranslateX |
            GestureSettings::ManipulationTranslateY | GestureSettings::ManipulationMultipleFingerPanning);
        recognizer.TranslationMaxContactCount(3);
        recognizer.TranslationMinContactCount(3);
        updated = recognizer.ManipulationUpdated([weak](auto&&, auto&& args) {
            if (auto self = weak.lock(); self && self->allowed()) {
                auto p = args.Cumulative().Translation;
                if (self->allowed()) self->owner.gesture.move(self->generation, p.X, p.Y);
            }
        });
        ++owner.subscriptions;
        completed = recognizer.ManipulationCompleted([weak](auto&&, auto&& args) {
            auto self = weak.lock();
            if (!self || !self->allowed() || self->owner.gesture.phase == Gesture::Phase::Cancelled) return;
            auto p = args.Cumulative().Translation;
            if (!self->allowed()) return;
            auto& gesture = self->owner.gesture;
            gesture.move(self->generation, p.X, p.Y);
            if (auto c = gesture.finish(self->generation)) self->result = c;
        });
        ++owner.subscriptions;
        auto handler = [weak](int delta) {
            return [weak, delta](auto&&, auto&& args) {
                if (auto self = weak.lock()) self->pointer(args, delta);
            };
        };
        pressed = controller.PointerPressed(handler(1));
        ++owner.subscriptions;
        moved = controller.PointerMoved(handler(0));
        ++owner.subscriptions;
        released = controller.PointerReleased(handler(-1));
        ++owner.subscriptions;
        if (enable && owner.impl.get() == this && IsWindowVisible(surface) && GetForegroundWindow() == surface) {
            accepting = true;
            controller.Enabled(true);
            if (!current()) return;
            if (!controller.Enabled()) throw winrt::hresult_error(E_FAIL);
            owner.status = Status::Active;
        }
    }
};

void Touchpad::probe() {
    stop();
    error = 0;
    try {
        if (!apartment) {
            winrt::init_apartment(winrt::apartment_type::single_threaded);
            apartment = true;
        }
        if (!ApiInformation::IsApiContractPresent(L"Windows.Foundation.UniversalApiContract", 19))
            status = Status::NoContract;
        else if (!ApiInformation::IsTypePresent(L"Windows.UI.Input.TouchpadGesturesController"))
            status = Status::NoController;
        else if (!ApiInformation::IsTypePresent(L"Windows.UI.Input.PhysicalGestureRecognizer"))
            status = Status::NoRecognizer;
        else if (!Controller::IsSupported()) status = Status::Unsupported;
        else {
            TOUCHPAD_PARAMETERS_V1 info{};
            info.versionNumber = TOUCHPAD_PARAMETERS_VERSION_1;
            if (!SystemParametersInfoW(SPI_GETTOUCHPADPARAMETERS, sizeof(info), &info, 0))
                winrt::throw_last_error();
            status = info.touchpadPresent && info.touchpadActive ? Status::Ready : Status::NoDevice;
        }
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
    }
}

void Touchpad::start(HWND surface, Generation g, Sink sink, void* context, bool enable) {
    probe();
    if (status != Status::Ready) return;
    try {
        if (!device) {
            device = std::make_unique<Device>();
            ++controllersCreated;
        }
        auto active = std::make_shared<Impl>(*this, surface, g, sink, context);
        impl = active;
        active->connect(enable);
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
        stop();
    }
}

void Touchpad::cancel() {
    gesture.cancel();
    try {
        if (auto active = impl) active->cancel();
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
        stop();
    }
}

void Touchpad::stop() {
    gesture.cancel();
    if (!impl) return;
    auto retired = std::move(impl);
    retired->accepting = false;
    retired->result.reset();
    // Do not force CompleteGesture during a reentrant pointer callback.
    // Discard the recognizer after the last in-flight delegate unwinds.
    try {
        if (retired->controller) {
            retired->controller.Enabled(false);
            if (!impl && retired->controller.Enabled()) throw winrt::hresult_error(E_FAIL);
        }
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
    }
    if (status == Status::Active) status = Status::Ready;
}

Touchpad::Touchpad() = default;
Touchpad::~Touchpad() {
    stop();
    device.reset();
    if (apartment) winrt::uninit_apartment();
}
}
#else
namespace input {
struct Touchpad::Device {};
struct Touchpad::Impl {};
Touchpad::Touchpad() = default;
Touchpad::~Touchpad() = default;
void Touchpad::probe() {}
void Touchpad::start(HWND, Generation, Sink, void*, bool) {}
void Touchpad::cancel() { gesture.cancel(); }
void Touchpad::stop() { cancel(); }
}
#endif
