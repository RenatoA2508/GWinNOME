# ADR 0011 · Build system

**Status:** Proposed

## Context and alternatives

Target Windows and portable core development from Fedora. Alternatives considered: CMake Presets, IDE-only MSBuild projects or Meson.

## Decision proposed

CMake Presets, MSVC x64 and Ninja as primary generator.

## Rationale and trade-offs

One declarative entry point across local builds and CI.

| Benefit | Drawback |
|---|---|
| Toolchain traceability, IDE optional. | Presets need version/toolset maintenance. |

## Consequences and risks

Share validated presets once code exists. Local cache can mask missing SDK dependency.

## Pending validation

Clean Windows and Fedora portable builds with recorded tool versions.

## References

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)
