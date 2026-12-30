# Requirements and verification

[Feature feasibility register](FEASIBILITY.md) is the canonical functional backlog. D01–D08 cover desktop appearance, O01–O10 Overview, A01–A09 launcher/search, W01–W09 windows/workspaces, S01–S12 system services, P01–P07 preferences and I01–I03 shell boundaries. An unavailable capability must be observable by the user and in tests. Long-term scope is broader than the first shipping milestone.

## 06.1 approved scope

The integrated grid reads current-user AppsFolder, with explicit refresh, app icons, local name search, selection and session favorites. The roadmap retains the broader launcher and search requirements below. The 06.1 verification covers only the approved app catalog journey. [Mandate](experiments/PHASE_06_01_OWNER_MANDATE.md) · [Verification](experiments/PHASE_06_01_RESULTS.md).

## Functional acceptance examples

| Journey | Required observable result |
|---|---|
| Enter Overview with a minimized browser, two normal windows and an owned modal | Eligible real instances appear once or as an explained owner group. Miniatures preserve aspect ratio or show an identified fallback. Keyboard can select and exit even if preview fails. |
| Select/close external app | Request foreground following user action, confirm observed foreground or give fallback. Close respects save prompt. App state, elevated policy and other windows remain under Windows control. |
| Move between workspaces/monitors | Only advertise a backend-supported operation, confirm true destination and preserve active modal and user-minimized state. Surface cancellation on lost monitor or stale identity. |
| Search installed apps and files offline | Merge machine/user Start Menu, AppsFolder and current-user package entries. Use AUMID then canonical target + arguments to deduplicate; same executable with different arguments may be distinct. Keep favorites/folders by stable launch identity. Delegate file query to user-scoped SystemIndex. |
| Update catalog | Apply package and directory changes incrementally; on overflow rebuild the small app catalog on a worker. Cap results and icon cache. Return local app/settings results even with index disabled, indicate missing coverage. Never walk every volume by default. |
| Quick Settings and tray | Show actual device/permission state. Native settings and Explorer overflow remain reachable when control/rehosting unavailable. Local DND is clearly identified. |
| Configure and recover | Keyboard-accessible en/es settings; validated versioned import/export, per-display preferences and explicit startup opt-in. External safe/recovery entry works if main UI is gone. |

## Non-functional contract

| ID | Requirement | Evidence and gate |
|---|---|---|
| N01 | Measure all attributed processes and graphics costs. Idle CPU ideally <0.5%, no idle render loop, RAM and refresh targets per profile. | Paired traces and physical runs under [budgets](PERFORMANCE.md). |
| N02 | Use native documented APIs by default and capability-gate all optional/private contracts. Fail closed on unqualified builds. | Adapter failure injection, servicing matrix and rollback. |
| N03 | Stay standard user, offline for core flows, no mandatory telemetry/remote sends, respect protected sessions and capture. | Permission revocation, no-network run and sanitized diagnostic audit. |
| N04 | Restore only changes made by this instance/session, even after crash. | External recovery, repeated undo and user-state conflict tests. |
| N05 | Minimize copies, bounded queues/caches, on-demand subscriptions; no indefinite UI-thread waits. | Resource/handle plateau, latency and event-storm replay. |
| N06 | English/Spanish, keyboard completion, UIA, high contrast, text scaling and reduced motion. | Narrator/keyboard acceptance and visual fixtures in both locales. |
| N07 | Adapt to multi-monitor DPI, topology, negative origins, mixed refresh, suspend and device loss. | Lab/personal-device matrix; no offscreen-only recovery control. |
| N08 | Independent implementation, licensed assets and stable project record. | Revision-linked provenance, ADRs, release inventory and changelog. |
| N09 | Optional extensions and functionality can be disabled independently. | Base flows work with all optional providers/extensions disabled. |
| N10 | Preserve existing user data, app behavior and state across retries, updates and uninstall. | Compatibility and interrupted-upgrade tests; ambiguous state is left intact and reported. |

Use [test strategy](TESTING.md) for automated/manual split and [roadmap](ROADMAP.md) for release gates. Architectural hypotheses and source-derived contracts do not constitute passed tests.

## 01C experimental adoption condition

D44 requires validation of the internal Modern Standby energy barrier before using the 01C mechanisms for operations on real windows. The laboratory evidence covers system suspension, recovery and subsequent use. [Owner decision and evidence](experiments/PHASE_01C_CLOSURE.md).
