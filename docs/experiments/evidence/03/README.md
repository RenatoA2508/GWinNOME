# Custodia · Workspace Explorer

Base oficial verificada el 28 de diciembre de 2026 por `git ls-remote origin refs/heads/main`, `git rev-parse HEAD origin/main` y comprobación del commit que añadió el cierre de 02. Los tres resultados fueron `c47522187293a444b04ced670b825dbb42bf446f`. Rama `main`, índice y árbol inicial limpios. Código e instrucciones de ejecución verificados en `949944ec64c200ddce08fffa378905965c9b8ffc`.

## Manifiesto del entorno

| Dato | Valor medido |
|---|---|
| Equipo | ASUS ROG Strix G16 G614PM, x64, 32 procesadores lógicos |
| Windows | Professional 26H2, build 26300, UBR 10251 |
| Sesión | Interactiva, usuario estándar, Explorer activo en sesión 1 |
| Monitor principal | `DISPLAY6`, origen (0, 0), 1920 × 1080, DPI informado 96 |
| Monitor secundario | `DISPLAY1`, origen (-1920, 0), 1920 × 1200, DPI informado 120 |
| Modos reportados por controladores | NVIDIA GeForce RTX 5060 Laptop GPU 1920 × 1080 a 179 Hz. AMD Radeon 610M 1920 × 1200 a 165 Hz. Lectura CIM del modo, no medición de presentación. |
| MSVC/MSBuild/SDK | 19.44.35230 x64, 17.14.60, SDK 10.0.26100.0 |
| CMake/CTest | 3.31.6-msvc6, generador Visual Studio 17 2022 x64, Release y Debug |
| Ejecución portátil | GCC 13.3.0 en Ubuntu 24.04.4 bajo WSL, tres casos directos. Fedora 45 nativo pendiente. |

## Huellas y resultados

| Artefacto local | SHA-256 |
|---|---|
| `Release/gwin-workspace-explorer.exe` | `8af85378322d171c0b84fe6fde06539e44932ec5ac31009537ec6e6e337603a6` |
| `Debug/gwin-workspace-explorer.exe` | `ea636b408654cf4b36cc4270a63c831fa7df3ca543fa0b032e41513c662001f7` |
| `out/phase03-final/ctest-release.txt` | `fee759e44cff5a622b46baf0a113b6f2d8b293cdfd48f55d73a7da28b9781329` |
| `out/phase03-final/ctest-debug.txt` | `2c2fa58982d2bf10a160626bc12b46fe396eddd5c2b10be9a58836237fb9fd3b` |
| `out/phase03-final/ui-smoke.txt` | `b59fe76154787a78ff66dbc59da8d997afd37b49d5cc632c91712fab5e824c6c` |
| `out/phase03-final/idle-report.txt` | `b68fcfe43da3a29d4d96018cf78ba482a5faebf7719d68eabf171a7688446ae0` |
| `out/phase03-final/idle-measurement.json` | `e977337b2f143de9416b10011adccf964d606da4c8b59c96996a8a82722dc851` |

Las rutas de los binarios son relativas a `out/windows-x64-release/experiments/03/`. Se mantienen localmente los logs de build, CTest completos, dos trazas agregadas del smoke y medición de reposo. [Matriz W01–W08 y capacidades](../../PHASE_03_VALIDATION.md). No se creó un paquete ni se versionaron binarios.

Incidentes de iteración resueltos antes del registro final: firma del render target DC en MSVC, sincronización de disponibilidad del fixture hijo y dependencia de Invoke en el cliente UIA administrado. W02 conserva como resultado la lectura satisfactoria con GUID nulo. C04 histórico y el FAIL original de G12 se preservan. La aceptación del propietario está pendiente.

## Recorrido físico del propietario

Traza local `out/03-owner-20261228-165033.txt`, SHA-256 `dbeb0a351cafd01fb1255e0edd90f61db861aa9fbbd6523b9c662fa3cedfe773`. El binario Release coincidió con la huella anterior antes del recorrido.

La primera instancia instrumentada registró 88 publicaciones, todas con dos fixtures y estado degradado. Hubo 43 publicaciones con alguna ventana en otro escritorio, 17 con alguna minimizada y nueve con alguna propietaria observada. Esos contadores son del conjunto observado. Corroboran la presencia de esos estados, mientras que la asociación a un fixture concreto procede de la lectura de Renato. La traza incluye la demo y un registro de salida. La reconexión, el bloqueo, la suspensión y las comprobaciones de recuperación posteriores corresponden al relato del propietario. [Resultados por paso](../../PHASE_03_VALIDATION.md#recorrido-físico-del-propietario).
