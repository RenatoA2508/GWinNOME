# PHASE 01D — ACCEPTED WITH LIMITATIONS

Renato aprobó expresamente y sin modificaciones el cierre de Reversible Explorer Integration el 27 de diciembre de 2026 (America/Guayaquil). Aceptó la utilidad experimental de la reserva AppBar, la restitución exacta en la configuración probada, las rutas de recuperación demostradas, la conservación de los controles nativos, la arquitectura experimental y los riesgos residuales. [Registro de aprobación](PHASE_01D_OWNER_APPROVAL.md#aceptación-final-del-propietario).

## Alcance aceptado

La campaña en la ASUS ROG Strix G16 validó la revisión `7ca10a0fc1d4e45b91e2b26f77464fc02b52db22` en una cuenta estándar desechable de Windows 11 Pro 26H2 x64, build 26300.10251. E01, E03, E05 y E06 reciben PASS; E04, E07 y E08 reciben PASS dentro de sus límites de instrumentación o alcance; E02 conserva REVIEW parcial. La campaña final no detectó fallos críticos de reversibilidad. [Matriz y datos](PHASE_01D_FINAL_VALIDATION.md) · [Evidencia original](evidence/01d/g16-2026-12-27/README.md).

[ADR 0018](../adr/0018-reversible-explorer-integration.md) queda **Accepted** solo para 01D. Se acepta un companion shell de Nivel 1 con panel ordinario, arranque sin reserva, alta local explícita de una AppBar superior propia de 32 DIP en el principal, hilo propietario único, recuperación independiente y registro privado mínimo. Explorer y DWM permanecen activos. La baja exige restitución corroborada externamente. La reposición tras reemplazo confirmado del Shell es acotada y la alternativa ante incertidumbre es el panel ordinario. Los ADR 0007, 0008 y 0015 siguen Proposed.

## Límites y riesgos residuales

- La geometría exacta y los accesos nativos se acreditaron en la topología, versión y sesión ensayadas. Cambios externos, colisiones, registros ambiguos, pérdida de acceso o una base incierta siguen siendo riesgos. La reversibilidad y el acceso a recuperación independiente son condiciones obligatorias.
- El bloqueo del propietario requirió timeout y terminación controlada del proceso experimental. Una espera vencida no cancela una llamada nativa bloqueada. Un hueco residual exige detener cambios y conservar evidencia, con el [rescate independiente](PHASE_01D_WINDOWS.md) disponible.
- El bloqueo o desconexión de sesión con reserva activa queda pendiente. D44 conserva la validación de la barrera interna de energía durante Modern Standby antes de adoptar esos mecanismos para operaciones sobre ventanas reales.
- La pantalla completa se acota a la demo propia, con detalle insuficiente de callbacks reales y llamadas al Shell. UIA y acceso nativo se acotan al recorrido ensayado. El reposo de 60 s no acredita estabilidad prolongada ni ausencia de fugas.
- Siguen vigentes D01–D58, D22, D44 y las limitaciones de 01A, 01B y 01C. El alcance excluye operaciones directas sobre ventanas ajenas, API privadas no autorizadas, elevación, servicios e inicio automático.

La aceptación es experimental. La seguridad, compatibilidad y preparación para producción requieren validación y decisiones propias. La Fase 02 y las posteriores quedan sin autorización de inicio. Se requiere un mandato independiente del propietario. [Roadmap](../ROADMAP.md) · [Handoff](GWinNOME-FASE-01D-HANDOFF.md).
