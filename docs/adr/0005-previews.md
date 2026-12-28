# ADR 0005 · Preview transport

**Status:** Accepted (limited scope, 2026-12-12)

## Context and alternatives

Eligible external windows need current content with minimal copying. Alternatives considered: DWM relationships, WGC textures, cached icon, output duplication.

## Decision accepted under D03

The owner accepts DWM Thumbnails as the primary dynamic preview mechanism for eligible windows within the validated scope. See exceptions in the [01A acceptance review](../experiments/PHASE_01A_CLOSURE.md). Use a placeholder or icon when a card remains for an unavailable, ineligible, protected or unknown source. Ordinary minimization suspends the relationship. The comparative retention probe froze until restore and confers no production permission to retain content.

## Rationale and trade-offs

DWM supplies rectangular live content without handing window pixels to the app.

| Benefit | Drawback |
|---|---|
| Lower pixel-handling burden and limited capture scope. | No arbitrary texture transforms or freshness guarantee. |

## Consequences and risks

Track capability and lifetime per source/destination pair. Separate inventory, identity, lifecycle state, eligibility and event delivery from preview providers and presentation. Conservative affinity checks can exclude ordinary applications. Stop on protection or uncertainty. WGC remains a complementary candidate for permitted cases where DWM is insufficient. Never retry a restriction through capture.

The owner authorized the [01A experiment](../experiments/PHASE_01A_NATIVE_PREVIEWS.md). DirectComposition remains a Phase 02 candidate for layers, motion and transforms. [Framework](0003-graphics-framework.md) and [composition](0004-composition.md) decisions remain open.

## Pending validation

On 2026-12-12 the [evidence review](../experiments/evidence/01a/README.md) confirmed 108 balanced relationships in 36 synthetic trials and 20,000 in a separate automated run. The developer observed 20 moving tiles, safe fixture handling in R2 and Explorer recovery. With 20 previews the mean paired DWM increments were 0.168 CPU and 0.950 busiest-engine percentage points. Native relationships avoid implementing a capture pipeline for these rectangles.

Track the [protocol and first-image gaps](../experiments/PHASE_01A_CLOSURE.md) in Phase 02. Test initial minimized binding, extended retention, real applications, layer ordering, display cadence and graphics memory before extending scope. Preserve the [historical findings](../experiments/PHASE_01A_RESULTS.md) and [R2 protocol](../experiments/PHASE_01A_SCALING.md).

## References

[Technical evidence and alternatives](../RENDERING.md) · [project constraints](../PROJECT_SCOPE.md)

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
