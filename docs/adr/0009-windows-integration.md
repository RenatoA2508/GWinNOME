# ADR 0009 · Companion before alternate shell

**Status:** Accepted

## Context and alternatives

Owner requires a reversible Level 1 on Windows 11 x64. Alternatives considered: Companion, immediately replace Explorer, or replace DWM.

## Decision accepted by the owner

Keep Explorer and DWM active; future Level 2 is conditional.

## Rationale and trade-offs

Provides conventional desktop access while validating integrations.

| Benefit | Drawback |
|---|---|
| Reversible and usable on more editions. | Reserved shortcuts, tray and work areas are shared with Windows. |

## Consequences and risks

Shell Launcher evaluation is a distinct future gate. Overlap and focus conflicts on restart.

## Pending validation

Verify native UI remains reachable and edition restrictions before Level 2.

## References

[Technical evidence and alternatives](../COMPATIBILITY.md) · [project constraints](../PROJECT_SCOPE.md)
