# 08.2-A · Validación dirigida

## Topología

| Caso | Oráculo y evidencia admisible |
|---|---|
| A01 | C01 compara el número de elementos de un snapshot calificado con las miniaturas de escritorio de Task View. |
| A02 | C01/C03 exigen IDs únicos y no nulos. La prueba portable y el hijo de fixture cubren rechazo, con comprobación nativa pendiente. |
| A03 | C02 exige que el ID actual pertenezca a la misma colección. La prueba portable cubre pertenencia incoherente. |
| A04 | C03 contrasta el orden de índice con el orden que Windows muestra en Task View. |
| A05 | C03 preserva la identidad entre lecturas compatibles durante la misma época de Explorer. |
| A06 | C05 compara snapshots antes y después de un cambio voluntario de escritorio y verifica el nuevo activo. |
| A07 | C05 contrasta orden antes y después de reordenar manualmente, si Windows ofrece esa acción. |
| A08 | C06 identifica una alta manual de un escritorio de prueba y conserva la ocupación desconocida. |
| A09 | C06 identifica la baja manual del mismo escritorio mediante comparación de snapshots válidos. |
| A10 | Política de build exacta y dos revisiones. Rechazo de cardinalidad, duplicado, activo ausente, caducidad y sello discordante. Confirmar el bloqueo real en G16 antes de cualquier lectura privada. |
| A11 | Job Object termina el hijo de fixture al exceder el plazo y verifica su salida. Un bloqueo real de COM privado y una interrupción física de Shell o de energía necesitan su propia evidencia. |
| A12 | El build ordinario conserva arranque y pertenencia observacional. El caso dirigido `overview.windows.workspaces` contrasta proveedor público real y el filtro de Activities con un fixture propio. |

Los oráculos A01–A09 de Windows se reservan al [recorrido autorizado](PHASE_08_02_A_MANUAL.md), detrás de la [revisión de contratos](PHASE_08_02_A_CONTRACTS.md). Con el registro vacío, el resultado esperado de la ruta real es rechazo y salida acotada. La prueba portable valida correlación, cardinalidad, identidad y exactitud de build. Los hijos sintéticos validan transporte, aislamiento, rechazo y reapertura de la ruta ordinaria. Estos resultados no acreditan una topología de Windows.

## Dash

Se conserva F01–F12 como [evidencia histórica](PHASE_08_02_DASH_RESULTS.md). El caso nuevo usa CTest, mensajes dirigidos a controles propios y UI Automation para localizar e invocar la opción. Si Windows no concede primer plano a Activities, el caso registra SKIP. El recorrido físico valida clic simple y posición, Escape, clic fuera, doble clic con autoridad previa, arrastre, multimonitor, ES/EN, transparencia y centrado bajo la configuración física. Las pruebas históricas que dependen de inyección de entrada se conservan como referencia; quedan fuera de esta ejecución.

Los casos de catálogo indisponible, organización bloqueada y Dash vacío conservan el acceso a Aplicaciones y complementan el caso de menú. El proveedor público se comprueba en la misma revisión que los ejecutables entregados. [Resultados](PHASE_08_02_A_RESULTS.md)

### Continuación D298

El banco de menú prueba selección izquierda, ausencia de apertura diferida, clic contextual con coordenadas sobre otro icono, rechazo de un punto sin icono, cancelación, retirada del destinatario y acceso por teclado. Los estímulos se dirigen a HWND propios. El lanzamiento permanece bloqueado en el build ordinario. El arrastre físico y el lanzamiento acreditado se comprueban en el recorrido de G16, reutilizando las regresiones de la edición y el lanzamiento de 08.2. Esta continuación conserva la evidencia del supervisor, su timeout y la negativa de admisión. [Recorrido](PHASE_08_02_A_MANUAL.md) · [Resultados](PHASE_08_02_A_RESULTS.md)

### Continuación D299

El banco nuevo comprueba build y versiones exactas, HRESULT adversos, resultado satisfactorio con salida nula y bloqueo de la adquisición sin admisión. En G16 el ensayo verifica registro y huellas de archivos, inicialización y apartamento, activación, SID e IID, identidad canónica, metadatos locales del proxy, liberación y continuidad observada de Explorer y DWM. La atribución efectiva del servidor requiere una prueba adicional que relacione la solicitud con su instancia. La continuidad de Task View requiere observación humana. Se reutiliza el timeout del supervisor y la prueba anterior de proveedor público. A01–A09 siguen bajo D295. [Protocolo D299](PHASE_08_02_A_D299.md)

### Continuación D300–D301

El nuevo caso de política contrasta dos muestras y sus estados de salida. El control dirigido de adquisición protege la ruta compartida. Los casos de caducidad, contradicción y timeout cubren la lógica del supervisor tocada por D301. Se conserva el contraste del proveedor público real en la prueba de Activities. El intento real en la cuenta habitual exige rechazo con código 7 y ausencia de topología. La prueba física se hace una sola vez en GWinLab, con cambios manuales de Task View. [Dictamen y resultados](PHASE_08_02_A_D300_D301.md) · [Recorrido](PHASE_08_02_A_MANUAL.md#topología--piloto-d301)
