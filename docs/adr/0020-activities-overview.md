# ADR 0020 · Activities Overview Integration

**Status** Proposed. [Owner mandate](../experiments/PHASE_05_OWNER_APPROVAL.md) · [Design](../experiments/PHASE_05_DESIGN.md)

## Context and alternatives

ADR 0019 accredits the single-writer observational Core. A separate executable or independent Windows inventory would duplicate lifetime, identity and reconciliation logic. A synchronous provider would tie local input and exit to COM. A fully custom canvas would require a new accessible control tree. The 05.1 proposal uses the existing process, snapshot publication, native controls and shared own-surface drawing.

## Increment architecture

Portable projection, lifecycle, layout and spatial navigation depend on Core value types. A Win32 host owns native controls, scale conversion and graphics resources. App wires existing barriers, immutable publication, F5 and local surface commands. Win32, Direct2D and DirectWrite use the existing Windows SDK linkage. Membership is accepted only from correlated Core publications with appropriate freshness. Selection binds an observational token and carries zero authority over foreign windows.

05.2 adds a DWM boundary. The private source resolver checks the registered Core record and native fingerprint, then requires known `WDA_NONE` before showing a thumbnail. The existing Overview is the sole top-level destination. The aspect-fitted destination occupies a content pane independent of the footer, selected border and control hit targets. The bounded transport has at most 20 relationships and retains compatible registrations. Known invalidations retire relationships or quarantine the destination lifecycle after persistent failure. Default startup is the 05.1 placeholder path. [05.2 integration design](../experiments/PHASE_05_DESIGN.md#052--límite-de-integración)

## Evidence and risk

05.3 implements a UI-thread coordinator, a single portable projection and a set of Win32 hosts. Each host owns its native controls and renderer. A single DWM provider transfers its binding only after retirement, under a shared 60 s lease. Per-host models or DWM pools would fragment selection and revocation or raise the aggregate budget. One window spanning the virtual desktop would mix monitor placement and DPI responsibilities. Keep the ADR Proposed pending independent review, owner approval and physical coverage. [05.3 design](../experiments/PHASE_05_DESIGN.md#053--coordinación-en-el-hilo-de-interfaz) · [Protocol](../experiments/PHASE_05_03_TEST_PROTOCOL.md).

[Phase 04 closure](../experiments/PHASE_04_CLOSURE.md) supports reuse of the observational boundaries, including the limitations of logical COM withdrawal. Phase 05.1 adds bounded native control and graphics lifetimes, a single-monitor host, pagination and testable revocation. Windows Release and Debug each passed 23 directed tests. Remaining risks include label ambiguity, mixed-DPI behavior, accessibility announcements, real session transitions and resource costs. Renderer selection for the general product remains open. [05.1 results](../experiments/PHASE_05_01_RESULTS.md) · [05.1 validation](../experiments/PHASE_05_01_VALIDATION.md).

## Follow-up and acceptance

05.1 and [05.2](../experiments/PHASE_05_02_CLOSURE.md) are accepted within their tested limits. Specific optical and physical energy evidence remains open for experimental DWM. The owner separately authorized coordinated hosts in 05.3. ADR 0005 retains its historical experimental scope. External activation, restoration and close require separate gates. D22, D44, D25, D26, K09, K14, O12 and the general G12 REVIEW retain their prior scope. [05.2 validation](../experiments/PHASE_05_02_VALIDATION.md)

## Technical sources

Microsoft Learn consulted 2026-12-29 for the Windows SDK 10.0.26100 integration. The corresponding symbols are `OverviewHost::keyboard`, `OverviewHost::message`, `OverviewHost::open` and `workspace::Cards::paint` in the 05.1 implementation revision. [IsDialogMessageW](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-isdialogmessagew) · [WM_DPICHANGED](https://learn.microsoft.com/en-us/windows/win32/hidpi/wm-dpichanged) · [Button styles](https://learn.microsoft.com/en-us/windows/win32/controls/button-styles) · [SetActiveWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setactivewindow) · [ID2D1DCRenderTarget](https://learn.microsoft.com/en-us/windows/win32/api/d2d1/nn-d2d1-id2d1dcrendertarget).

05.2 consultation on 2026-12-29, SDK 10.0.26100, verified revision `043de1f`. `DwmPreviews::render` and `retire` use top-level relationships, source size and client destination geometry. An invalid registration handle on unregister is recorded separately from S_OK. `PreviewSource::verify` uses affinity as a conservative readback. The contract explicitly limits the scope of display-affinity protection. `display_on` distinguishes On, Dim and Off via the session display status notification. [Register](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmregisterthumbnail) · [Query size](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmquerythumbnailsourcesize) · [Update](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmupdatethumbnailproperties) · [Unregister](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmunregisterthumbnail) · [Display affinity](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowdisplayaffinity) · [Power setting GUIDs](https://learn.microsoft.com/en-us/windows/win32/power/power-setting-guids).
