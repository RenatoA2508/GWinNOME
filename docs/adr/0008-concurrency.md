# ADR 0008 · Concurrency and event ownership

**Status:** Proposed

Phase 04 implements the single writer and the bounded worker under D110–D114.
[Integrated validation](../experiments/PHASE_04_VALIDATION.md).

[D06](../experiments/PHASE_01B_OWNER_APPROVAL.md) authorizes the single writer, message loop and justified bounded workers for experimental 01B only. Production topology remains open.

## Context and alternatives

Callbacks, STA COM and graphics lifetimes interact with foreground latency. Alternatives considered: Single blocking loop, one worker per module or pumped writer plus bounded workers.

## Decision proposed

One UI STA/state writer, coalesced queue, on-demand workers and serialized GPU access.

## Rationale and trade-offs

Makes causality and release order testable.

| Benefit | Drawback |
|---|---|
| Few threads in idle state and predictable model updates. | Long-running synchronous handlers can stall UI. |

## Consequences and risks

Workers return value data with generation and cancellation. Reentrancy, stale results and event overflow.

## Pending validation

Test storms, cancellation, COM marshalling and UI delays in ETW.

## References

[Technical evidence and alternatives](../ARCHITECTURE.md) · [project constraints](../PROJECT_SCOPE.md)

[01B implementation and limits](../experiments/PHASE_01B_WINDOW_EVENTS.md) · [Validation protocol](../experiments/PHASE_01B_TEST_PROTOCOL.md). This experiment has one application writer, no additional application workers, and no COM requirement. A full inventory per batch trades throughput for readback simplicity. Revisit worker isolation only if traces justify it.

[R2](0016-incremental-observation.md) tests a bounded second intake and local owner groups within the same writer. The full read per batch describes R1. Production concurrency remains open.

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
