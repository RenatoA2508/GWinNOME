# ADR 0020 · Activities Overview Integration

**Status** Proposed. [Owner mandate](../experiments/PHASE_05_OWNER_APPROVAL.md) · [Design](../experiments/PHASE_05_DESIGN.md)

## Context and alternatives

ADR 0019 accredits the single-writer observational Core. A separate executable or independent Windows inventory would duplicate lifetime, identity and reconciliation logic. A synchronous provider would tie local input and exit to COM. A fully custom canvas would require a new accessible control tree. The 05.1 proposal uses the existing process, snapshot publication, native controls and shared own-surface drawing.

## Increment architecture

Portable projection, lifecycle, layout and spatial navigation depend on Core value types. A Win32 host owns native controls, scale conversion and graphics resources. App wires existing barriers, immutable publication, F5 and local surface commands. Win32, Direct2D and DirectWrite use the existing Windows SDK linkage. Membership is accepted only from correlated Core publications with appropriate freshness. Selection binds an observational token and carries zero authority over foreign windows.

## Evidence and risk

[Phase 04 closure](../experiments/PHASE_04_CLOSURE.md) supports reuse of the observational boundaries, including the limitations of logical COM withdrawal. Phase 05.1 adds bounded native control and graphics lifetimes, a single-monitor host, pagination and testable revocation. Windows Release and Debug each passed 23 directed tests. Remaining risks include label ambiguity, mixed-DPI behavior, accessibility announcements, real session transitions and resource costs. Renderer selection for the general product remains open. [05.1 results](../experiments/PHASE_05_01_RESULTS.md) · [05.1 validation](../experiments/PHASE_05_01_VALIDATION.md).

## Follow-up and acceptance

DWM sources, previews and concurrent monitor hosts require later increment mandates. External activation, restoration and close require separate authorization gates. Evaluate results against the directed O01–O12 protocol, owner demonstration and independent audit before proposing acceptance. D22, D44, D25, D26, K09, K14 and the general G12 REVIEW retain their prior scope.

## Technical sources

Microsoft Learn consulted 2026-12-29 for the Windows SDK 10.0.26100 integration. The corresponding symbols are `OverviewHost::keyboard`, `OverviewHost::message`, `OverviewHost::open` and `workspace::Cards::paint` in the 05.1 implementation revision. [IsDialogMessageW](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-isdialogmessagew) · [WM_DPICHANGED](https://learn.microsoft.com/en-us/windows/win32/hidpi/wm-dpichanged) · [Button styles](https://learn.microsoft.com/en-us/windows/win32/controls/button-styles) · [SetActiveWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setactivewindow) · [ID2D1DCRenderTarget](https://learn.microsoft.com/en-us/windows/win32/api/d2d1/nn-d2d1-id2d1dcrendertarget).
