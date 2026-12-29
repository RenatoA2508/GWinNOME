# ADR 0015 · Performance budgets

**Status:** Proposed

D126 preserves the existing targets and requires measurements before introducing
significant complexity. [Phase 04 results](../experiments/PHASE_04_RESULTS.md).

## Context and alternatives

Owner supplied aspirational targets for hardware with limited Windows performance. Alternatives considered: Single absolute target, relative baseline alone or both plus scenario-specific graphics counters.

## Decision proposed

Use supplied RAM/CPU/frame/response targets alongside matched baseline and process-tree accounting.

## Rationale and trade-offs

Shared DWM/GPU costs and hidden helpers matter to the user.

| Benefit | Drawback |
|---|---|
| Repeatable and exposes regressions across quality profiles. | Physical test matrix is expensive; high refresh conditional. |

## Consequences and risks

Budgets may change only after traces and owner review. FPS averages hide stalls, private bytes omit GPU pools.

## Pending validation

Collect baseline, p95/p99 intervals, power and memory in Phase 01/02.

## References

[Technical evidence and alternatives](../PERFORMANCE.md) · [project constraints](../PROJECT_SCOPE.md)

[D10](../experiments/PHASE_01B_OWNER_APPROVAL.md) sets separate [experimental acceptance targets](../experiments/PHASE_01B_TEST_PROTOCOL.md). The product budgets in this ADR are unchanged.

[D16 and R2 results](../experiments/PHASE_01B_R2_RESULTS.md) preserve the original experimental budgets without exceptions. No production threshold has been approved here.

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
