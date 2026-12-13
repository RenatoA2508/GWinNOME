# Fase 01A · Evidencia y diagnóstico de vistas previas

**Registro histórico al 11 de diciembre.** El [dictamen del 12 de diciembre](PHASE_01A_CLOSURE.md) incorpora A04.2, A05.2, A07.2, A09 física, recálculos y la verificación adicional A10. Las referencias a pendientes de abajo corresponden al corte anterior. El propietario autorizó esta segunda iteración del banco DWM. La decisión de producción y la autorización para 01B siguen pendientes. [Protocolo físico y esquema de datos](PHASE_01A_SCALING.md) · [Experimento inicial](PHASE_01A_NATIVE_PREVIEWS.md) · [ADR 0005](../adr/0005-previews.md)

## Evidencia física aportada por el desarrollador

El siguiente registro consolida el informe del propietario y su análisis de grabaciones y métricas de la primera implementación. Windows 11 Home 25H2 x64, 26200.9711, i7-11370H (4C/8T), 15,70 GiB, Iris Xe 31.0.101.5333, RTX 3060 Laptop 32.0.15.9649 y adaptador virtual Parsec 0.45.0.0. Usuario estándar, VS 2022 Build Tools, v143, SDK 10.0.26100.0, CMake 3.31.6-msvc6 y Ninja 1.12.1. El desarrollador informó compilaciones Release y Debug satisfactorias y 3/3 en geometría, elegibilidad y ciclo de vida.

| Caso | Resultado comunicado | Alcance de la observación |
|---|---|---|
| A01 | Aprobada | Número y franja en movimiento, proporción correcta, sin parpadeo ni retraso perceptibles. Una ejecución indicó inicialización 10 626 µs y última llamada de registro 32 µs. |
| A02 | Aprobada | Cambios horizontales, verticales, del visor, maximización y restauración correctos. Ligera pérdida de nitidez al ampliar texto pequeño. |
| A03 | Aprobada | La imagen siguió cambiando con oclusión parcial y total. |
| A04 | Limitación | Al minimizar, la fila permaneció y la imagen desapareció. Al restaurar reapareció y el contador había avanzado. La actualización de la superficie durante la minimización quedó sin verificar. |
| A05 | Requiere revisión | El desarrollador observó contenido de la variante protegida, una fila para la variante de herramienta y una miniatura correcta para la estática. Faltaban lectura de atributos, hashes de los ejecutables usados y asociación inequívoca de la fila con el PID. |
| A06 | Aprobada | Al cerrar la fuente, Outstanding pasó de 1 a 0. La selección de otro contador funcionó y el visor siguió estable. |
| A07 | Favorable, parcial | En vídeo de unos 60 FPS, 20/21 transiciones coincidieron (95,2 %). Mediana 0 fotogramas, máxima diferencia absoluta observada 1. La discrepancia tuvo signo inverso al retraso esperado. Barrido, cámara o identificación visual son posibles explicaciones. |
| A08 | Favorable, parcial | Una ejecución E0/E1/E2, 30 s de estabilización y 60 s de muestreo por escenario. Véanse las tablas. |
| A09 | Pendiente | El visor original admitía una relación. La aprobación visual y el coste de N simultáneas requieren el ensayo de la cuadrícula. |
| A10 | Aprobada en alcance básico | Mismo PID 14008, 29 altas y 29 bajas adicionales. Al ocultar la última miniatura, registros equilibrados y Outstanding=0. |
| A11 | Aprobada | 13 comprobaciones satisfactorias. Tras terminar el visor, el contador, la barra, Inicio, Alt+Tab y archivos funcionaron. El visor se pudo relanzar y presentar contenido sin reiniciar Windows. Tras reiniciar Explorer, el visor permaneció estable, la miniatura continuó o se recuperó, la lista se pudo actualizar y el escritorio volvió a funcionar. |

La resolución nominal de A07 era de unos 16,67 ms por fotograma. De esa observación no se deduce una latencia física de cero ni una cota de 16,67 ms. Falta el tiempo hasta la primera imagen visible.

### A08 · Medias comunicadas

E0 tenía el contador abierto y el visor cerrado. E1 añadió el visor con la miniatura oculta. E2 activó la miniatura. Las 179 muestras temporales se repartieron en 59, 60 y 60 según los datos locales. Los recursos siguientes corresponden al ensayo del desarrollador.

| Visor | E1 | E2 |
|---|---:|---:|
| CPU registrada (%) | 0,000 | 0,000 |
| Residente (MiB) | 15,6172 | 15,5898 |
| Privada comprometida (MiB) | 2,03 | 1,97 |
| Handles | 178 | 176 |
| Hilos | 3 | 1 |
| GDI | 10 | 10 |
| USER | 24 | 24 |

| DWM | E0 | E1 | E2 |
|---|---:|---:|---:|
| Residente (MiB) | 440,74 | 549,24 | 549,36 |
| Privada comprometida (MiB) | 516,65 | 642,17 | 642,30 |
| Motor GPU más ocupado (%) | 0,00 | 0,23 | 1,43 |
| Handles | 2211 | 2227 | 2227 |
| Hilos | 34 | 34 | 34 |

E2−E1 dio +1,20 puntos porcentuales de GPU en ese motor. E1−E0 dio +108,50 MiB residentes en el compositor compartido. Una sola secuencia no permite atribuir ese aumento íntegramente al visor. Faltaron CPU de DWM, GPU directa del visor e indicadores internos. La precisión de CPU, la carga del muestreador PowerShell y el formato decimal limitan la comparación.

Se localizó el script original fuera de Git (SHA-256 `C259DCAE042F7CBEDCB190781339D109C1825E1F14EB01A31D6A34DB633316A7`), el directorio local de muestras y el ZIP. La inspección de solo lectura confirmó decimales con coma en el CSV. Su resumen interpretaba campos con `Double.Parse(InvariantCulture)`, que admite separadores de miles, y `Read-Safe` silenciaba excepciones. Una clave PID con hora de creación vacía debilitaba la detección de reemplazos. Los originales siguen en su ubicación. El recolector nuevo exporta muestras numéricas JSON, cobertura y errores. Esta iteración no reconstruyó grabaciones ni recalculó los promedios históricos.

### A10 · Extremos comunicados

| Medida | Inicial | Final |
|---|---:|---:|
| Handles / hilos | 176 / 1 | 176 / 1 |
| Residente / privada (MiB) | 15,754 / 1,973 | 15,766 / 1,973 |
| Registered / Released | 2 / 1 | 31 / 30 |
| Invalidated / Outstanding | 0 / 1 | 0 / 1 |

No se observaron indicios de fuga en esos recursos. Ambos extremos tenían una relación activa. La ejecución difiere del protocolo de 30 ciclos desde cero hasta cero y carece de historial USER/GDI durante los ciclos.

## Investigación y correcciones

**Minimización.** En `19ba847`, `windows.cpp::inspect` consultaba `GetWindowPlacement` e `IsIconic`. `viewer.cpp::sync` pasaba `Status::minimized` a `Session::sync`, que ejecutaba `detach` antes de cualquier consulta de geometría. Esto explica la desaparición en el prototipo. La prueba original no aisló el comportamiento del compositor. La política normal muestra un placeholder y vuelve a comprobar identidad, protección y dimensiones al restaurar. Un modo comparativo explícito conserva únicamente una relación ya establecida con un contador sintético al minimizarlo manualmente. Registra tamaño devuelto, resultados de actualización y retirada. Falta clasificar visualmente el resultado en cada revisión de Windows.

**Afinidad.** El contador original ya comprobaba el retorno de `SetWindowDisplayAffinity` con `WDA_EXCLUDEFROMCAPTURE` y utilizaba una clase distinguible. El visor trataba el fallo de la consulta en una ventana ordinaria como permiso implícito. Ese defecto está confirmado. Por sí solo no explica una imagen de la clase restringida, que tenía una denegación independiente. La causa histórica exacta de A05 sigue abierta. La nueva fuente usa ventana superior layered y alfa constante 255, verifica sus estilos y lee la afinidad antes de mostrarse. Todas las fuentes nuevas usan el mismo camino. El cambio de superficie importa al comparar con el A08 anterior.

El propietario solo puede configurar la afinidad de una ventana superior propia. Otro proceso puede consultarla, con los requisitos documentados de composición y ventana layered. Éxito con cero significa ausencia de restricción conocida por esta API. Cualquier valor distinto de cero o una clase de prueba conocida como restringida bloquean el registro. Un fallo significa desconocido, también con placeholder. Esta política puede excluir aplicaciones ordinarias. Se comprueba en cada vinculación o invalidación atendida. Entre comprobación y uso existe una carrera. No se dispone de una notificación pública de cambio de afinidad verificada en este banco. El alcance de la afinidad es el de las funciones de Windows que la respetan y carece de garantías de DRM. El ensayo no obtiene píxeles protegidos ni prueba la eficacia independiente de DWM ante otra aplicación. Fuentes consultadas el 11-12-2026, SDK 10.0.26100.0, `winuser.h`. [GetWindowDisplayAffinity, revisión 2021-10-13](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-getwindowdisplayaffinity) · [SetWindowDisplayAffinity, revisión 2024-02-22](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-setwindowdisplayaffinity)

**Inventario.** La primera implementación ya solicitaba `WS_EX_TOOLWINDOW` y la regla excluía ese bit incluso junto a `WS_EX_APPWINDOW`. La nueva prueba comprueba externamente estilo, afinidad, fila exacta y registro usando los procesos que ella misma abrió. La lista filtra ventanas destruidas, ocultas, hijas, propias, superficies del shell, cloaked, tool y no-activate. Una ventana con propietario requiere APPWINDOW. Los dos destinos experimentales también se excluyen entre sí. Las fuentes minimizadas siguen listadas. Una fuente con dimensiones inválidas puede figurar en la lista sin ser candidata al Overview. La minimizada conserva su plaza como placeholder. La miniatura dinámica requiere una fuente admisible, afinidad conocida sin restricción y geometría válida. El diagnóstico conserva el motivo prioritario de exclusión. [Estilos de ventana, winuser.h, revisión 2025-07-14, consulta 11-12-2026](https://learn.microsoft.com/en-us/windows/win32/winmsg/extended-window-styles)

**Escalado y presentación.** La geometría ajusta un rectángulo de DWM a cada celda manteniendo proporciones. Al ampliar una superficie rasterizada hay menos muestras de origen que píxeles de destino. Es una explicación plausible de A02. Comparar en el mismo monitor relaciones 1:1, reducción y ampliación usando SourceW/H y DestW/H, con el mismo tamaño de letra y DPI. El banco deja el remuestreo al compositor. Registrar establece una relación y actualizar sus propiedades solicita presentación. Ninguna llamada entrega confirmación óptica ni garantiza actualizaciones de ventanas icónicas. [DWM Thumbnail Overview, dwmapi.h, revisión 2021-02-04, consulta 11-12-2026](https://learn.microsoft.com/en-us/windows/win32/dwm/thumbnail-ovw)

**Identidad y coste.** Cada celda posee su sesión y su HTHUMBNAIL mediante RAII. El lanzador pasa PID y fecha de creación, la cuadrícula exige además clase de contador y conserva HWND, TID y átomo de clase de la instantánea. Un evento de destrucción invalida esa plaza definitivamente. Las comprobaciones conservan la limitación pública de reutilización rápida de un HWND en el mismo hilo y clase. Un fallo local de registro o geometría permite mantener las demás celdas y reintentar con R. Un fallo de liberación conserva la deuda y provoca cierre del destino. Hay un hilo de UI, hooks WinEvent y mensajes agrupados. En reposo no se sondean fuentes ni se copian imágenes.

## Verificación de la segunda iteración

Las comprobaciones de esta sección se ejecutaron con MSVC 19.44.35230, SDK 10.0.26100.0 y el preset VS 2022 x64 en la sesión local sin elevación. El sistema de esta ejecución informó Windows 11 Home **26H2, 26300.10251**. Esta diferencia de compilación debe acompañar cualquier comparación con el ensayo físico en 25H2.

- El enlace inicial en la salida histórica falló con LNK1104 porque los ejecutables originales estaban abiertos. Se compiló con el mismo preset en árboles separados. El CTest de VS podía seleccionar PowerShell WOW64, cuya política rechazó tres scripts. La selección explícita de PowerShell x64 resolvió el fallo conservando las políticas existentes.
- Las pruebas de política cubren elegibilidad, geometría, protección desconocida y ciclos con fallos parciales. En Windows, una ventana hija del ensayo produjo un error de registro real. Destruir la fuente de prueba justo antes de consultar/actualizar la geometría produjo `0x80070057` y una invalidación. La otra miniatura siguió admitiendo actualizaciones.
- En los procesos externos de prueba se leyó afinidad 17 para la fuente protegida (cero registros), TOOLWINDOW para la herramienta (ausente de la lista, cero registros) y afinidad cero para la estática (un registro). Se verificaron la lista y el indicador Outstanding del visor original.
- En una ejecución Release con 20 fuentes, 30/100/1000 ciclos produjeron respectivamente 600/2000/20 000 registros y otras tantas liberaciones. Cada ciclo comenzó y terminó con cero pendientes. En esa ejecución, los estados ocultos de los tres ensayos mantuvieron 161 handles, 9 GDI y 18 USER. Tras terminar abruptamente una fuente de una cuadrícula activa, 19 relaciones siguieron enviadas. Son ensayos acotados de recursos y API.
- El recolector leyó CPU de DWM mediante datos crudos de rendimiento y exportó nulos para USER/GDI de DWM donde la consulta no proporcionó datos. En un ensayo corto E0/E1/E2 con una fuente se comprobó la escritura de metadatos, muestras por proceso, motores GPU y resumen. Estos valores de prueba de funcionamiento carecen del periodo de estabilización del protocolo.
- La verificación regional cubre en-US, es-EC y de-DE con el valor 15,6172, un cero y un campo ausente. Las pruebas de presentación, composición con otras capas, contenido real de cada celda y latencia óptica corresponden al operador. [Comandos y criterios](PHASE_01A_SCALING.md)

La implementación verificada está en `c960767`. La compilación final y CTest pasaron **8/8 en Release y 8/8 en Debug**. En la serie final de 1000 ciclos con 20 fuentes, las muestras ocultas de los ciclos 1, 10, 500 y 1000 indicaron 14 082 048 bytes residentes y 1 945 600 privados, con 161 handles, 9 GDI y 18 USER. Al perder inesperadamente una de las 20 fuentes se registró una invalidación. Las otras 19 se liberaron al cerrar el visor. Otra terminación forzada del visor permitió abrir un destino nuevo con las mismas 20 fuentes. La terminación del lanzador de prueba también cerró el contador ya asignado a su job.

Durante el desarrollo, la prueba abreviada del recolector completó los **36 escenarios** rotados, con 0 s de estabilización y 1 s de muestreo por estado. Tras añadir la geometría configurable se repitieron E0/E1/E2 con 20 fuentes y 2 s por estado. La consulta USER/GDI de DWM devolvió acceso denegado (Win32 5) y los campos quedaron ausentes. Había un visor y un contador históricos abiertos, identificados en los metadatos Smoke. La matriz física de 30 + 60 s sigue pendiente.

DWM Thumbnails es el candidato principal para representar vistas previas dinámicas de ventanas, sujeto a validación de escalabilidad, seguridad, composición, rendimiento y limitaciones funcionales. WGC y DirectComposition continúan como candidatos complementarios. El propietario revisará A04/A05, primera imagen, matriz A09, A10 prolongada y coexistencia de Explorer antes de aceptar o descartar DWM. La autorización de 01B es un paso posterior independiente.
