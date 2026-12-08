# Feature feasibility register

The IDs are the long-term functional requirements. Classes express expected fidelity under standard-user Level 1 constraints, not implementation status. **1** high fidelity, **2** adapted, **3** partial, **4** depends on undocumented APIs for the stated behavior, **5** infeasible within constraints, **6** experimental evidence needed. A fallback can have a different class. Gates name the first phase in which the claim should be tested. Public contract evidence is indexed in [Windows APIs](WINDOWS_APIS.md). Target interactions are in [GNOME](GNOME_ANALYSIS.md); empirical precedent is in [Seelen](SEELEN_ANALYSIS.md).

## Desktop surfaces

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| D01 | Top bar and Shell status items | 1 | Native owned HWND, negotiates work area as AppBar; compare baseline and fullscreen withdrawal. | 07 |
| D02 | Dash, running indicators and favorites | 1 | Draw within Overview, key by launch identity. A permanently visible dock would be an option. | 07 |
| D03 | Static wallpaper per monitor | 2 | IDesktopWallpaper can set still images; monitor unplug and external changes require reconciliation. | 09 |
| D04 | Light/dark, Adwaita proportions and typography | 1 | Own visuals and theme tokens. Approve appearance against matched Fedora references. | 10 |
| D05 | Transparency, shadows and blur | 2 | Composite own surfaces, bound blur cost, high contrast/reduced transparency override. | 02 |
| D06 | Animations and visual transitions | 2 | Own timeline can match Shell timing; desktop handoff bounded by DWM ownership. | 02 |
| D07 | Hot Corner | 2 | Edge activation on owned surface; pressure barrier, neighboring monitor seams and fullscreen need adaptation. | 11 |
| D08 | Resolution, scaling and DPI | 2 | Per-monitor-v2 transforms and font scaling; re-layout anchors on WM_DPICHANGED. | 02 |

## Activities Overview

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| O01 | List and display real windows | 2 | EnumWindows plus WinEvent, transient grouping and cloaked/unknown filters. No replica-only fixtures in product. | 01 |
| O02 | Live thumbnails of eligible windows | 6 | DWM relationship exists; test layered destination, occlusion, minimized, DPI and stale frames. | 01 |
| O03 | Automatically distribute windows, preserve proportions | 1 | Layout pure geometry by monitor, fit aspect ratio and keep neighboring items stable. | 05 |
| O04 | Activate selected window | 2 | User-initiated foreground request; restricted focus may be denied, report observed state. | 01 |
| O05 | Close selected window | 2 | WM_CLOSE allows modal/save refusal. Remove on destroy, never terminate process. | 05 |
| O06 | Drag between actual native workspaces | 4 | Arbitrary foreign view movement requires private shell contracts for full coverage. | 03 |
| O07 | Integrated search from typing | 1 | Focus text field, query providers asynchronously and discard stale results. | 06 |
| O08 | Keyboard navigation and focus return | 2 | Own focus tree, Enter/Escape/Tab/arrows and UIA; restoring foreign focus conditional. | 05 |
| O09 | Desktop/picker/grid transitions and integrated Dash | 2 | Common scene on owned surfaces. Original desktop content cannot be transformed as in Mutter. | 05 |
| O10 | Workspace strip on multiple monitors | 2 | Own strip and layout; metadata may be incomplete beyond active native desktop. | 05 |

## Apps and search

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| A01 | Application Grid and folders | 1 | Persist independent user arrangement; keyboard and drag equivalent. | 06 |
| A02 | Favorites and recent apps | 2 | User favorites and local opt-in recency for observed launches. OS-wide history incomplete. | 06 |
| A03 | Win32 application discovery | 2 | User/common Start Menu links, AppsFolder; portable apps without registration require explicit add. | 06 |
| A04 | Packaged app discovery and launch | 2 | Shell items or current-user package entries; rights/availability and multiple entries per package vary. | 06 |
| A05 | Launch desktop apps | 2 | Use registered Shell verb, preserve arguments; observe launch failure and UAC normal flow. | 06 |
| A06 | File search | 2 | Query existing Windows Search index, honor scope and ACL; expose unavailable or unindexed state. | 06 |
| A07 | App and system settings search | 2 | Small app catalog and localized allowlist of supported ms-settings links; device/edition dependent. | 06 |
| A08 | Context menus and original app icons | 2 | Independent action menu plus Shell icon provider; third-party verbs and missing icons need fallback. | 06 |
| A09 | Efficient indexing and incremental updates | 2 | Current-user changes, debounced refresh, bounded metadata/icon caches. Test missed events. | 06 |

## Window management

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| W01 | Horizontal dynamic workspaces, auto-create and prune | 4 | For native desktop control need private ABI. Own policy is feasible but changing real application state is experimental. | 03 |
| W02 | Touchpad gestures | 6 | Hardware/build routing and foreground constraints. Test while foreign app focused as well as inside Overview. | 01 |
| W03 | GNOME shortcuts including Super | 3 | Free chords public. Bare Win and OS-reserved actions cannot be guaranteed across sessions. | 01 |
| W04 | GNOME-style Alt+Tab grouping and appearance | 3 | Own switcher under free chord; universal native Alt+Tab replacement unavailable as general hotkey. | 11 |
| W05 | Edge snapping, move and resize | 2 | SetWindowPos on eligible windows; honor OS Snap, min sizes and owned dialogs, avoid duplicate drag handling. | 08 |
| W06 | Drag across monitors, manage monitors | 2 | Move confirmed normal window to destination work area and re-evaluate DPI. App handles final sizing. | 08 |
| W07 | Observe open, closed, minimized, maximized, active | 2 | Reconcile show state/foreground after callbacks. Handle HWND reuse and dropped or reordered events. | 01 |
| W08 | Group windows of same app | 2 | Prefer AUMID, canonical launch identity; shared host processes and multiple profiles need fallback. | 05 |
| W09 | Full-screen apps and games | 2 | Yield overlay/input and release previews. Borderless detection is heuristic, validate exclusive playback. | 01 |

## System services

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| S01 | Wi-Fi list and connect | 2 | Existing profile and consented WLAN APIs, fall back to native connection UI. | 09 |
| S02 | Bluetooth status, radio and pairing | 2 | DeviceWatcher/radio access, use OS pairing consent, disable unsupported hardware. | 09 |
| S03 | Volume | 1 | Endpoint volume and callbacks, handle device replacement. | 09 |
| S04 | Brightness | 3 | Internal WMI/external DDC depend on driver/firmware, external call may block. | 09 |
| S05 | Battery and connectivity status | 2 | Power notifications and NetworkInformation; handle unknown capacity, AC-only and offline. | 09 |
| S06 | Calendar | 1 | Localized month/date navigation is local. Optional agenda access is class 3 and permission-bound. | 09 |
| S07 | Notifications and center | 3 | Consented listener where available. Replay/activation and coverage are limited; keep Windows center accessible. | 09 |
| S08 | Media controls | 2 | Public GSMTC sessions, actions available only for participating players. | 09 |
| S09 | Shutdown, restart, suspend and lock | 2 | User-triggered public APIs or OS UI, token/policy can deny power state changes. | 09 |
| S10 | Global Do Not Disturb | 4 | Private profiles seen upstream; propose native settings handoff or shell-local quiet mode (class 2). | 09 |
| S11 | Third-party system tray | 3 | Native overflow remains reachable. Only own icon publishing has supported general Shell API. | 07 |
| S12 | Quick Settings layout and controls | 2 | Own accessible popup advertises each provider status independently. | 09 |

## Preferences

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| P01 | Settings app and per-monitor preferences | 1 | Versioned schema, stable display identity and defaults when monitor disappears. | 10 |
| P02 | Shortcut configuration and autostart | 2 | Probe binding conflicts, per-user opt-in and explicit disable/restore path. | 10 |
| P03 | Accessibility | 2 | UIA providers, keyboard, contrast, text size and reduced motion require manual assistive-tech trials. | 11 |
| P04 | English and Spanish | 1 | Resource IDs, plural rules, localized dates and layout expansion; test both from first visible action. | 10 |
| P05 | Independent extensions | 6 | Declarative data, optional restricted host; compatibility and budget to validate before choosing SDK. | 14 |
| P06 | Settings import/export | 1 | Versioned validated non-executable data, atomic apply and migration/rollback. | 10 |
| P07 | Appearance, animation, effects and performance profiles | 1 | Single scene with adjustable effect policy, preview limits and reduced motion priority. | 10 |

## Windows integration boundaries

| ID | Requirement | Class | Rationale and observable boundary | Gate |
|---|---|---:|---|---|
| I01 | Visual substitution of native taskbar | 3 | Add own surfaces, keep native tray reachable. User-selected auto-hide is reversible. Exclusive suppression uses unsupported details. | 01 |
| I02 | Level 2 alternative shell | 6 | Shell Launcher exists on select editions. Test desktop, login, recovery and app dependencies in disposable account. | 15 |
| I03 | Secure desktop, protected pixels and replacing DWM | 5 | Outside authorized capability and scope. Suspend overlays/capture or show placeholders. | 01 |
