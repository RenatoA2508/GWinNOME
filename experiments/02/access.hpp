#pragma once
#include <windows.h>

namespace render {
bool expose_action(HWND button);
void caption_action(HWND button, const wchar_t* caption);
} // namespace render
