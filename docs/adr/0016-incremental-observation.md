# ADR 0016 · Incremental window observation

**Status:** Accepted (2026-12-13, validated read-only Phase 01B experiment only)

D111–D113 authorize adaptation for Core under D22. The shared queue implementation
and the Core reducer keep observation and authority separate.
[Core design](../experiments/PHASE_04_DESIGN.md).

The owner approved [D22–D24](../experiments/PHASE_01B_OWNER_APPROVAL.md) at [formal closure](../experiments/PHASE_01B_CLOSURE.md). Acceptance covers incremental reconciliation of affected groups, authoritative recovery reads, the experimental single writer, global publication version and conservative identity barriers. Invalidate stale references and reject uncertain identities. Experimental tokens grant no authority to act on real windows.

Both A and B remain experimental. Production architecture, process and thread topology, reconciliation policy, A/B selection, health interval and integration with production consumers remain open.

## Context

[D13–D19](../experiments/PHASE_01B_OWNER_APPROVAL.md) allow this experiment inside 01B. Production adoption requires owner review. [ADR 0008](0008-concurrency.md) and [ADR 0015](0015-performance.md) remain Proposed. The limited acceptance of [0005](0005-previews.md) is unchanged.

## Experimental decision and alternatives

Use one pumped writer. Revalidate affected groups from current native state and retain authoritative inventory reads on ambiguity, activation, session, recovery, overflow and explicit request. Keep one publication version and conservative lifecycle barriers. Check for queued notifications once after discovering new windows on fallback. Re-read before publishing joined work. Count both walks.

The R1 full read for every batch simplifies divergence handling but repeatedly inspects unrelated windows. Event-only reconstruction loses silent changes. Time-based reuse after CREATE cannot prove instance continuity. Row versions introduce dependency validation work. A logging thread adds shutdown and ordering risks. Defer those alternatives and the A/B choice.

## Evidence and open validation

[Results](../experiments/PHASE_01B_R2_RESULTS.md) compare processing and tail latency with contemporaneous controls. The first local policy missed a change outside the owner group. The corrected trial reduced extra identities while retaining 1000 published tags in the dwell series. Immediate lives remain unobserved. Short idle spikes, interactive logging, inaccessible rows and unobservable identical reuse remain risks. Validate the [event matrix](../experiments/PHASE_01B_WINDOW_EVENTS.md) across sessions, accessibility tools, application mixes, desktop loads and servicing revisions before adopting any policy.

The [final review](../experiments/PHASE_01B_FINAL_VALIDATION.md) documents two additional identity renewals with dwell versus 398 in R1 and 235 admissions without exported detail during A2. Concurrent reads and silent event loss limit observability. Neither mode guarantees identity continuity. See [remaining integration risks](../RISKS.md).

[Phase 02 closure](../experiments/PHASE_02_CLOSURE.md#orientaciones-experimentales-y-estado-de-adr) records the experimental findings and confirms the status and scope of this ADR.
