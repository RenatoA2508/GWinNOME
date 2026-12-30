#pragma once

#include <compare>
#include <cstdint>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace gwin::catalog {

using Generation = std::uint64_t;
constexpr std::size_t entry_limit = 1024;
constexpr std::size_t name_limit = 256;
constexpr std::size_t identity_limit = 2048;
constexpr std::size_t query_limit = 128;

enum class IdentityKind { app_model, shell_item };

struct Identity {
    IdentityKind kind{};
    std::wstring value;
    auto operator<=>(const Identity&) const = default;
};

struct Entry {
    Identity identity;
    std::wstring name;
    std::wstring search_key;
    std::size_t source_slot{};
};

enum class Coverage { complete, partial, unavailable };

struct Snapshot {
    Generation generation{};
    Coverage coverage{Coverage::unavailable};
    std::vector<Entry> entries;
};

// Prepares a publication on the producer. Only the UI writer can admit it.
std::shared_ptr<const Snapshot> prepare(Generation, Coverage, std::vector<Entry>);
std::vector<std::size_t> filter(const Snapshot&, std::wstring_view key, const std::set<Identity>& favorites);

class Model {
public:
    Generation request();
    bool publish(std::shared_ptr<const Snapshot>);
    void cancel();
    void close();
    bool select(Generation, std::size_t);
    bool toggle_favorite();

    bool pending() const { return pending_ != 0; }
    const auto& snapshot() const { return snapshot_; }
    const auto& favorites() const { return favorites_; }
    const auto& selection() const { return selection_; }

private:
    Generation generation_{}, pending_{};
    std::shared_ptr<const Snapshot> snapshot_;
    std::optional<Identity> selection_;
    std::set<Identity> favorites_;
};

} // namespace gwin::catalog
