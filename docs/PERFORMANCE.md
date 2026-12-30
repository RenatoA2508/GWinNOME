# Performance budgets and measurement protocol

06.4 keeps app ranking local and a bounded Windows Search request separate. Diagnostic timings distinguish overview-to-app publication, provider work, logical withdrawal and drag reorganization. [Results](experiments/PHASE_06_04_RESULTS.md).

06.3 uses demand-driven storage work and coalesces only the most recent pending save. Diagnostics record load, save and projection duration without search text. [Directed measurements](experiments/PHASE_06_03_RESULTS.md).

06.2-D samples provider isolation, interactive response on a slow launch and operational coverage without indexing installed content. Resolvers start on demand and consume at most one slot each. [Results](experiments/PHASE_06_02_D_RESULTS.md).

06.2-C measures combined descriptor discovery, packaged revalidation, dispatch, HRESULT return, correlated effects and retreat while the launch worker is busy. The worker is demand-started and reuses the existing single in-flight slot. [Results](experiments/PHASE_06_02_C_RESULTS.md).

06.2-B adds targeted descriptor resolution, Authenticode validation, a short idle sample and UI response while the launch worker is blocked. Resolution runs on catalog publication and refresh. [Results](experiments/PHASE_06_02_B_RESULTS.md).

06.2-A measures file validation, permit issue and consumption, dispatch, API return, the fixture’s visible signal and the grid’s response during a substituted slow call. Process-level resource samples include Shell and catalog activity and do not isolate per-library allocation. The experiment runs a temporary launch worker on demand. [Measurements](experiments/PHASE_06_02_A_RESULTS.md).

05.4 tracks construction, policy evaluation, native readback, logical revocation and bounded trace collection. The energy time origin is the application receipt of a notification. A timer is armed only while an experimental intent is pending. O12 and K14 remain REVIEW and D25 and D26 remain open. Physical correlation in 05.5-A uses UTC and keeps handler duration separate from physical latency, API return and future confirmation time. [05.4 protocol](experiments/PHASE_05_04_TEST_PROTOCOL.md).

05.3 tracks projection and distribution, per-host creation and initial layout, session readiness, shared-DWM transfer and coordinated close. Durations measure local application-side work. The native harness samples private bytes, handles, USER, GDI and DWM counters for the tested session and repeated opens. O12, K09, K14, D25 and D26 retain their prior status. [05.3 protocol](experiments/PHASE_05_03_TEST_PROTOCOL.md).

05.2 compares placeholders and DWM with the same Inspector renderer, simulated unavailable COM provider and fixture-only inventory projection. Aggregate call times and first-link time measure application-side work. Process resource samples include the test profile and carry no attribution of shared DWM or GPU cost. The 05.1 retained bytes observation and O12 REVIEW remain independent of this characterization. [05.2 measurements](experiments/PHASE_05_02_RESULTS.md).

05.1 measures the same process before opening, with one and five controlled fixture windows, and after repeated Overview lifetime changes. Inspector diagnostics expose internal host creation, projection, layout, readiness and first host/card paint times. Process CPU, private bytes, handles, USER/GDI and thread counts come from directed Windows sampling. D25, D26, D126 and the historical budgets remain in effect. [05.1 results](experiments/PHASE_05_01_RESULTS.md).

Phase 04 keeps the existing budgets below. The integrated measurements sample startup, inventory, provider, projection, bounded idle resources and exit. The test's wall-clock probes include launch and sampling overhead. K14 remains REVIEW after formal acceptance. The roughly 12-second samples characterize those runs. Windows capture activity prevented a controlled physical 60-second sample. Wakeups, attributable GPU activity, cold startup, long-run stability and leaks require separate characterization when authorized and relevant. D25 and D26 remain open. [Core data and limits](experiments/PHASE_04_RESULTS.md).

The opening table lists product design targets. The [01A trials](experiments/PHASE_01A_CLOSURE.md) characterize a synthetic preview PoC only. Product budgets remain proposed. The decision metric is incremental impact over a matched Windows baseline. Also report absolute consumption so a shifting baseline cannot conceal a regression.

| Metric | Initial target | Interpretation and decision |
|---|---|---|
| Total idle RAM | Ideally <100 MB | Stretch goal for summed private working set across all attributed processes, decimal MB. Also report private commit and systemwide delta. Attainability depends on runtime choice. |
| Overview RAM | Ideally <200 MB | Same process metric; separately record DWM delta, shared/dedicated GPU memory and capture pool allocation. A pass on process RAM alone cannot qualify the capture strategy. Review by resolution and number of live sources. |
| Idle CPU / static panel | <0.5% of whole machine, static close to baseline | Plausible target for a blocked event loop. Normalize by elapsed time and logical CPU count, also report core-ms/s, wakeups/s and per-thread activity to avoid hiding load on many-core machines. |
| Idle GPU | No significant attributable activity above baseline noise | Expect no periodic app presents or active frame pools once static. DWM and unrelated animations may still submit work. |
| 60 / 120 / 144 Hz | 16.67 / 8.33 / 6.94 ms per refresh | Physical deadlines, not throughput claims. 60 FPS at 60 Hz is the primary target. Record p50/p95/p99 displayed intervals and number of missed refreshes. High refresh is conditional on monitor, adapter and profile. |
| First visual response | <100 ms | Measure user input → first visible Overview change, separate full layout, first live frame, and interactive-ready. Report cold/warm p95. Animation duration may exceed this. |
| Startup | Minimize | Measure process launch → first usable action and post-login load. Establish baseline and a threshold from Phase 01 hardware, with cold and warm distributions. |

Private bytes measure committed private virtual memory; working set includes resident shared pages. Report total working set, private working set and private bytes separately. Do not sum shared DLL pages repeatedly as unique physical RAM. Dedicated GPU memory, shared system GPU allocations and driver/DWM costs can overlap system accounting. Report their counters separately with adapter IDs, process attribution and uncertainty. Include settings, optional helpers, capture threads, any extension host and web runtime descendants in configurations that use them.

## Reproducible future run

1. Record Windows edition/build/UBR, drivers, CPU/logical cores, RAM, adapters/VRAM, monitor topology, resolution, DPI, refresh/VRR/HDR, power mode, thermal state, input device, app versions, project revision, profile and enabled providers. Freeze update/activity conditions across paired runs. Keep security settings intact.
2. Compare stock Windows; companion idle; same companion during interactions; companion and matched baseline under CPU/GPU/memory-heavy apps; companion and matched baseline during a borderless/exclusive game. Only add identically configured Seelen runs after explicit installation authorization. Capture baseline with the same monitor, workload, traces and sampling overhead. Randomize or alternate run order.
3. Proposed minimum per cell: 2 minutes settle, 5 minutes idle capture, 30 open/close cycles at a fixed interval, at least five independent runs. Separate first cold launch after restart and warm launches. Repeat a two-hour session plus suspend/resume, lock/unlock, hotplug and Explorer restart. Log test script/version, warm-up and missed inputs. Increase runs when dispersion overlaps decision thresholds.
4. Cross 1/5/10/20 windows (mixed aspect, minimized, occluded, protected fixture), single/multiple monitors, 1080p and 4K, same/mixed DPI (100/150/200%) and 60/120/144 Hz. Record one low-end integrated-GPU physical baseline first. Then test dedicated/hybrid and cross-adapter hosts. Repeat AC/battery at comparable charge and thermal state, low memory, CPU saturation and GPU load. Use pairwise coverage for exploration; rerun worst cells and standard baseline for each backend.
5. Mark input received, model ready, first UI commit, first displayed frame where observable, preview ready, dismissal and pool release. Use monotonic timestamps; identify display period and compositor latency. Correlate WPR/ETW with presentations; DWM-managed thumbnails may have no app Present per update. High-speed external capture can validate true input-to-photon latency. Never label submission-to-present as physical latency.
6. Publish scenario manifest, raw local traces with privacy review before sharing, counters, per-run distributions, median plus range/uncertainty across runs, tail latency and stutter counts, cold/warm data, battery drain and foreground workload delta. Retain failures, dropped trace events and tool overhead. Reject a backend if it strands state, captures when hidden, causes persistent idle presents or repeatedly misses the primary deadline under the agreed baseline. Review stretch budgets with owner before relaxing them.

| Tool | Role and limit |
|---|---|
| ETW, WPR and WPA | WPR records CPU scheduling, allocations, power and graphics events; WPA correlates stacks, threads and app markers with DWM. Some profiles require lab admin, never product admin. [Tracing tools](https://learn.microsoft.com/en-us/windows/win32/etw/event-tracing-tools) |
| GPUView | Diagnose queue contention, scheduling gaps and transfer activity on a reduced failing trace. Heavy tracing can perturb results. [GPUView](https://learn.microsoft.com/en-us/windows-hardware/drivers/display/using-gpuview) |
| PresentMon | Frame/display event timing for presenting processes. Compositor-owned updates require separate evidence. [Capture metrics](https://github.com/GameTechDev/PresentMon/blob/main/README-CaptureApplication.md) |
| PerfMon | Repeatable private bytes/working set, handles, threads, processor time and GPU engine counters; align samples with trace markers. |
| Visual Studio Profiler | Attribute CPU hot paths, allocations and contention in controlled diagnostic runs. Reconfirm optimized release behavior. |
| PIX | Optional deep investigation of a supported DirectX workload, particularly D3D12 GPU captures. Unsuitable as an end-to-end desktop benchmark. [PIX](https://devblogs.microsoft.com/pix/) |

## Shared performance policy

Maximum Fidelity keeps full transitions and permitted live previews on visible cards. Balanced starts with the same layout and reduces expensive blur or live texture count when measured deadline/memory pressure persists; use hysteresis before restoring quality. Maximum Performance uses simpler fills, shorter optional motion and fewer live WGC previews or static icons; DWM controls its own thumbnail frame production, so a requested cap is not a DWM throttle. All profiles preserve window identity, navigation, hit targets, focus and accessibility. Reduced motion, consent and foreground fullscreen override all profiles.

Use generation-based invalidation, on-demand COM providers, adapter-local GPU paths and bounded queues. Start with a proposed 16 MiB decoded icon LRU and at most two simultaneously active WGC sources in Balanced trials; record evictions and scale with measured pressure before adoption. Static chrome uses no animation timer. Do not keep offscreen page captures or full-size CPU copies. Measure bounds on auxiliary threads and startup IO before adding workers.

[01B experimental metrics](experiments/PHASE_01B_TEST_PROTOCOL.md) apply only to this PoC.

[01B measurements](experiments/PHASE_01B_RESULTS.md) include a 90-run matrix, paired long idle samples and a two-hour active session. R1 B15 remains FAIL due to individual p95/p99 and long idle CPU misses. No product budget has changed.

## 01B-R2

[Per-run results](experiments/PHASE_01B_R2_RESULTS.md) retain the [original budgets](experiments/PHASE_01B_R2_TEST_PROTOCOL.md). At 20 windows internal p95 on correlated movements reached 0.7473 ms in A and 0.8390 ms in B across five trials each. All reference long idle runs met the limit. The original R2 report retains its conservative B15 FAIL for short idle misses. Source workload varies significantly. The detailed logger and independent audit have measurable costs. Compare equivalent modes and include membership walks in enumeration totals.

### B15 owner decision · 2026-12-13

[D20](experiments/PHASE_01B_CLOSURE.md) assigns **PASS WITH LIMITATIONS** to B15 R2. The predeclared CPU qualification is Idle at N=20 with 120 s settling and 300 s idle. All ten observers met ≤0.1% of machine CPU individually. Normal internal latency met p95 ≤50 ms and p99 ≤100 ms per run and in aggregate. Private working set and private commit stayed within 20 MiB and 32 MiB respectively. D10 and D16 retain all original thresholds.

The [final review](experiments/PHASE_01B_FINAL_VALIDATION.md) retains 9/60 short Matrix intervals and 3/4 exploratory Health intervals above 0.1%. Fixture inactivity can coincide with observer work. These characterization samples remain in the record. D26 defers further study of diagnostic rendering, independent auditing, telemetry and message loop interference. T3 measures model publication. Monitor costs require separate accounting. Physical wakeups remain NOT MEASURED. ADR 0015 remains Proposed.

## 01C

[C12](experiments/PHASE_01C_RESULTS.md) measures one 30 s settle plus 120 s idle interval, normalized by actual duration and logical CPUs. The [protocol](experiments/PHASE_01C_TEST_PROTOCOL.md) limits command timing to reception through model application. The [C07 record](experiments/PHASE_01C_C09_INCIDENT.md) includes 25 Toggle commands across 20 intervals, including ambiguous trials. Nearest-rank p95 was 0.6072 ms and p99 equalled the maximum of 0.6764 ms. The tail estimate is uncertain. Product budgets remain proposed. Historical idle and latency measurements predate the retained controller in ce5b690. [Scope of the final review](experiments/PHASE_01C_FINAL_VALIDATION.md).

## 02

[D70 and G09–G10](experiments/PHASE_02_TEST_PROTOCOL.md) set separate experimental video and resource goals. The telemetry measures application calls and logical ownership, plus process memory and DXGI budget. Presentation events, physical response and GPU-engine samples need external attribution. Compare private resident memory and private commit separately. The short [results](experiments/PHASE_02_RESULTS.md) and longer scenarios have separate observation windows. ADR 0015 remains Proposed.

## Application catalog · 06.1

Enumerate on entry or explicit refresh. A single Shell job can be in flight. Text values are bounded to 1,024 rows, with up to 256 display-name units and 2,048 identity units per row. The page shows at most 32 entries. Icon requests use batches of up to eight and a 64-entry cache at one DPI size capped at 96 px. The native image list holds the current page and one shared fallback. The Inspector diagnostics report aggregate icon cache bytes when the grid is open. CPU and process resource samples, cache bytes and estimated snapshot payload are recorded separately. [G16 results](experiments/PHASE_06_01_RESULTS.md).
