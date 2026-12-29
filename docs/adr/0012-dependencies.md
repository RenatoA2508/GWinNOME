# ADR 0012 · Dependency sourcing

**Status:** Accepted (01A–03 and Core)

D87 extended the stack to 03. D109 extends the standard-library and Windows SDK policy to GWinNOME Core. [Phase 03](../experiments/PHASE_03_OWNER_APPROVAL.md) · [Phase 04](../experiments/PHASE_04_OWNER_APPROVAL.md).

[D60–D64](../experiments/PHASE_02_OWNER_APPROVAL.md) authorize the C++ standard library and Windows SDK graphics APIs, including the SDK WinRT projection for WGC, in 02.

## Context and alternatives

Every resident dependency affects distribution, memory and maintenance. Alternatives considered: SDK only, pinned vcpkg, Conan or vendored source.

## Decision accepted for Phases 01A, 01B and 01C

Use the C++ standard library and Windows SDK facilities for Phases 01A, 01B and 01C. Portable tests require only the compiler and CMake/CTest. Package-manager selection for future dependencies remains open.

## Rationale and trade-offs

Keeps build and compliance burden proportional to real needs.

| Benefit | Drawback |
|---|---|
| Small dependency graph and reproducible review. | Some standard features may require more local work. |

## Consequences and risks

Review license, update policy, binary footprint and source provenance per addition. Unpinned transitive dependency or unreviewed binary.

## Validation

The Windows preset built in a new output tree. Inspection of the three AMD64 executables showed Windows and MSVC runtime imports. [Windows build record](../WINDOWS_DEVELOPMENT.md)

[D30](../experiments/PHASE_01C_OWNER_APPROVAL.md) extends this experimental scope to 01C. C++/WinRT is limited to optional touchpad support. No external packages or production selection.

## References

[01B owner approval, D09](../experiments/PHASE_01B_OWNER_APPROVAL.md)

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)

[D50](../experiments/PHASE_01D_OWNER_APPROVAL.md) extends this decision to the isolated 01D experiment. [Measured scope](../experiments/PHASE_01D_RESULTS.md).
