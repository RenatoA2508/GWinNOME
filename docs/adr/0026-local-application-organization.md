# ADR 0026 · Local application organization

**Status** Accepted under D232 within the accredited organization and persistence scope. [Closure](../experiments/PHASE_06_03_CLOSURE.md).

An organization model holds exact observational catalog identities, ordered favorites, application order, and single-level local folders with opaque numeric IDs. Application Grid projects regular, favorite and folder views from the snapshot and organization. Text search operates over the whole catalog with the existing ranker. Reappearing identities recover their preferences. Explicit cleanup requires a complete published snapshot.

The versioned UTF-8 store uses the current user's LocalAppData and fixed files. A bounded worker loads and coalesces writes off the interface. The writer uses a separate lock, validates the observed revision before replacement and preserves the previous valid state as a backup. A future schema blocks writes. The file contains no launch descriptors or approvals. [Design](../experiments/PHASE_06_03_DESIGN.md).

Alternatives considered include storing organizational metadata with Shell shortcuts, which would mutate the Windows surface, and using a database or adding a JSON library for a bounded fixed schema. The dependency-free format and native controls cover the authorized operations. Perceived accessibility, physical IME behavior and shutdown on impaired storage remain review concerns.
