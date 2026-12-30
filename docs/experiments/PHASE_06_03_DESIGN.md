# 06.3 · Diseño integrado

## Cuadrícula y edición

La vista ordinaria muestra aplicaciones sin carpeta. El selector de vistas abre Favoritos o una carpeta. Organizar muestra el campo de nombre, los destinos y los movimientos verticales de aplicaciones y carpetas. El orden manual se maneja con botones nativos y se guarda únicamente tras un cambio. El buscador mantiene el alcance global. Un resultado indica el nombre de la carpeta cuando corresponde. Al borrar la consulta vuelve la vista elegida.

Los dos campos editables usan Rich Edit 4.1 de Windows en modo texto plano y una sola línea. El Inspector conserva su EDIT de solo lectura para selección y copia. La reproducción anterior al cambio registró U+007F al pulsar Ctrl + Backspace en el buscador con foco. El control Rich Edit ejecuta la edición nativamente. La aplicación sigue procesando Enter, Escape, Tab, F5 y lanzamiento en sus rutas específicas. [Rich Edit](https://learn.microsoft.com/windows/win32/controls/using-rich-edit-controls) · [Notificaciones](https://learn.microsoft.com/windows/win32/controls/rich-edit-control-event-mask-flags).

## Modelo y persistencia

Se conserva el espacio de nombres exacto AppUserModelID o elemento Shell. Los 64 identificadores de carpeta son locales e independientes del nombre. Los nombres admiten hasta 64 unidades de texto, se recortan espacios ordinarios en los extremos y se rechazan duplicados exactos y controles. Mayúsculas y minúsculas distintas son nombres válidos. Cada identidad pertenece a una sola carpeta y puede ser favorita a la vez. Eliminar una carpeta libera su pertenencia. El nombre y los datos de búsqueda observados permanecen en el catálogo.

El documento UTF-8 `gwin-organization-1` contiene filas de favoritos, orden, carpetas y miembros. El lector limita tamaño, número de filas por clase, longitudes y referencias. La lectura conserva ausencias hasta su reaparición o limpieza explícita con catálogo completo. El ámbito de escrituras es `%LOCALAPPDATA%\GWinNOME` y el banco usa subdirectorios propios bajo esa raíz. Se abre un lock exclusivo, se compara el contenido observado al cargar o guardar y se rechaza el reemplazo tras un cambio externo. Una carga dañada usa un respaldo válido o valores iniciales. Una versión desconocida bloquea la escritura. Restablecer exige confirmación y solo modifica las preferencias propias.

La escritura prepara y vacía un temporal local y luego lo renombra en el mismo directorio. Se preserva primero un respaldo del primario válido. La recuperación mediante respaldo no implica reparación inmediata del primario. Un fallo mantiene el modelo en memoria con aviso. Un trabajo en vuelo y la última copia pendiente limitan la concurrencia. La salida concede al trabajador como máximo 250 ms tras cerrar las ventanas. Si el volumen sigue bloqueado puede perderse el último cambio sin perder el último archivo completo. [MoveFileExW](https://learn.microsoft.com/windows/win32/api/winbase/nf-winbase-movefileexw).

La UI correlaciona la selección visible con la misma generación del catálogo que antes. La organización tiene consumidores de presentación y búsqueda. El lanzamiento sigue usando el mismo registro de destinos, los mismos backends y el permiso temporal. Ninguna preferencia guarda F9, rutas operativas, consultas o datos de ventana.

Fuentes consultadas el 2026-12-30 en el SDK 10.0.26100.0 para `initialize_edit_field` y `OrganizationStore`.
