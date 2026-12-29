#include "source_resolver.hpp"

namespace gwin::windows {

bool PreviewSource::continuous(const State& state) {
    return state.readable_ && !state.scanning_ && !state.queue_.overflow;
}

std::optional<PreviewSource::Observation> PreviewSource::resolve(const State& state, Token token) {
    if (!continuous(state)) return {};
    const auto row = std::ranges::find_if(state.registry_, [&](const auto& entry) {
        const auto& record = entry.second;
        return record.present && record.token == token && record.facts.fingerprint.complete();
    });
    if (row == state.registry_.end()) return {};
    const auto key = row->first;
    if (std::ranges::any_of(state.queue_.events, [&](const auto& event) {
        return event.kind == Kind::desktop ||
            (event.key == key && previews::invalidates_source(event.kind));
    })) return {};
    return Observation{key, row->second.facts.fingerprint};
}

} // namespace gwin::windows
