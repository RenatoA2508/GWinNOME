# 01C · Sesión del propietario

## Procedimiento histórico de continuación

La continuación ya terminó. Para la revisión actual, consulta la [auditoría](PHASE_01C_FINAL_VALIDATION.md). Los pasos siguientes documentan el procedimiento utilizado.

Cierra cualquier instancia anterior del laboratorio. Abre PowerShell x64 sin elevar en la raíz del repositorio y ejecuta una sola vez este comando.

```powershell
.\scripts\Invoke-GWinNOME01CLab.ps1 -Desde C09-direct-abajo-1
```

Para vincular los expedientes, puedes añadir `-SesionAnterior` seguido del nombre de 32 caracteres hexadecimales de la carpeta anterior bajo `out/01c-lab`. El asistente crea otra carpeta y registra la referencia en manifest.json. Conserva ambas carpetas por separado. Sin `-Desde` comenzaría el plan completo. Para continuar, omite `-Automated` y `-IncludeAutomated`. No hay que repetir C07, C08, los cinco intentos hacia arriba, las terminaciones forzadas ni el reposo.

1. Comprueba en el panel que los dos atajos figuran activos. Si hay conflicto, elige otra combinación y pulsa Aplicar en esa fila. Marca **Tres dedos con foco en la lista**, pulsa **Abrir selección** y vuelve con Alt+Tab a la consola. Escribe **SI** cuando lo pida.
2. Vuelve a **GWinNOME | Selección**. Haz un solo deslizamiento hacia abajo con tres dedos y suelta al llegar al 100 % en valor absoluto. La selección debe retroceder un lugar. Desde el elemento 1 pasa al 5.
3. Vuelve a la consola y responde con una letra. P indica correcto, F fallo y detener, O que no lo viste, M sin medir, A que no aplica y X detener. Si no pudiste observarlo, responde O sin repetir. Espera al siguiente aviso.
4. Sigue los intentos guiados hacia abajo, izquierda y derecha. En el quinto de cada dirección cambia de ventana mientras mueves los dedos y comprueba que el laboratorio sigue abierto sin acciones tardías. **Si vuelve a cerrarse, detente y conserva la carpeta nueva.** Consulta el [diagnóstico](PHASE_01C_C09_INCIDENT.md) antes de continuar.

### Pasos posteriores

- Tras comprobar el comportamiento en segundo plano, desmarca Tres dedos. Para la vía de Windows ve a Configuración → Bluetooth y dispositivos → Panel táctil → Gestos avanzados → tres dedos hacia arriba. Si falta el método abreviado personalizado responde AUSENTE. Si no puedes garantizar la restauración, omite la prueba. Guarda en privado la acción y combinación exactas antes de cualquier cambio. Solo tú puedes asignar temporalmente el atajo activo de Mostrar. Sigue los cinco avisos. El origen físico de Hotkey es indeterminado.
- **Restaura la acción y combinación originales incluso si el programa se cierra.** Abre de nuevo Configuración, comprueba el efecto del gesto y solo entonces escribe RESTAURADO. Si la restauración falla, detente. La reasignación puede sobrevivir al proceso.
- En C10 prueba ambos idiomas y distingue lo que Narrador dice al abrir de lo que lees al navegar. Devuélvelo a su estado anterior. En C11 guarda el trabajo. Solo tú inicias un bloqueo y una suspensión de Windows cuando estés listo. Deja abierto el panel y cierra la lista para el cierre normal guiado.
- Conserva session.txt, manifest.json, manual.csv, summary.csv y physical/commands.csv. La respuesta `human` se guarda por separado de `observation`. REVIEW solicita revisar la traza e INCOMPLETE indica interrupción. El asistente comprueba el proceso al recibir respuestas y entre pasos. Un cierre puede detectarse después del error. Ningún recuento del resumen acredita por sí solo una prueba. No compartas originales ni preferencias privadas.

### Si necesitas continuar desde otro punto

Usa el primer intento pendiente como valor de `-Desde`. Busca la marca START sin END o el último resultado en session.txt. Revisa antes las salidas inesperadas. Si cambiaste un gesto de Windows, restáuralo antes de relanzar.

| Parte | Identificadores válidos |
|---|---|
| Gestos directos | `C09-direct-abajo-1` a `C09-direct-abajo-5`. Sustituye abajo por izquierda o derecha según corresponda. |
| Windows | `C09-background`, `C09-native-up-1` a `C09-native-up-5` |
| Accesibilidad | `C10-ES`, `C10-ES-auto`, `C10-ES-navigation` y sus equivalentes con EN |
| Recuperación | `C11-manual`, `C11-lock`, `C11-sleep`, `C11-native` |

## Recuperación independiente

Escape cancela el gesto activo o cierra la lista. Alt+Tab permite volver al panel. Ctrl+Shift+F10, si está activo, oculta y suspende. Usa Reactivar en el panel. Para salir pulsa Salir, la X o Alt+F4 sobre el panel. Si no responde, abre el Administrador de tareas con Ctrl+Shift+Esc y finaliza solo gwin-input-lab.exe. Restaura primero cualquier gesto modificado en Configuración. Comprueba Inicio, escritura y cambio de aplicación. Para recuperar solo la vía local sin iniciar otra sesión guiada, usa el modo seguro.

```powershell
.\out\01c\experiments\01c\Release\gwin-input-lab.exe --safe-mode --es
```

## Fedora 44 nativo

En un árbol con el mismo código, desde la raíz, una vez. Conserve revisión, compilador, versiones y salida. WSL no acredita este equipo.

```bash
git rev-parse HEAD && git status --short
c++ --version && cmake --version && ctest --version
cmake --preset fedora-release && cmake --build --preset fedora-release --target input_tests && ctest --preset fedora-release -R '^input\.' --no-tests=error
```
