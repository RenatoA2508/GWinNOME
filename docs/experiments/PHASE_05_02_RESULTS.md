# 05.2 · resultados de implementación y prueba

[Mandato](PHASE_05_OWNER_APPROVAL.md) · [Protocolo](PHASE_05_02_TEST_PROTOCOL.md) · [Matriz](PHASE_05_02_VALIDATION.md)

## Revisión y entornos

Partida `b92536eb30c020c40106a652bebaae58a093d7a0`. Consolidación documental previa `984cca9`. Integración `6fe9af4`, revalidación adicional `65cec25` y revisión de medición `043de1fb416c5682b6e888dbdc6614ed0b51751b`. Windows 11 Pro 26H2 x64, build 26300.10251, sesión de usuario estándar en la ASUS ROG Strix G16 G614PM, Ryzen 9 8940HX con 32 procesadores lógicos. MSVC 19.44.35230.0, Windows SDK 10.0.26100.0, CMake y CTest 3.31.6-msvc6. Compilados el ejecutable principal y los tres objetivos de prueba en Release y Debug. También se construyó el contador histórico de 01A en Release para la guía. En Release se comprobó encabezado PE x64, manifiesto embebido asInvoker, uiAccess=false y PerMonitorV2, e importación de las cuatro APIs DWM de la relación.

| Entorno | Resultado |
|---|---|
| Windows Release | 2/2 DWM, 17,22 s. 24/24 dirigidas, 50,44 s. |
| Windows Debug | 2/2 DWM, 17,33 s. 24/24 dirigidas, 50,25 s. |
| Ubuntu 24.04.4 bajo WSL2, GCC 13.3.0 | 16/16 casos portables por invocación directa, 11 Core y 5 Overview. Código portable idéntico entre `6fe9af4` y la revisión final del banco. |
| Fedora 45 nativo | NOT MEASURED en 05.2. El 15/15 comunicado por Renato corresponde a 05.1. |
| Recorrido humano G16 | Pendiente en 05.2. Las dos configuraciones Windows de esta tabla fueron automatizadas en la G16. |

La partición de 24 dirigidas contiene 16 casos Core y ocho Overview. La partición DWM usa `overview.windows.preview-lifecycle` y `overview.windows.preview-resources`. Los casos Windows ejercitaron el ejecutable con llamadas DWM reales. Para controlar el coste del STA se usó indisponibilidad simulada de COM en las series de recursos. La conmutación y el fallback del Inspector conservan sus propias regresiones.

La ejecución preliminar detectó que el mensaje sintético WM_DPICHANGED con datos no válidos fue rechazado por Windows. El oráculo automatizado de topología usa WM_DISPLAYCHANGE. DPI físico sigue pendiente. En `65cec25` las baterías completas anteriores tuvieron 25/26 en cada configuración. El oráculo de primer plano falló en recursos Release y ciclo de vida Debug. Se conservan los resultados preliminares y los controles separados. El banco final mantiene un proceso por perfil entre densidades en O12 y conserva el requisito de primer plano.

## DWM real y retirada

La prueba dirigida solo habilitó el transporte de las ventanas Win32 fixture del banco. Verificó selección local por zona cliente, acceso y salida UIA, mantenimiento de relación durante resize, retiro por afinidad protegida y placeholder anónimo tras reconciliar, minimizar/restaurar, destruir/recrear, bloqueo y suspensión simulados, cambio de topología, minimización del destino, Escape y modo seguro. Se ejercitaron un fallo de registro inyectado y el fallback Win32 forzado. El perfil normal de ciclo de vida registró 9 y retiró 9 por S_OK en cada configuración.

El perfil de recursos alcanzó 20 relaciones, cambió a una página con 7 y terminó en **0 activas, 0 inciertas**. Cada registro se equilibró con una retirada confirmada en las muestras. El fallo persistente de retirada conserva una salida conservadora revisada en código. Su comportamiento bajo un fallo nativo persistente queda NOT MEASURED.

El resultado gráfico se limita a aceptación nativa de DWM, rectángulo contenido, actualización nativa y ausencia de solapamiento geométrico con el pie. La imagen, el orden de capas efectivo y el aspecto óptico quedan pendientes. Se mantiene el opt-in. Los casos automatizados con manejo de energía son mensajes simulados. Modern Standby real, otras GPU y aplicaciones de uso diario necesitan su propio recorrido.

## Relación y tiempos internos

Cada fila usa una apertura con el número de fixtures indicado. En 20 la muestra incluye la paginación posterior a 27 fuentes. Los números de llamadas de cada fila son deltas dentro de la apertura. Registro, update y retirada son tiempos acumulados de las operaciones instrumentadas en microsegundos. Primer enlace mide desde la preparación del proveedor en esa apertura hasta el primer update exitoso. Ninguna cifra representa primera imagen visible.

| Configuración | Fuentes iniciales | Primer enlace (µs) | Registro (µs) | Update (µs) | Retirada (µs) | Registros / updates / retiradas |
|---|---:|---:|---:|---:|---:|---|
| Release | 1 | 1132 | 120 | 16 | 281 | 1/1/1 |
| Release | 5 | 2170 | 202 | 89 | 564 | 5/5/5 |
| Release | 10 | 4127 | 537 | 177 | 962 | 10/10/10 |
| Release | 20 | 6453 | 1565 | 533 | 4293 | 27/27/27 |
| Debug | 1 | 1075 | 128 | 19 | 406 | 1/1/1 |
| Debug | 5 | 1968 | 265 | 90 | 594 | 5/5/5 |
| Debug | 10 | 3424 | 534 | 176 | 1364 | 10/10/10 |
| Debug | 20 | 7797 | 1416 | 535 | 2308 | 27/27/27 |

## Recursos comparados

Muestras de 423–442 ms. Los dos perfiles mantienen el renderer Direct2D/DirectWrite del Inspector, COM no disponible y la misma proyección para fixtures. Cada proceso conserva aperturas previas al pasar a densidades mayores. Las columnas de cierre para DWM con 20 incluyen el paso posterior por 27 fuentes. Los valores son MB decimales de bytes privados, una muestra por celda.

| Configuración | Fuentes | Placeholder cerrado / abierto / tras cierre | DWM cerrado / abierto / tras cierre |
|---|---:|---|---|
| Release | 1 | 57,57 / 79,88 / 78,04 | 57,04 / 79,76 / 77,04 |
| Release | 5 | 79,31 / 80,86 / 78,25 | 77,87 / 80,81 / 78,07 |
| Release | 10 | 79,59 / 81,42 / 78,68 | 78,75 / 81,28 / 78,71 |
| Release | 20 | 79,25 / 81,70 / 78,97 | 79,60 / 82,02 / 78,30 |
| Debug | 1 | 57,69 / 80,00 / 78,34 | 56,77 / 79,39 / 77,78 |
| Debug | 5 | 78,83 / 80,97 / 78,83 | 78,34 / 80,37 / 77,16 |
| Debug | 10 | 79,55 / 81,65 / 79,15 | 78,06 / 80,85 / 78,85 |
| Debug | 20 | 80,02 / 81,42 / 78,95 | 79,48 / 81,22 / 79,21 |

En ambas configuraciones y a 20 fuentes, el perfil placeholder midió handles 372/437/372, USER 39/65/39 y GDI 17/18/17 antes, durante y después. El perfil DWM midió handles 373/438/373, USER 39/66/39 y GDI 17/18/17. La muestra inicial fría de DWM registró 372 handles y las muestras posteriores al cierre registraron 373. El delta queda sin atribución. La CPU del proceso registró 31,25 ms con un enlace en Release y 15,625 ms después del primer cierre de placeholders en Release. Las demás ventanas registraron delta cero según el contador. Estas cifras exponen el ruido y la granularidad de las muestras, sin dictamen de reposo. La regresión histórica de métricas 05.1 añade el perfil Win32 forzado. El ciclo de vida nuevo comprobó cero registros con ese fallback.

Las diferencias entre perfiles cambian de signo. La serie no demuestra una fuga ni determina memoria retenida de DWM. O12 permanece REVIEW. GPU, memoria gráfica, wakeups, latencia óptica y estabilidad prolongada siguen NOT MEASURED. D25, D26 y K14 conservan su estado.

## Custodia

Los logs de CTest quedan localmente en `out/overview052/phase052-review-previews-*.log` y `phase052-review-regressions-*.log`. Las cifras anteriores son extractos sin contenido de ventanas. SHA-256 de los binarios ensayados.

- Release `93908817c8c7fa973bac806ac39421f0cdf5bdd2843b1874c178ec622cf44c44`
- Debug `2396092c3089e6a8c4c180efafdb1504bb4075fce40a6accd256f7467018c6a6`

[Guía G16 y Fedora](PHASE_05_02_MANUAL.md) · [Handoff](GWinNOME-FASE-05-02-HANDOFF.md)

## Evidencia consolidada del cierre

Revisión oficial auditada `41a9e6b0eca590b7be12eac2bb520d2f0565a6af`. La tabla inicial conserva los resultados y pendientes tal como se registraron durante la implementación. Esta consolidación incorpora las evidencias posteriores según su procedencia.

| Procedencia y entorno | Resultado |
|---|---|
| Banco Windows 11 x64, build 26300.10251, G16, Release | 26/26 CTest en dos particiones. |
| Banco Windows Debug en el mismo equipo | 26/26 CTest en dos particiones. |
| Ubuntu WSL2, GCC 13.3 | 16/16 portables. |
| Auditoría independiente de ChatGPT, Debian, GCC 14.2.0, revisión oficial | 16/16 portables. |
| Fedora 45 nativo, GNU 16.2.1, revisión oficial, comunicado por Renato | 16/16 CTest, 0 fallos, 0,05 s en total. |
| Recorrido físico Windows comunicado por Renato | «en el recorrido fisico de windows todo ocurrió según lo esperado». Informe global. |

La declaración física no individualiza configuraciones de pantallas, casos, valores, mediciones ni capturas. Persisten los pendientes físicos específicos de la matriz. [Cierre formal](PHASE_05_02_CLOSURE.md).
