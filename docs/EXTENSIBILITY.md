# Extension boundary

Core exposes internal typed observation, request correlation, snapshot and intent contracts to its own adapters and Inspector. ABI and plugin runtimes remain outside Phase 04. ADR 0013 stays Proposed. [D123, D127](experiments/PHASE_04_OWNER_APPROVAL.md).

Reserve a logical registry for first-party features and named, typed events. No SDK, ABI commitment, plugin loader or third-party execution in early phases. Early UI should call the same narrow command interfaces that future clients might request. Keeping commands explicit also makes recovery and tests tractable.

| Option | Strength | Cost and failure mode | Decision trigger |
|---|---|---|---|
| Declarative themes/layouts/actions | Validate schema, low startup cost, easy disable, no general execution | Limited behavior, resource paths/size can still exhaust memory | First candidate for colors, menu contributions and simple status items. |
| Native in-process DLL | Minimal call overhead, full platform access | Native crash, ABI mismatch or malicious code compromises entire shell; unloading callbacks is hard | Restrict to built-in trusted code if ever needed. |
| Isolated native process | Crash containment and independent toolchains | Additional process/IPC cost. Same-user process can still access files and windows unless restricted | Only with OS sandbox/ACLs, quotas, authenticated per-session IPC, measured budget. |
| Embedded scripting | Fast iteration and flexible behavior | VM footprint, runaway handlers, host bindings become attack surface | Consider only with execution limits and explicit capability model, preferably outside shell. |
| WebAssembly | Linear-memory isolation, narrow host imports, deterministic budgets possible | Runtime/JIT/compilation memory, host vulnerabilities and resource exhaustion; WASI capabilities need restriction | Evaluate sandbox, fuel/interruption and cold-start on target when real use case exists. [Wasmtime security](https://docs.wasmtime.dev/security.html) |

A proposed manifest declares identity, semantic API major/minor range, action surfaces, en/es labels and explicit requested permissions. Examples are reading aggregate window counts, adding one menu action or invoking a user-confirmed launch. No ambient HWNDs, keystrokes, capture pixels, notification bodies, native handles, filesystem, network or recovery controls. Keep subscribed events coarse and bounded (workspace changed, capability changed, theme changed); coalesce bursts. Version event payloads, add optional fields compatibly, reject unknown majors and show a clear disabled reason after upgrade.

Validate resource sizes, paths and schema before activation. Each subscription and UI contribution has a revocable lifetime. On disable or crash remove registrations, revoke handles, discard stale responses and restore base UI. Limit CPU time, memory, message size and outstanding events per extension. Safe mode excludes all extensions. Verify no extension can block the UI, bypass user consent or persist shell mutations. Phase 14 should compare a declarative example against an isolated implementation before selecting any executable extension model.
