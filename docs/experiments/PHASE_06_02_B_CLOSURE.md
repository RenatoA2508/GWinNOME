# 06.2-B · ACCEPTED WITH LIMITATIONS

Renato confirmó el recorrido físico satisfactorio y aprobó la auditoría independiente de ChatGPT de `d1e4e48bfb2271c45a91dde2e36e52e8f7717a28`. D198 formaliza el cierre. D199 acepta ADR 0023 exclusivamente para la arquitectura y la clase Win32 directa acreditadas.

La auditoría verificó la integración, catálogo y búsqueda, separación de identidad y descriptor, procedencia, firma y manifiesto, permiso consumible, revalidación, STA, Abrir, Enter y doble clic, deshabilitación predeterminada y recuperación independiente. Reprodujo 6/6 pruebas portables con GCC 14.2 y C++20. Se conservan Windows Release 45/45, Debug 45/45, lanzamiento 9/9 en ambas y WSL2 6/6. El piloto automatizado de Edge corroboró despacho, retorno y proceso nuevo. El efecto de ventana quedó desconocido. [Resultados automatizados](PHASE_06_02_B_RESULTS.md).

| Evidencia fuera de Git | SHA-256 |
|---|---|
| `out/phase062b/GWinNOME-06.2-B-registros-originales.zip` | `a30ed969fcb37516ecfac4b9ad7b6362084020d8fb159f68644f1124b05ae2f5` |
| `out/phase062b/06-02-b-physical-20261230T131207Z.log` | `c4065e9639cce27d2d01e3d59d26fba118ebce439410820d62d803470d8a3406` |

Se cotejaron las huellas locales, las 15 entradas del ZIP y los hashes de los 14 registros de su manifiesto. Los ejecutables referenciados quedan fuera del ZIP y ChatGPT no recalculó independientemente sus huellas.

| Gesto | Validación / despacho / API (µs) | PID | Peticiones / retornos | Error / proceso nuevo / resultado / señal |
|---|---:|---:|---:|---|
| 1 | 8621 / 9928 / 38206 | 19800 | 1 / 1 | 0 / 1 / 7 / 0 |
| 2 | 7387 / 8878 / 6142 | 28392 | 1 / 1 | 0 / 1 / 7 / 0 |
| 3 | 8181 / 10101 / 6362 | 6216 | 1 / 1 | 0 / 1 / 7 / 0 |

Tres solicitudes registradas, salida convencional y PASS. La señal cero indica efecto sin corroborar. Renato observó una nueva apertura visible en cada gesto. El nuevo proceso por sí solo no acredita una instancia independiente. Solicitar apertura, recuperar una ventana existente y pedir una ventana nueva son capacidades distintas.

VS Code sigue observacional en la instalación por usuario evaluada. Arranque frío de Edge, reutilización y primer plano siguen sin acreditar. Persisten límites de cobertura, integridad del payload, Shell, COM, accesibilidad y cancelación física. K09, K14, O12, G12 general, DWM y primer plano y `overview.windows.interaction` Debug permanecen en REVIEW. D25 y D26 quedan abiertas. D22, D44 fuera de D168, D154, D158, D166 y D168 conservan sus ámbitos. [Mandato 06.2-C](PHASE_06_02_C_OWNER_MANDATE.md).
