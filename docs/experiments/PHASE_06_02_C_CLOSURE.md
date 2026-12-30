# 06.2-C · ACCEPTED WITH LIMITATIONS

Renato confirmó el recorrido físico satisfactorio y aprobó la auditoría independiente de la revisión oficial `42c6e84a435c7e9087d0245b041f1a2189b359c2`. D208 formaliza el cierre. D209 acepta ADR 0024 dentro de la arquitectura empaquetada acreditada.

Se conservan Release 48/48, Debug 48/48, lanzamiento 12/12 en ambas y WSL2 6/6. ChatGPT reprodujo 6/6 con GCC 14.2 y C++20. Los pilotos empaquetados corroboraron tres retornos HRESULT 0 y tres procesos nuevos, con ventanas de Calculadora y Paint corroboradas. En tres intentos con Bloc de notas previamente abierto, la cuadrícula no obtuvo el primer plano y no hubo despacho. Los registros conservan esa diferencia respecto de un error de activación.

| Original fuera de Git | SHA-256 |
|---|---|
| `out/phase062c/GWinNOME-06.2-C-registros-originales.zip` | `ca53655bda0248a4defe9db205a9c855acdcb1a7ad2c376fce8d232010b95a56` |
| `out/phase062c/06-02-c-physical-20261230T133942Z.log` | `33467f0e26cbe073ecefb6faee9b3fefe395efd781f2e601355693b59e324acc` |

Las huellas locales coinciden. Se cotejaron el manifiesto y las 18 trazas del ZIP con sus originales. Los siete ejecutables referenciados quedan fuera del ZIP y ChatGPT no recalculó independientemente sus huellas.

| Gesto | Destino | Validación / despacho / API / señal (µs) |
|---|---|---:|
| 1 | Edge | 8384 / 10040 / 44162 / 0 |
| 2 | Bloc de notas | 3437 / 4957 / 22590 / 0 |
| 3 | Calculadora | 3696 / 5248 / 265945 / 266233 |
| 4 | Paint | 3980 / 5483 / 17503 / 463212 |
| 5 | Bloc de notas | 10126 / 11872 / 19255 / 0 |

Cada gesto registró una petición, un retorno, error 0, proceso nuevo y reutilización 0. Los cuatro empaquetados registraron retorno de activación y HRESULT 0. Cinco solicitudes, cierre normal y PASS. Señal 0 indica ausencia de corroboración, sin inferir reutilización, primer plano o comportamiento universal.

D22, D44 fuera de D168, D154, D158, D166 y D168 mantienen sus ámbitos. D25 y D26 quedan abiertas. K09, K14, O12, G12 general y REVIEW históricos de DWM, primer plano e interacción Debug se conservan. [Resultados](PHASE_06_02_C_RESULTS.md) · [Mandato 06.2-D](PHASE_06_02_D_OWNER_MANDATE.md).
