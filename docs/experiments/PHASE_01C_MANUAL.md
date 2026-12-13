# 01C · Sesión del propietario

Desde PowerShell x64 normal en la raíz del repositorio. Use una sola instancia y datos ficticios. Los binarios medidos ya están bajo out. Para probar directamente, elija **uno** de estos comandos y cierre el panel antes de iniciar el asistente.

```powershell
.\out\01c\experiments\01c\Release\gwin-input-lab.exe --es
.\out\01c\experiments\01c\Release\gwin-input-lab.exe --safe-mode --en
```

**Recuperación.** Escape cancela el gesto activo o cierra la lista. Alt+F4 cierra la ventana activa. Para salir use Salir, la X o Alt+F4 sobre el panel. Si pierde el foco, vuelva por Alt+Tab o la barra. Ctrl+Shift+F10, si está activo, oculta y suspende. Reactivar en el panel. Si no responde, Ctrl+Shift+Esc → Administrador de tareas → finalizar solo gwin-input-lab.exe. Relance en modo seguro. Ante interferencia detenga el ensayo y compruebe Inicio, escritura y cambio de aplicación. Si alteró un gesto, restaure primero su valor original en Configuración aunque el programa haya terminado.

## Continuar sin repetir lo ya medido

Prepare un editor vacío, navegador y terminal sin elevar. No ejecute otras instancias del laboratorio. Desde la raíz ejecute una vez lo siguiente.

```powershell
.\scripts\Invoke-GWinNOME01CLab.ps1
```

La sesión predeterminada completa la parte humana C07–C11 y calcula C12 sobre C07. La recuperación automática y el reposo ya se midieron. No agregue `-Automated` (solo controles automáticos) ni `-IncludeAutomated` (ambas partes) para esta continuación. Si faltan binarios, los [comandos de compilación](../WINDOWS_DEVELOPMENT.md#01c) permiten reconstruir sin lanzar las campañas. Conserve el manifiesto del nuevo binario.

1. Cada aviso abre un intervalo. Cambie al contexto solicitado, haga solo lo indicado y regrese a la consola para responder. p PASS, f FAIL y detener, o NOT OBSERVED, m NOT MEASURED, a NOT APPLICABLE, x interrumpir. Un inicio sin fin conserva el intento incompleto. El asistente no verifica por sí solo qué aplicación tenía el foco. No introduzca texto privado.
2. C07. Ctrl+Shift+F9 alterna, F10 con ambos modificadores suspende. Si hay conflicto pruebe F5–F11 con ambos, Aplicar en la fila correspondiente y compruebe el estado efectivo. Un atajo registrado compite con otras aplicaciones. Desactivado lo libera. Inicie cada intento con la lista oculta. Una apertura por aviso, diez desde el panel y diez distribuidas entre las otras tres aplicaciones. Mantenga el primer atajo un segundo. Verifique foco o acceso alternativo. Cierre con Escape, sin usar otra pulsación global. Compruebe escritura ficticia sin ejecutar órdenes. Compare cada respuesta con hotkeyToggles, visible y focus.
3. C08. Pruebe controles nativos y escritura durante y tras suspender. Reactive. C09. Solo si está disponible marque Tres dedos. Abra y enfoque la lista y compruebe el estado activo. Flechas izquierda/arriba retroceden y derecha/abajo avanzan. Para gestos, arriba avanza y abajo retrocede. Observe progreso y selección. El asistente reparte cinco intentos por dirección entre recorrido normal, inversión, cancelación y pérdida de foco. Compare los eventos, comandos y efectos nativos. Sin foco se espera que Windows conserve el gesto. Desmarque la opción antes de la vía nativa.
4. **Antes de cambiar un gesto**, vaya a Configuración → Bluetooth y dispositivos → Panel táctil → Gestos avanzados → tres dedos → arriba. Verifique que exista método abreviado personalizado. Anote en privado el valor exacto y cualquier combinación anterior. Si no puede restaurarlo, omita la prueba. Solo usted puede asignar temporalmente el atajo de apertura que figura activo. Pruebe cinco veces con otra aplicación al frente. La traza indica Hotkey de origen físico indeterminado. Vuelva a la misma ruta, restablezca exactamente la acción y combinación anterior, vuelva a abrir Configuración y compruebe su efecto. Escriba RESTAURADO solo entonces. La reasignación puede sobrevivir al cierre o a un fallo. La aplicación nunca la revierte. Si falta la opción, documente la limitación, use el teclado y deje el gesto sin calificar.
5. C10. Cambie de idioma en el panel. Pruebe Tab y Mayús+Tab, flechas, Enter, Escape, foco y etiquetas en ambos idiomas. Use Narrador si está disponible. Distinga lectura espontánea de navegación explícita. Devuelva Narrador a su estado anterior.
6. C11. Guarde su trabajo. Solo usted inicia Win+L y, por separado, Inicio → Energía → Suspender, una vez cada uno cuando lo solicite el asistente. Puede omitirlos con m. Verifique pausa manual persistente tras desbloquear, reactivación, ausencia de acciones tardías y controles nativos. Si Windows no ofrece suspender, registre a. Deje abierto el panel y cierre la lista para el cierre normal guiado.
7. Conserve la carpeta indicada bajo out/01c-lab. Revise session.txt, manual.csv, summary.csv, manifest.json y physical/commands.csv juntos. Anote aparte anomalías, denegaciones, alternativa de foco o falta de hardware. No comparta originales ni preferencias privadas. Solicite revisión de los [resultados](PHASE_01C_RESULTS.md) antes de aceptar.

## Fedora 44 nativo

En un árbol con el mismo código, desde la raíz, una vez. Conserve revisión, compilador, versiones y salida. WSL no acredita este equipo.

```bash
git rev-parse HEAD && git status --short
c++ --version && cmake --version && ctest --version
cmake --preset fedora-release && cmake --build --preset fedora-release --target input_tests && ctest --preset fedora-release -R '^input\.' --no-tests=error
```
