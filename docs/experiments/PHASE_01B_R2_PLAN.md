# 01B-R2 · Incremental Reconciliation and Identity Continuity

[D13–D19](PHASE_01B_OWNER_APPROVAL.md) · [Protocolo](PHASE_01B_R2_TEST_PROTOCOL.md) · [R1](PHASE_01B_RESULTS.md)

El 13 de diciembre de 2026 se cotejaron los seis digest de R1 con los originales locales, 123 ejecuciones y 55 158 operaciones confirmadas. En `5470d7d3ea7afe8a127585c973e2e6788d7e72bc` el bucle de observer.cpp llama a inspectDesktop en cada Model::reconcile. snapshot.cpp enumera y recorre todo. Registry::differences compara dos veces y apply sustituye el mapa. Trace::record vacía hasta tres flujos después de T3. V calcula sobrantes por cardinalidad y comprueba marcas sintéticas, sin identificar todas las claves sobrantes. B15 histórico permanece FAIL, incluidos 20-A-1 (75,5789 y 116,4923 ms), p95 global A de 67,049 ms y dos fallos de CPU. Los CSV de ciclos confirman 1398 identidades en 1000 etiquetas, con CREATE en las 398 versiones de renovación. La asociación temporal no demuestra la causa de los picos ni permite ignorar la barrera.

1. Obtener R1 intacta y una variante instrumentada de la misma lógica. Medir antes de optimizar. Examinar consultas, escritor, registro, interfaz y coste posterior a publicación.
2. Ensayar relectura por claves con propietario, dependientes y primer plano. Solo la enumeración decide altas y bajas. Conservar escritor único, versión global y respuestas revocables. Ante incertidumbre escalar. Mantener las doce suscripciones y comparar la agrupación intercalada.
3. Distinguir descubrimiento, CREATE observado, incertidumbre y retirada. Investigar evitar descubrimientos incidentales por enumeraciones innecesarias. Renovar ante ambigüedad, sin usar marcas del fixture ni ocultar vidas cortas. Probar pérdida total como límite.
4. Contrastar V sin realimentación, separar denegación, desconocido y divergencia. Ejecutar regresiones, comparación y entrega física. Valorar resultados por ensayo antes de proponer otra arquitectura.

Stack y límites de [01B](PHASE_01B_WINDOW_EVENTS.md) intactos. Sin consumidores, trabajadores nuevos previstos, cambios en 01A ni decisión de producto. Mantener originales en out y derivados revisados separados. La siguiente puerta es revisión física y autorización del propietario.
