# 07.1-B · Verificación dirigida

[Mandato](PHASE_07_01_B_OWNER_MANDATE.md) · [Diseño](PHASE_07_01_B_DESIGN.md) · [Recorrido físico](PHASE_07_01_B_MANUAL.md)

## Entorno y primeras pasadas

Verificación del 30 al 31 de diciembre de 2026 en ASUS ROG Strix G16 G614PM, Windows x64 `26300.10251`, sesión estándar interactiva, MSVC 19.44.35230 y SDK 10.0.26100.0. Revisión auditada de base `22cad49`, mandato `0fb8ed5`. Árbol de código usado para compilar `c90ee82e61a6cad81590855f2475e112fede48c9`. El manifiesto embebido se comprobó en ambos ejecutables `gwinnome.exe`, con Common Controls 6.0, AMD64, `asInvoker` y `uiAccess=false`.

La compilación incremental intermedia encontró un objeto que aún referenciaba la firma anterior de `Organization::relocate`. Se conservó la firma acreditada mediante una sobrecarga y se compiló el cambio. La pasada inicial Release obtuvo 6/7. Pasaron el lanzamiento directo y el rechazo de identidad obsoleta. Falló el drop válido en `dash-edit`. Las repeticiones instrumentales constataron que `LVM_SETINSERTMARK` rechazó la posición aunque la ventana propietaria tenía captura y el manifiesto ya seleccionaba v6. El indicador final usa un `STATIC` propio y acota la confirmación a una posición visible dentro del Dash. La repetición focalizada pasó. Se conservaron los fallos y las repeticiones.

## Reproducción

Compilar según la [guía G16](PHASE_07_01_B_MANUAL.md) y ejecutar los bancos integrados desde esa misma configuración vinculada.

```powershell
foreach ($config in 'Release','Debug') {
    cmake --build out/phase071b --config $config --target gwinnome gwinnome-activation-check gwin-core-native-tests gwin-catalog-tests
    ctest --test-dir out/phase071b -C $config -R '^(companion\.windows\.|catalog\.dash$|catalog\.windows\.(ui|text|recovery|search-slow|organization-drag)$|overview\.windows\.(integration|rollback)$|launch\.(registry\.windows|windows\.revocation|package\.check)$)' -V
}
```

WSL2 Ubuntu con GCC 13.3.0 ejecutó siete casos del banco `gwin-catalog-tests`. Se compilaron directamente `core/application_catalog.cpp`, `core/application_organization.cpp` y `tests/unit/catalog_tests.cpp` con C++20. Casos `generations`, `organization`, `local-search`, `dash`, `launch-permit`, `launch-registry` y `launch-result`.

## Resultados finales

| Banco | Resultado |
|---|---:|
| Windows x64 Release | 22/22 |
| Windows x64 Debug | 22/22 |
| WSL2 portable | 7/7 |

En ambos builds, el caso de edición registró una marca visible, cancelación con Escape y al soltar fuera, arrastre confirmado, movimientos por teclado, sincronización y orden persistido tras reiniciar. El caso de lanzamiento comprobó Intro y doble clic con un envío sustituido por gesto, cero envíos para el destino obsoleto y cero envíos al intercalar Escape antes de admitir el permiso. La regresión de ciclo de vida repitió siete cierres del Grid y cuatro de Overview por configuración. El caché de dos favoritas medido fue de 12.880 bytes en Release y 12.896 bytes en Debug. En la muestra corta de 650 ms del Dash en modo ordinario se observó un delta de CPU de cero en ambas configuraciones. No se midió estabilidad prolongada.

## Custodia SHA-256

El ZIP actualizado contiene 72 entradas cotejadas individualmente. `07.1-anterior/` conserva los archivos verificados del ZIP anterior. `07.1-B/` reúne registros nuevos, pasadas fallidas, verificaciones de manifiesto y repeticiones. Las copias saneadas sustituyen rutas locales del repositorio y del perfil. Los originales y binarios permanecen en `out/`.

| Archivo relativo a `out/phase071b` | SHA-256 |
|---|---|
| `GWinNOME-07.1-B-registros-saneados.zip` | `a98d4791ab3e23b76477b5d7563b46e5c617487dbda316f1aa95354867a5ef5e` |
| `evidence-archive/SHA256SUMS` | `d280a44279091626df909031d43536b9f9198cdc4e8fe9417024346341bc14f8` |
| `app/Release/gwinnome.exe` | `d565e77cf80e9ffb7276fdc775f6b17266b5cfbf6c1d72dd5623a41b5a6ae7d1` |
| `app/Debug/gwinnome.exe` | `e3d2a64a12324d0bb7c4955f240a45533fc1262ee51957910606ca01274b998a` |

## Matriz

| Comprobación | Oráculo |
|---|---|
| Lanzamiento autorizado desde Dash | `companion.windows.dash-launch` prueba Intro y doble clic bajo la resolución de perfiles de la G16 con el sustituto de envío acreditado. Comprueba una sola solicitud por gesto y el estado de Overview. |
| Rechazo, consentimiento y revocación | El mismo caso verifica entrada publicada, favorita excluida y F9 separado, retirada al visitar Grid, y cierre durante una nueva intención. `dash-launch-stale` provoca una discrepancia de identidad con cero envíos. `launch.windows.revocation` cubre el permiso compartido desde Grid. |
| Arrastre y persistencia | `dash-edit` prueba arrastre, Escape, suelta fuera, Ctrl+flechas, orden en Grid, el puesto de una favorita ausente y reapertura del ejecutable. Sus contadores de lanzamiento comprueban la separación de gestos. |
| Diseño y acceso | Nombres de filas UI Automation, estilos nativos para etiquetas y tooltip, alineación y centrado con dos y cuatro favoritas, cambio de ancho, paginación y cambio ES/EN. |
| Ciclo de vida | `dash-lifetime` abre y cierra repetidamente Grid y Overview con catálogo activo y comprueba la destrucción de controles y la conservación del archivo. Se mantienen las comprobaciones pertinentes de Grid, búsqueda, Top Bar y rollback. |

## Límites de verificación

El banco de lanzamiento comprueba el gesto, la admisión y el contador de envíos con los proveedores y modos de prueba existentes en el build vinculado de la G16. El recorrido de Renato verifica el efecto visible de la apertura real, Narrador y la presentación en su disposición y DPI. El estado de 07.1 sigue abierto. ADR 0028 permanece Proposed. [Evidencia anterior](PHASE_07_01_RESULTS.md).
