#pragma once

#include "core/local_search.hpp"
#include "observation.hpp"

namespace gwin::windows {

class IndexedSearch {
public:
    enum class Status { ready, denied, unavailable };
    enum class TestMode { system, unavailable, denied, empty, slow };
    struct File {
        std::wstring path;
        std::wstring label;
    };
    struct Result {
        std::uint64_t generation{};
        Status status{Status::unavailable};
        std::vector<File> files;
        long long first_us{}, complete_us{};
        HRESULT provider_result{E_FAIL};
        std::size_t provider_rows{};
    };

    bool request(std::uint64_t generation, std::wstring_view normalized_query);
    void cancel();
    HANDLE event() const;
    std::optional<Result> take();
    void test_mode(TestMode mode) { mode_ = mode; }

private:
    struct State;
    std::shared_ptr<State> state_;
    TestMode mode_{};
};

} // namespace gwin::windows
