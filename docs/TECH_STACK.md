# Technology selection for owner review

06.1 adds native Win32 list-view and image-list controls and public SDK Shell and NLS calls. It links SDK libraries for common controls and Unicode normalization and uses the existing MSVC/CMake x64 toolchain. [ADR 0021](adr/0021-application-catalog.md).

D144 extends the Phase 04 toolchain to Phase 05. 05.1 uses the existing standard library and Windows SDK with shared Direct2D/DirectWrite and Win32 fallback. [Mandate](experiments/PHASE_05_OWNER_APPROVAL.md) · [ADR 0020](adr/0020-activities-overview.md).

Phase 04 extends C++20, MSVC x64, CMake, CTest, the standard library and Windows SDK to GWinNOME Core. The Inspector uses Win32 controls and a shared Direct2D/DirectWrite status renderer with GDI fallback. The virtual desktop provider uses only documented read-only COM methods. The broader technology candidates below remain under their respective decisions. [D109, D119](experiments/PHASE_04_OWNER_APPROVAL.md).

**Propose C++20, MSVC x64, Windows SDK, Win32, selective COM/C++/WinRT, Direct2D, DirectWrite and DirectComposition.** Introduce D3D11/DXGI only for surfaces or capture that require them. Keep the launch path free of a browser and XAML runtime. Settings can use standard Win32 controls initially; evaluate WinUI 3 for richer forms on demand. DWM remains compositor of the desktop. No decision here authorizes implementation.

C++20 supplies RAII, spans, chrono, jthread/stop_token and standard filesystem, with broad supported toolsets. C++23 offers std::expected and useful library improvements. MSVC's C++23 switch and library coverage depend on toolset version; recent release notes document the final spelling and earlier preview alias. An upgrade needs a specific library benefit and a minimum verified Windows/Linux compiler matrix. C++/WinRT is a C++ projection over WinRT APIs; using it for a radio or media provider does not require WinUI or the Windows App SDK. The Windows SDK provides desktop headers, import libraries and metadata. [MSVC release notes](https://learn.microsoft.com/en-us/visualstudio/releases/) · [C++/WinRT](https://learn.microsoft.com/en-us/windows/uwp/cpp-and-winrt-apis/intro-to-using-cpp-with-winrt)

## Weighted design assessment

Ordinal judgment from 1 (least suitable) to 5 (most suitable) for this limited-resource Windows companion. Multiply the six scores by .35/.25/.15/.10/.10/.05 and sum. Keep the owner's weights: the first two reflect the primary objectives and safety/recovery remains a pass/fail gate outside scoring. Differences smaller than one ordinal step in a major criterion are fragile; a failed UIA or frame-pacing gate can reverse the ranking. Scores are engineering priors; none are measurements.

| Option | Resources 35 | Fidelity 25 | Native 15 | Safety/stability 10 | Maintenance 10 | Distribution 5 | /5 | Reason |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| Win32 + D2D/DWrite + DComp | 5 | 4 | 5 | 4 | 3 | 5 | 4.45 | Low fixed dependency cost, compositor animations and DWM interop. Must build UIA, text input and focus. |
| Win32 + D3D11 scene | 4 | 5 | 5 | 3 | 2 | 5 | 4.15 | Texture clipping and shaders flexible. Own text/layout/UIA, device loss and redraw scheduling. |
| C++/WinRT + WinUI 3 | 3 | 3 | 4 | 4 | 5 | 4 | 3.50 | XAML controls supply automation, DPI and forms. Runtime/startup and foreign thumbnails still need native hosting. |
| Qt 6 Quick/QML | 3 | 4 | 3 | 4 | 4 | 2 | 3.40 | Retained GPU scene and mature layout. QML/Qt plugins, native HWND composition and license/distribution work. |
| Native custom compositor for own visuals (D3D12) | 3 | 5 | 4 | 2 | 1 | 5 | 3.45 | Explicit scheduling could help a measured bottleneck. Extra queues, synchronization and texture interop raise cost. |
| DComp shell + on-demand WinUI settings | 4 | 4 | 5 | 4 | 4 | 4 | 4.15 | Avoid persistent XAML in hot path; extra activation/deployment and two theme/accessibility implementations. |
| C++ + WebView2 UI | 2 | 4 | 3 | 3 | 4 | 3 | 3.00 | DOM/CSS layout and accessibility, browser/renderer/GPU processes, runtime servicing and native preview bridge. |
| Tauri web widgets | 2 | 4 | 3 | 3 | 3 | 3 | 2.90 | Host/widget bridge and WebView2 plus Rust build surface alongside C++; per-widget resources vary. |

## What the scores assume

| Criterion | Distinguishing costs to validate |
|---|---|
| RAM, startup and distribution size | Count allocations and private bytes of the complete process tree; DComp uses OS libraries, WinUI can use a shared framework or carry its own runtime, Qt ships selected modules/plugins, WebView2 may share runtime files yet still start processes. Compare cold activation and actual installed/update sizes. |
| Idle and animating CPU, GPU and VRAM | All candidates can accelerate graphics. Own visual trees permit precise invalidation; custom loops can waste a whole core. QML render loop, XAML compositor and web renderer have different scheduling/retention costs. Count dormant and visible surfaces, per-adapter buffers and present intervals. |
| 60/120/144 Hz and input latency | No framework guarantees a deadline. Evaluate QPC input-to-first-visible response, jitter, frame misses and monitor crossing on an iGPU. DComp animations can run asynchronously; DWM thumbnail layout updates still require HWND-property synchronization. |
| Transparency, animation, capture and foreign content | All can draw transparent own elements under specific hosting conditions. None provides a general external window scene graph. Native DWM relationship targets an HWND; WGC provides permitted texture content, at additional GPU/storage cost. Validate child interleave, clipping, alpha and recovery before selecting. |
| UIA, DPI and multiple monitors | Standard native, WinUI, Qt and HTML controls can provide semantics; custom draw needs explicit providers and keyboard/IME support. Every host must test per-monitor-v2 sizing and accessibility across monitors. |
| Stability, dependencies and licenses | D2D/DComp/D3D11 are mature OS APIs. D3D12 raises resource-lifetime burden. Windows App SDK adds deployment/version testing; Qt adds module and LGPL/commercial obligations; Tauri/WebView2 add runtime/process/bridge maintenance. See [licensing](LICENSING.md). |

**Lower-complexity proposal:** WinUI 3 controls for shell panels/settings plus a small native HWND preview host. Benefits are stock semantics and easier forms; accept only if startup, RAM and composition-order gates pass. A reduced-scope native option retains simple Win32 settings and no custom effects.

**Performance-oriented proposal:** retained DComp geometry for static chrome, DWM previews and a narrowly scoped D3D11 path for visible GPU textures. Batch layout changes, reuse adapter-matched buffers, stop all frame callbacks on hide. This adds explicit lifetime/device handling; no evidence currently warrants D3D12 or a custom desktop compositor. Promote a specialized scene only if it improves measured deadlines on the target machine.

DirectManipulation and Windows.UI.Composition are candidates for owned touch interactions and advanced retained animations. Microsoft.UI.Composition is a Windows App SDK dependency with different types and hosting contracts. Test the least complex path first. Desktop Duplication sees an output rather than every obscured window. Do not select it for Overview. WebView2/Tauri are comparative references; no demonstrated advantage offsets their additional process/runtime cost for persistent chrome. [API catalog](WINDOWS_APIS.md) · [Qt scene graph](https://doc.qt.io/qt-6/qtquick-visualcanvas-scenegraph.html) · [Windows App SDK deployment](https://learn.microsoft.com/en-us/windows/apps/package-and-deploy/deploy-overview) · [WebView2 process model](https://learn.microsoft.com/microsoft-edge/webview2/concepts/process-model) · [Tauri deployment](https://v2.tauri.app/distribute/windows-installer/)
