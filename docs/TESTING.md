# Verification strategy

Use the [agent handoff](AGENT_HANDOFF.md#compilar-y-comprobar) for current build and test commands and the [evidence policy](EVIDENCE_POLICY.md) for classifications, custody and independent audit. The matrix below also retains Phase 00 coverage plans. Execution and acceptance depend on the applicable mandate and recorded oracles.

07.1 and 07.2 use directed tests of the companion surfaces, isolated AppBar policy and Windows recovery, with physical cases documented separately. [07.1-B matrix](experiments/PHASE_07_01_B_RESULTS.md) · [07.2 matrix and reproduction](experiments/PHASE_07_02_RESULTS.md).

06.4 uses controlled fixtures for Windows Search and native tests for status classification, query withdrawal, internal drag, restart and the existing launch gate. The physical walkthrough is a separate owner gate. [Results](experiments/PHASE_06_04_RESULTS.md).

06.3 verifies text input, organization, restart and corruption recovery through the native bank and uses a fresh isolated preferences directory per automated case. [Results](experiments/PHASE_06_03_RESULTS.md) · [Supervised walkthrough](experiments/PHASE_06_03_MANUAL.md).

06.2-D exercises bounded registry parsing, provider isolation, candidate acceptance and withdrawal and shared dispatch checks. Directed Release and Debug verification precede any real launch of an initial candidate. [Results](experiments/PHASE_06_02_D_RESULTS.md).

06.2-C checks the common permit, backend isolation, a stale registered-package descriptor, unsupported rows, the three native gestures and slow substituted activation. Real pilots follow the directed Release and Debug checks. [Results](experiments/PHASE_06_02_C_RESULTS.md).

06.2-B checks the complete Win32 admission path with a substituted Shell return before real requests. The harness tests the three gestures, a stale descriptor, unsupported identities, replay, a slow call and independent recovery. [Results](experiments/PHASE_06_02_B_RESULTS.md).

06.2-A adds portable permit and result cases and integrates Windows gesture, revocation, file-change and latency tests in the existing native harness. Release and Debug directed checks precede the real fixed-fixture pilot. The native harness separates substituted backends, automated real launch and physical owner operation. [Results](experiments/PHASE_06_02_A_RESULTS.md) · [G16 demonstration](experiments/PHASE_06_02_A_MANUAL.md).

06.1-B extends the catalog suite with deterministic ranking, overlap, homonyms, normalized queries and refresh. The existing Windows harness exercises search in the integrated grid and measures local preparation, matching, ordering and the control update probe. [Results](experiments/PHASE_06_01_B_RESULTS.md).

06.1 adds portable catalog cases and three Windows cases in the existing native harness. It checks real AppsFolder data and icon payloads, integrated keyboard and pointer paths, and a slow/unavailable provider with scoped independent recovery. Results distinguish catalog refresh from actual installation changes and test-only barriers from physical events. [Results](experiments/PHASE_06_01_RESULTS.md) · [G16 demonstration](experiments/PHASE_06_01_MANUAL.md).

05.4 extends O01–O12 with directed portable intent and simulation cases, a native assessment fixture, and the separate physical G16 energy campaign. [Protocol](experiments/PHASE_05_04_TEST_PROTOCOL.md) · [Windows and Fedora guide](experiments/PHASE_05_04_MANUAL.md). The [05.5-A mandate](experiments/PHASE_05_05_OWNER_MANDATE.md) targets one conclusive physical transition with the retained internal trace. Preserve complete Windows results and separate directed reruns. [05.5-A protocol](experiments/PHASE_05_05_D44_PROTOCOL.md) · [Results](experiments/PHASE_05_05_A_RESULTS.md).

05.3 adds controlled one-, two- and three-monitor projections, physical-coordinate navigation, shared lifetime and lease checks, and a native creation fault with rollback. The native displays case uses Windows logical monitors and its own HWND fixtures. The owner reported a satisfactory global G16 walkthrough. Individual physical transition oracles retain their limits. [Closure](experiments/PHASE_05_03_CLOSURE.md). [Protocol](experiments/PHASE_05_03_TEST_PROTOCOL.md) · [Walkthrough](experiments/PHASE_05_03_MANUAL.md).

05.2 retains the O01–O12 structure with its own policy and DWM evidence. Its [limited closure](experiments/PHASE_05_02_CLOSURE.md) preserves the directed results and open physical oracles. The existing Inspector harness drives correlated real test windows, invalidation, protected affinity, fault fallback and paired resource sampling. The fixture-only switch restricts automated preview content. Native calls and geometry, optical observations, and physical energy transitions have separate oracles. [Protocol](experiments/PHASE_05_02_TEST_PROTOCOL.md) · [Matrix](experiments/PHASE_05_02_VALIDATION.md).

05.1 uses directed O01–O12 subcases. The four portable tests exercise projection, layout, navigation and lifecycle. Three Windows tests use the existing Inspector harness with eligible real HWND fixtures, renderer fallback, simulated barriers and process measurements. CTest also runs the 11 portable and five native Core regressions. Human G16 and Fedora-native execution are reported separately. [Protocol](experiments/PHASE_05_01_TEST_PROTOCOL.md) · [Matrix](experiments/PHASE_05_01_VALIDATION.md).

Phase 04 validation uses K01–K14. The portable suite replays logical events with explicit time, lifecycle and topology, stale correlation and provider faults. Windows tests exercise the same executable using fixtures, actual controls and bounded simulated faults. The audited corrected results are 24/24 on Windows Release and Debug, 11/11 on native Fedora 45 and PASS WITH LIMITATIONS for the owner’s G16 walkthrough. The definitive matrix has 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW and 0 FAIL. K09 and K14 retain their original oracles and unresolved coverage. Future authorized validation can select relevant tests under D79 and D103. [Prior protocol](experiments/PHASE_04_TEST_PROTOCOL.md) · [Definitive matrix](experiments/PHASE_04_VALIDATION.md) · [Closure](experiments/PHASE_04_CLOSURE.md).

Phase 00 was document-only. See the [01A review](experiments/PHASE_01A_CLOSURE.md) for the eight executable suites, physical observations and unresolved coverage. Later reports must identify OS edition/build/revision, project commit, profile, hardware, input/monitor setup, package identity, observed result and reproduction fixture. An API call returning success does not establish that the requested visible change occurred.

| Test family | Fixture and oracle | Where and how |
|---|---|---|
| Unit / property | Aspect ratio and slot bounds, stable IDs, spare workspace and minimum count, ranking/dedup, schema migration, permission resolution and localized plural/fallback. | Automated Fedora and Windows, deterministic clocks/recorded anonymous events. |
| Event ordering / concurrency | Reordered show/destroy, handle reuse, duplicate foreground, delayed search after dismissal, overflow while dragging, lock during capture and cancellation during teardown. Assert no stale action, leaked token, blocked UI or impossible membership. | Automated fake adapters, randomized seeded schedules and instrumentation; Windows stress with actual callbacks. |
| Real-window integration | Win32, packaged app and hosted frames, browser and Electron multiwindow, hung process, modal owned dialog, elevated Task Manager, minimized/hidden/cloaked, graphics app and full-screen game. Assert filtering, DPI-safe geometry, consent, focus denial handling and accurate close outcome. | Interactive Windows VM for repeatable fixtures; manual confirmation for elevated/protected prompts and physical games. |
| Search/app inventory and system UI | Install/remove benign fixture app, add/delete shortcut, duplicate display names and AUMIDs, stop test index service via lab policy or simulate unavailable provider. Deny/revoke Bluetooth/location/notification grants, unplug endpoint; verify local results and native handoff. | Automated adapter replay and clean Windows user account with and without package identity. |
| Visual | Fedora 44 and Windows fixtures at same logical viewport/text scale, original test apps showing known content, dark/light, high contrast and reduced motion. Compare region bounds, typography, color, opacity, cropping, occlusion, focus outline and timeline. | Automated image diff with masked live areas, manual review on calibrated hardware for anti-aliasing, HDR and physical animation smoothness. |
| Accessibility / language | UIA tree name, role, selection, invoke and focus events; complete Overview → search → launch/close using keyboard only. Narrator reads distinct labels for identical app titles, Spanish strings fit at enlarged text, IME and Escape order work. | Automated UIA and localization checks, manual Narrator, keyboard and reduced-motion trials on physical Windows. |
| Compatibility / topology | Primary-only and all-monitor modes, left/above negative origin, 100/125/150/200% DPI, resolution/refresh change mid-animation, unplug display with popup open, RDP reconnect, lock/unlock, suspend/resume, Explorer restart and Windows Update. | VM snapshots for update/rollback and shell restarts. Physical mixed displays, docking, battery and touchpad mandatory for final sign-off. |
| Recovery / privacy | Kill or hang before journal, after intent, after mutation, during undo. Corrupt config, disk full, source closes/is reused, device removal, user changes taskbar manually. Invoke external recovery twice. | Automated fault-injected fixtures and interactive VM. Assert no stranded windows, no restoring other users' changes, reachable stock taskbar, disabled startup if requested, and no sensitive content in logs. |
| Performance and resource regression | Repeated opening/closing with 1–20 windows, idle plus 2-hour soak, low-memory and GPU saturation, monitor hotplug. Track private working set, commit, handle/GDI/USER counts, surfaces, threads, latency and release after close. | Release build on physical target under [paired benchmark protocol](PERFORMANCE.md); store per-revision baseline, uncertainty and outliers. |

## Fidelity procedure

Capture a consented Fedora reference with package versions, effective GNOME settings/extensions, wallpaper and font versions, display resolution/scale/refresh, theme, accessibility settings and fixture dimensions. Use non-sensitive synthetic window contents and independently redistributable assets. Record both static scenes and event order/timestamps for Activities → picker → grid → folder → search → Escape sequence, horizontal space change, hot corner, partial/canceled swipe, modal and fullscreen. Capture equivalent Windows cases with the same active app/monitor and initial state.

Use logical coordinates and role IDs to match items before comparing pixels. Proposed starting tolerance: 1 logical pixel for anchored geometry and 1 display interval for transition endpoints on the matched monitor. Calibrate against repeat captures on Fedora; mask live time/text content and separately assess glyph rasterization and color management. Keep compositor-dependent differences from [feasibility classes](FEASIBILITY.md) annotated in the baseline. Human approval is required for interaction feel, gesture arbitration and accessibility, even when screenshot diff passes.

For each defect retain expected/observed states, test ID, build and minimal sanitized trace. Regression gate includes rerunning its fixture on the lowest qualified build and newest serviced build. Skipped, denied, unsupported and failed are separate results. Never convert missing hardware or consent to a pass.

[01B protocol and independent checks](experiments/PHASE_01B_TEST_PROTOCOL.md)

[01B initial Windows results](experiments/PHASE_01B_RESULTS.md) · [Reproduce the trials](WINDOWS_DEVELOPMENT.md). Five portable suites plus the serial Windows test exercise the state model. The independent audit is disabled in resource trials.

[R2 protocol](experiments/PHASE_01B_R2_TEST_PROTOCOL.md) adds incremental, delayed, interleaved and intake to the five portable state suites, plus the existing serial Windows test. [R2 results](experiments/PHASE_01B_R2_RESULTS.md) retain all eight 01A regressions. [Manual checks](experiments/PHASE_01B_R2_MANUAL.md) require the measured revision. An audit comparison or simulated focus transition cannot establish a human accessibility result.

## 01B final evidence review

The [audit](experiments/PHASE_01B_FINAL_VALIDATION.md) separates the owner's native Fedora 44 run (13/13 portable) from Windows CTest and the earlier Fedora 35 WSL run. The [physical tables](experiments/evidence/01b/r2/README.md) record six invocations, including one inventory subset, and 56 lifecycle checkpoints. A grouped human response does not establish every action. Foreground, cloak and session require evidence within the scenario. D19 coverage remains partial.

At [formal closure](experiments/PHASE_01B_CLOSURE.md) on 2026-12-13, D21 accepted that partial coverage for 01B. The audit found 56/56 matching [physical lifecycle checks](experiments/evidence/01b/r2/physical-lifecycle.csv) and 21/21 normal exits without hook or WTS debt. Session change was corroborated in A only. Three complete human sequences per mode were unproven. Individual application actions, keyboard, Narrator and external cloaking retain coverage gaps. The earliest manual trials lacked individual manifests.

The [manual record](experiments/evidence/01b/r2/manual.csv) retains 33 PASS, 55 PASS WITH LIMITATIONS and 156 NOT MEASURED across 244 rows. Grouped responses and instrumented observations can differ. This distribution cannot establish a functional success rate. The final B01–B18 matrix records the owner's decision separately from historical R1 and R2 results. No tests were repeated for closure.

## 01C

Use [C01–C12](experiments/PHASE_01C_TEST_PROTOCOL.md) and [only input targets and tests](WINDOWS_DEVELOPMENT.md#01c). Review [results](experiments/PHASE_01C_RESULTS.md) before the [guided owner checks](experiments/PHASE_01C_MANUAL.md). A successful disabled subscription cannot qualify a physical gesture.

## 01D

[Prior E01–E08 protocol](experiments/PHASE_01D_TEST_PROTOCOL.md). Ordinary CTest selects only safe explorer.* cases. Active reservations, injected waits, child termination and the manual Explorer restart require the separate [guided campaign](experiments/PHASE_01D_WINDOWS.md).
