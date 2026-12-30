#pragma once

#include <windows.h>
#include <richedit.h>

namespace gwin::ui {

inline const wchar_t* edit_field_class() {
    // The system control class must remain registered while any field is alive.
    static const auto library = LoadLibraryExW(L"msftedit.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return library ? MSFTEDIT_CLASS : L"EDIT";
}

inline void initialize_edit_field(HWND field, std::size_t limit) {
    SendMessageW(field, EM_SETTEXTMODE, TM_PLAINTEXT | TM_MULTILEVELUNDO, 0);
    SendMessageW(field, EM_SETLIMITTEXT, limit, 0);
    SendMessageW(field, EM_SETEVENTMASK, 0, ENM_CHANGE);
}

} // namespace gwin::ui
