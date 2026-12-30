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
    CHECK((filter(*model.snapshot(), L"album", model.favorites()) == std::vector<std::size_t>{1, 0}));
    CHECK(model.select(refresh, 1) && model.toggle_favorite() && model.favorites().empty());
    CHECK(model.toggle_favorite());
    const auto removed = model.request();
    CHECK(model.publish(prepare(removed, Coverage::complete, {row(L"five", L"Álbum", L"album", 0)})));
    CHECK(!model.selection() && model.favorites().empty());
}
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    try {
        const std::string_view test = argv[1];
        if (test == "identities") identities();
        else if (test == "generations") generations();
        else if (test == "organization") organization();
        else return 2;
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
