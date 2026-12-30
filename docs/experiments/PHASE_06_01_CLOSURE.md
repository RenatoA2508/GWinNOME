# 06.1 · Integrated Application Grid and Application Catalog · ACCEPTED WITH LIMITATIONS

Renato aprueba el dictamen favorable de ChatGPT sobre `f3ddaa70c08e138df81951a51d614f1d9a7ea6c7` y comunica expresamente un recorrido físico satisfactorio en la G16. D175 formaliza el cierre. D176 acepta ADR 0021 exclusivamente para la arquitectura integrada y observacional acreditada. [Decisiones y nuevo mandato](PHASE_06_01_B_OWNER_MANDATE.md) · [ADR 0021](../adr/0021-application-catalog.md).

La auditoría revisó arquitectura, código, integración, frontera de solo lectura y los cuatro registros originales de Windows. Verificó 43/43 en los recorridos finales Release y Debug, recogió 3/3 comunicadas en WSL2 y ejecutó 3/3 en Linux independiente con GCC 14.2.0 y C++20. Los barridos originales conservan 43/44 en las dos configuraciones. `overview.windows.preview-lifecycle` sigue **REVIEW**. Falló al adquirir el primer plano antes del oráculo de miniaturas. Codex comunicó la reproducción contra 05.5-B. Los registros separados de ese control histórico quedaron fuera del ZIP auditado.

## Custodia

Los originales y `GWinNOME-06.1-registros-originales.zip` permanecen en `out/phase061-d168`. La huella local del ZIP coincide con la indicada por el propietario. Las cuatro entradas internas coinciden con sus respectivos archivos locales. Se conservan los artefactos en el directorio de compilación.

| Evidencia | SHA-256 |
|---|---|
| ZIP auditado | `f9fe7fe6943ca0726e536e9ffe1f1bc80e4c97272dcee6c90caa5d412cb46078` |
| 06-01-Release.log | `cab96597e3796cd121cbe7295936681c30ba2dfe2c75c72e1dfb096f9fe53410` |
| 06-01-Debug.log | `5c63577f6007028e872148ca495496cede4e2a4d9bc3940023a3f783a32415ba` |
| 06-01-final-Release.log | `0324a6a0f8b4559fa49e441d30d4f025035c05302307bf3a2dfb4959bc4ecfdf` |
| 06-01-final-Debug.log | `8431ba379435664c75e2cdb183b2d7d1fef63392ef3c01faa7db3a2ea90ee159` |

## Límites conservados

DWM y primer plano permanecen bajo sus alcances históricos. Una llamada COM indefinida puede necesitar recuperación por PID. Continúan abiertos la atribución de recursos retenidos tras cierre, el reposo prolongado y la actualización tras cambios reales de instalación. El recorrido físico global acredita la experiencia comunicada. Narrador, alto contraste y DPI mixto conservan los pendientes que no se verificaron individualmente. [Resultados](PHASE_06_01_RESULTS.md) · [Handoff](GWinNOME-FASE-06-01-HANDOFF.md).
