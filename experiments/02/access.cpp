#include "access.hpp"
#include <commctrl.h>
#include <ole2.h>
#include <UIAutomation.h>
#include <array>
#include <atomic>
#include <mutex>
#include <new>

namespace render {
namespace {
constexpr UINT action_message = WM_APP+20;
constexpr UINT_PTR subclass_id = 1;
std::atomic<UINT_PTR> next_cookie{1};

class Action final : public IRawElementProviderSimple, public IInvokeProvider {
public:
    explicit Action(HWND button) : button_(button), cookie_(next_cookie.fetch_add(1)) {}
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const auto count = --refs_;
        if (!count) delete this;
        return count;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (iid == IID_IUnknown || iid == __uuidof(IRawElementProviderSimple))
            *out = static_cast<IRawElementProviderSimple*>(this);
        else if (iid == __uuidof(IInvokeProvider))
            *out = static_cast<IInvokeProvider*>(this);
        else return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_ProviderOptions(ProviderOptions* out) override {
        if (!out) return E_POINTER;
        *out = ProviderOptions_ServerSideProvider;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_HostRawElementProvider(IRawElementProviderSimple** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        const HWND button = button_.load();
        return button ? UiaHostProviderFromHwnd(button, out) : UIA_E_ELEMENTNOTAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern, IUnknown** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (pattern == UIA_InvokePatternId)
            return QueryInterface(__uuidof(IInvokeProvider), reinterpret_cast<void**>(out));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID property, VARIANT* out) override {
        if (!out) return E_POINTER;
        VariantInit(out);
        const HWND button = button_.load();
        if (!button) return UIA_E_ELEMENTNOTAVAILABLE;
        switch (property) {
        case UIA_ControlTypePropertyId:
            out->vt = VT_I4;
            out->lVal = UIA_ButtonControlTypeId;
            break;
        case UIA_NamePropertyId: {
            const std::lock_guard lock(state_lock_);
            out->bstrVal = SysAllocString(label_.data());
            if (!out->bstrVal) return E_OUTOFMEMORY;
            out->vt = VT_BSTR;
            break;
        }
        case UIA_IsEnabledPropertyId:
        case UIA_IsKeyboardFocusablePropertyId:
            out->vt = VT_BOOL;
            out->boolVal = IsWindowEnabled(button) ? VARIANT_TRUE : VARIANT_FALSE;
            break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Invoke() override {
        const std::lock_guard lock(state_lock_);
        const HWND button = button_.load();
        if (!button) return UIA_E_ELEMENTNOTAVAILABLE;
        if (!IsWindowEnabled(button)) return UIA_E_ELEMENTNOTENABLED;
        return PostMessage(button, action_message, cookie_, 0) ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    }
    void caption(const wchar_t* label) {
        const std::lock_guard lock(state_lock_);
        wcsncpy_s(label_.data(), label_.size(), label, _TRUNCATE);
    }

    static LRESULT CALLBACK owner(HWND button, UINT message, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR ptr) {
        auto& action = *reinterpret_cast<Action*>(ptr);
        switch (message) {
        case WM_GETOBJECT:
            if (static_cast<LONG>(l) == UiaRootObjectId)
                return UiaReturnRawElementProvider(button, w, l, &action);
            break;
        case action_message:
            if (w == action.cookie_ && IsWindowEnabled(button))
                PostMessage(GetParent(button), WM_COMMAND,
                    MAKEWPARAM(GetDlgCtrlID(button), BN_CLICKED), reinterpret_cast<LPARAM>(button));
            return 0;
        case WM_NCDESTROY: {
            {
                // Keep the native handle alive until an in-flight Invoke finishes posting.
                const std::lock_guard lock(action.state_lock_);
                action.button_.store(nullptr);
            }
            RemoveWindowSubclass(button, owner, subclass_id);
            UiaReturnRawElementProvider(button, 0, 0, nullptr);
            action.Release();
            break;
        }
        }
        return DefSubclassProc(button, message, w, l);
    }
private:
    std::atomic<ULONG> refs_{1};
    std::atomic<HWND> button_;
    const UINT_PTR cookie_;
    std::mutex state_lock_;
    std::array<wchar_t, 96> label_{};
};
}

bool expose_action(HWND button) {
    auto* action = new(std::nothrow) Action(button);
    if (!action) return false;
    if (SetWindowSubclass(button, Action::owner, subclass_id, reinterpret_cast<DWORD_PTR>(action))) return true;
    action->Release();
    return false;
}

void caption_action(HWND button, const wchar_t* caption) {
    DWORD_PTR ptr{};
    if (GetWindowSubclass(button, Action::owner, subclass_id, &ptr))
        reinterpret_cast<Action*>(ptr)->caption(caption);
    SetWindowText(button, caption);
}
} // namespace render
