# 06.2-D · Resultados y cobertura

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_02_D_CLOSURE.md). Revisión de implementación compilada `a6e49c1471cfb7f0be5f343fee9b8ebcb3868f80`. G16 ASUS ROG Strix G614PM, Windows 11 x64 26300.10251, usuario estándar, Explorer en la misma sesión, MSVC 19.44.35230, SDK 10.0.26100.0 y C++20. [Mandato](PHASE_06_02_D_OWNER_MANDATE.md) · [Diseño](PHASE_06_02_D_DESIGN.md) · [ADR 0025 Proposed](../adr/0025-declarative-launch-registry.md).

## Cobertura observada en la G16

La muestra contiene 143 entradas del catálogo. La línea de base conserva Edge, Bloc de notas, Calculadora y Paint. `registry-check` mide el mismo catálogo antes y después de las aprobaciones de sesión de Word y Reloj con el backend sustituido.

| Clase | Habilitados de base | Nuevos compatibles validados | Habilitados tras las dos aprobaciones de prueba |
|---|---:|---:|---:|
| Win32 administrada | 1 | 2, Word y Excel | 2 |
| Win32 por usuario | 0 | 0 | 0 |
| Empaquetada | 3 | 3, Reloj, Cámara y Grabadora de sonido | 4 |
| Total | 4/143 (2,80 %) | 5 | 6/143 (4,20 %) |

Quedaron 137 filas sin habilitar durante la prueba, entre ellas Excel, Cámara y Grabadora de sonido a la espera de aprobación. Los cinco candidatos compatibles permiten un máximo observado de 9/143 (6,29 %) si se aprueban expresamente. Las otras 134 filas no tienen elegibilidad corroborada en esta muestra. El registro declarativo clasifica entradas concretas. Los 45 AUMID asociados a familias registradas y la muestra anterior de 32 accesos directos conservan su carácter observacional. [Inventario de 06.2-C](PHASE_06_02_C_RESULTS.md#inventario-y-custodia).

- Word cumple la política de Click-to-Run de máquina, incluye manifiesto `asInvoker`, firma validada y acceso directo sin argumentos. Excel pasó la validación común y queda como candidato. En PowerPoint se comprobaron ruta de instalación, firma y manifiesto `asInvoker`. La comprobación completa no acreditó su perfil en esta sesión y su tarjeta sigue observacional. La condición restante no se localizó.
- VS Code está instalado por usuario. `Code.exe` presenta una firma válida y la entrada JavaScript de su payload está suelta, sin firma Authenticode y bajo titularidad del usuario actual. No se obtuvo evidencia editorial independiente que vincule el payload instalado. VS Code y las instalaciones equivalentes conservan selección observacional.
- Reloj, Cámara y Grabadora de sonido pasan la comprobación común de registro vigente, familia, aplicación y procedencia Store. Reloj pasó el flujo de aprobación y despacho sustituido. Las tres aplicaciones quedan pendientes de un gesto de apertura real tras la aprobación de Renato.
- La falta de perfil aprobado, los argumentos operativos requeridos, las rutas ambiguas, los scripts, documentos, protocolos y otros formatos excluidos conservan la ruta observacional. El expediente no atribuye un motivo individual a cada fila sin perfil.

Los candidatos ya verificados se pueden habilitar con F9 en la tarjeta visible y enfocada. El alta dura la visita a la cuadrícula y se retira con F9, F5 o al salir. Para ampliar la lista de candidatos se revisa y recompila la declaración versionada sin cambios de código en los componentes comunes. [Procedimiento de alta](PHASE_06_02_D_DESIGN.md#alta-proporcional).

## Verificación

| Batería dirigida | Release | Debug |
|---|---:|---:|
| Windows, regresiones de Core, Overview, interacción, catálogo y lanzamiento | 50/50 | 50/50 |
| Lanzamiento | 14/14 | 14/14 |
| Catálogo y búsqueda | 7/7 | 7/7 |

WSL2 Ubuntu con GCC 13.3 y C++20 pasó 7/7. La compilación Release predeterminada se completó y se comprobó la ausencia de las importaciones operativas de lanzamiento revisadas. La comparación conserva las exclusiones históricas de DWM y primer plano, `overview.windows.interaction` Debug y el estado de K09, K14, O12, G12 general, D25 y D26.

La regresión del registro comprueba que Win32 ya está disponible mientras la resolución empaquetada tiene una demora inyectada de 2,2 s. Comprueba F9, retirada, invalidación con F5, rechazo de un mensaje F9 publicado, falta de despacho al aprobar y un único despacho por cada gesto de apertura sustituido. Las demás pruebas cubren permiso, caducidad, replay, descriptores obsoletos, errores, resultados desconocidos y recuperación.

| Medición puntual | Release | Debug |
|---|---:|---:|
| Búsqueda p95, 143 filas | 8,7 µs | 112,8 µs |
| Consulta con despacho lento Win32 / empaquetado | 1 / 2 ms | 1 / 2 ms |
| Escape con despacho lento Win32 / empaquetado | 15 / 30 ms | 30 / 24 ms |
| Salida independiente durante el despacho lento del fixture | 44 ms | 41 ms |
| CPU en el muestreo de reposo de cuadrícula | 0 incrementos en 1.500 ms | 0 incrementos en 1.500 ms |
| Memoria privada / hilos / handles al final de ese muestreo | 105.541.632 B / 37 / 822 | 106.078.208 B / 37 / 821 |

Cada despacho lento utilizó un hilo adicional. Los deltas transitorios de handles fueron 42/34 Win32 y 34/31 empaquetado, Release/Debug. Incluyen los recursos registrados en el proceso durante el muestreo. Se mantienen los límites de cancelación de Shell y COM.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
$build = 'out/phase062d/verified'
ctest --test-dir $build -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays|interaction))$' -V
```

Repetir con `-C Debug`. Los binarios de usuario se encuentran en `out/phase062d/verified/app/Release/gwinnome.exe` y `out/phase062d/verified/app/Debug/gwinnome.exe`.

El banco reforzó la comprobación de la ventana bajo el cursor y del foco de la cuadrícula antes de emitir los gestos nativos de prueba. Se recompiló el banco y se verificaron registro, Win32 y gesto del fixture con esa protección, 3/3 en Release y 3/3 en Debug. Los binarios de aplicación son los mismos de las baterías de 50 casos.

## Piloto real de Word

El 30 de diciembre de 2026 a las 17:48 UTC, después de pasar ambas configuraciones, se ejecutó un piloto automatizado desde la cuadrícula de la variante Release de prueba, con el mismo backend Win32. La comprobación previa detectó cero procesos `WINWORD`, usuario estándar y Explorer en sesión. F9 autorizó Word y el contador seguía en cero. Un gesto de Abrir produjo una solicitud, un retorno satisfactorio y error 0. Se corroboró el proceso nuevo PID 26216 y una ventana del proceso. GWinNOME cerró normalmente en 59 ms con código 0. Se mantuvo el ciclo de vida ordinario de Word.

| Resolución | Validación | Emisión / consumo | Despacho | Retorno de Windows | Observación de ventana |
|---:|---:|---:|---:|---:|---:|
| 100.812 µs | 5.249 µs | 0 / 0 µs registrados | 6.290 µs | 53.599 µs | 283.174 µs |

Los ceros de emisión y consumo están por debajo de la resolución del registro. La evidencia acredita una apertura en frío observada y 5/143 destinos habilitados (3,50 %) en la visita del piloto. El primer plano, la reutilización, el comportamiento de futuras instancias y la apertura real de candidatos adicionales quedan fuera de esta evidencia. Edge y los tres paquetes de base conservan la acreditación de los incrementos anteriores y se verificaron aquí mediante sus regresiones dirigidas. [Guía física](PHASE_06_02_D_MANUAL.md).

## Custodia

Los originales quedan en `out/phase062d`, fuera de Git. Se cotejaron por SHA-256 las 21 entradas del ZIP con los originales locales. El archivo contiene 20 registros, incluidos los fallos intermedios, y el manifiesto. Los ejecutables y la declaración de perfiles se referencian en el manifiesto y se conservan localmente. El registro físico independiente se documenta en el [cierre](PHASE_06_02_D_CLOSURE.md).

| Archivo relativo a `out/phase062d` | SHA-256 |
|---|---|
| `GWinNOME-06.2-D-registros-originales.zip` | `9749fa1c8f91cdd13cf9b81e8d8f94d300344ceb5e21f5243656fb915be90ac3` |
| `06-02-d-SHA256SUMS` | `29392c4190d11b485030644e5e4c7f73b5c201b125f99a195322e2fe00893314` |
| `verified/06-02-d-real-word-Release.log` | `ad6d95f47fc3b71da28dee9b18a774523908d63c99925018cbf8a1d46e7ac884` |
| `verified/app/Release/gwinnome.exe` | `75afabe8583a4ccc2639c7656d3019a490943287813605890fc4865a6354ff34` |
| `verified/app/Debug/gwinnome.exe` | `4f349e651815f7a613eabd94be6cbe49a8a0226bbbc9b258c903e97a37c7ab20` |

[Handoff](GWinNOME-FASE-06-02-D-HANDOFF.md) · [Propuesta de cierre consolidado](PHASE_06_02_CONSOLIDATED_CLOSURE_PROPOSAL.md).
