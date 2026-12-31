# 07.1 · Diseño de Top Bar y Dash

[Mandato D245–D252](PHASE_07_01_OWNER_MANDATE.md) · [ADR 0028 Proposed](../adr/0028-companion-top-bar-and-dash.md) · [Validación](PHASE_07_01_RESULTS.md)

## Top Bar

El botón **Barra superior** del Inspector solicita una ventana propia en el área útil publicada del monitor principal. La franja mide 42 DIP de alto con un margen de 8 DIP. Requiere monitor principal único, DPI conocido, geometría coincidente con la lectura inmediata de Win32 y ancho útil de al menos 760 DIP. Respeta la colocación de la barra de tareas, incluidos los bordes superior y laterales cuando Windows los excluye del área útil. El HWND se abre en el orden normal con `SWP_NOACTIVATE`. Una segunda invocación desde el Inspector enfocado lleva el foco a **Actividades**. La ventana admite Tab, Mayús+Tab, Espacio, Intro y Escape, con controles nativos y contraste del sistema cuando corresponde.

Un estado breve refleja si la observación está activa o limitada. Se muestra la fecha y hora locales según el idioma de interfaz, con formato `es-EC` o `en-US`. Un temporizador se vuelve a armar en el siguiente límite de minuto. Los cambios de hora o idioma actualizan la etiqueta. Al cerrar el HWND se retiran controles, timer, fuente y pincel. El Inspector sigue siendo el punto de recuperación.

El Core proporciona topología, admisión de sesión y eventos de ventana ya existentes. La franja se retira ante bloqueo, pausa de energía observada, modo seguro, cambio de pantalla o DPI, escritorio cambiado o pérdida de geometría acreditada. Se comprueba la ventana externa en primer plano mediante sus límites visibles de DWM, en coordenadas físicas. Si cubre su monitor, o si esa lectura resulta ambigua, se cierra la franja. Volver requiere una acción explícita. La comprobación es geométrica y su alcance queda limitado a ventanas observables y señales entregadas.

## Dash y estado compartido

`OverviewController` posee una `ApplicationLibrary`. `ApplicationGrid` sigue siendo el escritor en el hilo UI. El Dash aparece en la superficie de entrada de Overview. Conserva el orden de favoritos de 06.3 y usa el mismo snapshot, almacén y caché de iconos. El resto de superficies conserva acceso a **Aplicaciones**. El modo seguro mantiene el Overview observacional y evita suscribirse a esta proyección.

La organización se carga al entrar a Overview. El Dash solicita AppsFolder solo si hay favoritos persistentes que correlacionar. También aprovecha publicaciones válidas del Grid en la misma visita. Una publicación parcial permite mostrar únicamente identidades exactas presentes, con aviso. Un resultado tardío, pendiente o fallido retira la proyección accionable. Las referencias ausentes siguen en preferencias conforme a 06.3. Una lectura de organización bloqueada deja el Dash indisponible. Cada página consulta como máximo ocho iconos en la misma cola del catálogo y usa un icono de Windows para entradas sin imagen. No se muestran indicadores de ejecución. El inventario observacional no acredita de forma general una correspondencia actual e inequívoca con las identidades de AppsFolder.

Intro o doble clic vuelve a comprobar generación, identidad exacta y pertenencia a favoritos, y abre el Grid en **Favoritos**, seleccionando esa entrada. El gesto carece de autoridad operativa. El Grid conserva sus propias condiciones de lanzamiento, así como su actualización al entrar, y la autoridad de las pruebas acreditadas sigue vinculada a su visita. Cuando se cierra el Grid se retiran revisiones, permisos, captura de arrastre, búsqueda y selección. El catálogo e iconos admitidos pueden servir durante la misma visita a Overview. Cuando se cierra Overview se cancela el trabajo pendiente y se estaciona el STA, sin borrar las preferencias. El canal de eventos existente sigue drenando cancelaciones y terminación.

## Fuentes consultadas el 30 de diciembre de 2026

- Base oficial `9c9c2d004bd2c17d28ff62107d9055fd844175a4`. `app/main.cpp` (`transition`, `barrier`, `topology_changed`), `ApplicationGrid` (`complete`, `close`, `revoke_launch`) y `ApplicationSource::run`. [Código de referencia](https://github.com/RenatoA2508/GWinNOME/tree/9c9c2d004bd2c17d28ff62107d9055fd844175a4).
- Posicionamiento sin activación, selección de área útil y rectángulo visible de DWM, según las fichas de Win32 consultadas. [SetWindowPos](https://learn.microsoft.com/windows/win32/api/winuser/nf-winuser-setwindowpos) · [Posicionamiento multimonitor](https://learn.microsoft.com/windows/win32/gdi/positioning-objects-on-a-multiple-display-setup) · [DWMWA_EXTENDED_FRAME_BOUNDS](https://learn.microsoft.com/windows/win32/api/dwmapi/ne-dwmapi-dwmwindowattribute).
- Formato localizado de fecha corta y hora sin segundos. [GetDateFormatEx](https://learn.microsoft.com/windows/win32/api/datetimeapi/nf-datetimeapi-getdateformatex) · [GetTimeFormatEx](https://learn.microsoft.com/windows/win32/api/datetimeapi/nf-datetimeapi-gettimeformatex).
