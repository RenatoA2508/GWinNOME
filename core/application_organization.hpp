#pragma once

#include "application_catalog.hpp"

namespace gwin::catalog {

using FolderId = std::uint32_t;
constexpr std::size_t folder_limit = 64, folder_name_limit = 64;
constexpr std::size_t organization_text_limit = 2 * 1024 * 1024;

struct Folder {
    FolderId id{};
    std::wstring name;
    std::vector<Identity> members;
    bool operator==(const Folder&) const = default;
};

class Organization {
public:
    bool toggle(const Identity&);
    bool name_folder(FolderId, std::wstring);
    bool remove_folder(FolderId);
    bool move_to(const Identity&, FolderId);
    bool move_folder(FolderId, int);
    bool order(bool favorites, std::vector<Identity> visible, std::size_t index, int direction);
    bool relocate(bool favorites, std::vector<Identity> visible, std::size_t from, std::size_t to);
    bool relocate(bool favorites, std::vector<Identity> visible, std::size_t from, std::size_t to, bool preserve_other_slots);
    bool forget_absent(const Snapshot&);

    FolderId membership(const Identity&) const;
    const Folder* folder(FolderId) const;
    const auto& folders() const { return folders_; }
    const auto& favorites() const { return favorites_; }
    const auto& application_order() const { return application_order_; }
    std::set<Identity> favorite_set() const { return {favorites_.begin(), favorites_.end()}; }
    bool operator==(const Organization&) const = default;

    std::wstring serialize() const;
    enum class Decode { valid, invalid, unsupported };
    static Decode parse(std::wstring_view, Organization&);

private:
    std::vector<Identity> favorites_, application_order_;
    std::vector<Folder> folders_;
};

// Indices refer only to this publication. Partial catalogs can supply known rows.
std::vector<std::size_t> favorite_rows(const Snapshot&, std::span<const Identity> order);

} // namespace gwin::catalog
