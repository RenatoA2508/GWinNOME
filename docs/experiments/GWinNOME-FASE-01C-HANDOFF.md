# GWinNOME · Handoff de la Fase 01C

**ACCEPTED WITH LIMITATIONS.** Renato aprobó D39–D48 el 17 de diciembre de 2026. El [cierre formal](PHASE_01C_CLOSURE.md) conserva la matriz definitiva con cuatro PASS y ocho PASS WITH LIMITATIONS. El [registro de decisiones D29–D48](PHASE_01C_OWNER_APPROVAL.md) contiene el mandato original y la aprobación de cierre.

## Arquitectura experimental y contexto

D29–D38 definieron un laboratorio independiente con C++20, Win32, CMake y CTest. Registra atajos configurables con RegisterHotKey, WM_HOTKEY, MOD_NOREPEAT y UnregisterHotKey. Mantiene un proceso con escritor único y bucle de mensajes. El proveedor opcional usa C++/WinRT en el selector propio con foco, detector de capacidad, generaciones y revocación explícita por interacción. La asignación manual de Windows ofrece una alternativa global discreta. D39–D45 aceptan los resultados de atajos, gestos, precisión parcial, accesibilidad, recuperación y rendimiento. D46 difiere Fedora, D47 acepta el ADR y D48 cierra el experimento.

01A aportó miniaturas nativas y cerró con excepciones. 01B aportó observación de ventanas de solo lectura y cerró con limitaciones. 01C valida entrada dentro de su laboratorio aislado. [Cierre 01A](PHASE_01A_CLOSURE.md) · [Cierre 01B](PHASE_01B_CLOSURE.md) · [ADR 0017 experimental](../adr/0017-keyboard-gestures.md).

## Revisiones y evidencia

Implementación ae1b182. Correcciones 4554daa, b0a44d4 y ce5b690. Control automático histórico en 0ce61d6, sesión interrumpida en 761f03c, continuación en 1e6a6f8 y auditoría en ed5f31d28f4168334b16f6162996b9771d89a657. Para localizar el commit de cierre usa `git log -1 --diff-filter=A -- docs/experiments/PHASE_01C_CLOSURE.md`.

La continuación registró 31 respuestas humanas positivas, 23 PASS, ocho REVIEW y cero INCOMPLETE. La mitigación superó tres pérdidas de foco en el equipo ensayado. C09 conserva el FAIL histórico en InputHost.dll. La atribución física de comandos sigue limitada. La alternativa nativa depende de una asignación voluntaria. La restauración de Vista de tareas fue confirmada por el propietario. UIA tiene cobertura parcial y parte de la evidencia de accesibilidad es humana. [Auditoría](PHASE_01C_FINAL_VALIDATION.md) · [Incidente](PHASE_01C_C09_INCIDENT.md) · [Inventario](evidence/01c/README.md).

D44 exige validar la barrera interna durante Modern Standby antes de usar estos mecanismos en operaciones sobre ventanas reales. El cierre observó recuperación posterior a la suspensión y limpieza normal. El rendimiento aceptado corresponde a muestras históricas y el reposo tras utilizar el controlador retenido queda sin medir. [Riesgos](../RISKS.md) · [Resultados](PHASE_01C_RESULTS.md).

## Complemento Fedora 44 nativo

D46 difiere la ejecución hasta que el propietario disponga de Fedora 44 nativo. Desde la raíz de un checkout que contenga el código 01C auditado, registra revisión, estado, distribución y versiones junto con la salida.

```bash
git rev-parse HEAD
git status --short
cat /etc/os-release
c++ --version
cmake --version
ctest --version

cmake --preset fedora-release &&
cmake --build --preset fedora-release --target input_tests &&
ctest --preset fedora-release -R '^input\.' --no-tests=error
```

Con BUILD_TESTING activo, `experiments/01c/CMakeLists.txt` registra cinco pruebas portables: `input.C01`, `input.C02`, `input.C03`, `input.C05` e `input.C06`. `input.C04`, `input.C06_native` e `input.C06_provider` pertenecen a la rama WIN32. El resultado de Windows, WSL u otro entorno queda fuera de la validación nativa acordada.

Incorpora la ejecución como complemento documental de 01C. Registra revisión exacta, estado del checkout, versiones, comando y resultado de cada prueba. Conserva la salida original localmente y enlaza el complemento desde el inventario. Comunica cualquier fallo y preserva el dictamen histórico de cierre.

## Lecciones metodológicas

- Priorizar funcionalidades útiles y evitar optimizaciones prematuras.
- Automatizar las comprobaciones repetitivas cuando sea viable y reservar las pruebas humanas para condiciones que las requieran.
- Agrupar las validaciones manuales relacionadas con instrucciones comprensibles, breves y orientadas a resultados.
- Proponer validaciones compactas y proporcionales al riesgo, con los controles críticos de seguridad, estabilidad y recuperación.

Estas preferencias orientan planes futuros. Los protocolos aprobados conservan su vigencia y los controles de seguridad se evalúan según el riesgo de cada fase.

## Siguiente fase prevista

El [roadmap](../ROADMAP.md) sitúa a continuación **01D — Reversible Explorer Integration**. Para iniciarla, Renato debe emitir una autorización expresa y un prompt independiente.
