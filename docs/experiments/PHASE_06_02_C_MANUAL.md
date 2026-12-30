# G16 · recorrido supervisado de apertura integrada

Usa la G16 acreditada con sesión local estándar y Explorer. Mantén las aplicaciones que ya tengas abiertas. Desde la raíz del repositorio, en PowerShell:

```powershell
$build = (Resolve-Path -LiteralPath 'out/phase062c').Path
$log = Join-Path $build ('06-02-c-physical-' + [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ') + '.log')
& "$build/tests/Release/gwin-core-native-tests.exe" package-physical "$build/app/Release/gwinnome.exe" 2>&1 |
    Tee-Object -FilePath $log
```

1. En el Inspector del PID indicado, abre **Actividades → Aplicaciones**. Busca **Edge** y usa **Abrir**.
2. Busca **Bloc de notas** o `notepad`, **Calculadora** o `calc`, y **Paint**. Abre los candidatos que la cuadrícula muestra habilitados. Prueba Enter desde una tarjeta enfocada y doble clic en otra, con un gesto por solicitud. Enter en el campo de búsqueda selecciona.
3. Si una aplicación ya estaba abierta, devuelve el foco a la cuadrícula de GWinNOME antes de solicitar la apertura y observa el resultado. Windows decide si reutiliza un proceso o presenta otra ventana. Un retorno satisfactorio puede dejar el efecto sin confirmar.
4. Busca **VS Code** y comprueba que conserva la selección sin apertura en la instalación por usuario evaluada.
5. Usa Escape para volver a Actividades y otra vez para regresar al Inspector. Cierra el Inspector con X. El banco conserva sus registros de despacho, retorno, identidad de proceso y salida.

Para iniciar sin el banco usa `.\out\phase062c\app\Release\gwinnome.exe --es --experimental-application-launch`. Si se bloquea, recupera únicamente el PID del Inspector indicado por el banco. Las aplicaciones abiertas conservan su cierre habitual. Si una instalación cambia, usa F5 para solicitar una nueva resolución.
