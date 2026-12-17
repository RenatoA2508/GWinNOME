#include "controls.h"
#include "hotkeys.hpp"
#include "touchpad.hpp"
#include <wtsapi32.h>
#include <shellapi.h>
#include <cstdio>
#include <share.h>
#include <string>
#include <string_view>

namespace {
using namespace input;
using std::wstring;
using std::to_wstring;

long long now() {
    LARGE_INTEGER t{};
    QueryPerformanceCounter(&t);
    return t.QuadPart;
}

bool standardUser() {
    HANDLE token{};
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    TOKEN_ELEVATION elevation{};
    DWORD size{};
    const bool ok = GetTokenInformation(token, TokenElevation, &elevation, sizeof elevation, &size)
        && !elevation.TokenIsElevated;
    CloseHandle(token);
    return ok;
}

bool onDesktop() {
    BOOL active{};
    return GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_IO,
        &active, sizeof active, nullptr) && active;
}

bool unlocked() {
    LPWSTR data{};
    DWORD size{};
    if (!WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
        WTSSessionInfoEx, &data, &size)) return false;
    const auto info = reinterpret_cast<WTSINFOEXW*>(data);
    const bool ok = size >= sizeof(WTSINFOEXW) && info->Level == 1 &&
        info->Data.WTSInfoExLevel1.SessionState == WTSActive &&
        info->Data.WTSInfoExLevel1.SessionFlags == WTS_SESSIONSTATE_UNLOCK;
    WTSFreeMemory(data);
    return ok && onDesktop();
}

struct Trace {
    FILE* file{};
    unsigned rows{};
    bool failed{};
    LARGE_INTEGER frequency{};
    Trace() { QueryPerformanceFrequency(&frequency); }
    ~Trace() { if (file) fclose(file); }
    bool open() {
        file = _wfsopen(L"commands.csv", L"wx", _SH_DENYWR);
        if (!file) return false;
        return fprintf(file, "event,source,command,generation,visible,focused,selected,received,"
            "executed,rejected,repeats,errors,hotkeys,wts,subscriptions,events,pad,hresult,"
            "toggle,suspend,manual,locked,disconnected,sleeping,uncertain,t0,t1,t2,hz\n") > 0;
    }
};

constexpr UINT stopPad = WM_APP + 1;
constexpr const char* commands[]{"Toggle","Show","Dismiss","Up","Down","Left","Right","Confirm","Cancel","Suspend"};
constexpr const char* sources[]{"Panel","Hotkey","Keyboard","Gesture"};

struct Lab {
    HWND panel{}, surface{};
    Hotkeys keys;
    Touchpad pad;
    Model model;
    Session& session{model.session};
    Trace trace;
    DWORD sessionId{};
    ULONGLONG boundary{};
    bool es{}, optIn{}, closing{};
    unsigned received{}, executed{}, rejected{}, repeats{}, errors{};
    int last{-1};
    DWORD configError{};

    explicit Lab(HWND window) : panel(window), keys(panel) {}
    ~Lab() {
        shutdown();
        SetWindowLongPtr(panel, DWLP_USER, 0);
        SetWindowLongPtr(surface, DWLP_USER, 0);
    }
    const wchar_t* tr(const wchar_t* spanish, const wchar_t* english) const {
        return es ? spanish : english;
    }
    void record(const char* event, const char* source = "-", const char* command = "-",
                long long t0 = 0, long long t1 = 0, long long t2 = 0) {
        if (!trace.file || trace.failed) return;
        if (++trace.rows > 4096 || fprintf(trace.file,
            "%s,%s,%s,%llu,%d,%d,%d,%u,%u,%u,%u,%u,%u,%d,%u,%u,%d,%ld,"
            "%u,%u,%d,%d,%d,%d,%d,%lld,%lld,%lld,%lld\n",
            event, source, command, model.generation, !!IsWindowVisible(surface),
            GetForegroundWindow() == surface, model.selected, received, executed, rejected,
            repeats, errors, keys.active(), session.observed, pad.subscriptions, pad.events,
            static_cast<int>(pad.status), pad.error, keys.binding(0).key, keys.binding(1).key,
            session.manual, session.locked, session.disconnected, session.sleeping, session.uncertain,
            t0, t1, t2, trace.frequency.QuadPart) < 0 || fflush(trace.file)) {
            trace.failed = true;
            ++errors;
        }
    }

    void labels() {
        SetDlgItemText(panel, MAIN_LABEL, tr(L"&Mostrar", L"&Toggle"));
        SetDlgItemText(panel, STOP_LABEL, tr(L"&Suspender", L"&Suspend"));
        SetDlgItemText(panel, MAIN_SET, tr(L"Aplicar 1", L"Apply 1"));
        SetDlgItemText(panel, STOP_SET, tr(L"Aplicar 2", L"Apply 2"));
        SetDlgItemText(panel, OPEN_PICKER, tr(L"&Abrir selección", L"&Open selection"));
        SetDlgItemText(panel, LANGUAGE, tr(L"English", L"Español"));
        SetDlgItemText(panel, EXIT_LAB, tr(L"Salir", L"Exit"));
        SetDlgItemText(panel, OPT_IN, tr(L"Tres dedos con foco en la lista", L"Three fingers in focused picker"));
        SetDlgItemText(panel, DISTANCE_LABEL, tr(L"Umbral", L"Threshold"));
        SetWindowText(surface, tr(L"GWinNOME | Selección", L"GWinNOME | Selection"));
        SetDlgItemText(surface, HINT, tr(L"Flechas para navegar · Enter para confirmar\nEsc para cancelar",
            L"Arrows to navigate · Enter to confirm\nEsc to cancel"));
        SetDlgItemText(surface, IDOK, tr(L"Confirmar", L"Confirm"));
        SetDlgItemText(surface, IDCANCEL, tr(L"Cancelar", L"Cancel"));
        SendDlgItemMessage(surface, OPTIONS_LIST, LB_RESETCONTENT, 0, 0);
        for (int i = 1; i <= Model::count; ++i) {
            auto name = tr(L"Elemento ", L"Item ") + to_wstring(i);
            SendDlgItemMessage(surface, OPTIONS_LIST, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.c_str()));
        }
        for (size_t i : {0u, 1u}) {
            const int box = i ? STOP_KEY : MAIN_KEY;
            SendDlgItemMessage(panel, box, CB_RESETCONTENT, 0, 0);
            SendDlgItemMessage(panel, box, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(tr(L"Desactivado", L"Disabled")));
            for (unsigned j = firstKey; j <= lastKey; ++j) {
                auto chord = L"Ctrl + Shift + F" + to_wstring(j - 0x6f);
                SendDlgItemMessage(panel, box, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(chord.c_str()));
            }
            const auto key = keys.binding(i).key;
            SendDlgItemMessage(panel, box, CB_SETCURSEL, key ? key - firstKey + 1 : 0, 0);
        }
    }

    void progress() {
        auto p = tr(L"Gesto ", L"Gesture ") + to_wstring(static_cast<int>(pad.gesture.progress * 100)) + L"%";
        SetDlgItemText(surface, PROGRESS_TEXT, p.c_str());
    }
    void draw() {
        if (closing) return;
        wstring state = session.safe ? tr(L"Modo seguro", L"Safe mode") :
            !session.interactive() ? tr(L"Sesión suspendida", L"Session suspended") :
            session.manual ? tr(L"Integración suspendida", L"Integration suspended") :
            !session.global() ? tr(L"Solo local · comprobar sesión", L"Local only · check session") :
            tr(L"Integración habilitada", L"Integration enabled");
        state += !IsWindowVisible(surface) ? tr(L" · Selección oculta", L" · Picker hidden") :
            GetForegroundWindow() == surface ? tr(L" · Selección con foco", L" · Picker focused") :
            tr(L" · Visible sin foco (Alt+Tab)", L" · Visible without focus (Alt+Tab)");
        SetDlgItemText(panel, STATE, state.c_str());
        for (size_t i : {0u, 1u}) {
            auto key = keys.binding(i).key;
            wstring status = keys.id(i) ? tr(L"Activo F", L"Active F") :
                !key ? tr(L"Desactivado", L"Disabled") : tr(L"Inactivo F", L"Inactive F");
            if (key) status += to_wstring(key - 0x6f);
            SetDlgItemText(panel, i ? STOP_STATUS : MAIN_STATUS, status.c_str());
        }
        wstring notice = tr(L"El atajo puede competir con otras aplicaciones. Elige Desactivado para liberarlo.",
                            L"Shortcuts may conflict with other apps. Choose Disabled to release one.");
        if (configError) notice = wstring(configError == ERROR_INVALID_PARAMETER ?
            tr(L"Asociación duplicada o inválida. ", L"Duplicate or invalid binding. ") :
            tr(L"Conflicto o error de registro. ", L"Conflict or registration error. ")) +
            tr(L"Comprueba los estados y elige otro atajo. ", L"Check status and choose another shortcut. ") +
            to_wstring(configError);
        if (keys.cleanupError()) notice = tr(L"Error al liberar. Cierra el laboratorio.", L"Release error. Exit the lab.");
        if (trace.failed) notice = tr(L"Registro de evidencia incompleto", L"Incomplete evidence log");
        SetDlgItemText(panel, NOTICE, notice.c_str());
        const wchar_t* reasons[]{tr(L"SDK insuficiente", L"SDK unavailable"), tr(L"desactivado", L"off"),
            tr(L"falta contrato 19", L"contract 19 missing"), tr(L"sin controlador WinRT", L"no WinRT controller"),
            tr(L"sin reconocedor", L"no recognizer"), tr(L"sin soporte", L"unsupported"),
            tr(L"dispositivo ausente o inactivo", L"device absent or inactive"),
            tr(L"disponible, en espera", L"available, idle"), tr(L"activo", L"active"), tr(L"error", L"error")};
        wstring touch = L"Touchpad · ";
        touch += reasons[static_cast<int>(pad.status)];
        if (pad.error) touch += L" HRESULT " + to_wstring(pad.error);
        touch += tr(L" · Eventos ", L" · Events ") + to_wstring(pad.events);
        SetDlgItemText(panel, TOUCH, touch.c_str());
        const bool allowed = session.global() && (pad.status == Touchpad::Status::Ready || pad.status == Touchpad::Status::Active);
        EnableWindow(GetDlgItem(panel, OPT_IN), allowed || optIn);
        EnableWindow(GetDlgItem(panel, DISTANCE_COMBO), allowed);
        for (auto id : {MAIN_KEY, STOP_KEY, MAIN_SET, STOP_SET}) EnableWindow(GetDlgItem(panel, id), session.global());
        EnableWindow(GetDlgItem(panel, PAUSE_INPUT), !session.safe && session.interactive());
        SetDlgItemText(panel, PAUSE_INPUT, session.global() ? tr(L"Suspender", L"Suspend") : tr(L"Reactivar", L"Resume"));
        const wchar_t* names[]{tr(L"Alternar",L"Toggle"),tr(L"Mostrar",L"Show"),tr(L"Ocultar",L"Dismiss"),
            tr(L"Arriba",L"Up"),tr(L"Abajo",L"Down"),tr(L"Izquierda",L"Left"),tr(L"Derecha",L"Right"),
            tr(L"Confirmar",L"Confirm"),tr(L"Cancelar",L"Cancel"),tr(L"Suspender",L"Suspend")};
        wstring summary = tr(L"Último comando · ", L"Last command · ");
        summary += last < 0 ? L"—" : names[last];
        summary += tr(L"\nEjecutados / recibidos ", L"\nExecuted / received ") + to_wstring(executed) +
            L" / " + to_wstring(received) + tr(L" · Errores ", L" · Errors ") + to_wstring(errors) +
            tr(L"\nRegistros ", L"\nRegistrations ") + to_wstring(keys.active()) +
            tr(L" · Suscripciones ", L" · Subscriptions ") + to_wstring(pad.subscriptions);
        SetDlgItemText(panel, SUMMARY, summary.c_str());
        SendDlgItemMessage(surface, OPTIONS_LIST, LB_SETCURSEL, model.selected, 0);
        auto result = tr(L"Confirmado · ", L"Confirmed · ") + (model.confirmed < 0 ? wstring(L"—") : to_wstring(model.confirmed+1));
        SetDlgItemText(surface, RESULT, result.c_str());
        progress();
    }

    void invalidate() {
        model.invalidate();
        boundary = GetTickCount64();
        keys.clear();
        if (keys.cleanupError()) ++errors;
        pad.stop();
        ShowWindow(surface, SW_HIDE);
    }
    void reconnect() {
        invalidate();
        configError = 0;
        if (!session.observed) {
            session.observed = ProcessIdToSessionId(GetCurrentProcessId(), &sessionId)
                && WTSRegisterSessionNotification(panel, NOTIFY_FOR_THIS_SESSION);
            if (!session.observed) ++errors;
        }
        session.uncertain = !session.observed || !unlocked();
        if (session.global()) {
            pad.probe();
            if (pad.error) ++errors;
            for (size_t i : {0u, 1u}) {
                if (const auto e = keys.change(i, keys.binding(i))) {
                    configError = e;
                    ++errors;
                }
            }
        } else pad.status = Touchpad::Status::Off;
    }
    void transition(const char* event) {
        if (session.interactive()) reconnect();
        else invalidate();
        record(event);
        draw();
    }
    void focus(bool active) {
        if (closing) return;
        if (!active) {
            boundary = GetTickCount64();
            ++model.generation;
        }
        model.focused = active && model.visible && GetForegroundWindow() == surface;
        pad.stop();
        if (model.focused && optIn && session.global() && onDesktop()) {
            pad.start(surface, model.generation, gestureEvent, this, true);
            if (pad.error) ++errors;
        }
        draw();
        record(active ? "activate" : "deactivate");
    }
    static void gestureEvent(void* state, Generation g, std::optional<Command> c, long long t0) {
        auto& lab = *static_cast<Lab*>(state);
        if (lab.closing || g != lab.model.generation) return;
        if (lab.pad.status == Touchpad::Status::Failed) {
            PostMessage(lab.panel, stopPad, static_cast<WPARAM>(g), 0);
            return;
        }
        if (c) lab.dispatch({*c, Source::Gesture, g}, t0);
        else lab.progress();
    }
    void dispatch(Intent intent, long long t0) {
        ++received;
        const auto c = intent.command;
        const auto s = sources[static_cast<int>(intent.source)];
        const auto name = commands[static_cast<int>(c)];
        if (!model.accepts(intent) || !onDesktop() ||
            ((intent.source == Source::Keyboard || intent.source == Source::Gesture) &&
             GetForegroundWindow() != surface)) {
            ++rejected;
            record("reject", s, name);
            return;
        }
        const auto t1 = now();
        model.apply(c);
        const auto t2 = now();
        ++executed;
        last = static_cast<int>(c);
        if (c == Command::Suspend) invalidate();
        else if (!model.visible) {
            pad.stop();
            ShowWindow(surface, SW_HIDE);
        } else if (c == Command::Show || c == Command::Toggle) {
            boundary = GetTickCount64();
            ShowWindow(surface, SW_SHOWNOACTIVATE);
            SetForegroundWindow(surface);
            if (GetForegroundWindow() == surface) {
                SetFocus(GetDlgItem(surface, OPTIONS_LIST));
                if (!model.focused) focus(true);
            }
            if (!IsWindowVisible(surface)) {
                ++errors;
                model.visible = false;
                focus(false);
            }
        }
        record("command", s, name, t0, t1, t2);
        draw();
    }
    void request(Command c, Source source, long long t) {
        dispatch({c, source, model.generation}, t);
    }
    bool keyboard(const MSG& msg, long long t) {
        if (msg.message != WM_KEYDOWN || !model.visible ||
            GetAncestor(msg.hwnd, GA_ROOT) != surface) return false;
        const bool list = msg.hwnd == GetDlgItem(surface, OPTIONS_LIST);
        Command c{};
        switch (msg.wParam) {
        case VK_ESCAPE: c = Command::Cancel; break;
        case VK_RETURN:
            c = msg.hwnd == GetDlgItem(surface, IDCANCEL) ? Command::Cancel : Command::Confirm;
            break;
        case VK_LEFT: c = Command::Left; break;
        case VK_RIGHT: c = Command::Right; break;
        case VK_UP: c = Command::Up; break;
        case VK_DOWN: c = Command::Down; break;
        default: return false;
        }
        if (!list && c != Command::Cancel && c != Command::Confirm) return false;
        if (!afterBarrier(msg.time, boundary) || msg.hwnd != GetFocus()) {
            ++rejected;
            record("stale");
        } else if (repeated(msg.lParam)) {
            ++repeats;
            record("repeat");
        } else if (c == Command::Cancel && (pad.gesture.phase == Gesture::Phase::Tracking ||
                                             pad.gesture.phase == Gesture::Phase::Pending)) {
            pad.cancel();
            record("cancelGesture");
            draw();
        } else request(c, Source::Keyboard, t);
        return true;
    }
    void configure(size_t i) {
        if (!session.global()) return;
        auto pos = SendDlgItemMessage(panel, i ? STOP_KEY : MAIN_KEY, CB_GETCURSEL, 0, 0);
        if (pos == CB_ERR) return;
        const auto before = keys.id(i);
        const input::Chord desired = pos ? input::Chord{modifiers, firstKey + static_cast<unsigned>(pos-1)} : input::Chord{};
        configError = keys.change(i, desired);
        if (configError) ++errors;
        if (keys.cleanupError()) {
            session.manual = true;
            invalidate();
        } else if (before != keys.id(i)) {
            ++model.generation;
            boundary = GetTickCount64();
            pad.stop();
        }
        labels();
        draw();
        record("configure");
    }
    void shutdown() {
        if (closing) return;
        closing = true;
        invalidate();
        if (session.observed) {
            if (WTSUnRegisterSessionNotification(panel)) session.observed = false;
            else ++errors;
        }
        record("exit");
    }
    INT_PTR message(HWND window, UINT msg, WPARAM w, LPARAM l) {
        const auto t = now();
        if (closing) return FALSE;
        if (window == surface) {
            if (msg == WM_ACTIVATE) focus(LOWORD(w) != WA_INACTIVE);
            if (msg == WM_CLOSE || (msg == WM_COMMAND && LOWORD(w) == IDCANCEL)) {
                request(Command::Dismiss, Source::Panel, t);
                return TRUE;
            }
            if (msg == WM_COMMAND && LOWORD(w) == OPTIONS_LIST && HIWORD(w) == LBN_SELCHANGE) {
                const auto index = SendDlgItemMessage(surface, OPTIONS_LIST, LB_GETCURSEL, 0, 0);
                if (model.focused && index >= 0 && index < Model::count) model.selected = static_cast<int>(index);
            }
            if (msg == WM_COMMAND && LOWORD(w) == IDOK) {
                request(Command::Confirm, Source::Keyboard, t);
                return TRUE;
            }
            return FALSE;
        }
        switch (msg) {
        case stopPad:
            if (w != model.generation || pad.status != Touchpad::Status::Failed) return TRUE;
            ++errors;
            pad.stop();
            draw();
            record("padError");
            return TRUE;
        case WM_HOTKEY:
            if (auto c = keys.resolve(w, l, static_cast<DWORD>(GetMessageTime()))) {
                if (!unlocked()) {
                    session.uncertain = true;
                    invalidate();
                    ++errors;
                    draw();
                }
                request(*c, Source::Hotkey, t);
            } else {
                ++received;
                ++rejected;
                record("stale","Hotkey");
            }
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (!session.observed || static_cast<DWORD>(l) != sessionId) return TRUE;
            switch (w) {
            case WTS_SESSION_LOCK: session.locked = true; transition("lock"); break;
            case WTS_SESSION_UNLOCK: session.locked = false; transition("unlock"); break;
            case WTS_REMOTE_DISCONNECT:
            case WTS_CONSOLE_DISCONNECT: session.disconnected = true; transition("disconnect"); break;
            case WTS_REMOTE_CONNECT:
            case WTS_CONSOLE_CONNECT: session.disconnected = false; transition("connect"); break;
            case WTS_SESSION_LOGOFF: session.locked = true; transition("logoff"); break;
            default: transition("session"); break;
            }
            return TRUE;
        case WM_POWERBROADCAST:
            if (w == PBT_APMSUSPEND) {
                session.sleeping = true;
                transition("sleep");
            } else if (w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND || w == PBT_APMRESUMECRITICAL) {
                session.sleeping = false;
                transition("wake");
            }
            return TRUE;
        case WM_COMMAND:
            switch (LOWORD(w)) {
            case MAIN_SET: configure(0); break;
            case STOP_SET: configure(1); break;
            case LANGUAGE: es = !es; labels(); draw(); break;
            case OPT_IN:
            case DISTANCE_COMBO:
                if (LOWORD(w) == DISTANCE_COMBO && HIWORD(w) != CBN_SELCHANGE) return FALSE;
                pad.stop();
                optIn = IsDlgButtonChecked(panel, OPT_IN) == BST_CHECKED;
                pad.gesture.threshold = 6.f * (1 + static_cast<float>(
                    SendDlgItemMessage(panel, DISTANCE_COMBO, CB_GETCURSEL, 0, 0)));
                ++model.generation;
                keys.barrier();
                draw();
                record("gestureSettings");
                break;
            case OPEN_PICKER: request(Command::Show, Source::Panel, t); break;
            case PAUSE_INPUT:
                if (session.global()) request(Command::Suspend, Source::Panel, t);
                else if (!session.safe && session.interactive()) {
                    session.manual = false;
                    transition("resume");
                }
                break;
            case EXIT_LAB:
            case IDCANCEL: PostMessage(panel, WM_CLOSE, 0, 0); break;
            default: return FALSE;
            }
            return TRUE;
        case WM_CLOSE:
            shutdown();
            PostQuitMessage(0);
            return TRUE;
        }
        return FALSE;
    }
};

INT_PTR CALLBACK procedure(HWND window, UINT msg, WPARAM w, LPARAM l) {
    auto* lab = reinterpret_cast<Lab*>(GetWindowLongPtr(window, DWLP_USER));
    if (!lab) return FALSE;
    try { return lab->message(window, msg, w, l); }
    catch (...) { PostQuitMessage(1); return TRUE; }
}

struct Dialog {
    HWND window;
    ~Dialog() { if (window) DestroyWindow(window); }
};

int run(HINSTANCE instance, bool safe, bool es, bool trace) {
    Dialog panel{CreateDialog(instance, MAKEINTRESOURCE(PANEL), nullptr, procedure)};
    Dialog picker{CreateDialog(instance, MAKEINTRESOURCE(SURFACE), nullptr, procedure)};
    if (!panel.window || !picker.window) return 1;
    Lab lab(panel.window);
    lab.surface = picker.window;
    lab.es = es;
    lab.session.safe = safe;
    if (trace && !lab.trace.open()) return 3;
    SetWindowLongPtr(panel.window, DWLP_USER, reinterpret_cast<LONG_PTR>(&lab));
    SetWindowLongPtr(picker.window, DWLP_USER, reinterpret_cast<LONG_PTR>(&lab));
    for (auto distance : {L"6", L"12", L"18"})
        SendDlgItemMessage(lab.panel, DISTANCE_COMBO, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(distance));
    SendDlgItemMessage(lab.panel, DISTANCE_COMBO, CB_SETCURSEL, 1, 0);
    lab.labels();
    lab.transition("start");
    ShowWindow(lab.panel, SW_SHOWNORMAL);
    MSG msg{};
    BOOL result{};
    while ((result = GetMessage(&msg, nullptr, 0, 0)) > 0) {
        if (msg.message == WM_KEYDOWN && lab.keyboard(msg, now())) continue;
        HWND root = GetAncestor(msg.hwnd, GA_ROOT);
        if ((root == lab.surface || root == lab.panel) && IsDialogMessage(root, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    lab.shutdown();
    return result < 0 || msg.wParam || lab.keys.active() || lab.session.observed || lab.trace.failed ? 1 : 0;
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    if (!standardUser()) return 4;
    int argc{};
    auto args = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!args) return 2;
    bool safe{}, trace{}, validArgs{true};
    bool es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
    for (int i = 1; i < argc; ++i) {
        std::wstring_view arg(args[i]);
        if (arg == L"--safe-mode") safe = true;
        else if (arg == L"--es") es = true;
        else if (arg == L"--en") es = false;
        else if (arg == L"--trace") trace = true;
        else validArgs = false;
    }
    LocalFree(args);
    if (!validArgs) return 2;
    try { return run(instance, safe, es, trace); }
    catch (...) { return 1; }
}
