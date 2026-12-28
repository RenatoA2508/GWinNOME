#pragma once
#include "core/state.hpp"
#include "inspector.hpp"

namespace gwin::ui {
std::wstring summary(const Snapshot&, bool es);
std::wstring project(const Snapshot&, View, bool es);
}
