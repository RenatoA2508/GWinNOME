# Handoff · 07.1 Integrated Top Bar and Dash

07.1 se entrega para auditoría independiente de ChatGPT y recorrido de Renato en la G16. D245–D252 fueron aprobadas expresamente antes de la implementación. Base oficial `9c9c2d0`, autorización local `2da3784`. [Mandato](PHASE_07_01_OWNER_MANDATE.md) · [ADR 0028 Proposed](../adr/0028-companion-top-bar-and-dash.md).

Abrir `out/phase071/app/Release/gwinnome.exe --es`. El Inspector ofrece **Barra superior**. Desde la barra, **Actividades** abre Overview. El Dash en el monitor de entrada proyecta las favoritas persistentes y **Aplicaciones** abre el Grid. Intro o doble clic sobre una favorita enfoca su ficha en la vista de favoritos del Grid. Escape vuelve de Grid a Overview, cierra Overview o retira la barra según la superficie enfocada. [Diseño](PHASE_07_01_DESIGN.md) · [Recorrido y compilación](PHASE_07_01_MANUAL.md).

Los [resultados](PHASE_07_01_RESULTS.md) incluyen revisión, entorno, matriz, mediciones, registros y limitaciones. La barra usa orden Z normal y geometría observada. La llegada de barreras retira la superficie. El modo seguro y la recuperación por Inspector o por el proceso propietario conservan sus rutas. La cobertura física de Narrador, DPI mixto, Modern Standby y compatibilidad extendida permanece pendiente. Los pendientes históricos y D25/D26 conservan su alcance.

El [diseño preliminar de AppBar y Native Tray](PHASE_07_02_APPBAR_TRAY_PROPOSAL.md) se limita a la ruta documental desde 01D. El siguiente punto de decisión es la auditoría y el recorrido, seguidos de la decisión expresa de Renato sobre 07.1 y ADR 0028. Una implementación de 07.2 o Fase 08 exige autorización independiente. D22, D44, D79, D103, D137, D154, D158, D166 y D168 siguen vigentes.
