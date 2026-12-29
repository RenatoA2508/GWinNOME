# ADR 0019 · Core integration boundaries

**Status** Accepted exclusively for the integrated observational architecture
validated in Phase 04 under D132. [Formal closure](../experiments/PHASE_04_CLOSURE.md) ·
[Owner authorization](../experiments/PHASE_04_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026).

**Accepted architecture.** One modular standard-user companion with a
main-thread logical state writer, a bounded event queue, incremental
reconciliation and authoritative readback. The portable domain and Windows
adapters are separate static libraries. The application and bilingual Session
Inspector form the Windows executable with typed internal contracts,
Direct2D/DirectWrite and native Win32 fallback, safe mode and independent
recovery. Immutable snapshots carry observational IDs. An optional pumped STA
supplies generation-correlated results for public workspace observation.
Explorer and DWM remain active. Windows retains authority over real desktops.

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

**Audited evidence.** The corrected Windows build passed 24/24 directed tests
in Release and Debug. Renato's native Fedora 45 run passed 11/11. His G16
walkthrough received PASS WITH LIMITATIONS. A spontaneous STA
quarantine occurred in normal operation with the inventory still current.
[Physical and portable evidence](../experiments/PHASE_04_PHYSICAL_PORTABLE.md).

**Remaining limits.** Sustained resource use, the cause and frequency of
spontaneous quarantine, an indefinite native COM block, and the internal
Modern Standby barrier remain open. A logical deadline can revoke a request
while the physical call continues. If COM never returns, the process can
remain alive during shutdown. Windows can terminate the identified instance
as an independent emergency route. Consumers of desktop membership must
check `workspace_freshness` and the applicable generations since prior
observations can be stale. Compatibility is limited to the tested
environments. K09 and K14 remain REVIEW. D22, D44 and the general G12 REVIEW
remain in effect. ADRs 0007, 0008, 0013 and 0015 remain Proposed. External
mutation, capture, private integration, Explorer replacement and global
hotkeys are outside the accepted boundary. [Residual risks](../experiments/PHASE_04_CLOSURE.md#limitaciones-y-condiciones-para-incrementos-autorizados).

05.4 reuses the accepted observational boundary for a proposed interaction
gate. Native readback reports a disposition to the UI writer. The linked
application has blocked external authority, and the test executor belongs
to the portable test target. [Design](../experiments/PHASE_05_04_DESIGN.md) ·
[ADR 0020 Proposed](0020-activities-overview.md).
