#pragma once

#include <optional>
#include <span>

namespace gwin::windows {

// A recognized command exits before the ordinary application is constructed.
std::optional<int> workspace_qualification_command(std::span<wchar_t* const> arguments);

} // namespace gwin::windows
