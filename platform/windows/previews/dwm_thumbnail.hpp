#pragma once
#include "source_resolver.hpp"
#include <dwmapi.h>
#include <span>

namespace gwin::windows {

struct PreviewMetrics {
    Id registrations{}, updates{}, removals{}, invalidated{}, errors{}, retries{};
    size_t active{}, uncertain{}, peak{};
    std::chrono::microseconds registration_time{}, update_time{}, removal_time{}, first_link{};
};

class DwmPreviews {
public:
    using Statuses = std::array<previews::Status, previews::relation_limit>;

    ~DwmPreviews();
    explicit DwmPreviews(bool fixtures_only = false, bool registration_fault = false)
        : fixtures_only_(fixtures_only), registration_fault_(registration_fault) {}
    DwmPreviews(const DwmPreviews&) = delete;
    DwmPreviews& operator=(const DwmPreviews&) = delete;
    bool begin(HWND, previews::Stamp, previews::Lease);
    bool update(const State&, Id generation, std::span<const previews::Request>, Statuses&, bool allow_new);
    bool admitted(const State&, NativeKey, Kind);
    bool clear();
    bool end();
    const PreviewMetrics& metrics() const { return metrics_; }

private:
    class Thumbnail {
    public:
        Thumbnail() = default;
        ~Thumbnail();
        Thumbnail(const Thumbnail&) = delete;
        Thumbnail& operator=(const Thumbnail&) = delete;
        HTHUMBNAIL handle{};
    };

    struct Relation {
        Thumbnail thumbnail;
        Token token;
        NativeKey key{};
        Rect destination;
        bool linked{}, uncertain{};
    };

    bool destination_valid() const;
    bool retire(Relation&);
    bool render(const State&, Relation&, const PreviewSource::Observation&, const previews::Request&);
    void count();

    std::array<Relation, previews::relation_limit> relations_{};
    HWND destination_{};
    previews::Stamp stamp_;
    previews::Lease lease_;
    PreviewMetrics metrics_;
    Tick started_{};
    bool quarantine_{}, fixtures_only_{}, registration_fault_{};
};

} // namespace gwin::windows
