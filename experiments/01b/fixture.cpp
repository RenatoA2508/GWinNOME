#include "native.hpp"
#include <array>
#include <string>

namespace {
bool cancel{};
LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) noexcept {
    if (msg == WM_CLOSE || (msg == WM_KEYDOWN && wp == VK_ESCAPE)) { cancel = true; return 0; }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
INT_PTR CALLBACK dialog(HWND,UINT msg,WPARAM wp,LPARAM) noexcept {
    if (msg == WM_CLOSE || (msg == WM_COMMAND && LOWORD(wp) == IDCANCEL)) {
        cancel = true;
        return TRUE;
    }
    return FALSE;
}
void pumpUntil(ULONGLONG end) {
    while (!cancel) {
        MSG msg{};
        while (PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
            if (msg.message == WM_QUIT) cancel = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        const auto now = GetTickCount64();
        if (now >= end || cancel) return;
        if (MsgWaitForMultipleObjectsEx(0,nullptr,static_cast<DWORD>(end-now),
                QS_ALLINPUT,MWMO_INPUTAVAILABLE) == WAIT_FAILED) throw std::runtime_error("pump");
    }
}

struct Fixture {
    std::array<lab::Window,100> windows;
    std::ofstream file;
    unsigned count{8}, errors{};
    bool mixed{};
    HINSTANCE instance = GetModuleHandleW(nullptr);

    void record(unsigned slot, unsigned tag, const char* action, LONGLONG request, bool ok) {
        auto w = windows[slot].handle;
        RECT r{};
        bool got = w && GetWindowRect(w,&r);
        if (w) ok = ok && got && reinterpret_cast<UINT_PTR>(GetPropW(w,lab::marker)) == tag;
        int visible = w ? !!IsWindowVisible(w) : -1;
        int state = w ? (IsIconic(w) ? 1 : IsZoomed(w) ? 2 : 0) : -1;
        HWND owner = w ? GetWindow(w,GW_OWNER) : nullptr;
        auto confirm = lab::qpc();
        errors += !ok;
        if (!file.is_open()) return;
        file << request << ',' << confirm << ',' << lab::frequency() << ',' << tag << ',' << action
             << ',' << ok << ',';
        if (w) file << visible << ',' << state << ',' << (owner == windows[0].handle ? 1 : 0);
        else file << ",,";
        file << ',';
        if (got) file << r.left << ',' << r.top << ',' << r.right << ',' << r.bottom;
        else file << ",,,";
        file << '\n';
    }
    void make(unsigned slot,unsigned tag,bool cycle = false) {
        const auto title = L"GWinNOME B #" + std::to_wstring(tag);
        auto& w = windows[slot].handle;
        const auto owner = mixed && (slot==5 || slot==6) ? windows[0].handle : nullptr;
        const int x = 30 + 18*(slot%10), y = 40 + 15*(slot%10);
        const auto start = lab::qpc();
        if (mixed && slot==6) {
            struct alignas(DWORD) Template { DLGTEMPLATE layout; WORD menu, cls, title; } data{};
            data.layout.style = WS_CAPTION | WS_SYSMENU | WS_POPUP;
            data.layout.cx = 160;
            data.layout.cy = 70;
            w = CreateDialogIndirectParamW(instance,&data.layout,owner,dialog,0);
            if (w) SetWindowTextW(w,title.c_str());
        } else {
            const DWORD ex = mixed && slot==7 ? WS_EX_TOOLWINDOW : 0;
            w = CreateWindowExW(ex,L"GWinNOME.01B.Source",title.c_str(),WS_OVERLAPPEDWINDOW,
                x,y,260,140,owner,nullptr,instance,nullptr);
        }
        bool ok = w && SetPropW(w,lab::marker,reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(tag)));
        if (ok && !cycle && !(mixed && slot==2)) {
            ok = SetWindowPos(w,HWND_BOTTOM,x,y,260,140,SWP_NOACTIVATE|SWP_SHOWWINDOW) != FALSE;
            if (mixed && slot==3) ShowWindow(w,SW_SHOWMINNOACTIVE);
            if (mixed && slot==4) ShowWindow(w,SW_MAXIMIZE);
        }
        if (w) ok = ok && !!IsWindowVisible(w) == (!cycle && !(mixed && slot==2))
            && (!mixed || slot!=3 || IsIconic(w)) && (!mixed || slot!=4 || IsZoomed(w))
            && GetWindow(w,GW_OWNER) == owner
            && (!mixed || slot!=7 || (GetWindowLongPtrW(w,GWL_EXSTYLE) & WS_EX_TOOLWINDOW));
        record(slot,tag,"create",start,ok);
        if (!ok) throw std::runtime_error("create");
    }
    void drop(unsigned slot,unsigned tag) {
        auto& w = windows[slot].handle;
        const auto start = lab::qpc();
        RemovePropW(w,lab::marker);
        auto old = w;
        if (DestroyWindow(w)) w = nullptr;
        record(slot,tag,"destroy",start,!w && !IsWindow(old));
        if (w) throw std::runtime_error("destroy");
    }
    void move(unsigned slot,unsigned step,const char* action) {
        auto w = windows[slot].handle;
        const int x = 40 + (step%61)*3, y = 60 + (step%47)*2, width = 250 + step%37;
        auto start = lab::qpc();
        bool ok = SetWindowPos(w,nullptr,x,y,width,140,SWP_NOZORDER|SWP_NOACTIVATE) != FALSE;
        RECT r{};
        ok = ok && GetWindowRect(w,&r) && r.left==x && r.top==y && r.right==x+width && r.bottom==y+140;
        record(slot,slot+1,action,start,ok);
    }
    void transition(int command, const char* name) {
        auto w = windows[0].handle;
        auto start = lab::qpc();
        ShowWindow(w,command);
        const bool ok = command == SW_HIDE ? !IsWindowVisible(w) :
            command == SW_SHOWMINNOACTIVE ? IsIconic(w) :
            command == SW_MAXIMIZE ? IsZoomed(w) : IsWindowVisible(w) && !IsZoomed(w) && !IsIconic(w);
        record(0,1,name,start,ok);
        pumpUntil(GetTickCount64()+1000);
    }
    void mark(const char* phase) {
        record(0,1,phase,lab::qpc(),true);
        if (file.is_open()) file.flush();
    }
    void sequence(unsigned idle, unsigned settle, unsigned active) {
        pumpUntil(GetTickCount64()+1000ULL*settle);
        mark("idleStart");
        pumpUntil(GetTickCount64()+1000ULL*idle);
        mark("activeStart");
        const auto start = GetTickCount64();
        unsigned i{};
        while (!cancel && GetTickCount64()<start+active*1000ULL) {
            move(i%count,i,"normal");
            ++i;
            pumpUntil(start+i*100ULL);
        }
        mark("burstStart");
        for (unsigned j=0; j<10*count && !cancel; ++j) {
            move(j%count,i+j,"burst");
            if (j%20==19) pumpUntil(GetTickCount64());
        }
        mark("burstEnd");
        pumpUntil(GetTickCount64()+1500);
    }
};

int run() {
    if (!lab::standardUser() ||
        !SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) return 1;
    Fixture f;
    std::wstring_view mode = L"mixed";
    unsigned seconds=60, idle=6, settle=2, active=6;
    lab::Args args;
    std::filesystem::path log;
    while (args.index < args.count) {
        std::wstring_view a(args.next());
        if (a == L"--count") f.count = args.number(100);
        else if (a == L"--mode") mode = args.next();
        else if (a == L"--seconds") seconds = args.number(86400);
        else if (a == L"--idle") idle = args.number(600,0);
        else if (a == L"--settle") settle = args.number(300,0);
        else if (a == L"--active") active = args.number(60,0);
        else if (a == L"--log") log = args.next();
        else return 2;
    }
    f.mixed = mode == L"mixed" || mode == L"lifecycle";
    if (!f.mixed && mode!=L"brief" && mode!=L"cycles" && mode!=L"matrix" && mode!=L"soak" && mode!=L"static") return 2;
    if (!log.empty()) lab::open(f.file,log,
        "request,confirm,hz,tag,action,ok,visible,show,ownerTag,left,top,right,bottom");
    WNDCLASSW wc{};
    wc.hInstance = f.instance;
    wc.lpfnWndProc = proc;
    wc.lpszClassName = L"GWinNOME.01B.Source";
    wc.hCursor = LoadCursorW(nullptr,IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&wc)) return 1;
    if (mode == L"cycles" || mode == L"brief") {
        for (unsigned i=1; i<=1000 && !cancel; ++i) {
            f.make(0,i,true);
            if (mode == L"cycles") pumpUntil(GetTickCount64()+25);
            f.drop(0,i);
            pumpUntil(GetTickCount64()+10);
        }
    } else {
        for (unsigned i=0; i<f.count; ++i) f.make(i,i+1);
        f.mark("ready");
        if (mode == L"matrix") f.sequence(idle,settle,active);
        else if (mode == L"lifecycle") {
            pumpUntil(GetTickCount64()+1000);
            f.transition(SW_SHOWMINNOACTIVE,"minimize");
            f.transition(SW_RESTORE,"restore");
            f.transition(SW_MAXIMIZE,"maximize");
            f.transition(SW_RESTORE,"restore");
            f.transition(SW_HIDE,"hide");
            f.transition(SW_SHOWNOACTIVATE,"show");
            f.move(0,7,"normal");
            pumpUntil(GetTickCount64()+1000);
        } else if (mode == L"soak") {
            const auto begin = GetTickCount64();
            const auto until = lab::qpc() + seconds*lab::frequency();
            for (unsigned i=0; i<seconds && !cancel; ++i) {
                f.move(i%f.count,i,"soak");
                if (i%60==0) f.mark("minute");
                pumpUntil(begin+(i+1)*1000ULL);
            }
            // Tick-count scheduling can finish a fraction of a tick early.
            if (!cancel && lab::qpc() < until) pumpUntil(GetTickCount64()+25);
        } else pumpUntil(GetTickCount64()+1000ULL*seconds);
        for (auto i=f.count; i>0; --i) f.drop(i-1,i);
    }
    if (f.file.is_open()) f.file.flush();
    return f.errors ? 1 : cancel ? 3 : 0;
}
}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int) try { return run(); }
catch (const std::invalid_argument&) { return 2; }
catch (...) { return 1; }
