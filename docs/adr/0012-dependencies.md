# ADR 0012 · Dependency sourcing

**Status:** Accepted (Phase 01A)

## Context and alternatives

Every resident dependency affects distribution, memory and maintenance. Alternatives considered: SDK only, pinned vcpkg, Conan or vendored source.

## Decision accepted for Phase 01A

Use the C++ standard library and Windows SDK facilities for Phase 01A. Portable tests require only the compiler and CMake/CTest. Package-manager selection for future dependencies remains open.

## Rationale and trade-offs

Keeps build and compliance burden proportional to real needs.

| Benefit | Drawback |
|---|---|
| Small dependency graph and reproducible review. | Some standard features may require more local work. |

## Consequences and risks

Review license, update policy, binary footprint and source provenance per addition. Unpinned transitive dependency or unreviewed binary.

## Pending validation

Verify a clean Windows SDK-only build and inspect the linked system libraries.

## References

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
