# Handoff · 07.2 AppBar and Native Tray

[07.1 y 07.1-B cerradas con limitaciones](PHASE_07_01_CLOSURE.md) en `cc65fc3`. [D260–D266](PHASE_07_02_OWNER_MANDATE.md) autorizan la integración en main. [ADR 0029](../adr/0029-integrated-appbar-and-native-tray.md) permanece Proposed.

En el Inspector, **Barra superior** abre la variante flotante o enfoca la barra reservada activa. **Reservar borde superior** inicia una intención explícita y **Retirar reserva** cancela o libera. **Icono de bandeja** gestiona el icono propio de forma independiente. `--recover` se ejecuta aun cuando el Inspector está bloqueado o ausente. `--safe-mode` conserva la observación manual.

[Resultados y evidencia](PHASE_07_02_RESULTS.md) · [Recorrido manual directo](PHASE_07_02_MANUAL_DIRECT.md) · [Campaña física histórica](PHASE_07_02_PHYSICAL_CAMPAIGN.md) · [Recuperación independiente](PHASE_07_02_RECOVERY.md).

Renato comunicó una auditoría independiente favorable de `302d79a`, con 3/3 bajo GCC 14.2 y C++20, y la acreditación de la reserva AppBar real de 42 DIP y la restitución exacta en Unicode-R1 y Semi-R2. El último recibo se detuvo al medir el marco maximizado y confirma rescate y salida del propietario. El [recorrido manual directo](PHASE_07_02_MANUAL_DIRECT.md) sustituye la secuencia semiautomática y concentra maximización, retirada ordinaria, fullscreen, recuperación tras caída y bloqueo, Explorer y Native Tray en registros independientes. El cierre de 07.2 y la consolidación de Fase 07 requieren acreditar los casos críticos y la decisión definitiva de Renato. D22, D44, D79, D103, D137, D154, D158, D166 y D168 conservan su alcance. Fase 08 requiere autorización independiente.
