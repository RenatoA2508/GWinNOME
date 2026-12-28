# 02 · Diseño experimental

Un panel Win32 con controles nativos ES/EN y una escena top-level propia. A rasteriza por invalidación en Direct2D HWND, con DirectWrite compartido. B renderiza contenido propio BGRA8 premultiplicado en una swap chain de composición y conserva un visual que admite cambios de opacidad y transformación independientes de la rasterización. C agrega rectángulos DWM al destino top-level ordinario y usa chrome fuera de los rectángulos como alternativa. D incorpora texturas WGC mediante la misma ruta Direct2D de composición.

El propietario Win32 serializa el modelo, el dispositivo y los cambios de topología. WGC usa callbacks de WinRT acotados a señalización, sin acceso a HWND, GPU ni modelo. El consumidor limita el drenaje, descarta generaciones anteriores al destruir la sesión y vuelve a comprobar la elegibilidad antes de publicar. Cada pool consta de dos buffers. El contenido más reciente necesario para dibujar permanece en GPU dentro de la sesión. El cierre libera la sesión y la escena que podía mostrar el frame.

El ejecutable mantiene un hilo de aplicación. El recuento de proceso incluye hilos internos del sistema gráfico, COM, UIA y el pool WinRT. El asistente constituye un proceso observador por campaña. B retiene un visual con una superficie de contenido y propiedades animables. El orden de tarjetas dentro de esa superficie depende de Direct2D. Una jerarquía más profunda de visuales queda fuera de la prueba.

La selección de captura está limitada a registros de fixtures que crea el laboratorio en el mismo hilo. Se verifica HWND top-level, proceso/hilo, identidad del registro y protección conocida mediante afinidad. La alternativa del selector general carece de una equivalencia documentada entre el ítem devuelto y el HWND propio. Se utiliza CreateForWindow sobre el registro validado tras acción explícita, nunca CreateForMonitor. La sesión conserva indicadores y carece de salida de píxeles. Cambiar proveedor, ocultar, minimizar el destino, perder sesión o perder dispositivo descarta toda captura. Una sesión incierta queda sin reanudación automática.

El modelo usa DIP para layout, rectángulos físicos cliente para DWM y DComp, píxeles fuente para captura y coordenadas globales Win32 para monitores. La escena incluye tarjeta, identificación, alfa, clip, textos truncables y transformación de grupo. Los cambios de DPI crean recursos apropiados y cancelan la transición que ya usaba otro tamaño. Política pura para geometría, tiempo y recursos. Recuperación limitada a un intento sobre un incidente y panel Win32 opaco sin dependencias gráficas. Un supervisor invocado como prueba posee el objeto de proceso del hijo desde su creación. El tiempo de espera limita solo al supervisor.

El alfa de la escena afecta el resultado visual. Los HWND mantienen la entrada ordinaria de Windows. El panel añade explícitamente rol y acciones UIA a sus botones, después de observar que la proyección nativa en esta sesión no devolvía roles Button. El proveedor responde a consultas sin depender del dispositivo y publica el comando en el hilo propietario.

## Referencias

Contratos de Microsoft Learn consultados el 27-12-2026, vinculados por símbolo. La revisión del SDK aplicable se registra en el manifiesto de compilación.

| Contrato | Uso experimental |
|---|---|
| [DirectComposition, Commit](https://learn.microsoft.com/en-us/windows/win32/directcomp/basic-concepts) | Árbol, propiedad animable y cambios agrupados. |
| [DWM, DwmRegisterThumbnail](https://learn.microsoft.com/en-us/windows/win32/dwm/thumbnail-ovw) | Relación rectangular entre HWND top-level. La posición relativa a los visuales es una pregunta experimental. |
| [DWM, DwmGetCompositionTimingInfo](https://learn.microsoft.com/en-us/windows/win32/api/dwmapi/nf-dwmapi-dwmgetcompositiontiminginfo) | Temporización de escritorio con HWND nulo. Las tasas declaradas y los campos QPC de DWM no identifican fotogramas atribuibles al laboratorio. |
| [D2D, alpha modes](https://learn.microsoft.com/en-us/windows/win32/direct2d/supported-pixel-formats-and-alpha-modes) | BGRA8 y alfa premultiplicado, antialias de texto en escala de grises sobre alfa. |
| [DirectWrite, IDWriteTextFormat](https://learn.microsoft.com/en-us/windows/win32/directwrite/introducing-directwrite) | Texto Unicode, recorte y elipsis. |
| [D3D11CreateDevice](https://learn.microsoft.com/en-us/windows/win32/api/d3d11/nf-d3d11-d3d11createdevice) | Adaptador por defecto y compatibilidad BGRA. |
| [DXGI, CreateSwapChainForComposition](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_2/nf-dxgi1_2-idxgifactory2-createswapchainforcomposition) | Flip secuencial, escalado stretch, contenido de visual; expiración de buffer separada de visibilidad. |
| [DXGI, device removal](https://learn.microsoft.com/en-us/windows/uwp/gaming/handling-device-lost-scenarios) | Detectar removed/reset y recrear recursos. |
| [DXGI, QueryVideoMemoryInfo](https://learn.microsoft.com/en-us/windows/win32/api/dxgi1_4/nf-dxgi1_4-idxgiadapter3-queryvideomemoryinfo) | Uso y presupuesto por segmento y nodo del proceso. |
| [WMI, Win32_PerfRawData_PerfProc_Process](https://learn.microsoft.com/en-us/previous-versions/aa394323(v=vs.85)) | CPU acumulada por proceso y Timestamp_Sys100NS en unidades de 100 ns. |
| [WGC, frame pool](https://learn.microsoft.com/en-us/windows/apps/develop/media-authoring-processing/screen-capture) | Comprobar soporte, tratar cierre y cambio de ContentSize, acotar referencias. |
| [WGC, CreateForWindow](https://learn.microsoft.com/en-us/windows/win32/api/windows.graphics.capture.interop/nf-windows-graphics-capture-interop-igraphicscaptureiteminterop-createforwindow) | Ítem exacto derivado de HWND local validado. |
| [Windows.UI.Composition, visual layer](https://learn.microsoft.com/en-us/windows/apps/develop/composition/visual-layer) | Alternativa retenida con visuales y animaciones; el hosting Win32 requiere un contrato de interop adicional. Hipótesis pendiente de un caso concreto que DComp no cubra. |
| [Per-Monitor V2, WM_DPICHANGED](https://learn.microsoft.com/en-us/windows/win32/hidpi/high-dpi-desktop-application-development-on-windows) | DPI por ventana y recreación al mover superficies. |

Los estudios de [GNOME/Mutter](../GNOME_ANALYSIS.md), [Seelen](../SEELEN_ANALYSIS.md) y [fuentes fijadas](../SOURCES.md) conservan hechos y revisiones históricas de GNOME Shell 50.6, Mutter 50.6 y Seelen. Un actor de Mutter pertenece al compositor y carece de equivalente de autoridad en una app Win32 ordinaria. La evidencia previa de [01A](PHASE_01A_CLOSURE.md) confirma relaciones sintéticas en su alcance. La integración C, el desempeño y la calidad del orden son hipótesis del nuevo ensayo. [D59–D74](PHASE_02_OWNER_APPROVAL.md) son la decisión aprobada, [resultados](PHASE_02_RESULTS.md) identifica evidencia nueva.
