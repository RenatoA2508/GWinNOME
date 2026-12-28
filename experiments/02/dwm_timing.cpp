#include <windows.h>
#include <dwmapi.h>
#include <d3d11.h>
#include <cstdio>
#include <string_view>

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--debug-layer") {
        const auto hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
            D3D11_CREATE_DEVICE_DEBUG, nullptr, 0, D3D11_SDK_VERSION, nullptr, nullptr, nullptr);
        std::printf("d3d11_debug_probe_hresult=0x%08lx\n", static_cast<unsigned long>(hr));
        return FAILED(hr) ? 1 : 0;
    }
    if (argc != 1) return 2;
    DEVMODE mode{};
    mode.dmSize = sizeof mode;
    if (EnumDisplaySettings(nullptr, ENUM_CURRENT_SETTINGS, &mode) && mode.dmDisplayFrequency > 1)
        std::printf("primary_configured_hz=%lu primary_pixels=%lux%lu\n",
            mode.dmDisplayFrequency, mode.dmPelsWidth, mode.dmPelsHeight);
    LARGE_INTEGER frequency{};
    if (!QueryPerformanceFrequency(&frequency)) return 2;
    std::printf("scope=desktop qpc_hz=%lld\n", frequency.QuadPart);
    for (unsigned i = 0; i < 4; ++i) {
        DWM_TIMING_INFO timing{};
        timing.cbSize = sizeof timing;
        const HRESULT result = DwmGetCompositionTimingInfo(nullptr, &timing);
        if (FAILED(result)) {
            std::printf("result=0x%08lx\n", static_cast<unsigned long>(result));
            return 1;
        }
        std::printf("sample=%u refresh=%u/%u compose=%u/%u qpc_refresh=%llu qpc_vblank=%llu c_refresh=%llu\n",
            i, timing.rateRefresh.uiNumerator, timing.rateRefresh.uiDenominator,
            timing.rateCompose.uiNumerator, timing.rateCompose.uiDenominator,
            timing.qpcRefreshPeriod, timing.qpcVBlank, timing.cRefresh);
        if (i != 3) Sleep(250);
    }
    return 0;
}
