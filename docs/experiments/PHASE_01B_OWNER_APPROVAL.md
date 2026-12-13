# Decisiones del propietario · 12 de diciembre de 2026

Mandato directo para GWinNOME sobre `main` en `1e10c8688715a779c958f229919290f4dc8810f5`. Estos identificadores son locales a esta autorización. [Dictamen](PHASE_01A_CLOSURE.md) · [Transición](PHASE_01B_TRANSITION.md) · [B01–B18](PHASE_01B_TEST_PROTOCOL.md) · [ADR](../adr/README.md)

| ID | Decisión y alcance |
|---|---|
| D01 | Cerrar 01A con excepción del protocolo individual incompleto. Basta la matriz sintética R2 para este experimento. |
| D02 | Aceptar la cobertura visual disponible con excepción de la medición óptica y el desglose pendiente. Conservar los límites y el seguimiento del dictamen, incluida la primera imagen en 02. |
| D03 | Aceptar DWM Thumbnails como vía principal dinámica para fuentes elegibles en el alcance validado. Renderer abierto, WGC y DirectComposition complementarios en estudio. |
| D04 | Aprobar SetWinEventHook OUTOFCONTEXT y EnumWindows para observación y reconciliación. |
| D05 | Usar identidad lógica propia, generaciones e invalidación conservadora. |
| D06 | Ensayar escritor único y bucle de mensajes. Trabajadores acotados solo si se justifican en el PoC. |
| D07 | Comparar modo reactivo con variante de salud de baja frecuencia. |
| D08 | Probar ventanas sintéticas y una selección limitada de aplicaciones reales sin capturar contenido. |
| D09 | Ampliar a 01B C++20, MSVC x64, Win32, CMake y CTest, sin nuevas dependencias externas. |
| D10 | Aprobar B01–B18 y los umbrales experimentales del mandato. Cambiarlos requiere aprobación. ADR 0015 sigue propuesto para producto. |
| D11 | Autorizar exclusivamente implementación experimental inicial, verificación y entrega de 01B. La aceptación necesita pruebas físicas, revisión y aprobación expresa. No iniciar 01C ni fases posteriores. |
| D12 | Mantener público el repositorio durante el desarrollo. Sustituye la decisión privada original. Cada push, release, cambio de licencia o divulgación de evidencia sensible requiere autorización independiente. |

Se mantienen LICENSE y las fronteras de usuario estándar. Sin integración entre el modelo y las miniaturas en esta fase. Los ADR 0007, 0008, 0014 y 0015 permanecen Proposed.

## Ampliación del 13 de diciembre de 2026

Mandato directo sobre main y origin/main en `a06dee2193cb0b3fc8b198ff1ae5d62ff67c77e1`, comprobados por Git y ls-remote. El propietario ya subió R1. D01–D12 siguen vigentes. [Plan](PHASE_01B_R2_PLAN.md) · [Protocolo previo](PHASE_01B_R2_TEST_PROTOCOL.md).

| ID | Decisión |
|---|---|
| D13 | Autorizar exclusivamente la segunda iteración experimental 01B-R2, investigación, código del PoC, compilación, pruebas, medición y documentación. |
| D14 | Introducir reconciliación incremental y conservar reconciliación completa autoritativa. |
| D15 | Investigar continuidad y CREATE tardío, reducir renovaciones evitables preservando la invalidación segura. |
| D16 | Mantener todos los presupuestos y criterios originales sin excepción para B15. |
| D17 | Conservar A y B, estudiar intervalos de salud y aplazar la elección para producción. |
| D18 | Medir por separado enumeración, consultas nativas, reconciliación, telemetría y publicación. |
| D19 | Realizar la batería física completa sobre la revisión corregida. Requiere participación del propietario. |

01B permanece abierta. Sin autorización de aceptación, 01C, fases posteriores, cambios de producto ni nuevos pushes.

## Cierre formal del 13 de diciembre de 2026

El propietario aprobó expresamente D20–D28 sobre la [auditoría publicada](PHASE_01B_FINAL_VALIDATION.md) en `f54bd56a5cbbde6fdb137b7e44e7c7b1e3f65fe2`. Las autorizaciones anteriores se conservan en su contexto histórico. El [cierre definitivo de 01B](PHASE_01B_CLOSURE.md) recoge la matriz B01–B18, los presupuestos, las excepciones y el seguimiento.

| ID | Estado | Decisión y alcance |
|---|---|---|
| D20 | APROBADO | B15 R2 PASS WITH LIMITATIONS según el criterio previo de reposo prolongado. Se conservan D10 y D16, diez reposos satisfactorios, nueve excesos cortos de Matrix, tres de Health, todas las muestras y el FAIL de R1. |
| D21 | APROBADO | Aceptar D19 parcial para 01B. No se acreditaron tres secuencias humanas completas por modo ni cambio de sesión en B. Quedan brechas individuales en aplicaciones, teclado, Narrador y cloaking externo. Conservar las discrepancias, la ausencia de manifiestos iniciales y cada NOT MEASURED. |
| D22 | APROBADO | Aceptar en solo lectura el escritor único, versión global, reconciliación incremental por grupos afectados, recuperación autoritativa, barreras conservadoras e invalidación de referencias obsoletas. A y B siguen experimentales. Los tokens no habilitan operaciones reales. |
| D23 | APROBADO | [ADR 0016](../adr/0016-incremental-observation.md) Accepted solo para 01B. Sin arquitectura, topología de procesos o hilos, política A/B, intervalo de salud ni consumidores de producción aprobados. |
| D24 | APROBADO | Aceptar vidas breves no observadas, identidades inaccesibles, recreaciones idénticas invisibles, consultas concurrentes, pérdida silenciosa, renovaciones conservadoras y pérdida de detalle en suspensión. Conservar 235 admisiones sin detalle en A2. |
| D25 | APROBADO | Dar seguimiento en integración a los handles, degradaciones y renovaciones. B16 registró medianas 128/128/131/131, 23 publicaciones degradadas y una renovación. Causa del incremento desconocida. No se confirma ni se descarta una fuga. |
| D26 | APROBADO | Diferir costes de renderizado del monitor, auditoría y telemetría, interferencia con el bucle de mensajes y wakeups físicos (NOT MEASURED). Separar estos costes del modelo. |
| D27 | APROBADO | Cerrar 01B — ACCEPTED WITH LIMITATIONS, con las excepciones documentadas y sin R3. |
| D28 | APROBADO | Autorizar la futura investigación, diseño, implementación y validación experimental de 01C — Keyboard and Gesture Integration. Estado AUTHORIZED, NOT STARTED. Inicio reservado para un prompt independiente en otro chat. |

Las fases posteriores a 01C siguen sin autorización. Se mantiene D12.
