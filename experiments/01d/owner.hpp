#pragma once
#include "native.hpp"
#include <shellapi.h>
#include <wtsapi32.h>
#include <atomic>
#include <mutex>
#include <thread>

namespace explorer {
constexpr UINT statusMessage=WM_APP+1, callbackMessage=WM_APP+2;
enum class Command { idle, reserve, release, stop };
struct Control {
    std::mutex lock;
    Command pending{Command::idle};
    unsigned long long serial{};
    bool closing{}, safe{}, es{true}, subscribed{};
    std::atomic_bool disposable{};
    HWND panel{};
    Handle wake{CreateEventW(nullptr,FALSE,FALSE,nullptr)};
    Handle slot{exclusiveEvent(instanceName)}, release{slot.value?exclusiveEvent(releaseName,true):nullptr},
           ack{release.value?exclusiveEvent(ackName,true):nullptr};
    std::wstring status;
    void send(Command next) {
        std::lock_guard hold(lock);
        if (closing || (next==Command::reserve && pending!=Command::idle)) return;
        closing=next==Command::stop;
        ++serial;
        pending=next;
        SetEvent(wake.value);
    }
    std::wstring tr(const wchar_t* spanish,const wchar_t* english) const { return es?spanish:english; }
};
inline std::wstring sibling(const wchar_t* name) {
    wchar_t path[MAX_PATH]{};
    auto size=GetModuleFileNameW(nullptr,path,MAX_PATH);
    if (!size || size==MAX_PATH) return {};
    std::wstring s(path,size);
    return s.substr(0,s.find_last_of(L'\\')+1)+name;
}
struct Owner {
    Control& c;
    HWND bar{};
    Intent intent;
    Record record{};
    Handle shellHandle;
    unsigned long long ticket{}, operation{}, epoch{}, deadline{};
    UINT restart{};
    bool registered{}, check{}, restartHint{}, lowered{}, done{}, notifyPosition{};
    int fullscreen{-1};
    bool activation{}, retry{}, sessionWatch{}, awaitingShell{};
    ULONGLONG unavailableDeadline{};
    DWORD replacement{};
    HMONITOR primary{};
    unsigned calls{};
    explicit Owner(Control& control):c(control){}
    void report(std::wstring s) {
        auto current=snapshot();
        if (current.count) s+=c.tr(L"\nÁrea útil ",L"\nWork area ")+format(current.screens[0].work);
        if (record.baseline.count) {
            auto d=record.baseline.screens[0];
            if(auto requested=strip(d.monitor,d.monitor,d.dpi))
                s+=c.tr(L"\nSolicitada ",L"\nRequested ")+format(*requested);
            s+=c.tr(L"  Concedida ",L"  Granted ")+format(record.granted);
        }
        s+=L"\nShell: "+std::to_wstring(calls);
        std::lock_guard hold(c.lock);
        c.status=std::move(s);
        PostMessageW(c.panel,statusMessage,0,0);
    }
    UINT_PTR call(DWORD message,APPBARDATA& data) { ++calls; return SHAppBarMessage(message,&data); }
    bool current() {
        bool eligible=console();
        std::lock_guard hold(c.lock);
        return eligible && c.serial==ticket && intent.current(operation,epoch) && WaitForSingleObject(c.release.value,0)!=WAIT_OBJECT_0;
    }
    bool peerVerify(ULONGLONG start) {
        auto exe=sibling(L"gwin-explorer-observer.exe");
        auto cmd=L"\""+exe+L"\" verify "+std::to_wstring(start);
        STARTUPINFOW si{sizeof(si)};
        PROCESS_INFORMATION pi{};
        if (!CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)) return false;
        Handle process(pi.hProcess),thread(pi.hThread);
        auto elapsed=GetTickCount64()-start;
        DWORD code{};
        return elapsed<5000 && WaitForSingleObject(process.value,static_cast<DWORD>(5000-elapsed))==WAIT_OBJECT_0 &&
               GetExitCodeProcess(process.value,&code) && code==0;
    }
    void remove(bool conflict=false) {
        intent.cancel();
        KillTimer(bar,1);
        retry=false;
        if (awaitingShell) {
            awaitingShell=false;
            record.stage=Stage::removed;
            if (saveRecord(record) && peerVerify(GetTickCount64())) {
                record.stage=Stage::verified;
                if(saveRecord(record)) {report(c.tr(L"Baja verificada",L"Release verified"));return;}
            }
            report(c.tr(L"Recuperación pendiente",L"Recovery pending"));
            return;
        }
        if (!registered) return;
        auto start=GetTickCount64();
        APPBARDATA data{sizeof(data),bar};
        bool ok=false;
        if (WaitForSingleObject(shellHandle.value,0)==WAIT_TIMEOUT && shellProcess()==GetProcessId(shellHandle.value))
            ok=call(ABM_REMOVE,data)!=0;
        registered=false;
        ShowWindow(bar,SW_HIDE);
        lowered=false;
        record.stage=ok && !conflict?Stage::removed:Stage::conflict;
        bool verified=saveRecord(record) && record.stage==Stage::removed && peerVerify(start);
        if (verified) {record.stage=Stage::verified; verified=saveRecord(record);}
        report(verified?c.tr(L"Baja verificada",L"Release verified"):
                        c.tr(L"Recuperación pendiente. Detener la campaña.",L"Recovery pending. Stop campaign."));
    }
    bool sameEffect() const {
        auto expected=record.baseline;
        expected.screens[0].work.top=record.granted.bottom;
        RECT actual{};
        return snapshot()==expected && GetWindowRect(bar,&actual) && box(actual)==record.granted;
    }
    void reserve(bool recovery=false) {
        if (registered || awaitingShell || (!recovery && !intent.begin())) return;
        operation=intent.operation;epoch=intent.shell;
        auto base=snapshot();
        primary=MonitorFromPoint({0,0},MONITOR_DEFAULTTOPRIMARY);
        Record old{};
        auto read=readRecord(old);
        Handle witness(OpenEventW(SYNCHRONIZE,FALSE,watchName));
        auto pid=shellProcess();
        Handle process(OpenProcess(SYNCHRONIZE|PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid));
        bool storage=read==Read::absent || (read==Read::valid && old.stage==Stage::verified);
        auto d=base.screens[0];
        // Position the hidden HWND on the primary before reading its effective DPI.
        SetWindowPos(bar,nullptr,d.monitor.left,d.monitor.top,1,1,SWP_NOZORDER|SWP_NOACTIVATE);
        Sleep(250);
        bool stable=base.count && snapshot()==base && GetDpiForWindow(bar)==d.dpi;
        Gate gate{c.safe,c.slot.value!=nullptr,c.subscribed && sessionWatch && console(),standard(),c.disposable,
                  process.value && shellProcess()==pid,storage,witness.value && c.release.value && c.ack.value,stable};
        auto requested=strip(d.monitor,d.monitor,d.dpi);
        if (!gate.permits() || !current() || !requested || (recovery && (pid!=replacement || GetTickCount64()>=deadline))) {
            intent.cancel();
            report(!storage?c.tr(L"Registro pendiente o dañado",L"Pending or corrupt journal"):
                   !gate.session?c.tr(L"Sesión no apta",L"Ineligible session"):
                   !gate.standard?c.tr(L"Se requiere cuenta estándar",L"Standard account required"):
                   !gate.channel?c.tr(L"Falta observador o canal",L"Observer or recovery channel unavailable"):
                   c.tr(L"Alta denegada por precondiciones",L"Preflight refused reservation"));
            return;
        }
        record={};
        record.generation=old.generation+1;
        record.baseline=base;
        record.granted=*requested;
        if (!saveRecord(record)) {intent.cancel(); report(c.tr(L"No se pudo guardar el registro",L"Journal write failed"));return;}
        std::swap(process.value,shellHandle.value);
        APPBARDATA data{sizeof(data),bar,callbackMessage,ABE_TOP,rect(*requested)};
        if (!current() || snapshot()!=base || pid!=shellProcess() || WaitForSingleObject(shellHandle.value,0)!=WAIT_TIMEOUT) {
            // NEW was never called. Preserve any concurrent geometry conflict.
            record.stage=base==snapshot()?Stage::verified:Stage::conflict;
            saveRecord(record);intent.cancel();report(c.tr(L"Alta cancelada",L"Registration cancelled"));return;
        }
        auto accepted=call(ABM_NEW,data)!=0;
        auto disposition=registrationResult(accepted,current());
        if (disposition==AfterNew::uncertain) {
            record.stage=Stage::conflict; saveRecord(record); intent.cancel();
            report(c.tr(L"Alta incierta. Revisar registro",L"Registration uncertain. Review journal"));return;
        }
        registered=true;
        if (disposition==AfterNew::withdraw) {remove();return;}
        call(ABM_QUERYPOS,data);
        auto adjusted=strip(d.monitor,box(data.rc),d.dpi);
        if (!adjusted || adjusted->top!=d.work.top || !current()) {remove();return;}
        data.rc=rect(*adjusted);
        call(ABM_SETPOS,data);
#ifdef EXPLORER_TEST_FIXTURE
        Handle reached(OpenEventW(EVENT_MODIFY_STATE,FALSE,L"Local\\GWinNOME.01D.SetPos"));
        if (reached.value) {SetEvent(reached.value);Sleep(6000);}
#endif
        record.granted=box(data.rc);
        auto g=record.granted;
        if (!inside(g,d.monitor) || g.top!=adjusted->top || g.bottom!=adjusted->bottom || !current() ||
            !SetWindowPos(bar,HWND_TOPMOST,g.left,g.top,g.right-g.left,g.bottom-g.top,SWP_NOACTIVATE|SWP_SHOWWINDOW)) {remove();return;}
        record.stage=Stage::applied;
        if (!sameEffect() || !saveRecord(record) || !current() || (recovery && GetTickCount64()>deadline)) {remove();return;}
        report(c.tr(L"Reserva observada",L"Reservation observed"));
    }
    void probeReplacement() {
        auto tick=GetTickCount64();
        auto pid=shellProcess();
        if(pid && pid!=GetProcessId(shellHandle.value) && !replacement) {
            replacement=pid;deadline=tick+15000;
        }
        if(!current() || tick >= (replacement?deadline:unavailableDeadline) ||
           (pid && replacement && pid!=replacement)) {remove(true);return;}
        if(!replacement || !pid || snapshot()!=record.baseline) {
            if(!SetTimer(bar,1,250,nullptr))remove(true);
            return;
        }
        record.stage=Stage::removed;
        if(!saveRecord(record) || !peerVerify(tick)) {remove(true);return;}
        record.stage=Stage::verified;
        if(!saveRecord(record)) {remove(true);return;}
        awaitingShell=false;
        if(current() && GetTickCount64()<deadline)reserve(true);
        else intent.cancel();
    }
    void reconcile() {
        auto action=invalidation(registered,registered && WaitForSingleObject(shellHandle.value,0)==WAIT_OBJECT_0,
                                 !registered || sameEffect(),primary==MonitorFromPoint({0,0},MONITOR_DEFAULTTOPRIMARY));
        if (action==Change::replaceShell) {
            registered=false;awaitingShell=true;epoch=++intent.shell;
            ShowWindow(bar,SW_HIDE);
            replacement=0;unavailableDeadline=GetTickCount64()+15000;
            probeReplacement();
        } else if (action==Change::withdraw) remove(true);
        restartHint=false;check=false;
    }
    static LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp) {
        auto self=reinterpret_cast<Owner*>(GetWindowLongPtrW(w,GWLP_USERDATA));
        if (msg==WM_NCCREATE) {
            self=static_cast<Owner*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
            SetWindowLongPtrW(w,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(self));
        }
        if (!self) return DefWindowProcW(w,msg,wp,lp);
        auto& o=*self;
        #ifdef EXPLORER_TEST_FIXTURE
        if (msg==WM_APP+12) return o.calls;
        if (msg==WM_APP+11) {Sleep(7500);return 0;}
#endif
        if (msg==o.restart && o.restart) o.restartHint=true;
        if (msg==callbackMessage && wp==ABN_FULLSCREENAPP) o.fullscreen=lp?1:0;
        if (msg==WM_DISPLAYCHANGE || msg==WM_DPICHANGED || msg==WM_SETTINGCHANGE ||
            (msg==callbackMessage && (wp==ABN_POSCHANGED || wp==ABN_STATECHANGE))) o.check=true;
        if ((msg==WM_WTSSESSION_CHANGE && (wp==WTS_SESSION_LOCK || wp==WTS_CONSOLE_DISCONNECT || wp==WTS_SESSION_LOGOFF || wp==WTS_REMOTE_CONNECT)) ||
            (msg==WM_POWERBROADCAST && wp==PBT_APMSUSPEND) || msg==WM_QUERYENDSESSION) o.c.send(Command::release);
        if (msg==WM_ACTIVATE && o.registered) o.activation=true;
        if (msg==WM_WINDOWPOSCHANGED) o.notifyPosition=true;
        if (msg==WM_TIMER && wp==1) {
            KillTimer(w,1);
            o.retry=true;
        }
        if (msg==WM_PAINT) {
            PAINTSTRUCT ps{}; auto dc=BeginPaint(w,&ps);RECT r{};GetClientRect(w,&r);
            DrawTextW(dc,L"GWinNOME  ·  Explorer Lab",-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
            EndPaint(w,&ps);return 0;
        }
        return DefWindowProcW(w,msg,wp,lp);
    }
    void run() {
        WNDCLASSW wc{};wc.lpfnWndProc=proc;wc.hInstance=GetModuleHandleW(nullptr);wc.lpszClassName=barClass;
        wc.hbrBackground=GetSysColorBrush(COLOR_WINDOW);
        RegisterClassW(&wc);
        restart=RegisterWindowMessageW(L"TaskbarCreated");
        bar=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,barClass,L"GWinNOME 01D",WS_POPUP,
                            0,0,1,1,nullptr,nullptr,wc.hInstance,this);
        sessionWatch=bar && WTSRegisterSessionNotification(bar,NOTIFY_FOR_THIS_SESSION);
        HANDLE waits[]{c.release.value,c.wake.value,nullptr};
        while (!done && bar && restart && waits[0] && waits[1]) {
            waits[2]=shellHandle.value;
            DWORD count=registered?3:2;
            DWORD result=MsgWaitForMultipleObjectsEx(count,waits,INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
            if (result==WAIT_FAILED) break;
            if (count==3 && result==WAIT_OBJECT_0+2)restartHint=true;
            if (result==WAIT_OBJECT_0) {
                ResetEvent(c.release.value);
                {std::lock_guard hold(c.lock); ++c.serial;if (!c.closing)c.pending=Command::idle;}
                remove(); SetEvent(c.ack.value);
            }
            Command next;
            {std::lock_guard hold(c.lock);next=c.pending;c.pending=Command::idle;if(next==Command::reserve) ticket=c.serial;}
            if (next==Command::reserve) reserve();
            if (next==Command::release || next==Command::stop) remove();
            done=next==Command::stop;
            MSG m{};
            for (int n=0;n<32 && PeekMessageW(&m,nullptr,0,0,PM_REMOVE);++n) DispatchMessageW(&m);
            if (restartHint || check) reconcile();
            if (retry) {retry=false;if(awaitingShell)probeReplacement();}
            if (activation && registered) {APPBARDATA data{sizeof(data),bar};call(ABM_ACTIVATE,data);}
            activation=false;
            if (registered && fullscreen>=0 && lowered!=(fullscreen!=0)) {
                lowered=fullscreen!=0;SetWindowPos(bar,lowered?HWND_BOTTOM:HWND_TOPMOST,0,0,0,0,SWP_NOSIZE|SWP_NOMOVE|SWP_NOACTIVATE);
            }
            fullscreen=-1;
            if (registered && notifyPosition) {APPBARDATA data{sizeof(data),bar};call(ABM_WINDOWPOSCHANGED,data);}
            notifyPosition=false;
        }
        remove();
        if (sessionWatch) WTSUnRegisterSessionNotification(bar);
        if (bar) DestroyWindow(bar);
        PostMessageW(c.panel,WM_APP+3,0,0);
    }
};
}
