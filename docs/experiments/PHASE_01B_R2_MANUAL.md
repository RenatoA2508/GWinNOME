# 01B-R2 · Validación física del propietario

Usar la revisión de medición **26ed340e10f6c5db0e44e9ba003ee162b6bcbe5d** en Windows 11 x64 interactivo sin elevar, compilación Release de [la guía](../WINDOWS_DEVELOPMENT.md#01b-r2). La plantilla tiene una fila por escenario y repetición. Marcar solo las filas ejecutadas y consolidar las hojas sin conservar duplicados vacíos. Registrar SHA-256 de ambos ejecutables, build y UBR, versión de aplicación, energía, pantallas, DPI, refresco y limitaciones. Sesión desbloqueada salvo el caso de sesión. Sin otros fixtures ni mediciones de recursos simultáneas. Trabajar con ventanas de ensayo vacías. No cerrar ni modificar documentos personales. No abrir un aviso de elevación para probar permisos.

## Preparar una ejecución

Desde la raíz en PowerShell x64, una carpeta nueva por prueba. Elegir A o B, idioma, orden y repetición antes de lanzar el bloque. Para transiciones programadas cambiar mixed por lifecycle. El segundo termina tras ocho segundos aproximadamente.

```powershell
$bin = (Resolve-Path .\out\01b-r2-Release\bin).Path
$mode='A'
$lang='es'
$fixtureFirst=$false
$workload='mixed'
$case=Join-Path (Resolve-Path .\out) ("physical-"+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $case
Copy-Item docs/experiments/evidence/01b/r2/manual.csv $case
Get-FileHash "$bin\gwin-window-*.exe"
$health=if ($mode -eq 'B') { '--health 5' } else { '' }
function Start-PhysicalObserver([string]$Name) {
    Start-Process "$bin\gwin-window-observer.exe" -PassThru -ArgumentList "--$lang $health --audit --log ""$case\$Name.csv"""
}
function Start-PhysicalFixture {
    Start-Process "$bin\gwin-window-fixture.exe" -PassThru -ArgumentList "--mode $workload --count 8 --seconds 180 --log ""$case\fixture.csv"""
}
if ($fixtureFirst) {
    $f=Start-PhysicalFixture
    Start-Sleep -Seconds 1
    $o=Start-PhysicalObserver observer
} else {
    $o=Start-PhysicalObserver observer
    Start-Sleep -Seconds 1
    $f=Start-PhysicalFixture
}
```

## Hoja de acciones

Tres repeticiones **por modo** salvo la extensión de aplicaciones indicada abajo. Dejar al menos un segundo entre acciones. Anotar hora relativa y secuencia de versión, estado previo, primera publicación posterior y primera auditoría tras 500 ms estables. Si hay otro cambio antes, marcar el punto no evaluable. Tomar otro control a 6 s. En B comprobar el plazo de salud y distinguir recuperación tardía. Reservar F5 hasta registrar el resultado reactivo.

1. B01–B03. Probar ambos órdenes de arranque. Esperar ocho filas distintas. Al terminar las fuentes confirmar ausencia en auditoría. No contar #0 como fuente. Un guion indica ausencia y ? un campo incierto.
2. B06. Con Alt+Tab alternar #1, monitor, otra fuente y monitor. La cabecera debe indicar el primer plano efectivo y el asterisco debe acompañar la fila correcta. Comprobar explícitamente ownForeground=1 en CSV. Un NULL transitorio queda desconocido.
3. B04, B05, B07 y B09. Arrastrar #1, cambiar ancho y alto manualmente y soltar. Minimizar, restaurar, maximizar y restaurar. Verificar mismo ID y generación, estado y geometría final por acción. Ejecutar además lifecycle para ocultar y mostrar sin retirar la fila.
4. B08 y B10. Identificar #2 estática, #3 oculta, #4 minimizada, #5 maximizada, #6 propiedad de #1, #7 diálogo y #8 herramienta. Revisar propietario, exclusión y visibilidad de dependientes. Documentar cloak natural solo si se observa. No cambiar escritorios ni protecciones para provocarlo.
5. Extender B02–B07, B09 y B10 una vez por modo en Explorador de archivos, Bloc de notas, Configuración, Windows Terminal, navegador disponible y Administrador de tareas estándar. Abrir una instancia de laboratorio vacía, seguir el ID al alternar, mover, cambiar tamaño, minimizar, maximizar, restaurar, revisar diálogo inocuo si existe y cerrar únicamente lo abierto en esta prueba. Anotar delegación, operación no disponible o permisos denegados. La sonda pasiva opcional de la guía deja PID y HWND efímeros en la línea de comandos local. Omitir si se registran comandos sensibles.
6. B17 y B18. Bloquear y desbloquear la propia sesión en un momento seguro. Confirmar suspensión, recuperación con sesión nueva e inventario reconstruido. No registrar la pantalla de seguridad. Comprobar cierre normal con Esc sobre el monitor, hooks=0 y wts=0 en stop. En otro lanzamiento con el fixture activo terminar únicamente la instancia creada en el bloque y relanzar como sigue.

```powershell
if (!$o.HasExited -and !$f.HasExited) {
    $o.Kill()
    $o.WaitForExit()
    $o=Start-PhysicalObserver restart
}
```

7. Comprobar las mismas fuentes tras relanzar y apertura de Inicio, barra de tareas, escritorio y Alt+Tab. No reiniciar Explorer. En inglés y español recorrer el control con flechas, Inicio, Fin, Ctrl+Inicio, F5 y Esc. Verificar foco y lectura con Narrador, caracteres, etiquetas, scroll y salida sin ratón. Restaurar el estado previo de Narrador. No inferir accesibilidad a partir del código de salida.
8. En caso de fallo anotar el paso y el resultado antes de actualizar. Conservar incluso intentos interrumpidos. Detener con Esc en la ventana de prueba o esperar su cierre. Si se bloquea, terminar solo el objeto Process recién creado y verificado. No intervenir sobre ventanas externas. Repetir con directorio nuevo y motivos explícitos.

Guardar bajo out todos los CSV de la carpeta, incluidos events, states, audit, cost, fixture, stop y restart cuando exista. Completar [manual.csv](evidence/01b/r2/manual.csv) con referencia local relativa y sin títulos, rutas privadas, capturas, identificadores nativos ni contenido. Entregar al revisor solo esa hoja anonimizada, versión, hashes, entorno, incidencias, casos no medidos y contadores revisados. El propietario conserva la decisión de aceptación.
