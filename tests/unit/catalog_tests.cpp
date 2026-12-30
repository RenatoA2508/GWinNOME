#include "core/application_catalog.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace gwin::catalog;
#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

Entry row(std::wstring id, std::wstring name, std::wstring key, std::size_t slot,
          IdentityKind kind = IdentityKind::app_model) {
    return {{kind, std::move(id)}, std::move(name), std::move(key), slot};
}

void identities() {
    const auto snapshot = prepare(1, Coverage::complete, {
        row(L"one", L"Editor", L"editor", 0), row(L"two", L"Editor", L"editor", 1),
        row(L"one", L"Other alias", L"other alias", 2),
        row(L"one", L"Editor", L"editor", 3, IdentityKind::shell_item),
        row(L"", L"Unknown", L"unknown", 4), row(L"no-label", L"", L"", 5)
    });
    CHECK(snapshot->coverage == Coverage::partial && snapshot->entries.size() == 3);
    CHECK(snapshot->entries[0].source_slot == 0);
    CHECK(snapshot->entries[1].source_slot == 1);
    CHECK(snapshot->entries[2].source_slot == 3);
    std::vector<Entry> many;
    for (std::size_t i = 0; i <= entry_limit; ++i) many.push_back(row(std::to_wstring(i), L"App", L"app", i));
    const auto bounded = prepare(2, Coverage::complete, std::move(many));
    CHECK(bounded->entries.size() == entry_limit && bounded->coverage == Coverage::partial);
}

void generations() {
    Model model;
    const auto first = model.request();
    const auto second = model.request();
    const auto initial = prepare(first, Coverage::complete, {row(L"one", L"Old", L"old", 0)});
    CHECK(!model.publish(initial));
    const auto partial = prepare(second, Coverage::partial, {row(L"two", L"New", L"new", 0)});
    CHECK(model.publish(partial) && !model.pending());
    CHECK(!model.select(first, 0) && !model.select(second, 1) && model.select(second, 0));
    const auto third = model.request();
    CHECK(model.publish(prepare(third, Coverage::unavailable, {})));
    CHECK(model.snapshot() == partial && model.selection()->value == L"two");
    const auto fourth = model.request();
    CHECK(model.publish(prepare(fourth, Coverage::complete, {})));
    CHECK(model.snapshot()->entries.empty() && !model.selection());
    CHECK(initial->entries.front().name == L"Old");
    const auto fifth = model.request();
    model.close();
    CHECK(!model.snapshot() && !model.publish(prepare(fifth, Coverage::complete, {})));
    const auto sixth = model.request();
    CHECK(sixth > fifth);
    model.cancel();
    CHECK(!model.publish(prepare(sixth, Coverage::complete, {})));
}

void organization() {
    Model model;
    const auto load = model.request();
    CHECK(model.publish(prepare(load, Coverage::complete, {
        row(L"one", L"Álbum", L"album", 0), row(L"two", L"Álbum", L"album", 1),
        row(L"three", L"東京", L"東京", 2), row(L"four", L"Paint", L"paint", 3)
    })));
    CHECK((filter(*model.snapshot(), L"lbu", model.favorites()) == std::vector<std::size_t>{0, 1}));
    CHECK(filter(*model.snapshot(), L"京", {}).size() == 1 && filter(*model.snapshot(), L"?", {}).empty());
    CHECK(model.select(load, 1) && model.toggle_favorite());
    CHECK((filter(*model.snapshot(), L"", model.favorites()) == std::vector<std::size_t>{1, 0, 2, 3}));
    CHECK(model.select(load, 0) && !model.favorites().contains(*model.selection()));
    CHECK(model.select(load, 1));
    model.close();
    const auto reopen = model.request();
    CHECK(model.publish(prepare(reopen, Coverage::partial, {})));
    CHECK(model.favorites().size() == 1 && !model.selection());
    const auto refresh = model.request();
    CHECK(model.publish(prepare(refresh, Coverage::complete, {
        row(L"two", L"Álbum Nuevo", L"album nuevo", 0), row(L"five", L"Álbum", L"album", 1)
    })));
    CHECK((filter(*model.snapshot(), L"album", model.favorites()) == std::vector<std::size_t>{0, 1}));
    CHECK(model.select(refresh, 1) && model.toggle_favorite() && model.favorites().empty());
    CHECK(model.toggle_favorite());
    const auto removed = model.request();
    CHECK(model.publish(prepare(removed, Coverage::complete, {row(L"five", L"Álbum", L"album", 0)})));
    CHECK(!model.selection() && model.favorites().empty());
}
void ranking() {
    const auto snapshot = prepare(1, Coverage::complete, {
        row(L"Microsoft.WindowsCalculator_8wekyb3d8bbwe!App", L"Calculadora", L"calculadora", 1),
        row(L"exact", L"Calc", L"calc", 2), row(L"prefix", L"Calc Pro", L"calc pro", 3),
        row(L"token", L"Pro Calc", L"pro calc", 4), row(L"internal", L"Recalculate", L"recalculate", 5),
        row(L"Microsoft.VisualStudioCode", L"Visual Studio Code", L"visual studio code", 6),
        row(L"tasks", L"Administrador de tareas", L"administrador de tareas", 7),
        row(L"memory", L"Diagnóstico de memoria de Windows", L"diagnostico de memoria de windows", 8),
        row(L"spy", L"AutoHotkey — Window Spy", L"autohotkey — window spy", 9),
        row(L"Microsoft.WindowsCalculator_8wekyb3d8bbwe!App", L"Calculadora", L"calculadora", 10,
            IdentityKind::shell_item),
        row(L"twin", L"Visual Studio Code", L"visual studio code", 11),
        row(L"note", L"Bloc de notas", L"bloc de notas", 12),
        row(L"config", L"Configuración del sistema", L"configuracion del sistema", 13),
        row(L"other", L"Auto Window", L"auto window", 14),
        row(L"unrelated", L"WhatsApp", L"whatsapp", 15),
        row(L"east", L"東京・京都", L"東京・京都", 16)
    });
    auto slots = [](const Snapshot& current, std::wstring_view query, const std::set<Identity>& favorites = {}) {
        std::vector<std::size_t> ids;
        for (auto index : filter(current, query, favorites)) ids.push_back(current.entries[index].source_slot);
        return ids;
    };
    CHECK((slots(*snapshot, L"calc", {{IdentityKind::app_model, L"internal"}}) ==
           std::vector<std::size_t>{2, 1, 3, 10, 4, 5}));
    CHECK((slots(*snapshot, L"calculator") == std::vector<std::size_t>{1}));
    CHECK((slots(*snapshot, L"calculat") == std::vector<std::size_t>{1, 5}));
    CHECK((slots(*snapshot, L"vis stu cod") == std::vector<std::size_t>{6, 11}));
    CHECK((slots(*snapshot, L"vsc") == std::vector<std::size_t>{6, 11}));
    CHECK((slots(*snapshot, L"vs") == std::vector<std::size_t>{6, 11}));
    CHECK(slots(*snapshot, L"v").size() == 2); // Both name prefixes, no alias-only result.
    CHECK((slots(*snapshot, L"adm tar") == std::vector<std::size_t>{7}));
    CHECK((slots(*snapshot, L"at") == std::vector<std::size_t>{7, 15, 5}));
    CHECK((slots(*snapshot, L"adt") == std::vector<std::size_t>{7}));
    CHECK((slots(*snapshot, L"ddmdw") == std::vector<std::size_t>{8}));
    CHECK((slots(*snapshot, L"dmw") == std::vector<std::size_t>{8}));
    CHECK((slots(*snapshot, L"win spy") == std::vector<std::size_t>{9}));
    CHECK((slots(*snapshot, L"aw") == std::vector<std::size_t>{14, 9}));
    CHECK((slots(*snapshot, L"bn") == std::vector<std::size_t>{12}));
    CHECK((slots(*snapshot, L"bloc not") == std::vector<std::size_t>{12}));
    CHECK((slots(*snapshot, L"conf sis") == std::vector<std::size_t>{13}));
    CHECK((slots(*snapshot, L"cs") == std::vector<std::size_t>{13}));
    CHECK((slots(*snapshot, L"東 京") == std::vector<std::size_t>{16}));
    CHECK(slots(*snapshot, L"spy win").empty() && slots(*snapshot, L"wsp").empty());
    CHECK(slots(*snapshot, L"\u00a0 \t", {{IdentityKind::app_model, L"internal"}}).front() == 5);
    CHECK(slots(*snapshot, std::wstring(4097, L'a')).empty());
    const auto renamed = prepare(2, Coverage::complete, {
        row(L"5319275A.WhatsAppDesktop_cv1g1gvanyjgm!App", L"Mensajería Norte", L"mensajeria norte", 0)
    });
    CHECK(slots(*renamed, L"w").empty());
    CHECK((slots(*renamed, L"wp") == std::vector<std::size_t>{0}));
    CHECK((slots(*renamed, L"wpp") == std::vector<std::size_t>{0}));
    Model model;
    CHECK(model.request() == 1 && model.publish(snapshot));
    const auto ranked = filter(*snapshot, L"vsc", {});
    CHECK(model.select(1, ranked[1]) && model.selection()->value == L"twin");
    const auto refresh = model.request();
    CHECK(model.publish(prepare(refresh, Coverage::complete, {row(L"twin", L"Visual Studio Code", L"visual studio code", 0)})));
    CHECK(!model.select(1, ranked[0]) && model.selection()->value == L"twin");
    CHECK(slots(*model.snapshot(), L"vscode").empty());
    CHECK(!model.publish(snapshot));
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "identities") identities();
        else if (test == "generations") generations();
        else if (test == "organization") organization();
        else if (test == "ranking") ranking();
        else return 2;
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
