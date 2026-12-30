# 06.2-D · ACCEPTED WITH LIMITATIONS

Renato confirmó el recorrido de la G16 y aprobó el dictamen independiente de ChatGPT sobre `d1579d0524f8358498c1e145087c795e347212d1`. D219 cierra el incremento. D220 acepta ADR 0025 para la arquitectura, destinos y proveedores acreditados.

Se conservan Release y Debug 50/50, lanzamiento 14/14 en ambas y WSL2 7/7. ChatGPT reprodujo 7/7 con GCC 14.2 y C++20 y validó los 11 perfiles declarativos. La evidencia incluye proveedores separados, F9 temporal, la frontera común y el piloto automatizado de Word.

| Original bajo `out/phase062d` | SHA-256 cotejado |
|---|---|
| `GWinNOME-06.2-D-registros-originales.zip` | `9749fa1c8f91cdd13cf9b81e8d8f94d300344ceb5e21f5243656fb915be90ac3` |
| `06-02-d-SHA256SUMS` | `29392c4190d11b485030644e5e4c7f73b5c201b125f99a195322e2fe00893314` |
| `verified/06-02-d-physical-20261230T180259Z.log` | `93470a8e27bf5211092e792b2923c16f46906d305454c5c58e8fc11f86ed0683` |

La auditoría comprobó las 21 entradas y las huellas de los 20 registros. Los nueve binarios y el archivo de perfiles referenciados quedan fuera del ZIP. Los originales permanecen fuera de Git.

| Gesto | Destino | Validación / despacho / API / observación (µs) |
|---:|---|---:|
| 1 | Edge | 7504 / 8650 / 36038 / 0 |
| 2 | Calculadora | 23574 / 26062 / 258807 / 259064 |
| 3 | Word | 5383 / 6401 / 26617 / 720330 |
| 4 | Reloj | 24545 / 26072 / 263204 / 263610 |
| 5 | Excel | 65665 / 67129 / 30586 / 402232 |

Cada gesto registró una solicitud, un retorno, error 0, proceso nuevo y reutilización 0. Se observaron las ventanas de Calculadora, Word, Reloj y Excel. El banco dejó sin confirmar la ventana de Edge. El recorrido acredita el alta física de Word, Reloj y Excel, la retirada de Reloj antes del último gesto y hasta seis destinos simultáneamente habilitados. Cinco solicitudes, cierre normal y PASS.

[Resultados automatizados](PHASE_06_02_D_RESULTS.md) · [Cierre consolidado](PHASE_06_02_CLOSURE.md).
