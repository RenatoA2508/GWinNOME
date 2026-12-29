# ADR 0007 · Process boundaries

**Status:** Proposed

Phase 04 implements the monoprocess under D107 with a pumped STA for read-only
desktop membership. The review of the process boundary is tracked in [ADR 0019](0019-core-integration.md).

## Context and alternatives

An always-on shell has tight RAM and startup budgets; recovery must survive UI failure. Alternatives considered: Single process, per-module processes or companion with bounded helper roles.

## Decision proposed

One modular companion plus separately invokable recovery, guardian only during hazardous mutations.

## Rationale and trade-offs

Avoid IPC on normal event/render path and preserve independent undo.

| Benefit | Drawback |
|---|---|
| Fewer heaps and context switches. | Main process shares fate of built-in modules. |

## Consequences and risks

Private integrations and untrusted code require distinct isolation review. Helpers expand memory and IPC attack surface.

## Pending validation

Kill/hang UI and confirm offline external restoration; count all helper costs.

## References

[Technical evidence and alternatives](../ARCHITECTURE.md) · [project constraints](../PROJECT_SCOPE.md)

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
