# ADR 0005 · Preview transport

**Status:** Proposed

## Context and alternatives

Eligible external windows need current content with minimal copying. Alternatives considered: DWM relationships, WGC textures, cached icon, output duplication.

## Decision proposed

DWM Thumbnails is the leading candidate for dynamic window previews, subject to scalability, security, composition, performance and functional validation. WGC and DirectComposition remain complementary candidates. The experimental viewer uses a text placeholder for protected, unknown-affinity and ordinarily minimized sources.

## Rationale and trade-offs

DWM supplies rectangular live content without handing window pixels to the app.

| Benefit | Drawback |
|---|---|
| Lower pixel-handling burden and limited capture scope. | No arbitrary texture transforms or freshness guarantee. |

## Consequences and risks

Capability and lifecycle tracked per source/destination pair. Protected/minimized content or overlay/caption z-order fails.

The owner authorized DWM Thumbnails for the [Phase 01A experiment](../experiments/PHASE_01A_NATIVE_PREVIEWS.md). Production transport, WGC and graphics composition remain proposals.

## Pending validation

The developer observed single-source motion, occlusion and basic recovery. The second iteration verifies fixture affinity readback, conservative withholding and up to 20 simultaneous registrations. Physical motion per tile, first image, minimized presentation, repeated GPU cost and layer composition remain acceptance gates. [Consolidated evidence](../experiments/PHASE_01A_RESULTS.md) · [A09 protocol](../experiments/PHASE_01A_SCALING.md)

## References

[Technical evidence and alternatives](../RENDERING.md) · [project constraints](../PROJECT_SCOPE.md)
