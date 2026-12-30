# 06.2-C · Resultados para auditoría

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_02_C_CLOSURE.md). Revisión compilada `1591565f5688dc4390cfa9959db787be6d37bc47`. G16 ASUS ROG Strix G614PM, Windows 11 x64 26300.10251, token estándar y Explorer en la misma sesión, MSVC 19.44.35230, SDK 10.0.26100.0 y C++20. [Mandato](PHASE_06_02_C_OWNER_MANDATE.md) · [Diseño](PHASE_06_02_C_DESIGN.md) · [ADR 0024 Accepted en 06.2-C](../adr/0024-controlled-packaged-launch.md).

| Candidato | Registro actual y elegibilidad |
|---|---|
| Bloc de notas | Microsoft.WindowsNotepad 11.2609.11.0, aplicación App, Store, estado Ok, escritorio empaquetado. Elegible. |
| Calculadora | Microsoft.WindowsCalculator 11.2607.0.0, aplicación App, Store, estado Ok. Elegible. |
| Paint | Microsoft.Paint 11.2609.441.0, aplicación App, Store, estado Ok, escritorio empaquetado. Elegible. |
| Edge | Sigue elegible con la política Win32 acreditada. Se verificó en el modo integrado y en la regresión Win32 sustituida. Su último piloto real y recorrido de propietario constan en 06.2-B. |
| VS Code | Sigue observacional por el payload escribible de la instalación por usuario evaluada. |

## Verificación dirigida

| Batería | Release | Debug |
|---|---:|---:|
| Windows, regresión focalizada | 48/48 | 48/48 |
| Lanzamiento, incluye fixture, Win32, empaquetado y permiso portable | 12/12 | 12/12 |
| Casos empaquetados nativos sustituidos | 3/3 | 3/3 |
| Catálogo y búsqueda | 7/7 | 7/7 |

WSL2 Ubuntu con GCC 13.3 y C++20 pasó 6/6. La compilación predeterminada Release carece de las importaciones operativas revisadas. Las pruebas cubren separación de backends, registro obsoleto simulado, denegación de filas observacionales, permiso, replay, Abrir, Enter y doble clic, latencia sustituida y recuperación. Se corrigió el mensaje bilingüe de destino denegado en Win32. Se conservan los REVIEW históricos excluidos de DWM, primer plano y `overview.windows.interaction` Debug, además de K09, K14, O12, G12 general, D25 y D26.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase062c -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays|interaction))$' -V
```

Repetir con `-C Debug`. Binarios en `out/phase062c/app/Release/gwinnome.exe` y `out/phase062c/app/Debug/gwinnome.exe`.

## Pilotos reales Release

Tras pasar ambas baterías, el banco envió un gesto de Abrir por candidato a la variante de prueba, con el mismo backend COM. No detectó previamente un proceso con el nombre esperado para ninguno de los tres. Se corroboró un despacho, un retorno con HRESULT 0 y un proceso nuevo por candidato. El banco cerró sus tres instancias de GWinNOME de forma ordinaria y conservó las aplicaciones del propietario.

| Candidato | Resolución / validación / despacho (µs) | Retorno desde despacho (µs) | Efecto de ventana |
|---|---:|---:|---|
| Bloc de notas | 27990 / 2848 / 4627 | 72593 | Sin confirmar |
| Calculadora | 33885 / 3170 / 5242 | 322986 | Ventana corroborada a 323248 µs |
| Paint | 26335 / 3070 / 4497 | 32911 | Ventana corroborada a 700428 µs |

Tres intentos adicionales con Bloc de notas ya abierto se detuvieron **antes del gesto y sin despacho** porque el banco no consiguió el primer plano para su propia cuadrícula. El último intentó ordenar únicamente la cuadrícula del proceso de prueba sin activarla. Se preservan los tres fallos. El [cierre](PHASE_06_02_C_CLOSURE.md) registra por separado el recorrido físico y sus oráculos. La observación de ventana de los otros candidatos no acredita primer plano. [Guía supervisada](PHASE_06_02_C_MANUAL.md).

Emisión y consumo quedaron por debajo de la resolución de 1 µs en los pilotos. El p95 de búsqueda sobre 143 entradas fue 15,5 µs Release y 110,5 µs Debug. La llamada sustituida dejó la consulta activa con 1/2 ms y Escape con 16/29 ms en Release/Debug. Se midió un hilo adicional y 8/10 handles adicionales durante la operación lenta. Son sondeos puntuales, no presupuestos de producto.

## Inventario y custodia

La caracterización observacional conserva 143 filas de Inicio, 45 AUMID con familia registrada y 98 filas restantes. La muestra de 32 accesos directos registró 2 directos administrados, 3 directos por usuario, 8 con argumentos, 2 formatos excluidos y 17 ambiguos o fuera de las raíces. El registro `06-02-c-environment.log` conserva los conteos y los nombres completos de los tres paquetes. [Propuesta 06.2-D](PHASE_06_02_D_PROPOSAL.md).

Originales en `out/phase062c`, fuera de Git. Se verificaron las 19 entradas del ZIP contra sus originales. `06-02-c-SHA256SUMS` contiene registros y huellas de los ejecutables disponibles localmente.

| Archivo | SHA-256 |
|---|---|
| GWinNOME-06.2-C-registros-originales.zip | `ca53655bda0248a4defe9db205a9c855acdcb1a7ad2c376fce8d232010b95a56` |
| 06-02-c-Release.log | `2692389d361861a126c23d34062e4a5065c84dbc5a1b018144edb5c5bb9dab79` |
| 06-02-c-Debug.log | `cdfd582dba3de9faee3b63694bec947e707bab3240966dc5aa89722fbe40baf3` |
| 06-02-c-real-notepad-Release.log | `c54b6e093cb47f8ea3fe3a5f390186b180e73aef03711d56c1914e53b165f47d` |
| 06-02-c-real-calculator-Release.log | `0c5c3ed4748bfce8a4060750947d81b75fa5c1f5666929e3397d4f2dff5d2c38` |
| 06-02-c-real-paint-Release.log | `8f45dd1ecf79afe528c6bb347b310ec8f60dba17b518abd144c74ce13b6fd3ae` |
| app/Release/gwinnome.exe | `9ad2974312c57e7545b36de9291d7c79473f4456379affe89e50437b55406494` |
| app/Debug/gwinnome.exe | `1940c2f7479be9ace9822e97894457266af19fbb13f7fe67585f5a9d44ac8999` |

[Handoff](GWinNOME-FASE-06-02-C-HANDOFF.md).
