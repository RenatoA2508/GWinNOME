# ADR 0002 · C++ language standard

**Status:** Accepted (01A and 01B)

## Context and alternatives

Portability of pure policy to Fedora must coexist with stable MSVC builds. Alternatives considered: C++20 or C++23.

## Decision accepted for Phases 01A and 01B

Use C++20 for 01A and 01B executables and their portable tests. The owner authorized this language standard for the experiment.

## Rationale and trade-offs

Needed ownership, cancellation and value types fit C++20.

| Benefit | Drawback |
|---|---|
| Wider tested toolchain range. | Some C++23 library conveniences unavailable. |

## Consequences and risks

Pin toolset and verify each used library feature. Unnecessary polyfills or divergent ABI.

## Validation

The three portable suites passed with GCC on Fedora and MSVC on Windows x64. [Experiment results](../experiments/PHASE_01A_NATIVE_PREVIEWS.md#observations-limits-and-next-gate)

## References

[01B owner approval, D09](../experiments/PHASE_01B_OWNER_APPROVAL.md)

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
