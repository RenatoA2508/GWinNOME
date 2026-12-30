# 06.2-B · Resultados para auditoría

**Estado** [ACCEPTED WITH LIMITATIONS](PHASE_06_02_B_CLOSURE.md). Código ensayado en `71f99321dbad14511c5e0c158de1a9fcb97fef57`. G16 ASUS ROG Strix G614PM, Windows 11 x64 26300.10251, usuario estándar, Explorer en la sesión, MSVC 19.44.35230, SDK 10.0.26100.0 y C++20. [Mandato](PHASE_06_02_B_OWNER_MANDATE.md) · [Diseño](PHASE_06_02_B_DESIGN.md) · [ADR 0023 Accepted en 06.2-B](../adr/0023-controlled-win32-launch.md).

## Entrega y validación

**Edge 159.0.4402.78 elegible.** AppUserModelID `MSEdge`, registro de máquina, ejecutable administrado, firma, manifiesto, procedencia y directorio validados. Se corroboran las consultas `edge` y `me`. El acceso directo observado incluye un indicador de origen. La operación independiente usa el ejecutable de App Paths con argumentos vacíos.

**VS Code 1.151.1 observacional.** Se comprobó el identificador `Microsoft.VisualStudioCode`, firma válida, manifiesto estándar, registro por usuario y recursos en instalación local bajo LocalAppData. La G16 carece del registro de máquina y de evidencia de integridad para el payload escribible de la instalación por usuario. Se conservan los resultados para `visual studio code`, `vsc` y `vscode`. Calculadora sigue sin destino autorizado.

| Verificación | Release | Debug |
|---|---:|---:|
| Windows, regresión focalizada total | 45/45 | 45/45 |
| Lanzamiento portable, Win32 y fixture 06.2-A | 9/9 | 9/9 |
| Casos Win32 nativos sustituidos | 3/3 | 3/3 |
| Catálogo portable y nativo | 7/7 | 7/7 |

WSL2 Ubuntu con GCC 13.3 y C++20 pasó 6/6. El build predeterminado Release compiló y sus importaciones carecen de ShellExecuteExW y WinVerifyTrust. El experimental importa ambas. Los casos Win32 comprueban Abrir, Enter con repetición, doble clic, búsqueda local, replay, descriptor obsoleto sustituido y llamada lenta. Las pruebas no modificaron ejecutables comerciales. Los registros de las primeras pruebas conservan el ajuste de temporización y el fallo de foco del banco antes de la verificación final. Los builds conservan un aviso C4389 en la comparación de identificadores de mensajes Win32.

Se seleccionaron pruebas de Core, Overview integrado y recuperación, catálogo y lanzamiento. Se preservaron fuera de la ejecución los REVIEW históricos de `overview.windows.interaction` Debug, DWM y primer plano. También siguen vigentes K09, K14, O12, G12 general, D25, D26 y el alcance original de D44 y D168.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
ctest --test-dir out/phase062b -C Release -R '^(launch\.|catalog\.|core\.|overview\.|interaction\.)' -E '^(core\.windows\.(churn|quiet)|overview\.windows\.(metrics|preview-lifecycle|preview-resources|displays|interaction))$' -V
```

Repetir con `-C Debug`. Los binarios integrados están en `out/phase062b/app/Release/gwinnome.exe` y `out/phase062b/app/Debug/gwinnome.exe`.

## Piloto real automatizado en Release

Había 23 procesos de Edge al iniciar el ensayo. La variante nativa del banco usó una pulsación de **Abrir** mediante SendInput con el mismo backend. Hubo **un despacho, un retorno satisfactorio y un proceso nuevo corroborado** por hora de creación e imagen del handle que devolvió Shell. El banco no pudo correlacionar una ventana con ese proceso ni corroborar reutilización. La UI informó **Nuevo proceso. Efecto sin confirmar**. El Inspector cerró normalmente en 72 ms con código 0. El arranque frío se reservó para una sesión que ya esté en ese estado. [El cierre registra el recorrido físico y la auditoría](PHASE_06_02_B_CLOSURE.md).

| Medición | Resultado |
|---|---:|
| Resolución de descriptores, piloto | 19180 µs |
| Validación previa al despacho, piloto | 8250 µs |
| Emisión y consumo del permiso, piloto | Por debajo de 1 µs cada uno a la resolución registrada |
| Del inicio del trabajo al despacho, piloto | 9389 µs |
| Retorno de Windows tras el despacho, piloto | 43685 µs |
| Búsqueda p95 para 143 filas, Release / Debug | 6,2 / 106 µs |
| Búsqueda p95 para 1024 filas, Release / Debug | 132,3 / 1954,3 µs |
| Consulta durante la llamada lenta, Release / Debug | 2 / 2 ms |
| Escape con llamada lenta, Release / Debug | 15 / 30 ms |
| Cambio puntual de recursos durante llamada lenta, Release / Debug | +1 / +1 hilo, +14 / +11 handles |

El oráculo de ventana quedó sin señal, por lo que no hay latencia de efecto. El proceso completo no avanzó en su contador de CPU durante sendas muestras de reposo de 750 ms. Se observaron 33 hilos en ambas configuraciones, 903 / 905 handles y 105299968 / 106483712 bytes privados. Son muestras breves del proceso completo.

## Evidencia

Los originales están fuera de Git, bajo `out/phase062b`. Se cotejaron las 15 entradas de `GWinNOME-06.2-B-registros-originales.zip` con sus originales. El manifiesto `06-02-b-SHA256SUMS` incluye registros, ejecutables y banco nativo por configuración. Los dos ZIP históricos de 06.2-A conservan su custodia separada.

| Archivo | SHA-256 |
|---|---|
| GWinNOME-06.2-B-registros-originales.zip | `a30ed969fcb37516ecfac4b9ad7b6362084020d8fb159f68644f1124b05ae2f5` |
| 06-02-b-Release.log | `663c37f07724490ecf228f6e03af0ba29c8e11464a3fdf1b5ebf6e9041759707` |
| 06-02-b-Debug.log | `ae8058075561e55e09ae5e9b8803b1bc9b4302779d3e21e3e3aea5928e7d5d90` |
| 06-02-b-real-edge-Release.log | `af1895b9ff9e0e0d05c793b11b5cffa7de841961241e3280553179f871f5a73d` |
| app/Release/gwinnome.exe | `e642a18bb5b7e2362722dffc85ff764932dd96467a981654b121f75f90a1fda5` |
| app/Debug/gwinnome.exe | `3efcbdf5550d27b336042a4c8765128a685b0e9dae0b0677a5a8e754640e5e0f` |

[Recorrido supervisado y recuperación](PHASE_06_02_B_MANUAL.md) · [Handoff](GWinNOME-FASE-06-02-B-HANDOFF.md) · [Propuesta documental 06.2-C](PHASE_06_02_C_PROPOSAL.md).
