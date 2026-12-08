# ADR 0001 · Primary implementation language

**Status:** Accepted

## Context and alternatives

Native Windows integration and low overhead are owner priorities. Alternatives considered: C++, Rust and managed hosts.

## Decision accepted by the owner

Use C++ as the primary implementation language.

## Rationale and trade-offs

Owner selected it and Windows desktop contracts expose native C/COM interfaces.

| Benefit | Drawback |
|---|---|
| Direct SDK access and deterministic lifetimes. | Manual lifetime and error management require discipline. |

## Consequences and risks

Use RAII for Win32, COM and GPU resources. Keep frontend choice separate. Leaks or apartment misuse.

## Pending validation

Verify x64 MSVC build and leak-free teardown in Phase 01.

## References

[Technical evidence and alternatives](../TECH_STACK.md) · [project constraints](../PROJECT_SCOPE.md)
