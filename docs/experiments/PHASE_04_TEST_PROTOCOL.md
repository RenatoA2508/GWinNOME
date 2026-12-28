# Protocolo previo K01–K14

Congelado antes de ejecutar las pruebas de 04. P = CTest portable, W = Windows
Release y Debug con fixtures propios, G = recorrido físico en G16 estándar.
Conservar revisión, configuración, entorno, códigos de salida y originales
saneados. PASS exige el oráculo en el alcance medido. FAIL es un oráculo
incumplido. REVIEW indica evidencia ambigua o cobertura parcial del caso.
NOT MEASURED indica ruta sin ejercicio. Un fallo de identidad, privacidad,
autorización o recuperación bloquea la ruta afectada.

| Caso | Entorno y procedimiento | Oráculo y evidencia | Límite |
|---|---|---|---|
| K01 | P, replay idéntico de altas, cambios y bajas con reloj fijo | Snapshots coincidentes, salida CTest | Idéntico input artificial |
| K02 | P/W, reciclar clave con mismo y distinto fingerprint | Renovación ante barrera, pérdida o cambio, sin autoridad operativa | Reuso indistinguible sin señal |
| K03 | P, duplicados, geometría, barreras y llegada durante lectura | Coalescencia acotada y sin publicar lectura invalidada | Admisión local |
| K04 | P, agotar cola y perder altas y bajas, fallar primer resync | Continuidad revocada hasta lectura completa; ausencias parciales conservadas | Detección de pérdida silenciosa excluida |
| K05 | P/W, invalidar jobs por cambios y aplicar respuesta anterior | Descarta resultado y cuenta cancelación; plazo lógico | COM puede seguir ejecutándose |
| K06 | P/W, propietario, lecturas parciales y GUID contradictorios | Referencias coherentes y agrupación parcial; owner no implica modal | Windows no es atómico |
| K07 | P/W, inicialización fallida, demora y bloqueo simulado | Inventario y UI operan; timeout, cuarentena, cierre controlable | Bloqueo nativo indefinido requiere evidencia aparte |
| K08 | P, verificar política e inspeccionar imports/call sites W | Ningún ejecutor externo; bloqueos con razón | D22, D44 |
| K09 | P/G, purga al bloquear y suspender, revalidación al volver | Snapshot sin datos durante barrera; trabajos viejos rechazados | Modern Standby general en REVIEW |
| K10 | P/W/G, coordenadas negativas, DPI, reordenar y cambiar topología | Identidad lógica y generación correctas, sin recolocación externa | Hotplug depende de hardware |
| K11 | W, arranque normal/seguro, fallo gráfico y salida propia | Controles disponibles y exit 0 para proveedores controlables | Diferenciar salida bloqueada |
| K12 | W/G, terminar instancia exacta y reiniciar seguro | Ruta independiente y acceso Explorer | Terminación forzada no es salida limpia |
| K13 | W/G, inspección de controles y recorrido ES/EN, Tab, F5 y Escape | Foco visible, nombres y lectura Narrador en ambas lenguas | Automatización no sustituye Narrador |
| K14 | W Release, muestrear inicio, reconciliación y reposo, regresiones en ambas configs | Registrar CPU, memoria, objetos, hilos, handles y salida; sin actividad periódica propia esperada | Muestra corta no acredita fugas ni objetivos generales de producto |

La evidencia física exige coordinación explícita para bloqueo, suspensión o
alteraciones de la sesión. Un resultado no ejecutado conserva su calificación.
