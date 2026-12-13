#pragma once
#include "snapshot.hpp"
#include <sstream>

namespace observation {
struct Trace {
    std::ofstream events, publications, states, checks;
    bool enabled{}, summary{};
    std::ofstream metrics, spans;
    static void flush(std::ofstream& file) {
        Span elapsed{Stage::flush};
        file.flush();
    }
    void timeline(Id version) {
        if (!spans.is_open()) return;
        for (unsigned i=0; i<std::size(names); ++i) {
            auto& value = costs[i];
            if (value.first) spans << version << ',' << names[i] << ',' << value.first << ','
                                  << value.last << ',' << value.calls << ',' << value.ticks << '\n';
            value.first = 0;
        }
    }
    void finish() {
        if (!enabled) return;
        for (unsigned i=0; i<std::size(names); ++i) {
            const auto& c = costs[i];
            metrics << names[i] << ',' << c.calls << ',' << c.ticks << ',' << c.maximum << ',';
            for (const auto n : c.histogram) metrics << n << ' ';
            metrics << '\n';
        }
        for (auto file : {&events,&states,&checks,&publications,&metrics,&spans})
            if (file->is_open()) file->close();
    }
    void start(const std::filesystem::path& path, bool audit) {
        if (path.empty()) return;
        enabled = true;
        lab::open(metrics,path.wstring()+L".cost.csv","stage,calls,ticks,max,histogram");
        if (timer) lab::open(spans,path.wstring()+L".spans.csv","version,stage,first,last,calls,ticks");
        lab::open(publications,path,
            "qpc,hz,version,session,rows,unknown,denied,received,peak,merged,lost,overflow,resync,failed,before,after,degraded,error,hooks,wts,ownForeground,reason,full,incremental,escalations,processedLoss,route,lossBatch,inspected,membership");
        if (audit) lab::open(checks,path.wstring()+L".audit.csv",
            "qpc,version,complete,rows,missing,extra,different,unknown,synthetic,syntheticDiff,syntheticUnknown,probe,duplicateKeys,duplicateTokens,duplicateTags,identityDiff,identityUnknown,visibilityDiff,boundsDiff,cloakDiff,ownerDiff,showDiff,styleDiff,focusDiff");
        if (summary) return;
        lab::open(events,path.wstring()+L".events.csv","sequence,kind,tag,count,t1,last,t2,t3,version,valid,lastSequence");
        lab::open(states,path.wstring()+L".states.csv",
            "version,tag,instance,generation,visible,show,cloak,foreground,ownerTag,reason,left,top,right,bottom,evidence");
    }
    void record(const Model& m, const char* reason, unsigned hooks, bool wts) {
        if (!enabled) return;
        Span elapsed{Stage::record};
        const auto& r = m.registry;
        const auto& q = m.queue;
        const bool stop = std::string_view(reason) == "stop";
        publications << (stop ? lab::qpc() : m.t3) << ',' << lab::frequency() << ',' << r.version << ','
            << r.session << ',' << r.rows.size() << ',' << r.unknown << ',' << r.denied << ','
            << q.received << ',' << q.peak << ',' << q.merged << ',' << q.lost << ',' << q.overflows
            << ',' << m.resyncs << ',' << m.failures << ',';
        if (m.before) publications << *m.before;
        publications << ',';
        if (m.after) publications << *m.after;
        publications << ',' << r.degraded << ',' << m.lastError << ',' << hooks << ',' << wts << ',';
        if (auto it = r.rows.find(r.foreground.value_or(0)); it != r.rows.end())
            publications << it->second.facts.own;
        publications << ',' << reason << ',' << m.full << ',' << m.deltas << ',' << m.escalations
                     << ',' << m.processedLoss << ',' << (m.incremental ? "local" : m.escalated ? "fallback" : "full")
                     << ',' << m.overflowBatch << ',' << cost(Stage::inspect).calls << ','
                     << cost(Stage::membership).calls << '\n';
        flush(publications);
        if (summary || stop) return;
        for (const auto& e : m.batch) {
            auto it = r.rows.find(e.key);
            events << e.sequence << ',' << int(e.kind) << ','
                   << (it == r.rows.end() ? 0 : it->second.facts.synthetic) << ',' << e.count << ','
                   << e.first << ',' << e.last << ',' << (e.joined ? e.joined : m.t2) << ',' << m.t3 << ',' << r.version << ','
                   << !r.degraded << ',' << e.lastSequence << '\n';
        }
        for (const auto& [id,row] : r.rows) {
            const auto& f = row.facts;
            if (!f.synthetic) continue;
            states << r.version << ',' << f.synthetic << ',' << row.token.instance << ',' << row.token.generation << ',';
            if (f.visible) states << *f.visible;
            states << ',';
            if (f.show) states << int(*f.show);
            states << ',';
            if (f.cloak) states << *f.cloak;
            states << ',';
            if (r.foreground) states << (*r.foreground == id);
            states << ',';
            if (f.owner) {
                if (!*f.owner) states << 0;
                else if (auto it = r.rows.find(*f.owner); it != r.rows.end()) states << it->second.facts.synthetic;
            }
            states << ',' << int(f.eligibility()) << ',';
            if (auto b = f.bounds) states << b->left << ',' << b->top << ',' << b->right << ',' << b->bottom;
            else states << ",,,";
            states << ',' << int(row.evidence) << '\n';
        }
        flush(states);
        flush(events);
    }
    void audit(const Audit& a) {
        if (!checks.is_open()) return;
        Span elapsed{Stage::record};
        checks << lab::qpc() << ',' << a.registry.version << ',' << a.complete << ',';
        if (a.complete)
            checks << a.total << ',' << a.missing << ',' << a.extra
                   << ',' << a.different << ',' << a.unknown << ',' << a.synthetic << ','
                   << a.syntheticDiff << ',' << a.syntheticUnknown;
        else checks << ",,,,,,,";
        checks << ',';
        if (a.complete && a.probe) checks << int(a.match);
        if (a.complete) checks << ',' << a.duplicateKeys << ',' << a.duplicateTokens << ','
                               << a.duplicateTags << ',' << a.identityDiff << ',' << a.identityUnknown
                               << ',' << a.visibilityDiff << ',' << a.boundsDiff << ',' << a.cloakDiff
                               << ',' << a.ownerDiff << ',' << a.showDiff << ',' << a.styleDiff << ',' << a.focusDiff;
        else checks << ",,,,,,,,,,,,";
        checks << '\n';
        flush(checks);
    }
};

inline void render(HWND edit, bool es, const Model& m, bool wts, const std::wstring& audit) {
    Span elapsed{Stage::render};
    auto tr = [es](auto en,auto spanish) { return es ? spanish : en; };
    const auto& r = m.registry;
    const auto& q = m.queue;
    std::wostringstream out;
    out << (r.degraded || !wts ? tr(L"Degraded",L"Degradado") : tr(L"Active",L"Activo"))
        << L" v" << r.version << tr(L" session ",L" sesión ") << r.session
        << tr(L" rows ",L" filas ") << r.rows.size() << tr(L" incomplete ",L" incompletas ")
        << r.unknown << tr(L" denied ",L" denegadas ") << r.denied
        << tr(L" foreground ",L" primer plano ");
    if (auto it = r.rows.find(r.foreground.value_or(0)); it != r.rows.end()) {
        if (it->second.facts.own) out << tr(L"observer ",L"observador ");
        out << it->second.token.instance;
    } else out << L"?";
    out << tr(L"\r\nEvents ",L"\r\nEventos ") << q.received << tr(L" peak ",L" máximo ") << q.peak
        << tr(L" merged ",L" agrupados ") << q.merged << tr(L" lost ",L" pérdidas ") << q.lost
        << tr(L" overflow ",L" desbordamientos ") << q.overflows
        << tr(L" resync ",L" resincronizaciones ") << m.resyncs
        << tr(L"\r\nChanges before/after ",L"\r\nCambios antes/después ");
    if (m.before && m.after) out << *m.before << L"/" << *m.after;
    else out << L"?";
    out << tr(L" Audit ",L" Auditoría ") << audit
        << tr(L"\r\nID/gen  fixture  visible  state  cloak  owner  eligibility  rectangle",
              L"\r\nID/gen  fuente  visible  estado  cloak  propietario  elegibilidad  rectángulo");
    constexpr const wchar_t* reasons[][2] = {{L"candidate",L"candidata"},{L"own",L"propia"},
        {L"child",L"hija"},{L"hidden",L"oculta"},{L"cloaked",L"cloaked"},{L"tool",L"herramienta"},
        {L"owned",L"con propietario"},{L"no activate",L"sin activación"},{L"?",L"?"}};
    for (const auto& [id,row] : r.rows) {
        const auto& f = row.facts;
        out << L"\r\n" << (r.foreground == id ? L"* " : L"  ");
        if (row.token.instance) out << row.token.instance << L"/" << row.token.generation;
        else out << (f.access == Access::denied ? tr(L"denied",L"denegada") : L"?");
        out << L"  #" << f.synthetic << L"  " << (f.visible ? (*f.visible ? tr(L"yes",L"sí") : L"no") : L"?")
            << L"  " << (!f.show ? L"?" : f.show == Show::normal ? L"normal" :
                f.show == Show::minimized ? L"min" : L"max") << L"  ";
        if (f.cloak) out << *f.cloak; else out << L"?";
        out << L"  ";
        if (f.owner == 0) out << L"-";
        else if (auto it=r.rows.find(f.owner.value_or(0)); it!=r.rows.end()) out << it->second.token.instance;
        else out << L"?";
        out << L"  " << reasons[static_cast<int>(f.eligibility())][es] << L"  ";
        if (auto b = f.bounds) out << b->left << L"," << b->top << L"," << b->right << L"," << b->bottom;
        else out << L"?";
    }
    const auto line = SendMessageW(edit,EM_GETFIRSTVISIBLELINE,0,0);
    SetWindowTextW(edit,out.str().c_str());
    SendMessageW(edit,EM_LINESCROLL,0,line);
}
}
