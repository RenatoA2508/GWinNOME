# Fase 08.1 · Mandato de reinicio e implementación

Renato autorizó el 31 de diciembre de 2026 el reinicio con Codex y ratificó literalmente [D271–D285](PHASE_08_01_OWNER_APPROVAL.md). El entregable es Integrated Workspace Overview en `gwinnome.exe`. La puerta de revisión exige auditoría independiente de ChatGPT y aceptación expresa de Renato.

## Restauración verificada

La raíz era `GWinNOME`, con remoto SSH oficial de RenatoA2508/GWinNOME, rama `main`, índice y checkout limpios. HEAD, `origin/main` y la punta obtenida con `git ls-remote origin refs/heads/main` coincidían en `ce356fac2e793e3fe71fb76e34830dbad37aea1b`. Se inspeccionaron los padres, rutas y propósitos de los tres commits consecutivos de 08.1. En orden de reversión fueron `ce356fac2e793e3fe71fb76e34830dbad37aea1b`, `b5a87b8c9183538f7e1d63b39389d5e262b7cb0b` y `f4d2819b3042578d5ba05196cc9593f3c4756eef`. El commit local de reversión `aee97e7925b43b5d75d48283c68f7de7492fe1cc` y `d912b6ba8779bfbec5178de9327b799e1ff1daba` tienen el mismo árbol Git `32319c7d1abcd9e88d8d69a15f5e0cfdc4807491`. El historial conserva el expediente descartado.

## Alcance y condiciones

- Integrar el selector y la proyección de escritorios observados en el Core y Activities Overview. Mantener un modelo global, teclado y puntero, ES/EN, accesibilidad, Escape, F5, salida y recuperación. Conservar Grid, búsqueda, favoritos, Dash, Top Bar y AppBar.
- Usar únicamente `GetWindowDesktopId` e `IsWindowOnCurrentVirtualDesktop` para pertenencia. Separar selección local, escritorio activo y generaciones. Tratar resultados ausentes, contradictorios, parciales y obsoletos. Mantener las tarjetas de otros escritorios estáticas y conservadoras.
- Mantener D22, D44, D154, D158, D166 y D168 dentro de sus alcances, así como las autoridades de 06.2 y 07.2. Operar como usuario estándar en Nivel 1 con Explorer y DWM. Quedan fuera del mandato las mutaciones externas, API privadas, movimiento de ventanas, automatización de Task View, entrada sintética para cambios de escritorio, hooks globales nuevos, inyección, WGC y ampliaciones de DWM Thumbnails.
- Compilar incrementalmente con MSVC, SDK, CMake y CTest. Verificar Windows Release, Debug y GCC portable por entorno. Ejecutar WM01–WM10 con alcance acreditable y preparar un recorrido físico compacto después de las comprobaciones automatizadas pertinentes. Aplicar D79, D103 y D137.
- Documentar diseño, ADR 0030 Proposed, resultados reales, huellas y handoff. Entregar en `main` local sin publicación. El estado de 08.1 queda en REVIEW. Las fases 08.2–08.4 y 09 quedan fuera del mandato.

## Incremento correctivo 08.1-R

La [autorización expresa D286](PHASE_08_01_OWNER_APPROVAL.md#d286--autorización-expresa-de-081-r) comprende R01 coordinación de foco y ciclo de vida entre hosts y Grid, R02 pertenencia de otros escritorios por la cadena pública existente, R03 nomenclatura y navegación visual, R04 composición alfa del Dash y R05 distribución local. La revisión inicial limpia `ceb98cd029f0bc21df36c8310a244e5f9b3fa775` coincidía con `origin/main` y GitHub al verificarla. Se preserva la implementación existente. D22, D44, D271–D285 y las autoridades acotadas de 05.5-B, 06.2 y 07.2 conservan su alcance.

Se aplican D79, D103 y D137 con los bancos existentes, Release, Debug, GCC en WSL2 y una guía física compacta. Los casos históricos de primer plano conservan sus oráculos y fallos. Los vídeos y capturas comunicados se registran como evidencia física parcial. La entrega se registra localmente en `main`, con huellas, dictamen REVIEW y ADR 0030 Proposed. El recorrido sobre Task View requiere acciones voluntarias de Renato.
