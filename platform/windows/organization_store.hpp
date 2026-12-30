#pragma once

#include "observation.hpp"
#include "core/application_organization.hpp"

namespace gwin::windows {

class OrganizationStore {
public:
    enum class Status { ready, recovered, blocked, saved, failed };
    struct Result {
        Status status{};
        std::optional<catalog::Organization> loaded;
        long long elapsed_us{};
    };

    OrganizationStore() = default;
    ~OrganizationStore();
    bool load();
    bool save(const catalog::Organization&);
    HANDLE event() const;
    std::optional<Result> take();

private:
    struct State;
    bool queue(std::optional<catalog::Organization>);
    std::shared_ptr<State> state_;
};

} // namespace gwin::windows
