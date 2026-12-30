# G16 · recorrido supervisado 06.2-D

Usa la sesión local estándar en la G16 con Explorer. Desde la raíz del repositorio, en PowerShell:

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase062d/verified').Path
$log = Join-Path $build ('06-02-d-physical-' + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ') + '.log')
& "$build/tests/Release/gwin-core-native-tests.exe" package-physical "$build/app/Release/gwinnome.exe" 2>&1 |
    Tee-Object -FilePath $log
```

1. Abre **Actividades → Aplicaciones**. Selecciona Edge con la búsqueda y usa **Abrir**. Para probar Inicio empaquetado, usa Calculadora o Paint. Si una ventana cubre la cuadrícula, devuelve el foco a GWinNOME antes del siguiente gesto.
2. Busca **Word**. Si la tarjeta anuncia que es compatible, dale el foco y pulsa **F9** para autorizarla en esta visita. A continuación usa Enter o **Abrir**. La aprobación por sí sola conserva el contador de solicitudes. El registro guarda el despacho y su resultado.
3. Si deseas aprobar un nuevo destino empaquetado para el recorrido, busca **Reloj**. Confirma la tarjeta compatible con **F9** y realiza una sola apertura con doble clic. Pulsa F9 nuevamente en la tarjeta para comprobar la retirada. F5 y el cierre de la cuadrícula retiran las aprobaciones de revisión.
4. Busca **VS Code** y comprueba que permite selección sin apertura en la instalación evaluada. Enter en el campo de búsqueda selecciona. Escape vuelve a Actividades y otro Escape regresa al Inspector. Cierra el Inspector con X.

Si GWinNOME se bloquea, usa otra consola de PowerShell. Sustituye `1234` por el `inspector_pid` impreso por el banco y comprueba el nombre y la ruta antes de terminar ese proceso. El registro distinguirá esta recuperación del cierre normal.

```powershell
$inspectorId = 1234
$inspector = Get-Process -Id $inspectorId
if ($inspector.Path -eq (Resolve-Path -LiteralPath 'out/phase062d/verified/app/Release/gwinnome.exe').Path) {
    Stop-Process -InputObject $inspector
}
```

El modo experimental directo se inicia con `.\out\phase062d\verified\app\Release\gwinnome.exe --es --experimental-application-launch`.
