# 06.2-A · Controlled Launch Foundation

Mandato expreso de Renato del 30 de diciembre de 2026. Comprende implementación integrada, compilación Release y Debug y validación dirigida en la ASUS ROG Strix G16 G614PM, Windows 11 x64 26300.10251, sesión interactiva estándar con Explorer, Nivel 1 y ES/EN. Main local, sin push ni publicación. D01–D181 mantienen sus alcances.

| Decisión aprobada | Alcance |
|---|---|
| D182 | Incremento integrado y opt-in. Un fixture Win32 propio constituye el único destino inicial. |
| D183 | `ShellExecuteExW`, verbo `open`, ejecutable local con ruta absoluta validada, argumentos vacíos y directorio de trabajo fijo. STA fuera de la interfaz. |
| D184 | Permiso efímero consumible una vez, vinculado al contexto, selección, identidad, destino y gesto. Revalidación y revocación previas al despacho. |
| D185 | Botón nativo **Abrir / Open** como gesto independiente. Enter y doble clic sobre tarjetas conservan la selección local. |
| D186 | Los destinos Win32 adicionales requieren aprobación. Aplicaciones empaquetadas, accesos directos y namespace Shell requieren evaluación separada. |
| D187 | Oráculos separados de solicitud, retorno y efecto. Validación proporcional y recuperación independiente. |
| D188 | Cerrar [06.1-B como ACCEPTED WITH LIMITATIONS](PHASE_06_01_B_CLOSURE.md) y acreditar la búsqueda integrada en su alcance auditado. |

El fixture debe tener manifiesto `asInvoker`, identidad de archivo y huella acreditadas para su build, ventana identificable y terminación ordinaria. La fila experimental se incorpora al catálogo de la cuadrícula sin registrar accesos directos ni alterar AppsFolder. Los ámbitos de D22, D44, D154, D158, D166 y D168 se preservan. Se aplican D79, D103 y D137.

La operación real está autorizada exclusivamente con dicho fixture, en el entorno acreditado, después de superar la verificación dirigida Release y Debug. Escape, cierre local y recuperación por instancia propia deben seguir disponibles ante latencia y fallo. La solicitud que Windows ya recibió puede continuar. El cierre de 06.2-A requiere auditoría independiente y aprobación expresa. La preparación de 06.2-B incluye la política de clases Win32 y una ruta breve hacia 06.2-C. Su implementación y cualquier fase posterior requieren otro mandato.

[Propuesta de origen](PHASE_06_02_PROPOSAL.md) · [Entrega y siguiente puerta](GWinNOME-FASE-06-02-A-HANDOFF.md).
