# ADR 0003 · Presentation framework

D119 authorizes Win32 and Direct2D/DirectWrite with native fallback for the Session Inspector. A final Overview renderer remains an open proposal. [Phase 04](../experiments/PHASE_04_OWNER_APPROVAL.md).

**Status:** Proposed

## Context and alternatives

Persistent chrome must fit a tight idle budget and expose accessibility. Alternatives considered: Native Win32 surfaces, WinUI 3, Qt Quick, web widgets or hybrid.

## Decision proposed

Own Win32 surfaces for the shell, defer optional WinUI settings.

## Rationale and trade-offs

Separates persistent hot path from infrequent forms.

| Benefit | Drawback |
|---|---|
| Tight surface and lifecycle control. | UIA, IME and keyboard require explicit engineering. |

## Consequences and risks

One visual specification across presentation surfaces. Custom UI may miss accessibility or budget gates.

## Pending validation

Compare idle memory, Narrator navigation, DPI and cold start.

## Phase 02 evidence

[D59–D62](../experiments/PHASE_02_OWNER_APPROVAL.md) authorize native Win32 controls and Direct2D/DirectWrite for the comparison. The isolated laboratory includes the ordinary Win32 exit and fallback independent of the graphics device. The [results](../experiments/PHASE_02_RESULTS.md) record tested accessibility and DPI scope. WinUI 3, Qt Quick and web frameworks remain documentary comparisons. Production framework selection remains open.

## References

[Technical evidence and alternatives](../TECH_STACK.md) · [project constraints](../PROJECT_SCOPE.md)

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
