# 06.4 · Resultados para auditoría

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_04_CLOSURE.md) tras la auditoría independiente y el recorrido satisfactorio. Revisión de implementación `d77371add660ce2b080d380cb108c79c89c2b937`. G16 ASUS ROG Strix G614PM, Windows 11 x64 26300.10251, usuario estándar, Explorer en sesión y servicio Windows Search en ejecución. MSVC 19.44.35230 y SDK 10.0.26100.0. [Mandato](PHASE_06_04_OWNER_MANDATE.md) · [Diseño](PHASE_06_04_DESIGN.md).

| Batería | Release | Debug |
|---|---:|---:|
| Regresión dirigida, pasada inicial | 57/58 | 58/58 |
| Repetición focalizada de edición | 1/1 | 1/1 |
| Casos distintos corroborados tras la repetición | 58/58 | 58/58 |
| Lanzamiento, subconjunto | 14/14 | 14/14 |

WSL2 portable pasó 8/8 con GCC 13.3 y C++20. El caso inicial de edición en Release se detuvo en la comprobación de geometría antes de enviar entrada. El banco incorporó una espera acotada hasta que el campo estuviese bajo el punto de prueba. La repetición usó los mismos ejecutables de aplicación y corroboró Ctrl + Backspace y Unicode en ambas configuraciones. Se conservan la pasada original y las repeticiones.

## Alcance y oráculos

El banco inicia búsqueda desde el campo de Overview y desde una tecla imprimible con foco local. Comprueba la publicación de aplicaciones, el grupo de temas, vuelta a Overview, resultados vacíos, índice no disponible y acceso denegado. Las tres últimas condiciones se inyectan en el binario de prueba según el caso. El caso lento sustituye Windows Search por 750 ms de trabajo, cambia la consulta mientras ese trabajo sigue activo y verifica que solo se publica la consulta vigente. La salida conserva el Inspector.

La prueba real usa un nombre sintético y un archivo propio temporal. El alcance se observa mediante `IncludedInCrawlScope`; no se cambian reglas ni se fuerza el rastreo. El dato de presentación `System.ItemPathDisplay` se descartó como identidad tras comprobar que podía diferir de la ruta real. El ejecutable usa el URL de índice y su conversión documentada. La evidencia registra solo señales de coincidencia, contadores y tiempos. [Identidad documentada](https://learn.microsoft.com/windows/win32/properties/props-system-itemurl) · [Ámbito de rastreo](https://learn.microsoft.com/windows/win32/api/searchapi/nf-searchapi-isearchcrawlscopemanager-includedincrawlscope).

El banco de organización usa entrada nativa, cancela un arrastre con Escape y otro con F5, cambia el orden de favoritas, arrastra a una carpeta, verifica su pertenencia tras reiniciar y devuelve un miembro a la raíz. Comprueba cero solicitudes de lanzamiento durante la reorganización. Los controles de teclado, el menú contextual y el flujo de recuperación se describen en la guía.

## Límites

Windows Search devuelve los nombres ya indexados en el perfil local. Su cobertura y frescura pueden variar y una llamada físicamente bloqueada puede retener ese trabajador hasta cerrar el proceso. Las mediciones de demora usan una sustitución finita. La clasificación de acceso denegado se probó mediante sustitución sin alterar permisos reales. Los temas de configuración son referencias bilingües acotadas y carecen de activación. El arrastre opera dentro de la página visible y la carpeta. IME, Narrador y arrastre físico con DPI mixto quedan para revisión.

Se conservan las exclusiones históricas de DWM, primer plano, `overview.windows.interaction` Debug y Modern Standby, y los REVIEW K09, K14, O12 y G12 general. D25 y D26 permanecen abiertas y la autoridad de lanzamiento sigue dentro de 06.2.

## Mediciones

| Medición puntual | Release | Debug |
|---|---:|---:|
| Ranking p95, 143 aplicaciones | 6,3 µs | 109,4 µs |
| Primera lista de apps desde Overview con índice lento | 479 ms | 438 ms |
| Índice real, primera fila / lote | 138,6 / 139,1 ms | 139,2 / 139,6 ms |
| Archivo de prueba visible desde el gesto en Overview | 350 ms | 347 ms |
| Escape con una consulta lenta en vuelo | 24 ms | 24 ms |
| Aplicación del arrastre a carpeta, con actualización de UI | 6.982 µs | 7.215 µs |
| CPU / variación de hilos de búsqueda durante 600 ms en reposo | 0 / 0 | 0 / 0 |

En la prueba lenta, dos consultas iniciadas produjeron una publicación admitida y una retirada. El lote sustituido tardó 758,6 ms Release y 753,3 ms Debug. El muestreo total del proceso pasó de 58,0 a 111,5 MB privados en Release y de 58,7 a 111,6 MB en Debug, desde Overview hasta la vista de búsqueda con cuadrícula y trabajo en curso. GDI pasó de 35 a 87 en ambas configuraciones, con 754 handles totales en la segunda muestra. Las cifras incluyen el catálogo, cuadrícula y sus iconos, además de la búsqueda local. La línea de base 06.3 de ranking fue 16,1/103,4 µs Release/Debug y corresponde a otra muestra. [Resultados de 06.3](PHASE_06_03_RESULTS.md).

## Reproducción

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase064 -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays|interaction))$' -V
```

Repetir con `-C Debug`. [Guía física](PHASE_06_04_MANUAL.md) · [Handoff](GWinNOME-FASE-06-04-HANDOFF.md).

## Custodia

Los originales quedan fuera de Git en `out/phase064`. Se cotejaron las 22 entradas del ZIP con los originales locales, incluidas las trazas de diagnóstico previas, casos descartados y el manifiesto. Los ejecutables se referencian en el manifiesto. El registro físico separado y su huella constan en el [cierre](PHASE_06_04_CLOSURE.md).

| Archivo relativo a `out/phase064` | SHA-256 |
|---|---|
| `GWinNOME-06.4-registros-originales.zip` | `d01fb024c3844f922b9cd5dd99474485e39e96ef77fa5d8b20ad71173b6caf42` |
| `06-04-SHA256SUMS` | `66d434f8ab986369d676bab13ce5008d8ceec871b9a798306c07d49c4e739faa` |
| `app/Release/gwinnome.exe` | `96ad761c26c26aa86af748544779d40f799d0da894bbeda49bd70b5724610aa6` |
| `app/Debug/gwinnome.exe` | `3d558ee3b2ac681ee6022849c4cce8a633fa7f3b6a80b29b24f651cc30019f95` |
