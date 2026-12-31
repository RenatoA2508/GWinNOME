# 07.1 · Validación y resultados

Estado de entrega para auditoría independiente y recorrido físico del propietario. [Mandato](PHASE_07_01_OWNER_MANDATE.md) · [Diseño](PHASE_07_01_DESIGN.md) · [Guía G16](PHASE_07_01_MANUAL.md).

## Corrección dirigida de ciclo de vida

Renato informó que la auditoría independiente sobre `744bec85239963d78aa1dcfd030a42a391451276` obtuvo 16/16 pruebas portables y un dictamen arquitectónico favorable con una observación. `ApplicationGrid::status()` podía intentar escribir en el HWND de una etiqueta ya destruida cuando el Dash iniciaba otro catálogo o expiraba su plazo. Se verificaron también las entradas del catálogo e iconos, organización, índice y reporte de lanzamiento, además de las rutas de destrucción de Overview, Dash y Top Bar. La [tabla original de decisiones](PHASE_07_01_OWNER_MANDATE.md) se restituyó a partir del texto proporcionado por Renato.

El caso nuevo `companion.windows.dash-lifetime` incluye un plazo vencido atendido por Dash con Grid cerrado. Después recorre aperturas de ambos desde la organización persistente, solicita actualizaciones desde el Grid, vuelve al Dash y abre un favorito con el permiso de lanzamiento deshabilitado. Comprueba la destrucción de los controles observados y la conservación byte a byte del archivo de favoritas. El banco utiliza el retraso de catálogo preexistente, ventanas propias y un archivo aislado de preferencias. La prueba no fuerza el reciclaje de valores HWND. El oráculo de ciclo de vida combina la observación nativa con el retiro de referencias comprobado en el código.

```powershell
. .\scripts\Enter-GWinNOMEDev.ps1
cmake -S . -B out/phase071-lifetime -G 'Visual Studio 17 2022' -A x64 -DGWIN_CONTROLLED_LAUNCH=OFF
foreach ($config in 'Release','Debug') {
    cmake --build out/phase071-lifetime --config $config --target gwinnome gwinnome-activation-check gwin-core-native-tests
    ctest --test-dir out/phase071-lifetime -C $config -R '^(companion\.windows\.(top-bar|top-bar-barriers|dash|dash-unavailable|dash-stale|dash-lifetime)|catalog\.windows\.(search-slow|organization|recovery)|overview\.windows\.rollback)$' -V
}
```

La corrección se verificó en la ASUS ROG Strix G16 con Windows 11 x64 `26300.10251`, sesión estándar interactiva, MSVC 19.44.35230 y SDK 10.0.26100.0. El binario informa la base `744bec8` de la compilación local. Los subárboles de la corrección compilados son `ui` en `8a3bc59ad9ad5e53702f82e7d8be81af4c25fc9c` y `tests` en `bd08adee8fcc3cbdaccf915eeaa639a69f258966`.

| Comprobación Windows x64 | Release | Debug |
|---|---:|---:|
| Primera ejecución del caso nuevo | 1/1 | — |
| Subconjunto dirigido con `companion.windows.dash-lifetime` | 10/10 | 10/10 |
| `launch.windows.revocation` con el build vinculado existente de 06.2 | 1/1 | 1/1 |

El caso nuevo registró siete cierres de Grid, cuatro cierres de Overview, un vencimiento con solo Dash y tres actualizaciones solicitadas del catálogo por configuración. La comprobación de revocación se limita al banco de prueba existente. La corrección solo ejecutó pruebas Windows. Los resultados portables y las campañas históricas proceden de la entrega anterior o de su auditoría independiente.

### Evidencia actualizada

El archivo `out/phase071-lifetime/GWinNOME-07.1-registros-saneados-actualizados.zip` contiene 44 entradas verificadas. `07.1-inicial/` conserva el contenido cotejado del ZIP anterior y `07.1-correccion/` reúne los registros nuevos y su manifiesto. Se sustituyeron las rutas locales del repositorio y del perfil en las copias nuevas. Los registros originales y binarios permanecen en sus respectivos directorios bajo `out/`.

| Archivo relativo a `out/phase071-lifetime` | SHA-256 |
|---|---|
| `GWinNOME-07.1-registros-saneados-actualizados.zip` | `cc72cc77191bf6c60fd0a5152b973d6e919e210742edc520dc60fcecdce4baae` |
| `evidence-archive/SHA256SUMS` | `2fa577b4b3c4af0df75cceeffc4221c1ba8f135533058e01f44ad5d9299cce6a` |
| `app/Release/gwinnome.exe` | `dc8ff102d046360a4e9f63f844025076ffac7bfd15acb82b6dd538b932828b72` |
| `app/Debug/gwinnome.exe` | `89672d5f77ce9c23a279d3df1aa8f820d0ea0a287846f11abbc2c5eb831f56b7` |

## Evidencia de la entrega anterior

### Entorno y pasadas iniciales

ASUS ROG Strix G16 G614PM, Windows 11 x64 build `26300.10251`, sesión estándar interactiva. Visual Studio Build Tools 2022 17.14.47, MSVC 19.44.35230, SDK 10.0.26100.0. Rama `main`, base oficial `9c9c2d0`. La revisión de código de la entrega es `6d42ef60f6c678353e98edfa34cc98c90923b15a`.

La primera pasada focalizada en Release obtuvo 3/7. Cuatro casos se detuvieron al solicitar primer plano mediante `SetForegroundWindow` desde el banco. La repetición usó como alternativa un clic acotado y verificado sobre una superficie propia del banco o de su hijo y obtuvo 6/6 casos nativos. Los registros conservan el fallo original.

La pasada amplia de `610cfe2` obtuvo 53/55 en ambas configuraciones. `catalog.windows.search-slow` detectó que Mayús+Tab desde Buscar había dejado de enfocar Aplicaciones. Se recuperó el orden acreditado en `6d42ef6` y se mantuvo intacto el oráculo. `catalog.windows.organization-drag` requiere las capacidades de diagnóstico del build vinculado de 06.2 para su oráculo de cero solicitudes. En la configuración ordinaria esa sección de diagnóstico no existe. El caso se asignó a su configuración compatible. El CTest y el oráculo histórico permanecen intactos.

En la revisión de entrega, el banco vinculado obtuvo **15/15 en Release y 15/15 en Debug**, con 14 comprobaciones de lanzamiento y una de arrastre. La organización conservó cero solicitudes y se ejercitaron las barreras de la cuadrícula junto con los proveedores acreditados. La campaña no incluyó pilotos de lanzamiento o activación real ni reservas AppBar.

La repetición focalizada de `6d42ef6` obtuvo **12/12 en Release y 12/12 en Debug** en el build ordinario. Incluye los siete casos nativos de 07.1, la proyección portable de favoritas, 06.4 Search, edición y UI de la cuadrícula, y la integración de Overview. Se conservan por separado ambas pasadas amplias, los fallos iniciales y las repeticiones. No se volvieron a ejecutar los bancos históricos prolongados de recursos y estabilidad.

En Ubuntu 24.04.4 LTS bajo WSL2, GCC 13.3.0 ejecutó **16/16** casos de catálogo, organización, lanzamiento portable y Overview. Se usó C++20 y compilación directa con `g++` porque `cmake` no estaba disponible en `PATH`. Los intentos de preparación que fallaron por el paso del script entre PowerShell y Bash quedan en los registros. La repetición verificada usó un script Bash con finales LF.

## Reproducción dirigida

Estos comandos identifican la batería de entrega anterior bajo `out/phase071`. Para la corrección dirigida y la compilación de recorrido, usar los comandos al inicio de este informe y la [guía física](PHASE_07_01_MANUAL.md).

```powershell
cmake --build out/phase071 --config Release --target gwinnome-activation-check gwin-core-native-tests gwin-catalog-tests
foreach ($config in 'Release','Debug') {
    ctest --test-dir out/phase071 -C $config -R '^(companion\.|catalog\.dash$|catalog\.windows\.(search-slow|text|ui)$|overview\.windows\.integration$)' -V
}
```

La verificación de autoridad usa el build vinculado existente de la G16 en un árbol CMake separado, con `GWIN_CONTROLLED_LAUNCH=ON` y el digest local de la guía Windows. Se ejecuta `ctest --test-dir out/phase071-controlled -C Release -R '^(launch\.|catalog\.windows\.organization-drag$)' -V` y se repite con `-C Debug`. Las comprobaciones usan resolución o sustituciones de envío y preservan los destinos y permisos acreditados de 06.2. [Preparación del build vinculado](PHASE_06_02_D_MANUAL.md).

Para reproducir el subconjunto portable donde CMake esté disponible, compilar con el preset `fedora-release` y filtrar `ctest --preset fedora-release -R '^(catalog|launch|overview)\.'`. En WSL2 se compilaron los mismos bancos `tests/unit/catalog_tests.cpp` y `tests/unit/overview_tests.cpp` con los archivos Core y Overview correspondientes.

## Matriz dirigida

| Comprobación | Oráculo y alcance |
|---|---|
| Inicio ordinario y modo seguro | Inspector disponible. Franja ausente hasta acción explícita. En modo seguro se rechaza la apertura. `companion.windows.top-bar`. |
| Activación, navegación y salida | El foco del fixture se conserva mientras aparece la barra. Tab recorre controles nativos. Intro abre Inspector y Overview. Escape retira la superficie activa. UI Automation acredita nombres ES/EN de los controles comprobados. `companion.windows.top-bar`. |
| Favoritos e iconos | Dos entradas persistentes, una referencia ausente y orden corroborado al retirar la primera. Selección exacta por teclado y por doble clic del puntero. Iconos del mismo origen con límite de lote de ocho. `companion.windows.dash`, `companion.windows.dash-stale` y `catalog.dash`. |
| Fuentes degradadas | Catálogo vacío, proveedor indisponible y versión de organización futura. Publicación lenta vence, la visita se cierra y solo el catálogo posterior se muestra. El Grid sigue accesible desde **Aplicaciones**. `companion.windows.dash-*` y `catalog.dash`. |
| Autoridad y recuperación | Abrir está deshabilitado después de navegar desde Dash en inicio ordinario. El banco termina únicamente el proceso hijo creado para la prueba y verifica externamente áreas útiles y Shell. `companion.windows.dash` y `companion.windows.top-bar-barriers`. |
| Sesión, energía y geometría | Un fixture Win32 propio cambia realmente a pantalla completa. Se inyectan avisos de pantalla, sesión y suspensión o reanudación a HWND propios. Se comprueba retirada y que la nueva apertura requiere acción explícita. `companion.windows.top-bar-barriers`. |
| Coste en reposo | Muestras cortas de memoria privada, CPU, handles, USER, GDI e hilos del proceso. Observación de bytes de caché con dos favoritos. No se infieren benchmarks prolongados de estas muestras. `companion.windows.top-bar`, `companion.windows.dash` y `companion.windows.dash-stale`. |

## Alcance pendiente

- La detección fullscreen exige un primer plano observable y rectángulos Win32/DWM coherentes. No cubre por sí misma modo exclusivo, superficies protegidas ni transiciones que el sistema no entrega. La barra se retira conservadoramente ante incertidumbre y se abre de nuevo mediante el Inspector. En orden Z normal puede quedar detrás de otras ventanas.
- El recorrido físico pendiente cubre Narrador, preferencias de texto, DPI mixto, topología física y acceso a bandeja, desbordamiento e Inicio. La inyección de eventos en ventanas de prueba acredita la barrera de software, con Modern Standby y D44 aún abiertos en su alcance histórico.
- La cobertura de AppsFolder y sus gráficos depende de Windows. Catálogo parcial, retirada de identidades y fallo de proveedor conservan preferencias. Los casos sin una correlación actual e inequívoca omiten el indicador de ejecución. Los recursos del STA de Shell y de la organización pueden incluir hilos de Windows. La franja usa un reloj de minuto en el hilo UI. Quedan fuera la estabilidad prolongada y los umbrales de producto.
- Los límites acreditados de lanzamiento de 06.2 y activación D168, y los REVIEW históricos K09, K14, O12 y G12 general, conservan sus oráculos. [Cierre de Fase 06](PHASE_06_CLOSURE.md) · [Cierre de Fase 05](PHASE_05_CLOSURE.md) · [Propuesta 07.2](PHASE_07_02_APPBAR_TRAY_PROPOSAL.md).

## Muestras de recursos en la revisión de entrega

| Muestra de la G16 | Release | Debug |
|---|---:|---:|
| Desde la solicitud de Top Bar hasta detectarla visible | 45 ms | 45 ms |
| Variación inmediata de memoria privada del proceso tras abrir Top Bar | +200.704 bytes | +196.608 bytes |
| Variación inmediata de GDI / USER / handles tras abrir Top Bar | +2 / +9 / +29 | +2 / +9 / +29 |
| CPU del proceso con Top Bar, durante 850 ms después de estabilizar | 15,625 ms | 0 ms observados |
| Hilos totales del proceso antes / después de Top Bar | 16 / 18 | 16 / 18 |
| Caché de gráficos y metadatos con dos favoritas | 12.880 bytes | 12.896 bytes |
| CPU con Dash, dos ventanas de muestreo de 650 ms | 0 / 0 ms observados | 15,625 / 0 ms observados |

Las cifras de CPU reflejan la resolución de los contadores del proceso. La barra no añadió handles durante el intervalo de reposo. El recuento de hilos comprende todo el proceso, incluidos componentes nativos. El código de Top Bar no crea hilos de aplicación y el Dash reutiliza el STA de AppsFolder. El coste aislado de los componentes del sistema y la estabilidad a largo plazo quedan sin medir.

## Custodia de originales saneados

Los registros originales permanecen en `out/phase071`. `GWinNOME-07.1-registros-saneados.zip` contiene 31 entradas cotejadas byte a byte mediante SHA-256 con la copia saneada, incluido el manifiesto. Se sustituyeron las rutas locales del repositorio y del perfil. Los binarios se conservan localmente fuera del ZIP. El registro incluye pasadas iniciales, repeticiones, compilaciones, resultados Windows y WSL2.

| Archivo relativo a `out/phase071` | SHA-256 |
|---|---|
| `GWinNOME-07.1-registros-saneados.zip` | `aa59f84c2b300e3914036552f479a1bcb8b46be0652ce552f8448c34a9142002` |
| `evidence-sanitized/SHA256SUMS` | `b692fcb361abb1219f40b737a0e888c6f39d3aa8ca0c23a5b3034480ed5f7be4` |
| `app/Release/gwinnome.exe` | `2c5da0bf69fd74cd0ce809bca2aa02f39ab4aafebe41c00b1d886cddb1588a0f` |
| `app/Debug/gwinnome.exe` | `df31d6fa0e3a97e579aa6d72c447cdef2bf8aa63c7a52961bf74d71c6c850932` |
