# ADR 0004 · Retained graphics composition

**Status:** Proposed

## Context and alternatives

Overview animates layout and text without moving real windows. Alternatives considered: D2D/DWrite with DComp, D3D11 scene, WinRT Composition or D3D12.

## Decision proposed

Retain visuals in DirectComposition, draw own content with D2D/DirectWrite, use D3D11/DXGI where needed.

## Rationale and trade-offs

OS composition can animate owned visual properties without a continuous app render loop.

| Benefit | Drawback |
|---|---|
| Hardware acceleration and change-driven commits. | Device loss and visual ordering need careful handling. |

## Consequences and risks

A shared adapter-matched device becomes a session resource. Mixed adapters or alpha composition add copies.

## Pending validation

Trace 60/120/144 Hz, reset and mixed-DPI destination clipping.

## Phase 02 evidence

[D61–D71](../experiments/PHASE_02_OWNER_APPROVAL.md) authorize a Direct2D HWND reference, a retained DirectComposition visual and separate thumbnail and capture variants. The comparison tests retained property changes independently of pixel updates, premultiplied BGRA, DWM order and optional WGC texture insertion. Windows.UI.Composition offers a documented retained visual layer with additional Win32 interop and dispatcher ownership. There is no qualified evidence that it solves DWM layer placement. Keep the microprobe conditional on a material limit and a testable improvement. [Results and open validation](../experiments/PHASE_02_RESULTS.md).

## References

[Technical evidence and alternatives](../RENDERING.md) · [project constraints](../PROJECT_SCOPE.md)

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
