#include "owner.hpp"
#include "access.hpp"
#include <memory>
#ifdef _MSC_VER
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
using namespace explorer;
namespace {
Control* context{};
HWND status{}, demo{}, reserveButton{};
WINDOWPLACEMENT previous{sizeof(previous)};
bool full{};
std::thread worker;
#ifdef EXPLORER_TEST_FIXTURE
ULONGLONG escapeTick{};
#endif
void toggleDemo(HWND w) {
    if (!full) {
        auto s=snapshot(); if (!s.count || !GetWindowPlacement(w,&previous)) return;
        Box r=s.screens[0].monitor;
        SetWindowLongPtrW(w,GWL_STYLE,WS_POPUP|WS_VISIBLE);
        SetWindowPos(w,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
    } else {
        SetWindowLongPtrW(w,GWL_STYLE,WS_OVERLAPPEDWINDOW|WS_VISIBLE);
        SetWindowPlacement(w,&previous);
        SetWindowPos(w,nullptr,0,0,0,0,SWP_FRAMECHANGED|SWP_NOZORDER|SWP_NOSIZE|SWP_NOMOVE|SWP_NOACTIVATE);
    }
    full=!full;
}
LRESULT CALLBACK demoProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    if (msg==WM_KEYDOWN && wp==VK_F11) {toggleDemo(w);return 0;}
    if (msg==WM_KEYDOWN && wp==VK_ESCAPE) {if(full)toggleDemo(w);context->send(Command::release);return 0;}
    if (msg==WM_CLOSE) {if(full)toggleDemo(w);ShowWindow(w,SW_HIDE);return 0;}
    return DefWindowProcW(w,msg,wp,lp);
}
LRESULT CALLBACK panelProc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
    auto& c=*context;
    switch(msg) {
    case WM_COMMAND:
        switch(LOWORD(wp)) {
        case 1:
            if (!c.safe && c.slot.value && (c.disposable || MessageBoxW(w,
                c.tr(L"¿Confirma que esta cuenta estándar es desechable y que inició el observador?",
                     L"Confirm this standard account is disposable and the observer is running?").c_str(),
                L"GWinNOME",MB_YESNO|MB_DEFBUTTON2)==IDYES)) {
                {std::lock_guard hold(c.lock);c.disposable=true;}
                c.send(Command::reserve);
            }return 0;
        case 2:c.send(Command::release);return 0;
        case 3:PostMessageW(w,WM_CLOSE,0,0);return 0;
        case 4:ShowWindow(demo,SW_MAXIMIZE);return 0;
        }
        break;
    case WM_NEXTDLGCTL: {
        HWND target=lp ? reinterpret_cast<HWND>(wp) : GetNextDlgTabItem(w,GetFocus(),wp!=0);
        if(target && IsChild(w,target)) SetFocus(target);
        return 0;
    }
    case WM_WTSSESSION_CHANGE:
        if(wp!=WTS_SESSION_UNLOCK && wp!=WTS_CONSOLE_CONNECT)c.send(Command::release);
        return 0;
    case WM_QUERYENDSESSION:c.send(Command::release);return TRUE;
    case WM_POWERBROADCAST:if(wp==PBT_APMSUSPEND)c.send(Command::release);return TRUE;
    case WM_CLOSE:
        EnableWindow(reserveButton,FALSE);
        if(worker.joinable())c.send(Command::stop);else DestroyWindow(w);
        return 0;
    case statusMessage: {
        std::lock_guard hold(c.lock);SetWindowTextW(status,c.status.c_str());return 0;
    }
    case WM_APP+3:
        if(worker.joinable())worker.join();
        if(c.closing)DestroyWindow(w);
        else {EnableWindow(reserveButton,FALSE);SetWindowTextW(status,c.tr(L"Integración no disponible",L"Integration unavailable").c_str());}
        return 0;
    case WM_DESTROY:PostQuitMessage(0);return 0;
#ifdef EXPLORER_TEST_FIXTURE
    case WM_APP+13:return static_cast<LRESULT>(escapeTick);
    case WM_APP+10:Sleep(7000);return 0;
#endif
    }
    return DefWindowProcW(w,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE module,HINSTANCE,PWSTR,int) {
    int argc{};auto args=CommandLineToArgvW(GetCommandLineW(),&argc);
    if(!args)return 1;
    bool quiet=false, recovery=false, es=true, safe=false, campaign=false;
    for(int i=1;i<argc;++i) {
        std::wstring_view a=args[i];
        if(a==L"--recover") recovery=true;
        else if(a==L"--quiet") quiet=true;
        else if(a==L"--en") es=false;
        else if(a==L"--es") es=true;
        else if(a==L"--safe-mode") safe=true;
        #ifdef EXPLORER_TEST_FIXTURE
        else if(a==L"--campaign") campaign=true;
#endif
        else {LocalFree(args);return 1;}
    }
    LocalFree(args);
    if(!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))return 1;
    if(recovery) {
        int result=recover();
        if(!quiet) MessageBoxW(nullptr,result==0?L"Restitución verificada / Restoration verified":
            result==2?L"Sin base registrada / No recorded baseline":
            result==4?L"Plazo vencido / Recovery timed out":L"Estado indeterminado / Recovery indeterminate",
            L"GWinNOME · Recovery",MB_OK|MB_ICONINFORMATION);
        return result;
    }
    struct Apartment {
        HRESULT result=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
        ~Apartment(){if(SUCCEEDED(result))CoUninitialize();}
    } apartment;
    Control control;
    context=&control;
    control.es=es;control.safe=safe;control.disposable=campaign;
    auto& c=*context;
    WNDCLASSW wc{};wc.hInstance=module;wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    wc.hbrBackground=GetSysColorBrush(COLOR_WINDOW);wc.lpfnWndProc=demoProc;wc.lpszClassName=demoClass;
    if(!RegisterClassW(&wc))return 1;
    wc.lpfnWndProc=panelProc;wc.lpszClassName=panelClass;if(!RegisterClassW(&wc))return 1;
    c.panel=CreateWindowExW(WS_EX_CONTROLPARENT,panelClass,L"GWinNOME · Explorer Lab",WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,CW_USEDEFAULT,640,290,nullptr,nullptr,module,nullptr);
    demo=CreateWindowExW(0,demoClass,c.tr(L"Demostración · F11 pantalla completa",L"Demo · F11 fullscreen").c_str(),
                          WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,480,320,nullptr,nullptr,module,nullptr);
    if(!demo || !c.panel)return 1;
    const std::wstring names[]{c.tr(L"&Reservar",L"&Reserve"),c.tr(L"&Liberar",L"Re&lease"),
                               c.tr(L"&Salir",L"E&xit"),c.tr(L"&Demostración",L"&Demo")};
    for(int i=0;i<4;++i) {
        auto button=CreateWindowW(L"BUTTON",names[i].c_str(),WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,
            12+142*i,16,132,34,c.panel,reinterpret_cast<HMENU>(static_cast<INT_PTR>(i+1)),module,nullptr);
        if(!button || !LabButton::install(button,names[i],i+1))return 1;
        if(!i)reserveButton=button;
    }
    c.subscribed=WTSRegisterSessionNotification(c.panel,NOTIFY_FOR_THIS_SESSION)!=FALSE;
    bool capable=c.subscribed && !c.safe && c.slot.value && c.wake.value && c.release.value && c.ack.value;
    EnableWindow(reserveButton,capable);
    status=CreateWindowW(L"STATIC",capable?c.tr(L"Inactivo",L"Idle").c_str():
        c.tr(L"Solo panel · modo seguro, instancia duplicada o canal no disponible",
             L"Panel only · safe mode, duplicate instance or channel unavailable").c_str(),
        WS_CHILD|WS_VISIBLE,12,68,590,140,c.panel,nullptr,module,nullptr);
    if(c.release.value && c.ack.value && c.wake.value)worker=std::thread([&c]{Owner(c).run();});
    ShowWindow(c.panel,SW_SHOWNORMAL);
    MSG msg{};
    while(GetMessageW(&msg,nullptr,0,0)>0) {
        if(msg.message==WM_KEYDOWN && msg.wParam==VK_ESCAPE && (msg.hwnd==c.panel || IsChild(c.panel,msg.hwnd))) {
#ifdef EXPLORER_TEST_FIXTURE
            escapeTick=GetTickCount64();
#endif
            c.send(Command::release);continue;
        }
        if(!IsDialogMessageW(c.panel,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}
    }
    if(c.subscribed)WTSUnRegisterSessionNotification(c.panel);
    if(worker.joinable()){c.send(Command::stop);worker.join();}
    return 0;
}
