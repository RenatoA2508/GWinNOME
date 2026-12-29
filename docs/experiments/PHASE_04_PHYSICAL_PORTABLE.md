# Fase 04 · validación física y portable

Consolidación del 28 de diciembre de 2026 para la auditoría independiente.
La calificación física confirmada por la auditoría es **PASS WITH LIMITATIONS**. Renato
realizó el recorrido y la ejecución portable en la ASUS ROG Strix G16.
Codex cotejó los registros Fedora y revisó el código. La campaña y el
recorrido se conservan como ejecuciones del propietario.

## Fedora 45 nativo · prueba automatizada ejecutada por Renato

Fedora release 45, kernel `7.3.10-300.fc45.x86_64`, GCC `16.2.1 20261029`
(Red Hat `16.2.1-3`), CMake y CTest 4.3.0, Release. Renato informó HEAD
`ea6b8140125ef2de41cccad8a199a42efc566d7c`. El log de CTest no contiene
HEAD ni versión del kernel. Se cotejó que el código y la configuración
de compilación/pruebas no difieren de `8181c3d`.

```bash
cmake -S . -B out/core04-fedora \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=ON

cmake --build out/core04-fedora \
  --target gwin-core-tests \
  --parallel

ctest --test-dir out/core04-fedora \
  -L portable \
  -R '^core\.' \
  --output-on-failure \
  --verbose
```

**11/11 PASS**, 0 fallidas, 100 % superadas. El propietario comunicó
**0,04 s de tiempo total real** en la salida de consola. `LastTest.log`
acredita los once PASS y registra 0,03 s·proc para cada etiqueta agregada
`core` y `portable`. Son métricas distintas. Los ordinales `1/38` a
`11/38` corresponden al registro de CTest, con once casos seleccionados.

`core.replay`, `core.identity`, `core.admission`, `core.overflow`,
`core.correlation`, `core.snapshot`, `core.providers`, `core.authority`,
`core.session`, `core.topology` y `core.churn`.

Se recuperaron `LastTest.log` y `CTestCostData.txt`. El inventario recoge
sus SHA-256 y la sanitización de rutas. No se repitió la ejecución y no se
localizó un volcado independiente de la salida de consola. La cobertura
portable corresponde al modelo de Core y sus fixtures. [Custodia](evidence/04/README.md#fedora-45-nativo).

## Windows en la G16 · observaciones comunicadas por Renato

Se usó el Release corregido `8181c3ddfd2431d3209ffc22b931771688771da9`.
SHA-256 de referencia del ejecutable
`66c7c0fb86c1324477b66a5ab84ac27bd0e04913cb174c8149bfafcaf2d3c383`.
La compilación consta en el diagnóstico comunicado. El binario Windows no
está en el checkout Fedora para verificar nuevamente su huella. La batería
automatizada de referencia registra Windows 11 x64 26300.10251. El reporte
físico identifica la G16 y el binario, sin un registro separado del build
de Windows para cada paso. [Custodia Windows](evidence/04/event-followup/README.md).

| Bloque | Resultado comunicado |
|---|---|
| Arranque e inventario | Arranque normal e inventario dinámico. Identificación de la ventana sintética. |
| Ciclo de vida | Minimización y restauración con identidad observacional conservada. Diálogos modales y relaciones de propiedad detectados. Desapareció la fila al cerrar y la siguiente instancia recibió otra identidad. Actualización automática sin F5 en estas pruebas de ciclo de vida. |
| Escritorios, monitores y DPI | Traslado de ventanas entre escritorios con Task View. Movimiento entre monitores con actualización de DPI y desconexión y reconexión del monitor externo. |
| Accesibilidad | Navegación por teclado, uso bilingüe y accesibilidad con Narrador. El relato carece de un desglose por control, idioma o anuncio. |
| Sesión y energía | Bloqueo y desbloqueo, suspensión y reanudación. Queda sin especificar si se necesitó F5 después de suspender. |
| Degradación y exportación | Degradación del proveedor de escritorios, fallback gráfico Win32 y exportación con nombre personalizado. |
| Recuperación | Terminación independiente con Administrador de tareas, recuperación en modo seguro y retorno al funcionamiento normal. El estado del proveedor tras el último reinicio, incluido si volvió a Parcial, queda sin especificar. |

No se comunicaron tiempos por paso, generaciones de las transiciones ni
series de eventos. En el intento de documentar reposo, las herramientas de
captura de Windows introdujeron actividad adicional. El recorrido no acredita
una muestra física controlada de 60 s.

### Task View · tres capturas consecutivas descritas por Renato

| Campo | Inicial | Segundo escritorio | De vuelta al original |
|---|---|---|---|
| Identidad | #350 | #350 | #350 |
| Vigencia y observación | Vigente, Observada | Vigente, Observada | Vigente, Observada |
| Estado y categoría | Normal, Candidata | Normal, Enmascarada | Normal, Candidata |
| Visible | Sí | Sí | Sí |
| Enmascarada | No | Sí | No |
| Foco | Sí | No | No |
| Monitor y DPI | 2 y 96 | 2 y 96 | 2 y 96 |
| Coordenadas | (52,52)–(442,232) | (52,52)–(442,232) | (52,52)–(442,232) |
| Pertenencia y grupo GUID | Desconocidos | Desconocidos | Desconocidos |

La secuencia acredita conservación del ID y detección observacional del
enmascaramiento en ese traslado. La pertenencia, el GUID y la topología
completa de los escritorios quedaron sin resolver. Windows conserva la
autoridad y el ID carece de facultades operativas. La tabla transcribe los
campos suministrados. Las imágenes originales no están en el expediente
local consultado.

### Diagnóstico exportado durante un arranque normal

Transcripción de los valores suministrados por Renato. El archivo exportado
original no está disponible en el checkout consultado.

| Campo | Valor comunicado |
|---|---|
| Compilación y PID | `8181c3ddfd24 Release`, 7368 |
| Renderer | D2D/DirectWrite |
| Inicio hasta interfaz / inventario | 250556 µs / 304573 µs |
| Última proyección | 9891 µs |
| Inventario | Vigente |
| Revisión global / de inventario | 33 / 17 |
| Generación de sesión / identidad / topología / proveedor | 1 / 281 / 2 / 2 |
| Eventos recibidos / agrupados / perdidos / desbordamientos | 83 / 2 / 0 / 0 |
| Lecturas autoritativas / incrementales / resincronizaciones | 17 / 0 / 0 |
| Trabajos cancelados / resultados descartados | 2 / 1 |
| STA de escritorios | En cuarentena (plazo lógico) |
| Solicitud pendiente | 0 |
| Reconciliación / consulta de escritorios | 11574 µs / 30620 µs |
| Error nativo / error de suscripción | 0 / 0 |
| HRESULT | `0x800705b4` |

**Cuarentena espontánea durante ejecución normal.** El inventario vigente
acredita aislamiento funcional en la muestra. Los contadores corresponden
al estado acumulado al exportar. Carecen de una secuencia temporal para
atribuir los 83 eventos o las 17 lecturas completas. La causa y la frecuencia
de la cuarentena siguen indeterminadas. Un bloqueo COM nativo indefinido y
la duración del trabajo que motivó la cuarentena quedan **NOT MEASURED**.

### Revisión de la implementación para auditoría

Fuentes consultadas el 28-12-2026 en `8181c3ddfd2431d3209ffc22b931771688771da9`,
sin diferencias de código respecto a `ea6b814`. Las rutas siguientes fijan
los símbolos que sustentan la lectura.

- `State::workspace_job` fija un plazo lógico de 2 s. `State::quarantine_workspace`
  invalida la solicitud lógica, deshabilita el proveedor y asigna
  `0x800705B4`. El HRESULT de esa proyección lo genera Core, de modo que
  el exportado no identifica un método COM que lo haya devuelto.
  [core/state.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/core/state.cpp)
- `State::workspace_result` solo actualiza `provider_time` al aplicar un
  resultado correlacionado. La cuarentena conserva esa métrica. Así, los
  **30620 µs** describen la última duración registrada por un resultado
  aplicado y no el tiempo del trabajo en cuarentena. La etiqueta de la
  proyección carece de esa distinción. Una solicitud pendiente en cero
  indica ausencia de correlación lógica, sin acreditar que el STA terminó.
  [core/state.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/core/state.cpp) ·
  [ui/session_inspector/projection.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/ui/session_inspector/projection.cpp)
- `App::schedule_workspace` invoca la misma ruta de cuarentena si falla
  `submit` o `SetTimer`. También se alcanza desde el temporizador o al
  procesar una respuesta tardía. El estado exportado no distingue estas
  rutas. Revisar además si una respuesta señalada junto con el temporizador
  puede producir dos publicaciones de cuarentena y dos incrementos de la
  generación. El bucle despacha mensajes antes de procesar el resultado y
  `completion` comprueba de nuevo el plazo. Es una posibilidad identificada
  en la lectura del código, sin reproducción ni atribución a esta muestra.
  [app/main.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/app/main.cpp)
- `Workspaces::stop` marca parada e invalida el trabajo de forma cooperativa.
  `read` verifica cancelación entre llamadas. Una llamada síncrona en curso,
  incluido el paso de liberación de la interfaz, puede seguir ejecutándose.
  `App::close` mantiene el bucle hasta que el trabajador retorna y ofrece
  la ruta por PID tras la espera. Un STA que nunca retorna sigue siendo
  un riesgo para la salida limpia. La terminación independiente se comunicó
  en el recorrido, sin constancia de que hubiera un bloqueo nativo indefinido.
  [platform/windows/workspaces.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/platform/windows/workspaces.cpp) ·
  [app/main.cpp](https://github.com/RenatoA2508/GWinNOME/blob/8181c3ddfd2431d3209ffc22b931771688771da9/app/main.cpp)

[Resultados consolidados](PHASE_04_RESULTS.md) · [Matriz definitiva](PHASE_04_VALIDATION.md#cobertura-consolidada-de-la-revisión-corregida).
