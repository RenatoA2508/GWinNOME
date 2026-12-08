# ADR 0005 · Preview transport

**Status:** Proposed

## Context and alternatives

Eligible external windows need current content with minimal copying. Alternatives considered: DWM relationships, WGC textures, cached icon, output duplication.

## Decision proposed

DWM first, WGC only for justified visible cases, icon fallback.

## Rationale and trade-offs

DWM supplies rectangular live content without handing window pixels to the app.

| Benefit | Drawback |
|---|---|
| Lower pixel-handling burden and limited capture scope. | No arbitrary texture transforms or freshness guarantee. |

## Consequences and risks

Capability and lifecycle tracked per source/destination pair. Protected/minimized content or overlay/caption z-order fails.

## Pending validation

Probe protected fixtures, visible motion, hidden teardown and GPU cost.

## References

[Technical evidence and alternatives](../RENDERING.md) · [project constraints](../PROJECT_SCOPE.md)
