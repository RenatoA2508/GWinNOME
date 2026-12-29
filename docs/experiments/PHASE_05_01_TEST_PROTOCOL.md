# 05.1 · protocolo previo O01–O12

Registrar revisión, configuración, compilador, SDK, OS, sesión, controles ejercitados y resultados por entorno. Usar la G16 sin elevación y las ventanas controladas de tests/windows/inspector_tests.cpp. Los mensajes de prueba se dirigen exclusivamente a superficies y fixtures de la prueba. Cada espera debe tener un plazo. No guardar títulos ni contenido de aplicaciones.

| Caso | Subcaso y oráculo de 05.1 |
|---|---|
| O01 | Abrir desde botón y --overview en gwinnome.exe. Una propietaria y un diálogo de prueba deben tener tarjetas reconocibles; minimizar y retirar mediante sus controles de fixture, observar el nuevo estado y conservar el Inspector. Ejecutar regresiones de arranque, refresco, idiomas, diagnóstico y recuperación. Exportación manual a archivo nuevo y local. |
| O02 | Tokens completos e incompletos, desaparición, pérdida de elegibilidad, revisión compatible, cambios de época, topología y generación, recuperación y publicaciones fuera de orden. Selección solo con coincidencia completa y datos vigentes. |
| O03 | 0, 1, 3, 5, 7, 10, 20, 41 y límite de inventario. Límites y ausencia de solapamiento, proporciones heterogéneas, rectángulos inválidos, extremos, área pequeña, origen negativo, formatos ancho/alto y repetición idéntica. Páginas sin omisiones. |
| O04 | Transiciones Closed, Opening, Visible, Revoking y Closing. Escape, cierre convencional y botón visible. Inyectar barrera de sesión y señal de pantalla/topología en la ventana propia, retirar controles y exigir reapertura explícita. El ensayo físico de energía se registra por separado. |
| O05 | Placeholders legibles con renderer normal y fallback forzado. Miniaturas dinámicas y sus relaciones corresponden a 05.2. |
| O06 | Una superficie en el monitor de entrada, geometría portable con origen negativo, invalidación por topología. G16 comprueba DPI y desconexión si hay segundo monitor. Coordinación simultánea queda para 05.3. |
| O07 | Flechas por geometría y empate estable. Clic, Enter local, Tab, Shift+Tab, Escape, botón de salida y F5. Probar con controles propios y comprobar la continuidad del fixture. |
| O08 | UIA comprueba nombres y foco posible en acceso, tarjetas y salida. Selección con indicación textual y foco visible. Narrador, contraste y ajuste físico se califican únicamente tras observación humana. |
| O09 | Replay de pertenencias actual, otra, restringida, inconsistente, desconocida y obsoleta. Proveedor parcial o en cuarentena. Prueba Windows con fallo lento, comprobar cierre normal del host en menos de 1 s mientras el STA artificial sigue pendiente. |
| O10 | core.authority y revisión de los puntos de entrada del diff. Los fixtures conservan existencia, geometría, estado y controles nativos salvo cambios explícitos de la propia prueba. |
| O11 | Safe mode, fallback, barreras simuladas y regresión de recuperación por PID para la instancia hija. Explorer y fixture siguen vivos. G16 verifica Task View, bloqueo y retorno manual. D44 y G12 conservan su alcance. |
| O12 | Release y Debug según disponibilidad. Comparar reposo con host cerrado y abierto en dos densidades controladas, ventanas de 1 s, y 12 aperturas/cierres. Medir CPU de proceso, memoria privada, handles, USER/GDI, primer dibujo propio, creación, proyección, layout y primer estado navegable interno. Describir el ruido y registrar recursos propios si pueden atribuirse. Input-to-photon, GPU y wakeups físicos quedan NOT MEASURED sin trazas específicas. |

Ejecutar CTest dirigido a core y overview en Windows Release y Debug. Repetir portables con GCC si el entorno lo permite y distinguir WSL de Fedora nativo. Para el recorrido humano, usar la guía G16. Las pruebas lógicas, los mensajes de fixture y la observación humana tienen oráculos separados. Marcar REVIEW los subcasos con cobertura incompleta y NOT APPLICABLE las capacidades fuera de 05.1.

## Control de atribución O12 · previo a la repetición

La primera serie deja memoria privada elevada tras el cierre. Repetir O12 en dos procesos hijos consecutivos, mismo ejecutable, proveedor simulado no disponible y mismo protocolo de 1 y 5 fixtures y 12 ciclos. Un proceso usa el renderer normal y el otro fuerza Win32 en Inspector y Overview mediante el argumento ya existente. Añadir una muestra a los tres segundos del último host cerrado. Medir el delta desde el tramo cerrado de cada proceso. Un delta menor con Win32 asocia parte del coste a la ruta gráfica acelerada del proceso completo. Este control no aísla la memoria del renderer del Inspector ni determina la causa del coste retenido.
