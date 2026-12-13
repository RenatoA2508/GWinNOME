# ADR 0012 · Dependency sourcing

**Status:** Accepted (01A and 01B)

## Context and alternatives

Every resident dependency affects distribution, memory and maintenance. Alternatives considered: SDK only, pinned vcpkg, Conan or vendored source.

## Decision accepted for Phases 01A and 01B

Use the C++ standard library and Windows SDK facilities for Phases 01A and 01B. Portable tests require only the compiler and CMake/CTest. Package-manager selection for future dependencies remains open.

## Rationale and trade-offs

Keeps build and compliance burden proportional to real needs.

| Benefit | Drawback |
|---|---|
| Small dependency graph and reproducible review. | Some standard features may require more local work. |

## Consequences and risks

Review license, update policy, binary footprint and source provenance per addition. Unpinned transitive dependency or unreviewed binary.

## Validation

The Windows preset built in a new output tree. Inspection of the three AMD64 executables showed Windows and MSVC runtime imports. [Windows build record](../WINDOWS_DEVELOPMENT.md)

## References

[01B owner approval, D09](../experiments/PHASE_01B_OWNER_APPROVAL.md)

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
