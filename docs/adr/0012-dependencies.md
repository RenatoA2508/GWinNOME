# ADR 0012 · Dependency sourcing

**Status:** Proposed

## Context and alternatives

Every resident dependency affects distribution, memory and maintenance. Alternatives considered: SDK only, pinned vcpkg, Conan or vendored source.

## Decision proposed

SDK only at first; add one pinned resolver when a concrete dependency is justified.

## Rationale and trade-offs

Keeps build and compliance burden proportional to real needs.

| Benefit | Drawback |
|---|---|
| Small dependency graph and reproducible review. | Some standard features may require more local work. |

## Consequences and risks

Review license, update policy, binary footprint and source provenance per addition. Unpinned transitive dependency or unreviewed binary.

## Pending validation

Reproduce build from manifest/cache, audit shipped artifacts.

## References

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
