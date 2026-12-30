# ADR 0021 · Current-user application catalog

**Status** Accepted under D176 exclusively for the accredited integrated observational catalog. [Closure](../experiments/PHASE_06_01_CLOSURE.md). Implementation authorized by D170–D174. D169 limits the inherited Overview boundary. [Owner mandate](../experiments/PHASE_06_01_OWNER_MANDATE.md).

## Architecture

The Overview coordinator opens one owned native grid on the originating host's display. It suspends input to the Overview hosts while the grid is open and retires any experimental DWM relationship at the transition. Back and Escape restore local input and focus. Overview revocation closes the grid with its hosts. Safe mode keeps the catalog entry disabled. The Inspector remains available for closing the process and for safe mode. The existing pilot and catalog have separate controls, data and purposes.

A portable catalog model accepts immutable, generation-stamped values on the UI thread. Identities are namespaced by kind, with an explicit AUMID where the Shell returns the property and desktop-absolute parsing name otherwise. Identities use exact ordinal comparison. Unknown identities or unreadable names cause partial coverage. Equal display names remain selectable independently. Content and identity are independent of Core window tokens. Favorites live in process memory. Explicit refresh replaces the catalog, including removals. A failed refresh preserves the prior snapshot and reports unavailability.

One demand-started STA pumps messages and owns AppsFolder enumeration and icon retrieval. It shares the existing UI wait loop for event-driven completions, apart from the workspace STA. The UI owns the current request and validates its serial, generation and elapsed deadline. The worker checks for withdrawal between calls. The three-second deadline can discard a result, but does not interrupt an outstanding COM call. At most one physical job can be in flight. Releasing COM objects is part of the physical job. The process can remain alive during a stuck shutdown. The existing Inspector PID and external termination route remain available. Session, power and recovery barriers withdraw requests through Overview. While the grid is open, idle waits use events and the STA message queue. Closing the grid requests asynchronous STA retirement. Reopening waits logically for retirement within its own deadline. Refresh is driven by entry and explicit input.

The source consults only AppsFolder for the current account. It passes owned strings, slots and icon pixels. PIDLs and Shell objects stay on the worker. Only visible cells request icons with `SIIGBF_ICONONLY`. The UI retains up to 64 outcomes at a single pixel size and maintains a native image list for the page. Missing images use a shared system icon. Search uses invariant case and removes combining marks after Latin ASCII base letters following canonical decomposition. Spanish `ñ` therefore matches `n` in search. The policy applies only to matching, with the original label retained for display. The UI coalesces edits and filters the bounded snapshot without crossing into COM.

## 06.1-B follow-up

D177–D181 authorize ranking and bounded preprocessing in the existing portable publication path. D188 accepts the accredited integrated search engine within this observational ADR after independent audit and the physical walkthrough reported by Renato. [06.1-B closure](../experiments/PHASE_06_01_B_CLOSURE.md). Launch authority has a separate mandate. [Mandate](../experiments/PHASE_06_01_B_OWNER_MANDATE.md) · [Algorithm](../experiments/PHASE_06_01_B_RESULTS.md).

## Alternatives and evidence

Inline enumeration or icon loading would couple Escape, paint and recovery to the Shell. Reusing the desktop STA would couple two unrelated providers and their recovery. A helper process could contain indefinite COM failure at the cost of IPC, another process and a separate authorization. Per-host catalogs would duplicate Shell work and fragment favorites. A custom canvas would require separate accessibility infrastructure. The native icon view supplies keyboard spatial navigation, focus, selection, scrolling and system palette on the existing UI thread.

The directed Windows tests cover AppsFolder on the G16, real Win32 and packaged entries, their icons, logical withdrawal, independent recovery and the integrated controls. Coverage outside AppsFolder, physical Narrator and mixed DPI, and real installation changes remain review items. [Results and limits](../experiments/PHASE_06_01_RESULTS.md).

## Technical source record

Microsoft Learn consulted 2026-12-29 against SDK 10.0.26100.0. The implementation symbols are `ShellCatalog::enumerate`, `identity`, `ShellCatalog::icon`, `ApplicationSource::run`, `application_search_key` and `ApplicationGrid::create_controls`, introduced in `22e7f653223c`. The sources specify API contracts, while the results record observed coverage.

- Current-user known folder and enumeration contracts. [Known folders](https://learn.microsoft.com/en-us/windows/win32/shell/knownfolderid) · [SHGetKnownFolderItem](https://learn.microsoft.com/en-us/windows/win32/api/shlobj_core/nf-shlobj_core-shgetknownfolderitem) · [BindToHandler](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishellitem-bindtohandler).
- Explicit app identity property and icon-only contract. [AppUserModel ID](https://learn.microsoft.com/en-us/windows/win32/properties/props-system-appusermodel-id) · [GetImage](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ishellitemimagefactory-getimage).
- Apartment pumping, localized case handling and native list view. [Single-threaded apartments](https://learn.microsoft.com/en-us/windows/win32/com/single-threaded-apartments) · [NormalizeString](https://learn.microsoft.com/en-us/windows/win32/api/winnls/nf-winnls-normalizestring) · [LCMapStringEx](https://learn.microsoft.com/en-us/windows/win32/api/winnls/nf-winnls-lcmapstringex) · [List-view controls](https://learn.microsoft.com/en-us/windows/win32/controls/list-view-controls-overview).

- Package-family readback used only by the test oracle in `catalog_source`. [GetPackagesByPackageFamily](https://learn.microsoft.com/en-us/windows/win32/api/appmodel/nf-appmodel-getpackagesbypackagefamily).
