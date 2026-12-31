#include "application_grid.hpp"

#include <array>
#include <algorithm>

namespace gwin::ui {
namespace {
// Informational topics from the public Windows Settings reference. Stable local
// keys, presentation strings and aliases only. No URI or action is registered.
struct Topic { std::wstring_view key, english, spanish, matching; };
constexpr std::array topics{
    Topic{L"display", L"Display", L"Pantalla", L"display screen monitor pantalla resolucion"},
    Topic{L"sound", L"Sound", L"Sonido", L"sound audio volume sonido volumen"},
    Topic{L"bluetooth", L"Bluetooth and devices", L"Bluetooth y dispositivos", L"bluetooth devices dispositivos"},
    Topic{L"notifications", L"Notifications", L"Notificaciones", L"notifications notificaciones"},
    Topic{L"language", L"Language and region", L"Idioma y región", L"language region idioma teclado keyboard"},
    Topic{L"accessibility", L"Accessibility", L"Accesibilidad", L"accessibility narrator contrast accesibilidad narrador contraste"},
    Topic{L"storage", L"Storage", L"Almacenamiento", L"storage disk almacenamiento disco"},
    Topic{L"network", L"Network and internet", L"Red e Internet", L"network internet wifi red"}
};
}

bool ApplicationGrid::create_search_groups() {
    apps_group_ = control(L"STATIC", SS_NOPREFIX, 342);
    file_group_ = control(L"STATIC", SS_NOPREFIX, 343);
    files_ = control(L"LISTBOX", WS_TABSTOP | WS_VSCROLL | LBS_NOINTEGRALHEIGHT, 344, WS_EX_CLIENTEDGE);
    settings_group_ = control(L"STATIC", SS_NOPREFIX, 345);
    settings_ = control(L"LISTBOX", WS_TABSTOP | WS_VSCROLL | LBS_NOINTEGRALHEIGHT, 346, WS_EX_CLIENTEDGE);
    return apps_group_ && file_group_ && files_ && settings_group_ && settings_;
}

void ApplicationGrid::layout_search_groups(int width, int height) {
    if (!settings_) return;
    const auto px = [&](int dip) { return MulDiv(dip, dpi_, 96); };
    const auto x = width * 3 / 5 + px(4);
    const auto w = std::max(1, width - x - px(12));
    const auto h = std::max(px(30), (height - px(212)) / 2);
    MoveWindow(apps_group_, px(12), px(61), x - px(24), px(22), TRUE);
    MoveWindow(file_group_, x, px(61), w, px(22), TRUE);
    MoveWindow(files_, x, px(87), w, h, TRUE);
    MoveWindow(settings_group_, x, px(91) + h, w, px(22), TRUE);
    MoveWindow(settings_, x, px(116) + h, w, h, TRUE);
    for (auto child : {apps_group_, file_group_, files_, settings_group_, settings_})
        ShowWindow(child, overview_search_ ? SW_SHOWNA : SW_HIDE);
    for (auto child : {view_label_, view_, organize_}) if (overview_search_) ShowWindow(child, SW_HIDE);
}

void ApplicationGrid::update_search_groups(std::wstring_view query) {
    if (query == index_query_) return;
    withdraw_index();
    index_query_ = query;
    index_pending_ = !search::filename_tokens(query).empty();
    index_due_ = std::chrono::steady_clock::now() + std::chrono::milliseconds(150);
    if (index_pending_ && !SetTimer(window_, index_timer, 150, nullptr)) {
        index_due_ = {};
        submit_index();
    }
    render_search_groups();
}

void ApplicationGrid::withdraw_index() {
    if (window_) KillTimer(window_, index_timer);
    if (index_pending_) ++index_withdrawn_;
    index_generation_.advance();
    indexed_.cancel();
    index_query_.clear();
    index_result_.reset();
    index_pending_ = index_sent_ = false;
}

void ApplicationGrid::submit_index() {
    KillTimer(window_, index_timer);
    if (!overview_search_ || !index_pending_ || index_sent_) return;
    const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(
        index_due_ - std::chrono::steady_clock::now()).count();
    if (remaining > 0 && SetTimer(window_, index_timer, static_cast<UINT>(remaining), nullptr)) return;
    index_sent_ = true;
    if (indexed_.request(index_generation_.current(), index_query_)) ++index_submitted_;
    else {
        index_pending_ = false;
        index_result_ = windows::IndexedSearch::Result{index_generation_.current()};
        render_search_groups();
    }
}

void ApplicationGrid::index_update() {
    auto result = indexed_.take();
    if (!result || !window() || !overview_search_ || search_posted_ ||
        !index_generation_.accepts(result->generation)) return;
    ++index_received_;
    index_pending_ = false;
    index_first_us_ = result->first_us;
    index_complete_us_ = result->complete_us;
    index_result_ = std::move(*result);
    render_search_groups();
}

void ApplicationGrid::render_search_groups() {
    if (!window() || !settings_ || !overview_search_) return;
    auto label = [&](const wchar_t* es, const wchar_t* en) { return spanish_ ? es : en; };
    SetWindowTextW(apps_group_, label(L"Aplicaciones", L"Applications"));
    SetWindowTextW(file_group_, label(L"Archivos indexados", L"Indexed files"));
    SetWindowTextW(settings_group_, label(L"Temas de configuración", L"Settings topics"));
    auto add = [](HWND list, const wchar_t* text) { SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text)); };
    SendMessageW(files_, LB_RESETCONTENT, 0, 0);
    if (index_pending_) add(files_, label(L"Buscando en el índice…", L"Searching the index…"));
    else if (!index_result_) add(files_, label(L"Escribe al menos dos letras", L"Type at least two letters"));
    else {
        using Status = windows::IndexedSearch::Status;
        if (index_result_->status == Status::unavailable) add(files_, label(L"Índice no disponible", L"Index unavailable"));
        else if (index_result_->status == Status::denied) add(files_, label(L"Acceso al índice denegado", L"Index access denied"));
        else if (index_result_->files.empty()) add(files_, label(L"Sin archivos indexados", L"No indexed files"));
        else for (const auto& file : index_result_->files) add(files_, file.label.c_str());
    }
    SendMessageW(settings_, LB_RESETCONTENT, 0, 0);
    const auto terms = search::filename_tokens(index_query_);
    for (const auto& topic : topics)
        if (!terms.empty() && std::ranges::all_of(terms, [&](const auto& term) {
            return topic.matching.find(term) != std::wstring_view::npos;
        })) add(settings_, (spanish_ ? topic.spanish : topic.english).data());
    if (SendMessageW(settings_, LB_GETCOUNT, 0, 0) == 0)
        add(settings_, label(L"Sin temas coincidentes", L"No matching topics"));
}

std::wstring ApplicationGrid::search_diagnostics() const {
    if (!index_submitted_ && !index_received_ && !index_withdrawn_) return {};
    return L"index_submitted=" + std::to_wstring(index_submitted_) + L" index_received=" + std::to_wstring(index_received_) +
        L" index_withdrawn=" + std::to_wstring(index_withdrawn_) + L" index_first_row_us=" + std::to_wstring(index_first_us_) +
        L" index_complete_us=" + std::to_wstring(index_complete_us_) + L"\r\n";
}
} // namespace gwin::ui
