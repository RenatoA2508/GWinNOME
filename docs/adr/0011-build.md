# ADR 0011 · Build system

**Status:** Accepted (01A–03 and Core)

D87 extended the build system to 03. D109 extends MSVC x64, CMake and CTest to GWinNOME Core. [Phase 03](../experiments/PHASE_03_OWNER_APPROVAL.md) · [Phase 04](../experiments/PHASE_04_OWNER_APPROVAL.md).

[D60](../experiments/PHASE_02_OWNER_APPROVAL.md) extends MSVC x64, CMake and CTest to the isolated render lab.

## Context and alternatives

Target Windows and portable core development from Fedora. Alternatives considered: CMake Presets, IDE-only MSBuild projects or Meson.

## Decision accepted for Phases 01A, 01B and 01C

Use CMake and MSVC targeting Windows 11 x86-64 for Phases 01A, 01B and 01C. The supplied Windows preset selects Visual Studio 2022 x64 to make the architecture explicit. Ninja is an authorized candidate in an x64 MSVC developer environment. The Linux preset uses the available native Make generator for portable tests.

## Rationale and trade-offs

One declarative entry point across local builds and CI.

| Benefit | Drawback |
|---|---|
| Toolchain traceability, IDE optional. | Presets need version/toolset maintenance. |

## Consequences and risks

Keep configure, build and test presets together. Local cache can mask missing SDK dependency.

## Validation

Windows Release builds passed with the VS 2022 x64 preset and Ninja. The experiment record also identifies the Fedora toolchain and its test results. [Windows toolchain](../WINDOWS_DEVELOPMENT.md) · [Experiment results](../experiments/PHASE_01A_NATIVE_PREVIEWS.md#observations-limits-and-next-gate)

[D30](../experiments/PHASE_01C_OWNER_APPROVAL.md) extends this experimental scope to 01C. C++/WinRT is limited to optional touchpad support. No external packages or production selection.

## References

[01B owner approval, D09](../experiments/PHASE_01B_OWNER_APPROVAL.md)

[Phase 01A experiment and validation record](../experiments/PHASE_01A_NATIVE_PREVIEWS.md)

[Technical evidence and alternatives](../DEVELOPMENT.md) · [project constraints](../PROJECT_SCOPE.md)

[D50](../experiments/PHASE_01D_OWNER_APPROVAL.md) extends this decision to the isolated 01D experiment. [Measured scope](../experiments/PHASE_01D_RESULTS.md).
