# Handoff · Fase 02 cerrada

**FASE 02 — ACCEPTED WITH LIMITATIONS.** Renato aprobó el dictamen y D75–D80 el 28 de diciembre de 2026. Punto de partida verificado en main local, origin/main y punta oficial: `59faf72ecbda0b06be3097c2675c0c09a00e40cb`. El registro de cierre se localiza con `git log -1 --diff-filter=A -- docs/experiments/PHASE_02_CLOSURE.md`. [Cierre y matriz definitiva](PHASE_02_CLOSURE.md) · [Decisiones](PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026).

## Evidencia para reutilizar

- [Resultados originales](PHASE_02_RESULTS.md) y [complemento](PHASE_02_COMPLEMENT.md) conservan A–D, Windows Release y Debug, humo, matriz, ciclos, estabilidad, memoria B/C, C04 ambiental y el bloqueo WGC seguido de la repetición corregida.
- [Validación final](PHASE_02_FINAL_VALIDATION.md) reúne 14/18 multimonitor a 60 Hz, piloto independiente 2/2, los cuatro bloques físicos y Fedora 45 Workstation nativo 3/3. El registro de Fedora 45 pertenece a 02. D46 acredita exclusivamente 01C sobre Fedora 44 nativo.
- [G12 dirigido](PHASE_02_G12_DISPLAY_VALIDATION.md) documenta el PASS optativo con un fixture y retirada lógica 35,284 ms después de Off. El FAIL original y su incertidumbre se conservan. G12 general sigue REVIEW. D44 permanece pendiente.
- [Custodia](evidence/02/README.md#custodia-y-verificación-de-cierre) fija paquetes, rutas, SHA-256 externos y comprobaciones internas. Codex verificó directamente los ZIP. La revisión independiente de ChatGPT cubre la documentación publicada y el registro Fedora original. La revisión directa independiente de ambos ZIP definitivos sigue pendiente. El cierre se documentó con la evidencia existente.
- [Diseño](PHASE_02_DESIGN.md) · [Protocolo](PHASE_02_TEST_PROTOCOL.md) · [Entorno y reproducción](PHASE_02_WINDOWS.md). Consultar los manifiestos para las revisiones y hashes de binario por ventana. PresentMon portable 2.6.1 encontró ETW denegado en usuario estándar. El dato visible sigue NOT MEASURED.

## Condiciones para continuar

A queda como referencia diagnóstica Direct2D/DirectWrite. B queda como candidato prioritario DirectComposition para superficies propias. C prioriza miniaturas DWM dentro de ADR 0005. D queda como complemento experimental WGC acotado. Los ADR 0003/0004/0007/0008/0015 siguen Proposed. Los ADR 0016–0018 conservan exclusivamente sus alcances experimentales 01B–01D. [Índice de ADR](../adr/README.md).

Conservar la ASUS ROG Strix G16 como equipo principal, Windows 11 x86-64 como objetivo, Fedora 44 GNOME como referencia original y Fedora 45 como Linux nativo actual. Mantener Nivel 1, usuario estándar, límites de captura y sesión, fallback y recuperación independiente. D22 mantiene la prohibición de usar tokens experimentales para operar sobre ventanas reales. D44 bloquea las operaciones afectadas hasta validar la barrera de Modern Standby. Mantener aisladas las rutas de energía sin acreditar.

En trabajo futuro autorizado, partir de la matriz cerrada y de los riesgos residuales concretos. Priorizar un entregable ejecutable por incremento, pruebas proporcionales, recorridos manuales compactos y evidencia reproducible. Resolver los requisitos pendientes de la funcionalidad que los necesita. Las partes independientes pueden avanzar bajo aislamiento seguro dentro de una autorización expresa. [Método y riesgos](PHASE_02_CLOSURE.md#método-para-trabajo-futuro-autorizado).

**D22 Y D44 PERMANECEN VIGENTES.**

**FASE 03 Y POSTERIORES SIN AUTORIZACIÓN.** El siguiente inicio requiere una autorización independiente de Renato.
