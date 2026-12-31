# Handoff · 07.2 AppBar and Native Tray

[07.1 y 07.1-B cerradas con limitaciones](PHASE_07_01_CLOSURE.md) en `cc65fc3`. [D260–D266](PHASE_07_02_OWNER_MANDATE.md) autorizan la integración en main. [ADR 0029](../adr/0029-integrated-appbar-and-native-tray.md) permanece Proposed.

En el Inspector, **Barra superior** abre la variante flotante o enfoca la barra reservada activa. **Reservar borde superior** inicia una intención explícita y **Retirar reserva** cancela o libera. **Icono de bandeja** gestiona el icono propio de forma independiente. `--recover` se ejecuta aun cuando el Inspector está bloqueado o ausente. `--safe-mode` conserva la observación manual.

[Resultados y evidencia](PHASE_07_02_RESULTS.md) · [Campaña física dirigida](PHASE_07_02_PHYSICAL_CAMPAIGN.md) · [Guía física](PHASE_07_02_MANUAL.md) · [Recuperación independiente](PHASE_07_02_RECOVERY.md).

Renato comunicó una auditoría independiente favorable de `302d79a`, con 3/3 bajo GCC 14.2 y C++20. El primer recorrido en la cuenta estándar de 01D llegó al retorno de `ABM_SETPOS` con el rectángulo pedido. El lector ANSI del asistente produjo un falso negativo reproducido. El rescate devolvió 0 y ambos monitores recuperaron su área útil inicial. La corrección autorizada vincula el lector del asistente a Unicode y se verificó en modo seguro. El [nuevo recorrido](PHASE_07_02_PHYSICAL_CAMPAIGN.md) exige superar alta, maximización y retirada antes de continuar. Quedan pendientes esa comprobación física y la aprobación definitiva de Renato. D22, D44, D79, D103, D137, D154, D158, D166 y D168 conservan su alcance. Fase 08 requiere autorización independiente.
