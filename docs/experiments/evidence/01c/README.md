# 01C · Inventario de evidencia local

13-12-2026 · Windows x64 · [Entorno y dictamen por criterio](../../PHASE_01C_RESULTS.md) · [Protocolo y oráculos](../../PHASE_01C_TEST_PROTOCOL.md). Se incluyen solo derivados revisados. Rutas relativas al repositorio del laboratorio, ignoradas por Git.

| Código | Perfil | Binario | SHA-256 |
|---|---|---|---|
| ae1b182 | Debug | gwin-input-lab.exe | 2F20262EF8FC0A351C27541EA4403ACB6D3364C1FDC0178BD6E8F8AE5FFF4D49 |
| ae1b182 | Debug | input_tests.exe | D441992457C3DFD36949ABC9BF866D0DF0A855696CC0A69CE0B34B9C5FEF9032 |
| ae1b182 | Release | gwin-input-lab.exe | A740A713C643BB72B625E6510C6CE91A8479941CABD67F3562E57D82C2C0C27B |
| ae1b182 | Release | input_tests.exe | 4FCFE5F6F8F26E57E461030F01A30BD67B4B458797349C775CB7A8AD7DE3C52A |
| 4554daa | Debug | gwin-input-lab.exe | AEAA9B3E1E6430DDD5B202D0D4509C31109B34BCCA43372F427F8F8703792A79 |
| 4554daa | Debug | input_tests.exe | F9A8B33F736DCFB6F6C440AD29BBB7586F6FFEF9FC12DD325872D7214A885116 |
| 4554daa | Release | gwin-input-lab.exe | 11B96EC421C40D2B29988DFC345602A0BD846186622EAB7E356FCAC115D66672 |
| 4554daa | Release | input_tests.exe | 06095D9F9E17FE4443B135DE2B6A0371E6A7F3C63C0D964137C4BA55139EA690 |
| b0a44d4 | Debug | gwin-input-lab.exe | D5FA557A08895F42BA31458F26C42ED07AA4183C83099411E2B5D9A55274A337 |
| b0a44d4 | Debug | input_tests.exe | BF03D7D1F56191C6C1F5A1A229580948300461BB78113DD0DED62B4CB6A1F882 |
| b0a44d4 | Release | gwin-input-lab.exe | 1A27DA2F7281C09A9A2F359AFD8EEC6C5E2FABF577F6D56A26391BF5FBC02CB2 |
| b0a44d4 | Release | input_tests.exe | F7386E2001B13A0E9D1BFDA330C4EE49940E0B3303EED1EF0E576C136144D2EB |
| ce5b690 | Release | gwin-input-lab.exe | F55119D3A9B5A33188FACEF32E40DAC4EF5251E234732EB297ED3BD7DB0C77D8 |
| ce5b690 | Release | input_tests.exe | 80EC771FED2A7A1C0BD5BDF4442443221C32B49A1BF79A7926051B8023FABC4C |
| ce5b690 | Debug | gwin-input-lab.exe | 7E8A642E9EAF70F6AB9CDD6896EE442920C8ACFF0037B894076CDB5C3FB3B191 |
| ce5b690 | Debug | input_tests.exe | 963C417832A9F6600D87F97DCEF7E6DEDE20AD92BD2566377569649DA0419B31 |

- `out/01c` contiene los registros de compilación inicial build1.txt y corregida build2.txt. initial.csv, fixed.csv y live.csv identifican respectivamente las tres primeras revisiones de la tabla. Los binarios en experiments/01c/{Release,Debug} dentro de esa carpeta corresponden al último par.
- `ae1b1820f8e31e08db0b6f1327fb24790551cc7a`. release.txt y debug.txt, primer C06_native interrumpido y diagnóstico cdb.txt sobre Debug. Las versiones iniciales de esa prueba incluían los ciclos antes de crear el proveedor. El fallo y el diagnóstico volvieron necesario aislar ambos. Las salidas interrumpidas no acreditan resultados parciales ni se agregan a la serie de 30.
- `4554daa26ad08a3bdda1dfe7fddfa221e5accfd6`. build-{Release,Debug}-fixed.txt y test-{Release,Debug}-fixed.txt. C01–C06 tras corrección. Una serie completa de 30 en Release, dos altas por ciclo. Los extremos de recursos pertenecen a input_tests. smoke-7433133a3ec64bcd8acd8adeac98ac4c/commands.csv acredita inicio y salida tras el error de lectura concurrente del recolector.
- `b0a44d45fb11438d6b1529684367c77f98fe129b`. build-{Release,Debug}-live.txt y test-{Release,Debug}-live.txt, revisión del acceso compartido y de los tiempos de barrera. Repetición selectiva C01/C03/C04 de Release y C01/C03 de Debug. Mismos binarios que en el manifiesto del asistente.
- `out/01c-lab/f3f13d4d92cf4ce281011d8f7c920670`. HEAD limpio `0ce61d64a1ec23ff87fe856ff46e531db3567a6b`, Release predeterminado, sesión automática. manifest.json identifica hashes, fecha y entorno. session.txt identifica orden, tiempos y relanzamientos. commands.csv por subdirectorio C01 (seguro EN), C11-1/2 (forzados), C11-3 (relanzado), C12 (reposo). resources.csv muestra las dos lecturas en bytes. CPU en segundos de proceso, separador decimal local.
- `out/01c/ui-*`. Intentos e1c8bd5f y 2d35788b sin patrón UIA utilizable en el cliente. a2cc6c42 contiene los comandos del control programático propio por BM_CLICK y lectura de etiquetas. Origen Panel. No se inyectaron teclas. Dos intentos de cargar proveedores cliente de .NET fallaron antes de iniciar el laboratorio. Las carpetas assistant-unit-* son pruebas de flujo del asistente con sustitutos y quedan excluidas.

## Sesión física interrumpida y mitigación

- La sesión física de 761f03c del 13-12-2026 a las 18:07 locales bajo `out/01c-lab` utilizó los hashes Release de b0a44d4. [Cronología, correlación de filas y limitaciones](../../PHASE_01C_C09_INCIDENT.md). Conservar sus cinco archivos sin editar, incluido el resumen humano original.
- `out/01c-c09-diagnosis` guarda original.csv con los SHA-256 previos, copias de ambos binarios originales en 761f03c, comandos de CDB en stack.txt y símbolos públicos. El volcado queda local fuera de Git. build-, ctest- y hash- por perfil documentan los binarios de la corrección local del 13-12, ahora registrada en ce5b6904b243455a5c97cbd3b5e714f2ecfcc8f5. Excluir mock-* de toda calificación.
- Cada continuación tiene su propio manifiesto con from y, si se indicó, previousSession. Desde el cambio de asistente, summary.csv agrupa observation y manual.csv conserva human. Revisar discrepancias con session.txt y la traza del mismo proceso. No concatenar índices ni contadores de procesos distintos.

## Lectura para futuras sesiones

El laboratorio solo crea commands.csv con `--trace`, en el directorio actual, sin reemplazo, con límite de 4096 filas y aviso de error. Un final faltante indica expediente incompleto o terminación forzada. La fila exit sigue a la liberación normal. Campos t0/t1/t2 en ticks a frecuencia hz solo para comandos. toggle y suspend representan asociaciones configuradas por código virtual, no secuencias introducidas. selected es un índice sintético desde cero. pad 0 SDK insuficiente, 1 apagado, 2 contrato ausente, 3 controlador ausente, 4 reconocedor ausente, 5 sin soporte, 6 hardware ausente/inactivo, 7 disponible, 8 activo, 9 fallo. events cuenta callbacks de puntero sin datos de contacto. subscriptions cuenta altas propias de gestos, wts se registra aparte.

La [sesión guiada](../../PHASE_01C_MANUAL.md) añade manual.csv con intervalos inclusivos de filas de datos desde 1. Correlacionar con physical/commands.csv. extraToggles indica más ejecuciones que la única solicitada, revisar el contexto antes de atribuir duplicación. repeats cuenta repeticiones locales filtradas. Un PASS humano no prueba el número de comandos ni la sesión. Conservar los intervalos vacíos, las discrepancias y los comienzos sin fin. No publicar archivos crudos, rutas, identificadores, datos del escritorio ni configuraciones privadas. D12 sigue vigente.

## Auditoría de la continuación del 17-12-2026

Manifiesto físico limpio de 1e6a6f8, desde C09-direct-abajo-1. Las huellas Release de ce5b690 de la tabla coinciden con ambos binarios. Huellas de los expedientes físicos recalculadas en lectura. El identificador privado de la continuación se resuelve por previousSession y from. [Derivados por intervalo](../../PHASE_01C_FINAL_VALIDATION.md).

| Archivo | SHA-256 original 13-12 | SHA-256 continuación 17-12 |
|---|---|---|
| manifest.json | D9F97144614DDE73D09BDD0C105345928C3F6E1F59035FB3EBE03ED444315F22 | AD39B6E5F920086C6E9CC76C82CED433DA507AA02CFC82093D7D3B20D4FCD8FC |
| session.txt | F61006093D98128E69EA16671AD43D00F0184F762ED90752E83DC6852BFA7DA9 | D173B736B6C03EDF86ED71D35735331F92002F345109283131951A0129A5E011 |
| manual.csv | F76366E66B44074E2C9991553A20EAE308B71754968117770A5A0B3D8D5388DB | E0768C110D23EBEB471FD9930ADEF816668716C4B96F2351F5F5815D14C358C5 |
| summary.csv | 0587AF80666DFC7475E4E5C7B288E0A0647DF5FA89B9CCFE6E4E95CE2BB958C9 | E87389517F1C6C1021D9F92AA1FD7FCC59FC03C551EB4C77C77B588664B02932 |
| physical/commands.csv | 89CAD810C8114833AEF2E81B03029F10A1B4D2E1451A031007F5704F0DA75590 | 53F50ECBDCFE56894FC18C0F43D2856B738F5D723533E00DF866CA93481EB209 |

## Cierre formal

D39–D48 aceptan la matriz consolidada con limitaciones. Las huellas, el FAIL histórico y los ocho REVIEW conservan su registro. El complemento de D46 consta a continuación. [Cierre](../../PHASE_01C_CLOSURE.md) · [Handoff](../../GWinNOME-FASE-01C-HANDOFF.md).

## Complemento Fedora 44 nativo (D46)

17-12-2026 · Fedora 44 Workstation x86_64 · `fedora-release` · `main` limpio en `e67675f20421bc3103e82f2addfd84260becd99c` · 5/5 PASS. [Entorno, comando y resultados por caso](../../PHASE_01C_RESULTS.md#validación-portable-en-fedora-44-nativo).

Las rutas son relativas a la raíz del repositorio. La evidencia original se conserva localmente bajo `out/`.

| Archivo | SHA-256 |
|---|---|
| `out/01c-fedora44/environment.txt` | `30f297c15cbb08ad4abce8e2d7a5f4ece20fe629bccc806b3f219a87cd5a49a8` |
| `out/01c-fedora44/run.log` | `67a1e230191573cd6e69b6bf67c32bfbdb773929c07c011a18fd596c611225af` |
| `out/01c-fedora44/LastTest.log` | `0a337b4a915a7ef915a03222eefc42358bad2f2a39836aae5e95ceab9becab01` |
| `out/fedora-release/experiments/01c/input_tests` | `736e5656ab6c47609b6c214003c5547dae1bd4e660368fdff1a4794dfff77bf8` |
