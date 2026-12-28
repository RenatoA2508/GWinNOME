#include <windows.h>
#include <dwmapi.h>
#include <cstdio>

int main() {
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
