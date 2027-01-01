# Índice maestro de decisiones

El expediente enlazado en cada ID conserva el texto y la aprobación de Renato. Las tablas conservan los identificadores D01–D301 y la decisión de cada fila. Para leer alcance y restricciones conjuntamente, usar el texto de la fila, el encabezado del expediente y su cierre vinculado. La columna de relaciones señala dependencias y decisiones posteriores relevantes. Los estados describen el uso actual en este índice. Los dictámenes formales y los estados de ADR siguen en sus fuentes.

- **Vigente** identifica una regla, autorización o alcance acreditado aplicable en sus condiciones. **Experimental** restringe el alcance a su laboratorio o piloto. **Histórica** conserva una aprobación, mandato ejecutado o conclusión de fase. Ninguno de esos estados reabre un mandato cerrado.
- **Abierta** identifica un seguimiento o validación pendiente. **Aprobada con condiciones** requiere cumplir la puerta documentada antes de operar.
- **Sustituida** se usa cuando consta un reemplazo explícito. **Propuesta pendiente** requiere una aprobación de Renato. Ver el [registro de estados de ADR](adr/README.md) para el alcance arquitectónico y el [handoff](AGENT_HANDOFF.md) para la puerta actual.

## Decisiones de consulta frecuente

| Tema | Fuente aplicable |
|---|---|
| Trabajo autorizado hoy | D300 autoriza correlación temporal del servidor COM. D301 condiciona el piloto aislado C01–C03 a la calificación alternativa y a la sesión desechable exacta. [Mandato 08.2-A](experiments/PHASE_08_02_A_OWNER_MANDATE.md#continuación--d300-y-d301) |
| Método y entrega | [D79](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026), [D103](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026), [D137](experiments/PHASE_04_OWNER_APPROVAL.md), [D163–D164](experiments/PHASE_05_OWNER_APPROVAL.md). |
| Repositorio, publicación y commits | [D12](experiments/PHASE_01B_OWNER_APPROVAL.md), [D128](experiments/PHASE_04_OWNER_APPROVAL.md), [D163–D164](experiments/PHASE_05_OWNER_APPROVAL.md). Trabajar localmente en `main`, con autorización independiente para cada publicación o cambio de visibilidad. |
| Identidad, energía y autoridad externa | [D22](experiments/PHASE_01B_OWNER_APPROVAL.md), [D44](experiments/PHASE_01C_OWNER_APPROVAL.md), [D153–D158](experiments/PHASE_05_OWNER_APPROVAL.md), [D165–D167](experiments/PHASE_05_04_AUTHORITY.md#decisiones-del-propietario), [D168](experiments/PHASE_05_05_A_CLOSURE.md#d168--excepción-de-entrada-al-piloto) y [mandato 05.5-B](experiments/PHASE_05_05_B_OWNER_MANDATE.md). |
| Lanzamiento Grid y Dash | [D182–D221 y alcances acreditados](experiments/PHASE_06_02_CLOSURE.md), [D254](experiments/PHASE_07_01_B_OWNER_MANDATE.md) y [cierre 07.1](experiments/PHASE_07_01_CLOSURE.md). |
| AppBar y rescate | [D260–D266](experiments/PHASE_07_02_OWNER_MANDATE.md), [D267–D268](experiments/PHASE_07_OWNER_APPROVAL.md) y [guía 07.2](experiments/PHASE_07_02_RECOVERY.md). |

## Aprobaciones sin nuevo identificador D

| Expediente | Estado, alcance y relación |
|---|---|
| [Fase 00, brief y decisiones iniciales](RESUMEN_FASE_00.md#decisiones-del-propietario) | Vigentes en su alcance. C++ como lenguaje principal, Nivel 1 con Explorer y DWM y condiciones para investigar APIs privadas. [ADR 0001, 0009 y 0010](adr/README.md). El [plan inicial de desarrollo privado](PROJECT_BRIEF.md) está sustituido por [D12](experiments/PHASE_01B_OWNER_APPROVAL.md). |
| [01A inicial](experiments/PHASE_01A_NATIVE_PREVIEWS.md) y [segunda iteración](experiments/PHASE_01A_RESULTS.md) | Mandatos experimentales históricos del banco DWM. El [dictamen 01A](experiments/PHASE_01A_CLOSURE.md) documenta entregas y D01–D03. |
| [Aceptación final 01D](experiments/PHASE_01D_OWNER_APPROVAL.md#aceptación-final-del-propietario) | Histórica. 01D se cerró con limitaciones y ADR 0018 quedó Accepted dentro del alcance experimental acreditado. D49–D58 son su mandato original. |
| [05.1 inicial, aceptación y mandato 05.2](experiments/PHASE_05_OWNER_APPROVAL.md) | Históricos. La aprobación de diseño D139–D164 precede a 05.1. Renato aceptó 05.1 con limitaciones y autorizó 05.2 específicamente. |
| [Aceptación 05.2 y mandato 05.3](experiments/PHASE_05_OWNER_APPROVAL.md#aceptación-de-052-y-mandato-independiente-para-053) | Históricos. 05.2 conserva opt-in, O12 y la puerta de 05.3. |
| [Aceptación 05.3](experiments/PHASE_05_03_CLOSURE.md) y [mandato 05.4](experiments/PHASE_05_04_OWNER_MANDATE.md) | Históricos. 05.4 evalúa la preparación de activación con alcance observacional. |
| [Aceptación 05.4](experiments/PHASE_05_04_CLOSURE.md) y [mandato 05.5-A](experiments/PHASE_05_05_OWNER_MANDATE.md) | Históricos. D165–D167 se aprueban con condiciones. La etapa A conserva la comprobación causal pendiente. |
| [Aceptación 05.5-A](experiments/PHASE_05_05_A_CLOSURE.md) y [mandato 05.5-B](experiments/PHASE_05_05_B_OWNER_MANDATE.md) | Cierre histórico y mandato operativo de fixtures estrictamente delimitado por D168. |
| [Aceptación 05.5-B](experiments/PHASE_05_05_B_CLOSURE.md) y [cierre consolidado 05](experiments/PHASE_05_CLOSURE.md) | Históricos. Acreditan el piloto y la fase dentro de sus límites. La preparación de 06 fue documental y D169 acepta después ADR 0020. |

## Propuestas pendientes y registros históricos

- [ADR 0003, 0004, 0007, 0008, 0013, 0014 y 0015](adr/README.md) conservan estado Proposed. Las pruebas y arquitecturas parciales aceptadas en otros ADR conservan sus propios alcances.
- D98 cubre la estrategia experimental de 03. D271–D285 delimitan la [presentación observacional integrada de 08.1](WORKSPACE_MANAGER.md). Otras capacidades del backend y la política dinámica real requieren sus puertas independientes.
- La declaración de intención posterior sobre [visibilidad](experiments/PHASE_05_OWNER_APPROVAL.md#revisión-y-visibilidad) quedó pendiente de resolución. D12 sigue siendo la decisión escrita aplicable. La visibilidad efectiva y la autorización para cambiarla son comprobaciones distintas.
- Las propuestas originales de [01B](experiments/PHASE_01B_CLOSURE_PROPOSAL.md), [06.2-A](experiments/PHASE_06_02_PROPOSAL.md) y [06.2-B](experiments/PHASE_06_02_B_PROPOSAL.md) reutilizan IDs provisionales. Para esos IDs rigen los expedientes aprobados que se enlazan abajo. Para D245–D252 rige la asignación restituida en el mandato 07.1. [Auditoría de continuidad](CONTINUITY_AUDIT.md).

## Decisiones numeradas

### 01A · Cierre

[Cierre 01A](experiments/PHASE_01A_CLOSURE.md). Las excepciones cubren la matriz y cobertura de 01A, con seguimiento en 02.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D01](experiments/PHASE_01B_OWNER_APPROVAL.md) | Cerrar 01A con excepción del protocolo individual incompleto. Basta la matriz sintética R2 para este experimento. | Histórica | D02–D03 |
| [D02](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aceptar la cobertura visual disponible con excepción de la medición óptica y el desglose pendiente. Conservar los límites y el seguimiento del dictamen, incluida la primera imagen en 02. | Histórica | D01, D63 |
| [D03](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aceptar DWM Thumbnails como vía principal dinámica para fuentes elegibles en el alcance validado. Renderer abierto, WGC y DirectComposition complementarios en estudio. | Experimental vigente | ADR 0005, D63 y D77 |

### 01B · Mandato inicial

[01B-R1](experiments/PHASE_01B_RESULTS.md) y [cierre](experiments/PHASE_01B_CLOSURE.md). Observación y reconciliación experimental. D12 establece la política general de publicación.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D04](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aprobar SetWinEventHook OUTOFCONTEXT y EnumWindows para observación y reconciliación. | Experimental | D11, observación de 01B |
| [D05](experiments/PHASE_01B_OWNER_APPROVAL.md) | Usar identidad lógica propia, generaciones e invalidación conservadora. | Experimental | D14–D15 y D22 |
| [D06](experiments/PHASE_01B_OWNER_APPROVAL.md) | Ensayar escritor único y bucle de mensajes. Trabajadores acotados solo si se justifican en el PoC. | Experimental | ADR 0008 (Proposed) |
| [D07](experiments/PHASE_01B_OWNER_APPROVAL.md) | Comparar modo reactivo con variante de salud de baja frecuencia. | Experimental | D17 y D22 |
| [D08](experiments/PHASE_01B_OWNER_APPROVAL.md) | Probar ventanas sintéticas y una selección limitada de aplicaciones reales sin capturar contenido. | Experimental | D10–D11 |
| [D09](experiments/PHASE_01B_OWNER_APPROVAL.md) | Ampliar a 01B C++20, MSVC x64, Win32, CMake y CTest, sin nuevas dependencias externas. | Experimental | D30, D60, D87, D109 y D144 amplían por fase |
| [D10](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aprobar B01–B18 y los umbrales experimentales del mandato. Cambiarlos requiere aprobación. ADR 0015 sigue propuesto para producto. | Experimental | D16 y D20 |
| [D11](experiments/PHASE_01B_OWNER_APPROVAL.md) | Autorizar exclusivamente implementación experimental inicial, verificación y entrega de 01B. La aceptación necesita pruebas físicas, revisión y aprobación expresa. No iniciar 01C ni fases posteriores. | Experimental | D13 y D27 |
| [D12](experiments/PHASE_01B_OWNER_APPROVAL.md) | Mantener público el repositorio durante el desarrollo. Sustituye la decisión privada original. Cada push, release, cambio de licencia o divulgación de evidencia sensible requiere autorización independiente. | Vigente | Sustituye el plan privado inicial |

### 01B · R2

[Plan R2](experiments/PHASE_01B_R2_PLAN.md). Segunda iteración acotada, con límites D10 y D16 y cobertura física posteriormente resuelta por D21.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D13](experiments/PHASE_01B_OWNER_APPROVAL.md) | Autorizar exclusivamente la segunda iteración experimental 01B-R2, investigación, código del PoC, compilación, pruebas, medición y documentación. | Experimental | D11, D14–D19 y D27 |
| [D14](experiments/PHASE_01B_OWNER_APPROVAL.md) | Introducir reconciliación incremental y conservar reconciliación completa autoritativa. | Experimental | D22, D113 |
| [D15](experiments/PHASE_01B_OWNER_APPROVAL.md) | Investigar continuidad y CREATE tardío, reducir renovaciones evitables preservando la invalidación segura. | Experimental | D05 y D14 |
| [D16](experiments/PHASE_01B_OWNER_APPROVAL.md) | Mantener todos los presupuestos y criterios originales sin excepción para B15. | Experimental | D10, D20 |
| [D17](experiments/PHASE_01B_OWNER_APPROVAL.md) | Conservar A y B, estudiar intervalos de salud y aplazar la elección para producción. | Experimental | D22–D23 |
| [D18](experiments/PHASE_01B_OWNER_APPROVAL.md) | Medir por separado enumeración, consultas nativas, reconciliación, telemetría y publicación. | Experimental | D25–D26 |
| [D19](experiments/PHASE_01B_OWNER_APPROVAL.md) | Realizar la batería física completa sobre la revisión corregida. Requiere participación del propietario. | Experimental | D21 |

### 01B · Dictamen formal

[Cierre formal](experiments/PHASE_01B_CLOSURE.md). Alcance experimental de 01B. D22, D25 y D26 se conservan en los incrementos acreditados.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D20](experiments/PHASE_01B_OWNER_APPROVAL.md) | B15 R2 PASS WITH LIMITATIONS según el criterio previo de reposo prolongado. Se conservan D10 y D16, diez reposos satisfactorios, nueve excesos cortos de Matrix, tres de Health, todas las muestras y el FAIL de R1. | Histórica | D10, D16; conserva FAIL R1 |
| [D21](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aceptar D19 parcial para 01B. No se acreditaron tres secuencias humanas completas por modo ni cambio de sesión en B. Quedan brechas individuales en aplicaciones, teclado, Narrador y cloaking externo. Conservar las discrepancias, la ausencia de manifiestos iniciales y cada NOT MEASURED. | Histórica | D19 |
| [D22](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aceptar en solo lectura el escritor único, versión global, reconciliación incremental por grupos afectados, recuperación autoritativa, barreras conservadoras e invalidación de referencias obsoletas. A y B siguen experimentales. Los tokens no habilitan operaciones reales. | Vigente | D23, D111, D153 y D168 |
| [D23](experiments/PHASE_01B_OWNER_APPROVAL.md) | [ADR 0016](adr/0016-incremental-observation.md) Accepted solo para 01B. Sin arquitectura, topología de procesos o hilos, política A/B, intervalo de salud ni consumidores de producción aprobados. | Experimental vigente | ADR 0016, D22 |
| [D24](experiments/PHASE_01B_OWNER_APPROVAL.md) | Aceptar vidas breves no observadas, identidades inaccesibles, recreaciones idénticas invisibles, consultas concurrentes, pérdida silenciosa, renovaciones conservadoras y pérdida de detalle en suspensión. Conservar 235 admisiones sin detalle en A2. | Histórica | D22 |
| [D25](experiments/PHASE_01B_OWNER_APPROVAL.md) | Dar seguimiento en integración a los handles, degradaciones y renovaciones. B16 registró medianas 128/128/131/131, 23 publicaciones degradadas y una renovación. Causa del incremento desconocida. No se confirma ni se descarta una fuga. | Abierta | D135 y D233 conservan el seguimiento |
| [D26](experiments/PHASE_01B_OWNER_APPROVAL.md) | Diferir costes de renderizado del monitor, auditoría y telemetría, interferencia con el bucle de mensajes y wakeups físicos (NOT MEASURED). Separar estos costes del modelo. | Abierta | D126 y D135 |
| [D27](experiments/PHASE_01B_OWNER_APPROVAL.md) | Cerrar 01B — ACCEPTED WITH LIMITATIONS, con las excepciones documentadas y sin R3. | Histórica | D20–D26 y D28 |
| [D28](experiments/PHASE_01B_OWNER_APPROVAL.md) | Autorizar la futura investigación, diseño, implementación y validación experimental de 01C — Keyboard and Gesture Integration. Estado AUTHORIZED, NOT STARTED. Inicio reservado para un prompt independiente en otro chat. | Histórica | D29–D38 |

### 01C · Input Manager

[Cierre 01C](experiments/PHASE_01C_CLOSURE.md). Laboratorio independiente, sin operaciones sobre ventanas reales.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D29](experiments/PHASE_01C_OWNER_APPROVAL.md) | Crear Input Manager y un prototipo interactivo independiente, sin implementar Overview, workspaces ni integraciones de fases posteriores. | Experimental | D28 y D38 |
| [D30](experiments/PHASE_01C_OWNER_APPROVAL.md) | Extender a 01C C++20, MSVC x64, Win32, CMake y CTest. C++/WinRT únicamente si el proveedor de gestos lo requiere. Sin nuevas dependencias externas. | Experimental | D09 |
| [D31](experiments/PHASE_01C_OWNER_APPROVAL.md) | Adoptar RegisterHotKey, WM_HOTKEY, MOD_NOREPEAT y UnregisterHotKey como mecanismo principal experimental. Permitir configuración y detectar colisiones. | Experimental | D39 y D42 |
| [D32](experiments/PHASE_01C_OWNER_APPROVAL.md) | Mantener Super, Inicio y Alt+Tab bajo control de Windows. No introducir hooks globales de teclado en esta implementación. | Experimental | D39–D42 |
| [D33](experiments/PHASE_01C_OWNER_APPROVAL.md) | Investigar TouchpadGesturesController y PhysicalGestureRecognizer. Implementar un proveedor opcional sujeto a comprobaciones de SDK, sistema y hardware. | Experimental | D40 y D41 |
| [D34](experiments/PHASE_01C_OWNER_APPROVAL.md) | Validar la asociación manual de un gesto nativo de Windows con un atajo de GWinNOME. Conservar y restaurar la configuración original. Sin modificaciones automáticas del sistema. | Experimental | D42 |
| [D35](experiments/PHASE_01C_OWNER_APPROVAL.md) | Un único proceso, un hilo propio inicial, bucle de mensajes, RAII, comandos tipados y política de sesión. Sin IPC, servicios, sondeo permanente ni integración con 01A/01B. | Experimental | D29 y D47 |
| [D36](experiments/PHASE_01C_OWNER_APPROVAL.md) | Usuario estándar, ninguna captura general del teclado, ninguna API privada, suspensión segura, Escape y recuperación independiente mediante Windows. | Experimental | D32, D35, D44 |
| [D37](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aprobar C01–C12, las cantidades reducidas de pruebas y los objetivos preliminares de rendimiento. Priorizar corrección y utilidad sobre optimización prematura. | Experimental | D41, D45 |
| [D38](experiments/PHASE_01C_OWNER_APPROVAL.md) | Autorizar la implementación, compilación, pruebas y documentación exclusivamente de 01C, con commits locales y aceptación final separada. | Experimental | D28–D37 y D48 |

### 01C · Dictamen formal

[Cierre 01C](experiments/PHASE_01C_CLOSURE.md). Alcance experimental. La barrera D44 se conserva y el complemento D46 se completó dentro de 01C.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D39](experiments/PHASE_01C_OWNER_APPROVAL.md) | Adoptar RegisterHotKey, WM_HOTKEY, MOD_NOREPEAT y UnregisterHotKey como mecanismo principal experimental. Conservar configuración, detección de conflictos y recuperación local. | Histórica | D31 |
| [D40](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar el proveedor directo como mecanismo opcional, limitado al primer plano, sujeto a capacidad del sistema y dentro del entorno experimental validado. Conservar los requisitos de seguridad y el control nativo de Windows. | Histórica | D33 y D41 |
| [D41](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar las limitaciones de atribución entre gestos físicos y comandos, la cobertura parcial de inversión y cancelación y los intervalos ambiguos. Conservar los ocho REVIEW y todos los resultados originales. No convertirlos artificialmente en PASS. | Histórica | D33 y D40 |
| [D42](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar la asociación manual de gestos de Windows con atajos registrados como alternativa global discreta. Mantener la dependencia de disponibilidad, configuración voluntaria y restauración de preferencias. | Histórica | D34 y D39 |
| [D43](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar la evidencia experimental de navegación por teclado y Narrador en español e inglés, conservando la limitación UIA y el carácter humano de parte de las observaciones. | Histórica | D36 y D48 |
| [D44](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar la recuperación observada tras bloqueo, suspensión y terminación, así como el cierre normal sin recursos propios pendientes. Conservar como pendiente la validación de la barrera interna de energía durante Modern Standby. Su resolución será necesaria antes de utilizar estos mecanismos para ejecutar operaciones sobre ventanas reales. No presentar esta excepción como una garantía de seguridad verificada. | Vigente · pendiente | D76, D116, D166 y excepción D168 |
| [D45](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar los resultados históricos y sus limitaciones de cobertura. Mantener los presupuestos originales de D37 y documentar que el reposo posterior al uso del controlador retenido permanece sin medir. | Histórica | D37 y D48 |
| [D46](experiments/PHASE_01C_OWNER_APPROVAL.md) | Diferir la validación portable nativa hasta el cambio del propietario a Fedora 44. Su ausencia actual no impide cerrar experimentalmente 01C. La ejecución posterior se incorporará como complemento documental de esta misma fase. | Histórica · completada | D78, solo histórico |
| [D47](experiments/PHASE_01C_OWNER_APPROVAL.md) | Aceptar ADR 0017 exclusivamente para la arquitectura experimental validada. No considerar aprobadas decisiones definitivas de producción ni compatibilidad universal. | Experimental vigente | ADR 0017 |
| [D48](experiments/PHASE_01C_OWNER_APPROVAL.md) | Cerrar la Fase 01C como ACCEPTED WITH LIMITATIONS, conservando las limitaciones, riesgos residuales y comprobaciones pendientes expresamente aceptadas. La aprobación no autoriza la implementación de 01D. | Histórica | D39–D47 y mandato separado D49–D58 |

### 01D · Explorer reversible

[Cierre 01D](experiments/PHASE_01D_CLOSURE.md). AppBar propia de laboratorio, con usuario estándar y recuperación de emergencia.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D49](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar un laboratorio 01D aislado de Nivel 1 con franja funcional, panel de control y ventana propia de demostración. Conservar Explorer, DWM y los accesos nativos. | Experimental | D48, ADR 0018 |
| [D50](experiments/PHASE_01D_OWNER_APPROVAL.md) | Extender solo al experimento C++20, MSVC x64, Win32, Windows SDK, CMake y CTest sin dependencias externas. Mantener portable la política pura. | Experimental | ADR 0002, 0011 y 0012, alcance 01D |
| [D51](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar una AppBar superior propia de 32 DIP en el monitor principal, activación local explícita, arranque sin reserva y panel ordinario como alternativa. | Experimental | D261 adapta la ruta en 07.2 |
| [D52](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar un proceso normal, panel y un hilo propietario de la AppBar, escritor único, RAII, mensajes acotados, generaciones y ausencia de sondeo permanente. | Experimental | D51, D53 y D55 |
| [D53](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar negociación y verificación por geometría, cesión de pantalla completa sin liberar espacio y recuperación acotada tras reinicio confirmado de Explorer. | Experimental | D51, D55 y D56 |
| [D54](experiments/PHASE_01D_OWNER_APPROVAL.md) | Conservar D22 y D44. Excluir manipulación de ventanas ajenas, proveedores anteriores, API privadas, captura, elevación, cambios de preferencias, servicios e inicio automático. | Experimental | D22, D44 |
| [D55](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar cuenta desechable, modo seguro, recuperación invocable por separado, registro local mínimo y observador de pruebas sin guardián residente. Detener el experimento si la reversibilidad falla. | Experimental | D262, D265 |
| [D56](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar E01–E08 y sus plazos, diez ciclos, pruebas de caída y bloqueo, y una sesión guiada con un reinicio manual de Explorer. | Experimental | D53 y D55 |
| [D57](experiments/PHASE_01D_OWNER_APPROVAL.md) | Aprobar medición ligera, matriz y evidencias saneadas, ADR 0018 inicialmente Proposed, documentación y aceptación formal separada. Mantener abiertos los ADR generales propuestos. | Experimental | D56 y cierre ADR 0018 |
| [D58](experiments/PHASE_01D_OWNER_APPROVAL.md) | Autorizar que el próximo prompt independiente encargue a Codex implementar, compilar, validar y documentar exclusivamente 01D, con commits locales descriptivos. Cada push, publicación, cambio de licencia o visibilidad queda fuera de esta autorización. | Histórica | ADR 0018 y cierre 01D |

### 02 · Composición

[Cierre 02](experiments/PHASE_02_CLOSURE.md). Laboratorio de Nivel 1. El renderer de producción y la integración posterior conservan puertas propias.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D59](experiments/PHASE_02_OWNER_APPROVAL.md) | Laboratorio gráfico independiente de Nivel 1, sin interfaz definitiva ni funcionalidades posteriores. | Experimental | D60–D74 |
| [D60](experiments/PHASE_02_OWNER_APPROVAL.md) | C++20, MSVC x64, Win32, Windows SDK, CMake y CTest exclusivamente para 02. G16 como plataforma principal y Fedora 44 como referencia original. | Experimental | ADR 0002, 0011 y 0012 |
| [D61](experiments/PHASE_02_OWNER_APPROVAL.md) | Evaluar DirectComposition, Direct2D, DirectWrite, Direct3D 11 y DXGI como combinación gráfica candidata. | Experimental | D62 y D77 |
| [D62](experiments/PHASE_02_OWNER_APPROVAL.md) | Comparar variantes A–D. Windows.UI.Composition como alternativa documental y microprueba condicionada. Diferir los demás frameworks completos. | Experimental | D61 y D77 |
| [D63](experiments/PHASE_02_OWNER_APPROVAL.md) | Mantener DWM Thumbnails como transporte prioritario dentro del alcance validado por D03 y ADR 0005. Evaluar los pendientes gráficos de 01A. | Experimental | D03, ADR 0005 |
| [D64](experiments/PHASE_02_OWNER_APPROVAL.md) | WGC complementaria y limitada, exclusivamente con fuentes sintéticas propias seleccionadas explícitamente, máximo dos fuentes y dos buffers iniciales por fuente. | Experimental | D77, D148 mantiene WGC fuera de Overview |
| [D65](experiments/PHASE_02_OWNER_APPROVAL.md) | Scene model retenido mínimo, sin construir un motor gráfico general. | Experimental | D66 y D67 |
| [D66](experiments/PHASE_02_OWNER_APPROVAL.md) | Composición alfa, BGRA8 premultiplicado, texto, recortes, bordes y animaciones cancelables sobre representaciones propias. | Experimental | D65 y D70 |
| [D67](experiments/PHASE_02_OWNER_APPROVAL.md) | Un proceso principal experimental, escritor único, hilo propietario y acceso gráfico serializado. Concurrencia adicional únicamente justificada. | Experimental | D65, D69 y D71 |
| [D68](experiments/PHASE_02_OWNER_APPROVAL.md) | Per-Monitor DPI Awareness V2, coordenadas explícitas, DPI mixto y cambios de topología. | Experimental | D70 y D75 |
| [D69](experiments/PHASE_02_OWNER_APPROVAL.md) | RAII, gestión acotada de recursos, generaciones, cancelación y asignación bajo demanda. Evitar optimización prematura. | Experimental | D67, D71 |
| [D70](experiments/PHASE_02_OWNER_APPROVAL.md) | Protocolo G01–G12, campaña compacta y 60 Hz como objetivo principal. Frecuencias superiores como caracterización. | Experimental | D75–D76 |
| [D71](experiments/PHASE_02_OWNER_APPROVAL.md) | Recuperación gráfica controlada, intento acotado de reconstrucción y fallback Win32. | Experimental | D67, D69 y D70 |
| [D72](experiments/PHASE_02_OWNER_APPROVAL.md) | Preservar D01–D58, especialmente D22 y D44, y las limitaciones de los ADR previamente aceptados. | Experimental | D22, D44 |
| [D73](experiments/PHASE_02_OWNER_APPROVAL.md) | Automatización proporcional, asistente reanudable si es necesario y evidencia original, saneada y reproducible. | Experimental | D79–D80 |
| [D74](experiments/PHASE_02_OWNER_APPROVAL.md) | Implementar, compilar, validar y documentar exclusivamente 02 sobre main. Commits locales descriptivos y aceptación final independiente del propietario. | Experimental | D59–D73 y D75 |

### 02 · Dictamen formal

[Matriz final](experiments/PHASE_02_FINAL_VALIDATION.md). Conservar evidencia por ruta y limitar el dictamen a la cobertura acreditada.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D75](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Cerrar la Fase 02 como ACCEPTED WITH LIMITATIONS y aceptar los resultados, limitaciones y riesgos residuales documentados. Conservar las clasificaciones de G01–G12, los FAIL históricos, los REVIEW y cada NOT MEASURED, incluida la cobertura parcial multimonitor de 14/18 y el piloto separado de 2/2. | Histórica | D76–D78 |
| [D76](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Conservar el FAIL original de G12, la incertidumbre de esa transición y el PASS del recorrido dirigido con retirada lógica aproximadamente 35,284 ms después de recibir Off. Mantener REVIEW para las rutas sin acreditar y el aislamiento de los mecanismos afectados. Una transición observada carece de alcance para fijar mínimos de suspensión o garantías generales. | Vigente · REVIEW general | D44, D116 |
| [D77](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Conservar A como referencia diagnóstica Direct2D/DirectWrite, B como candidato prioritario DirectComposition para superficies propias, C como transporte prioritario DWM dentro de ADR 0005 y D como complemento WGC experimental sujeto a captura, autorización, sesión y recuperación. Mantener el estado y alcance de los ADR, con la arquitectura de producción pendiente de decisión expresa. | Experimental vigente | ADR 0004–0005, D152 |
| [D78](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Mantener D01–D74 dentro de su alcance, D22 y D44 vigentes, D46 exclusivamente histórico en 01C y las restricciones heredadas de seguridad, recuperación y experimentación. Conservar Fedora 44 GNOME como referencia original, Fedora 45 como Linux nativo actual, la ASUS ROG Strix G16 como equipo principal y Windows 11 x86-64 como objetivo. | Vigente | D22, D44, D46 |
| [D79](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Orientar el trabajo futuro autorizado a funcionalidades y entregables utilizables, con reutilización de evidencia, integración incremental, pruebas proporcionales, validaciones compactas, detección de regresiones, optimización justificada y recuperación independiente. Acotar cada bloqueo a la funcionalidad afectada y evitar campañas redundantes o ampliaciones sin aprobación. | Vigente | D103, D137 |
| [D80](experiments/PHASE_02_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Autorizar exclusivamente el cierre documental, custodia verificable y commits locales descriptivos en main. Conservar originales y distinguir la verificación de Codex de la revisión independiente de ChatGPT. La Fase 03 y posteriores requieren autorización independiente de Renato. | Histórica | D12, D96 |

### 03 · Workspace Explorer

[Cierre 03](experiments/PHASE_03_CLOSURE.md). Lectura pública y política sintética experimental. La aprobación de 03 satisface D96.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D81](experiments/PHASE_03_OWNER_APPROVAL.md) | Aplicar D79 mediante un incremento funcional de workspaces, evitando nuevos laboratorios independientes que no aporten utilidad al entregable. | Experimental | D79 |
| [D82](experiments/PHASE_03_OWNER_APPROVAL.md) | Seleccionar provisionalmente la alternativa C como estrategia experimental de 03, manteniendo Windows como autoridad real sobre los escritorios. | Experimental | D83, D86 y D98 |
| [D83](experiments/PHASE_03_OWNER_APPROVAL.md) | Limitar el proveedor nativo inicial a consultas públicas de `IVirtualDesktopManager`, sin mutaciones externas. | Experimental | D117, D155 |
| [D84](experiments/PHASE_03_OWNER_APPROVAL.md) | Desarrollar GWinNOME Workspace Explorer como entregable ejecutable de 03, sin implementar Core ni Activities Overview. | Experimental | D81–D83 y D99 |
| [D85](experiments/PHASE_03_OWNER_APPROVAL.md) | Separar identidad lógica, GUID nativo, orden, pertenencia, generación y estado de capacidad. Mantener incertidumbre explícita. | Experimental | D83 y D100 |
| [D86](experiments/PHASE_03_OWNER_APPROVAL.md) | Implementar la política dinámica inspirada en GNOME mediante un modelo puro y una demostración sobre datos propios. No modificar todavía la topología real de escritorios. | Experimental | D82 y D98 |
| [D87](experiments/PHASE_03_OWNER_APPROVAL.md) | Extender exclusivamente a 03 el stack experimental C++20, MSVC x64, Win32, Windows SDK, CMake y CTest, sin dependencias externas nuevas. | Experimental | D109 |
| [D88](experiments/PHASE_03_OWNER_APPROVAL.md) | Adoptar un proceso modular, escritor lógico único, eventos de invalidación, reconciliación acotada y RAII, sin aceptar los ADR generales de producción. | Experimental | D87, D89 y D95 |
| [D89](experiments/PHASE_03_OWNER_APPROVAL.md) | Reutilizar selectivamente los mecanismos acreditados de 01A–02, extendiendo únicamente sus alcances observacionales y de presentación propia autorizados. | Experimental | D79 |
| [D90](experiments/PHASE_03_OWNER_APPROVAL.md) | Utilizar Win32 y Direct2D/DirectWrite como base del entregable. DirectComposition será opcional para superficies propias; WGC queda fuera del alcance inicial. | Experimental | D89 y D98 |
| [D91](experiments/PHASE_03_OWNER_APPROVAL.md) | Mantener D22 y D44 íntegramente. El resultado dirigido de G12 no concede autorización operativa sobre ventanas reales. | Experimental | D22, D44, D76 |
| [D92](experiments/PHASE_03_OWNER_APPROVAL.md) | Conservar Explorer, Task View y atajos nativos. No introducir hooks globales, entrada sintética, modificación del registro ni integración COM privada activa. | Experimental | D83 y D91 |
| [D93](experiments/PHASE_03_OWNER_APPROVAL.md) | Mantener la alternativa B limitada a comparación documental, modelo puro y fixtures propios no destructivos. Cualquier prueba adicional de mutación requerirá aprobación específica. | Experimental | D82 y D94 |
| [D94](experiments/PHASE_03_OWNER_APPROVAL.md) | Sustituir la matriz experimental amplia prevista originalmente por pruebas proporcionales al backend autorizado, un recorrido manual compacto y regresiones dirigidas. Mantener los criterios de restitución para cualquier operación futura que realmente modifique el sistema. | Experimental | D79 y D103 |
| [D95](experiments/PHASE_03_OWNER_APPROVAL.md) | Mantener ADR 0006 en estado Proposed durante la implementación experimental. Su aceptación y alcance definitivo requerirán revisión de evidencia y aprobación del propietario. | Histórica · estado inicial superado | D98 |
| [D96](experiments/PHASE_03_OWNER_APPROVAL.md) | Reservar una autorización de implementación independiente para 03, con documentación, evidencia, commits locales descriptivos en main y actualización del contexto. No autorizar pushes, 04 ni fases posteriores. | Experimental | D104 y siguiente mandato D129 |

### 03 · Dictamen formal

[Cierre 03](experiments/PHASE_03_CLOSURE.md). Pertenencia parcial, Windows como autoridad y mutaciones externas fuera de alcance.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D97](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Aceptar formalmente la Fase 03 como ACCEPTED WITH LIMITATIONS, incluyendo implementación, evidencias, limitaciones y riesgos residuales. | Histórica | D98–D104 |
| [D98](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Aceptar ADR 0006 exclusivamente para la arquitectura experimental de observación pública y política dinámica sintética acreditada. | Experimental vigente | D95, ADR 0006 |
| [D99](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Incorporar Workspace Explorer y sus componentes reutilizables al patrimonio técnico de GWinNOME, sin convertir sus contratos experimentales en contratos definitivos de producción. | Vigente en 03 | D117 |
| [D100](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Aceptar la agrupación parcial por GUID como limitación conocida. Mantener la incertidumbre explícita y no introducir mecanismos privados para resolverla sin autorización independiente. | Histórica | W02, D98 |
| [D101](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Aceptar F5 tras suspensión como limitación funcional actual. Conservar la barrera de Modern Standby y D22/D44 sin modificaciones. | Histórica | W08, D44 |
| [D102](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Aceptar el alcance limitado de la evidencia de Narrador, la compatibilidad acreditada por build, las mediciones de recursos y las limitaciones de concurrencia y recuperación. | Histórica | D94 y D97 |
| [D103](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Mantener D79. No repetir pruebas ni ampliar investigaciones de la Fase 03 salvo necesidad técnica demostrada en un incremento posterior autorizado. | Vigente | D79 y D137 |
| [D104](experiments/PHASE_03_OWNER_APPROVAL.md#cierre-formal-del-28-de-diciembre-de-2026) | Autorizar exclusivamente el cierre documental, actualización de ADR, contexto, roadmap y handoff, y commits descriptivos correspondientes sobre main. No autoriza push ni inicio de la Fase 04. | Histórica | D12, D129 |

### 04 · Core

[Cierre 04](experiments/PHASE_04_CLOSURE.md) y [ADR 0019](adr/0019-core-integration.md). Core observacional integrado y reutilizable bajo D132 y D136. El mandato satisface D129.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D105](experiments/PHASE_04_OWNER_APPROVAL.md) | Primer Core integrado bajo D79 y D103. | Histórica | D79 y D103 |
| [D106](experiments/PHASE_04_OWNER_APPROVAL.md) | Nivel 1, usuario estándar, Explorer y DWM activos, sin mutaciones externas. | Histórica | ADR 0009, D135 |
| [D107](experiments/PHASE_04_OWNER_APPROVAL.md) | Monoproceso modular. Aislamiento físico solo por necesidad demostrada. | Histórica | D108, D114 y D134 |
| [D108](experiments/PHASE_04_OWNER_APPROVAL.md) | Dominio portable, plataforma Windows, aplicación y presentación con dependencias dirigidas. | Histórica | D105 y D132 |
| [D109](experiments/PHASE_04_OWNER_APPROVAL.md) | Extender C++20, MSVC x64, Windows SDK, CMake y CTest a Core, sin dependencias externas adicionales injustificadas. | Vigente | ADR 0002, 0011 y 0012, D144 |
| [D110](experiments/PHASE_04_OWNER_APPROVAL.md) | Escritor lógico único integrado en la aplicación. | Histórica | D111–D113 |
| [D111](experiments/PHASE_04_OWNER_APPROVAL.md) | IDs observacionales, generaciones y barreras conservadoras, bajo D22. | Histórica | D22, D112–D113 |
| [D112](experiments/PHASE_04_OWNER_APPROVAL.md) | Snapshots inmutables con revisión, vigencia, incertidumbre y degradación. | Histórica | D110–D113 y D141 |
| [D113](experiments/PHASE_04_OWNER_APPROVAL.md) | Cola acotada y reconciliación incremental de 01B, con resync autoritativo ante pérdida o ambigüedad. Sin sondeo periódico permanente inicial. | Histórica | D14, D22 |
| [D114](experiments/PHASE_04_OWNER_APPROVAL.md) | Inventario independiente de COM, trabajos acotados, invalidación y plazos lógicos. | Histórica | D113 y D134 |
| [D115](experiments/PHASE_04_OWNER_APPROVAL.md) | Separar observación, intención, autorización y ejecución. Sin ejecutores de mutación externa. | Histórica | D153–D154 |
| [D116](experiments/PHASE_04_OWNER_APPROVAL.md) | Preservar D22, D44 y REVIEW general de G12. Reanudación sin restablecimiento de capacidades bloqueadas. | Histórica | D22, D44, D76 |
| [D117](experiments/PHASE_04_OWNER_APPROVAL.md) | Adaptar observación pública de 03 con Windows como autoridad, GUID parciales, incertidumbre explícita y política sintética separada. | Histórica | D83, D98 y D155 |
| [D118](experiments/PHASE_04_OWNER_APPROVAL.md) | Ejecutable principal gwinnome.exe con Inspector de sesión bilingüe y accesible. | Histórica | D119, D121 y D142 |
| [D119](experiments/PHASE_04_OWNER_APPROVAL.md) | Win32, Direct2D y DirectWrite con fallback nativo en el Inspector. Renderer de Overview pendiente. | Histórica | D118 y D145 |
| [D120](experiments/PHASE_04_OWNER_APPROVAL.md) | Reutilización selectiva 01A–03. Gestos directos, atajos globales, AppBar, WGC, mutaciones y API privadas excluidos. | Histórica | D106, D117 y D136 |
| [D121](experiments/PHASE_04_OWNER_APPROVAL.md) | Diagnóstico acotado, inicio y modo seguros, salida convencional y recuperación independiente, sin procesos residentes. | Histórica | D158 |
| [D122](experiments/PHASE_04_OWNER_APPROVAL.md) | Preservar experimentos y regresiones. Extracción solo en límites reales. | Histórica | D125 y D137 |
| [D123](experiments/PHASE_04_OWNER_APPROVAL.md) | Contratos tipados internos. ABI pública y runtime de plugins pendientes. | Vigente en Core | ADR 0013 (Proposed) |
| [D124](experiments/PHASE_04_OWNER_APPROVAL.md) | Incrementos integrados en el mismo ejecutable. | Histórica | D105 y D139 |
| [D125](experiments/PHASE_04_OWNER_APPROVAL.md) | K01–K14, replay portable, pruebas Windows dirigidas y recorrido físico compacto. | Histórica | D131 |
| [D126](experiments/PHASE_04_OWNER_APPROVAL.md) | Presupuestos históricos intactos. Medir el incremento antes de optimizaciones complejas. | Histórica | D161 y ADR 0015 (Proposed) |
| [D127](experiments/PHASE_04_OWNER_APPROVAL.md) | ADR 0007, 0008, 0013 y 0015 Proposed durante 04. | Histórica | D133, ADR 0007, 0008, 0013 y 0015 |
| [D128](experiments/PHASE_04_OWNER_APPROVAL.md) | Documentación, evidencias y commits locales descriptivos en main bajo D12. | Histórica | D12 |
| [D129](experiments/PHASE_04_OWNER_APPROVAL.md) | Autorización expresa e independiente para implementar y validar 04, satisfecha por el mandato. | Histórica | D130–D138 |

### 04 · Dictamen formal

[Cierre 04](experiments/PHASE_04_CLOSURE.md). Aceptación del Core observacional, con los REVIEW y límites de recuperación conservados.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D130](experiments/PHASE_04_OWNER_APPROVAL.md) | Cerrar **PHASE 04 — ACCEPTED WITH LIMITATIONS** en su alcance integrado y observacional. | Histórica | D131–D138 |
| [D131](experiments/PHASE_04_OWNER_APPROVAL.md) | Registrar K01–K14 definitivos, 5 PASS, 7 PASS WITH LIMITATIONS, 2 REVIEW y 0 FAIL. Preservar oráculos, matriz histórica y límites. K09 y K14 conservan REVIEW. | Histórica | K09 y K14 REVIEW |
| [D132](experiments/PHASE_04_OWNER_APPROVAL.md) | Aceptar ADR 0019 exclusivamente para la arquitectura integrada y observacional de Fase 04 acreditada. | Vigente | ADR 0019 y D136 |
| [D133](experiments/PHASE_04_OWNER_APPROVAL.md) | Mantener 0007, 0008, 0013 y 0015 Proposed. Conservar 0002, 0011 y 0012 bajo D109, ADR 0006 en el alcance experimental de 03 y los demás Accepted en su alcance histórico. | Vigente | D109, D127 y D98 |
| [D134](experiments/PHASE_04_OWNER_APPROVAL.md) | Aceptar de forma limitada el aislamiento funcional del proveedor y la recuperación independiente observada. Conservar la diferencia entre plazo lógico, cancelación física, terminación de emergencia y salida limpia. El bloqueo COM nativo indefinido sigue NOT MEASURED. | Histórica | D114 y D121 |
| [D135](experiments/PHASE_04_OWNER_APPROVAL.md) | Preservar D22, D44, D25, D26, REVIEW general de G12, FAIL histórico de C04, W02/W08 y los riesgos, pendientes y límites de compatibilidad del dictamen. Mantener Nivel 1, usuario estándar, Explorer y DWM activos, autoridad de Windows e identidades observacionales. | Vigente | D22, D25, D26 y D44 |
| [D136](experiments/PHASE_04_OWNER_APPROVAL.md) | Conservar Core y `gwinnome.exe` como fundamento reutilizable para incrementos expresamente autorizados, dentro de sus capacidades acreditadas y con sus barreras vigentes. | Vigente | D132, D141 |
| [D137](experiments/PHASE_04_OWNER_APPROVAL.md) | Mantener el desarrollo incremental y la validación proporcionada bajo D79 y D103. Reutilizar evidencia pertinente y reservar nuevas mediciones para necesidades demostradas de incrementos autorizados. | Vigente | D79 y D103 |
| [D138](experiments/PHASE_04_OWNER_APPROVAL.md) | Formalizar exclusivamente el cierre documental mediante commit local en `main`. Fase 05 y posteriores, cambios de código, pushes y releases quedan fuera de esta autorización. | Histórica | D164 |

### 05 · Diseño y mandatos escalonados

[Cierre Fase 05](experiments/PHASE_05_CLOSURE.md). D139–D164 aprueban el diseño. Los mandatos separados de 05.1–05.5 limitan su ejecución. El ADR 0020 se acepta posteriormente bajo D169.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D139](experiments/PHASE_05_OWNER_APPROVAL.md) | Desarrollar Activities Overview como primer incremento visual de ventanas reales integrado en gwinnome.exe, bajo D79, D103 y D137. | Histórica | D79, D103 y D137 |
| [D140](experiments/PHASE_05_OWNER_APPROVAL.md) | Mantener Nivel 1, usuario estándar, Explorer y DWM activos, sin una nueva aplicación experimental independiente. | Vigente en 05 | ADR 0009, D106 |
| [D141](experiments/PHASE_05_OWNER_APPROVAL.md) | Reutilizar el registro central, snapshots inmutables, generaciones y reconciliación de Core conforme a ADR 0019. | Histórica | D132 y D136 |
| [D142](experiments/PHASE_05_OWNER_APPROVAL.md) | Conservar Session Inspector como herramienta operativa, diagnóstica y punto de entrada convencional al Overview. | Histórica | D118 y D141 |
| [D143](experiments/PHASE_05_OWNER_APPROVAL.md) | Mantener el monoproceso modular, escritor lógico único, STA observacional existente y dependencias dirigidas, sin nuevos hilos permanentes ni procesos auxiliares injustificados. | Histórica | D107–D114 |
| [D144](experiments/PHASE_05_OWNER_APPROVAL.md) | Extender a Fase 05 C++20, MSVC x64, Windows SDK, CMake y CTest, sin dependencias externas injustificadas. | Vigente en 05 | D109; ADR 0002, 0011 y 0012 |
| [D145](experiments/PHASE_05_OWNER_APPROVAL.md) | Utilizar Win32, Direct2D y DirectWrite como base gráfica inicial del Overview, con fallback Win32 y sin selección definitiva del renderer de producción general. | Histórica | D119, D152 |
| [D146](experiments/PHASE_05_OWNER_APPROVAL.md) | Integrar DWM Thumbnails como transporte prioritario para fuentes elegibles, mediante extensión dirigida de su validación y máximo inicial de 20 relaciones dinámicas simultáneas. | Experimental vigente | D03, ADR 0005 y D148 |
| [D147](experiments/PHASE_05_OWNER_APPROVAL.md) | Introducir un resolvedor interno exclusivamente observacional de fuentes nativas, sin publicar HWND ni conceder autoridad operativa a los tokens de Core. | Histórica | D22 y D153 |
| [D148](experiments/PHASE_05_OWNER_APPROVAL.md) | Mantener protección conservadora, placeholders y liberación de relaciones al minimizar, revocar, cerrar o invalidar su fuente o destino. Excluir WGC y cualquier mecanismo alternativo de captura. | Histórica | D146 y D158 |
| [D149](experiments/PHASE_05_OWNER_APPROVAL.md) | Autorizar una propuesta de metadata mínima y temporal para identificar tarjetas, con tratamiento local y exclusión de títulos y contenido de evidencias ordinarias. | Histórica | D163 limita custodia |
| [D150](experiments/PHASE_05_OWNER_APPROVAL.md) | Implementar layout portable, determinista, proporcional y adaptativo, con orden estable y paginación para densidades elevadas. | Histórica | D145 y D151 |
| [D151](experiments/PHASE_05_OWNER_APPROVAL.md) | Utilizar superficies propias coordinadas por monitor, con Per-Monitor DPI Awareness V2, invalidación de topología y navegación espacial común. | Histórica | D150 y D158 |
| [D152](experiments/PHASE_05_OWNER_APPROVAL.md) | Mantener DirectComposition como candidato condicionado a mejoras gráficas demostrables sobre superficies propias, sin exigirlo en el mínimo funcional inicial. | Histórica | D77, ADR 0004 (Proposed) |
| [D153](experiments/PHASE_05_OWNER_APPROVAL.md) | Separar selección local, observación, intención, autorización y ejecución. Mantener D22 y D44 íntegramente. | Vigente | D22, D44, D154 y D165 |
| [D154](experiments/PHASE_05_OWNER_APPROVAL.md) | Reservar una puerta de evaluación y aprobación específica para activación externa; evaluar restauración y cierre como capacidades separadas. Sin ejecutores de mutación en el incremento observacional inicial. | Vigente | D153, D165–D168 |
| [D155](experiments/PHASE_05_OWNER_APPROVAL.md) | Consumir exclusivamente observaciones acreditadas de escritorios virtuales, comprobar workspace_freshness y generaciones, y conservar Windows como autoridad real. | Vigente | D98 y D117 |
| [D156](experiments/PHASE_05_OWNER_APPROVAL.md) | Permitir el funcionamiento del Overview ante COM no disponible, cuarentena o pertenencias desconocidas, sin presentar información obsoleta como confirmación vigente. | Histórica | D134 y D155 |
| [D157](experiments/PHASE_05_OWNER_APPROVAL.md) | Utilizar apertura convencional, navegación local, acceso por teclado y Escape. No incorporar atajos globales, gestos globales, AppBar ni modificaciones de preferencias del sistema. | Histórica | D245–D252 tienen mandato separado |
| [D158](experiments/PHASE_05_OWNER_APPROVAL.md) | Revocar el Overview y retirar recursos ante barreras conocidas de sesión y energía, con revalidación y reapertura manual. Mantener modo seguro y recuperación independiente por PID. | Vigente | D44, D154, D166 |
| [D159](experiments/PHASE_05_OWNER_APPROVAL.md) | Desarrollar mediante incrementos 05.1–05.5 integrados, funcionales y verificables, sin anticipar fases posteriores. | Histórica | D164 y mandatos 05.x |
| [D160](experiments/PHASE_05_OWNER_APPROVAL.md) | Aprobar la matriz propuesta O01–O12 como estructura de validación dirigida, concretando oráculos, cantidades y protocolos antes de ejecutar las pruebas. | Histórica | D161, D163 |
| [D161](experiments/PHASE_05_OWNER_APPROVAL.md) | Conservar presupuestos históricos de rendimiento y efectuar mediciones atribuibles. No aceptar automáticamente ADR 0015 ni extrapolar a hardware, builds o frecuencias no ensayadas. | Histórica | D126, ADR 0015 (Proposed) |
| [D162](experiments/PHASE_05_OWNER_APPROVAL.md) | Preparar ADR 0020 inicialmente Proposed, mantener los ADR generales pendientes en sus estados y preservar íntegramente la evidencia histórica. | Histórica · estado inicial superado | D169 acepta ADR 0020 |
| [D163](experiments/PHASE_05_OWNER_APPROVAL.md) | Exigir documentación, evidencias saneadas, actualización de contexto y roadmap, handoff, auditoría independiente y aprobación expresa para el cierre. Solo commits locales descriptivos sobre main cuando se autorice la implementación. | Histórica | D12, D137 |
| [D164](experiments/PHASE_05_OWNER_APPROVAL.md) | Reservar una autorización de implementación independiente tras aprobar estas decisiones. Excluir pushes, releases, ramas adicionales, cambios de visibilidad y Fase 06 o posteriores. | Histórica | Mandato inicial 05.1 y mandatos 05.x |

### 05.4 · Autoridad futura

[Cierre 05.4](experiments/PHASE_05_04_CLOSURE.md) y [mandato 05.5-A](experiments/PHASE_05_05_OWNER_MANDATE.md). Barreras específicas para activación, con D168 como excepción posterior y limitada de D166.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D165](experiments/PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) | Separar evaluación, intención y permiso operativo. Cualquier permiso de activación futuro será temporal, revocable, ligado a una sola intención y de consumo único. | Vigente | D153, D154, D167 |
| [D166](experiments/PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) | Exigir validación física dirigida de D44 con intención pendiente al recibir la señal, correlación UTC y evidencia de la fase Sleep. Separar revocación lógica, recursos DWM y operaciones COM. | Vigente · pendiente | D44; excepción D168 |
| [D167](experiments/PHASE_05_04_AUTHORITY.md#decisiones-del-propietario) | Primer piloto limitado a `SetForegroundWindow` con confirmación observacional, sin restauración ni otro efecto externo. El ejecutor real exige acreditar las barreras, revisión independiente y autorización operativa específica de Renato. | Aprobada con condiciones | D154, D165–D166, D168 y mandato 05.5-B |

### 05.5-A · Excepción D168

[Mandato 05.5-B](experiments/PHASE_05_05_B_OWNER_MANDATE.md) y [cierre de 05.5-B](experiments/PHASE_05_05_B_CLOSURE.md). G16, build acreditado y fixture descartable, con Release y Debug dirigidos antes de cualquier llamada real.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D168](experiments/PHASE_05_05_A_CLOSURE.md#d168--excepción-de-entrada-al-piloto) | Aceptar una excepción de entrada a 05.5-B para una sola solicitud de foreground por gesto sobre fixture propio descartable en la G16 acreditada, con usuario estándar, corriente alterna, Explorer/DWM y placeholders. Exigir Off con permiso operativo vigente en prueba dirigida antes de toda llamada real. D44.1 y D44.3 físicos siguen abiertos. | Experimental vigente | D22, D44, D154, D166, D169 |

### 06.1 · Catálogo y Grid

[Cierre 06.1](experiments/PHASE_06_01_CLOSURE.md). Solo alcance observacional del catálogo. D169 formaliza por separado el ADR 0020 de Fase 05.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D169](experiments/PHASE_06_01_OWNER_MANDATE.md) | Aceptar ADR 0020 exclusivamente para la arquitectura integrada acreditada de Activities Overview, sus hosts coordinados, proyección observacional, controles nativos, ciclo de vida, barreras, DWM experimental dentro de sus límites y la frontera privada del piloto D168. Se conservan los REVIEW y límites de compatibilidad. | Vigente | ADR 0020, D132, D168 |
| [D170](experiments/PHASE_06_01_OWNER_MANDATE.md) | Integrar catálogo y cuadrícula en gwinnome.exe con el Core y la presentación existente. | Histórica | D169 y D171–D174 |
| [D171](experiments/PHASE_06_01_OWNER_MANDATE.md) | Consultar AppsFolder mediante API públicas de Windows Shell, con medición de cobertura Win32 y empaquetada y estados parciales. | Histórica | D170, D172–D173 |
| [D172](experiments/PHASE_06_01_OWNER_MANDATE.md) | Separar identidades, generaciones e instantáneas de aplicaciones de los tokens de ventanas y la autoridad operativa. | Histórica | D22 y D153 |
| [D173](experiments/PHASE_06_01_OWNER_MANDATE.md) | Mantener enumeración, búsqueda e iconos en rutas acotadas con invalidación y recuperación independientes de la latencia del proveedor. | Histórica | D179 |
| [D174](experiments/PHASE_06_01_OWNER_MANDATE.md) | Autorizar filtro local y favoritos de sesión. Lanzamiento y persistencia requieren incrementos y mandatos propios. | Histórica | D180, D182 y D223 tienen alcances propios |

### 06.1-B · Búsqueda mejorada

Incluye el cierre y ADR de 06.1. [Cierre 06.1-B](experiments/PHASE_06_01_B_CLOSURE.md). 06.2 se prepara documentalmente hasta recibir su mandato.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D175](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Cerrar 06.1 como ACCEPTED WITH LIMITATIONS tras auditoría independiente y recorrido satisfactorio comunicado por Renato. | Histórica | D176 |
| [D176](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Aceptar ADR 0021 exclusivamente para la arquitectura integrada y observacional acreditada del catálogo. | Vigente | ADR 0021, D169–D174 y D188 |
| [D177](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Adoptar un motor local compartido inspirado en Android Launcher de Renato. | Histórica | D178–D180 |
| [D178](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Incorporar ranking determinista, siglas automáticas completas y simplificadas, alias bilingües vinculados a identidades comprobadas y prefijos combinados en orden. | Histórica | D177 y D179 |
| [D179](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Asociar datos preprocesados al snapshot vigente. Mantener búsqueda acotada e independiente de Shell. | Histórica | D173 |
| [D180](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Conservar favoritos primero con consulta vacía y priorizar relevancia con consulta activa. | Histórica | D174 |
| [D181](experiments/PHASE_06_01_B_OWNER_MANDATE.md) | Validar proporcionalmente con el banco existente conforme a D79, D103 y D137. | Histórica | D79, D103, D137 y D188 |

### 06.2-A · Lanzamiento de fixture

[Cierre 06.2-A](experiments/PHASE_06_02_A_CLOSURE.md). Opt-in, G16 y fixture Win32 propio. D188 registra un cierre histórico de 06.1-B.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D182](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Incremento integrado y opt-in. Un fixture Win32 propio constituye el único destino inicial. | Experimental | D174, D183–D187 y D196 |
| [D183](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | `ShellExecuteExW`, verbo `open`, ejecutable local con ruta absoluta validada, argumentos vacíos y directorio de trabajo fijo. STA fuera de la interfaz. | Experimental | D182 y D196 |
| [D184](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Permiso efímero consumible una vez, vinculado al contexto, selección, identidad, destino y gesto. Revalidación y revocación previas al despacho. | Experimental | D153, D185, D203 |
| [D185](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Botón nativo **Abrir / Open** como gesto independiente. Enter y doble clic sobre tarjetas conservan la selección local. | Experimental | D193, D254 bajo alcance propio |
| [D186](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Los destinos Win32 adicionales requieren aprobación. Aplicaciones empaquetadas, accesos directos y namespace Shell requieren evaluación separada. | Experimental | D189, D200 y D210 en sus mandatos |
| [D187](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Oráculos separados de solicitud, retorno y efecto. Validación proporcional y recuperación independiente. | Experimental | D191, D197 y D204 |
| [D188](experiments/PHASE_06_02_A_OWNER_MANDATE.md) | Cerrar [06.1-B como ACCEPTED WITH LIMITATIONS](experiments/PHASE_06_01_B_CLOSURE.md) y acreditar la búsqueda integrada en su alcance auditado. | Histórica | D176–D181 |

### 06.2-B · Win32 directo

Incluye cierre y ADR de 06.2-A. [Cierre 06.2-B](experiments/PHASE_06_02_B_CLOSURE.md). G16 inscrita, usuario estándar y solo destinos que cumplan la política autorizada.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D189](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Integrar la primera clase Win32 directa y local. Candidatos iniciales `MSEdge` y `Microsoft.VisualStudioCode`. | Experimental | D190–D193 y D199 |
| [D190](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Exigir correlación por identidad exacta, procedencia de instalación, editor, archivo final, política de privilegios y apertura directa con argumentos vacíos. | Experimental | D189, D191 y D192 |
| [D191](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Separar admisión, despacho, retorno, nuevo proceso, reutilización corroborada y efecto desconocido. | Experimental | D187 y D204 |
| [D192](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Proporcionar admisión proporcional por clase. Los destinos adicionales requieren autorización. | Experimental | D186, D189 y D215 |
| [D193](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Verificar primero la clase con **Abrir / Open**. Enter y doble clic requieren repetir las pruebas dirigidas aplicables sobre esa misma frontera. | Experimental | D185 y D197 |
| [D194](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Propuesta documental 06.2-C para Bloc de notas, Calculadora y Paint. Implementación bajo mandato independiente. | Experimental | D200–D207 |
| [D195](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Cerrar 06.2-A como ACCEPTED WITH LIMITATIONS con el recorrido físico y la auditoría independiente acreditados. | Histórica | D182–D187 y D196 |
| [D196](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Aceptar ADR 0022 dentro de la arquitectura y piloto de D182–D187. | Experimental vigente | ADR 0022, D182–D187 |
| [D197](experiments/PHASE_06_02_B_OWNER_MANDATE.md) | Exigir verificaciones dirigidas satisfactorias en Release y Debug antes de los pilotos reales. Preservar el perfil y aplicaciones del propietario. Entregar candidatos que cumplan la política y documentar los pendientes. | Experimental vigente | D187, D193 y D200–D207 |

### 06.2-C · Aplicaciones empaquetadas

Incluye cierre y ADR de 06.2-B. [Cierre 06.2-C](experiments/PHASE_06_02_C_CLOSURE.md). Pilotos G16 Release y Debug dirigidos antes de solicitudes reales.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D198](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Cerrar 06.2-B como ACCEPTED WITH LIMITATIONS. | Histórica | D189–D197 |
| [D199](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Aceptar ADR 0023 para la clase Win32 directa acreditada. | Experimental vigente | ADR 0023, D189–D193 |
| [D200](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Integrar una ruta empaquetada. Candidatos Bloc de notas, Calculadora y Paint registrados para el usuario actual. | Experimental | D194, D201–D205 y D209 |
| [D201](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Evaluar y utilizar IApplicationActivationManager::ActivateApplication con AUMID exacto, argumentos vacíos y AO_NONE. | Experimental | D200, D202 y D209 |
| [D202](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Verificar registro y vigencia por usuario, familia, paquete y aplicación del manifiesto. | Experimental | D200, D201, D214 |
| [D203](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Reutilizar selección, catálogo, búsqueda, gestos, permiso consumible y recuperación. | Experimental | D184 y D190 |
| [D204](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Distinguir despacho, HRESULT, PID, proceso nuevo, reutilización y efecto. | Experimental | D187 y D191 |
| [D205](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Mantener adaptadores separados y una sola cuadrícula en el modo experimental integrado. | Experimental | D183 y D201 |
| [D206](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Preparar 06.2-D documentalmente, incluida una política para instalaciones por usuario. | Experimental | D210–D218 |
| [D207](experiments/PHASE_06_02_C_OWNER_MANDATE.md) | Reservar recuperación de ventanas existentes para una política distinta. Preservar D22 y D168. | Experimental | D22, D168 |

### 06.2-D · Registro declarativo

Incluye cierre y ADR de 06.2-C. [Cierre 06.2-D](experiments/PHASE_06_02_D_CLOSURE.md). Candidatos acreditados y autoridad acotada de lanzamiento, con modo seguro y argumentos vacíos.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D208](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Cerrar 06.2-C como ACCEPTED WITH LIMITATIONS. | Histórica | D200–D207 |
| [D209](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Aceptar ADR 0024 dentro de la arquitectura empaquetada acreditada. | Experimental vigente | ADR 0024, D200–D207 |
| [D210](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Autorizar 06.2-D como último incremento de fundamentos de lanzamiento. | Experimental | D206, D218 |
| [D211](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Sustituir perfiles individuales de código por una política declarativa verificable. | Experimental vigente | ADR 0025, D220 |
| [D212](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Ampliar la clase Win32 administrada y evaluar Word. | Experimental | D189, D215 |
| [D213](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Acreditar instalaciones legítimas por usuario cuando exista evidencia proporcionada. Evaluar VS Code. | Experimental | D190, D215 |
| [D214](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Ampliar la clase empaquetada mediante identidad y registro comunes. | Experimental | D202 y D215 |
| [D215](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Alta proporcional por clase y aprobación explícita del destino. | Experimental | D211, D212–D214 |
| [D216](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Aislar resolución lenta cuando afecte la disponibilidad del resto. | Experimental | D211 y D217 |
| [D217](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Consolidar experiencia y recuperación. | Experimental | D187, D216 y D218 |
| [D218](experiments/PHASE_06_02_D_OWNER_MANDATE.md) | Preparar el cierre de 06.2 sin ampliar autoridad sobre ventanas. | Experimental | D207 y D221 |

### 06.3 · Organización local

Incluye cierre de 06.2-D y consolidado de 06.2. [Cierre 06.3](experiments/PHASE_06_03_CLOSURE.md). Cambios locales por identidad, sin concesión de capacidad de lanzamiento.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D219](experiments/PHASE_06_03_OWNER_MANDATE.md) | Cerrar 06.2-D como ACCEPTED WITH LIMITATIONS. | Histórica | D210–D218 |
| [D220](experiments/PHASE_06_03_OWNER_MANDATE.md) | Aceptar ADR 0025 en su alcance acreditado. | Experimental vigente | ADR 0025 y D211 |
| [D221](experiments/PHASE_06_03_OWNER_MANDATE.md) | Cerrar 06.2 como ACCEPTED WITH LIMITATIONS. | Histórica | D195, D198, D208 y D219 |
| [D222](experiments/PHASE_06_03_OWNER_MANDATE.md) | Autorizar 06.3. | Histórica | D223–D230 y D231 |
| [D223](experiments/PHASE_06_03_OWNER_MANDATE.md) | Persistir favoritos por identidad exacta. | Histórica | D172, D180 |
| [D224](experiments/PHASE_06_03_OWNER_MANDATE.md) | Incorporar carpetas locales de un nivel. | Histórica | D223, D225–D226 |
| [D225](experiments/PHASE_06_03_OWNER_MANDATE.md) | Incorporar orden manual y controles accesibles. | Histórica | D239, D255 |
| [D226](experiments/PHASE_06_03_OWNER_MANDATE.md) | Almacenar preferencias locales con versión, validación, límites y recuperación. | Histórica | D223–D225, D233 |
| [D227](experiments/PHASE_06_03_OWNER_MANDATE.md) | Separar preferencias y autoridad de lanzamiento. | Vigente en 06.3 | D184, D215 |
| [D228](experiments/PHASE_06_03_OWNER_MANDATE.md) | Normalizar la edición de texto en gwinnome.exe. | Histórica | D229, D235 |
| [D229](experiments/PHASE_06_03_OWNER_MANDATE.md) | Preservar búsqueda, identidad, accesibilidad y recuperación. | Histórica | D225, D227–D228 |
| [D230](experiments/PHASE_06_03_OWNER_MANDATE.md) | Preparar una propuesta documental de 06.4. | Histórica | D234–D240 |

### 06.3 · Dictamen formal

Acredita organización y persistencia de 06.3. El cierre preserva UX, almacenamiento bloqueado y pendientes físicos de IME y accesibilidad.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D231](experiments/PHASE_06_03_CLOSURE.md) | Cerrar 06.3 como ACCEPTED WITH LIMITATIONS. | Histórica | D222–D230 |
| [D232](experiments/PHASE_06_03_CLOSURE.md) | Aceptar ADR 0026 para la organización y persistencia acreditadas. | Vigente | ADR 0026, D223–D229 |
| [D233](experiments/PHASE_06_03_CLOSURE.md) | Conservar las limitaciones de interacción, almacenamiento y cobertura física. | Histórica | D231, D239 |

### 06.4 · Búsqueda y cuadrícula

[Cierre 06.4](experiments/PHASE_06_04_CLOSURE.md). Proveedores locales observacionales con identidad separada y arrastre interno.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D234](experiments/PHASE_06_04_OWNER_MANDATE.md) | Autorizar 06.4. | Histórica | D230, D241 |
| [D235](experiments/PHASE_06_04_OWNER_MANDATE.md) | Integrar la búsqueda en Activities Overview reutilizando catálogo, motor y editor. | Histórica | D177–D179, D228 |
| [D236](experiments/PHASE_06_04_OWNER_MANDATE.md) | Incorporar proveedores locales observacionales mediante APIs públicas. | Histórica | D235, D237–D238 |
| [D237](experiments/PHASE_06_04_OWNER_MANDATE.md) | Separar identidades, resultados y autoridad por proveedor. | Histórica | D172 y D227 |
| [D238](experiments/PHASE_06_04_OWNER_MANDATE.md) | Acotar consultas y publicaciones, preservar privacidad y recuperación independiente. | Histórica | D79, D137, D237 |
| [D239](experiments/PHASE_06_04_OWNER_MANDATE.md) | Mejorar organización mediante arrastre y navegación directa con alternativa de teclado. | Histórica | D225, D233 y D255 |
| [D240](experiments/PHASE_06_04_OWNER_MANDATE.md) | Preparar la propuesta de cierre de Fase 06. | Histórica | D244 |

### 06 · Dictamen final

[Cierre Fase 06](experiments/PHASE_06_CLOSURE.md). Acreditación de búsqueda y cuadrícula, con límites de UX. Fase 07 tiene su propio mandato.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D241](experiments/PHASE_06_04_CLOSURE.md) | Cerrar 06.4 como ACCEPTED WITH LIMITATIONS. | Histórica | D234–D240 |
| [D242](experiments/PHASE_06_04_CLOSURE.md) | Aceptar ADR 0027 exclusivamente para la búsqueda local y la interacción de cuadrícula acreditadas. | Vigente | ADR 0027, D235–D239 |
| [D243](experiments/PHASE_06_04_CLOSURE.md) | Conservar como limitaciones no bloqueantes la UX de creación y navegación entre carpetas y las animaciones de arrastre pendientes. | Histórica | D233, D239 |
| [D244](experiments/PHASE_06_04_CLOSURE.md) | Cerrar la Fase 06 como ACCEPTED WITH LIMITATIONS. | Histórica | D175, D188, D221, D231 y D241 |

### 07.1 · Top Bar y Dash

[Cierre 07.1](experiments/PHASE_07_01_CLOSURE.md). Usar la correspondencia por ID restituida por indicación de Renato. Sin reserva de área en el incremento y sin ampliación de capacidades.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D245](experiments/PHASE_07_01_OWNER_MANDATE.md) | Autorizar exclusivamente 07.1 como primer incremento de Fase 07. | Histórica | D244, D253 |
| [D246](experiments/PHASE_07_01_OWNER_MANDATE.md) | Integrar Top Bar y Dash en `gwinnome.exe`, reutilizando Win32 y los componentes existentes, sin nuevas dependencias. | Histórica | D142, D247–D248 |
| [D247](experiments/PHASE_07_01_OWNER_MANDATE.md) | Establecer una Top Bar inicial en el monitor principal, con Activities, reloj y estado básico, de activación explícita y sin reserva de área. | Histórica | D261 y D263 tras mandato separado |
| [D248](experiments/PHASE_07_01_OWNER_MANDATE.md) | Integrar el Dash dentro de Activities Overview y compartir catálogo, iconos, favoritos e identidades con Application Grid. | Histórica | D176, D232 y D255 |
| [D249](experiments/PHASE_07_01_OWNER_MANDATE.md) | Conservar la autoridad de lanzamiento y activación vigente; ninguna nueva superficie ampliará los permisos existentes. | Vigente en 07.1 | D22, D44, D154, D158, D166, D168 y D254 |
| [D250](experiments/PHASE_07_01_OWNER_MANDATE.md) | Mantener Explorer, DWM, barra de tareas, bandeja nativa y recuperación independiente disponibles. | Histórica | D140, ADR 0009 |
| [D251](experiments/PHASE_07_01_OWNER_MANDATE.md) | Aplicar validación proporcional bajo D79, D103 y D137, incluyendo ES/EN, teclado, recursos y regresiones pertinentes. | Histórica | D79, D103, D137 y D257 |
| [D252](experiments/PHASE_07_01_OWNER_MANDATE.md) | Preparar documentalmente 07.2 y dejar su implementación sujeta a autorización independiente. | Histórica | D260–D266 bajo mandato separado |

### 07.1-B · Corrección y UX

[Cierre 07.1](experiments/PHASE_07_01_CLOSURE.md). Corrección final, lanzamiento de Dash bajo 06.2, con opt-in y vínculo G16 intactos.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D253](experiments/PHASE_07_01_B_OWNER_MANDATE.md) | Ejecutar 07.1-B como incremento correctivo final de 07.1. | Histórica | D245–D252 y D258 |
| [D254](experiments/PHASE_07_01_B_OWNER_MANDATE.md) | Habilitar el lanzamiento directo desde Dash reutilizando la infraestructura y autoridad acreditadas en 06.2, sin ampliar los destinos autorizados. | Experimental vigente | D221 y D249, ADR 0022–0025 |
| [D255](experiments/PHASE_07_01_B_OWNER_MANDATE.md) | Permitir la reorganización de favoritas mediante arrastre desde el propio Dash, compartiendo la persistencia de Application Grid. | Histórica | D232, D239 y D248 |
| [D256](experiments/PHASE_07_01_B_OWNER_MANDATE.md) | Implementar un Dash compacto, centrado dinámicamente, accesible y compatible con ES/EN y DPI. | Histórica | D251 |
| [D257](experiments/PHASE_07_01_B_OWNER_MANDATE.md) | Aplicar validación dirigida, conservar las evidencias anteriores y someter 07.1 a aceptación definitiva. | Histórica | D251 y D258 |

### 07.1 · Dictamen formal

[Cierre 07.1 y 07.1-B](experiments/PHASE_07_01_CLOSURE.md). Aceptación en el alcance acreditado. 07.2 requiere mandato separado.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D258](experiments/PHASE_07_01_OWNER_APPROVAL.md) | Cerrar 07.1 y 07.1-B como ACCEPTED WITH LIMITATIONS. | Histórica | D245–D257 |
| [D259](experiments/PHASE_07_01_OWNER_APPROVAL.md) | Aceptar ADR 0028 exclusivamente dentro del alcance acreditado. | Vigente | ADR 0028, D258 |

### 07.2 · AppBar y Native Tray

[Cierre 07.2](experiments/PHASE_07_02_CLOSURE.md). Reserva propia primaria explícita, arranque sin reserva, barra flotante y recuperación independiente.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D260](experiments/PHASE_07_02_OWNER_MANDATE.md) | Autorizar 07.2 — AppBar and Native Tray. | Histórica | D252, D258 |
| [D261](experiments/PHASE_07_02_OWNER_MANDATE.md) | Integrar una reserva superior propia, explícita y limitada al monitor principal. | Histórica | D51, D247, ADR 0029 |
| [D262](experiments/PHASE_07_02_OWNER_MANDATE.md) | Adaptar negociación, aislamiento y recuperación acreditados en 01D. | Histórica | ADR 0018, D55 |
| [D263](experiments/PHASE_07_02_OWNER_MANDATE.md) | Conservar la barra flotante de 07.1 como alternativa reversible. | Histórica | D247, D259 |
| [D264](experiments/PHASE_07_02_OWNER_MANDATE.md) | Integrar un icono propio con la bandeja nativa bajo autoridad de Explorer. | Histórica | D250, ADR 0029 |
| [D265](experiments/PHASE_07_02_OWNER_MANDATE.md) | Exigir recuperación independiente, restitución verificada y cancelación frente a incertidumbre. | Vigente en 07.2 | D55, D262, ADR 0029 |
| [D266](experiments/PHASE_07_02_OWNER_MANDATE.md) | Aplicar verificación proporcional bajo D79, D103 y D137. Fases posteriores requieren autorización expresa. | Histórica | D79, D103, D137 y D267 |

### 07 · Dictamen final y puerta 08

[Cierre 07](experiments/PHASE_07_CLOSURE.md). Preserva 07.1 y 07.2 en sus límites acreditados. D270 autoriza únicamente trabajo previo a la implementación de 08.

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D267](experiments/PHASE_07_OWNER_APPROVAL.md) | Aceptar 07.2 con limitaciones dentro del alcance acreditado. | Histórica | D260–D266 |
| [D268](experiments/PHASE_07_OWNER_APPROVAL.md) | Aceptar ADR 0029 exclusivamente dentro del alcance arquitectónico y operativo acreditado de 07.2. | Vigente | ADR 0029, D267 |
| [D269](experiments/PHASE_07_OWNER_APPROVAL.md) | Cerrar la Fase 07 como ACCEPTED WITH LIMITATIONS, conservando el cierre previo de 07.1 y 07.1-B y ADR 0028 Accepted. | Histórica | D258–D259 y D267–D268 |
| [D270](experiments/PHASE_07_OWNER_APPROVAL.md) | Autorizar exclusivamente el análisis, diseño y planificación de Fase 08. Su implementación requiere una aprobación posterior y expresa de Renato. | Vigente | D269 y D271–D285 |

### 08.1 · Integrated Workspace Overview

[Aprobación literal D271–D285](experiments/PHASE_08_01_OWNER_APPROVAL.md) · [Mandato de reinicio](experiments/PHASE_08_01_OWNER_MANDATE.md).

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D271](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Adoptar la alternativa C evolucionada como orientación arquitectónica integrada de Fase 08. | Vigente | D270 y mandato 08.1 |
| [D272](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Mantener Windows como autoridad sobre escritorios virtuales reales y descartar la virtualización basada en ocultar o minimizar ventanas externas. | Vigente | D270 y mandato 08.1 |
| [D273](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Implementar Workspace Manager dentro de gwinnome.exe, reutilizando Core y Activities Overview. | Vigente | D270 y mandato 08.1 |
| [D274](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Separar identidad lógica, pertenencia observada, escritorio activo, selección, orden de presentación, generaciones y capacidades. | Vigente | D270 y mandato 08.1 |
| [D275](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Limitar 08.1 a las dos consultas públicas acreditadas de IVirtualDesktopManager, sin mutaciones externas. | Vigente | D270 y mandato 08.1 |
| [D276](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Incorporar navegación horizontal y tarjetas de ventanas de otros escritorios mediante proyección observacional segura. | Vigente | D270 y mandato 08.1 |
| [D277](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Mantener un modelo global para todos los monitores, coordinado mediante los hosts existentes. | Vigente | D270 y mandato 08.1 |
| [D278](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Conservar Explorer, DWM, Task View, atajos nativos y recuperación independiente. | Vigente | D270 y mandato 08.1 |
| [D279](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Mantener D22 y D44 y todas las limitaciones operativas heredadas, sin extrapolar D168. | Vigente | D270 y mandato 08.1 |
| [D280](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Reservar para 08.2 la calificación de nuevas capacidades de topología nativa, incluida cualquier propuesta de API no documentada bajo ADR 0010. | Vigente | D270 y mandato 08.1 |
| [D281](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Condicionar la creación, eliminación, cambio y movimiento de ventanas a autorizaciones operativas independientes y verificadas. | Vigente | D270 y mandato 08.1 |
| [D282](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Mantener la política dinámica real condicionada a capacidad de enumeración, ocupación, creación, eliminación y recuperación. | Vigente | D270 y mandato 08.1 |
| [D283](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Aplicar D79, D103 y D137 mediante pruebas dirigidas, regresiones pertinentes y un recorrido físico compacto en G16. | Vigente | D270 y mandato 08.1 |
| [D284](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Crear ADR 0030 en estado Proposed durante 08.1, sujeto a evidencia y aceptación expresa. | Histórica | D270, D288 y mandato 08.1 |
| [D285](experiments/PHASE_08_01_OWNER_APPROVAL.md) | Limitar el primer mandato de implementación exclusivamente a 08.1, desarrollando sobre main, sin push ni inicio de 08.2 o Fase 09. | Histórica | D270, D287, D289 y mandato 08.1 |
| [D286](experiments/PHASE_08_01_OWNER_APPROVAL.md#d286--autorización-expresa-de-081-r) | Se autoriza exclusivamente la implementación del incremento correctivo 08.1-R, dentro de la Fase 08.1. | Histórica | D22, D44, D271–D285, D287 y mandato 08.1-R |

### 08.1 · Cierre definitivo y autorización delimitada de 08.2

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D287](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Cerrar 08.1 y 08.1-R como ACCEPTED WITH LIMITATIONS y conservar las campañas existentes. | Histórica | D271–D286 |
| [D288](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Aceptar ADR 0030 exclusivamente para la arquitectura observacional integrada acreditada. | Vigente | D284, D287 |
| [D289](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Iniciar análisis y planificación de 08.2. | Vigente | D280, D292 |
| [D290](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Implementar Quitar de favoritas desde el Dash y efectuar validación dirigida. | Vigente | ADR 0026, D248, D254–D255 |
| [D291](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Conservar D22, D44 y las demás restricciones en sus alcances vigentes. | Vigente | D22, D44, D279 |
| [D292](experiments/PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) | Exigir autorización expresa posterior para nuevas mutaciones externas, contratos privados y avances de fase. | Vigente | ADR 0010, D281–D282 |

### 08.2-A · Calificación de topología y menú contextual del Dash

| ID y expediente de aprobación | Decisión | Estado de consulta | Relaciones |
|---|---|---|---|
| [D293](experiments/PHASE_08_02_A_OWNER_MANDATE.md) | Autorizar C01–C03 de solo lectura y contraste manual de C05–C06 en G16 26300.10251. | Aprobada con condiciones | D289, D295 |
| [D294](experiments/PHASE_08_02_A_OWNER_MANDATE.md) | Autorizar el rol temporal explícito y aislado del mismo ejecutable. | Vigente | ADR 0010, ADR 0019 |
| [D295](experiments/PHASE_08_02_A_OWNER_MANDATE.md) | Exigir ABI exacta y dos revisiones calificadas independientes antes de ejecutar un contrato privado. | Vigente fuera de la sustitución acotada de D301 | D292, ADR 0010, D301 |
| [D296](experiments/PHASE_08_02_A_OWNER_MANDATE.md) | Corregir la retirada de favoritas mediante menú contextual nativo de clic izquierdo. | Sustituida en el gesto | D290, D298, ADR 0028 |
| [D297](experiments/PHASE_08_02_A_OWNER_MANDATE.md) | Conservar D22, D44 y las puertas restantes, con 08.2-A en REVIEW y ADR 0031 Proposed. | Vigente | D291–D292 |
| [D298](experiments/PHASE_08_02_A_OWNER_MANDATE.md#continuación--d298) | Sustituir el gesto de apertura por clic derecho, con selección por clic izquierdo y acceso por teclado. | Vigente · mejora cerrada | D293–D297, [cierre](experiments/PHASE_08_02_A_DASH_CLOSURE.md) |
| [D299](experiments/PHASE_08_02_A_OWNER_MANDATE.md#continuación--d299) | Autorizar adquisición, identificación y liberación controladas del servicio COM candidato en el rol aislado de G16. | Experimental · adquisición PASS · atribución del servidor REVIEW | ADR 0010, D293–D295, D22, D44 · [resultados](experiments/PHASE_08_02_A_D299.md) |
| [D300](experiments/PHASE_08_02_A_OWNER_MANDATE.md#continuación--d300-y-d301) | Diagnosticar temporalmente COM/RPC para correlacionar la adquisición con el servidor efectivo bajo usuario estándar. | Aprobada | D299, D22, D44 |
| [D301](experiments/PHASE_08_02_A_OWNER_MANDATE.md#continuación--d300-y-d301) | Sustituir los dos dictámenes externos de D295 por evidencia reproducible, auditoría independiente del implementador y ensayo de solo lectura para C01–C03 en entorno desechable exacto. | Aprobada · piloto condicionado | ADR 0010, ADR 0031 Proposed, D293–D295, D299–D300 |
