# 08.2-A · Guía física G16

## Dash · alrededor de un minuto

```powershell
& .\out\phase082a-right\app\Release\gwinnome.exe --es --overview
```

1. Selecciona una favorita con clic izquierdo. Debe quedar seleccionada con el Dash visible. Haz clic derecho en **otra** favorita. El menú **Quitar de favoritos** debe anclarse a esa segunda favorita. Pulsa Escape, vuelve a abrirlo con clic derecho y pulsa fuera dentro de Activities. Comprueba que ambas favoritas y los dos hosts siguen visibles.
2. Haz clic derecho sobre esa segunda favorita y activa **Quitar de favoritos**. Comprueba que desaparece únicamente esa app. Búscala en **Aplicaciones** y vuelve a marcarla. Si cambió de posición, restáurala con arrastre izquierdo o Ctrl+flecha. Revisa el centrado y la transparencia de los iconos.
3. Con foco en el icono, comprueba el menú con Shift+F10 o la tecla Menú. Para el rótulo inglés, usa `--en` y verifica **Remove from favorites**. Si ya tienes activo el lanzamiento acreditado de 06.2/D254 para una favorita, comprueba que su doble clic sigue la ruta de lanzamiento y que el menú no se abre. En el build ordinario se conserva el bloqueo de lanzamiento.

## Topología · comprobación disponible y ensayo condicionado

```powershell
$exe = (Resolve-Path .\out\phase082a\app\Release\gwinnome.exe).Path
$probe = Start-Process -FilePath $exe -ArgumentList '--experimental-workspace-topology' `
    -RedirectStandardOutput .\out\phase082a\g16-admission-manual.log -PassThru -Wait -WindowStyle Hidden
$probe.ExitCode
Get-Content .\out\phase082a\g16-admission-manual.log
```

El estado 6 indica contrato sin calificar. Se puede comprobar continuidad abriendo Task View manualmente, con el proceso experimental ya retirado. El comando con registro vacío no genera snapshots. Para recuperación de una invocación propia bloqueada, usar la instancia de proceso obtenida al iniciar el supervisor con `-PassThru` sin `-Wait`. Terminar exclusivamente esa instancia y comprobar que su Job Object retiró al hijo y que Explorer, DWM y Task View siguen disponibles.

Cuando existan ambas revisiones y una build con lector acreditado, usar sesión estándar de prueba, Explorer y DWM activos, Top Bar sin reserva y ventanas de prueba sin contenido sensible. Anotar en Task View número, orden y escritorio inicial. Comparar una lectura válida con la pantalla. Cambiar manualmente de escritorio y, si Windows lo permite, reordenarlos. Crear un escritorio vacío de prueba y eliminar solo ese escritorio desde Task View. Hacer una lectura explícita tras cada cambio, comparando identidades saneadas y actual. Restituir manualmente orden y escritorio inicial. Si cambia Explorer, caduca el contexto o hay un fallo, detener el ensayo y comprobar Task View antes de otra invocación. Registrar únicamente diferencias, conteos y tiempos saneados. [A01–A12](PHASE_08_02_A_VALIDATION.md) · [Puerta de ABI](PHASE_08_02_A_CONTRACTS.md)
