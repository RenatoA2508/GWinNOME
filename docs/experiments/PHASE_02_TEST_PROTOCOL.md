# 02 · Protocolo previo de renderizado y composición

Entorno principal G16, usuario estándar, Windows interactivo nativo. Capturar manifiesto y base antes de comparar. Conservar revisión, estado, SHA-256 de binarios/instrumentos y de cada traza, configuración, UTC y hora local, pérdidas de eventos y toda ejecución adversa. Identificar instrumento, alcance y puntos de medición. Las confirmaciones humanas se guardan aparte.

| Caso | Ejecución y criterio |
|---|---|
| G01 | Windows Release y Debug, C++20 MSVC x64, CTest del árbol. Política pura y Fedora 44 nativo si disponible. DPI 96/120/144/192, origen negativo, proporción, reversión, generations y recursos. |
| G02 | A/B/C/D sobre el mismo equipo, detección de capacidad, inicialización parcial, fallo inyectado y cierre. Confirmar fallback y salida independiente. |
| G03 | Fondos claro/oscuro, alfa 0/parcial/1, capas, clip, bordes redondeados, máscara, texto, opacidad individual/grupo. Pixel propio fuera de bordes antialias: ±2 niveles por canal respecto a source-over BGRA8 premultiplicado. Evaluación visual separada del escritorio y del DWM. |
| G04 | Español e inglés, Unicode, alineación, elipsis, contraste y lectura sobre transparencia. Tab/Mayús+Tab, listas y botones, Escape y salida visible, Narrador donde disponible. |
| G05 | C con 1/5/10/20 fixtures. Probar orden/etiqueta/recorte, opacidad, movimiento, aspecto y resize, alta ya minimizada, minimizar/restaurar y liberar al ocultar. Estimar primera imagen reconocible en frío y caliente con evidencia visual; informar distribución. |
| G06 | D con 1 y 2 fixtures, elección propia explícita, solicitud no elegible y protegida rechazada, resize, cierre, cancelación/sesión y entregas antiguas. Dos buffers por pool, contabilizar bytes nominales por tamaño y reconciliar objetos vivos al ocultar. |
| G07 | A y B, después C/D donde aplique. Opacidad, escala, traslación simultánea, inversión a mitad de recorrido, resize, cancelación, finalización y movimiento reducido. Medir cadencia si se observan frames. |
| G08 | Trasladar escena propia entre pantallas, escala 100/125/150/200 donde disponible, origen negativo, topología y desconexión manual. Distinguir cálculo portable de configuración física. |
| G09 | QPC de comando, modelo listo, Commit/Present y primera recepción WGC por separado. Eventos ETW/PresentMon con atribución y pérdidas, primera respuesta visible e imagen reconocible solo con metodología válida, p50/p95/p99, refrescos perdidos y dispersión. Input-to-photon solo con instrumento óptico. |
| G10 | Base Windows equivalente, A/B con 1/5/10/20 elementos, C con 1/5/10/20 fuentes y D con 1/2, sin producto cartesiano. Separar laboratorio, fixtures, observador y DWM. CPU normalizada, core-ms/s, WS, WS privado, private bytes, hilos, USER/GDI, handles, motores GPU y DXGI local/no local. |
| G11 | Inyectar fallos internos de inicialización, superficie, asignación, Present, recreación D2D, removed y reset. Cubrir cierre durante inicialización, fallo de reconstrucción, resize/cierre WGC y entrega obsoleta. Una reconstrucción por incidente y fallback opaco accesible. Sin inducir TDR real. |
| G12 | Ocultar y salir, bloquear y provocar caída controlada del hijo identificado, verificar desaparición y recuperación. Bloqueo, desconexión, suspensión y cambio topológico observables. Examinar escritorio y recursos. D44 sigue pendiente. |

## Matriz y presupuestos

Tres repeticiones en cada escenario base (Windows sin lab, A y B inactivos/visibles estáticos, C con 5 DWM y D con 2 WGC). Alternar el orden y conservar fuente, geometría y pantalla. En base y escenarios estáticos principales estabilizar 120 s y observar 300 s. Registrar tamaños y carga real para los otros niveles. Usar 30 ciclos de mostrar, animar y ocultar por variante, 100 adicionales en los finalistas y 30 min de estabilidad. Evaluar 60 Hz primero; 120/144/165/180 Hz son caracterización física condicionada. Registrar actividad de fixtures e instrumentos. Medir el coste de los fixtures sin proveedor donde sea aplicable. Expresar incrementos frente a base y medidas absolutas. Registrar dispersión antes de extender casos.

Mediana de intervalos observados próxima a 16,67 ms a 60 Hz, al menos 95 % dentro de 1,5 periodos, p95 primera respuesta visible <100 ms si se acredita. Primera imagen en frío/caliente sin umbral universal. Reposo <0,5 % CPU del equipo, WS privado <100 MB en reposo y <200 MB activo (MB decimales). Memoria nominal de buffers en MiB con bytes originales. Sin actividad GPU periódica significativa atribuible en reposo, sin Present periódico estático propio, sin captura ni miniatura oculta. Contar DWM por separado y tomar presupuestos DXGI local/no local en el propio proceso. Una llamada instrumentada no representa un frame observado.

## Dictamen

PASS exige condiciones comprobadas y evidencia original. PASS WITH LIMITATIONS exige describir la parte acreditada y someter los límites relevantes al propietario. FAIL conserva toda ejecución adversa. REVIEW corresponde a cobertura o atribución inconclusa. NOT MEASURED y NOT APPLICABLE identifican campos ausentes y motivo. Denegación insuficiente, contenido indebidamente retenido, captura activa al ocultar, efectos en ventanas ajenas, pérdida de escritorio o de recuperación independiente y dependencia de elevación son bloqueos críticos. D22 y D44 son barreras independientes. [Resultados](PHASE_02_RESULTS.md)
