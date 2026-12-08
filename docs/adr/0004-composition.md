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

## References

[Technical evidence and alternatives](../RENDERING.md) · [project constraints](../PROJECT_SCOPE.md)
