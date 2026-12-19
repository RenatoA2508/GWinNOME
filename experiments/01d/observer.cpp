#include "native.hpp"
#include <dwmapi.h>
#include <shellapi.h>
#include <psapi.h>
#include <algorithm>
#include <iostream>
#include <string_view>
using namespace explorer;
namespace {
ULONGLONG now(){return GetTickCount64();}
template<class F> bool until(ULONGLONG end,F f) {
    do {if(f())return now()<=end;Sleep(25);}while(now()<end);
    return false;
}
bool restored(const Snapshot& base,ULONGLONG start) {
    ULONGLONG first{};
    return base.count && until(start+5000,[&]{
        if(snapshot()!=base)first=0;
        else if(!first)first=now();
        return first && now()-first>=250;
    });
}
struct Child {
    Handle process;
    DWORD pid{};
    HWND panel{},demo{},bar{};
    bool launch(const wchar_t* name,std::wstring args) {
        wchar_t path[MAX_PATH]{};
        auto n=GetModuleFileNameW(nullptr,path,MAX_PATH);if(!n || n==MAX_PATH)return false;
        std::wstring exe(path,n);
        exe=exe.substr(0,exe.find_last_of(L'\\')+1)+name;
        auto cmd=L"\""+exe+L"\" "+args;
        STARTUPINFOW si{sizeof(si)};PROCESS_INFORMATION p{};
        if(!CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&p))return false;
        Handle initial(p.hThread);
        process.value=p.hProcess;pid=p.dwProcessId;return true;
    }
    static BOOL CALLBACK collect(HWND w,LPARAM data) {
        auto& c=*reinterpret_cast<Child*>(data);
        DWORD id{};GetWindowThreadProcessId(w,&id);if(id!=c.pid)return TRUE;
        wchar_t cls[80]{};GetClassNameW(w,cls,80);
        if(!wcscmp(cls,panelClass))c.panel=w;
        if(!wcscmp(cls,demoClass))c.demo=w;
        if(!wcscmp(cls,barClass))c.bar=w;
        return TRUE;
    }
    bool ready() {
        return until(now()+5000,[&]{EnumWindows(collect,reinterpret_cast<LPARAM>(this));return panel && demo && bar;});
    }
    bool kill() {
        return TerminateProcess(process.value,77) && WaitForSingleObject(process.value,2000)==WAIT_OBJECT_0;
    }
    int code(DWORD timeout) {
        DWORD code{};
        if(WaitForSingleObject(process.value,timeout)!=WAIT_OBJECT_0 || !GetExitCodeProcess(process.value,&code))return -1;
        return static_cast<int>(code);
    }
};
bool resources(HANDLE,const char*);
int recovery() {
    Child c;
    if(!c.launch(L"gwin-explorer-lab.exe",L"--recover --quiet"))return -1;
    auto t=now();
    resources(c.process.value,"recover");
    auto result=c.code(5500);
    std::cout<<"recover_ms="<<now()-t<<" exit="<<result<<std::endl;
    return result;
}
bool active(Child& c,const Snapshot& base) {
    auto d=base.screens[0];
    auto b=strip(d.monitor,d.work,d.dpi);
    if(!b)return false;
    auto expected=base;
    expected.screens[0].work.top=b->bottom;
    RECT actual{};
    return IsWindowVisible(c.bar) && GetWindowRect(c.bar,&actual) && box(actual)==*b && snapshot()==expected;
}
bool frame(Child& c) {
    RECT visible{},outer{};
    auto s=snapshot();
    if(!s.count || !IsZoomed(c.demo) || !GetWindowRect(c.demo,&outer) ||
       FAILED(DwmGetWindowAttribute(c.demo,DWMWA_EXTENDED_FRAME_BOUNDS,&visible,sizeof(visible))))return false;
    std::wcout<<L"visible="<<format(box(visible))<<L" outer="<<format(box(outer))<<std::endl;
    return inside(box(visible),s.screens[0].work) && visible.top==s.screens[0].work.top;
}
bool resources(HANDLE h,const char* role) {
    PROCESS_MEMORY_COUNTERS_EX m{};m.cb=sizeof(m);
    FILETIME created{},exit{},kernel{},user{};DWORD handles{};
    if(!GetProcessMemoryInfo(h,reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&m),sizeof(m)) ||
       !GetProcessTimes(h,&created,&exit,&kernel,&user) || !GetProcessHandleCount(h,&handles))return false;
    auto ticks=[](FILETIME f){return (static_cast<ULONGLONG>(f.dwHighDateTime)<<32)|f.dwLowDateTime;};
    std::cout<<role<<" tick_ms="<<now()<<" cpu_100ns="<<ticks(user)+ticks(kernel)<<" private="<<m.PrivateUsage
        <<" handles="<<handles<<" USER="<<GetGuiResources(h,GR_USEROBJECTS)<<" GDI="<<GetGuiResources(h,GR_GDIOBJECTS)<<std::endl;
    return true;
}
bool campaign(std::wstring_view test) {
    Handle witness(exclusiveEvent(watchName));
    if(!witness.value || !standard() || !console() || !shellProcess())return false;
    Record r{};auto state=readRecord(r);
    if(state==Read::invalid || (state==Read::valid && r.stage!=Stage::verified))return false;
    auto base=snapshot();Sleep(250);
    if(!base.count || snapshot()!=base)return false;
    // Exclude an unrelated lab before launching a fixture.
    Handle existing(OpenEventW(SYNCHRONIZE,FALSE,instanceName));
    if(existing.value || GetLastError()!=ERROR_FILE_NOT_FOUND)return false;
    Handle reached(test==L"crash-setpos"?exclusiveEvent(L"Local\\GWinNOME.01D.SetPos"):nullptr);
    if(test==L"crash-setpos" && !reached.value)return false;
    Child c;
    if(!c.launch(L"gwin-explorer-fixture.exe",L"--campaign --es"))return false;
    bool ok=c.ready();
    if(ok)ok=recovery()==(state==Read::absent?2:0);
    UINT hint=RegisterWindowMessageW(L"TaskbarCreated");
    if(ok && test==L"fullscreen") {
        PostMessageW(c.bar,hint,0,0);
        ok=restored(base,now()) && !IsWindowVisible(c.bar);
        std::cout<<"simulated_inactive_restart="<<ok<<std::endl;
    }
    int count=test==L"cycles"?10:1;
    bool dead=false;
    for(int i=0;ok && i<count;i++) {
        std::cout<<"attempt="<<i+1<<" request_tick="<<now()<<std::endl;
        ok=PostMessageW(c.panel,WM_COMMAND,1,0)!=0;
        if(test==L"crash-setpos") {
            ok=ok && WaitForSingleObject(reached.value,5000)==WAIT_OBJECT_0;
        } else ok=ok && until(now()+5000,[&]{
            Record applied{};
            return active(c,base) && readRecord(applied)==Read::valid && applied.stage==Stage::applied &&
                   applied.baseline==base;
        });
        if(!ok)break;
        if(test==L"cycles") {
            PostMessageW(c.panel,WM_COMMAND,4,0);
            ok=until(now()+2500,[&]{return IsZoomed(c.demo);}) && frame(c);
        } else if(test==L"fullscreen") {
            Record before{},after{};
            ok=readRecord(before)==Read::valid;
            PostMessageW(c.bar,hint,0,0);
            PostMessageW(c.bar,hint,0,0);
            PostMessageW(c.bar,WM_APP+2,ABN_FULLSCREENAPP,1);
            ok=ok && until(now()+2000,[&]{return !(GetWindowLongPtrW(c.bar,GWL_EXSTYLE)&WS_EX_TOPMOST) && active(c,base);});
            PostMessageW(c.bar,WM_APP+2,ABN_FULLSCREENAPP,0);
            ok=ok && until(now()+2000,[&]{return (GetWindowLongPtrW(c.bar,GWL_EXSTYLE)&WS_EX_TOPMOST) && active(c,base);});
            ok=ok && readRecord(after)==Read::valid && after.generation==before.generation;
            std::cout<<"simulated_notifications="<<ok<<std::endl;
            PostMessageW(c.panel,WM_COMMAND,4,0);
            ok=ok && until(now()+2500,[&]{return GetForegroundWindow()==c.demo;});
            PostMessageW(c.demo,WM_KEYDOWN,VK_F11,0);
            ok=ok && until(now()+3000,[&]{return !(GetWindowLongPtrW(c.bar,GWL_EXSTYLE)&WS_EX_TOPMOST)
                        && GetForegroundWindow()==c.demo && active(c,base);});
            PostMessageW(c.demo,WM_KEYDOWN,VK_F11,0);
            ok=ok && until(now()+3000,[&]{return (GetWindowLongPtrW(c.bar,GWL_EXSTYLE)&WS_EX_TOPMOST) && active(c,base);});
        } else if(test==L"idle") {
            for(int k=0;k<3;k++) {
                if(k)Sleep(30000);
                ok=resources(c.process.value,"lab") && resources(GetCurrentProcess(),"observer") && active(c,base) && ok;
                DWORD_PTR calls{};
                if(!SendMessageTimeoutW(c.bar,WM_APP+12,0,0,SMTO_ABORTIFHUNG,200,&calls))ok=false;
                std::cout<<"shell_calls="<<calls<<std::endl;
            }
        } else if(test==L"restart") {
            auto access=[](){
                for(auto prompt:{"Abra Inicio.","Compruebe la barra de tareas.","Abra la bandeja y el desbordamiento si existe.",
                                  "Cambie de ventana con Alt+Tab.","Recorra el panel con Tab y compruebe el foco."}){
                    std::cout<<prompt<<" Escriba SI si funciona."<<std::endl;
                    std::string answer;std::getline(std::cin,answer);std::cout<<"human_confirmed="<<(answer=="SI")<<std::endl;
                    if(answer!="SI")return false;
                }return true;
            };
            ok=access();
            auto old=shellProcess();
            if(ok)std::cout<<"Reserva activa. Reinicie Explorer manualmente desde el Administrador de tareas."<<std::endl;
            ULONGLONG absent{};
            ok=ok && until(now()+120000,[&]{auto p=shellProcess();if(!p && !absent)absent=now();return p && p!=old;});
            auto available=now();
            std::cout<<"new_shell_tick="<<available<<" unavailable_observed_ms="<<(absent?available-absent:0)<<std::endl;
            ok=ok && until(available+15000,[&]{Record next{};return readRecord(next)==Read::valid &&
                next.stage==Stage::applied && next.generation>=r.generation+2 && active(c,base);});
            std::cout<<"recovery_ms="<<now()-available<<std::endl;
            ok=ok && access();
        }
        ULONGLONG start=now();
        if(test==L"crash-setpos" || test==L"crash-stable") {
            dead=c.kill();start=now();std::cout<<"death_tick="<<start<<std::endl;ok=dead && ok;
        } else if(test==L"panel-hang" || test==L"owner-hang") {
            auto panel=test==L"panel-hang";
            PostMessageW(panel?c.panel:c.bar,panel?WM_APP+10:WM_APP+11,0,0);
            DWORD_PTR unused{};
            bool blocked=until(now()+1000,[&]{return !SendMessageTimeoutW(panel?c.panel:c.bar,WM_NULL,0,0,SMTO_BLOCK,100,&unused);});
            start=now();
            int rc=recovery();
            if(panel)ok=blocked && rc==0 && ok;
            else {
                dead=c.kill();start=now();std::cout<<"death_tick="<<start<<std::endl;
                ok=blocked && rc==4 && dead && ok;
            }
        } else if(test==L"restart" && ok) {
            std::cout<<"En el panel del laboratorio pulse Escape. La franja debe desaparecer."<<std::endl;
            DWORD_PTR tick{};
            ok=until(now()+60000,[&]{return SendMessageTimeoutW(c.panel,WM_APP+13,0,0,SMTO_ABORTIFHUNG,250,&tick) && tick;});
            if(ok)start=tick;
            else PostMessageW(c.panel,WM_COMMAND,2,0);
        } else PostMessageW(c.panel,WM_COMMAND,2,0);
        bool clean=restored(base,start);
        std::cout<<"release_or_death_tick="<<start<<" verification_tick="<<now()<<" clean="<<clean<<std::endl;
        ok=ok && clean;
        if(ok && !dead)ok=until(start+5000,[&]{Record journal{};return readRecord(journal)==Read::valid && journal.stage==Stage::verified;});
    }
    if(!dead) {
        PostMessageW(c.panel,WM_CLOSE,0,0);
        if(c.code(8000)!=0)ok=false;
    }
    if(!ok) {
        std::cerr<<"STOP. Conserve el intento. Ejecute --recover; compruebe el escritorio antes del rescate."<<std::endl;
        return false;
    }
    return recovery()==0 && recovery()==0;
}
}
int wmain(int argc,wchar_t** argv) {
    if(!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2) || argc<2)return 2;
    std::wstring_view op=argv[1];
    if(op==L"snapshot") {
        auto s=snapshot();std::wcout<<L"monitors="<<s.count<<std::endl;
        for(unsigned i=0;i<s.count;i++)std::wcout<<format(s.screens[i].monitor)<<L" work="<<format(s.screens[i].work)<<L" dpi="<<s.screens[i].dpi<<std::endl;
        return s.count?0:1;
    }
    if(op==L"verify" && argc==3) {
        Record r{};return readRecord(r)==Read::valid && r.stage==Stage::removed &&
            restored(r.baseline,_wcstoui64(argv[2],nullptr,10))?0:1;
    }
    if(op==L"idle-panel") {
        Child c;
        auto base=snapshot();
        if(!base.count || !c.launch(L"gwin-explorer-fixture.exe",L"--safe-mode --en"))return 1;
        bool ok=c.ready();
        if(ok) {
            auto hint=RegisterWindowMessageW(L"TaskbarCreated");
            PostMessageW(c.bar,hint,0,0);PostMessageW(c.bar,hint,0,0);
            for(int sample=0;sample<3;sample++) {
                if(sample)Sleep(30000);
                DWORD_PTR calls{};
                ok=resources(c.process.value,"lab") && resources(GetCurrentProcess(),"observer") &&
                    SendMessageTimeoutW(c.bar,WM_APP+12,0,0,SMTO_BLOCK,250,&calls) && calls==0 &&
                    !IsWindowVisible(c.bar) && snapshot()==base && ok;
                std::cout<<"inactive_shell_calls="<<calls<<std::endl;
            }
        }
        PostMessageW(c.panel,WM_CLOSE,0,0);
        return c.code(5000)==0 && ok?0:1;
    }
    if(op==L"safe-channel") {
        Handle existing(OpenEventW(SYNCHRONIZE,FALSE,instanceName));
        if(existing.value || GetLastError()!=ERROR_FILE_NOT_FOUND)return 3;
        Record journal{};
        auto state=readRecord(journal);
        if(state==Read::invalid || (state==Read::valid && journal.stage!=Stage::verified))return 3;
        auto base=snapshot();
        Child primary,duplicate;
        if(!primary.launch(L"gwin-explorer-lab.exe",L"--safe-mode --en"))return 1;
        bool ok=primary.ready();
        if(ok && duplicate.launch(L"gwin-explorer-lab.exe",L"--es")) {
            ok=until(now()+3000,[&]{EnumWindows(Child::collect,reinterpret_cast<LPARAM>(&duplicate));return duplicate.panel!=nullptr;});
            HWND button=GetDlgItem(duplicate.panel,1);
            ok=ok && button && !IsWindowEnabled(button);
            PostMessageW(duplicate.panel,WM_CLOSE,0,0);
            ok=duplicate.code(3000)==0 && ok;
        } else ok=false;
        if(ok) {
            DWORD_PTR reply{};
            auto releaseButton=GetDlgItem(primary.panel,2);
            auto exitButton=GetDlgItem(primary.panel,3);
            ok=SendMessageTimeoutW(primary.panel,WM_NEXTDLGCTL,reinterpret_cast<WPARAM>(releaseButton),TRUE,SMTO_BLOCK,500,&reply)!=0;
            PostMessageW(releaseButton,WM_KEYDOWN,VK_TAB,0);
            GUITHREADINFO focus{sizeof(focus)};
            DWORD thread=GetWindowThreadProcessId(primary.panel,nullptr);
            ok=ok && until(now()+1000,[&]{return GetGUIThreadInfo(thread,&focus) && focus.hwndFocus==exitButton;});
            std::cout<<"synthetic_tab="<<ok<<std::endl;
            int expected=state==Read::absent?2:0;
            int a=recovery(), b=recovery();
            Child first,second;
            bool overlap=first.launch(L"gwin-explorer-lab.exe",L"--recover --quiet") &&
                         second.launch(L"gwin-explorer-lab.exe",L"--recover --quiet");
            overlap=overlap && first.code(5500)==expected && second.code(5500)==expected;
            std::cout<<"concurrent_recovery="<<overlap<<std::endl;
            ok=ok && overlap && a==expected && b==expected && !IsWindowVisible(primary.bar);
        }
        PostMessageW(primary.panel,WM_CLOSE,0,0);
        return primary.code(5000)==0 && ok && restored(base,now())?0:1;
    }
    if(op==L"watch") {
        Child probe;
        if(!probe.launch(L"gwin-explorer-observer.exe",L"safe-channel") || probe.code(15000)!=0)return 1;
        Handle h(exclusiveEvent(watchName));if(!h.value)return 1;
        std::cout<<"Observador preparado. Intro para salir."<<std::endl;std::string line;std::getline(std::cin,line);return 0;
    }
    if(argc==3 && std::wstring_view(argv[2])==L"--disposable-confirmed") {
        for(auto allowed:{L"cycles",L"fullscreen",L"idle",L"restart",L"crash-setpos",L"crash-stable",L"owner-hang",L"panel-hang"})
            if(op==allowed)return campaign(op)?0:1;
    }
    return 2;
}
