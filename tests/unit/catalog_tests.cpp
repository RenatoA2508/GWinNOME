#include "core/application_catalog.hpp"
#include "core/application_organization.hpp"
#include "core/launch.hpp"
#include "core/launch_registry.hpp"
#include "core/local_search.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace gwin::catalog;
#define CHECK(condition) do { if (!(condition)) throw std::runtime_error(#condition); } while (false)

void local_search() {
    using namespace gwin::search;
    CHECK((filename_tokens(L"\"niño\"; file://remote & *") ==
        std::vector<std::wstring>{L"niño", L"file", L"remote"}));
    CHECK(filename_tokens(L"☁ * a").empty());
    CHECK(filename_tokens(L"ab bc cd de ef fg gh").size() == 6);
    CHECK(filename_tokens(std::wstring(200, L'x')).front().size() == 32);
    gwin::search::Generation scope;
    CHECK(!scope.accepts(0));
    const auto first = scope.advance();
    const auto replacement = scope.advance();
    CHECK(!scope.accepts(first) && scope.accepts(replacement));
    scope.advance();
    CHECK(!scope.accepts(replacement));
    Organization organization;
    const Identity one{IdentityKind::app_model, L"one"}, two{IdentityKind::app_model, L"two"},
        three{IdentityKind::app_model, L"three"};
    CHECK(organization.toggle(one) && organization.toggle(two) && organization.toggle(three));
    CHECK(organization.relocate(true, {one, two, three}, 0, 2));
    CHECK((organization.favorites() == std::vector<Identity>{two, three, one}));
    Organization restored;
    CHECK(Organization::parse(organization.serialize(), restored) == Organization::Decode::valid &&
        restored == organization);
}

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

void dash() {
    const std::vector<Identity> order{{IdentityKind::shell_item, L"same"}, {IdentityKind::app_model, L"retired"},
        {IdentityKind::launch_fixture, L"fixture"}, {IdentityKind::app_model, L"same"}};
    Model model;
    const auto expired = model.request();
    model.close();
    const auto current = model.request();
    CHECK(!model.publish(prepare(expired, Coverage::complete, {row(L"retired", L"Old", L"old", 8)})));
    CHECK(model.publish(prepare(current, Coverage::partial, {row(L"same", L"A", L"a", 0),
        row(L"same", L"Z", L"z", 1, IdentityKind::shell_item),
        row(L"fixture", L"Fixture", L"fixture", 2, IdentityKind::launch_fixture)})));
    const auto rows = favorite_rows(*model.snapshot(), order);
    CHECK(rows.size() == 2 && model.snapshot()->entries[rows[0]].identity == order[0] &&
        model.snapshot()->entries[rows[1]].identity == order[3]);
    CHECK(favorite_rows(*prepare(current, Coverage::complete, {}), order).empty());
    CHECK(favorite_rows(*prepare(current, Coverage::unavailable, {}), order).empty());
    CHECK(!model.select(expired, rows.front()) && model.select(current, rows.front()));
    model.clear_selection();
    CHECK(!model.selection() && favorite_rows(*model.snapshot(), order) == rows);
    Organization preferences;
    CHECK(preferences.toggle(order[0]) && preferences.toggle(order[1]) && preferences.toggle(order[3]));
    CHECK(preferences.relocate(true, {order[0], order[3]}, 0, 1, true));
    CHECK((preferences.favorites() == std::vector<Identity>{order[3], order[1], order[0]}));
    CHECK(!preferences.relocate(true, {order[3], order[2]}, 0, 1, true));
    CHECK((preferences.favorites() == std::vector<Identity>{order[3], order[1], order[0]}));
}

void organization() {
    Model model;
    Organization preferences;
    const auto load = model.request();
    CHECK(model.publish(prepare(load, Coverage::complete, {
        row(L"one", L"Álbum", L"album", 0), row(L"two", L"Álbum", L"album", 1),
        row(L"three", L"東京", L"東京", 2), row(L"four", L"Paint", L"paint", 3)
    })));
    CHECK((filter(*model.snapshot(), L"lbu", preferences.favorite_set()) == std::vector<std::size_t>{0, 1}));
    CHECK(filter(*model.snapshot(), L"京", {}).size() == 1 && filter(*model.snapshot(), L"?", {}).empty());
    CHECK(model.select(load, 1) && preferences.toggle(*model.selection()));
    const auto favorite = *model.selection();
    const auto other = model.snapshot()->entries[0].identity;
    CHECK((filter(*model.snapshot(), L"", preferences.favorite_set()) == std::vector<std::size_t>{1, 0, 2, 3}));
    CHECK(model.select(load, 0) && !preferences.favorite_set().contains(*model.selection()));
    CHECK(model.select(load, 1));
    model.close();
    const auto reopen = model.request();
    CHECK(model.publish(prepare(reopen, Coverage::partial, {})));
    CHECK(preferences.favorites().size() == 1 && !model.selection());
    CHECK(!preferences.forget_absent(*model.snapshot()));
    const auto refresh = model.request();
    CHECK(model.publish(prepare(refresh, Coverage::complete, {
        row(L"two", L"Álbum Nuevo", L"album nuevo", 0), row(L"five", L"Álbum", L"album", 1)
    })));
    CHECK((filter(*model.snapshot(), L"album", preferences.favorite_set()) == std::vector<std::size_t>{0, 1}));
    CHECK(model.select(refresh, 1) && *model.selection() == favorite);
    const auto removed = model.request();
    CHECK(model.publish(prepare(removed, Coverage::complete, {row(L"five", L"Álbum", L"album", 0)})));
    CHECK(!model.selection() && preferences.favorite_set().contains(favorite));
    CHECK(preferences.name_folder(0, L"  Acción  "));
    CHECK(!preferences.name_folder(0, L"Acción") && !preferences.name_folder(0, L"\t"));
    CHECK(preferences.name_folder(0, L"東京") && preferences.name_folder(1, L"Niñez"));
    CHECK(preferences.move_to(favorite, 1) && preferences.move_to(favorite, 2));
    CHECK(preferences.membership(favorite) == 2 && preferences.folder(1)->members.empty());
    CHECK(preferences.move_folder(2, -1) && preferences.folders().front().id == 2);
    CHECK(preferences.toggle(other) && preferences.order(true, {favorite, other}, 1, -1));
    CHECK(preferences.favorites().front() == other);
    CHECK(preferences.order(false, {favorite, other}, 0, 1));
    CHECK(!preferences.toggle({IdentityKind::launch_fixture, L"fixture"}));
    Organization restored;
    CHECK(Organization::parse(preferences.serialize(), restored) == Organization::Decode::valid && restored == preferences);
    CHECK(Organization::parse(L"gwin-organization-9\n", restored) == Organization::Decode::unsupported);
    CHECK(Organization::parse(L"gwin-organization-1\nF\tA\tx\nF\tA\tx\n", restored) == Organization::Decode::invalid);
    CHECK(Organization::parse(L"gwin-organization-1\nD\t1\tx\nD\t2\ty\nM\t1\tA\tk\nM\t2\tA\tk\n", restored) ==
        Organization::Decode::invalid);
    CHECK(Organization::parse(L"gwin-organization-1\nF\tA\t" + std::wstring(identity_limit + 1, L'x'), restored) ==
        Organization::Decode::invalid);
    CHECK(restored == preferences && restored.remove_folder(2) && restored.membership(favorite) == 0);
    CHECK(restored.forget_absent(*model.snapshot()) && restored.favorites().empty());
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
void launch_permit() {
    using namespace gwin::launch;
    using namespace std::chrono_literals;
    const auto now = Clock::time_point{1s};
    const auto until = now + 2s;
    const Context valid{4, 5, 6, 1, fixture_target, fixture_target, false, false, false, false, true,
                        0, Backend::fixture};
    Gate gate;
    CHECK(gate.issue(1, valid, until, now));
    CHECK(!gate.consume(2, valid, now));
    CHECK(gate.consume(1, valid, now));
    CHECK(!gate.consume(1, valid, now) && !gate.issue(1, valid, until, now));

    auto reject = [&](std::uint64_t gesture, auto mutate) {
        auto changed = valid;
        mutate(changed);
        CHECK(gate.issue(gesture, valid, until, now));
        CHECK(!gate.consume(gesture, changed, now));
        CHECK(!gate.consume(gesture, valid, now));
    };
    reject(2, [](auto& v) { v.selected = {}; });
    reject(3, [](auto& v) { v.visible = {}; });
    reject(4, [](auto& v) { v.query_pending = true; });
    reject(5, [](auto& v) { ++v.generation; });
    reject(6, [](auto& v) { ++v.selection; });
    reject(7, [](auto& v) { ++v.surface; });
    reject(8, [](auto& v) { ++v.session; });
    reject(9, [](auto& v) { v.locked = true; });
    reject(10, [](auto& v) { v.safe = true; });
    reject(11, [](auto& v) { v.catalog_pending = true; });
    reject(12, [](auto& v) { v.qualified = false; });
    auto unsupported = valid;
    unsupported.selected = unsupported.visible = {};
    CHECK(!gate.issue(13, unsupported, until, now));
    CHECK(gate.issue(14, valid, until, now) && !gate.consume(14, valid, until));
    CHECK(!gate.issue(15, valid, until, until));
    CHECK(gate.issue(16, valid, until, now));
    gate.revoke();
    CHECK(!gate.consume(16, valid, now));
    CHECK(gate.issue(17, valid, until, now));
    CHECK(!gate.issue(18, valid, until, now));
    CHECK(!gate.consume(17, valid, now) && !gate.consume(18, valid, now));
    auto edge = valid;
    edge.selected = edge.visible = {2, Backend::win32};
    edge.backend = Backend::win32;
    CHECK(!gate.issue(19, edge, until, now));
    edge.descriptor = 4;
    CHECK(gate.issue(20, edge, until, now));
    auto replacement = edge;
    ++replacement.descriptor;
    CHECK(!gate.consume(20, replacement, now));
    CHECK(gate.issue(21, edge, until, now));
    replacement = edge;
    replacement.visible = {3, Backend::win32};
    CHECK(!gate.consume(21, replacement, now));
    CHECK(gate.issue(22, edge, until, now) && gate.consume(22, edge, now));
    CHECK(!gate.consume(22, edge, now));
    auto package = edge;
    package.selected = package.visible = {4, Backend::packaged};
    CHECK(!gate.issue(23, package, until, now));
    package.backend = Backend::packaged;
    CHECK(gate.issue(24, package, until, now));
    CHECK(!gate.consume(24, edge, now));
    CHECK(gate.issue(25, package, until, now));
    auto updated = package;
    ++updated.descriptor;
    CHECK(!gate.consume(25, updated, now));
    CHECK(gate.issue(26, package, until, now));
    CHECK(!gate.consume(26, package, until));
}

void launch_registry() {
    using namespace gwin::launch;
    constexpr std::wstring_view header = L"gwin-launch-v1\n";
    constexpr std::wstring_view package = L"package|example|Publisher.Demo_family!App|review\n";
    constexpr std::wstring_view direct =
        L"managed|editor|Publisher.Editor.1|approved|x64|Editor\\bin|editor.exe|uninstall|Editor|editor.exe|Editor|2011\n";
    const auto load = [=](std::wstring_view row) { return parse_registry(std::wstring(header) + std::wstring(row)); };
    const auto combined = load(std::wstring(package) + std::wstring(direct));
    CHECK(combined && combined->size() == 2 && combined->front().review);
    CHECK(combined->front().family == L"Publisher.Demo_family");
    CHECK((*combined)[1].target.backend == Backend::win32 && !(*combined)[1].review);
    CHECK(!load(std::wstring(package) + std::wstring(package)));
    CHECK(!load(L"package|demo|Publisher_Demo!!App|review\n"));
    CHECK(!load(L"package|example|Publisher.Demo_family!App|review|--args\n"));
    CHECK(!load(L"managed|a|Demo|approved|x64|..\\Windows|cmd.exe|uninstall|A|cmd.exe|A|2011\n"));
    CHECK(!load(L"managed|a|Demo|approved|x64|App|tool.cmd|uninstall|A|tool.cmd|A|2011\n"));
    CHECK(!parse_registry(L"gwin-launch-v2\npackage|example|Publisher.Demo_family!App|review\n"));
    CHECK(load(package)->front().target.backend == Backend::packaged);
}

void launch_result() {
    using namespace gwin::launch;
    Outcome error{3, Stage::pending};
    CHECK(!error.admit(3, Stage::returned));
    CHECK(error.admit(3, Stage::dispatched) && error.admit(3, Stage::error));
    CHECK(!error.admit(3, Stage::observed));
    Outcome unknown{4, Stage::pending};
    CHECK(!unknown.admit(3, Stage::dispatched) && unknown.admit(4, Stage::dispatched));
    CHECK(unknown.admit(4, Stage::unknown) && !unknown.admit(4, Stage::returned));
    Outcome observed{5, Stage::pending};
    CHECK(observed.admit(5, Stage::dispatched) && !observed.admit(5, Stage::revoked));
    CHECK(!observed.admit(5, Stage::observed) && observed.admit(5, Stage::returned));
    CHECK(!observed.admit(4, Stage::observed) && observed.admit(5, Stage::observed));
    Outcome revoked{6, Stage::pending};
    CHECK(revoked.admit(6, Stage::revoked) && !revoked.admit(6, Stage::dispatched));
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "identities") identities();
        else if (test == "generations") generations();
        else if (test == "organization") organization();
        else if (test == "dash") dash();
        else if (test == "ranking") ranking();
        else if (test == "local-search") local_search();
        else if (test == "launch-permit") launch_permit();
        else if (test == "launch-registry") launch_registry();
        else if (test == "launch-result") launch_result();
        else return 2;
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
