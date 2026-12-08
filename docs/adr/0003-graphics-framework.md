# ADR 0003 · Presentation framework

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

## References

[Technical evidence and alternatives](../TECH_STACK.md) · [project constraints](../PROJECT_SCOPE.md)
