# 06.4 · Diseño integrado

## Búsqueda

Overview conserva su vista habitual mientras el editor está vacío. Una consulta abre una visita de búsqueda en la misma Application Grid. Ctrl + Backspace, selección y escritura usan Rich Edit. La escritura inicial desde controles compatibles de Overview enfoca el editor. Escape o vaciar el campo devuelve el foco a Overview. El botón Aplicaciones conserva su ruta ordinaria y su búsqueda de catálogo.

- **Aplicaciones** usa el snapshot, el ranking, los alias y los favoritos ya acreditados. El filtrado ocurre antes de esperar a Windows Search.
- **Archivos indexados** usa `Search.CollatorDSO.1`, `SystemIndex` local, un límite de 20 filas, `System.FileName` y `System.ItemUrl`. Convierte el URL de archivo a una ruta DOS y comprueba el prefijo del perfil local. Se comprueban hasta seis términos literales, con el primero como prefijo de nombre. El worker publica un lote y los diagnósticos separan primera fila, lote y contadores. El índice determina cobertura y puede devolver rutas desactualizadas. [SQL con OLE DB](https://learn.microsoft.com/windows/win32/search/using-sql-and-aqs-to-query-the-index) · [LIKE](https://learn.microsoft.com/windows/win32/search/-search-sql-like) · [System.ItemUrl](https://learn.microsoft.com/windows/win32/properties/props-system-itemurl) · [PathCreateFromUrlW](https://learn.microsoft.com/windows/win32/api/shlwapi/nf-shlwapi-pathcreatefromurlw).
- **Temas de configuración** usa una lista bilingüe pequeña basada en las categorías documentadas. La referencia pública de Windows describe páginas y disponibilidad variable. Se evaluó la enumeración en vivo y no se encontró en ese contrato una API pública de catálogo de Settings. La lista es orientativa y no comprueba que una página esté instalada. [Referencia de Windows Settings](https://learn.microsoft.com/windows/apps/develop/launch/launch-settings-app).

El adaptador usa COM MTA en un trabajo bajo demanda. Un estado compartido conserva como máximo la última consulta pendiente y un resultado. Los cambios se estabilizan durante 150 ms y se invalidan en el acto por generación. Escape y el cierre retiran publicaciones sin esperar al proveedor. La retirada lógica no interrumpe la llamada síncrona de OLE DB. Si se bloquea, aplicaciones y temas siguen disponibles. El worker se retira al drenar su estado. El Inspector mantiene su salida independiente.

Las filas de archivos y temas son nativas, enfocables y observacionales. Rutas, nombres y texto de consulta no se guardan en preferencias o diagnósticos. Los resultados de aplicaciones pasan exclusivamente por el permiso acreditado de 06.2. El modo ordinario mantiene el lanzamiento deshabilitado.

## Organización

La raíz muestra tarjetas de carpeta. Enter o doble clic abre la tarjeta, y **Volver a cuadrícula** o Escape regresa a la raíz. El menú contextual ofrece acciones de organización. El panel existente conserva las alternativas de teclado. Arrastrar sobre otra tarjeta cambia el orden. Arrastrar una aplicación a una carpeta o a **Volver a cuadrícula** cambia su pertenencia. Favoritos mantiene su orden propio. El arrastre opera sobre la página visible, con identidad y generación revalidadas. La captura se cancela con Escape, pérdida de captura, cambio de vista o refresco.

Se conserva el formato 06.3. La acción se aplica al modelo y guarda mediante el mismo worker. El inicio del arrastre revoca gestos de lanzamiento. Las tarjetas de carpeta no representan un destino operativo.

Fuentes Microsoft consultadas el 2026-12-30, SDK 10.0.26100.0, para `rowset`, `file_query` y la referencia `topics`.
