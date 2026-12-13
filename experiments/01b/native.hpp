#pragma once
#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <utility>

#ifndef _M_X64
#error Phase 01B requires MSVC x64
#endif
namespace lab {
inline constexpr wchar_t marker[] = L"GWinNOME.01B.Synthetic";
inline auto qpc() noexcept {
    LARGE_INTEGER time{};
    QueryPerformanceCounter(&time);
    return time.QuadPart;
}
inline auto frequency() {
    LARGE_INTEGER f{};
    if (!QueryPerformanceFrequency(&f)) throw std::runtime_error("QPC");
    return f.QuadPart;
}
struct Window {
    HWND handle{};
    Window() = default;
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    ~Window() { if (handle) DestroyWindow(handle); }
};
struct Args {
    int count{};
    wchar_t** data = CommandLineToArgvW(GetCommandLineW(),&count);
    int index{1};
    Args() { if (!data) throw std::runtime_error("argv"); }
    Args(const Args&) = delete;
    Args& operator=(const Args&) = delete;
    ~Args() { LocalFree(data); }
    const wchar_t* next() {
        if (index >= count) throw std::invalid_argument("missing value");
        return data[index++];
    }
    unsigned number(unsigned max, unsigned min = 1) {
        const auto value = next();
        wchar_t* end{};
        const auto parsed = std::wcstoul(value,&end,10);
        if (end == value || *end || parsed < min || parsed > max)
            throw std::invalid_argument("range");
        return parsed;
    }
};
inline void open(std::ofstream& target, const std::filesystem::path& path, const char* header) {
    if (std::filesystem::exists(path)) throw std::runtime_error("existing output");
    target.exceptions(std::ios::badbit | std::ios::failbit);
    target.open(path);
    target << header << std::endl;
}
inline bool standardUser() {
    HANDLE raw{};
    if (!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&raw)) return false;
    std::unique_ptr<void,decltype(&CloseHandle)> token(raw,CloseHandle);
    TOKEN_ELEVATION elevation{};
    DWORD size{};
    return GetTokenInformation(raw,TokenElevation,&elevation,sizeof(elevation),&size) &&
           !elevation.TokenIsElevated;
}
} // namespace lab
