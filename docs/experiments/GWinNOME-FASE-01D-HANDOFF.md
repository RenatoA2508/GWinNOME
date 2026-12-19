# Entrega 01D · Validación interactiva pendiente

[D49–D58](PHASE_01D_OWNER_APPROVAL.md) autorizaron el ensayo. Punto de partida remoto 0549330, con D46 completada. Rama local experiment/01d en un árbol separado. El main original permaneció en e67675f. Las revisiones de implementación y de medición se localizan con `git log --oneline 0549330..experiment/01d`.

El panel arranca sin reserva. Se comprobaron la compilación Windows, la política portable en Windows y WSL, el canal directo sin reserva, almacenamiento aislado, controles EN/ES y reposo seguro. [Matriz e incidencias](PHASE_01D_RESULTS.md) · [Inventario](evidence/01d/README.md) · [Diseño y fuentes](PHASE_01D_DESIGN.md).

**Única acción humana pendiente para continuar:** desde el árbol compilado, en la cuenta estándar desechable de Windows 11 x64, ejecutar `./experiments/01d/Invoke-Campaign.ps1`. El asistente explica el rescate y solicita las confirmaciones en la misma sesión. [Comandos y recuperación](PHASE_01D_WINDOWS.md). Ante residuo, pérdida de acceso o reversibilidad incierta, conservar el intento y detener los cambios de escritorio. Tras reunir evidencia, revisar E01–E08 con Renato. [ADR 0018](../adr/0018-reversible-explorer-integration.md) permanece Proposed. La aceptación formal corresponde al propietario.
