# ADR 0019 · Core integration boundaries

**Status** Proposed for acceptance after Phase 04 validation. Renato authorized
implementation in [D105–D129](../experiments/PHASE_04_OWNER_APPROVAL.md).

**Decision under test.** One standard-user companion with a main-thread state
writer and optional pumped STA for public workspace observation. The portable
domain is a static library, the Windows adapters are a static library, and the
application and Inspector form the Windows executable. Snapshots carry projected
logical IDs. Observation identifiers convey zero authority over foreign windows.

**Alternatives.** A thread for all observation would add asynchronous ordering
to the main inventory and couple its freshness to Windows calls with different
failure modes. Inline COM would put the inspector and inventory behind the
provider. An auxiliary process could make the containment of a permanently
blocked STA stronger and would require IPC, another process lifetime and
specific owner authorization. The selected boundary passes values and can be
moved across a process boundary if evidence warrants a revision.

**Evidence.** 01B's bounded queue, identity barriers and owner-group reconciliation
provide the observation base. Phase 03 validated partial grouping and supplied
the value model and graphics fallback. The integrated implementation and its
limited recovery coverage are recorded in the [design](../experiments/PHASE_04_DESIGN.md),
[protocol](../experiments/PHASE_04_TEST_PROTOCOL.md) and
[validation](../experiments/PHASE_04_VALIDATION.md).

**Pending validation.** Independent audit and G16 walkthrough, Fedora 45 native
replay, sustained resources and physical transitions including Modern Standby.
The monoprocess shares fate with the STA during shutdown if COM never returns.
Windows can terminate the identified instance independently. That is an
emergency path. D22, D44 and REVIEW general of G12 remain in effect.
ADRs 0007, 0008, 0013 and 0015 remain Proposed.
