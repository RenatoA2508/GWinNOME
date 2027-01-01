# Integrated architecture and design proposals

The accredited implementation includes the observational scope of 08.1 and 08.1-R. The broader design and historical experiments retain their scoped decisions. [Agent handoff](AGENT_HANDOFF.md#arquitectura-y-mapa-del-código) · [ADR index](adr/README.md).

08.1 adds an observed-workspace filter to the existing global Activities model. The Core seals groups and membership with the current request scope. Each native host shows the same logical order and selection. Other-desktop cards use a separate static projection with no thumbnail relationship. [08.1 design](experiments/PHASE_08_01_DESIGN.md) · [ADR 0030 Accepted within the accredited scope](adr/0030-integrated-workspace-overview.md)

08.1-R reconciles focus at the existing Activities coordinator after native activation settles. The current visit includes every Activities host and its Application Grid. Confirmed focus outside a visit that had foreground retires it as a unit. Core gives possible cards priority within the same bounded membership request. [Corrective design](experiments/PHASE_08_01_DESIGN.md#correcciones-081-r)

08.2-A dispatches the opt-in qualification command before the normal application is constructed. Its temporary same-image worker uses a job and a bounded value reply. The normal Core and Activities continue to use the public observation provider. The experimental ABI registry remains empty pending exact-build evidence and two independent reviews. [Design and recovery](experiments/PHASE_08_02_A_DESIGN.md)

07.2 adds an on-demand HWND owner for Shell negotiation and a separate verification invocation for work-area restoration. The integrated Inspector retains the UI and Core writer. Only owner-local Top Bar and icon operations cross the Shell boundary. [ADR 0029 Accepted within the accredited scope](adr/0029-integrated-appbar-and-native-tray.md) · [Recovery](experiments/PHASE_07_02_RECOVERY.md).

07.1 adds a primary-monitor companion Top Bar and a favorites Dash on the Activities entry surface. The Inspector opens the bar explicitly. The Activities controller shares one observational catalog, organization and icon cache between Grid and Dash. The UI thread keeps its single writer and retires work at the end of the visit. [Design](experiments/PHASE_07_01_DESIGN.md) · [ADR 0028 Accepted](adr/0028-companion-top-bar-and-dash.md).

06.4 reuses the Application Grid for Overview search and publishes observational filesystem and settings groups separately. A generation-gated Windows Search worker runs independently of the catalog and launch provider. [Design](experiments/PHASE_06_04_DESIGN.md).

06.3 projects root, favorites and folders from exact catalog identities and a separate organization model. A bounded per-user store worker publishes changes through the existing event loop. [Design](experiments/PHASE_06_03_DESIGN.md).

## Declarative launch coverage · 06.2-D

A versioned registry binds exact catalog identities to portable typed targets. Separate bounded Win32 and package resolution slots publish immutable descriptors. The UI keeps a single dispatch permit and can approve vetted candidates for the current grid visit. [Design](experiments/PHASE_06_02_D_DESIGN.md) · [ADR 0025](adr/0025-declarative-launch-registry.md).

## Integrated packaged and Win32 launch · 06.2-C

Application Grid shares selection, visibility, gestures and a one-shot permit across two typed backends. The bounded STA resolves registered packaged AUMIDs and revalidates full package identity before Windows.Launch. The direct Win32 adapter retains its separate target policy. [Design](experiments/PHASE_06_02_C_DESIGN.md) · [ADR 0024](adr/0024-controlled-packaged-launch.md).

## Controlled direct Win32 launch · 06.2-B

The launch worker resolves two exact catalog identities against a common local executable policy. The UI binds its existing single-use permit to the current descriptor and generation. A separate opt-in preserves fixture and ordinary startup modes. [Design](experiments/PHASE_06_02_B_DESIGN.md) · [ADR 0023](adr/0023-controlled-win32-launch.md).

## Controlled launch · 06.2-A

Application Grid projects a visible selection by identity and generation and owns the single-use launch permit. The catalog worker supplies one experimental row without a Shell locator. A separate demand-started STA validates its one pinned file, waits for the UI’s correlated approval and dispatches the typed request. The UI receives separate request, return and effect events. Closing the grid revokes pending authority and releases the surface independently of the worker. [Design](experiments/PHASE_06_02_A_DESIGN.md) · [ADR 0022](adr/0022-controlled-fixture-launch.md).

## Application search · 06.1-B

The published catalog owns its search terms and identity-bound alias references. The existing portable filter ranks name, acronym, alias and word-prefix matches against that generation. The grid consumes ranked indices and keeps selection by identity. [Algorithm and verification](experiments/PHASE_06_01_B_RESULTS.md).

## Application Grid · 06.1

The coordinated Overview opens one owned native grid and withdraws it through the existing barriers. A separate portable catalog uses immutable snapshots, independent identities and generation checks. The main UI thread admits values and handles a bounded local filter. An independent demand-started Shell STA queries AppsFolder and icon-only images. Its event-driven completions share the UI wait loop with the desktop STA. Grid dismissal withdraws work and retires the Shell STA asynchronously. [ADR 0021](adr/0021-application-catalog.md) · [06.1 handoff](experiments/GWinNOME-FASE-06-01-HANDOFF.md).

## Activation assessment · 05.4

App records a discrete selected-window intent in the portable gate and queries a private Windows observer. Open generation and existing Core signals govern the lifetime. The observer returns a reason and uses the existing workspace publications. App holds blocked authority, while the simulation adapter belongs to the portable test target. [Design](experiments/PHASE_05_04_DESIGN.md). D165 requires a temporary, revocable, single-consumption permit bound to a distinct explicit intent if a pilot is authorized. D167 keeps any real executor behind the separate 05.5-B gate. [Authority](experiments/PHASE_05_04_AUTHORITY.md).

## Activities Overview · 05.3

The UI-thread coordinator owns one logical Overview session and one host per observed display surface. It consumes Core snapshots through the portable model and projects one observational assignment and selection across the hosts. Each host owns its controls, client geometry and renderer. The application routes existing barriers to coordinated revocation. The single experimental DWM provider can bind only the foreground host under the shared lease and aggregate budget. [Design](experiments/PHASE_05_DESIGN.md#053--coordinación-en-el-hilo-de-interfaz) · [ADR 0020](adr/0020-activities-overview.md).

## Activities Overview · 05.1

App consumes the existing Core publication on the UI thread and forwards it to the Overview's portable presentation model. Model, layout and directional navigation use observational values. The Win32 host owns its controls and graphics and uses the same rectangle for drawing and native hit testing. The Inspector remains the entry point and diagnostics surface. App fans out its existing session and topology barriers. Overview close and revocation release own state without waiting for the workspace STA. [Design](experiments/PHASE_05_DESIGN.md) · [ADR 0020](adr/0020-activities-overview.md).

## Accepted Phase 04 observational Core

`gwinnome.exe` runs as one process. The main UI thread owns the central registry and reduces observations into immutable snapshots. The optional STA contributes only correlated results by value. Dependencies run from app to portable core, Windows adapters and Inspector. The Inspector reads projected IDs and issues local typed intents. D132 accepts this integrated observational boundary under ADR 0019. Consumers of desktop membership must check `workspace_freshness` and applicable generations before using retained observations. The sections below preserve the broader architecture proposal and historical experiment designs. [Phase 04 closure](experiments/PHASE_04_CLOSURE.md) · [Phase 04 design](experiments/PHASE_04_DESIGN.md) · [ADR 0019](adr/0019-core-integration.md).

The owner approved modular, event-driven C++ and companion-first integration. The diagrams and contracts in the following sections preserve the broader design proposal. Product-wide decisions about process topology, thread allocation, graphics technology and workspace backend retain their own gates. The accepted integrated process, workers and recovery paths are described above. DWM and Explorer remain OS-owned. [Decision records](adr/README.md).

## Boundaries and dependency direction

```mermaid
flowchart TB
    UI["Overview · Grid · Dash · Bar · Settings"] --> Core["Commands and immutable view state"]
    Core --> Domain["Window, workspace, search and system policy"]
    Domain --> Ports["Narrow capability interfaces"]
    Ports --> Public["Win32 · COM · WinRT · DWM"]
    Ports --> Optional["Optional isolated private provider"]
    Public --> OS["Windows session, Explorer and DWM"]
    Optional --> OS
```

| Logical ownership | State and public responsibility | Collaborators |
|---|---|---|
| Application core | Startup/shutdown, service wiring, config generation, bounded dispatcher, health and capability snapshot. Single writer applies events/commands. | Owns modules for the session, exits after subscriptions and windows are released. |
| Window Manager | Instance registry, app group, owner/modal relations, focus, last observed placement and eligibility. | OS adapter supplies observations; Overview reads projections. |
| Workspace Manager | Stable IDs, observed/desired membership, pending switch, dynamic policy and prune grace. | Capability provider executes actions and reports outcomes. |
| Input and Monitor Managers | Dispatch intents with origin, maintain topology generation, monitor scale, work area and refresh. | Respect OS reservations and suspend global input on lock/fullscreen. |
| Application and Search Managers | Launch identities, registry of installed entries, favorites and optional recency; ranked, cancelable provider results. | Shell namespace, current-user package events and Windows Search, see [requirements](REQUIREMENTS.md). |
| Rendering Manager and Animation Engine | Device and surface ownership, dirty regions, frame scheduling, interpolation and cancellation. | No authority to change real placement. Visibility determines resource lifetime. |
| Notification and System Integration Managers | Capability-scoped subscriptions for alerts, connectivity, audio, power and media; publish unknown/denied/device-absent states. | Start expensive providers when first consumed; native settings handoff. |
| Settings, Theme and Localization Managers | Schema migration, atomic preferences, resolved tokens, text, plural/date formats and en/es fallback. | Emit only changed keys; monitor-specific overrides resolved against topology. |
| Recovery and Diagnostics Managers | Durable minimal undo, safe start, counters/traces and redaction. | Can run recovery independent of the renderer; [security contract](SECURITY.md). |
| Extension Manager (reserved) | Future registration, API version and permissions; disabled by default until Phase 14. | No third-party code required by any early path. |

```mermaid
flowchart LR
    Input -->|intent| Core
    Monitors -->|topology generation| Core
    WindowManager -->|instance delta| Core
    Core -->|eligible windows| Workspaces
    Workspaces -->|confirmed membership| Core
    Search -->|query generation and results| Core
    System -->|capabilities and state| Core
    Core -->|dirty view snapshot| Presentation
    Presentation -->|layout and visibility| Renderer
```

## Event delivery and ownership

```mermaid
sequenceDiagram
    participant OS as Windows
    participant A as Native adapter
    participant C as Core writer
    participant V as View
    OS->>A: WinEvent or topology notification
    A->>C: Enqueue instance, sequence and session generation
    C->>A: Resolve still-valid instance
    A-->>C: Observed attributes or unavailable
    C->>C: Reduce state and invalidate affected views
    C-->>V: Versioned delta
    V->>V: Commit only when visible
```

Register observers before enumeration, then reconcile buffered events with the snapshot. Geometry/title bursts can collapse to latest per instance. Destroy, ownership changes, command completions and lock/unlock are barriers. Bounds on queues prevent event storms from consuming unbounded memory. Overflow schedules one authoritative resnapshot, invalidates pending operations, and preserves a sticky reset flag independently of queue capacity. Old worker results carry session/window/config/query generation and are discarded after close or reuse. Operations return pending/succeeded/denied/unavailable with correlation IDs, never claim success until verified.

RAII wraps HWND-owned resources, hooks, thumbnail handles, event revokers, COM references, bitmap handles and GPU objects with their required release thread. Presentation owns scene nodes; views hold immutable IDs and model snapshots, never raw pointers to foreign windows. Handlers enqueue work and return. No synchronous callback into a consumer while holding a model lock. Inject adapters and clock for deterministic tests.

## Lifecycle

```mermaid
stateDiagram-v2
    [*] --> Recover
    Recover --> Safe: invalid state or crash loop
    Recover --> Attach: journal reconciled
    Attach --> Active: observers then snapshot
    Active --> Suspended: lock or sleep
    Suspended --> Attach: fresh session and displays
    Active --> Safe: integration failure
    Safe --> Stopping: user exits
    Active --> Stopping: user exits
    Stopping --> [*]: cancel then restore and release
```

## Graphics and window commands

```mermaid
flowchart LR
    HWND[Eligible source HWND] --> DWM[Thumbnail relationship]
    DWM --> Host[Owned destination HWND]
    HWND -->|permitted optional path| Pool[WGC frame pool]
    Pool --> GPU[D3D11 texture]
    Tokens[Text and geometry] --> Draw[D2D and DirectWrite]
    Draw --> Scene[DirectComposition scene]
    GPU --> Scene
    Scene --> Host
    Host --> Display[DWM output]
```

```mermaid
flowchart TD
    Attach[Subscribe and enumerate] --> Resolve[Resolve instance and owner]
    Resolve --> Model[Track visibility, cloak, placement, foreground]
    Model --> View[Filter list for this monitor and workspace]
    View --> Intent[User activates, closes or moves]
    Intent --> Check{Still eligible and authorized?}
    Check -->|yes| Request[Issue bounded OS request]
    Request --> Observe[Observe WinEvent or read back]
    Observe --> Model
    Check -->|no| Cancel[Keep desktop state, update affordance]
```

## Workspace commands

```mermaid
flowchart LR
    User[Switch or drag to destination] --> Gate{Backend capability}
    Gate -->|missing| Native[Native Task View or disabled action]
    Gate -->|available| Pending[Record pending intent]
    Pending --> Provider[Request backend change]
    Provider --> Read[Reconcile observed membership]
    Read -->|matches| Policy[Evaluate spare and prune rules]
    Read -->|failed or stale| Revert[Discard intent and refresh view]
```

## Process and threading model

A modular monoprocess avoids serializing window events or copying frames through IPC. Its weakness is shared fate after a renderer or extension crash. A process per panel/monitor/module introduces additional heaps, startup work, IPC ordering and GPU sharing. Reserve additional processes for demonstrated boundaries: independent undo during mutations, private ABI isolation, future untrusted extensions or optional heavy settings UI. A process boundary alone cannot sandbox malicious code or protect Explorer from a bad external action.

Use the UI thread as the initial state writer, with STA COM initialization, HWND creation/destruction, pumped messages, accessibility queries and DComp commits. WinEvent OUTOFCONTEXT callbacks are delivered to the installing thread; keep them bounded. Worker pool handles cancellable shell IO/search on appropriate apartments, initialized per worker. Use dedicated pumped STA only for APIs that require it; marshal COM interfaces or pass plain values, never assume agility. WGC free-threaded frame callbacks enqueue latest frame under a bounded ownership transfer. Serialize D3D11 immediate-context access. Add a render thread only if tracing proves contention. Avoid synchronous waits between STA, renderer and worker. Sequence shutdown by revoking callbacks, draining/canceling, releasing apartment-owned handles, then exiting the pump. [COM apartments](https://learn.microsoft.com/en-us/windows/win32/com/processes--threads--and-apartments) · [WinEvent contract](WINDOWS_APIS.md)

## Recovery and future shell boundary

```mermaid
flowchart TD
    Intent[Persist undo before external write] --> Apply[Apply and verify]
    Apply --> Normal[Normal exit restores owned change]
    Apply --> Crash[Process ends unexpectedly]
    Crash --> External[External recovery invocation or guardian]
    External --> Validate{Instance and expected state match?}
    Validate -->|yes| Undo[Restore once and verify]
    Validate -->|ambiguous| Leave[Leave user state, report conflict]
    Undo --> Safe[Disable optional integrations]
    Leave --> Safe
```

```mermaid
flowchart LR
    L1[Level 1 with Explorer] --> Gate{Validated companion and eligible edition?}
    Gate -->|no| L1
    Gate -->|yes| Lab[Isolated account with Shell Launcher]
    Lab --> Verify[Test login, app dependencies and crash exits]
    Verify -->|pass and owner approves| L2[Optional Level 2 session host]
    Verify -->|fail| Rollback[Restore Explorer account assignment]
    Rollback --> L1
```

Possible later source layout: application entry and wiring under `app/`, pure policies under `core/`, platform bindings under `platform/windows/`, feature presenters under `ui/`, opt-in private backend under a separately loadable/invokable adapter, and fixtures under `tests/`. Start with one build target for the companion and logical namespaces. Introduce a library only for an independently testable or reusable boundary. No such directories or build files are needed in Phase 00.

## 01B experiment

[Window Events and State](experiments/PHASE_01B_WINDOW_EVENTS.md) implements the approved experimental portion of ADR 0008 in isolation. A pumped writer owns the registry. A separate synthetic process supplies independent readback. No preview provider, product commands, production threading model or graphics framework are selected here.

[R2](experiments/PHASE_01B_WINDOW_EVENTS.md) stages changes for affected owner groups and keeps global publication versions. Membership checks and authoritative walks are counted separately. Activation, ambiguity, recovery and session transitions require a full read. Queued creates can trigger one further read before commit. No worker or production consumer was added.

At [01B closure](experiments/PHASE_01B_CLOSURE.md) on 2026-12-13, D22–D24 accepted [ADR 0016](adr/0016-incremental-observation.md) only for this read-only experiment. The single writer invalidates stale references at identity barriers and falls back to authoritative reads on uncertainty. Concurrent queries, silent event loss and indistinguishable recreation limit continuity. Experimental tokens cannot authorize commands on real windows. A and B remain experimental. Production reconciliation, health interval, consumers, process boundaries and threading remain open. ADRs 0007 and 0008 remain Proposed.

## 01C

[Input Lab](experiments/PHASE_01C_KEYBOARD_GESTURES.md) routes hotkeys, focused dialog keys and optional touchpad gestures through typed, generation-checked intents to one writer. The panel and picker are independent top-level windows of the same process. No 01A or 01B integration. [ADR 0017](adr/0017-keyboard-gestures.md) is Accepted for the validated 01C experiment.

## 02

[Render Lab](experiments/PHASE_02_DESIGN.md) uses one application writer and serial graphics access. WinRT frame callbacks carry only a revocable wake signal. The Win32 control panel survives a graphics fallback; the test supervisor exists only for a campaign. ADR 0007 and 0008 remain Proposed for production.
