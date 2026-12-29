# Fase 05 · autorización de Renato

Renato aprobó D139–D164 el 29 de diciembre de 2026.

> apruebo TODO, genera el prompt para codex para que empiece con la primera implementacion segun lo que has propuesto

El mandato de implementación satisface D164 exclusivamente para 05.1, Integrated Activities Overview. Autoriza formalización, integración, compilación, validación dirigida y documentación en `main` mediante commits locales. 05.2–05.5 y Fase 06 en adelante requieren nuevos mandatos. El [cierre de Fase 04](PHASE_04_CLOSURE.md) conserva su dictamen y evidencias.

| Decisión | Alcance aprobado |
|---|---|
| D139 | Desarrollar Activities Overview como primer incremento visual de ventanas reales integrado en gwinnome.exe, bajo D79, D103 y D137. |
| D140 | Mantener Nivel 1, usuario estándar, Explorer y DWM activos, sin una nueva aplicación experimental independiente. |
| D141 | Reutilizar el registro central, snapshots inmutables, generaciones y reconciliación de Core conforme a ADR 0019. |
| D142 | Conservar Session Inspector como herramienta operativa, diagnóstica y punto de entrada convencional al Overview. |
| D143 | Mantener el monoproceso modular, escritor lógico único, STA observacional existente y dependencias dirigidas, sin nuevos hilos permanentes ni procesos auxiliares injustificados. |
| D144 | Extender a Fase 05 C++20, MSVC x64, Windows SDK, CMake y CTest, sin dependencias externas injustificadas. |
| D145 | Utilizar Win32, Direct2D y DirectWrite como base gráfica inicial del Overview, con fallback Win32 y sin selección definitiva del renderer de producción general. |
| D146 | Integrar DWM Thumbnails como transporte prioritario para fuentes elegibles, mediante extensión dirigida de su validación y máximo inicial de 20 relaciones dinámicas simultáneas. |
| D147 | Introducir un resolvedor interno exclusivamente observacional de fuentes nativas, sin publicar HWND ni conceder autoridad operativa a los tokens de Core. |
| D148 | Mantener protección conservadora, placeholders y liberación de relaciones al minimizar, revocar, cerrar o invalidar su fuente o destino. Excluir WGC y cualquier mecanismo alternativo de captura. |
| D149 | Autorizar una propuesta de metadata mínima y temporal para identificar tarjetas, con tratamiento local y exclusión de títulos y contenido de evidencias ordinarias. |
| D150 | Implementar layout portable, determinista, proporcional y adaptativo, con orden estable y paginación para densidades elevadas. |
| D151 | Utilizar superficies propias coordinadas por monitor, con Per-Monitor DPI Awareness V2, invalidación de topología y navegación espacial común. |
| D152 | Mantener DirectComposition como candidato condicionado a mejoras gráficas demostrables sobre superficies propias, sin exigirlo en el mínimo funcional inicial. |
| D153 | Separar selección local, observación, intención, autorización y ejecución. Mantener D22 y D44 íntegramente. |
| D154 | Reservar una puerta de evaluación y aprobación específica para activación externa; evaluar restauración y cierre como capacidades separadas. Sin ejecutores de mutación en el incremento observacional inicial. |
| D155 | Consumir exclusivamente observaciones acreditadas de escritorios virtuales, comprobar workspace_freshness y generaciones, y conservar Windows como autoridad real. |
| D156 | Permitir el funcionamiento del Overview ante COM no disponible, cuarentena o pertenencias desconocidas, sin presentar información obsoleta como confirmación vigente. |
| D157 | Utilizar apertura convencional, navegación local, acceso por teclado y Escape. No incorporar atajos globales, gestos globales, AppBar ni modificaciones de preferencias del sistema. |
| D158 | Revocar el Overview y retirar recursos ante barreras conocidas de sesión y energía, con revalidación y reapertura manual. Mantener modo seguro y recuperación independiente por PID. |
| D159 | Desarrollar mediante incrementos 05.1–05.5 integrados, funcionales y verificables, sin anticipar fases posteriores. |
| D160 | Aprobar la matriz propuesta O01–O12 como estructura de validación dirigida, concretando oráculos, cantidades y protocolos antes de ejecutar las pruebas. |
| D161 | Conservar presupuestos históricos de rendimiento y efectuar mediciones atribuibles. No aceptar automáticamente ADR 0015 ni extrapolar a hardware, builds o frecuencias no ensayadas. |
| D162 | Preparar ADR 0020 inicialmente Proposed, mantener los ADR generales pendientes en sus estados y preservar íntegramente la evidencia histórica. |
| D163 | Exigir documentación, evidencias saneadas, actualización de contexto y roadmap, handoff, auditoría independiente y aprobación expresa para el cierre. Solo commits locales descriptivos sobre main cuando se autorice la implementación. |
| D164 | Reservar una autorización de implementación independiente tras aprobar estas decisiones. Excluir pushes, releases, ramas adicionales, cambios de visibilidad y Fase 06 o posteriores. |

## Revisión y visibilidad

El 29 de diciembre HEAD, main, origin/main y refs/heads/main consultada por HTTPS coincidieron en `4d00262e50a5ef8b85cac3f4029d68c9b4b0f897`. Índice y árbol limpios. La página pública de GitHub muestra «Public», coherente con D12 y el README de partida. La intención reciente del propietario de desarrollar en privado queda pendiente de resolución independiente. La discrepancia permite el trabajo local. Operaciones remotas de escritura, publicación de evidencias, cambios de visibilidad y cambios de licencia requieren autorización específica. [Repositorio oficial](https://github.com/RenatoA2508/GWinNOME) · [D12](PHASE_01B_OWNER_APPROVAL.md)

## Aceptación de 05.1 y mandato independiente para 05.2

> ya hice todo el recorrido fisico en windows y todo fue satisfactorio, sigamos con 5.2 si ya corresponde

Se formaliza 05.1 como **ACCEPTED WITH LIMITATIONS** en su alcance observacional con el dictamen recomendado de la auditoría independiente y el informe y autorización de Renato. [Resultados consolidados](PHASE_05_01_RESULTS.md) · [Matriz](PHASE_05_01_VALIDATION.md).

El mandato autoriza únicamente **05.2 · Dynamic Window Previews** bajo D145–D164. HEAD, main, origin/main y la referencia oficial por HTTPS coincidieron en `b92536eb30c020c40106a652bebaae58a093d7a0` al inicio, con índice y árbol limpios. Los cinco commits 05.1 constaban en el remoto. Sigue pendiente la discrepancia de visibilidad. Las operaciones 05.2 son locales en main. La Fase 05 continúa abierta y 05.3 en adelante requieren mandatos independientes. D22, D44, D25, D26, K09, K14, O12 y G12 general conservan su alcance.

## Aceptación de 05.2 y mandato independiente para 05.3

> podemos cerrar 05.2 y empezar 05.3

Renato aprueba **05.2 · ACCEPTED WITH LIMITATIONS** sobre la revisión oficial `41a9e6b0eca590b7be12eac2bb520d2f0565a6af` y autoriza exclusivamente su cierre formal y 05.3, Multi-Monitor Activities Overview, bajo D139–D164. El cierre documental precede a producción. 05.3 reutiliza el Core y añade superficies propias coordinadas, reparto observacional, selección común, navegación física y revocación conjunta. El transporte DWM conserva un solo destino en primer plano y un presupuesto y plazo compartidos para toda la apertura.

Aplican D79, D103 y D137, D22 y D44, Nivel 1, Explorer activo y usuario estándar. O12 sigue REVIEW, D25 y D26 abiertos, K09 y K14 conservan su estado y ADR 0020 sigue Proposed. Solo commits locales en main. La visibilidad queda pendiente de resolución independiente. 05.3 requiere auditoría independiente y aprobación expresa de Renato para su cierre. 05.4, 05.5 y Fase 06 requieren mandatos separados. [Cierre 05.2](PHASE_05_02_CLOSURE.md) · [Diseño](PHASE_05_DESIGN.md).

## Cierre de 05.4 y mandato de 05.5-A

El 29 de diciembre de 2026 Renato aprobó expresamente [05.4 como ACCEPTED WITH LIMITATIONS](PHASE_05_04_CLOSURE.md), incluida la pérdida documentada de la traza interna tras reiniciar. [D165–D167](PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) se aprueban con las condiciones expresas de su alcance y D01–D164 conservan sus alcances. Renato autoriza [05.5-A](PHASE_05_05_OWNER_MANDATE.md). 05.5-B exige barreras acreditadas, revisión independiente y una autorización operativa específica.

## Aceptación de 05.3 y mandato independiente para 05.4

Renato aprueba **ACCEPTED WITH LIMITATIONS** en la revisión oficial `949779f24048baefee7d7a81da36de92af607917`.

> el recorrido fisico en windows fue correcto y no hubo anomalias, las 18 pruebas en fedora pasaron correctamente, cerremos 05.3 y genera el prompt para 05.4

[Cierre y procedencia](PHASE_05_03_CLOSURE.md) · [Mandato de 05.4](PHASE_05_04_OWNER_MANDATE.md). D01–D164 conservan su alcance.

Las propuestas D165–D167 quedan para revisión en el [informe de autoridad](PHASE_05_04_AUTHORITY.md). Su estado es Proposed.
