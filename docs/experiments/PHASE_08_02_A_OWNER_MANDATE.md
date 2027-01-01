# 08.2-A · Mandato y aprobación de Renato

El 1 de enero de 2027 Renato autorizó expresamente 08.2-A. HEAD, `origin/main` y la rama oficial consultada mediante el conector de GitHub coincidían en `67d58babf701d6f1f086901a2af7f554ad1f9f7f`, con árbol limpio y remoto oficial. Se mantienen D79, D103 y D137.

| Decisión | Alcance aprobado |
|---|---|
| D293 | Implementar 08.2-A. Calificar únicamente C01–C03 de solo lectura en G16 con Windows 11 Pro x64 26300.10251, usuario estándar, Explorer y DWM. Admitir observaciones C05–C06 solo mediante cambios manuales de Renato en Task View y snapshots. |
| D294 | Autorizar un rol experimental explícito, temporal y aislado en un proceso separado del mismo ejecutable. Mantener el proveedor público y el arranque ordinario independientes. |
| D295 | Condicionar toda llamada privada a ADR 0010, contrato exacto y dos revisiones calificadas independientes, correlacionadas con la versión de Shell y la build exacta. Ante carencia de evidencia, bloquear la ejecución privada y continuar el trabajo independiente. |
| D296 | Sustituir el botón de retirada del Dash por un menú contextual nativo compacto de clic izquierdo, con acceso por teclado, cancelación nativa y conservación de Grid, persistencia, transparencia, reordenamiento y límites de lanzamiento. |
| D297 | Conservar D22, D44 y las autoridades previas. Las mutaciones externas, integración privada ordinaria, notificaciones privadas, 08.2-B y fases posteriores requieren autorizaciones propias. Mantener 08.2-A en REVIEW y ADR 0031 Proposed hasta completar la evidencia y obtener aceptación expresa. |

El ensayo usa A01–A12, diagnósticos saneados, recuperación independiente y comparación física voluntaria con Task View. Enumerar un escritorio sin ventanas observadas solo acredita su presencia en la enumeración, con ocupación desconocida. C04 queda pendiente. Los commits se registran localmente en `main`.

## Continuación · D298

Renato sustituye expresamente la apertura del menú mediante clic izquierdo de D296 por **clic derecho**. El clic izquierdo selecciona, el doble clic izquierdo conserva el lanzamiento acreditado y el arrastre izquierdo reordena. Shift+F10 y la tecla Menú conservan el acceso al menú. D293–D297 siguen vigentes en el resto de su alcance. D295 condiciona cualquier lector privado de C01–C03. Se reutiliza la evidencia del supervisor, su recuperación y el rechazo por código 6. 08.2-A permanece en REVIEW y ADR 0031 en Proposed.

Base de esta continuación: `64cc995868719d8e854cbe834a4a2aa32bdea90f`, comprobada en el árbol limpio, en `origin/main` y en GitHub. [Resultados](PHASE_08_02_A_RESULTS.md) · [Expediente ABI](PHASE_08_02_A_CONTRACTS.md)

## Continuación · D299

Renato confirma el funcionamiento correcto del Dash y autoriza su [cierre definitivo](PHASE_08_02_A_DASH_CLOSURE.md). D299 autoriza exclusivamente adquirir el servicio COM candidato, comprobar su interfaz y la procedencia del servidor efectivo y liberar las referencias en el rol de 08.2-A, con usuario estándar en G16 x64 26300.10251 y los componentes del expediente exacto. Se admiten los mecanismos COM documentados para esa cadena y sus diagnósticos. Los métodos privados C01–C03 conservan la puerta D295 con dos revisiones independientes, incluso si la adquisición resulta satisfactoria.

D22, D44, D293–D298 y las demás restricciones mantienen su alcance. La adquisición no autoriza cambios en Windows, otros servicios candidatos, lectura invasiva de Explorer ni integración privada ordinaria. Se conserva 08.2-A en REVIEW y ADR 0031 en Proposed. Base limpia comprobada en Git, `origin/main` y GitHub: `b69c56f3cb5766c81a81e8c64efe41bb5ebae216`.

## Continuación · D300 y D301

Renato autoriza expresamente el diagnóstico temporal COM/RPC de D300 para atribuir el objeto de D299 a una instancia de servidor. Se admiten diagnósticos documentados accesibles con el usuario estándar y configuraciones transitorias. Se conservan la configuración persistente, los privilegios, la integridad de Explorer y los límites de captura.

D301 sustituye **solo para el piloto C01–C03 de 08.2-A** los dos dictámenes externos de D295 por correspondencia exacta de entorno, cotejo reproducible de PE/PDB/IID/NDR, verificación de firmas y slots, adquisición y proxy corroborados, ciclo de vida COM, auditoría técnica ajena a la implementación y ensayo aislado de solo lectura. Se exige contraste posterior con Task View para acreditar la topología. La falta de atribución inequívoca de servidor o apartamento interno se puede evaluar como riesgo residual del piloto si la evidencia restante concuerda. Cualquier contradicción bloquea el ensayo.

La ejecución queda limitada a un entorno desechable que cumpla la build y los componentes exactos de G16, con usuario estándar, GWinLab si satisface las condiciones, recuperación por el supervisor existente y fallback público. C05–C06 se observan por acciones manuales de Renato. D22 y D44 mantienen su alcance. Dash cerrado. 08.2-A permanece REVIEW y ADR 0031 Proposed. La base limpia y oficial verificada en Git y GitHub es `9bbb7a76a6e5d588b64c1c454423e165a7ad1cd6`.
