# ADR 0006 · Workspace backend

**Status:** Proposed

## Context and alternatives

GNOME dynamic desktops depend on compositor authority absent from public Windows APIs. Alternatives considered: A native, B own minimize/restore, C native observation and shell policy.

## Decision proposed

Phase 03 evaluates C with the two public query methods of `IVirtualDesktopManager`. Windows owns native membership and topology. Workspace Explorer models partial groups and local selection. The dynamic policy runs on synthetic data. D81–D96 authorize this experiment and reserve backend acceptance to Renato. [Owner approval](../experiments/PHASE_03_OWNER_APPROVAL.md) · [Design](../experiments/PHASE_03_DESIGN.md).

## Rationale and trade-offs

Retains actual Windows membership and native recovery while testing the largest fidelity gap.

| Benefit | Drawback |
|---|---|
| Low-impact baseline, progressive capabilities. | No public full topology/switch path. |

## Consequences and risks

Native creation, switching, removal, window mutations and private adapters are excluded. A supplies the public native baseline. B remains a comparison of policy and owned fixtures. D22 and D44 continue to gate external operations. The observation model must preserve unavailable, restricted, stale and inconsistent states.

## Pending validation

Review W01–W08, physical Task View and session coverage, and per-build capabilities. Future mutation tests would require separate authorization and independently verified restoration. [Validation](../experiments/PHASE_03_VALIDATION.md).

## References

[Technical evidence and alternatives](../WORKSPACE_MANAGER.md) · [project constraints](../PROJECT_SCOPE.md)
