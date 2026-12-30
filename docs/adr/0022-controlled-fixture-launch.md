# ADR 0022 · Controlled fixture launch

**Status** Proposed. D182–D187 authorize the integrated 06.2-A experiment. Acceptance requires independent audit and Renato’s express decision. [Mandate](../experiments/PHASE_06_02_A_OWNER_MANDATE.md) · [Design](../experiments/PHASE_06_02_A_DESIGN.md).

Application Grid is the sole issuer. A native button accepts a matching press and release in the active grid, with the native input source, the selected identity and the visible row verified before issuing. The catalog uses an isolated fixture identity and continues to publish immutable generations. Search terms and ranking have no operational consumer. The Windows adapter has exactly one typed destination with a build-pinned fixture digest and an initial handle-based file and directory identity. It needs both the experimental build and explicit runtime opt-in in the qualified G16 session.

The job holds its own state on a demand-started STA. The UI drains admitted invalidations and consumes a single permit after the worker’s validation result. A synchronized handoff arbitrates revocation and the worker’s last context and identity readbacks before the call. Shell request, return, and window effect have distinct milestones. The STA closes its process handle and the Inspector retains independent recovery. [Security](../SECURITY.md).

Alternatives considered include launching inside the UI, which ties grid dismissal to native latency, and reusing either the catalog STA or the activation pilot, which couples distinct failure and authority domains. A separate helper process would isolate a hung Shell handler at the cost of a new process and IPC. Launching from an AppsFolder PIDL expands Shell delegation, and `CreateProcessW` alters the approved Shell contract. Wider destination classes and packaged activation require a separate decision.

The validation separates backend substitution, a real automated pilot and owner operation. Physical input across assistive technologies, other Windows versions, Shell policy changes and launches outside the fixed fixture remain open. The Shell resolves the path in its own operation. File handles and readbacks do not make that operation atomic.
