#include "interaction_diagnostics.hpp"
#include <cwchar>

namespace gwin::ui {
namespace {
using interaction::Reason;
using interaction::Power;

const wchar_t* power_name(Power value, bool es) {
    if (value == Power::on) return es ? L"encendida" : L"on";
    if (value == Power::blocked) return es ? L"bloqueada" : L"blocked";
    return es ? L"desconocida" : L"unknown";
}

std::wstring sample(const InteractionDiagnostics::Sample& s) {
    return L" gate=" + std::to_wstring(s.gate) + L" epoch=" + std::to_wstring(s.epoch) +
        L" identity=" + std::to_wstring(s.identity) + L" opening=" + std::to_wstring(s.opening) +
        L" topology=" + std::to_wstring(s.topology) + L" inventory=" + std::to_wstring(s.inventory) +
        L" provider=" + std::to_wstring(s.provider) + L" pending=" + std::to_wstring(s.pending) +
        L" hosts=" + std::to_wstring(s.hosts) + L" dwm_active=" + std::to_wstring(s.dwm_active) +
        L" dwm_uncertain=" + std::to_wstring(s.dwm_uncertain) + L" intent=" + std::to_wstring(s.intent) +
        L" workspace_request=" + std::to_wstring(s.workspace_request);
}

std::wstring time_fields(Tick time, FILETIME stamp) {
    SYSTEMTIME utc{};
    wchar_t date[32]{};
    if (FileTimeToSystemTime(&stamp, &utc))
        swprintf_s(date, L"%04u-%02u-%02uT%02u:%02u:%02u.%03uZ", unsigned(utc.wYear), unsigned(utc.wMonth),
            unsigned(utc.wDay), unsigned(utc.wHour), unsigned(utc.wMinute), unsigned(utc.wSecond),
            unsigned(utc.wMilliseconds));
    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count();
    return L" steady_ns=" + std::to_wstring(ns) + L" UTC=" + date;
}

const wchar_t* origin_name(InteractionDiagnostics::Origin value) {
    using enum InteractionDiagnostics::Origin;
    switch (value) {
    case evaluation: return L"evaluation";
    case replacement: return L"replacement";
    case selection: return L"selection";
    case surface_close: return L"surface_close";
    case native_event: return L"native_event";
    case native_readback: return L"native_readback";
    case snapshot: return L"snapshot";
    case expiry_timer: return L"expiry_timer";
    case early_timer: return L"early_timer";
    case timer_setup: return L"timer_setup";
    case session_barrier: return L"session_barrier";
    case power_barrier: return L"power_barrier";
    case power_resume: return L"power_resume";
    case topology: return L"topology";
    case safe_mode: return L"safe_mode";
    case shutdown: return L"shutdown";
    }
    return L"unknown";
}

const wchar_t* action_name(InteractionDiagnostics::Action value) {
    using enum InteractionDiagnostics::Action;
    switch (value) {
    case created: return L"created";
    case rejected: return L"rejected";
    case revoked: return L"revoked";
    case invalidated: return L"invalidated";
    case evaluated: return L"evaluated";
    }
    return L"unknown";
}
}

const wchar_t* interaction_reason(Reason reason, bool es) {
    switch (reason) {
    case Reason::ready: return es ? L"elegible" : L"eligible";
    case Reason::no_selection: return es ? L"sin selección" : L"no selection";
    case Reason::unknown_identity: return es ? L"identidad desconocida" : L"unknown identity";
    case Reason::stale_identity: return es ? L"identidad obsoleta" : L"stale identity";
    case Reason::replaced: return es ? L"ventana destruida o reemplazada" : L"window destroyed or replaced";
    case Reason::session: return es ? L"sesión incompatible" : L"incompatible session";
    case Reason::topology: return es ? L"topología inválida" : L"invalid topology";
    case Reason::inventory: return es ? L"inventario o continuidad no vigentes" : L"inventory or continuity not current";
    case Reason::power: return es ? L"barrera de energía" : L"power barrier";
    case Reason::minimized: return es ? L"minimizada, requiere restauración" : L"minimized, requires restoration";
    case Reason::restricted: return es ? L"ventana restringida" : L"restricted window";
    case Reason::protected_window: return es ? L"ventana protegida" : L"protected window";
    case Reason::protection_unknown: return es ? L"protección sin confirmar" : L"unconfirmed protection";
    case Reason::modality: return es ? L"modalidad incompatible" : L"incompatible modality";
    case Reason::desktop_unknown: return es ? L"pertenencia de escritorio incierta" : L"desktop membership uncertain";
    case Reason::other_desktop: return es ? L"otro escritorio virtual" : L"other virtual desktop";
    case Reason::unavailable: return es ? L"ventana no disponible" : L"window unavailable";
    case Reason::context_changed: return es ? L"contexto revocado" : L"context revoked";
    case Reason::expired: return es ? L"intención vencida" : L"intent expired";
    case Reason::pilot_disabled: return es ? L"piloto desactivado" : L"pilot disabled";
    case Reason::pilot_scope: return es ? L"fuera del ámbito del piloto" : L"outside pilot scope";
    case Reason::fixture_origin: return es ? L"procedencia sin acreditar" : L"fixture origin unverified";
    case Reason::foreground: return es ? L"primer plano incompatible" : L"incompatible foreground";
    case Reason::consumed: return es ? L"intención consumida" : L"intent consumed";
    }
    return L"?";
}

std::wstring InteractionDiagnostics::assessment(bool es) const {
    if (!last) return {};
    const auto reason = last->validity == Reason::ready ? last->candidate : last->validity;
    const auto pending = gate.pending().has_value();
    std::wstring result = es ? (pending ? L"Intención pendiente" : L"Sin intención pendiente") :
        (pending ? L"Intent pending" : L"No pending intent");
    return result + (es ? L" · Autoridad bloqueada · " : L" · Authority blocked · ") + interaction_reason(reason, es);
}

void InteractionDiagnostics::record(CausalEvent event) {
    GetSystemTimePreciseAsFileTime(&event.utc);
    event.evaluations = evaluations;
    (*history)[causal_written++ % history->size()] = event;
}

std::wstring InteractionDiagnostics::report(bool es) const {
    std::wstring result = es ? L"\r\nEvaluación experimental de activación\r\nAutoridad bloqueada · Ejecución ninguna\r\n" :
        L"\r\nExperimental activation assessment\r\nAuthority blocked · Execution none\r\n";
    result += (es ? L"Energía de sesión " : L"Session power ") + std::wstring(power_name(power, es)) +
        L"\r\nevaluations=" + std::to_wstring(evaluations) + L" pending=" +
        std::to_wstring(gate.pending().has_value()) + L" revoked=" + std::to_wstring(revoked) + L" simulated=0\r\n";
    if (last) {
        result += std::wstring(es ? L"Candidato " : L"Candidate ") + interaction_reason(last->candidate, es) +
            (es ? L" · Intención " : L" · Intent ") +
            (last->validity == Reason::ready ? (es ? L"válida" : L"valid") : interaction_reason(last->validity, es)) +
            (es ? L" · Pertenencia " : L" · Membership ") + interaction_reason(desktop, es) + L"\r\n";
        result += L"build_ns=" + std::to_wstring(build_ns) + L" evaluate_ns=" + std::to_wstring(eval_ns) +
            L" revalidate_ns=" + std::to_wstring(native_ns) + L"\r\n";
    }
    const auto count = std::min(written, trace->size());
    for (size_t i = written - count; i < written; ++i) {
        const auto& t = (*trace)[i % trace->size()];
        result += L"signal=" + std::to_wstring(t.message) + L"/" + std::to_wstring(t.signal) +
            L" display=" + (t.display ? std::to_wstring(*t.display) : L"-") +
            time_fields(t.received, t.utc) +
            L" power=" + power_name(t.power, false) + L" authority=blocked evaluations=" +
            std::to_wstring(t.evaluations) + L" revoked=" + std::to_wstring(t.revoked) +
            L" simulated=" + std::to_wstring(t.simulated) + L" logical_ns=" + std::to_wstring(t.logical_ns) +
            L" receipt_to_revoke_ns=" + std::to_wstring(t.receipt_to_revoke_ns) + L" transition_ns=" + std::to_wstring(t.transition_ns) + L" trace_ns=" + std::to_wstring(t.trace_ns) +
            L" causal_first=" + std::to_wstring(t.causal_first) + L" causal_last=" + std::to_wstring(t.causal_last) +
            L"\r\n  before" + sample(t.before) + L"\r\n  after" + sample(t.after) + L"\r\n";
    }
    const auto retained = std::min(causal_written, history->size());
    const auto overwritten = causal_written - retained;
    result += L"causal_version=1 retained=" + std::to_wstring(retained) +
        L" overwritten=" + std::to_wstring(overwritten) + L"\r\n";
    for (size_t i = overwritten; i < causal_written; ++i) {
        const auto& event = (*history)[i % history->size()];
        result += L"causal_seq=" + std::to_wstring(i + 1) + L" origin=" + origin_name(event.origin) +
            L" action=" + action_name(event.action) + L" detail=" + std::to_wstring(event.detail) +
            L" reason=\"" + interaction_reason(event.reason, false) + L"\"" + time_fields(event.time, event.utc) +
            L" authority=blocked evaluations=" + std::to_wstring(event.evaluations) +
            L"\r\n  causal_before" + sample(event.before) + L"\r\n  causal_after" + sample(event.after) + L"\r\n";
    }
    return result;
}

} // namespace gwin::ui
