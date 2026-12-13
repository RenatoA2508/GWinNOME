# GWinNOME · Continuidad para ChatGPT y Codex

**Corte del 12 de diciembre de 2026 · 01A · ACCEPTANCE PENDING OWNER APPROVAL**

Comenzar por [AGENTS](../AGENTS.md), [README](../README.md), [roadmap](ROADMAP.md), [índice de ADR](adr/README.md) y [dictamen 01A](experiments/PHASE_01A_CLOSURE.md). Comprobar estado, historial y rama antes de asumir que el remoto contiene los cambios locales. El commit que introdujo este expediente se localiza con `git log -1 --diff-filter=A -- docs/experiments/PHASE_01A_CLOSURE.md`.

## Mandato y arquitectura

[Alcance del propietario](PROJECT_SCOPE.md) y [requisitos](REQUIREMENTS.md) definen un entorno para aplicaciones reales de Windows 11 x86-64 inspirado en GNOME Shell de Fedora 44. Se priorizan fidelidad, bajo consumo, respuesta, recuperación, inglés y español. Desarrollo independiente en C++ modular orientado a eventos. Nivel 1 reversible junto a Explorer y DWM, usuario estándar y API documentadas preferentes. Nivel 2 exige evaluación y autorización posteriores.

[Arquitectura](ARCHITECTURE.md) distingue inventario, identidad, estado y ciclo de vida, elegibilidad, eventos, proveedores de vista previa y presentación/composición. Cada relación del PoC tiene dueño RAII. El diseño completo de procesos e hilos sigue abierto. Consultar [seguridad](SECURITY.md), [riesgos](RISKS.md), [presupuestos](PERFORMANCE.md), [pruebas](TESTING.md) y [entorno Windows](WINDOWS_DEVELOPMENT.md) antes de actuar.

- Aceptados 0001, 0009 y 0010. Ningún adaptador privado concreto aprobado.
- Aceptados solo para 01A los ADR 0002, 0011 y 0012 (C++20, CMake/MSVC x64 y dependencias del ensayo).
- [0005](adr/0005-previews.md) propone DWM prioritario en el alcance probado. WGC complementaria y DirectComposition candidata para 02. Sin renderer de producción seleccionado. Permanecen propuestos 0003–0004, 0006–0008 y 0013–0015. El índice mantiene los estados oficiales.

## Punto de reanudación

00 completada con [investigación y propuesta](RESUMEN_FASE_00.md). 01A autorizada e implementada en dos iteraciones. Revisar [protocolo inicial](experiments/PHASE_01A_NATIVE_PREVIEWS.md), [resultados anteriores](experiments/PHASE_01A_RESULTS.md), [protocolo R2](experiments/PHASE_01A_SCALING.md) y [evidencia](experiments/evidence/01a/README.md). Código R2 `c960767`, matriz y revisión `6b6673a500313f4ddce674ebd0bddf58362d777d`. Se comprobaron 20 fuentes, 1000 ciclos y 8/8 pruebas Release y Debug. No extrapolar a latencia absoluta, apps de terceros, fuentes minimizadas, composición avanzada o hardware distinto.

Resolver los dos puntos del dictamen antes de declarar aceptación y revisar ADR 0005. La siguiente fase autorizable es [01B, Window Events and State](experiments/PHASE_01B_TRANSITION.md). No está iniciada ni autorizada.

La decisión histórica es desarrollo privado. El 12 de diciembre de 2026 el campo `visibility` de [GitHub](https://github.com/RenatoA2508/GWinNOME) indicó `public` y refs/heads/main apuntaba a `6b6673a` antes del dictamen local. El propietario debe revisar exposición y contenido antes de sincronizar. No se cambió la visibilidad ni se publicó el cierre.
