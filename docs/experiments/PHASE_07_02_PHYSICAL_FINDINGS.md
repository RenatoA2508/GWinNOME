# 07.2 · Detención del primer recorrido físico

[Campaña](PHASE_07_02_PHYSICAL_CAMPAIGN.md) · [Matriz](PHASE_07_02_RESULTS.md) · [Rescate](PHASE_07_02_RECOVERY.md)

## Hechos comprobados

El intento `fisico-20261231-135551-574` de la revisión `302d79a` confirmó el acceso físico al rescate. El recuperador previo devolvió 2 a las 08:57:21, hora local de la G16. El asistente registró la base de dos monitores y se detuvo a las 08:57:32 en `reserva-maximo-integracion`. Renato comunicó el aviso «No se observó alta activa» y el código 4 del asistente. A las 08:57:38 se registró 0 del recuperador ejecutado después de la detención. Dos muestras separadas 286 ms coincidieron con la base completa.

| Monitor | Área útil de la base y posterior al rescate |
|---|---|
| Principal, 96 DPI | `(0, 0, 1920, 1032)` |
| Secundario, 120 DPI | `(-1920, 0, 0, 1140)` |

El segundo intento, `fisico-20261231-140003-299`, quedó en `preflight`. Su ZIP registra la detención antes de la base y del rescate previo. Se trata por separado.

| Intento | SHA-256 del ZIP | SHA-256 del manifiesto |
|---|---|---|
| Primer recorrido | `617c24e51c09525ad5eeb56e1166571e1a9455f288c9ae20eceaa15857dc00e3` | `4b8d420772a78091af30cf4159bdedc5919a5ebda35286534c85c6475162ce3d` |
| Preflight posterior | `998ab82bdce4daa1bdc566c7a0a2e78dd658ffa88a2f9626104013046ce36025` | `2963f948489d123f5810f5d32ed9f70e286dc2a41ff56de1bec6b98bb0eff11b` |

Ambos ZIP se cotejaron entrada por entrada y se copiaron, junto con sus manifiestos, a `out/phase072/physical-attempts`. Los originales y los diarios privados permanecen en el perfil de la cuenta de prueba.

## Alcance del diagnóstico

En `302d79a`, el código 2 significa que `finalize_recovery` encontró el diario ausente. El código 0 posterior exige un registro válido y restitución cotejada con su base. La petición del primer intento llegó a la escritura del diario preparado, situada después de los controles iniciales de intención, sesión, Explorer, primer plano y geometría, y antes de `ABM_NEW`. El resumen físico conserva el timeout del observador sin muestrear los estados intermedios del Inspector ni el área útil durante esos 9,5 s. El código 0 acredita la base posterior al rescate. La concesión y la maximización siguen pendientes.

Windows denegó desde la sesión habitual la lectura directa de los registros originales y del diario. Se preparó una transferencia de solo lectura, bajo la identidad de prueba, con huella de origen y destino y acceso restringido. Se validó la estructura binaria del diario v1 contra la cabecera compilada con MSVC x64 y se comprobó un lector fuera de línea con bytes sintéticos y una alteración controlada. El diario real y sus huellas quedan fuera del repositorio.

La discriminación mínima requiere correlacionar hora de escritura, generación, etapa, causa y rectángulo guardado por `Owner::reserve`, junto con el mensaje original. Un rectángulo concedido válido sitúa el recorrido al menos en el retorno de `ABM_SETPOS`. La causa conserva una familia de salidas y puede agrupar más de una condición. En una eventual comprobación dirigida, distinguir estado del Inspector, geometría observada y motivo del propietario antes de invocar rescate. Cualquier cambio de producto requiere autorización. No se repitió la campaña.

Consulta de los símbolos `ShellCompanion::Owner::reserve`, `withdraw` y `finalize_recovery` en `302d79a`. Consultas de contrato del 31 de diciembre de 2026. [ABM_QUERYPOS](https://learn.microsoft.com/en-us/windows/win32/shell/abm-querypos) · [ABM_SETPOS](https://learn.microsoft.com/en-us/windows/win32/shell/abm-setpos).
