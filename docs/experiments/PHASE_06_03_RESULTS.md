# 06.3 · Resultados acreditados

G16 ASUS ROG Strix G614PM, Windows 11 x64 26300.10251, usuario estándar, Explorer en la misma sesión. MSVC 19.44.35230, SDK 10.0.26100.0 y C++20. Revisión de aplicación `b55dd84`. WSL2 Ubuntu con GCC 13.3 y C++20. [Mandato](PHASE_06_03_OWNER_MANDATE.md) · [Diseño](PHASE_06_03_DESIGN.md).

| Batería | Release | Debug |
|---|---:|---:|
| Regresión dirigida de Windows | 52/52 | 52/52 |
| Catálogo, edición y organización | 9/9 | 9/9 |
| Lanzamiento | 14/14 | 14/14 |

WSL2 portable 7/7. Los recuentos de catálogo y lanzamiento son subconjuntos de la regresión dirigida.
La repetición aislada de edición en ambos binarios también pasó 1/1 por configuración.

## Edición

El binario acreditado de 06.2-D añadió U+007F tras `niño acción` con un Ctrl + Backspace nativo. El banco registró el carácter, incluido su código 127. Con Rich Edit, el mismo gesto conserva `niño `. La batería incluye Ctrl + Delete, navegación y selección por palabras, Ctrl + A, Home/End, borrado ordinario, deshacer/rehacer y entrada Unicode mediante eventos nativos para `ñ Á 東京`. Se corrigió el manejo de Tab en campos Rich Edit tras detectar una regresión durante la validación inicial.

## Organización y recuperación

El banco crea favoritos, cambia su orden, crea y renombra una carpeta, mueve una aplicación, reinicia el binario, verifica el estado guardado, elimina la carpeta y mantiene la aplicación en el catálogo. Un primario corrupto recupera la copia anterior. Un archivo de versión futura permanece intacto incluso tras una modificación en memoria. El banco usa un directorio de prueba propio. Las pruebas portables ejercitan identidad exacta, catálogo parcial, reaparición, límites, duplicados, pertenencia única, limpieza explícita y formato.

Los backends se verifican con el banco existente y sustituciones. Los pilotos históricos de aplicaciones reales permanecen en su expediente. Quedan las exclusiones acreditadas de DWM, primer plano y `overview.windows.interaction` Debug, así como K09, K14, O12, G12 general, D25 y D26. La guía supervisada cubre portapapeles, composición con el IME disponible y revisión física de accesibilidad. Arrastre queda como mejora posterior. La organización conserva controles accesibles equivalentes de movimiento.

## Medición dirigida

| Medición puntual | Release | Debug |
|---|---:|---:|
| Búsqueda p95 sobre 143 entradas | 16,1 µs | 103,4 µs |
| Carga inicial del archivo de prueba | 1.073 µs | 1.133 µs |
| Guardado del orden | 4.993 µs | 5.095 µs |
| Proyección tras el cambio de orden | 14 µs | 116 µs |
| Eliminar carpeta y confirmar guardado | 48 ms | 58 ms |
| Recuperación desde respaldo, con arranque del proceso | 781 ms | 778 ms |

La prueba de consulta de cuadrícula observó respuesta en 6,5 ms Release. Los tiempos puntuales incluyen latencias del banco donde se indica. Las trazas conservan tiempos de Escape y salida en las regresiones de lanzamiento lento.

## Reproducción

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase063 -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays|interaction))$' -V
```

Repetir con `-C Debug`. Los dos ejecutables están en `out/phase063/app/<configuración>/gwinnome.exe`.

## Custodia

Los originales quedan fuera de Git en `out/phase063`. Se cotejaron por SHA-256 las 23 entradas del ZIP con los originales, incluidas las trazas de diagnóstico previas a las correcciones y el manifiesto. Los ejecutables se referencian en el manifiesto. El registro físico separado consta en el [cierre auditado](PHASE_06_03_CLOSURE.md).

| Archivo relativo a `out/phase063` | SHA-256 |
|---|---|
| `GWinNOME-06.3-registros-originales.zip` | `045e56cddf39d495888bfd03200b7b269b98c266fc8edb9b56bcdc677bff0f74` |
| `06-03-SHA256SUMS` | `000d3644cfe753184a5d6a05a397e0ebef06f21c34aaa92922b3f85675df35bf` |
| `app/Release/gwinnome.exe` | `138f41a1c41f8c92065879ebd3f94fb883a8475316d0ab713886d89aa1595e7a` |
| `app/Debug/gwinnome.exe` | `4b220dac81740ca178c7e05f9d509ca10f548871fb2b885859c570af9ecf7dbd` |

[Handoff](GWinNOME-FASE-06-03-HANDOFF.md) · [Guía física](PHASE_06_03_MANUAL.md).
