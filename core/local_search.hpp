#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace gwin::search {

constexpr std::size_t file_limit = 20;

// Only literal filename tokens cross the provider boundary. Search SQL, AQS, paths
// and operators cannot be supplied by the search field.
inline std::vector<std::wstring> filename_tokens(std::wstring_view key) {
    std::vector<std::wstring> tokens;
    std::wstring word;
    auto finish = [&] {
        if (word.size() >= 2 && tokens.size() < 6) tokens.push_back(word);
        word.clear();
    };
    for (const auto c : key.substr(0, 128)) {
        if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
            (c >= L'0' && c <= L'9') || (c >= 0xc0 && c <= 0x24f && c != 0xd7 && c != 0xf7)) {
            if (word.size() < 32) word += c;
        } else finish();
    }
    finish();
    return tokens;
}

class Generation {
public:
    std::uint64_t advance() { return ++current_; }
    bool accepts(std::uint64_t value) const { return value && value == current_; }
    std::uint64_t current() const { return current_; }
private:
    std::uint64_t current_{};
};

} // namespace gwin::search
