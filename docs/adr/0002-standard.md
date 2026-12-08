# ADR 0002 · C++ language standard

**Status:** Proposed

## Context and alternatives

Portability of pure policy to Fedora must coexist with stable MSVC builds. Alternatives considered: C++20 or C++23.

## Decision proposed

Start with C++20.

## Rationale and trade-offs

Needed ownership, cancellation and value types fit C++20.

| Benefit | Drawback |
|---|---|
| Wider tested toolchain range. | Some C++23 library conveniences unavailable. |

## Consequences and risks

Pin toolset and verify each used library feature. Unnecessary polyfills or divergent ABI.

## Pending validation

Compile portable fixtures with MSVC and Fedora compiler.

## References

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
