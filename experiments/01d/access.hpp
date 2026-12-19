#pragma once
#include <windows.h>
#include <commctrl.h>
#include <ole2.h>
#include <UIAutomation.h>
#include <atomic>
#include <new>
#include <string>

// Supplement the native host when the client only exposes a generic Pane.
// Only the window's own UI thread performs an action.
class LabButton final : public IRawElementProviderSimple, public IInvokeProvider {
    std::atomic<ULONG> refs{1};
    std::atomic<HWND> window;
    const std::wstring name;
    const int id;
public:
    LabButton(HWND w,std::wstring label,int command):window(w),name(std::move(label)),id(command){}
    ULONG STDMETHODCALLTYPE AddRef() override {return ++refs;}
    ULONG STDMETHODCALLTYPE Release() override {auto n=--refs;if(!n)delete this;return n;}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) override {
        if(!out)return E_POINTER;
        *out=nullptr;
        if(iid==IID_IUnknown || iid==__uuidof(IRawElementProviderSimple))
            *out=static_cast<IRawElementProviderSimple*>(this);
        else if(iid==__uuidof(IInvokeProvider))*out=static_cast<IInvokeProvider*>(this);
        else return E_NOINTERFACE;
        AddRef();return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_ProviderOptions(ProviderOptions* out) override {
        *out=ProviderOptions_ServerSideProvider;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_HostRawElementProvider(IRawElementProviderSimple** out) override {
        HWND w=window.load();return w?UiaHostProviderFromHwnd(w,out):UIA_E_ELEMENTNOTAVAILABLE;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern,IUnknown** out) override {
        *out=nullptr;
        return pattern==UIA_InvokePatternId?QueryInterface(__uuidof(IInvokeProvider),reinterpret_cast<void**>(out)):S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID prop,VARIANT* out) override {
        VariantInit(out);
        HWND w=window.load();if(!w)return UIA_E_ELEMENTNOTAVAILABLE;
        if(prop==UIA_ControlTypePropertyId){out->vt=VT_I4;out->lVal=UIA_ButtonControlTypeId;}
        else if(prop==UIA_NamePropertyId){out->vt=VT_BSTR;out->bstrVal=SysAllocString(name.c_str());if(!out->bstrVal)return E_OUTOFMEMORY;}
        else if(prop==UIA_IsEnabledPropertyId || prop==UIA_IsKeyboardFocusablePropertyId){
            out->vt=VT_BOOL;out->boolVal=IsWindowEnabled(w)?VARIANT_TRUE:VARIANT_FALSE;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Invoke() override {
        HWND w=window.load();
        if(!w)return UIA_E_ELEMENTNOTAVAILABLE;
        if(!IsWindowEnabled(w))return UIA_E_ELEMENTNOTENABLED;
        return PostMessageW(w,WM_APP+19,reinterpret_cast<WPARAM>(this),id)?S_OK:E_FAIL;
    }
    static LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR data) {
        auto p=reinterpret_cast<LabButton*>(data);
        if(msg==WM_GETOBJECT && static_cast<LONG>(lp)==UiaRootObjectId)
            return UiaReturnRawElementProvider(w,wp,lp,p);
        if(msg==WM_APP+19) {
            if(wp==reinterpret_cast<WPARAM>(p) && lp==p->id && IsWindowEnabled(w)) SendMessageW(w,BM_CLICK,0,0);
            return 0;
        }
        if(msg==WM_NCDESTROY) {
            p->window=nullptr;
            RemoveWindowSubclass(w,proc,1);
            UiaReturnRawElementProvider(w,0,0,nullptr);
            p->Release();
        }
        return DefSubclassProc(w,msg,wp,lp);
    }
    static bool install(HWND w,std::wstring name,int command) {
        auto marker=name.find(L'&');if(marker!=std::wstring::npos)name.erase(marker,1);
        auto p=new(std::nothrow) LabButton(w,std::move(name),command);
        if(!p)return false;
        if(SetWindowSubclass(w,proc,1,reinterpret_cast<DWORD_PTR>(p)))return true;
        p->Release();return false;
    }
};
