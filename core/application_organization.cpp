#include "application_organization.hpp"

#include <algorithm>

namespace gwin::catalog {

std::vector<std::size_t> favorite_rows(const Snapshot& snapshot, std::span<const Identity> order) {
    std::vector<std::size_t> rows;
    if (snapshot.coverage == Coverage::unavailable) return rows;
    for (const auto& identity : order) {
        if (identity.kind == IdentityKind::launch_fixture) continue;
        const auto found = std::ranges::find(snapshot.entries, identity, &Entry::identity);
        if (found != snapshot.entries.end()) rows.push_back(static_cast<std::size_t>(found - snapshot.entries.begin()));
    }
    return rows;
}
namespace {
constexpr std::wstring_view version = L"gwin-organization-1";

bool clean(std::wstring_view value, std::size_t limit) {
    return !value.empty() && value.size() <= limit && std::ranges::none_of(value, [](wchar_t c) {
        return c < 32 || (c >= 127 && c <= 159) || c == 0x2028 || c == 0x2029;
    });
}

bool stable(const Identity& id) {
    return (id.kind == IdentityKind::app_model || id.kind == IdentityKind::shell_item) &&
        clean(id.value, identity_limit);
}

bool append(std::vector<Identity>& ids, const Identity& id) {
    if (!stable(id) || ids.size() == entry_limit || std::ranges::find(ids, id) != ids.end()) return false;
    ids.push_back(id);
    return true;
}

FolderId folder_id(std::wstring_view value) {
    FolderId result{};
    if (value.empty() || value.size() > 2) return 0;
    for (auto c : value) {
        if (c < L'0' || c > L'9') return 0;
        result = result * 10 + static_cast<FolderId>(c - L'0');
    }
    return result <= folder_limit ? result : 0;
}

std::wstring_view field(std::wstring_view& line, wchar_t delimiter) {
    const auto at = line.find(delimiter);
    const auto value = line.substr(0, at);
    line.remove_prefix(at == line.npos ? line.size() : at + 1);
    return value;
}
}

bool Organization::toggle(const Identity& id) {
    if (std::erase(favorites_, id)) return true;
    return append(favorites_, id);
}

const Folder* Organization::folder(FolderId id) const {
    const auto found = std::ranges::find(folders_, id, &Folder::id);
    return found == folders_.end() ? nullptr : &*found;
}

FolderId Organization::membership(const Identity& id) const {
    for (const auto& group : folders_)
        if (std::ranges::find(group.members, id) != group.members.end()) return group.id;
    return 0;
}

bool Organization::name_folder(FolderId id, std::wstring name) {
    const auto first = name.find_first_not_of(L' ');
    if (first == name.npos) return false;
    name = name.substr(first, name.find_last_not_of(L' ') - first + 1);
    if (!clean(name, folder_name_limit) || std::ranges::any_of(folders_, [&](const Folder& group) {
        return group.id != id && group.name == name;
    })) return false;
    if (!id) {
        if (folders_.size() == folder_limit) return false;
        for (id = 1; folder(id); ++id) {}
        folders_.push_back({id, std::move(name), {}});
        return true;
    }
    auto group = std::ranges::find(folders_, id, &Folder::id);
    if (group == folders_.end() || group->name == name) return false;
    group->name = std::move(name);
    return true;
}

bool Organization::remove_folder(FolderId id) {
    return std::erase_if(folders_, [=](const Folder& group) { return group.id == id; }) != 0;
}

bool Organization::move_to(const Identity& id, FolderId destination) {
    const auto origin = membership(id);
    if (!stable(id) || origin == destination) return false;
    if (destination) {
        auto to = std::ranges::find(folders_, destination, &Folder::id);
        std::size_t total{};
        for (const auto& group : folders_) total += group.members.size();
        if (to == folders_.end() || (!origin && total == entry_limit) || !append(to->members, id)) return false;
    }
    if (origin) std::erase(std::ranges::find(folders_, origin, &Folder::id)->members, id);
    return true;
}

bool Organization::move_folder(FolderId id, int direction) {
    auto from = std::ranges::find(folders_, id, &Folder::id);
    if (from == folders_.end() || (direction < 0 ? from == folders_.begin() : from + 1 == folders_.end()))
        return false;
    std::iter_swap(from, from + (direction < 0 ? -1 : 1));
    return true;
}

bool Organization::order(bool favorites, std::vector<Identity> visible, std::size_t index, int direction) {
    if (index >= visible.size() || (direction < 0 ? index == 0 : index + 1 == visible.size())) return false;
    return relocate(favorites, std::move(visible), index, direction < 0 ? index - 1 : index + 1);
}

bool Organization::relocate(bool favorites, std::vector<Identity> visible, std::size_t from, std::size_t to) {
    return relocate(favorites, std::move(visible), from, to, false);
}

bool Organization::relocate(bool favorites, std::vector<Identity> visible, std::size_t from, std::size_t to,
                            bool preserve_other_slots) {
    if (from >= visible.size() || to >= visible.size() || from == to) return false;
    if (from < to) std::rotate(visible.begin() + from, visible.begin() + from + 1, visible.begin() + to + 1);
    else std::rotate(visible.begin() + to, visible.begin() + from, visible.begin() + from + 1);
    auto& ids = favorites ? favorites_ : application_order_;
    auto next = ids;
    const std::set<Identity> active(visible.begin(), visible.end());
    if (active.size() != visible.size()) return false;
    if (preserve_other_slots) {
        auto replacement = visible.begin();
        for (auto& id : next)
            if (active.contains(id)) id = *replacement++;
        if (replacement != visible.end()) return false;
        ids = std::move(next);
        return true;
    }
    std::erase_if(next, [&](const Identity& id) { return active.contains(id); });
    for (const auto& id : visible)
        if (!append(next, id)) return false;
    ids = std::move(next);
    return true;
}

bool Organization::forget_absent(const Snapshot& snapshot) {
    if (snapshot.coverage != Coverage::complete) return false;
    std::set<Identity> present;
    for (const auto& row : snapshot.entries) present.insert(row.identity);
    auto purge = [&](auto& ids) { return std::erase_if(ids, [&](const Identity& id) { return !present.contains(id); }); };
    auto removed = purge(favorites_) + purge(application_order_);
    for (auto& group : folders_) removed += purge(group.members);
    return removed != 0;
}

std::wstring Organization::serialize() const {
    std::wstring output(version);
    output += L'\n';
    auto emit = [&](std::wstring_view type, const auto& ids) {
        for (const auto& id : ids) {
            output += type;
            output += id.kind == IdentityKind::app_model ? L"\tA\t" : L"\tS\t";
            output += id.value;
            output += L'\n';
        }
    };
    emit(L"F", favorites_);
    emit(L"O", application_order_);
    for (const auto& group : folders_) {
        const auto id = std::to_wstring(group.id);
        output += L"D\t" + id + L"\t" + group.name + L"\n";
        emit(L"M\t" + id, group.members);
    }
    return output;
}

Organization::Decode Organization::parse(std::wstring_view text, Organization& output) {
    const auto terminated = text.ends_with(L'\n');
    const auto header = field(text, L'\n');
    if (header != version) return header.starts_with(L"gwin-organization-") ? Decode::unsupported : Decode::invalid;
    if (!terminated || text.size() > organization_text_limit) return Decode::invalid;
    Organization result;
    while (!text.empty()) {
        auto line = field(text, L'\n');
        const auto type = field(line, L'\t');
        if (type == L"D") {
            const auto id = folder_id(field(line, L'\t'));
            if (!id || result.folder(id) || !clean(line, folder_name_limit) ||
                line.front() == L' ' || line.back() == L' ' ||
                std::ranges::find(result.folders_, line, &Folder::name) != result.folders_.end())
                return Decode::invalid;
            result.folders_.push_back({id, std::wstring(line), {}});
            continue;
        }
        const auto group = type == L"M" ? folder_id(field(line, L'\t')) : FolderId{};
        const auto kind = field(line, L'\t');
        if ((kind != L"A" && kind != L"S") || !clean(line, identity_limit)) return Decode::invalid;
        const Identity id{kind == L"A" ? IdentityKind::app_model : IdentityKind::shell_item, std::wstring(line)};
        if (type == L"F" && append(result.favorites_, id)) continue;
        if (type == L"O" && append(result.application_order_, id)) continue;
        if (group && !result.membership(id) && result.move_to(id, group)) continue;
        return Decode::invalid;
    }
    output = std::move(result);
    return Decode::valid;
}
} // namespace gwin::catalog
