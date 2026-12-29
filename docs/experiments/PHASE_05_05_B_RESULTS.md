# 05.5-B · validación de la frontera de activación

[Mandato de Renato](PHASE_05_05_B_OWNER_MANDATE.md) · [Cierre de 05.5-A y D168](PHASE_05_05_A_CLOSURE.md) · [Matriz de Fase 05](PHASE_05_CONSOLIDATION.md) · [Guía física](PHASE_05_05_B_MANUAL.md).

## Entorno y método

ASUS ROG Strix G16 G614PM, Windows 11 x64 26300.10251, corriente alterna, consola local estándar con Explorer y DWM, SDK 10.0.26100.0 y MSVC 19.44.35230. Revisión de implementación `85fbbaa8485b5c7f2160f3582ca417f2e7fcae19`. La compilación local se configuró con el SHA-256 de los bytes del UUID del sistema. El identificador y el valor de enlace se conservan fuera de Git. La compilación sin el valor de enlace deniega capacidad de piloto por ámbito.

El ejecutable separado de comprobación compila la misma ruta integrada, con un retorno controlado en el punto de efecto. La comprobación de importaciones en Release distingue una referencia a `SetForegroundWindow` en el ejecutable operativo y cero en el banco. Los casos de efectos negativos exigen cero solicitudes aun a ese sustituto. Cuando el primer plano del banco depende de Windows, una prueba sustituye sólo el requisito de host propio para alcanzar oráculos posteriores. Un caso independiente conserva el rechazo de primer plano real incompatible. Las regresiones nativas usan el ejecutable operativo y carecen de un gesto de activación.

## Oráculos dirigidos

| Oráculo | Observación en Windows Release y Debug |
|---|---|
| Emisión, revalidación inmediata, consumo y replay | `deny` emite y consume antes de una única solicitud controlada. Un segundo consumo del mismo permiso se rechaza. `expiry` y el portable `pilot-lifetime` comprueban el tope de 250 ms. |
| Revocación con permiso vigente, retorno y ausencia de replay | `off` entra por `App::transition` con el payload controlado de la señal de pantalla. Causa `App::barrier`, retira Overview, emite una revocación y consume cero. Tras On el inventario vuelve a activo, Overview queda cerrado y los contadores siguen en un gesto, una emisión y cero solicitudes. |
| Identidad, destrucción y procedencia | `identity` admite una señal de creación sobre el destino pendiente. `destroy` destruye el destino controlado en el proceso de prueba. `origin` presenta una ventana de la misma imagen y clase con su marcador válido, creada por otro job. Cada caso produce cero solicitudes. |
| Foreground, entorno, opt-in y modo seguro | `foreground`, `scope`, `opt-out`, `energy`, `lock` y `safe` comprueban la denegación o retirada. `fixture-recovery` verifica los arranques sin acción autorizada y el rechazo de un comando enviado al botón sin un gesto válido. |
| Escritorio, estado y protección | `desktop` usa el proveedor público sin resultado. `minimized`, `modal` y `protected` alteran sólo el fixture de prueba después de la emisión. `unknown-protection` fuerza esa disposición en el banco. Todos producen cero solicitudes. |
| Evaluación y confirmación | `f8` registra la evaluación, con cero emisiones operativas. `indeterminate` observa aceptación controlada, ausencia de foreground coincidente y fin del intervalo sin segundo intento. |
| Recuperación independiente | `fixture-recovery` comprueba A normal y B maximizada, termina exclusivamente el PID de la instancia de prueba y verifica la salida del hijo, desaparición de los fixtures y Overview y continuidad de Explorer. |

Las 47 pruebas dirigidas incluyen 23 portables, 20 oráculos de activación y cuatro regresiones nativas de Core y Overview por perfil. Ubuntu 24.04 bajo WSL2 con GCC 13.3 ejecutó los 23 casos portables. Se reutilizó Fedora 45 nativo de 05.4 como evidencia histórica.

Al ampliar el diagnóstico se repitieron dos regresiones históricas con el mismo banco contra el control local 05.5-A y la compilación de 05.5-B. Ambas fallaron en ambos perfiles. `overview-displays` quedó en espera de foreground propio con DWM. `overview-interaction` alternó revocación causal esperada ausente y permanencia de una tarjeta genérica de fixture. Seguía presente el fixture histórico de D44 de otra instancia, que comparte la clase visual. Se conservan las ocho salidas y se deja la atribución causal abierta. Los 20 oráculos específicos de 05.5-B pasaron por perfil.

## Medidas y custodia local

Son muestras individuales de los oráculos indicados en los registros finales. En `off` la revalidación medida incluye el retorno de la barrera inyectada. En `deny` el campo de solicitud mide sólo el sustituto del banco y su resolución fue cero en ambas muestras. Los tiempos de la API real quedan sujetos al recorrido físico.

| Medida | Release | Debug |
|---|---:|---:|
| Revalidación en `deny` | 0,772 ms | 1,033 ms |
| Emisión y consumo en `deny` | 100 ns y 0 ns registrados | 1.400 ns y 300 ns |
| Resultado indeterminado en banco | 53,198 ms | 41,620 ms |
| Retirada de Overview en `off` | 10,403 ms | 11,663 ms |
| Recuperación independiente con dos fixtures | 27 ms | 28 ms |

Raíz local ignorada `out/overview055/windows-b/`. Los logs de comparación se llaman `regression-055a-*` y `regression-055b-*`. Los valores de esta tabla son SHA-256 de artefactos y registros, distintos del identificador de la unidad.

| Artefacto | SHA-256 |
|---|---|
| `app/Release/gwinnome.exe` | `FA1E74156CE7888BFC0192613B92ABE0FC84E018C68F96F489862ACDE81A0DE3` |
| `app/Debug/gwinnome.exe` | `98D94F20AECBA6F996BEF3F422417E835E6962429E10E2257240F80F9E95464B` |
| `Release-gate-85fbbaa.log` | `B219D7371F70BE3FB619CDDD7B2BE7D248DD2C9D7322CE0B59B73E481C887B0D` |
| `Debug-gate-85fbbaa.log` | `EDAFB1F84930C11A273F33F2013137F7F9FFB2750FA2EA8F8B7B6A428BB52D59` |
| `piloto-85fbbaa.txt` | `8CB9EF9D095FFDF1A16538BFB87985E7F4BE598D041B8187217FF4CE2D731B71` |

## Piloto físico y decisión

El banco físico Release abrió el Inspector y los dos fixtures, acreditó A normal y B maximizada, y leyó su geometría y escritorio iniciales. Agotó los 90 s esperando el primer gesto reconocido. El registro final muestra `gestures=0 issued=0 consumed=0 requests=0 accepted=0 confirmed=0`. El banco terminó su propia instancia y la comprobación de procesos posterior encontró sólo las instancias históricas. El intento queda **NOT MEASURED** para activación, con cero solicitudes reales. La espera agotada es la causa del código de salida del banco.

El recorrido con gestos físicos queda pendiente para acreditar la llamada real, su retorno, foreground por identidad, retirada, geometría, escritorio, minimización y ausencia de replay en A y B. La [guía](PHASE_05_05_B_MANUAL.md) permite repetir únicamente el recorrido interactivo sobre el Release acreditado. La decisión sobre aceptación de 05.5-B corresponde a la auditoría independiente y a Renato.

## Referencias técnicas consultadas el 29 de diciembre de 2026

- `FixtureActivation::start` y `provenance` en `platform/windows/activation_pilot.cpp` usan asociación al job durante el arranque, Kill-on-close y los handles originales. [UpdateProcThreadAttribute](https://learn.microsoft.com/windows/win32/api/processthreadsapi/nf-processthreadsapi-updateprocthreadattribute) · [Job Objects](https://learn.microsoft.com/en-us/windows/win32/procthread/job-objects).
- `qualified_unit` valida longitud y UUID de tipo 1 antes de comparar el digest local. [GetSystemFirmwareTable](https://learn.microsoft.com/en-us/windows/win32/api/sysinfoapi/nf-sysinfoapi-getsystemfirmwaretable) · [SMBIOS DSP0134 3.9, §7.2.1](https://www.dmtf.org/sites/default/files/standards/documents/DSP0134_3.9.0.pdf#page=35) · [BCryptHash](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcrypthash).
- `OverviewHost::keyboard` acepta la procedencia hardware informada por Windows para la interacción enfocada. La categoría Windows abarca también entrada de herramientas con UIAccess. [GetCurrentInputMessageSource](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getcurrentinputmessagesource) · [INPUT_MESSAGE_ORIGIN_ID](https://learn.microsoft.com/en-us/windows/win32/api/winuser/ne-winuser-input_message_origin_id).
- `State::workspace_job`, `interaction::fixture_desktop` y el STA existente usan pertenencia actual correlacionada. `FixtureActivation::execute` y `read_foreground` separan el retorno y la comprobación por identidad. [Pertenencia actual](https://learn.microsoft.com/en-us/windows/win32/api/shobjidl_core/nf-shobjidl_core-ivirtualdesktopmanager-iswindowoncurrentvirtualdesktop) · [SetForegroundWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setforegroundwindow) · [GetForegroundWindow](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getforegroundwindow) · [IsWindow y reutilización](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-iswindow).
