# 06.2-B · Controlled Win32 Application Launch

Mandato expreso de Renato del 30 de diciembre de 2026. Trabajar en main con commits locales. G16 acreditada, Windows 11 26300.10251, sesión local estándar y habilitación experimental explícita. Se aplican D79, D103 y D137.

| Decisión aprobada | Alcance |
|---|---|
| D189 | Integrar la primera clase Win32 directa y local. Candidatos iniciales `MSEdge` y `Microsoft.VisualStudioCode`. |
| D190 | Exigir correlación por identidad exacta, procedencia de instalación, editor, archivo final, política de privilegios y apertura directa con argumentos vacíos. |
| D191 | Separar admisión, despacho, retorno, nuevo proceso, reutilización corroborada y efecto desconocido. |
| D192 | Proporcionar admisión proporcional por clase. Los destinos adicionales requieren autorización. |
| D193 | Verificar primero la clase con **Abrir / Open**. Enter y doble clic requieren repetir las pruebas dirigidas aplicables sobre esa misma frontera. |
| D194 | Propuesta documental 06.2-C para Bloc de notas, Calculadora y Paint. Implementación bajo mandato independiente. |
| D195 | Cerrar 06.2-A como ACCEPTED WITH LIMITATIONS con el recorrido físico y la auditoría independiente acreditados. |
| D196 | Aceptar ADR 0022 dentro de la arquitectura y piloto de D182–D187. |
| D197 | Exigir verificaciones dirigidas satisfactorias en Release y Debug antes de los pilotos reales. Preservar el perfil y aplicaciones del propietario. Entregar candidatos que cumplan la política y documentar los pendientes. |

Reutilizar el permiso, el STA, la selección por identidad y la recuperación. Permitir solo `open`, ruta absoluta local validada, directorio de trabajo comprobado y argumentos vacíos. Mantener el build predeterminado deshabilitado. La validación de una instalación por usuario debe acreditar su procedencia y sustitución. 06.2-B requiere revisión independiente y aprobación expresa antes de su cierre. Las fases posteriores requieren su propia autorización.
