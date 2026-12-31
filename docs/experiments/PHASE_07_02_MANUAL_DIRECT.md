# 07.2 · Recorrido manual directo en GWinLab

La auditoría independiente comunicada por Renato acredita la reserva de 42 DIP y la restitución exacta de ambos monitores. Los casos siguientes cubren los oráculos críticos pendientes bajo D79, D103 y D137. Cada reserva nueva sirve para ejercer el caso elegido. [Resultados y custodia](PHASE_07_02_RESULTS.md) · [Rescate](PHASE_07_02_RECOVERY.md).

## Preparación y registro

Usar la consola de GWinLab y abrir directamente C:\Users\Public\Documents\GWinNOME-07.2\Semi-R2\gwinnome.exe con --es, sin elevación. Es el Release auditado de 302d79a. Antes del primer caso, dejar abierto el Administrador de tareas con Ctrl+Mayús+Esc y tener disponible **Ejecutar nueva tarea**.

    "C:\Users\Public\Documents\GWinNOME-07.2\Semi-R2\gwinnome.exe" --recover --es

Usar un registro independiente por caso. Anotar la última acción, hora, estado del Inspector, observación y código de rescate cuando aplique. Conservar el diario si aparece una retirada inesperada. Si las áreas útiles no coinciden con la base o se pierde acceso al escritorio nativo, detener los casos y usar el rescate independiente.

### Medición puntual en Windows PowerShell

Pegar una vez en una consola de GWinLab. La lectura reutiliza el ayudante existente y mide únicamente el escritorio y Explorer.

    $kit = 'C:\Users\Public\Documents\GWinNOME-07.2\Semi-R2'
    Add-Type -Path (Join-Path $kit 'PhysicalNative.cs') -ReferencedAssemblies System.Windows.Forms.dll,System.Drawing.dll
    if ([Security.Principal.WindowsIdentity]::GetCurrent().Name.Split('\')[-1] -cne 'GWinLab' -or
        ![PhysicalNative]::ConsoleDesktop()) { throw 'Se requiere la consola activa de GWinLab.' }
    $registros = Join-Path $env:LOCALAPPDATA 'GWinNOME-072-manual'
    New-Item -ItemType Directory -Path $registros -Force | Out-Null
    function Medir-072 {
        $a = [PhysicalNative]::ShellPid()
        $primera = @([PhysicalNative]::Snapshot() | Sort-Object Device)
        Start-Sleep -Milliseconds 300
        $segunda = @([PhysicalNative]::Snapshot() | Sort-Object Device)
        $b = [PhysicalNative]::ShellPid()
        $iguales = ($primera | ConvertTo-Json -Depth 5 -Compress) -ceq ($segunda | ConvertTo-Json -Depth 5 -Compress)
        [pscustomobject]@{ Hora = (Get-Date -Format o); Explorer = $b; Estable = ($a -gt 0 -and $a -eq $b -and $iguales); Monitores = $segunda }
    }

Por caso, iniciar un transcript con un nombre distinto, medir la base con la reserva desactivada y conservar la comparación final. Para la retirada y el rescate, Estable debe ser verdadero y Monitores debe coincidir íntegramente con la base. La geometría acreditada antes de la reserva fue primario (0, 0, 1920, 1032) y secundario (-1920, 0, 0, 1140).

    Start-Transcript -Path (Join-Path $registros ("01-maximo-{0:yyyyMMdd-HHmmss}.txt" -f (Get-Date)))
    $base = Medir-072
    $base | ConvertTo-Json -Depth 6
    # Al terminar el caso:
    $fin = Medir-072
    $fin | ConvertTo-Json -Depth 6
    ($base.Estable -and $fin.Estable -and
        (($base.Monitores | ConvertTo-Json -Depth 5 -Compress) -ceq ($fin.Monitores | ConvertTo-Json -Depth 5 -Compress)))
    Stop-Transcript

## Casos que faltan

1. **Maximización y retirada normal.** El diario de Semi-R2 registró una retirada preventiva `fullscreen`, que agrupa el aviso de Explorer y una lectura ambigua o de cobertura total del primer plano. Aísle las acciones en el siguiente caso. Abra el Bloc de notas en una ventana pequeña, dentro del primario, junto al Inspector. Active **Reservar borde superior**. Cambie al Bloc de notas con un clic y observe la barra antes de maximizar con su botón. Para medir, pegue el bloque siguiente y, en los tres segundos de preparación, vuelva con un clic a la ventana propia. Compruebe Maximizada y que el borde visible superior coincida con el borde útil primario mientras la reserva sigue activa. Después retire con **Retirar reserva** en el Inspector y mida la base. Use Alt+Tab solo en una comprobación separada si queda por aislar ese gesto. Si la barra desaparece antes, anote si ocurrió al hacer clic o al maximizar y preserve el diario antes de otra alta. Si la restitución es incierta, ejecute el rescate de inmediato.

       Start-Sleep -Seconds 3
       $ventana = [PhysicalNative]::GetForegroundWindow()
       [pscustomobject]@{ Hora = (Get-Date -Format o); PID = [PhysicalNative]::Pid($ventana); Maximizada = [PhysicalNative]::IsZoomed($ventana); MarcoVisible = [PhysicalNative]::VisibleRect($ventana); Primario = ([PhysicalNative]::Snapshot() | Where-Object Primary).Work } | ConvertTo-Json -Depth 5

2. **Fullscreen.** Abra Edge en about:blank, en el monitor primario. Con la reserva activa, seleccione esa ventana con un clic y pulse F11. Anote si la barra se retira y Edge cubre el primario. Salga de F11 y mida la restitución y la ausencia de reactivación automática.
3. **Caída.** Con una reserva activa, finalice en Administrador de tareas únicamente el gwinnome.exe de prueba, verificando su PID. Ejecute --recover --es. Registre la salida del propietario, el resultado del rescate y la coincidencia de ambas áreas útiles.
4. **Bloqueo.** Con reserva activa, utilice una segunda consola independiente para suspender únicamente el hilo de la barra propia. Reutilice el ayudante existente cargado arriba. Sustituya 1234 por el PID comprobado. Mientras la consola conserva el handle, ejecute en Administrador de tareas primero --recover --es y, si informa código 4 por el bloqueo previsto, --recover --terminate-owner --es. Confirme únicamente el PID mostrado de esa instancia. Anote que el Inspector responde, la salida del propietario y la restitución. Si el escalamiento se cancela o falla, pulse Intro en la primera consola para liberar el hilo y vuelva al rescate cooperativo. Pase a otro caso solo con la restitución verificada.

       $app = Get-Process -Id 1234
       if ([Security.Principal.WindowsIdentity]::GetCurrent().Name.Split('\')[-1] -cne 'GWinLab' -or
           ![PhysicalNative]::ConsoleDesktop() -or $app.ProcessName -ne 'gwinnome' -or
           $app.SessionId -ne (Get-Process -Id $PID).SessionId -or
           (Get-FileHash -LiteralPath $app.Path).Hash -ne '96EDE92550CE70A823AB511558BCE291930B4315150163C8FA5924E5000D731C') { throw 'Instancia distinta a la auditada en esta sesion.' }
       $barra = [PhysicalNative]::Find($app.Id,'GWinNOME.TopBar',401,$true)
       $pausa = New-Object PhysicalNative+HeldThread -ArgumentList $app,$barra
       try { Read-Host 'Pulse Intro para liberar el hilo tras el rescate o si debe abortar' } finally { $pausa.Dispose() }

5. **Explorer.** Con reserva e icono activos, anote [PhysicalNative]::ShellPid() y reinicie **Explorador de Windows** desde Administrador de tareas en GWinLab. Registre el PID nuevo, la restitución y que la reserva quedara desactivada.
6. **Native Tray.** Conserve por separado la confirmación de **Win+B**, acceso al desbordamiento, menú del icono, estado y apertura del Inspector. Puede observar la reaparición al terminar el caso Explorer sin repetir su reinicio. Retire el icono desde su menú y confirme que desaparece.

Los transcripts quedan en %LOCALAPPDATA%\GWinNOME-072-manual. El diario vigente está en %LOCALAPPDATA%\GWinNOME-07.2-<sesión>.bin. Guarde una copia privada antes de una nueva alta si es necesario distinguir un disparador. Los originales privados permanecen fuera de los ZIP saneados.
