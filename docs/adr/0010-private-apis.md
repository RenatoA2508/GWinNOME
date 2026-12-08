# ADR 0010 · Undocumented Windows contracts

**Status:** Accepted

## Context and alternatives

Some desired behavior has no public control surface. Owner permits strictly qualified exceptions. Alternatives considered: Exclude all private APIs, unrestricted use or isolated optional exceptions.

## Decision accepted by the owner

Only justified, isolated, recoverable and disableable exceptions. No specific private adapter is approved.

## Rationale and trade-offs

Bounds damage from unsupported integration and respects Windows security.

| Benefit | Drawback |
|---|---|
| Public baseline remains useful after updates. | Ongoing servicing and rollback tests. |

## Consequences and risks

Record gap, capability probe, known ABI, fallback and opt-out before use. An IID may survive an incompatible vtable change.

## Pending validation

Disposable lab and post-update recovery evidence for every future exception.

## References

[Technical evidence and alternatives](../SECURITY.md) · [project constraints](../PROJECT_SCOPE.md)
