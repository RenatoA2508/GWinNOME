# ADR 0002 · C++ language standard

**Status:** Accepted (01A–03 and Core)

D87 extended the stack to 03. D109 extends C++20 to GWinNOME Core. [Phase 03](../experiments/PHASE_03_OWNER_APPROVAL.md) · [Phase 04](../experiments/PHASE_04_OWNER_APPROVAL.md).

[D60](../experiments/PHASE_02_OWNER_APPROVAL.md) extends C++20 to the isolated render lab.

## Context and alternatives

Portability of pure policy to Fedora must coexist with stable MSVC builds. Alternatives considered: C++20 or C++23.

## Decision accepted for Phases 01A, 01B and 01C

Use C++20 for 01A, 01B and 01C executables and their portable tests. The owner authorized this language standard for the experiment.

## Rationale and trade-offs

Needed ownership, cancellation and value types fit C++20.

| Benefit | Drawback |
|---|---|
| Wider tested toolchain range. | Some C++23 library conveniences unavailable. |

## Consequences and risks

Pin toolset and verify each used library feature. Unnecessary polyfills or divergent ABI.

## Validation

The three portable suites passed with GCC on Fedora and MSVC on Windows x64. [Experiment results](../experiments/PHASE_01A_NATIVE_PREVIEWS.md#observations-limits-and-next-gate)

[D30](../experiments/PHASE_01C_OWNER_APPROVAL.md) extends this experimental scope to 01C. C++/WinRT is limited to optional touchpad support. No external packages or production selection.

## References

[01B owner approval, D09](../experiments/PHASE_01B_OWNER_APPROVAL.md)

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)

[D50](../experiments/PHASE_01D_OWNER_APPROVAL.md) extends this decision to the isolated 01D experiment. [Measured scope](../experiments/PHASE_01D_RESULTS.md).
