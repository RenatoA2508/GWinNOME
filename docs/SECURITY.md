# Security, recovery and ownership of side effects

## Core · Phase 04

Window inventory is read-only and metadata is restricted by session, user and integrity checks. The Inspector does not read foreign window titles or content. Logical IDs are observational. Lock, disconnect and power signals revoke jobs and remove rows from the UI. COM timeout is logical. A worker that remains blocked can keep the process alive with a responsive exit notice. Use the Windows recovery procedure for that exact instance. D22, D44 and historical REVIEW general of G12 remain in force. [Design](experiments/PHASE_04_DESIGN.md) · [Recovery](experiments/PHASE_04_MANUAL.md#recuperación-independiente).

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
