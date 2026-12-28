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
