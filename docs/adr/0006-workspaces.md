# ADR 0006 · Workspace backend

**Status:** Accepted · Phase 03 experimental scope only

D114 and D117 authorize an independent read-only adaptation in Core. See the
[Core design](../experiments/PHASE_04_DESIGN.md) and [approval](../experiments/PHASE_04_OWNER_APPROVAL.md).

## Context and alternatives

GNOME dynamic desktops depend on compositor authority absent from public Windows APIs. Alternatives considered: A native, B own minimize/restore, C native observation and shell policy.

## Accepted decision

D98 accepts alternative C as the Phase 03 experimental baseline. Observation uses the public `IsWindowOnCurrentVirtualDesktop` and `GetWindowDesktopId` queries of `IVirtualDesktopManager`. Windows retains authority over real desktops and native membership. Workspace Explorer keeps independent logical identity, partial grouping, explicit uncertainty, generation-based invalidation and local selection. Dynamic policy runs on synthetic data. The observer has read authority only. [Owner approval](../experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) · [Design](../experiments/PHASE_03_DESIGN.md).

## Rationale and trade-offs

Retains actual Windows membership and native recovery while testing the largest fidelity gap.

| Benefit | Drawback |
|---|---|
| Low-impact baseline, progressive capabilities. | No public full topology/switch path. |

## Consequences and risks

The production backend, programmatic creation, removal or switching of real desktops, moving external windows, minimizing, restoring or hiding external windows, private COM integration, and WGC capture are outside the accepted scope. A remains the native reference. B remains a documentary and experimental comparison within the prior limits for policy and owned fixtures. D22 and D44 continue to gate external operations. The model preserves unavailable, restricted, stale and inconsistent states. Incomplete GUID grouping and F5 after suspend are accepted limitations.

## Evidence and remaining boundaries

The independent audit reviewed the implementation, W01–W08, physical Task View and session coverage, and per-build capabilities. Production readiness and other Windows builds remain outside this decision. Future mutation tests require separate authorization and independently verified restoration. D79 and D103 govern any further investigation. [Validation](../experiments/PHASE_03_VALIDATION.md) · [Formal closure](../experiments/PHASE_03_CLOSURE.md).

## References

[Technical evidence and alternatives](../WORKSPACE_MANAGER.md) · [project constraints](../PROJECT_SCOPE.md)
