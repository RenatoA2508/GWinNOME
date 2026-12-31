# GWinNOME development instructions

1. Start with docs/PROJECT_CONTEXT.md, docs/ROADMAP.md and docs/adr/README.md. Read the current README, relevant design documents, requirements, risks and ADRs before changing the project.
2. Respect Accepted ADRs and explicit owner decisions. Proposed choices need review before becoming commitments.
3. Limit changes to the authorized task and phase. Obtain express authorization before starting implementation after Phase 00.
4. Justify stack changes with evidence and obtain owner approval.
5. Prioritize low resource use, startup responsiveness, latency and stability on the owner's hardware.
6. Prefer documented native Windows APIs and check capability and permission at runtime.
7. Isolate any justified undocumented API, record supported revisions, disable on uncertainty, provide fallback and recovery.
8. Add dependencies only for a concrete need, after reviewing footprint, maintenance and licensing.
9. Prefer OS events, invalidation and bounded reconciliation over permanent polling.
10. Introduce abstractions only for an actual boundary or tested use.
11. Use modern safe C++, RAII, explicit resource ownership, bounded lifetimes and appropriate COM apartments.
12. Maintain logical module boundaries and an event-driven core; justify extra processes, threads or libraries.
13. Preserve working features, accessibility, translations and the user's existing changes.
14. Evaluate affected callers, failure paths, retries and compatibility to prevent regressions.
15. Run relevant available tests and inspect deliverables before completion. Verify Windows behavior on Windows.
16. Update the documentation for each material change, including capability or compatibility changes.
17. Update CHANGELOG.md for relevant project changes.
18. Record significant architectural decisions in docs/adr with status, alternatives, evidence and pending validation.
19. Keep implementation independent. Review the exact license and notices before copying external code, assets or fonts.
20. Respect UAC, Defender, protected content, secure desktops and session/integrity boundaries. Keep standard-user operation.
21. Never make irreversible system changes; provide tested independent restoration for any external mutation.
22. Record source URLs, revision, file/symbol and consultation date for technical findings.
23. Distinguish verified source facts, design proposals, hypotheses and measured results.
24. Claim a test or benchmark only when it was actually run; report environment and results.
25. Report errors, denied permissions, missing hardware and unresolved validations explicitly.
26. End verified tasks with a coherent descriptive local commit when Git is configured. Review staged paths and exclude unrelated owner work.
27. Do not push, publish releases or change repository visibility without explicit authorization.
28. Keep this repository the source of truth for future sessions; update indexes and cross-references.
29. Never store secrets, credentials, personal window contents or sensitive user information in the repository.
30. Leave a handoff that identifies current phase, decisions, verification performed and next authorization gate.

## Current authorization

[07.1 and 07.1-B are ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_07_01_CLOSURE.md) under D258. D259 accepts ADR 0028 within the accredited scope. D254 retains the existing 06.2 G16 binding and launch authority for Dash. D260–D266 authorize [07.2 AppBar and Native Tray](docs/experiments/PHASE_07_02_OWNER_MANDATE.md) on main after the standalone closure. [07.2 remains open](docs/experiments/GWinNOME-FASE-07-02-HANDOFF.md) for controlled G16 verification, independent audit, the owner walkthrough and express approval. ADR 0029 stays Proposed. The first real reservation and recovery trials require the disposable environment and independent rescue route specified in the mandate.

[Phase 04 — ACCEPTED WITH LIMITATIONS](docs/experiments/PHASE_04_CLOSURE.md) is closed after independent ChatGPT audit and Renato’s express approval. D130–D138 govern this documentary closure in main with local commits only. The [handoff](docs/experiments/GWinNOME-FASE-04-HANDOFF.md) records the reusable observational Core and its limits. D139–D164 approve the Phase 05 design. The [owner mandate](docs/experiments/PHASE_05_OWNER_APPROVAL.md) and the subsequent owner approval establish 05.1 and [05.2](docs/experiments/PHASE_05_02_CLOSURE.md) as Accepted with Limitations and initially authorized 05.3. [05.3 is Accepted with Limitations](docs/experiments/PHASE_05_03_CLOSURE.md). Renato accepted [05.4 with limitations](docs/experiments/PHASE_05_04_CLOSURE.md), approved D165–D167 within their conditions and authorized [05.5-A](docs/experiments/PHASE_05_05_OWNER_MANDATE.md) for directed D44 validation and pilot preparation. D153, D154 and D158 remain in effect. D137 applies. Renato accepted [05.5-A with limitations and approved D168](docs/experiments/PHASE_05_05_A_CLOSURE.md) after independent review and specifically authorized [05.5-B](docs/experiments/PHASE_05_05_B_OWNER_MANDATE.md). Renato approved [05.5-B](docs/experiments/PHASE_05_05_B_CLOSURE.md) and [Phase 05](docs/experiments/PHASE_05_CLOSURE.md) as Accepted with Limitations after independent audit. D166 and D168 retain their scopes. Real fixture requests require successful prior directed verification in Release and Debug. Renato approved D169–D174 and authorized exclusively [06.1 Application Grid and Application Catalog](docs/experiments/PHASE_06_01_OWNER_MANDATE.md). D169 accepts ADR 0020 within the accredited Phase 05 scope and exact D168 boundary. The [06.1 handoff](docs/experiments/GWinNOME-FASE-06-01-HANDOFF.md) records the accredited implementation. [06.1 is Accepted with Limitations](docs/experiments/PHASE_06_01_CLOSURE.md). D175–D181 accept the accredited scope of ADR 0021 and authorize [06.1-B and documentary preparation of 06.2](docs/experiments/PHASE_06_01_B_OWNER_MANDATE.md). [06.1-B is Accepted with Limitations](docs/experiments/PHASE_06_01_B_CLOSURE.md) under D188. D182–D187 authorize exclusively [06.2-A Controlled Launch Foundation](docs/experiments/PHASE_06_02_A_OWNER_MANDATE.md) and documentary preparation of 06.2-B and the 06.2-C route. Real launch is opt-in, restricted to the qualified G16 build and fixture after directed Release and Debug verification. The [06.2-A handoff](docs/experiments/GWinNOME-FASE-06-02-A-HANDOFF.md) records the completed real automated pilot, directed validation and physical review guide. [06.2-A is Accepted with Limitations](docs/experiments/PHASE_06_02_A_CLOSURE.md) under D195 and D196. [06.2-B](docs/experiments/PHASE_06_02_B_OWNER_MANDATE.md) is authorized under D189–D194 and D197. Real trials require directed Release and Debug verification. [06.2-B is Accepted with Limitations](docs/experiments/PHASE_06_02_B_CLOSURE.md) under D198 and D199. [06.2-C](docs/experiments/PHASE_06_02_C_OWNER_MANDATE.md) is authorized under D200–D207, with Release and Debug gates before packaged pilots. The [06.2-C handoff](docs/experiments/GWinNOME-FASE-06-02-C-HANDOFF.md) records the review gate. [06.2-C is Accepted with Limitations](docs/experiments/PHASE_06_02_C_CLOSURE.md) under D208 and D209. [06.2-D](docs/experiments/PHASE_06_02_D_OWNER_MANDATE.md) is authorized under D210–D218. The [06.2-D handoff](docs/experiments/GWinNOME-FASE-06-02-D-HANDOFF.md) records the delivery. [06.2-D](docs/experiments/PHASE_06_02_D_CLOSURE.md) and [consolidated 06.2](docs/experiments/PHASE_06_02_CLOSURE.md) are Accepted with Limitations under D219–D221. D222–D230 authorize [06.3](docs/experiments/PHASE_06_03_OWNER_MANDATE.md). [06.3](docs/experiments/PHASE_06_03_CLOSURE.md) is Accepted with Limitations under D231–D233. D234–D240 authorize exclusively [06.4](docs/experiments/PHASE_06_04_OWNER_MANDATE.md). [06.4](docs/experiments/PHASE_06_04_CLOSURE.md) and [Phase 06](docs/experiments/PHASE_06_CLOSURE.md) are Accepted with Limitations under D241–D244. The [06.4 handoff](docs/experiments/GWinNOME-FASE-06-04-HANDOFF.md) records the remaining limits. [Phase 07.1 Integrated Top Bar and Dash](docs/experiments/PHASE_07_01_OWNER_MANDATE.md) is authorized under D245–D252. [07.1 handoff](docs/experiments/GWinNOME-FASE-07-01-HANDOFF.md) records the accepted scope. Phase 08 requires independent authorization. [Phase 03](docs/experiments/PHASE_03_CLOSURE.md) remains closed with limitations under D97–D104. D22, D44, D79 and D103 remain in effect. D25 and D26 remain open. D46 applies exclusively to historical 01C validation.

[05.1 handoff](docs/experiments/GWinNOME-FASE-05-01-HANDOFF.md) records the delivered increment and its review gate.

[05.2 handoff](docs/experiments/GWinNOME-FASE-05-02-HANDOFF.md) records the experimental DWM transport, remaining validation and next authorization gate.

[05.5-A handoff](docs/experiments/GWinNOME-FASE-05-05-A-HANDOFF.md) records the directed verification, evidence custody and pending causal D44 test. D44 stays open outside the D168 exception.

[05.5-B handoff](docs/experiments/GWinNOME-FASE-05-05-B-HANDOFF.md) records the integrated fixture-only authority, directed Release and Debug verification, and the completed physical pilot, evidence custody and closure.

[05.4 handoff](docs/experiments/GWinNOME-FASE-05-04-HANDOFF.md) records the integrated assessment, closure and remaining causal D44 validation. The 05.4 assessment remains observational.

[05.3 handoff](docs/experiments/GWinNOME-FASE-05-03-HANDOFF.md) records the coordinated multi-monitor implementation and its formal closure.
