# 08.2-A · Resultados · REVIEW

**Dash.** Se sustituyó el botón por el menú nativo de favoritos, anclado al icono y disponible mediante clic izquierdo, Menú o Shift+F10. Se conserva la ruta compartida de retirada y persistencia. La comparación física del menú queda pendiente. [Diseño](PHASE_08_02_A_DESIGN.md) · [Recorrido de G16](PHASE_08_02_A_MANUAL.md)

**Topología.** El supervisor y el rechazo ante ABI sin calificar están verificados. C01–C03 siguen sin calificar. La comparación C05–C06 frente a Task View queda pendiente de snapshots acreditados y acciones manuales del propietario. C04 conserva ocupación desconocida. ADR 0031 sigue Proposed. [Revisión de contratos](PHASE_08_02_A_CONTRACTS.md) · [Mandato](PHASE_08_02_A_OWNER_MANDATE.md)

## Entorno y resultados

G16, Windows 11 Pro x64 `26300.10251`, vínculo local comprobado, sesión estándar, Explorer verificado por proceso e imagen y DWM activo. Los tres archivos `explorer.exe`, `shell32.dll` y `twinui.pcshell.dll` informaron `10.0.26100.10248` en Release y Debug. La lectura de versiones de archivo y la identidad del proceso de Explorer acotan la observación. La correspondencia exacta del servidor COM, sus módulos activos y sus firmas sigue sin acreditarse. MSVC 19.44.35230.0, MSBuild 17.14.60, SDK 10.0.26100.0 y CMake/CTest 3.31.6-msvc6. Fecha local 1 de enero de 2027.

| Ejecución | Dictamen |
|---|---|
| Windows Release y Debug | Ambos compilados desde la revisión de código `40b29d5` con los cambios del banco registrados en la entrega documental. **9 PASS, 0 FAIL, 1 SKIP por configuración**. |
| Menú interactivo `companion.windows.dash-remove` | **SKIP** en ambos builds. Windows no dio primer plano al fixture. El SKIP sucedió antes de abrir o invocar el menú. Quedan para el recorrido clic, anclaje, cancelación, retirada y foco bajo interacción física. |
| Rutas de degradación del Dash | **PASS** en ambos para Dash vacío, proveedor indisponible y organización bloqueada. El banco de menú también comprobó inicialmente que el HWND del botón anterior ya no existe. Los resultados de persistencia, arrastre, lanzamiento y transparencia de 08.2 conservan su clasificación histórica. |
| Política y fixtures de topología | **PASS** en ambos para contrato vacío, fixture coherente, contradicción, solicitud obsoleta y timeout. El fixture de timeout terminó en 2016 ms en Release y 2000 ms en Debug, con `forced=1` y `reaped=1` en ambos. |
| Admisión de G16 | **PASS** para el rechazo esperado. El comando real devolvió código 6 en ambos. El entorno se comprobó en 16 ms Release y 0 ms Debug según el reloj empleado. El intervalo de arranque y salida del hijo duró 47 ms Release y 16 ms Debug. Ambos confirmaron salida sin terminación forzada y continuidad observada de Explorer y DWM. Pico del conjunto de trabajo de 10.28 MiB Release y 11.11 MiB Debug. |
| Proveedor público | **PASS** en ambos. `overview.windows.workspaces` corroboró el fixture en la publicación ordinaria y ejercitó el filtro, F5 y salida. |
| Portable | **8 PASS** en Ubuntu WSL2 con GCC 13.3.0, kernel `6.18.58.1-microsoft-standard-WSL2` y CMake/CTest 3.28.6. Política de admisión, catálogo, organización, layout, navegación, proyección y ciclo de vida. |
| Intento inicial de compilación experimental | **FAIL** por nombre `Snapshot` ambiguo entre Core y la política del rol. Se corrigió la referencia de tipo y se conservaron el registro original y las compilaciones finales. |

| Oráculos | Dictamen consolidado |
|---|---|
| A01–A09 · Enumeración, actual, identidad, orden y cambios manuales | **NOT MEASURED** en la ruta nativa. A02, A03 y A05 tienen rechazo sintético de contradicción o sello vencido. Task View manual queda pendiente. |
| A10 · Correlación, rechazo y caducidad | **PASS WITH LIMITATIONS**. Política portable, fixtures y bloqueo real del registro vacío. La coincidencia de ABI y los HRESULT privados siguen en REVIEW. |
| A11 · Timeout, revocación y recuperación | **PASS WITH LIMITATIONS**. Se verificó la salida del hijo al vencer el plazo y el retorno normal del rechazo en G16. Una llamada privada bloqueada, reinicio de Explorer y barreras físicas de sesión o energía quedan **NOT MEASURED**. |
| A12 · Proveedor público y experiencia ordinaria | **PASS WITH LIMITATIONS**. Pasaron pertenencia pública y regresiones del Dash en degradación. La interacción del menú quedó en SKIP. |

La latencia de consulta privada es **NOT MEASURED**. Los tiempos corresponden a comprobación de admisión, ciclo del hijo y bloqueo sintético. El aislamiento permite retirar el cliente. Un efecto dentro de Explorer requiere detener el ensayo y una verificación independiente de Windows. [Riesgos](../RISKS.md) · [Validación](PHASE_08_02_A_VALIDATION.md)

Una ejecución restringida de PowerShell recibió acceso denegado al crear el proceso. La lectura de archivos se recuperó por la interfaz de entorno y las operaciones de Git, compilación y pruebas se completaron con los permisos de ejecución gestionados. La denegación de primer plano del caso de menú se conserva como resultado independiente.

## Comandos y custodia

```powershell
cmake -S . -B out/phase082a -G 'Visual Studio 17 2022' -A x64
foreach ($config in 'Release','Debug') {
    cmake --build out/phase082a --config $config --target gwinnome gwinnome-activation-check gwin-core-native-tests gwin-workspace-qualification-tests
    ctest --test-dir out/phase082a -C $config -R '^(qualification\.|overview\.windows\.workspaces$|companion\.windows\.dash-(remove|empty|unavailable|organization-blocked)$)' --output-on-failure
}
& .\out\phase082a\app\Release\gwinnome.exe --es --overview
```

La [guía G16](PHASE_08_02_A_MANUAL.md) incluye el comando del rol y la recuperación independiente. Las fuentes se cotejan contra blobs Git. Los ejecutables y registros originales están bajo `out/phase082a`. Los manifiestos usan rutas relativas al repositorio. [SHA-256 de fuentes](evidence/08.2-a/source.sha256) · [SHA-256 de ejecutables y registros](evidence/08.2-a/build.sha256)

La siguiente puerta requiere el recorrido del menú, las corroboraciones independientes del contrato exacto y la aceptación del incremento. Tras acreditar D295, la primera comparación nativa se mantiene en C01–C03 y cambios voluntarios de Task View en G16. [Handoff](PHASE_08_02_A_HANDOFF.md)
