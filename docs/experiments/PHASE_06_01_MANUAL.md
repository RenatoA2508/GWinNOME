# Demostración · Application Grid 06.1

En la G16, como usuario estándar, ejecutar desde la raíz del repositorio:

```powershell
.\out\phase061-d168\app\Release\gwinnome.exe --overview --es
```

| Paso | Resultado esperado |
|---|---|
| Pulsa **Aplicaciones** en Vista de actividades. | La cuadrícula abre en el monitor de origen. El foco inicial está en Buscar. Tras la carga aparecen nombres reales. Los iconos entran bajo demanda y conservan un icono genérico si no están disponibles. |
| Busca una aplicación Win32 y una empaquetada disponibles en el equipo. Escribe una búsqueda en mayúsculas y prueba con y sin acentos cuando corresponda. | El filtro se aplica mientras escribes. Una búsqueda improbable muestra **Sin resultados**. Borra el texto para recuperar el catálogo. |
| Usa Tab y Shift+Tab entre controles, flechas dentro de la cuadrícula, clic y Enter sobre una entrada. | El foco y la selección son visibles. Enter conserva la interacción dentro de la cuadrícula. Si se muestran varias páginas, usa **Anterior** y **Siguiente**. |
| Selecciona una entrada y pulsa **Marcar favorita**. | La entrada se ordena con las favoritas y se identifica como tal. Cierra la cuadrícula y ábrela otra vez para comprobar la organización de sesión. Selecciónala y pulsa **Quitar de favoritos**. |
| Mantén una consulta y pulsa **Actualizar** o F5. | Se muestra el estado de carga y se vuelve a aplicar la consulta al resultado. Si AppsFolder comunica una aplicación agregada o retirada por el usuario con anterioridad, el cambio aparece al refrescar. |
| Pulsa Escape. Reabre la cuadrícula y usa **Volver a actividades**. | Ambos devuelven el foco a **Aplicaciones**. Desde Overview, Escape cierra las superficies y deja el Inspector. Cierra el Inspector para salir. |

Repite con `--en` y, si ya está disponible en la sesión de demostración, con Narrador, alto contraste y un monitor con escala distinta. Comprueba que el lector distingue Buscar, la cuadrícula, los nombres y **Actualizar**. Comprueba que nombres largos, el foco y los botones siguen visibles al reducir el tamaño. El ejecutable Debug está en `out\phase061-d168\app\Debug\gwinnome.exe`.

Con la cuadrícula abierta, el Inspector muestra los bytes de caché de iconos al seleccionar **Diagnóstico**. El contador registra la capacidad de los píxeles y sus registros.

Para reproducir un proveedor lento, añade `--simulate-catalog-slow`. Abre Aplicaciones, pulsa Escape durante la carga y reabre. El primer trabajo tarda unos 4,2 s y puede agotar el plazo de 3 s. Presiona **Actualizar** cuando haya terminado para comprobar que vuelve el catálogo real. `--simulate-catalog-unavailable` muestra el estado no disponible. Si una llamada nativa real mantiene la salida pendiente, el Inspector identifica el PID. Verifica el nombre, la ruta y el PID de esa instancia de `gwinnome.exe` en Administrador de tareas para recuperar la sesión.
