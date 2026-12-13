# Phase 01A · Native window preview experiment

**Historical protocol.** See the [current 01A acceptance review](PHASE_01A_CLOSURE.md). The sections below preserve the initial design, protocol and verification record at `19ba847`. For current protection policy, developer-observed A01–A11 results, second-iteration tests and commands use the [research record](PHASE_01A_RESULTS.md) and [multi-source protocol](PHASE_01A_SCALING.md). Registration and layout submission are API observations. A person comparing source and destination supplies the evidence of visibility and freshness.

## Scope and structure

This experiment has one top-level destination, one selected source, at most one DWM relationship and a Win32 message pump. The viewer blocks in GetMessage when idle. Refresh explicitly enumerates windows. Only the separate synthetic fixture runs a 500 ms timer in its moving modes. All operations on external windows are observations or DWM preview requests. The viewer neither changes the source's show state nor copies its pixels.

| Location | Responsibility |
|---|---|
| [Root CMake configuration](../../CMakeLists.txt) and [presets](../../CMakePresets.json) | Reproducible paths, C++20 and CTest entry point. Windows targets require x86-64. |
| [Experiment CMake configuration](../../experiments/01a/CMakeLists.txt) | Two independent Win32 GUI executables, one portable policy library and one test executable. No downloaded packages. |
| [policy.hpp](../../experiments/01a/policy.hpp) and [policy.cpp](../../experiments/01a/policy.cpp) | Eligibility from observable flags, integer aspect-fit geometry and one-source registration/release transitions. A three-operation provider allows lifecycle failure injection on Fedora. |
| [native.hpp](../../experiments/01a/native.hpp) and [windows.cpp](../../experiments/01a/windows.cpp) | Window inventory and identity, scoped WinEvent hooks, numeric API error formatting and metadata-only debug output. |
| [thumbnail.cpp](../../experiments/01a/thumbnail.cpp) | RAII ownership of HTHUMBNAIL; register, query source size, fit, submit opacity/visibility and release. Counts successful register/release calls and already-invalid handles separately. |
| [viewer.cpp](../../experiments/01a/viewer.cpp) | Native list, explicit selection, refresh, hide/show, resize/DPI handling, status and cleanup. Controls are children of the host and the preview rectangle is in the top-level destination's client coordinates. |
| [counter.cpp](../../experiments/01a/counter.cpp) | Independent predictable content, alternating stripe and tick number. Static, protected and tool-window modes are measurement/test fixtures. |
| [tests.cpp](../../experiments/01a/tests.cpp) | Portable geometry, eligibility and state-machine assertions that run in Release. |

Keeping all implementation under `experiments/01a/` makes it possible to replace the experiment after the results. A single concrete DWM backend is sufficient. The PoC does not select a production renderer, process architecture or workspace manager.

## Eligibility, identity and lifetime

1. Install an out-of-context destruction observer before taking the snapshot. Enumerate with EnumWindows. A candidate must still be a visible top-level HWND, external to the viewer, outside desktop/taskbar surfaces and uncloaked according to DwmGetWindowAttribute. Skip tool/no-activate windows and owned windows unless explicitly styled WS_EX_APPWINDOW. Conservative filtering can exclude legitimate palettes and dialogs. A packaged app is eligible through its ordinary top-level host if it satisfies these checks.
2. Obtain HWND, owning thread and process IDs, process creation time through a limited-query handle, and window class atom. Skip candidates when required metadata is inaccessible. The viewer displays their count and first operation/error code without identifying them. Recheck identity and eligibility before binding/updating; do not transfer selection across a refresh. A matching destroy event invalidates the row and selection even if the numeric HWND reappears. HWNDs have no public immutable lifetime token. Same-thread/same-class recreation before event delivery is a residual race to test.
3. Selection installs only source-thread location, show/hide, cloak/uncloak and minimize/restore event ranges. Restrict callbacks to the window object and self child; coalesce update messages before inspecting state. New windows appear on explicit refresh. A destroyed source never selects another app automatically.
4. Request a relationship with DwmRegisterThumbnail, read current dimensions with DwmQueryThumbnailSourceSize and submit an aspect-fit destination using DwmUpdateThumbnailProperties. Integer cross products choose the limiting axis and center the preview with at most pixel rounding. Source bounds here come from DWM. A resize updates the existing relationship. The viewer does not run a pixel or freshness sampler.
5. Withhold the preview for a minimized, inaccessible, explicitly restricted or unsuitable source. Re-evaluate on restore or visibility change. GetWindowDisplayAffinity has limited applicability, including a layered-window requirement; a failed query cannot certify capture permission. The protected fixture also has a dedicated class so the viewer deliberately withholds it. Windows retains enforcement for other content. Never retry a denial with an alternative capture mechanism. [Affinity contract](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowdisplayaffinity)
6. Hide, minimize the viewer, replace the selection or exit to release the DWM relationship. Failed query/update triggers cleanup; an unrecognized non-null handle (E_INVALIDARG) is counted separately as invalidated. Any other unregister failure preserves the error and triggers destination shutdown before another attachment. The destination HWND is destroyed at exit. On forced process death, application cleanup code cannot run; OS cleanup and remaining Explorer behavior are lab checks. WinEvent subscriptions and transient native handles have scoped owners. [Windows API dossier](../WINDOWS_APIS.md)

Captions are transient list labels in local memory. Diagnostic messages contain the API name and hexadecimal HRESULT or Win32 code. The UI shows lifetime counts and call timings. No persistent diagnostic file, user caption log, screenshot or startup registration is created.

## Build from a clean checkout on Windows 11 x64

Use an interactive standard-user account. The primary preset selects Visual Studio 17 2022 and x64. Run the following from the repository root in a fresh x64 PowerShell. [Installation and verified tool versions](../WINDOWS_DEVELOPMENT.md)

```powershell
& .\scripts\Enter-GWinNOMEDev.ps1
cmake --preset windows-x64-release
cmake --build --preset windows-x64-release
ctest --preset windows-x64-release
$bin = Resolve-Path .\out\windows-x64-release\bin
Start-Process "$bin\gwin-counter.exe"
Start-Process "$bin\gwin-preview.exe"
```

The alternative Ninja build uses its own tree and the console encoding verified with Spanish MSVC. [Ninja commands](../WINDOWS_DEVELOPMENT.md#compilar-y-probar)

The Ninja executables are in `out/ninja-x64/bin`. Record compiler, SDK and generator versions printed by the actual build. Native Linux CTest uses `cmake --preset fedora-release`, `cmake --build --preset fedora-release`, then `ctest --preset fedora-release`. That preset compiles the policy and tests only. A MinGW cross-build, if later authorized, could find some Win32 compile errors but cannot validate the MSVC/SDK combination, a composed desktop or physical presentation.

## Operate the viewer

Start a counter before opening the viewer, or click **Refresh list** afterwards. Select **Synthetic live counter** with its process number. Place source and viewer side by side. Observe both the numeral and the alternating stripe for at least three ticks. Resize the viewer and the source separately, including portrait dimensions. Use **Hide preview** and **Show preview** to release and re-register without moving the source. Refresh deliberately clears selection. Close each application with its normal close button. Each fixture is independent.

Launch other fixture modes with the same `$bin` from the build example:

```powershell
Start-Process "$bin\gwin-counter.exe" -ArgumentList '--static'
Start-Process "$bin\gwin-counter.exe" -ArgumentList '--tool'
Start-Process "$bin\gwin-counter.exe" -ArgumentList '--protected'
```

The tool fixture should be absent from the refreshed list. The protected process requests WDA_EXCLUDEFROMCAPTURE on its own window before showing it. If that call fails, it displays the Win32 error and exits. Record the fixture setup failure. The protected case checks that the viewer withholds a known restricted source. It cannot establish which third-party apps or graphics drivers enforce protection.

## Manual test record

Use synthetic contents and non-sensitive apps. For each run record date, project commit, OS edition/build/revision (`winver`), CPU/RAM/GPU/driver, monitor dimensions/DPI/refresh, power mode and Release toolchain. Record the two independent fields below for every applicable case. Leave untested fields **pending**.

| Field | Allowed observations |
|---|---|
| API / policy | Eligible or filtered, submitted, suspended/minimized, hidden, withheld restriction, unavailable or API error (operation/code). Copy registered/released/outstanding before and after. |
| Visual | Visible static, visibly updating, stale (source advances while destination remains unchanged), unavailable/blank, withheld by policy, or unverified. A static app cannot establish freshness. Black pixels alone cannot identify protection. |

| Trial | Action | Evidence to record |
|---|---|---|
| Ordinary and packaged | Select static counter, live counter, then e.g. Windows Settings. | Classification, observed content, original proportions. A skipped/denied app is a recorded limitation. |
| Covered | Cover the source with another ordinary window while leaving the destination visible, then uncover it. | Does the stripe keep changing? Did the source and destination agree after uncover? |
| Minimize / restore | Minimize the source manually, restore it without changing selection. Repeat on the viewer. | Minimized source/viewer withdrawals, counters, observed recovery and motion. No programmatic source restoration. |
| Maximize / resize | Maximize and restore the source, resize portrait/wide, resize the destination, move viewer across mixed DPI if available. | Stable aspect ratio, no overlap with controls, no new registration solely from viewer resize. |
| Source closure | Close selected counter while its thumbnail is visible. Immediately start another counter. | Relationship released, old source removed. Replacement requires refresh and user selection. |
| Ineligible / restricted | Run tool and protected modes, refresh, also try selecting the viewer itself. | Tool/viewer filtered, known restricted item withheld with zero outstanding; no alternate capture. |
| Repeated selection | Switch between two eligible counters and a restricted one. Click Refresh while active. | At most one relationship, correct new content, refresh returns to no selection. |
| 30 cycles | Show one live counter, hide and show 30 times, end hidden. | After each hide registered equals released with stable sources and zero invalidations; record starting/ending handle, USER/GDI, memory and outstanding counts. Distinguish plateau/caching from monotonic growth. |
| Exit / forced termination | Close viewer normally while preview active. Relaunch, select counter, end **only gwin-preview.exe** using Task Manager. | Viewer disappears, original app, taskbar, Start and Explorer still usable; relaunch and repeat. No in-process release count is available after a hard kill. |
| 1 / 5 / 10 / 20 windows | Start the required number of counter instances with synthetic content, refresh, sample each group, repeat same selection and hide/show sequence. Close fixtures afterwards. | Record eligible inventory alongside fixture count, init time from a fresh viewer launch for each fixture count, plus per-case outcome. Each run displays **one** thumbnail at most. |

Proposed row format: `run | case | fixture count | eligible count | API outcome/code | visual outcome | reg/release/outstanding | resource sample | Explorer check | notes`. Retain anonymous timings and counters only.

## Reproducible performance protocol

Measure on the owner's physical Windows 11 machine using Release without a debugger. Keep the same power settings, refresh rate, resolution, foreground app, fixture mix and measurement tools. Keep both the static and moving counter processes in the workload throughout the six states so the source timer's own CPU does not enter only one baseline. For a genuine stock-Windows reference also take a separate sample with all fixtures closed, labeled separately.

| State | Viewer and selection | Expected relationship count |
|---|---|---:|
| 1. Baseline | Fixtures present, viewer absent | 0 |
| 2. Idle | Viewer open after refresh, no selection | 0 |
| 3. Static visible | Select the --static fixture and observe unchanged content | 1 if registration succeeds |
| 4. Changing visible | Select the live fixture; observer confirms advancing stripe and number | 1 if registration succeeds |
| 5. Released | Hide the preview with viewer still running | 0 |
| 6. After exit | Close the viewer, keep fixtures and Explorer running | 0 |

Allow 30 seconds to settle per state and sample for 60 seconds at one-second intervals. Repeat at least five paired runs, alternate the order of static/live cases between runs and retain range/median, peaks and any sampling noise. Record these counters with the same sampling overhead in baseline and treatment:

- Use Performance Monitor's Process counters for the viewer, counter fixtures and the session's dwm.exe (match ID Process). Record % Processor Time and logical CPU count, Working Set - Private, Private Bytes, Working Set, Thread Count and Handle Count. For multi-instance counters, identify fixture PIDs and sum them separately. Divide raw process CPU % by logical processor count when reporting whole-machine utilization. Record memory in bytes and label any conversion.
- In Task Manager Details enable USER objects, GDI objects and Handles. Record before the first cycle, at cycle 15, after cycle 30 and after release. Record cumulative registered/released/outstanding from the viewer. Process handle count does not include every compositor allocation.
- Use GPU Engine utilization per PID/adapter where exposed. For DWM compare the same monitor/workload with and without the viewer and report observed deltas and variance. For unexplained stalls use WPR/WPA or GPUView if already available and authorized. DWM activity also includes every other visible surface. [Measurement definitions and caveats](../PERFORMANCE.md)
- **Init** uses a monotonic clock from entry to completion of control setup, first enumeration and initial synchronization. **Last register call** measures DwmRegisterThumbnail only. Both are in microseconds and exclude confirmation of presentation. The initial zero registration time means no call has been timed yet.
- Measure selection/Show input → first visible image and → first visibly changed tick separately. With the 500 ms fixture timer, time to the next distinct tick includes the source's tick phase. Use an external stopwatch and label observer uncertainty or a reviewed trace; mark sub-100 ms visual latency unverified when unavailable. Never infer fresh pixels or input-to-photon time from the internal timer.

## Observations, limits and next gate

| Verification | Initial record at 19ba847, before the developer's physical trials |
|---|---|
| Portable configure/build | Fedora 44 Workstation x86-64, GCC 16.2.1, GNU Make 4.4.1 and CMake 4.3.0. A clean Release configure and build succeeded. |
| CTest | Three suites passed: geometry (portrait, landscape, degenerate and large dimensions), eligibility, and lifecycle (30 synthetic cycles, repeated selection, cleanup and API failure injection). |
| Additional checks | GCC syntax check with warnings enabled passed for the portable policy/tests. An additional ASan/UBSan build could not link because the GCC ASan runtime library was missing. No sanitizer run or system installation occurred. |
| Windows x64 build and startup | Windows 11 Home 26200.9711, VS 2022 17.14.45, MSVC 19.44.35230 and SDK 10.0.26100.0. MSBuild and Ninja Release builds passed all three CTest suites. Both GUI executables from the preset opened responsive windows and closed normally as a standard user. |
| DWM and hardware evidence | All manual cases, visible updates, protected-source behavior, OS cleanup after process death, Explorer coexistence, CPU/RAM/GPU/USER/GDI data and physical latency remain pending. |

The portable checks support the geometry and transition logic. The next trial is to select the live fixture and compare the source and DWM preview on Windows 11. If registration succeeds but content is stale, record source show state, occlusion and API outcome before changing the design. If release counts diverge or Explorer becomes impaired, stop and investigate. Accept Phase 01A only after visible external content and updates, preserved proportions, safe unavailable cases, bounded resources across 30 cycles and normal Explorer behavior are documented. A subsequent 01B decision needs separate owner approval. Production composition, WGC, workspace management, process model and publication license remain open.
