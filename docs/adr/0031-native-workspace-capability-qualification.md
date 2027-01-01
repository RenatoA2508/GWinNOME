# ADR 0031 · Native Workspace Capability Qualification

**Estado Proposed.** D293–D297 autorizan 08.2-A y el rol temporal. D301 sustituye solo para el piloto C01–C03 los dos dictámenes externos de D295 por un protocolo reproducible con auditoría independiente y ensayo desechable. El contrato único se compila mediante opt-in y se limita a la consola estándar GWinLab de la G16 exacta. [Mandato](../experiments/PHASE_08_02_A_OWNER_MANDATE.md) · [Auditoría](../experiments/PHASE_08_02_A_D300_D301.md)

El cotejo estático de la G16 26300.10251 correlaciona símbolos de implementación y proxy con los IID y slots de C01–C03. D299 confirmó adquisición, identidad y liberación en el cliente MTA y localidad de otro proceso de la misma máquina. D300 recibió denegación de ETW con el token estándar. Atribución de servidor y apartamento interno son limitaciones residuales del piloto auditado. [Expediente de G16](../experiments/PHASE_08_02_A_ABI_G16.md)

D299 autoriza el experimento de adquisición y liberación del servicio candidato, separado de la calificación de los métodos de lectura. Identidad canónica, localidad RPC y atribución del proceso servidor tienen oráculos distintos. [Protocolo y estado](../experiments/PHASE_08_02_A_D299.md)

## Propuesta

Ampliar por capacidades acotadas la arquitectura de ADR 0030. Windows es la autoridad sobre escritorios, orden, activo y pertenencia. Core conserva el escritor único y el proveedor público como ruta base. Activities proyecta topología nativa acreditada cuando haya un snapshot vigente y usa los grupos de 08.1 cuando la capacidad nativa pierde vigencia. La interfaz separa disponibilidad técnica, acreditación y permiso operativo.

Un adaptador opcional se vincularía a una revisión exacta de ABI, build, arquitectura y Shell. Consume y emite valores correlacionados por sesión, proveedor, topología y pertenencia. El primer candidato es lectura de enumeración, identidad, orden y actual. Cualquier señal futura provoca invalidación y relectura. Los objetos COM y callbacks permanecen dentro de su frontera de vida.

## Alternativas y consecuencias

La ruta pública sola conserva una base útil y carece de topología completa. Introducir contratos privados directamente en el STA acreditado ampliaría el riesgo de bloqueo de salida y fallo de ABI. Un rol temporal aislado facilita recuperación del cliente en un piloto, con coste adicional de proceso e IPC y riesgo residual para Explorer. La selección de la frontera de producción depende de evidencia y aprobación. La emulación basada en minimizar ventanas queda descartada por D272.

## Evidencia requerida

Revisión calificada de cada contrato según ADR 0010, corroboración con Task View, caducidad tras cambios de contexto, rechazo de revisiones desconocidas y recuperación independiente. 08.2-A entrega la supervisión temporal con salida acotada y pruebas de valores sintéticos. Quedan pendientes la admisión del primer lector, el contraste físico y la aceptación del ADR. Las operaciones de cambio, creación, eliminación, movimiento y política dinámica requieren sus propias decisiones. [Diseño experimental](../experiments/PHASE_08_02_A_DESIGN.md) · [Matriz, riesgos y primer ensayo](../experiments/PHASE_08_02_PLAN.md)
