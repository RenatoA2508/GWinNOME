#include "cards.hpp"
#include "platform.hpp"
#include "policy.hpp"

#include <commctrl.h>
#include <dbt.h>
#include <psapi.h>
#include <shellapi.h>
#include <wtsapi32.h>

#include <cstdio>
#include <cwchar>
#include <cstring>
#include <sstream>

namespace {
using namespace workspace;
constexpr wchar_t panel_class[] = L"GWinNOME.WorkspaceExplorer";
constexpr UINT event_hint = WM_APP + 1;
constexpr UINT_PTR coalesce_timer = 1, slow_timer = 2;
constexpr unsigned page_size = 4;
enum Control { native_mode = 101, demo_mode, language, quit, refresh, group, previous, next,
               add_card, remove_card, reset_demo, card_start = 201 };

std::wstring guid_string(const NativeDesktopId& id) {
    GUID guid;
    std::memcpy(&guid, id.data(), sizeof(guid));
    wchar_t value[40]{};
    StringFromGUID2(guid, value, static_cast<int>(std::size(value)));
    return value;
}

std::wstring code(HRESULT hr) {
    wchar_t value[16]{};
    std::swprintf(value, std::size(value), L"0x%08lX", static_cast<unsigned long>(hr));
    return value;
}

class Report {
public:
    bool open(const wchar_t* path) {
        file_.reset(CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW,
                                FILE_ATTRIBUTE_NORMAL, nullptr));
        if (file_.get() != INVALID_HANDLE_VALUE) return !!file_;
        file_.release();
        return false;
    }
    void sample(const char* kind, Clock::time_point start, unsigned publications, const Snapshot* snapshot = nullptr,
                bool d2d = false) {
        if (!file_) return;
        PROCESS_MEMORY_COUNTERS_EX memory{};
        const auto self = GetCurrentProcess();
        GetProcessMemoryInfo(self, reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory), sizeof(memory));
        DWORD handles{};
        GetProcessHandleCount(self, &handles);
        FILETIME create{}, exit{}, kernel{}, user{};
        GetProcessTimes(self, &create, &exit, &kernel, &user);
        const auto ticks = [](FILETIME t) { return (std::uint64_t{t.dwHighDateTime} << 32) | t.dwLowDateTime; };
        std::ostringstream line;
        line << kind << " elapsed_us=" << std::chrono::duration_cast<std::chrono::microseconds>(Clock::now()-start).count()
             << " cpu_100ns=" << ticks(kernel) + ticks(user) << " private_bytes=" << memory.PrivateUsage
             << " handles=" << handles << " gdi=" << GetGuiResources(self, GR_GDIOBJECTS)
             << " user=" << GetGuiResources(self, GR_USEROBJECTS) << " publications=" << publications
             << " d2d=" << d2d;
        if (snapshot) {
            unsigned confirmed{}, other{}, unknown{}, denied_count{}, inconsistent{}, min{}, owners{}, fixtures{}, guids{};
            for (const auto& w : snapshot->windows) {
                switch (w.reading.membership()) {
                case Membership::current: ++confirmed; break;
                case Membership::other: ++other; break;
                case Membership::unknown: ++unknown; break;
                case Membership::denied: ++denied_count; break;
                case Membership::inconsistent: ++inconsistent; break;
                }
                min += w.show == Show::minimized;
                owners += w.owner == Owner::observed;
                fixtures += w.fixture;
                guids += w.reading.guid.has_value() && !w.reading.inconsistent && !w.reading.denied;
            }
            line << " reconcile_us=" << snapshot->elapsed.count() << " windows=" << snapshot->windows.size()
                 << " monitors=" << snapshot->monitors.size() << " provider=" << static_cast<int>(snapshot->provider)
                 << " provider_hr=" << std::hex << static_cast<unsigned long>(snapshot->provider_code) << std::dec
                 << " restricted=" << snapshot->restricted << " current=" << confirmed << " other=" << other
                 << " unknown=" << unknown << " denied=" << denied_count << " inconsistent=" << inconsistent
                 << " minimized=" << min << " owners=" << owners << " fixtures=" << fixtures
                 << " usable_guids=" << guids
                 << " degraded=" << snapshot->degraded();
        }
        line << "\r\n";
        const auto bytes = line.str();
        DWORD size{};
        WriteFile(file_.get(), bytes.data(), static_cast<DWORD>(bytes.size()), &size, nullptr);
    }
private:
    UniqueHandle file_{nullptr, CloseHandle};
};

class Explorer {
public:
    Explorer(Report& report, Clock::time_point start, bool fallback, bool spanish)
        : report_(report), start_(start), cards_(fallback), spanish_(spanish) {}
    ~Explorer() {
        if (host_) DestroyWindow(host_);
        if (font_) DeleteObject(font_);
    }
    int run(HINSTANCE instance);
    unsigned publications() const { return publications_; }

private:
    const wchar_t* tr(const wchar_t* en, const wchar_t* es) const { return spanish_ ? es : en; }
    HWND control(const wchar_t* cls, DWORD style, int id = 0, DWORD extended = 0) const;
    bool setup();
    void layout();
    void font();
    void labels();
    void group_list();
    void update();
    void native_text();
    void demo_text();
    void refresh_later(bool immediate = false);
    void request();
    void accept();
    void invalidate(bool session = false, bool topology = false, bool clear = false);
    void barrier();
    void watch_shell();
    void command(int id, int notification);
    LRESULT message(UINT msg, WPARAM w, LPARAM l);
    static LRESULT CALLBACK dispatch(HWND hwnd, UINT msg, WPARAM w, LPARAM l);
    static void CALLBACK win_event(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child, DWORD, DWORD);
    static thread_local Explorer* active_;

    Report& report_;
    Clock::time_point start_;
    Cards cards_;
    bool spanish_{}, demo_mode_{}, foreground_{}, locked_{}, suspended_{}, display_off_{};
    bool event_pending_{}, timer_{}, pending_{}, slow_{}, session_events_{};
    HPOWERNOTIFY display_events_{};
    UINT taskbar_created_{};
    std::array<HWINEVENTHOOK, 4> hooks_{};
    DWORD shell_pid_{};
    HWND host_{}, mode_native_{}, mode_demo_{}, lang_{}, exit_{}, refresh_{}, group_{}, previous_{}, next_{},
        add_{}, remove_{}, reset_{}, status_{}, details_{}, capabilities_{};
    std::array<HWND, page_size> slot_buttons_{};
    HFONT font_{};
    Publication publication_;
    ObservedGroups groups_;
    Observer observer_;
    std::optional<Snapshot> snapshot_;
    WorkspaceId selected_{};
    DynamicPolicy demo_;
    unsigned page_{}, publications_{};
    std::wstring detail_text_, capability_text_;
    void set_readouts(std::wstring details, std::wstring capabilities);
};
thread_local Explorer* Explorer::active_{};

HWND Explorer::control(const wchar_t* cls, DWORD style, int id, DWORD extended) const {
    return CreateWindowExW(extended, cls, L"", WS_CHILD | style, 0, 0, 0, 0, host_,
                           reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), nullptr, nullptr);
}

bool Explorer::setup() {
    const auto button = [&](int id, DWORD style = BS_PUSHBUTTON) { return control(L"BUTTON", WS_TABSTOP | style, id); };
    mode_native_ = button(native_mode);
    mode_demo_ = button(demo_mode);
    lang_ = button(language);
    exit_ = button(quit);
    refresh_ = button(refresh);
    group_ = control(L"COMBOBOX", WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, group);
    previous_ = button(previous);
    for (unsigned i = 0; i < page_size; ++i) slot_buttons_[i] = button(card_start + i);
    next_ = button(next);
    add_ = button(add_card);
    remove_ = button(remove_card);
    reset_ = button(reset_demo);
    status_ = control(L"STATIC", SS_LEFT);
    constexpr DWORD text_style = ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL | WS_TABSTOP;
    details_ = control(L"EDIT", text_style, 0, WS_EX_CLIENTEDGE);
    capabilities_ = control(L"EDIT", text_style, 0, WS_EX_CLIENTEDGE);
    if (!mode_native_ || !mode_demo_ || !lang_ || !exit_ || !refresh_ || !group_ || !previous_ ||
        !next_ || !add_ || !remove_ || !reset_ || !status_ || !details_ || !capabilities_ ||
        std::ranges::any_of(slot_buttons_, [](HWND slot) { return !slot; })) return false;
    font();
    labels();
    group_list();
    for (HWND control : {mode_native_, mode_demo_, lang_, exit_, status_, details_, capabilities_})
        ShowWindow(control, SW_SHOWNA);
    return true;
}

void Explorer::labels() {
    SetWindowTextW(mode_native_, tr(L"&Native observation", L"Observación &nativa"));
    SetWindowTextW(mode_demo_, tr(L"&Dynamic demo", L"&Demo dinámica"));
    SetWindowTextW(lang_, spanish_ ? L"English" : L"Español");
    SetWindowTextW(exit_, tr(L"E&xit", L"&Salir"));
    SetWindowTextW(refresh_, tr(L"&Refresh (F5)", L"&Actualizar (F5)"));
    SetWindowTextW(previous_, tr(L"Previous", L"Anterior"));
    SetWindowTextW(next_, tr(L"Next", L"Siguiente"));
    SetWindowTextW(add_, tr(L"Add card", L"Añadir tarjeta"));
    SetWindowTextW(remove_, tr(L"Remove card", L"Retirar tarjeta"));
    SetWindowTextW(reset_, tr(L"Reset demo", L"Reiniciar demo"));
}

void Explorer::font() {
    LOGFONTW spec{};
    spec.lfHeight = -MulDiv(10, GetDpiForWindow(host_), 72);
    lstrcpyW(spec.lfFaceName, L"Segoe UI");
    const auto replacement = CreateFontIndirectW(&spec);
    if (!replacement) return;
    for (HWND c = GetWindow(host_, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
        SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(replacement), TRUE);
    if (font_) DeleteObject(font_);
    font_ = replacement;
}

void Explorer::layout() {
    RECT r{};
    GetClientRect(host_, &r);
    const auto d = [dpi = GetDpiForWindow(host_)](int n) { return MulDiv(n, dpi, 96); };
    const int pane = std::max(1, static_cast<int>(r.right) - d(32));
    const int split = pane * 56 / 100;
    const auto place = [&](HWND c, int x, int y, int width, int height, bool visible = true) {
        MoveWindow(c, x, y, std::max(1, width), std::max(1, height), TRUE);
        if (visible != (IsWindowVisible(c) != FALSE) || !IsWindowVisible(host_))
            ShowWindow(c, visible ? SW_SHOWNA : SW_HIDE);
    };
    place(mode_native_, d(16), d(14), d(155), d(33));
    place(mode_demo_, d(179), d(14), d(144), d(33));
    place(lang_, std::max(d(332), static_cast<int>(r.right) - d(190)), d(14), d(86), d(33));
    place(exit_, std::max(d(427), static_cast<int>(r.right) - d(96)), d(14), d(80), d(33));
    place(status_, d(16), d(57), pane, d(40));
    place(refresh_, d(16), d(102), d(145), d(32), !demo_mode_);
    place(group_, d(171), d(103), std::min(pane - d(155), d(405)), d(260), !demo_mode_);
    const int y = demo_mode_ ? d(222) : d(148);
    place(details_, d(16), y, split, r.bottom - y - d(16));
    place(capabilities_, d(24) + split, y, pane - split - d(8), r.bottom - y - d(16));
    const int card = (pane - d(216)) / page_size;
    place(previous_, d(16), d(105), d(98), d(57), demo_mode_);
    for (unsigned i = 0; i < page_size; ++i)
        place(slot_buttons_[i], d(122) + static_cast<int>(i) * card, d(105), card - d(5),
              d(57), demo_mode_ && page_ + i < demo_.spaces().size());
    place(next_, d(24) + pane - d(106), d(105), d(98), d(57), demo_mode_);
    place(add_, d(16), d(172), d(135), d(34), demo_mode_);
    place(remove_, d(160), d(172), d(135), d(34), demo_mode_);
    place(reset_, d(304), d(172), d(135), d(34), demo_mode_);
}

void Explorer::group_list() {
    if (selected_ > 1 && std::ranges::none_of(groups_.groups(), [&](const auto& item) {
        return item.second + 1 == selected_;
    })) selected_ = 0;
    SendMessageW(group_, CB_RESETCONTENT, 0, 0);
    const auto insert = [&](const std::wstring& text, WorkspaceId id) {
        const auto index = SendMessageW(group_, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text.c_str()));
        if (index < 0) return;
        SendMessageW(group_, CB_SETITEMDATA, index, static_cast<LPARAM>(id));
        if (id == selected_) SendMessageW(group_, CB_SETCURSEL, index, 0);
    };
    insert(tr(L"All eligible observations", L"Todas las observaciones elegibles"), 0);
    insert(tr(L"No usable group GUID", L"Sin GUID de grupo utilizable"), 1);
    for (const auto& [guid, id] : groups_.groups())
        insert(tr(L"Observed group ", L"Grupo observado ") + std::to_wstring(id) + L"  " + guid_string(guid), id + 1);
}

void Explorer::set_readouts(std::wstring details, std::wstring capabilities) {
    if (detail_text_ != details) {
        detail_text_ = std::move(details);
        SetWindowTextW(details_, detail_text_.c_str());
    }
    if (capability_text_ != capabilities) {
        capability_text_ = std::move(capabilities);
        SetWindowTextW(capabilities_, capability_text_.c_str());
    }
}

void Explorer::native_text() {
    const auto freshness = publication_.freshness();
    const auto* state = freshness == Freshness::current ? tr(L"Latest sample", L"Última muestra")
        : freshness == Freshness::degraded ? tr(L"Degraded sample", L"Muestra degradada")
        : freshness == Freshness::stale ? tr(L"Stale sample", L"Muestra obsoleta")
        : tr(L"No current sample", L"Sin muestra actual");
    std::wstring caption = tr(L"Native observation  •  ", L"Observación nativa  •  ");
    caption += state;
    if (locked_ || suspended_ || display_off_) caption += tr(L"  •  paused", L"  •  en pausa");
    else if (slow_) caption += tr(L"  •  provider delayed", L"  •  demora del proveedor");
    else if (pending_) caption += tr(L"  •  refreshing", L"  •  actualizando");
    caption += tr(L"\r\nGroups show a partial inventory. Selection only filters this panel.",
                  L"Los grupos forman un inventario parcial. La selección solo filtra este panel.");
    SetWindowTextW(status_, caption.c_str());
    std::wostringstream rows, caps;
    rows << tr(L"Window observations", L"Observaciones de ventanas") << L"\r\n";
    if (snapshot_) {
        rows << state << L"  #" << snapshot_->stamp.revision << L"\r\n\r\n";
        unsigned shown{};
        for (const auto& w : snapshot_->windows) {
            const auto& r = w.reading;
            const auto found = r.guid && !r.inconsistent && !r.denied ? groups_.groups().find(*r.guid)
                                                                      : groups_.groups().end();
            const auto id = found == groups_.groups().end() ? 1 : found->second + 1;
            if (selected_ && selected_ != id) continue;
            ++shown;
            rows << tr(L"Window ", L"Ventana ") << w.id.number;
            if (w.fixture) rows << tr(L" · test fixture", L" · ventana de prueba");
            if (w.dialog) rows << tr(L" · dialog", L" · diálogo");
            rows << L" · ";
            switch (r.membership()) {
            case Membership::current: rows << tr(L"observed on current desktop", L"observada en el escritorio activo"); break;
            case Membership::other: rows << tr(L"observed on another desktop", L"observada en otro escritorio"); break;
            case Membership::denied: rows << tr(L"access denied", L"acceso denegado"); break;
            case Membership::inconsistent: rows << tr(L"inconsistent reading", L"lectura inconsistente"); break;
            case Membership::unknown: rows << tr(L"unknown membership", L"pertenencia desconocida"); break;
            }
            if (id > 1) rows << tr(L" · group ", L" · grupo ") << id - 1;
            else if (r.membership() == Membership::current && !r.guid)
                rows << tr(L" · GUID unavailable", L" · GUID no disponible");
            rows << L"\r\n";
            switch (w.show) {
            case Show::normal: rows << tr(L"Normal", L"Normal"); break;
            case Show::minimized: rows << tr(L"Minimized", L"Minimizada"); break;
            case Show::maximized: rows << tr(L"Maximized", L"Maximizada"); break;
            case Show::unknown: rows << tr(L"Show state unknown", L"Estado de ventana desconocido"); break;
            }
            if (w.cloaked == true) rows << tr(L" · cloaked", L" · oculta por DWM");
            if (!w.cloaked) rows << tr(L" · cloak unknown", L" · ocultación DWM desconocida");
            if (w.owner_id) rows << tr(L" · owner window ", L" · propietaria ") << w.owner_id->number;
            else if (w.owner == Owner::unknown) rows << tr(L" · owner unknown", L" · propietaria desconocida");
            if (w.monitor) rows << tr(L" · monitor ", L" · monitor ") << *w.monitor;
            else rows << tr(L" · monitor unknown", L" · monitor desconocido");
            rows << L"\r\n";
            if (r.guid_code || r.current_code)
                rows << L"GUID " << code(r.guid_code) << tr(L" · Current ", L" · Activo ") << code(r.current_code) << L"\r\n";
            rows << L"\r\n";
        }
        if (!shown) rows << tr(L"No eligible rows in this filter.\r\n", L"Sin filas elegibles en este filtro.\r\n");
        rows << tr(L"Restricted before query: ", L"Restringidas antes de la consulta: ") << snapshot_->restricted
             << tr(L" · excluded: ", L" · excluidas: ") << snapshot_->skipped
             << tr(L" · vanished: ", L" · desaparecidas: ") << snapshot_->vanished;
        if (snapshot_->partial) rows << tr(L"\r\nEnumeration or session incomplete.", L"\r\nEnumeración o sesión incompleta.");
    } else rows << tr(L"\r\nUse Refresh when this desktop is available.", L"\r\nUsa Actualizar cuando este escritorio esté disponible.");
    caps << tr(L"Capabilities", L"Capacidades") << L"\r\n\r\n"
         << tr(L"Public query provider: ", L"Proveedor público de consultas: ");
    if (!observer_.available()) caps << tr(L"unavailable (worker startup)", L"no disponible (inicio del trabajador)");
    else if (!snapshot_ || freshness == Freshness::stale) caps << tr(L"unknown / awaiting valid read", L"desconocido / pendiente de lectura válida");
    else if (snapshot_->provider == Capability::available) caps << tr(L"available", L"disponible");
    else if (snapshot_->provider == Capability::unknown) caps << tr(L"unknown", L"desconocido");
    else caps << tr(L"unavailable ", L"no disponible ") << code(snapshot_->provider_code);
    caps << L"\r\n" << (std::ranges::all_of(hooks_, [](auto h) { return !!h; })
        ? tr(L"Explorer event hints: available; use Refresh for changes elsewhere",
             L"Avisos de Explorer: disponibles; usa Actualizar para cambios en otras aplicaciones")
        : tr(L"Explorer event hints: incomplete; use Refresh", L"Avisos de Explorer: incompletos; usa Actualizar"));
    if (!session_events_ || !display_events_)
        caps << tr(L"\r\nSession or display notifications incomplete.", L"\r\nNotificaciones de sesión o pantalla incompletas.");
    caps << tr(L"\r\nFull native inventory, order, empty desktops and topology subscription: unavailable."
               L"\r\nNative create, delete, switch, movement and private interfaces: blocked by owner."
               L"\r\nExternal window operations: blocked by safety (D22/D44)."
               L"\r\nTask View remains available via Win+Tab. Open another instance explicitly if needed.\r\n\r\nMonitors",
               L"\r\nInventario nativo completo, orden, escritorios vacíos y suscripción de topología: no disponibles."
               L"\r\nCrear, eliminar, cambiar, mover e interfaces privadas: bloqueados por el propietario."
               L"\r\nOperaciones sobre ventanas externas: bloqueadas por seguridad (D22/D44)."
               L"\r\nVista de tareas sigue disponible con Win+Tab. Abre otra instancia explícitamente si hace falta.\r\n\r\nMonitores");
    if (snapshot_) {
        caps << L"  #" << snapshot_->stamp.topology << L" · " << state;
        if (!snapshot_->monitors_complete) caps << tr(L" · incomplete", L" · incompleto");
        unsigned i{};
        for (const auto& m : snapshot_->monitors) {
            caps << L"\r\n" << ++i << L"  " << m.device;
            if (m.primary) caps << tr(L" · primary", L" · principal");
            caps << L"\r\n(" << m.bounds.left << L", " << m.bounds.top << L")  "
                 << m.bounds.right - m.bounds.left << L" × " << m.bounds.bottom - m.bounds.top << L"  · DPI ";
            if (m.dpi) caps << *m.dpi;
            else caps << tr(L"unknown", L"desconocido");
        }
    }
    set_readouts(rows.str(), caps.str());
}

void Explorer::demo_text() {
    SetWindowTextW(status_, tr(L"Dynamic demo  •  Synthetic cards\r\nFill the last space to create another spare. "
                              L"Select a different space to release an unnecessary empty space.",
                              L"Demo dinámica  •  Tarjetas sintéticas\r\nOcupa el último espacio para crear otro libre. "
                              L"Cambia la selección para liberar un espacio vacío innecesario."));
    std::wostringstream summary;
    summary << tr(L"Demo spaces", L"Espacios de demostración") << L"\r\n\r\n";
    unsigned ordinal{}, count{}, active_cards{};
    for (const auto& s : demo_.spaces()) {
        summary << ++ordinal << L"  ·  ID " << s.id << L"  ·  " << s.cards << tr(L" cards", L" tarjetas");
        if (s.id == demo_.active()) { summary << tr(L"  ·  selected", L"  ·  seleccionado"); active_cards = s.cards; }
        if (ordinal == demo_.spaces().size()) summary << tr(L"  ·  trailing spare", L"  ·  reserva final");
        summary << L"\r\n";
        count += s.cards;
    }
    set_readouts(summary.str(), tr(
        L"Local demo controls\r\n\r\nTab moves between controls. Space activates a focused button. "
        L"Previous and Next page through the strip. Escape closes Explorer.\r\n\r\n"
        L"The demo keeps two or more spaces and a trailing spare. IDs survive changes to their displayed position. "
        L"Windows continues to manage real desktops through Task View.",
        L"Controles locales de la demo\r\n\r\nTab recorre los controles. Espacio activa el botón enfocado. "
        L"Anterior y Siguiente recorren la tira por páginas. Escape cierra Explorer.\r\n\r\n"
        L"La demo conserva al menos dos espacios y uno libre al final. Los ID sobreviven a cambios de posición. "
        L"Windows sigue gestionando los escritorios reales mediante Vista de tareas."));
    for (unsigned i = 0; i < page_size && i + page_ < demo_.spaces().size(); ++i) {
        const auto& slot = demo_.spaces()[i + page_];
        std::wstring label = tr(L"Space ", L"Espacio ") + std::to_wstring(i + page_ + 1);
        if (slot.id == demo_.active()) label += L"*";
        label += L" · " + std::to_wstring(slot.cards);
        SetWindowTextW(slot_buttons_[i], label.c_str());
        InvalidateRect(slot_buttons_[i], nullptr, FALSE);
    }
    EnableWindow(previous_, page_ != 0);
    EnableWindow(next_, page_ + page_size < demo_.spaces().size());
    EnableWindow(add_, count < DynamicPolicy::card_limit);
    EnableWindow(remove_, active_cards != 0);
}

void Explorer::update() {
    if (demo_mode_) demo_text();
    else native_text();
    layout();
}

void Explorer::invalidate(bool session, bool topology, bool clear) {
    publication_.invalidate(session, topology);
    observer_.invalidate(publication_.stamp());
    pending_ = slow_ = false;
    KillTimer(host_, slow_timer);
    if (clear) {
        snapshot_.reset();
        groups_.clear();
        selected_ = 0;
        group_list();
    }
}

void Explorer::barrier() {
    KillTimer(host_, coalesce_timer);
    timer_ = false;
    invalidate(true, false, true);
    cards_.release();
    update();
}

void Explorer::watch_shell() {
    DWORD pid{};
    if (const auto shell = GetShellWindow()) GetWindowThreadProcessId(shell, &pid);
    if (pid == shell_pid_ && std::ranges::all_of(hooks_, [](auto h) { return !!h; })) return;
    shell_pid_ = pid;
    for (auto& h : hooks_) {
        if (h) UnhookWinEvent(h);
        h = nullptr;
    }
    if (!pid || pid == GetCurrentProcessId()) return;
    constexpr DWORD ranges[][2] = {{EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND}, {EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}};
    for (unsigned i = 0; i < hooks_.size(); ++i)
        hooks_[i] = SetWinEventHook(ranges[i][0], ranges[i][1], nullptr, win_event, pid, 0,
                                    WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
}

void Explorer::refresh_later(bool immediate) {
    if (locked_ || suspended_ || display_off_ || demo_mode_ || (!foreground_ && !immediate)) return;
    if (immediate) {
        KillTimer(host_, coalesce_timer);
        timer_ = false;
        request();
    } else if (!timer_) {
        timer_ = SetTimer(host_, coalesce_timer, 180, nullptr) != 0;
    }
}

void Explorer::request() {
    if (locked_ || suspended_ || display_off_ || demo_mode_) return;
    pending_ = observer_.available();
    if (pending_) {
        observer_.request(publication_.stamp());
        SetTimer(host_, slow_timer, 2000, nullptr);
    }
    native_text();
}

void Explorer::accept() {
    auto value = observer_.take();
    if (!value || event_pending_ || locked_ || suspended_ || display_off_ || demo_mode_ ||
        !publication_.publish(value->stamp, value->degraded())) return;
    pending_ = slow_ = false;
    KillTimer(host_, slow_timer);
    groups_.update(value->windows);
    snapshot_ = std::move(value);
    ++publications_;
    group_list();
    native_text();
    report_.sample("publication", start_, publications_, &*snapshot_);
}

void Explorer::command(int id, int notification) {
    if (id == group && notification == CBN_SELCHANGE) {
        const auto index = SendMessageW(group_, CB_GETCURSEL, 0, 0);
        const auto selected = SendMessageW(group_, CB_GETITEMDATA, index, 0);
        if (selected >= 0) selected_ = static_cast<WorkspaceId>(selected);
        native_text();
        return;
    }
    if (notification != BN_CLICKED) return;
    switch (id) {
    case quit: DestroyWindow(host_); return;
    case language: spanish_ = !spanish_; labels(); group_list(); break;
    case native_mode:
        if (demo_mode_) {
            demo_mode_ = false;
            invalidate();
            refresh_later(true);
        }
        break;
    case demo_mode:
        if (!demo_mode_) {
            demo_mode_ = true;
            KillTimer(host_, coalesce_timer);
            timer_ = false;
            invalidate();
        }
        break;
    case refresh:
        if (locked_ && readable_session()) { locked_ = false; barrier(); }
        watch_shell();
        invalidate();
        refresh_later(true);
        return;
    case previous: if (demo_mode_ && page_ >= page_size) page_ -= page_size; break;
    case next: if (demo_mode_ && page_ + page_size < demo_.spaces().size()) page_ += page_size; break;
    case add_card: if (demo_mode_) demo_.add(demo_.active()); break;
    case remove_card: if (demo_mode_) demo_.remove(demo_.active()); break;
    case reset_demo: if (demo_mode_) { demo_.reset(); page_ = 0; } break;
    default:
        if (!demo_mode_ || id < card_start || id >= card_start + static_cast<int>(page_size)) return;
        const auto index = page_ + static_cast<unsigned>(id - card_start);
        if (index >= demo_.spaces().size()) return;
        if (const auto chosen = demo_.spaces()[index].id; demo_.select(chosen)) {
            const auto selected = std::ranges::find(demo_.spaces(), chosen, &DemoSpace::id);
            const auto position = static_cast<unsigned>(selected - demo_.spaces().begin());
            page_ = (position / page_size) * page_size;
            SetFocus(slot_buttons_[position % page_size]);
        }
        break;
    }
    update();
    if (GetFocus() == nullptr || !IsWindowEnabled(GetFocus()) || !IsWindowVisible(GetFocus()))
        SetFocus(demo_mode_ ? mode_demo_ : mode_native_);
    if (demo_mode_ && (id == demo_mode || id == reset_demo)) {
        UpdateWindow(slot_buttons_[0]);
        report_.sample("demo", start_, publications_, nullptr, cards_.accelerated());
    }
}

void CALLBACK Explorer::win_event(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child, DWORD, DWORD) {
    auto* app = active_;
    if (!app || app->event_pending_ || !window || app->demo_mode_ || app->locked_ ||
        app->suspended_ || app->display_off_) return;
    if (event >= EVENT_OBJECT_CREATE && (object != OBJID_WINDOW || child != CHILDID_SELF)) return;
    if (!app->foreground_ && !app->pending_) return;
    app->event_pending_ = PostMessageW(app->host_, event_hint, 0, 0) != FALSE;
}

LRESULT Explorer::message(UINT msg, WPARAM w, LPARAM l) {
    if (taskbar_created_ && msg == taskbar_created_) {
        watch_shell();
        invalidate(true, false, true);
        refresh_later();
        update();
        return 0;
    }
    switch (msg) {
    case event_hint:
        event_pending_ = false;
        if (!demo_mode_ && !locked_ && !suspended_ && !display_off_) {
            const bool changed = publication_.freshness() != Freshness::stale || pending_;
            if (changed) { invalidate(); native_text(); }
            refresh_later();
        }
        return 0;
    case WM_ACTIVATE:
        foreground_ = LOWORD(w) != WA_INACTIVE;
        if (!demo_mode_) {
            const auto previous_shell = shell_pid_;
            if (foreground_) watch_shell();
            const bool replaced = previous_shell != shell_pid_;
            invalidate(replaced, false, replaced);
            refresh_later();
            native_text();
        }
        return 0;
    case WM_WTSSESSION_CHANGE:
        switch (w) {
        case WTS_SESSION_LOCK: case WTS_SESSION_LOGOFF: case WTS_CONSOLE_DISCONNECT: case WTS_REMOTE_DISCONNECT:
            locked_ = true; break;
        case WTS_SESSION_UNLOCK: case WTS_SESSION_LOGON: case WTS_CONSOLE_CONNECT: case WTS_REMOTE_CONNECT:
            locked_ = !readable_session(); break;
        default: break;
        }
        barrier();
        refresh_later();
        return 0;
    case WM_POWERBROADCAST:
        if (w == PBT_APMSUSPEND || w == PBT_APMRESUMEAUTOMATIC || w == PBT_APMRESUMESUSPEND) {
            suspended_ = w == PBT_APMSUSPEND;
            barrier();
            refresh_later();
        } else if (w == PBT_POWERSETTINGCHANGE && l) {
            const auto& setting = *reinterpret_cast<const POWERBROADCAST_SETTING*>(l);
            if (IsEqualGUID(setting.PowerSetting, GUID_SESSION_DISPLAY_STATUS) &&
                setting.DataLength == sizeof(DWORD)) {
                DWORD status{};
                std::memcpy(&status, setting.Data, sizeof(status));
                const bool off = status == PowerMonitorOff;
                if (off != display_off_) {
                    display_off_ = off;
                    barrier();
                    refresh_later();
                }
            }
        }
        return TRUE;
    case WM_DISPLAYCHANGE:
    case WM_DEVICECHANGE:
        if (msg == WM_DEVICECHANGE && w != DBT_DEVNODES_CHANGED) break;
        invalidate(false, true, true);
        refresh_later();
        update();
        return 0;
    case WM_DPICHANGED: {
        const auto& rect = *reinterpret_cast<const RECT*>(l);
        SetWindowPos(host_, nullptr, rect.left, rect.top, rect.right - rect.left,
                     rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE);
        cards_.release();
        font();
        layout();
        invalidate(false, true);
        refresh_later();
        if (!demo_mode_) native_text();
        return 0;
    }
    case WM_SETTINGCHANGE:
        if (!demo_mode_) {
            invalidate(false, true);
            refresh_later();
            native_text();
        }
        InvalidateRect(host_, nullptr, TRUE);
        return 0;
    case WM_TIMER:
        if (w == coalesce_timer) {
            KillTimer(host_, coalesce_timer);
            timer_ = false;
            if (foreground_) request();
        } else if (w == slow_timer) {
            KillTimer(host_, slow_timer);
            slow_ = pending_;
            if (!demo_mode_) native_text();
        }
        return 0;
    case WM_NOTIFY: {
        const auto& header = *reinterpret_cast<const NMHDR*>(l);
        if (header.code == NM_CUSTOMDRAW && header.idFrom >= card_start && header.idFrom < card_start + page_size) {
            const auto& draw = *reinterpret_cast<const NMCUSTOMDRAW*>(l);
            if (draw.dwDrawStage != CDDS_PREPAINT) return CDRF_DODEFAULT;
            DRAWITEMSTRUCT item{};
            item.hwndItem = header.hwndFrom;
            item.hDC = draw.hdc;
            item.rcItem = draw.rc;
            item.itemState = GetFocus() == item.hwndItem ? ODS_FOCUS : 0;
            wchar_t label[96]{};
            GetWindowTextW(item.hwndItem, label, static_cast<int>(std::size(label)));
            const auto index = page_ + static_cast<unsigned>(header.idFrom - card_start);
            const bool selected = index < demo_.spaces().size() && demo_.spaces()[index].id == demo_.active();
            if (locked_ || suspended_ || display_off_) {
                Cards fallback(true);
                fallback.draw(item, label, selected, GetDpiForWindow(host_));
            } else cards_.draw(item, label, selected, GetDpiForWindow(host_));
            return CDRF_SKIPDEFAULT;
        }
        break;
    }
    case WM_SIZE: layout(); return 0;
    case WM_GETMINMAXINFO: {
        auto& bounds = *reinterpret_cast<MINMAXINFO*>(l);
        const auto dpi = GetDpiForWindow(host_);
        bounds.ptMinTrackSize = {MulDiv(660, dpi, 96), MulDiv(470, dpi, 96)};
        return 0;
    }
    case WM_COMMAND: command(LOWORD(w), HIWORD(w)); return 0;
    case WM_CLOSE: DestroyWindow(host_); return 0;
    case WM_DESTROY:
        KillTimer(host_, coalesce_timer);
        KillTimer(host_, slow_timer);
        active_ = nullptr;
        for (auto h : hooks_) if (h) UnhookWinEvent(h);
        if (display_events_) UnregisterPowerSettingNotification(display_events_);
        if (session_events_) WTSUnRegisterSessionNotification(host_);
        observer_.invalidate({});
        cards_.release();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(host_, msg, w, l);
}

LRESULT CALLBACK Explorer::dispatch(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    auto* app = reinterpret_cast<Explorer*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        app = static_cast<Explorer*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        app->host_ = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
    }
    if (!app) return DefWindowProcW(hwnd, msg, w, l);
    const auto result = app->message(msg, w, l);
    if (msg == WM_NCDESTROY) app->host_ = nullptr;
    return result;
}

int Explorer::run(HINSTANCE instance) {
    const INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    WNDCLASSW cls{};
    cls.lpfnWndProc = dispatch;
    cls.hInstance = instance;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cls.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    cls.lpszClassName = panel_class;
    if (!RegisterClassW(&cls)) return 1;
    const auto dpi = GetDpiForSystem();
    if (!CreateWindowExW(WS_EX_CONTROLPARENT, panel_class, L"GWinNOME Workspace Explorer",
                         WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT,
                         MulDiv(980, dpi, 96), MulDiv(658, dpi, 96), nullptr, nullptr, instance, this))
        return 1;
    if (!setup()) return 1;
    taskbar_created_ = RegisterWindowMessageW(L"TaskbarCreated");
    session_events_ = WTSRegisterSessionNotification(host_, NOTIFY_FOR_THIS_SESSION) != FALSE;
    display_events_ = RegisterPowerSettingNotification(host_, &GUID_SESSION_DISPLAY_STATUS, DEVICE_NOTIFY_WINDOW_HANDLE);
    active_ = this;
    locked_ = !readable_session();
    watch_shell();
    update();
    ShowWindow(host_, SW_SHOWNORMAL);
    SetFocus(mode_native_);
    refresh_later(true);
    const auto ready = observer_.ready();
    const DWORD count = ready ? 1 : 0;
    for (;;) {
        const auto wait = MsgWaitForMultipleObjectsEx(count, ready ? &ready : nullptr, INFINITE,
                                                     QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_FAILED) return 1;
        MSG msg{};
        for (int i = 0; i < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
            if (msg.message == WM_QUIT) return 0;
            if (!host_) continue;
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) { DestroyWindow(host_); continue; }
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_F5 && !demo_mode_) {
                command(refresh, BN_CLICKED);
                continue;
            }
            if (!IsDialogMessageW(host_, &msg)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
        }
        if (ready && WaitForSingleObject(ready, 0) == WAIT_OBJECT_0) accept();
    }
}

LRESULT CALLBACK fixture_message(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    switch (msg) {
    case WM_CREATE:
        CreateWindowW(L"BUTTON", L"Diálogo de prueba / Test dialog", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                      20, 20, 240, 40, hwnd, reinterpret_cast<HMENU>(1), nullptr, nullptr);
        return 0;
    case WM_COMMAND:
        if (LOWORD(w) == 1) MessageBoxW(hwnd, L"Fixture de GWinNOME Workspace Explorer",
                                        L"Diálogo de prueba / Test dialog", MB_OK);
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, w, l);
}

int fixture(HINSTANCE instance) {
    WNDCLASSW cls{};
    cls.hInstance = instance;
    cls.lpfnWndProc = fixture_message;
    cls.lpszClassName = fixture_class;
    cls.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    cls.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    if (!RegisterClassW(&cls)) return 1;
    const auto hwnd = CreateWindowW(fixture_class, L"GWinNOME · Ventana de prueba / Test window",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 390, 180,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
        if (!IsDialogMessageW(hwnd, &msg)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return 0;
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    const auto start = workspace::Clock::now();
    try {
        if (!workspace::standard_user()) return 2;
        int argc{};
        const std::unique_ptr<wchar_t*, decltype(&LocalFree)> args(
            CommandLineToArgvW(GetCommandLineW(), &argc), LocalFree);
        if (!args) return 2;
        bool use_fixture{}, fallback{};
        bool es = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
        Report report;
        for (int i = 1; i < argc; ++i) {
            const std::wstring_view arg(args.get()[i]);
            if (arg == L"--fixture") use_fixture = true;
            else if (arg == L"--fallback") fallback = true;
            else if (arg == L"--es") es = true;
            else if (arg == L"--en") es = false;
            else if (arg == L"--report" && i + 1 < argc) {
                if (!report.open(args.get()[++i])) return 2;
            } else return 2;
        }
        if (use_fixture) return fixture(instance);
        report.sample("start", start, 0);
        int result{};
        unsigned publications{};
        {
            Explorer app(report, start, fallback, es);
            result = app.run(instance);
            publications = app.publications();
        }
        report.sample("exit", start, publications);
        return result;
    } catch (...) {
        return 1;
    }
}
