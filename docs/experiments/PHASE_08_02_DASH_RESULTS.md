# 08.2 · Retirada de favoritas desde el Dash

**Expediente histórico de 08.2.** D296 sustituyó el botón por un menú contextual nativo. Los resultados de este expediente conservan los oráculos y resultados de la implementación anterior. [Corrección y validación de 08.2-A](PHASE_08_02_A_RESULTS.md)

D290 autoriza esta mejora local y su validación. La acción **Quitar de favoritas** / **Remove from favorites** es un botón hijo del host de Activities. El clic en el icono selecciona y habilita la acción contextual. La retirada requiere activar el botón. Selección y lanzamiento conservan rutas distintas. [Aprobación](PHASE_08_01_OWNER_APPROVAL.md#cierre-definitivo) · [Recorrido físico](PHASE_08_02_DASH_MANUAL.md)

La acción enlaza el seleccionado con su identidad, generación de catálogo, foco de sesión y disponibilidad de la organización. Grid, su menú y Dash usan la misma operación de favoritos y guardado de ADR 0026. La lista se actualiza al cambiar el modelo en memoria y conserva el orden relativo. Un fallo de escritura se anuncia como cambios de organización sin guardar, incluso si el Dash quedó vacío. El estado en disco conserva la revisión previa o concurrente y el estado local sigue coherente hasta el reinicio. El catálogo y la búsqueda conservan la identidad de la app. Durante una recarga Grid conserva las acciones sobre la publicación que sigue visible. El Dash exige una proyección publicada apta y retira el control cuando caduca su selección.

## Entorno y trazabilidad

- G16, Windows 11 Pro x64 26300.10251, MSBuild 17.14.60, MSVC 19.44.35230.0, SDK 10.0.26100.0 y CMake/CTest 3.31.6-msvc6. Builds ordinarios en `out/phase082` con `GWIN_CONTROLLED_LAUNCH=OFF`. El banco de retiro escribe en una carpeta de organización de prueba y restaura el puntero mediante el mecanismo existente.
- Revisión funcional inicial `bafc629`. Revisión con ajuste de Grid y banco dirigido `7f03f41ff6d6084c6a4fe611e3cb8a1f0cb356d2`. [Huellas de los blobs Git](evidence/08.2/source.sha256)
- GCC 13.3.0, Ubuntu sobre WSL2, kernel `6.18.58.1-microsoft-standard-WSL2`, CMake/CTest 3.28.6. Pasaron 14/14 pruebas de catálogo, organización, favoritos, permisos de lanzamiento, layout, navegación y ciclo de vida. El ajuste posterior de Grid y del banco Windows conserva iguales las fuentes portables y el conjunto de casos ejecutado.
- La primera pasada Release dio 7 PASS y 3 FAIL. `dash` y `dash-stale` detectaron el rechazo de la edición de Grid mientras arrancaba la consulta de un catálogo nuevo y el anterior aún seguía visible. Se preservó el comportamiento de esa ruta. El caso nuevo de Dash llegó al reinicio y falló esperando el texto de inventario en inglés en un Inspector iniciado en español. Se cambió al control de idioma tras el arranque. La primera pasada Debug compiló con ambos ajustes y pasó 10/10.
- En la revisión corregida, la pasada Debug dio **10/10**. En Release la pasada dio **9 PASS y 1 FAIL**. `companion.windows.dash` falló antes de la retirada por un contador de diagnóstico ausente en la lectura. La repetición aislada del mismo caso pasó en 2,60 s sin modificar fuentes, binario ni oráculo. `dash-stale` pasó y comprobó el mismo flujo de retirada desde Grid tras recuperar el catálogo.
- El build Release del banco con vínculo local existente en `out/phase082-controlled` obtuvo **2/2 PASS** en lanzamiento simulado y destino obsoleto. El banco ejercitó Intro y doble clic. Los dos registros declararon `native_open_calls=0`.
- Los registros iniciales, finales y de repetición y los ejecutables quedan bajo `out/phase082` y `out/phase082-controlled`. [SHA-256 de ejecutables y registros, con rutas relativas al repositorio](evidence/08.2/build.sha256)
- El entorno gestionado bloqueó la escritura del índice de Git y la llamada al servicio WSL desde la sesión restringida. Se completaron con las autorizaciones de ejecución correspondientes. El intento SSH de verificación inicial quedó registrado en el [cierre](PHASE_08_01_CLOSURE.md) y se corroboró la punta oficial por el conector de GitHub.

## Matriz F01–F12

| Caso | Banco y oráculo | Alcance |
|---|---|---|
| F01 · Selección y acceso | `companion.windows.dash-remove`: clic en el icono, botón visible y dos favoritas intactas antes de activarlo. | Win32 y UIA. |
| F02 · Actualización inmediata | `dash-remove`: activación por clic, tarjeta retirada, otra favorita conservada y foco devuelto a la lista. | Win32. |
| F03 · Grid compartido | `dash-remove`: la aplicación retirada aparece al buscarla y ofrece marcarla como favorita. `dash` verifica la dirección Grid → Dash. | Catálogo real y organización aislada. |
| F04 · Reinicio y persistencia | `dash-remove`: fichero de prueba tras retirar, reinicio con el mismo perfil y una favorita restante. Revisión concurrente inducida tras volver a marcar y aviso explícito si falla la siguiente escritura. | Disco local y reinicio real de GWinNOME. |
| F05 · Última favorita | `dash-remove`: lista y acción ocultas, mensaje vacío, foco en Aplicaciones y fichero sin entradas de favoritas. | Win32 y almacenamiento. |
| F06 · Volver a marcar | `dash-remove`: marcar desde Grid, verificar guardado y volver al Dash con esa favorita. | Win32 y almacenamiento. |
| F07 · Lanzamiento | `dash` y `dash-lifetime`: Intro mantiene la barrera del build ordinario. `dash-launch` y `dash-launch-stale`: banco con despacho simulado y ejercicio de las barreras de identidad y permiso. | Pruebas dirigidas. Las autoridades de 06.2 y D254 conservan sus condiciones. |
| F08 · Reordenamiento | `dash-edit`: arrastre, Escape, soltar fuera, Ctrl+flechas, orden en Grid y tras reiniciar. | Win32, puntero, teclado y almacenamiento. |
| F09 · ES/EN, foco y selección | `dash-remove`: nombre UIA y foco de botón, clic en inglés, navegación con Tab e Intro en español. | Lectura UIA. Narrador físico queda pendiente. |
| F10 · Multimonitor | `dash-remove`: se mantienen ambos hosts tras activar la acción en el host de entrada. | Dos hosts en G16. El recorrido físico queda pendiente. |
| F11 · Destino obsoleto | `dash-remove`: reenvío de orden nativa tras retirada y tras nueva generación por recarga de Grid. La otra favorita se conserva. `dash-stale` y `dash-organization-blocked` cubren degradación. | Rechazo observable y correlación en el código. |
| F12 · Iconos y layout | `dash`, `dash-edit` y `dash-remove`: iconos, geometría, centrado y separación. Se conserva el dibujo transparente de 08.1-R. | Geometría automatizada. Contraste y transparencia física quedan pendientes. |

## Reproducción

```powershell
cmake -S . -B out/phase082 -G 'Visual Studio 17 2022' -A x64
foreach ($config in 'Release','Debug') {
    cmake --build out/phase082 --config $config --target gwinnome gwinnome-activation-check gwin-core-native-tests
    ctest --test-dir out/phase082 -C $config -R '^(companion\.windows\.dash($|-)|catalog\.windows\.(ui|organization)$)' --output-on-failure
}
& .\out\phase082\app\Release\gwinnome.exe --es --overview
```

El recorrido físico de la nueva funcionalidad queda preparado en [la guía G16](PHASE_08_02_DASH_MANUAL.md). La siguiente puerta de calificación nativa es independiente del Dash. Se recomienda resolver primero C01–C03 por lectura y cotejo con Task View en la build exacta, bajo aprobación y revisión específicas. [Plan y recuperación](PHASE_08_02_PLAN.md) · [ADR 0031 Proposed](../adr/0031-native-workspace-capability-qualification.md)
