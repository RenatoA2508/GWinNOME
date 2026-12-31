# Handoff · 07.2 AppBar and Native Tray

[07.2 · ACCEPTED WITH LIMITATIONS](PHASE_07_02_CLOSURE.md) bajo D267. D268 acepta [ADR 0029](../adr/0029-integrated-appbar-and-native-tray.md) en el alcance acreditado.

En el Inspector, **Barra superior** abre la variante flotante o enfoca la barra reservada activa. **Reservar borde superior** inicia una intención explícita y **Retirar reserva** cancela o libera. **Icono de bandeja** gestiona el icono propio de forma independiente. `--recover` se ejecuta aun cuando el Inspector está bloqueado o ausente. `--safe-mode` conserva la observación manual.

[Resultados y evidencia](PHASE_07_02_RESULTS.md) · [Recorrido manual directo](PHASE_07_02_MANUAL_DIRECT.md) · [Campaña física histórica](PHASE_07_02_PHYSICAL_CAMPAIGN.md) · [Recuperación independiente](PHASE_07_02_RECOVERY.md).

Renato confirmó la opción C. La Top Bar con reserva siguió visible al seleccionar y maximizar Bloc de notas. Se acreditaron el alta real de 42 DIP y la restitución exacta mediante recuperación independiente. La retirada preventiva de Semi-R2 conserva REVIEW. La [matriz definitiva](PHASE_07_02_RESULTS.md#matriz) recoge los demás límites. El [handoff consolidado](GWinNOME-FASE-07-HANDOFF.md) registra el cierre de Fase 07 y el alcance de planificación de Fase 08 bajo D270.
