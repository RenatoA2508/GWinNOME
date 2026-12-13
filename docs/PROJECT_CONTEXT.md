# GWinNOME · Continuidad para ChatGPT y Codex

**Corte del 13 de diciembre de 2026 · 01A aceptada con excepciones · 01B implementada y abierta**

Comenzar por [AGENTS](../AGENTS.md), [README](../README.md), [roadmap](ROADMAP.md), [índice de ADR](adr/README.md) y [dictamen 01A](experiments/PHASE_01A_CLOSURE.md). Comprobar estado, historial y rama antes de asumir que el remoto contiene los cambios locales. El commit que introdujo este expediente se localiza con `git log -1 --diff-filter=A -- docs/experiments/PHASE_01A_CLOSURE.md`.

## Mandato y arquitectura

[Alcance del propietario](PROJECT_SCOPE.md) y [requisitos](REQUIREMENTS.md) definen un entorno para aplicaciones reales de Windows 11 x86-64 inspirado en GNOME Shell de Fedora 44. Se priorizan fidelidad, bajo consumo, respuesta, recuperación, inglés y español. Desarrollo independiente en C++ modular orientado a eventos. Nivel 1 reversible junto a Explorer y DWM, usuario estándar y API documentadas preferentes. Nivel 2 exige evaluación y autorización posteriores.

[Arquitectura](ARCHITECTURE.md) distingue inventario, identidad, estado y ciclo de vida, elegibilidad, eventos, proveedores de vista previa y presentación/composición. Cada relación del PoC tiene dueño RAII. El diseño completo de procesos e hilos sigue abierto. Consultar [seguridad](SECURITY.md), [riesgos](RISKS.md), [presupuestos](PERFORMANCE.md), [pruebas](TESTING.md) y [entorno Windows](WINDOWS_DEVELOPMENT.md) antes de actuar.

- Aceptados 0001, 0009 y 0010. Ningún adaptador privado concreto aprobado.
- Aceptados para 01A y 01B los ADR 0002, 0011 y 0012 (C++20, CMake/MSVC x64 y dependencias del ensayo).
- [0005](adr/0005-previews.md) acepta DWM prioritario en el alcance probado. WGC complementaria y DirectComposition candidata para 02. Sin renderer de producción seleccionado. Permanecen propuestos 0003–0004, 0006–0008 y 0013–0016. El índice mantiene los estados oficiales.

## Punto de reanudación

00 completada con [investigación y propuesta](RESUMEN_FASE_00.md). 01A autorizada e implementada en dos iteraciones. Revisar [protocolo inicial](experiments/PHASE_01A_NATIVE_PREVIEWS.md), [resultados anteriores](experiments/PHASE_01A_RESULTS.md), [protocolo R2](experiments/PHASE_01A_SCALING.md) y [evidencia](experiments/evidence/01a/README.md). Código R2 `c960767`, matriz y revisión `6b6673a500313f4ddce674ebd0bddf58362d777d`. Se comprobaron 20 fuentes, 1000 ciclos y 8/8 pruebas Release y Debug. No extrapolar a latencia absoluta, apps de terceros, fuentes minimizadas, composición avanzada o hardware distinto.

[D01–D12](experiments/PHASE_01B_OWNER_APPROVAL.md) resuelven el cierre con excepciones y autorizan únicamente [01B](experiments/PHASE_01B_TRANSITION.md). ADR 0008 permite el ensayo y sigue propuesto. La revisión final se recoge al pie. Falta aceptación expresa de 01B.

D12 sustituye el plan privado original. Mantener público el repositorio. No subir cambios, publicar releases, cambiar licencia ni divulgar evidencia sensible sin autorización específica.

## Antecedentes de 01B-R1

Revisar [resultados](experiments/PHASE_01B_RESULTS.md), [diseño](experiments/PHASE_01B_WINDOW_EVENTS.md), [protocolo](experiments/PHASE_01B_TEST_PROTOCOL.md), [evidencia](experiments/evidence/01b/README.md) y [ejecución](WINDOWS_DEVELOPMENT.md). Código validado `5470d7d`, 14/14 CTest en Release y Debug, matriz de 90 ejecuciones, reposo largo de 15, 1000 ciclos y dos horas en Windows. B15 FAIL en latencia y CPU individuales. B11 renovó identidad en 398 altas ya observadas. Pendientes la revisión humana, pruebas físicas indicadas y Fedora. La autorización inicial termina con esta entrega. No cerrar 01B ni iniciar otra fase. Mantener la rama local sin push.

## Autorización vigente

El propietario ya subió R1 hasta a06dee2. [D13–D19](experiments/PHASE_01B_OWNER_APPROVAL.md) autorizan únicamente [01B-R2](experiments/PHASE_01B_R2_PLAN.md) bajo [protocolo previo](experiments/PHASE_01B_R2_TEST_PROTOCOL.md). B15 R1 continúa FAIL. Sin push nuevo, cierre ni avance.

## Entrega histórica de R2

Leer [resultados](experiments/PHASE_01B_R2_RESULTS.md), [datos](experiments/evidence/01b/r2/README.md), [ADR 0016 propuesto](adr/0016-incremental-observation.md) y [guía del propietario](experiments/PHASE_01B_R2_MANUAL.md). Código medido 26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d, CTest 18/18 Release y Debug. Se completaron matriz, controles contemporáneos, reposo largo, dos series de 1000 ciclos y dos horas. Se observaron 2 renovaciones adicionales frente a 398 con permanencia. Se cumplen la latencia normal y el reposo prolongado. B15 FAIL conservador por excesos en reposo corto. Sin excepción. Fedora 35 en WSL pasó 13/13 portables. Pendientes D19 humano, Fedora físico, revisión y autorización expresa antes de cualquier trabajo nuevo. No cerrar 01B ni iniciar 01C.

En el corte anterior del 13 de diciembre, ls-remote confirmó GitHub main en 26ed340. La referencia avanzó durante B16 por una operación externa al agente. f4d5cf1, 9aa2349 y la aclaración posterior se registraron localmente. Verificar de nuevo antes de asumir sincronización. No ejecutar push sin autorización expresa.

## Reanudar tras la revisión final de 01B · 13 de diciembre

Leer [validación final](experiments/PHASE_01B_FINAL_VALIDATION.md), [hoja auditada](experiments/evidence/01b/r2/README.md) y [propuesta pendiente](experiments/PHASE_01B_CLOSURE_PROPOSAL.md). El propietario publicó R2 hasta a846125, coincidente con main local y remoto antes de esta revisión. La revisión medida 26ed340 comparte código y pruebas con esa punta. Para localizar el commit de revisión usar `git log -1 --diff-filter=A -- docs/experiments/PHASE_01B_FINAL_VALIDATION.md`.

Verificados digest, binarios, controles de las seis invocaciones y primera ronda. D19 parcial, sesión acreditada en A, reinicio en ambos modos. El propietario comunicó 13/13 en Fedora 44 nativo. B15 R1 y R2 siguen FAIL. Se recomienda PASS WITH LIMITATIONS solo para R2 según la distinción previa entre Idle y caracterización, pendiente de decisión. D20–D27 son propuestas. 01B abierta. El siguiente paso es exclusivamente revisión y aprobación del propietario. Sin R3, inicio de 01C, cambios de ADR ni push.
