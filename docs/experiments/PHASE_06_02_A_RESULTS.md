# 06.2-A · Controlled Launch Foundation · resultados

**Estado** Implementada y verificada en su alcance experimental. Pendiente de auditoría independiente de ChatGPT y aprobación de Renato. [Mandato D182–D188](PHASE_06_02_A_OWNER_MANDATE.md) · [Diseño](PHASE_06_02_A_DESIGN.md) · [ADR 0022 Proposed](../adr/0022-controlled-fixture-launch.md).

## Revisión y entorno

Código compilado `d396a292858d3822da70f980808f6d1de4f3590b`, C++20, MSVC 19.44.35230, SDK 10.0.26100.0, Visual Studio 2022 x64. G16 ASUS ROG Strix G614PM, Windows 11 26300.10251, sesión local interactiva con token medio sin elevación, Explorer en la misma sesión. El build experimental incluye vinculación de dispositivo local y `GWIN_CONTROLLED_LAUNCH=ON`. El opt-in de la aplicación ordinaria es `--experimental-controlled-launch`. El build predeterminado con la opción OFF también se comprobó.

| Configuración y ruta relativa a `out/phase062a/app` | Identidad de archivo local / directorio | SHA-256 |
|---|---|---|
| `Release/controlled-launch/gwin-launch-fixture.exe` | `00000000000000000002000000063274` / `0000000000000000000200000006325f` | `22edf11052df3cbb5b166af0b5de87097f62bf8657582524fd1031a38e9af886` |
| `Debug/controlled-launch/gwin-launch-fixture.exe` | `00000000000000000002000000063416` / `00000000000000000002000000063404` | `88d6e8277bb81d06cbb94500767d884cf139c75d2acca3fe2975c0b9aac9dd74` |
| `Release/gwinnome.exe` | Aplicación experimental, gesto ordinario | `081bbb8bbf7c88ecd0b84d8e6944d11544cf019fb541b989c6e34cd3e1a63785` |
| `Debug/gwinnome.exe` | Aplicación experimental, gesto ordinario | `a4b311f7e6aa378078158b8f59a7d9fc5ba2d9e98a543be3a5226b0fce5d168e` |
| `Release/gwinnome-activation-check.exe` | Variante del banco, piloto automatizado | `13c44f70dacf950f3e5e063862d026978be363dc7f580e4eedc1ee98f8a3dad5` |
| `Debug/gwinnome-activation-check.exe` | Variante del banco, pruebas dirigidas | `ef22b6cc3ce7cf3bb92106b27aa577cdd8ecc28177e873ec7408df473aa11a90` |

Se extrajeron los dos manifiestos con `mt.exe` y se comprobó `asInvoker` con `uiAccess=false`. El directorio del archivo es el directorio de trabajo fijo en cada configuración. La verificación comparó cada SHA-256 calculado contra el pin generado, leyó los identificadores locales con `fsutil` y comprobó la importación de `ShellExecuteExW` en la compilación experimental y su ausencia en la predeterminada. El trabajador verifica también el volumen al correlacionar identidades. Las dependencias directas del fixture inspeccionado fueron USER32 y KERNEL32.

## Validación dirigida

| Batería | Release | Debug |
|---|---:|---:|
| CTest Windows focalizado, incluidos los casos portables | 43/43 | 42/43 |
| Casos portables del banco Windows | 29/29 | 29/29 |
| Casos de lanzamiento, 2 portables y 4 con backend sustituido en UI nativa | 6/6 | 6/6 |
| Regresiones de catálogo, incluida la búsqueda acreditada | 7/7 | 7/7 |

WSL2 Ubuntu 24.04 con GCC 13.3.0 y C++20, **6/6** de catálogo y lanzamiento compiladas con `g++` directamente. CMake está ausente en esa distribución. Windows cubrió Core, Overview, catálogo, ranking y recuperación. Se conservaron los registros iniciales de diagnóstico de foco y cola bajo `out/phase062a`. Las verificaciones finales incluyen botón y semántica nativa, clic y teclas sobre el botón, selección sin ejecución, mensajes simulados sin autoridad, filtros y cambios de generación, bloqueo y modo seguro, sustitución del backend, resultado desconocido y retirada de la interfaz. Las comprobaciones de archivo probaron cambio de bytes sobre la misma identidad, desaparición y reemplazo por otra identidad, y restauraron el fixture original.

La compilación predeterminada Release en `out/phase062a-default` pasó **2/2** casos de UI y recuperación de catálogo. El botón aparece deshabilitado.

Debug mantiene `overview.windows.interaction` en REVIEW. Volvió a fallar con `intent pending at assessment 4`. En esta ejecución el diagnóstico incluía contexto revocado e incertidumbre de pertenencia de escritorio. El [cierre 06.1-B](PHASE_06_01_B_CLOSURE.md) conserva su fallo de inventario o continuidad y el control con 06.1. La causa raíz permanece abierta. El defecto histórico pertenece al recorrido observacional de activación, fuera de la ruta de lanzamiento aprobada. La verificación dirigida de lanzamiento, recuperación y catálogo pasó en ambas configuraciones antes del ensayo real. El REVIEW histórico de DWM y primer plano se conserva, y la campaña de DWM y Modern Standby quedó fuera de esta ejecución.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase062a -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays))$' -V
```

Repite con `-C Debug` para la otra compilación. CTest conserva su fallo Debug en el total global.

## Ensayo automatizado real · Release

El banco admitió un clic explícito generado mediante `SendInput` en la variante de prueba. El mismo adaptador operativo de 06.2-A emitió **1 despacho**, obtuvo **1 retorno satisfactorio** y observó la ventana del fixture. El banco corroboró por separado clase, propiedad, PID, imagen y token sin elevación, verificó la continuidad de Explorer y de una ventana de control ajena al launcher y cerró normalmente el fixture y el Inspector. El alcance del oráculo de terceros se limita a esos controles. Este ensayo no acredita el primer plano. El [recorrido físico](PHASE_06_02_A_MANUAL.md) queda pendiente de Renato.

| Medición de la única ejecución real | Valor |
|---|---:|
| Validación del archivo en el trabajador | 726 µs |
| Emisión / consumo del permiso | Ambos por debajo de 1 µs con resolución de registro de 1 µs |
| Inicio del trabajo hasta el despacho | 3.172 µs |
| Despacho hasta retorno de la API | 789.836 µs |
| Despacho hasta señal observada | 799.825 µs |
| Cierre ordinario del Inspector | 61 ms |

La señal se midió al observar una ventana visible, sin inferir tiempo de fotograma ni foco. El backend sustituto de 3.700 ms dejó activa la cuadrícula. Los sondeos Release / Debug midieron 2 / 2 ms para aplicar consulta, 30 / 30 ms para Escape, 67 / 65 ms para el cierre ordinario y 36 / 41 ms para la terminación independiente del Inspector iniciado por el banco. Durante la llamada lenta el proceso mostró +1 hilo y +19 handles en ambas configuraciones, con +40.960 / +45.056 bytes privados. Son dos muestras puntuales del proceso completo.

## Evidencias originales

`out/phase062a/GWinNOME-06.2-A-registros-originales.zip` conserva registros y manifiestos fuera de Git. Sus 14 entradas fueron cotejadas con sus originales por SHA-256. `06-02-a-SHA256SUMS` enumera los hashes de todos los registros incluidos.

| Archivo | SHA-256 |
|---|---|
| GWinNOME-06.2-A-registros-originales.zip | `65fca62ce1754f12c8b633045ebbf9c8389173eca7e9d6fab692d191243c84a5` |
| build-Release.log | `97f9be4a97f6f6ac26c2d8f9b810f4fd657bd186cd8e4482c9a6a005ac395c56` |
| build-Debug.log | `b034b1d622cba079f3c28443e246acc5bb822216e22584ea3f8cb4c60ad242be` |
| 06-02-a-build-verification.log | `9992b2cfa0312307335878d6e9ff48604dada54c7218e4d2919c843adf1f2f0c` |
| 06-02-a-Release.log | `2a7a2a00eb8944e66fd4c4c59bc8913b7fa20266d4e771187e2d4d98538b294b` |
| 06-02-a-Debug.log | `3cea63b35d283c3462f17b1f2700506689ed1a181637a3eff50819fe362cc39d` |
| 06-02-a-default-Release.log | `7df03f3007c3192af486f43a2a12ec1851c5c37629f102579a6d68d735ddd570` |
| portable-WSL.log | `94e8b7548395e8bbd9b462a2b3f4c82dfc1d9070c6371713a3fc1e0756536c90` |
| 06-02-a-real-pilot-Release.log | `4d808d3ebac01ea7cb7bb2640185b987c8d1a96893056d2996a7986b8698c99e` |

## Pendientes

Recorrido físico de 06.2-A, auditoría independiente, aprobación del propietario y dictamen sobre ADR 0022. Persisten los límites de Shell/COM, accesibilidad física, DPI, actualización ante cambios de instalación y atribución de recursos. D25 y D26 siguen abiertas, K09, K14, O12 y G12 general conservan REVIEW. D44 y D168 mantienen sus ámbitos. La siguiente puerta operativa es el mandato separado de [06.2-B](PHASE_06_02_B_PROPOSAL.md).
