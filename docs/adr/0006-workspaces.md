# ADR 0006 · Workspace backend

**Status:** Proposed

## Context and alternatives

GNOME dynamic desktops depend on compositor authority absent from public Windows APIs. Alternatives considered: A native, B own minimize/restore, C native observation and shell policy.

## Decision proposed

Start C with public current-desktop observations; gate all mutations by capability.

## Rationale and trade-offs

Retains actual Windows membership and native recovery while testing the largest fidelity gap.

| Benefit | Drawback |
|---|---|
| Low-impact baseline, progressive capabilities. | No public full topology/switch path. |

## Consequences and risks

Keep dynamic creation disabled until verified; no implicit B fallback. Private ABI churn or synthetic visibility stranding.

## Pending validation

Compare all three under Phase 03 kill/hotplug/rapid-switch tests.

## References

[Technical evidence and alternatives](../WORKSPACE_MANAGER.md) · [project constraints](../PROJECT_SCOPE.md)
