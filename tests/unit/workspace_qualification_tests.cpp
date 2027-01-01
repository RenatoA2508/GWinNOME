#include "core/workspace_qualification.hpp"

#include <iostream>

using namespace gwin::qualification;

#define CHECK(condition) do { if (!(condition)) { std::cerr << "FAIL: " #condition "\n"; return 1; } } while (false)

int main() {
    const Build local{26300, 10251, 0x8664, {1, 2, 3}};
    const std::array reviews{Contract{local, 1, 12, 24}};
    CHECK(!verified_contract(local, {}));
    CHECK(verified_contract(local, reviews));
    auto different = local;
    different.update++;
    CHECK(!verified_contract(different, reviews));
    different = local;
    different.shell_versions[2]++;
    CHECK(!verified_contract(different, reviews));
    different = local;
    different.architecture = 0xaa64;
    CHECK(!verified_contract(different, reviews));
    CHECK(!verified_contract(local, std::array{Contract{local, 1, 12, 12}}));
    CHECK(!verified_contract(local, std::array{Contract{local, 1, 12, 0}}));

    const Stamp expected{7, 123, 9, 1};
    Snapshot snapshot{};
    snapshot.stamp = expected;
    snapshot.order[0] = {1, 0};
    snapshot.order[1] = {2, 0};
    snapshot.current = snapshot.order[1];
    snapshot.count = 2;
    CHECK(valid_snapshot(snapshot, expected, true));
    CHECK(!valid_snapshot(snapshot, expected, false));
    CHECK(!valid_snapshot(snapshot, Stamp{8, 123, 9, 1}, true));
    CHECK(!valid_snapshot(snapshot, Stamp{7, 124, 9, 1}, true));
    CHECK(!valid_snapshot(snapshot, Stamp{7, 123, 9, 2}, true));
    auto invalid = snapshot;
    invalid.count = 65;
    CHECK(!valid_snapshot(invalid, expected, true));
    invalid.count = 0;
    CHECK(!valid_snapshot(invalid, expected, true));
    invalid = snapshot;
    invalid.order[0] = {};
    CHECK(!valid_snapshot(invalid, expected, true));
    invalid.order[0] = invalid.order[1];
    CHECK(!valid_snapshot(invalid, expected, true));
    invalid = snapshot;
    invalid.current = {3, 0};
    CHECK(!valid_snapshot(invalid, expected, true));
}
