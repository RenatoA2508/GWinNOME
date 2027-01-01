# 08.2-A · Guía física G16

## Dash · alrededor de un minuto

```powershell
& .\out\phase082a-right\app\Release\gwinnome.exe --es --overview
```

1. Selecciona una favorita con clic izquierdo. Debe quedar seleccionada con el Dash visible. Haz clic derecho en **otra** favorita. El menú **Quitar de favoritos** debe anclarse a esa segunda favorita. Pulsa Escape, vuelve a abrirlo con clic derecho y pulsa fuera dentro de Activities. Comprueba que ambas favoritas y los dos hosts siguen visibles.
2. Haz clic derecho sobre esa segunda favorita y activa **Quitar de favoritos**. Comprueba que desaparece únicamente esa app. Búscala en **Aplicaciones** y vuelve a marcarla. Si cambió de posición, restáurala con arrastre izquierdo o Ctrl+flecha. Revisa el centrado y la transparencia de los iconos.
3. Con foco en el icono, comprueba el menú con Shift+F10 o la tecla Menú. Para el rótulo inglés, usa `--en` y verifica **Remove from favorites**. Si ya tienes activo el lanzamiento acreditado de 06.2/D254 para una favorita, comprueba que su doble clic sigue la ruta de lanzamiento y que el menú no se abre. En el build ordinario se conserva el bloqueo de lanzamiento.

## Topología · piloto D301

Iniciar sesión localmente en **GWinLab** en G16, con Explorer y DWM activos. El Release se copió a Documentos públicos de G16 y se verificó contra el ejecutable compilado. En PowerShell estándar:

```powershell
$D301 = 'C:\Users\Public\Documents\GWinNOME-08.2A-D301\gwinnome.exe'
$Expected = '8dfdc2e62c38b2dd10908af7abb13bf6bc9b4319c1cc8ecadc1b2f171b0f1e73'
function Read-GWinTopology {
    if ((Get-FileHash -LiteralPath $D301 -Algorithm SHA256).Hash -ne $Expected) { throw 'El Release D301 no coincide' }
    $log = Join-Path $env:TEMP ('gwinnome-d301-' + [Guid]::NewGuid().ToString('N') + '.log')
    $run = Start-Process -FilePath $D301 -ArgumentList '--experimental-workspace-topology' -WindowStyle Hidden -Wait -PassThru -RedirectStandardOutput $log
    Get-Content -LiteralPath $log
    "exit=$($run.ExitCode)"
}
Read-GWinTopology
```

1. Abre Task View con Win+Tab. Anota el número, orden y posición activa. Cierra Task View y ejecuta el bloque. Compara `desktop_count` y la posición de `active=1`.
2. Cambia manualmente a otro escritorio desde Task View. Ejecuta `Read-GWinTopology` y comprueba que el mismo conjunto ordenado de seudónimos sigue presente y que cambia solo la posición activa. Para acreditar todos los puestos de A04, visita manualmente cualquier posición todavía sin cotejar.
3. Crea un escritorio de prueba desde Task View. Repite la lectura y confirma que aparece un seudónimo nuevo en su posición. Elimina exclusivamente ese escritorio con Task View y confirma su desaparición con una última lectura. Restituye el escritorio inicial manualmente. La enumeración deja la ocupación indeterminada.

El estado 0 con `valid=1` indica una lectura coherente. 6 indica compilación o revisión sin contrato, 7 entorno no autorizado o revocado, 8 plazo vencido, 9 datos inválidos, 10 fallo de transporte y 11 error de adquisición. Ante cualquier fallo, detén el recorrido y verifica Explorer, DWM y Task View. Para recuperar una instancia propia que no salga, inicia el supervisor con `-PassThru` sin `-Wait` y termina solo esa instancia desde el Administrador de tareas. Su Job Object retira al hijo. Registra diferencias, conteos y tiempos saneados. [A01–A12](PHASE_08_02_A_VALIDATION.md) · [D300 y auditoría D301](PHASE_08_02_A_D300_D301.md)
