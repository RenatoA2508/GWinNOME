# ADR 0027 · Local search and grid interaction

**Status** Accepted under D242 exclusively for the accredited local search and grid interaction. Folder creation and navigation UX and drag animations remain limitations under D243. [Closure](../experiments/PHASE_06_04_CLOSURE.md).

Overview starts a search visit in its existing Application Grid. The catalog, exact app identities, ranker, organization and launch admission remain shared. The UI publishes window-owned groups for apps, indexed filenames and a short settings reference. Windows Search is queried through its documented read-only OLE DB provider on a demand-driven worker. A generation identifies the current query and a bounded slot holds only its newest replacement. Asynchronous release can outlive a visit.

Files keep scoped index paths and labels in memory. Settings entries are bilingual reference topics with local identifiers. Neither group participates in launch admission. Directory recursion, a custom index, URI enumeration and a separate catalog were considered. Keeping the OS index and an informational settings list confines permissions, durability and maintenance.

Grid folder tiles and internal mouse capture use 06.3's stable identities and store. A drop revalidates the visible generation, changes only organization, and revokes any launch gesture. Native controls, keyboard movement and conventional Inspector recovery remain available. [Design](../experiments/PHASE_06_04_DESIGN.md) · [Results](../experiments/PHASE_06_04_RESULTS.md).
