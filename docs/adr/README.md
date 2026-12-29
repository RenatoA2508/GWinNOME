# Architectural decision records

Accepted records reflect explicit owner instructions. Proposed records guide experiments and require owner approval before becoming project commitments. Rejected records retain the reason an alternative was declined. Superseded records link the replacement and preserve the original decision history.

| ID | Topic | Status |
|---|---|---|
| 0001 | [Primary implementation language](0001-language.md) | Accepted |
| 0002 | [C++ language standard](0002-standard.md) | Accepted (01A–03 and Core) |
| 0003 | [Presentation framework](0003-graphics-framework.md) | Proposed |
| 0004 | [Retained graphics composition](0004-composition.md) | Proposed |
| 0005 | [Preview transport](0005-previews.md) | Accepted · eligible sources in [tested 01A scope](../experiments/PHASE_01A_CLOSURE.md) |
| 0006 | [Workspace backend](0006-workspaces.md) | Accepted · [Phase 03 public observation and synthetic policy only](../experiments/PHASE_03_CLOSURE.md#adr-y-reutilización) |
| 0007 | [Process boundaries](0007-processes.md) | Proposed |
| 0008 | [Concurrency and event ownership](0008-concurrency.md) | Proposed · [01B trial authorized](../experiments/PHASE_01B_OWNER_APPROVAL.md), [initial results](../experiments/PHASE_01B_RESULTS.md) · [R2](../experiments/PHASE_01B_R2_RESULTS.md) |
| 0009 | [Companion before alternate shell](0009-windows-integration.md) | Accepted |
| 0010 | [Undocumented Windows contracts](0010-private-apis.md) | Accepted |
| 0011 | [Build system](0011-build.md) | Accepted (01A–03 and Core) |
| 0012 | [Dependency sourcing](0012-dependencies.md) | Accepted (01A–03 and Core) |
| 0013 | [Extensibility boundary](0013-extensions.md) | Proposed |
| 0014 | [Publication license](0014-licensing.md) | Proposed |
| 0015 | [Performance budgets](0015-performance.md) | Proposed |
| 0016 | [Incremental window observation](0016-incremental-observation.md) | Accepted · validated read-only [01B experiment](../experiments/PHASE_01B_CLOSURE.md) only |
| 0017 | [Keyboard and gestures](0017-keyboard-gestures.md) | Accepted · validated [01C experimental architecture](../experiments/PHASE_01C_CLOSURE.md) only |
| 0018 | [Reversible Explorer Integration](0018-reversible-explorer-integration.md) | Accepted · validated [01D experimental architecture](../experiments/PHASE_01D_CLOSURE.md) only |
| 0019 | [Core integration boundaries](0019-core-integration.md) | Proposed · implementation authorized for Phase 04 |

[Phase 02 formal closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental graphics priorities and maintains the status and scope in this index.

[01B final review](../experiments/PHASE_01B_FINAL_VALIDATION.md) · [Owner decisions](../experiments/PHASE_01B_OWNER_APPROVAL.md). On 2026-12-13 D23 accepted 0016 within 01B only. Records 0007, 0008 and 0015 remain Proposed. The scope of 0005 is unchanged.
