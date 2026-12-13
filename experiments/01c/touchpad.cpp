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

struct Touchpad::Impl {
    Touchpad& owner;
    HWND surface;
    Generation generation;
    Sink sink;
    void* context;
    Controller controller{nullptr};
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
        owner.subscriptions = 0;
    }
    unsigned fingers{};
    bool accepting{};
    std::optional<Command> result;

    Impl(Touchpad& pad, HWND window, Generation g, Sink callback, void* state)
        : owner(pad), surface(window), generation(g), sink(callback), context(state) {}

    bool allowed() const {
        return accepting && IsWindowVisible(surface) && GetForegroundWindow() == surface;
    }
    void cancel() {
        // CompleteGesture can synchronously raise ManipulationCompleted.
        owner.gesture.cancel();
        result.reset();
        fingers = 0;
        if (recognizer && recognizer.IsActive()) recognizer.CompleteGesture();
    }
    void pointer(const winrt::Windows::UI::Core::PointerEventArgs& args, int delta) noexcept {
        LARGE_INTEGER t{};
        QueryPerformanceCounter(&t);
        if (!accepting) return;
        ++owner.events;
        try {
            auto point = args.CurrentPoint();
            if (!allowed() || point.Properties().IsCanceled()) {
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
                if (!--fingers && owner.gesture.phase != Gesture::Phase::Completed) cancel();
            }
        } catch (...) {
            owner.error = winrt::to_hresult().value;
            owner.status = Status::Failed;
            accepting = false;
            owner.gesture.cancel();
            result.reset();
            try { controller.Enabled(false); } catch (...) {}
        }
        auto command = result;
        result.reset();
        sink(context, generation, command, t.QuadPart);
    }
    void connect(bool enable) {
        controller = Controller::CreateForProcess();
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
        updated = recognizer.ManipulationUpdated([this](auto&&, auto&& args) {
            if (!allowed()) return owner.gesture.cancel();
            auto p = args.Cumulative().Translation;
            owner.gesture.move(generation, p.X, p.Y);
        });
        ++owner.subscriptions;
        completed = recognizer.ManipulationCompleted([this](auto&&, auto&& args) {
            if (!allowed() || owner.gesture.phase == Gesture::Phase::Cancelled)
                return;
            auto p = args.Cumulative().Translation;
            owner.gesture.move(generation, p.X, p.Y);
            if (auto c = owner.gesture.finish(generation)) result = c;
        });
        ++owner.subscriptions;
        pressed = controller.PointerPressed([this](auto&&, auto&& a) { pointer(a, 1); });
        ++owner.subscriptions;
        moved = controller.PointerMoved([this](auto&&, auto&& a) { pointer(a, 0); });
        ++owner.subscriptions;
        released = controller.PointerReleased([this](auto&&, auto&& a) { pointer(a, -1); });
        ++owner.subscriptions;
        if (enable && IsWindowVisible(surface) && GetForegroundWindow() == surface) {
            accepting = true;
            controller.Enabled(true);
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
        impl = std::make_unique<Impl>(*this, surface, g, sink, context);
        impl->connect(enable);
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
        stop();
    }
}

void Touchpad::cancel() {
    gesture.cancel();
    try {
        if (impl) impl->cancel();
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
        stop();
    }
}

void Touchpad::stop() {
    gesture.cancel();
    if (!impl) return;
    impl->accepting = false;
    try {
        if (impl->controller) impl->controller.Enabled(false);
        impl->cancel();
    } catch (...) {
        error = winrt::to_hresult().value;
        status = Status::Failed;
    }
    impl.reset();
    if (status == Status::Active) status = Status::Ready;
}

Touchpad::Touchpad() = default;
Touchpad::~Touchpad() {
    stop();
    if (apartment) winrt::uninit_apartment();
}
}
#else
namespace input {
struct Touchpad::Impl {};
Touchpad::Touchpad() = default;
Touchpad::~Touchpad() = default;
void Touchpad::probe() {}
void Touchpad::start(HWND, Generation, Sink, void*, bool) {}
void Touchpad::cancel() { gesture.cancel(); }
void Touchpad::stop() { cancel(); }
}
#endif
