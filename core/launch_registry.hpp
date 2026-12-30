#pragma once

#include "launch.hpp"
#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace gwin::launch {

constexpr std::size_t profile_limit = 32;
enum class Provenance { none, uninstall, app_paths, office };
enum class PublisherRoot { none, microsoft2010, microsoft2011 };

struct Profile {
    Target target;
    std::wstring label, identity;
    bool review{};
    bool x86{};
    Provenance provenance{};
    PublisherRoot publisher_root{};
    std::wstring directory, filename, record, original, product, family;
};

inline bool identifier(std::wstring_view value, bool packaged) {
    const auto bang = value.find(L'!');
    if (packaged != (bang != value.npos) || (packaged && (!bang || bang + 1 == value.size() ||
        value.substr(0, bang).find(L'_') == value.npos))) return false;
    return !value.empty() && std::ranges::all_of(value, [](wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') ||
            c == L'.' || c == L'_' || c == L'-' || c == L'!';
    }) && (!packaged || value.find(L'!', bang + 1) == value.npos);
}

inline bool relative_directory(std::wstring_view value) {
    while (!value.empty()) {
        const auto slash = value.find(L'\\');
        const auto part = value.substr(0, slash);
        if (part.empty() || part == L"." || part == L".." || part.back() == L'.' || part.back() == L' ' ||
            part.find_first_of(L"/:*?\"<>|") != part.npos) return false;
        if (slash == value.npos) return true;
        value.remove_prefix(slash + 1);
    }
    return false;
}

inline std::optional<std::vector<Profile>> parse_registry(std::wstring_view text) {
    if (text.size() > 16384) return {};
    const auto next = [](std::wstring_view& input, wchar_t delimiter) {
        const auto end = input.find(delimiter);
        const auto result = input.substr(0, end);
        input.remove_prefix(end == input.npos ? input.size() : end + 1);
        return result;
    };
    if (next(text, L'\n') != L"gwin-launch-v1") return {};
    std::vector<Profile> profiles;
    while (!text.empty()) {
        auto line = next(text, L'\n');
        if (line.empty() || line.front() == L'#') continue;
        if (profiles.size() == profile_limit || !std::ranges::all_of(line, [](auto c) { return c >= 32 && c <= 126; }))
            return {};
        std::array<std::wstring_view, 12> fields{};
        const auto separators = std::ranges::count(line, L'|');
        if (separators != 3 && separators != 11) return {};
        for (auto& field : fields) field = next(line, L'|');
        const bool packaged = fields[0] == L"package";
        if ((!packaged && fields[0] != L"managed") || packaged != (separators == 3) ||
            !identifier(fields[1], false) || !identifier(fields[2], packaged) ||
            (fields[3] != L"approved" && fields[3] != L"review") ||
            std::ranges::any_of(profiles, [&](const auto& p) { return p.label == fields[1] || p.identity == fields[2]; }))
            return {};
        Profile profile;
        profile.target = {static_cast<std::uint32_t>(profiles.size() + 2), packaged ? Backend::packaged : Backend::win32};
        profile.label = fields[1];
        profile.identity = fields[2];
        profile.review = fields[3] == L"review";
        if (packaged) profile.family = fields[2].substr(0, fields[2].find(L'!'));
        else {
            if ((fields[4] != L"x86" && fields[4] != L"x64") || !relative_directory(fields[5]) ||
                !identifier(fields[6], false) ||
                (fields[7] != L"uninstall" && fields[7] != L"app_paths" && fields[7] != L"office") ||
                fields[8].empty() || fields[8].find_first_of(L"\\/:") != fields[8].npos ||
                !identifier(fields[9], false) || fields[10].empty() ||
                (fields[11] != L"2010" && fields[11] != L"2011")) return {};
            auto extension = fields[6].substr(fields[6].size() > 4 ? fields[6].size() - 4 : 0);
            if (extension != L".exe" && extension != L".EXE") return {};
            profile.x86 = fields[4] == L"x86";
            profile.directory = fields[5];
            profile.filename = fields[6];
            profile.provenance = fields[7] == L"office" ? Provenance::office :
                fields[7] == L"app_paths" ? Provenance::app_paths : Provenance::uninstall;
            profile.record = fields[8];
            profile.original = fields[9];
            profile.product = fields[10];
            profile.publisher_root = fields[11] == L"2010" ? PublisherRoot::microsoft2010 : PublisherRoot::microsoft2011;
        }
        profiles.push_back(std::move(profile));
    }
    if (profiles.empty()) return {};
    return profiles;
}
}
