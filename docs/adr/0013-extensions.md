# ADR 0013 · Extensibility boundary

**Status:** Proposed

Phase 04 implements internal typed contracts under D123. ABI and runtime decisions
remain part of the future proposal. [Core design](../experiments/PHASE_04_DESIGN.md).

## Context and alternatives

Owner wants future extensibility; early phases need no executable plugin runtime. Alternatives considered: Native DLL, declarative extension, isolated native process, scripting or Wasm.

## Decision proposed

Reserve typed events and commands, assess declarative contributions first, defer SDK and executable model.

## Rationale and trade-offs

No early fixed ABI or idle runtime cost.

| Benefit | Drawback |
|---|---|
| Smaller attack surface and testable interfaces. | Limits arbitrary customization at first. |

## Consequences and risks

Future permissions, version negotiation and quotas require validation. Third-party callback blocks shell or leaks private data.

## Pending validation

Phase 14 compare declarative and restricted-host examples with budgets.

## References

[Technical evidence and alternatives](../EXTENSIBILITY.md) · [project constraints](../PROJECT_SCOPE.md)
