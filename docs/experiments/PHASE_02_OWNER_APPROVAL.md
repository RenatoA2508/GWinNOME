# 02 · Aprobación del propietario

Renato aprobó expresamente, en su totalidad y sin modificaciones, D59–D74 el 27 de diciembre de 2026. Base, HEAD, origin/main y punta oficial consultada mediante ls-remote por HTTPS: `ff7b8c3f62c5352a40a35a7f9d16f0901631fef2`. Índice y árbol de trabajo limpios. El transporte SSH falló en el entorno restringido y la comprobación HTTPS confirmó la revisión. D01–D58 conservan su alcance.

| ID | Decisión aprobada |
|---|---|
| D59 | Laboratorio gráfico independiente de Nivel 1, sin interfaz definitiva ni funcionalidades posteriores. |
| D60 | C++20, MSVC x64, Win32, Windows SDK, CMake y CTest exclusivamente para 02. G16 como plataforma principal y Fedora 44 como referencia original. |
| D61 | Evaluar DirectComposition, Direct2D, DirectWrite, Direct3D 11 y DXGI como combinación gráfica candidata. |
| D62 | Comparar variantes A–D. Windows.UI.Composition como alternativa documental y microprueba condicionada. Diferir los demás frameworks completos. |
| D63 | Mantener DWM Thumbnails como transporte prioritario dentro del alcance validado por D03 y ADR 0005. Evaluar los pendientes gráficos de 01A. |
| D64 | WGC complementaria y limitada, exclusivamente con fuentes sintéticas propias seleccionadas explícitamente, máximo dos fuentes y dos buffers iniciales por fuente. |
| D65 | Scene model retenido mínimo, sin construir un motor gráfico general. |
| D66 | Composición alfa, BGRA8 premultiplicado, texto, recortes, bordes y animaciones cancelables sobre representaciones propias. |
| D67 | Un proceso principal experimental, escritor único, hilo propietario y acceso gráfico serializado. Concurrencia adicional únicamente justificada. |
| D68 | Per-Monitor DPI Awareness V2, coordenadas explícitas, DPI mixto y cambios de topología. |
| D69 | RAII, gestión acotada de recursos, generaciones, cancelación y asignación bajo demanda. Evitar optimización prematura. |
| D70 | Protocolo G01–G12, campaña compacta y 60 Hz como objetivo principal. Frecuencias superiores como caracterización. |
| D71 | Recuperación gráfica controlada, intento acotado de reconstrucción y fallback Win32. |
| D72 | Preservar D01–D58, especialmente D22 y D44, y las limitaciones de los ADR previamente aceptados. |
| D73 | Automatización proporcional, asistente reanudable si es necesario y evidencia original, saneada y reproducible. |
| D74 | Implementar, compilar, validar y documentar exclusivamente 02 sobre main. Commits locales descriptivos y aceptación final independiente del propietario. |

La aprobación inicia el experimento. La aceptación de resultados, la Fase 02 y cualquier backend de producción corresponde al propietario. Fase 03 y posteriores sin autorización. La discrepancia histórica de visibilidad queda pendiente de resolución independiente. Sin push, publicación ni cambios de visibilidad o licencia.

[Diseño](PHASE_02_DESIGN.md) · [Protocolo](PHASE_02_TEST_PROTOCOL.md) · [Cierre 01D](PHASE_01D_CLOSURE.md)

## Instrumento autorizado para la auditoría · 28 de diciembre de 2026

Renato autorizó descargar y ejecutar únicamente PresentMon CLI oficial estable x86-64 y portable para la validación externa de 02. La autorización cubre el preflight ETW y mediciones de PID y swap chains propios. La ejecución se mantiene en usuario estándar y cualquier cambio de permisos o grupos requiere autorización expresa. D59–D74, D22, D44 y el alcance de D46 conservan su vigencia. [Resultado del preflight](evidence/02/README.md#presentmon-cli--28-de-diciembre-de-2026) · [Procedimiento](PHASE_02_VALIDATION_60HZ.md).

## Cierre formal del 28 de diciembre de 2026

Renato aprobó expresamente el cierre sobre `59faf72ecbda0b06be3097c2675c0c09a00e40cb`. [Dictamen y matriz definitiva](PHASE_02_CLOSURE.md) · [Custodia de evidencia](evidence/02/README.md#custodia-y-verificación-de-cierre).

| ID | Estado | Decisión y alcance |
|---|---|---|
| D75 | APROBADO | Cerrar la Fase 02 como ACCEPTED WITH LIMITATIONS y aceptar los resultados, limitaciones y riesgos residuales documentados. Conservar las clasificaciones de G01–G12, los FAIL históricos, los REVIEW y cada NOT MEASURED, incluida la cobertura parcial multimonitor de 14/18 y el piloto separado de 2/2. |
| D76 | APROBADO | Conservar el FAIL original de G12, la incertidumbre de esa transición y el PASS del recorrido dirigido con retirada lógica aproximadamente 35,284 ms después de recibir Off. Mantener REVIEW para las rutas sin acreditar y el aislamiento de los mecanismos afectados. Una transición observada carece de alcance para fijar mínimos de suspensión o garantías generales. |
| D77 | APROBADO | Conservar A como referencia diagnóstica Direct2D/DirectWrite, B como candidato prioritario DirectComposition para superficies propias, C como transporte prioritario DWM dentro de ADR 0005 y D como complemento WGC experimental sujeto a captura, autorización, sesión y recuperación. Mantener el estado y alcance de los ADR, con la arquitectura de producción pendiente de decisión expresa. |
| D78 | APROBADO | Mantener D01–D74 dentro de su alcance, D22 y D44 vigentes, D46 exclusivamente histórico en 01C y las restricciones heredadas de seguridad, recuperación y experimentación. Conservar Fedora 44 GNOME como referencia original, Fedora 45 como Linux nativo actual, la ASUS ROG Strix G16 como equipo principal y Windows 11 x86-64 como objetivo. |
| D79 | APROBADO | Orientar el trabajo futuro autorizado a funcionalidades y entregables utilizables, con reutilización de evidencia, integración incremental, pruebas proporcionales, validaciones compactas, detección de regresiones, optimización justificada y recuperación independiente. Acotar cada bloqueo a la funcionalidad afectada y evitar campañas redundantes o ampliaciones sin aprobación. |
| D80 | APROBADO | Autorizar exclusivamente el cierre documental, custodia verificable y commits locales descriptivos en main. Conservar originales y distinguir la verificación de Codex de la revisión independiente de ChatGPT. La Fase 03 y posteriores requieren autorización independiente de Renato. |
