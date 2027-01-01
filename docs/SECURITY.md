# Security, recovery and ownership of side effects

Use the [handoff recovery procedure](AGENT_HANDOFF.md#riesgos-y-recuperación) to identify the applicable integrated route. Follow the [evidence policy](EVIDENCE_POLICY.md) for private logs, journals and audited results.

06.4 restricts Windows Search to filename metadata from the local profile scope. Files and settings topics provide no launch target. Diagnostics retain counts and durations. Drag gestures invalidate old launch admission and update only the organization model. [Design](experiments/PHASE_06_04_DESIGN.md).

06.3 stores organizational preferences under LocalAppData with bounded validation and a previous valid backup. It rejects concurrent changes at replacement and blocks writes to an unknown version. Launch approval, catalog generation and one-shot dispatch remain independent. [Design](experiments/PHASE_06_03_DESIGN.md).

06.2-D embeds the reviewed registry. Candidate approval requires an explicit native F9 gesture on the visible focused card and a separate gesture to launch. A refresh or grid dismissal withdraws candidate approval. Win32 and package providers revalidate before dispatch and preserve the G16 opt-in and standard-user scope. [Design](experiments/PHASE_06_02_D_DESIGN.md).

06.2-C binds the exact registered package and application to the launch permit. Package updates and withdrawals require a fresh descriptor generation. COM activation remains bounded by current-user registration and the opt-in G16 scope. D22 and D168 retain their policies for external windows. [Design](experiments/PHASE_06_02_C_DESIGN.md).

06.2-B limits the experimental Win32 route to admitted local profiles with verified installation, final path, publisher, ACL and standard-user manifest. Search and installed shortcuts stay observational. Windows policy and the residual Shell resolution interval still apply. [Policy](experiments/PHASE_06_02_B_DESIGN.md).

## Controlled launch · 06.2-A

D182–D187 grant fixture-only launch authority on the locally bound G16 experiment. The build and runtime opt-ins, visible selected identity, exact gesture, catalog generation, security context, single-consumption permit and target file checks all apply before dispatch. The target is a pinned local executable with `asInvoker`, `open` and an empty parameter string. The application’s recovery concerns its own instance. After native dispatch Windows may complete the request even if the grid or Inspector closes. The fixture has its own conventional exit. D22, D44, D154, D158, D166 and D168 keep their existing scopes. [Design and race boundaries](experiments/PHASE_06_02_A_DESIGN.md) · [Recovery](experiments/PHASE_06_02_A_MANUAL.md).

## Activation assessment · 05.4

The assessment grants no external authority. An observed session or power barrier revokes a pending intent before resource retirement. A new context requires a fresh explicit assessment. Existing safe mode and PID recovery remain available. The ring records signal, time, generations and aggregate resource state in opt-in local diagnostics. D22, D44, D153, D154 and D158 remain in effect. [Authority report](experiments/PHASE_05_04_AUTHORITY.md). 05.5-A carries forward causal D44 verification. A real executor requires verified barriers, independent review and specific operational authorization. [Mandate](experiments/PHASE_05_05_OWNER_MANDATE.md).

## Activities Overview · 05.3

All hosts and controls belong to the application UI thread. Local activation and focus transfer apply to those HWNDs. Core tokens carry observational selection only. Closing or revoking the session removes all hosts, cancels DWM checking and withdraws the single preview destination. A failed retirement leaves the transport quarantined. App keeps its session, power, safe-mode and independent PID recovery routes. [Design](experiments/PHASE_05_DESIGN.md#053--coordinación-en-el-hilo-de-interfaz).

## Dynamic Window Previews · 05.2

The standard startup keeps placeholders. The opt-in route uses observations from the existing ledger, verifies source identity, session, user, integrity, eligibility and known display affinity, and keeps tokens observational. DWM receives only a native source and an owned destination. The application retains no source pixels. Loss of eligibility, known session and power barriers, invalidation, or closing retires the relations. Persistent retirement failure hides and destroys the owned destination and quarantines the transport. D44 and the general G12 REVIEW continue to require physical energy validation. [05.2 protocol](experiments/PHASE_05_02_TEST_PROTOCOL.md) · [Recovery](experiments/PHASE_05_02_MANUAL.md).

## Activities Overview · 05.1

Local commands select cards, refresh Core or close an owned surface. Tokens carry observational identity and grant zero external authority. The host renders generic labels, geometry and states from Core with no external content collection. Existing session, power and topology barriers dismiss the surface, clear selection and require explicit reopening. Safe mode uses the existing manual-only inventory and Win32 graphics. Independent process recovery remains available through Inspector diagnostics and Task Manager. D22, D44 and general G12 REVIEW retain their scope. [Validation and limits](experiments/PHASE_05_01_VALIDATION.md) · [Recovery](experiments/PHASE_05_01_MANUAL.md).

## Core · Phase 04

Window inventory is read-only and metadata is restricted by session, user and integrity checks. The Inspector does not read foreign window titles or content. Logical IDs are observational. Lock, disconnect and power signals revoke jobs and remove rows from the UI. COM timeout is logical. A worker that remains blocked can keep the process alive with a responsive exit notice. Use the Windows recovery procedure for that exact instance. The Phase 04 acceptance keeps D22, D44 and the general G12 REVIEW in force. Its authority is limited to Level 1 observation as a standard user alongside Explorer and DWM. Windows controls real desktops. External mutation, capture, private integration, Explorer replacement and global hotkeys remain outside the accepted Core. Independent termination by PID is an emergency route with a different outcome from conventional exit. [Closure](experiments/PHASE_04_CLOSURE.md) · [Design](experiments/PHASE_04_DESIGN.md) · [Recovery](experiments/PHASE_04_MANUAL.md#recuperación-independiente).

Level 1 runs as the current standard user. Keep Explorer, DWM, UAC, Defender, access controls, protected desktops, system files and kernel intact. No drivers, DLL injection, permanent elevation or private calls to bypass denial. Prefer registered hotkeys, WinEvents and public desktop APIs to global hooks. Lock, UAC and protected/excluded content are owned by Windows. Stop capture and transient overlays on session change, and omit unavailable pixels. [Windows UI security](https://learn.microsoft.com/en-us/windows/win32/winauto/uiauto-securityoverview) · [capture limits](WINDOWS_APIS.md)

Basic functions work offline. No mandatory telemetry, remote requests or file-content crawler. Use bounded local diagnostic codes, timings, feature IDs and HRESULTs. Exclude key streams, raw titles, paths, SSIDs, notification text, pixels, tokens and personal identifiers from logs and exports. Consent is per capability, revocable. Notification or calendar denial leaves their native UI accessible. Protect per-user config/journal with user-scoped access, restrict extension capabilities, validate size/schema of imports, and treat upstream text and extension data as untrusted.

## Transaction and external recovery

1. Prefer additive surfaces and allow Explorer's native taskbar and overflow to stay reachable. Where auto-hide is desired, prefer a user-controlled Windows setting. Reversing an AppBar of our own means releasing its reservation on each affected monitor.
2. Before an optional operation that can hide or alter another window or shell preference, establish the recovery path first. Persist a bounded, atomically replaced, flushed undo record with session generation, target instance, original state, intended after-state and operation ID. Require sufficient identity data or skip mutation. Launch a same-user external guardian waiting on the process handle while such changes exist. Fail closed if journaling or guardian startup fails.
3. Record intent before applying. Read back after applying. After a crash in either interval, compare actual with expected old/new. If already old, clear entry. If still ours, undo once then verify. If changed by the user, Explorer restarted, HWND reused or ownership ambiguous, preserve current state and surface the conflict. Do not blindly set AlwaysOnTop, unminimize user-minimized apps or move windows based on saved HWND alone. Preserve normal placement and reproject inaccessible bounds after unplugging.
4. Provide a separately invokable recovery entry from Start/Task Manager's Run new task, using the installed signed binary in recovery-only mode (proposed option `--recover`). It must work with no renderer, no optional plugins, no network and corrupted UI settings. Provide a configurable, collision-tested emergency chord and a stock desktop entry. If UI hangs before exit, the external action disables startup/optional integrations and asks it to stop; confirm before terminating an unresponsive process.
5. Safe start (proposed `--safe-mode`) loads minimal defaults, skips private integrations, capture and third-party extensions. Validate schema before use, retain last good config, quarantine invalid imports. A bounded crash counter disables automatic restarts after repeated failures. The native desktop stays usable as the terminal state.
6. On graphics loss invalidate pending frames, release/recreate device-bound resources, back off and show static UI or withdraw. On Explorer restart discard old shell handles and renegotiate only own AppBars; never fight a newly chosen taskbar setting. On ordinary exit cancel commands, restore journaled changes, unregister input/AppBars, release capture and shut down. Uninstall must be able to invoke the same recovery, remove opt-in startup and owned data/shortcuts, and report unresolved entries. Offer explicit control over saved preferences.

## Undocumented contracts

An exception needs a public-API gap tied to a requirement, upstream provenance, exact tested architecture/build/servicing revision, independently tested ABI and lifetime, failure boundary, kill switch and capability fallback. Version checks alone cannot validate a vtable; querying an IID alone cannot prove layout compatibility. Use fail-closed recognition plus safe documented probes and qualification in a disposable VM. Never call guessed slots to discover support. Keep unknown builds disabled. A separate standard-user process can contain a client crash but cannot undo arbitrary Explorer corruption. Do not ship any exception without recovery and update tests, review and owner approval.

The D299 acquisition probe is opt-in and restricted to the exact bound G16 context. It validates effective registration and pinned binaries, requests local COM activation, and releases references in the isolated worker. Client identity and RPC locality are separate from server attribution. D301 replaces the two D295 reviews only for the audited C01–C03 read-only pilot in the standard local GWinLab session. The temporary D300 trace was denied by the standard token. The server instance remains unattributed and server-side failures can affect Explorer in the lab session even if the Job Object recovers the worker. [D299 evidence](experiments/PHASE_08_02_A_D299.md) · [D300–D301 audit](experiments/PHASE_08_02_A_D300_D301.md)

Test kill/hang after each journal step, disk full, invalid journal, user changes during recovery, concurrent recovery entry, monitor removal, handle reuse, denied permissions, login loops and rollback with no UI. Permit a single recovery writer per user/session and make repeated attempts idempotent. Level 2 additionally requires a known-good Explorer administrator account and a tested restoration path outside the custom shell. [Compatibility](COMPATIBILITY.md) · [test gates](TESTING.md)

## 01B observer

The observer refuses an elevated token and registers only for its own session. It reads window metadata without requesting captions, paths, content or process memory. Process creation time, native window handles and process/thread IDs stay out of observer exports. The optional [passive probe](../scripts/Test-GWinNOME01BApps.ps1) passes a short-lived PID and handle on the local command line. Omit it if local process command-line logging is unsuitable. The synthetic marker is a correlation aid, never an authorization or identity check. Review all local logs under the [evidence policy](experiments/evidence/01b/README.md).

## R2

An unqueryable process stays in inventory without a trusted identity. A late lifecycle event always revokes prior tokens. [Audit](experiments/PHASE_01B_WINDOW_EVENTS.md) checks foreign identity in memory only. Access denial does not justify elevation. The measurement collector requests temporary system and display availability during long trials and restores its previous thread flags in finally. It leaves the power plan, session locks and user-initiated sleep intact. Keep the interactive desktop supervised. [Physical test precautions](experiments/PHASE_01B_R2_MANUAL.md)

## 01C

[01C recovery](experiments/PHASE_01C_MANUAL.md) uses a standard token, a separate panel, local safe mode and OS termination. No keyboard stream, system preference writes, privileged helper or network. The observed session lock preserved manual pause, and explicit resume recovered registrations. The intended power barrier during Modern Standby still requires validation under D44 before these mechanisms can act on real windows. [Formal closure](experiments/PHASE_01C_CLOSURE.md). An owner-assigned Windows gesture survives process exit and requires manual restoration.

## 01D experimental boundary

Only the owned AppBar negotiates with Explorer. Confirm a disposable standard console session, working recovery channel and private journal before activation. The observer may terminate only the child it created via its retained process handle. Preserve conflicted state and stop on residual space or loss of native access. [Independent recovery](experiments/PHASE_01D_WINDOWS.md).

## 02 capture boundary

Only explicitly chosen, registered synthetic fixture HWNDs can enter the capture provider. WGC requires an active unlocked session, known affinity, live identity and a visible destination. Session barriers and hiding retire capture resources and require a new action. Indicators stay under Windows control. Pixel tests read only a generated offscreen buffer. The campaign can stop its own child by process handle. D22 and D44 retain their historical limits. [Design](experiments/PHASE_02_DESIGN.md) · [Recovery](experiments/PHASE_02_WINDOWS.md).

## Application catalog · 06.1

The catalog uses public read-only AppsFolder enumeration for the current user and icon-only image requests. Catalog identities have zero operation authority and never enter the Core window-token or D168 permit paths. Grid keyboard and pointer gestures affect local selection and favorites. Session and power barriers retire the grid, and safe mode disables access. A timed-out request loses publication rights while its physical Shell call may continue. The Inspector retains its independent PID recovery path. [D169–D174](experiments/PHASE_06_01_OWNER_MANDATE.md) · [ADR 0021](adr/0021-application-catalog.md).

## 07.2 · Owned AppBar and Windows recovery

The optional reservation requires an active standard-user console session, a recognized Explorer and a verified local journal. The owner thread lowers and hides the AppBar before withdrawal. The independent verifier compares all work areas, including secondary monitors. The recoverer serializes requests and may terminate only the recorded GWinNOME owner with explicit escalation, matching identity and confirmation. The Inspector, floating Top Bar and native desktop routes remain available as applicable. [Independent recovery](experiments/PHASE_07_02_RECOVERY.md).
