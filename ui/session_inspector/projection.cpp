#include "projection.hpp"
#include <sstream>

namespace gwin::ui {
namespace {
const wchar_t* word(bool es, const wchar_t* en, const wchar_t* spanish) { return es ? spanish : en; }
const wchar_t* freshness(Freshness value, bool es) {
    constexpr const wchar_t* en[]{L"Unknown", L"Current", L"Stale", L"Degraded", L"Withheld"};
    constexpr const wchar_t* sp[]{L"Desconocido", L"Vigente", L"Obsoleto", L"Degradado", L"Retirado"};
    return (es ? sp : en)[static_cast<size_t>(value)];
}
const wchar_t* session(Session value, bool es) {
    constexpr const wchar_t* en[]{L"Starting", L"Active", L"Degraded", L"Locked or unavailable",
        L"Suspended", L"Revalidating", L"Safe mode", L"Stopping"};
    constexpr const wchar_t* sp[]{L"Iniciando", L"Activa", L"Degradada", L"Bloqueada o no disponible",
        L"Suspendida", L"Revalidando", L"Modo seguro", L"Cerrando"};
    return (es ? sp : en)[static_cast<size_t>(value)];
}
const wchar_t* capability(Capability value, bool es) {
    constexpr const wchar_t* en[]{L"Available", L"Degraded", L"Unknown", L"Unavailable", L"Restricted",
        L"Unsupported", L"Owner blocked", L"Safety blocked"};
    constexpr const wchar_t* sp[]{L"Disponible", L"Degradada", L"Desconocida", L"No disponible", L"Restringida",
        L"No compatible", L"Bloqueada por el propietario", L"Bloqueada por seguridad"};
    return (es ? sp : en)[static_cast<size_t>(value)];
}
const wchar_t* yes(std::optional<bool> value, bool es) {
    return value ? (*value ? word(es, L"Yes", L"Sí") : L"No") : L"?";
}
void rectangle(std::wostream& out, const Rect& r) {
    out << L"(" << r.left << L", " << r.top << L")–(" << r.right << L", " << r.bottom << L")";
}
template<class T>
std::wstring number(std::optional<T> value) { return value ? std::to_wstring(*value) : L"?"; }
}

std::wstring summary(const Snapshot& s, bool es) {
    return std::wstring(session(s.session, es)) + L"  ·  " +
        word(es, L"Inventory", L"Inventario") + L" " + freshness(s.freshness, es) + L"  ·  " +
        word(es, L"Revision", L"Revisión") + L" " + std::to_wstring(s.revision);
}

std::wstring project(const Snapshot& s, View view, bool es) {
    std::wostringstream out;
    auto t = [es](const wchar_t* en, const wchar_t* sp) { return word(es, en, sp); };
    auto line = [&](const wchar_t* en, const wchar_t* sp, const auto& value) {
        out << t(en, sp) << L"  " << value << L"\r\n";
    };
    switch (view) {
    case View::windows: {
        line(L"Windows", L"Ventanas", s.windows.size());
        line(L"Desktop membership", L"Pertenencia a escritorios", freshness(s.workspace_freshness, es));
        for (const auto& w : s.windows) {
            const wchar_t* show_en[]{L"Unknown", L"Normal", L"Minimized", L"Maximized"};
            const wchar_t* show_es[]{L"Desconocido", L"Normal", L"Minimizada", L"Maximizada"};
            const wchar_t* access_en[]{L"Observed", L"Restricted", L"Unknown", L"Unstable"};
            const wchar_t* access_es[]{L"Observada", L"Restringida", L"Desconocida", L"Inestable"};
            const wchar_t* eligible_en[]{L"Candidate", L"Hidden", L"Cloaked", L"Auxiliary", L"Owned", L"Own", L"Uncertain"};
            const wchar_t* eligible_es[]{L"Candidata", L"Oculta", L"Enmascarada", L"Auxiliar", L"Con propietaria", L"Propia", L"Incierta"};
            const wchar_t* membership_en[]{L"Unknown", L"Current desktop", L"Other desktop", L"Denied", L"Inconsistent"};
            const wchar_t* membership_es[]{L"Desconocida", L"Escritorio actual", L"Otro escritorio", L"Denegada", L"Inconsistente"};
            out << L"\r\n" << (w.fixture ? t(L"GWinNOME test window", L"Ventana de prueba GWinNOME") :
                t(L"Window", L"Ventana"));
            if (w.token.instance) out << L" #" << w.token.instance;
            else out << t(L" · No verified identity", L" · Sin identidad verificada");
            out << L"  ·  "
                << freshness(w.freshness, es) << L"  ·  "
                << (es ? access_es : access_en)[static_cast<size_t>(w.access)] << L"\r\n";
            if (w.access != Access::known) continue;
            out << (es ? show_es : show_en)[static_cast<size_t>(w.show)] << L"  ·  "
                << (es ? eligible_es : eligible_en)[static_cast<size_t>(w.eligibility)] << L"\r\n";
            out << t(L"Visible", L"Visible") << L" " << yes(w.visible, es) << L"  ·  "
                << t(L"Cloaked", L"Enmascarada") << L" " << yes(w.cloaked, es) << L"  ·  "
                << t(L"Focus", L"Foco") << L" " << yes(w.focused, es) << L"\r\n";
            out << t(L"Owner", L"Propietaria") << L" "
                << (w.has_owner ? number(w.owner) : w.owner_known ? t(L"None", L"Ninguna") : L"?")
                << L"  ·  " << t(L"Dialog class", L"Clase de diálogo") << L" " << yes(w.dialog_role, es)
                << L"  ·  " << t(L"Owner disabled", L"Propietaria deshabilitada") << L" "
                << yes(w.owner_disabled, es) << L"\r\n";
            out << L"Monitor " << number(w.monitor) << L"  ·  DPI " << number(w.dpi);
            if (w.bounds) { out << L"  ·  "; rectangle(out, *w.bounds); }
            out << L"\r\n" << (es ? membership_es : membership_en)[static_cast<size_t>(w.membership)]
                << L"  ·  " << t(L"GUID group", L"Grupo por GUID") << L" " << number(w.workspace) << L"\r\n";
        }
        break;
    }
    case View::monitors:
        line(L"Monitors", L"Monitores", s.displays.size());
        line(L"Topology generation", L"Generación de topología", s.topology);
        line(L"Status", L"Estado", freshness(s.monitor_freshness, es));
        for (const auto& m : s.displays) {
            out << L"\r\nMonitor #" << m.identity << L"  ·  DPI " << number(m.dpi)
                << (m.primary ? t(L"  ·  Primary", L"  ·  Principal") : L"") << L"\r\n";
            out << t(L"Bounds", L"Rectángulo") << L"  "; rectangle(out, m.bounds);
            out << L"\r\n" << t(L"Work area", L"Área útil") << L"  "; rectangle(out, m.work);
            out << L"\r\n";
        }
        break;
    case View::capabilities:
        line(L"Window inventory and state", L"Inventario y estado de ventanas", capability(s.observation, es));
        line(L"Monitors and DPI", L"Monitores y DPI", capability(s.monitors, es));
        line(L"Window events", L"Eventos de ventanas", capability(s.events, es));
        line(L"Session and power notifications", L"Notificaciones de sesión y energía", capability(s.session_watch, es));
        line(L"Public desktop membership", L"Pertenencia pública a escritorios", capability(s.workspaces, es));
        line(L"Local navigation, refresh, language and exit", L"Navegación local, actualización, idioma y salida",
             capability(Capability::available, es));
        line(L"External window actions (D22, D44)", L"Acciones sobre ventanas externas (D22, D44)",
             capability(Capability::safety_blocked, es));
        line(L"Desktop changes, capture and global integrations", L"Cambios de escritorios, captura e integraciones globales",
             capability(Capability::owner_blocked, es));
        line(L"Private APIs, elevation and startup integration", L"API privadas, elevación e integración de inicio",
             capability(Capability::owner_blocked, es));
        break;
    case View::diagnostics: {
        constexpr const wchar_t* provider_en[]{L"Unknown", L"Pending", L"Ready", L"Partial", L"Unavailable",
            L"Quarantined (logical deadline)", L"Disabled"};
        constexpr const wchar_t* provider_es[]{L"Desconocido", L"Pendiente", L"Listo", L"Parcial", L"No disponible",
            L"En cuarentena (plazo lógico)", L"Deshabilitado"};
        out << summary(s, es) << L"\r\n";
        line(L"Session epoch", L"Generación de sesión", s.epoch);
        line(L"Identity generation", L"Generación de identidad", s.identity_generation);
        line(L"Topology generation", L"Generación de topología", s.topology);
        line(L"Provider generation", L"Generación del proveedor", s.provider_generation);
        line(L"Inventory revision", L"Revisión del inventario", s.inventory);
        line(L"Last update (monotonic ms)", L"Última actualización (ms monotónicos)",
             std::chrono::duration_cast<std::chrono::milliseconds>(s.updated.time_since_epoch()).count());
        line(L"Awaiting authoritative read", L"Lectura autoritativa pendiente", yes(s.awaiting_resync, es));
        line(L"Events received", L"Eventos recibidos", s.counters.received);
        line(L"Grouped", L"Agrupados", s.counters.grouped);
        line(L"Lost", L"Perdidos", s.counters.lost);
        line(L"Overflows", L"Desbordamientos", s.counters.overflows);
        line(L"Authoritative reads", L"Lecturas autoritativas", s.counters.full);
        line(L"Incremental reads", L"Lecturas incrementales", s.counters.incremental);
        line(L"Recovery reads", L"Resincronizaciones", s.counters.resyncs);
        line(L"Abandoned reads", L"Lecturas abandonadas", s.counters.abandoned);
        line(L"Cancelled jobs", L"Trabajos cancelados", s.counters.cancelled);
        line(L"Discarded results", L"Resultados descartados", s.counters.discarded);
        const auto counts = [&](const auto& values, const auto& names) {
            static_assert(std::tuple_size_v<std::remove_cvref_t<decltype(values)>> ==
                          std::tuple_size_v<std::remove_cvref_t<decltype(names)>>);
            for (size_t i = 0; i < values.size(); ++i)
                out << names[i] << L"  " << values[i] << L"\r\n";
        };
        out << t(L"Event categories", L"Categorías de eventos") << L"\r\n";
        counts(s.counters.admissions, std::array{L"create", L"destroy", L"show", L"hide", L"location",
            L"cloak", L"uncloak", L"foreground", L"minimize", L"restore", L"moveStart", L"moveEnd",
            L"parent", L"state", L"desktop", L"reorder", L"app activation"});
        out << t(L"Primary full-read reasons", L"Motivos principales de lectura completa") << L"\r\n";
        counts(s.counters.full_reasons, std::array{L"requested", L"recovery", L"stale",
            L"lifecycle", L"focus change", L"placement", L"desktop switch", L"unknown key", L"group limit"});
        out << t(L"Identity changes", L"Cambios de identidad") << L"\r\n";
        counts(s.counters.identities, std::array{L"new observed key", L"renewed or first verified",
            L"changed fingerprint", L"identity revoked", L"global barrier"});
        out << t(L"Access observations", L"Observaciones de acceso") << L"\r\n";
        counts(s.counters.access_reads, std::array{L"known", L"restricted", L"unknown", L"unstable"});
        line(L"Workspace STA", L"STA de escritorios", (es ? provider_es : provider_en)[static_cast<size_t>(s.provider)]);
        line(L"Pending request", L"Solicitud pendiente", s.request);
        line(L"Reconciliation (µs)", L"Reconciliación (µs)", s.reconcile_time.count());
        line(L"Workspace job (µs)", L"Consulta de escritorios (µs)", s.provider_time.count());
        line(L"Native error", L"Error nativo", s.native_error);
        line(L"Subscription error", L"Error de suscripción", s.subscription_error);
        out << L"HRESULT  0x" << std::hex << static_cast<std::uint32_t>(s.provider_error) << L"\r\n";
        break;
    }
    }
    return out.str();
}

} // namespace gwin::ui
