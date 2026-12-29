#pragma once
#include "core/preview_policy.hpp"
#include <windows.h>

namespace gwin::windows {

// Preview transport is the only caller that can obtain a native source.
class PreviewSource {
    friend class DwmPreviews;
    struct Observation { NativeKey key{}; Fingerprint fingerprint; };
    static std::optional<Observation> resolve(const State&, Token);
    static bool continuous(const State&);
    static previews::Status verify(const Observation&);
};

} // namespace gwin::windows
