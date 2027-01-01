# 08.2-A · Expediente estático de ABI en G16

**D295 en REVIEW.** La evidencia estática de las lecturas candidatas se amplió en la G16. D299 confirmó adquisición e identidad del objeto y localidad RPC de otro proceso en la misma máquina. Quedan pendientes la atribución concreta del servidor y dos revisiones independientes. El registro de contratos sigue vacío. C01–C03 están sin calificar y A01–A09 quedan NOT MEASURED para la ruta privada. [Mandato](PHASE_08_02_A_OWNER_MANDATE.md) · [Revisión de referencia](PHASE_08_02_A_CONTRACTS.md)

El análisis de esta página corresponde al cotejo estático anterior. D299 observó MTA en el cliente, confirmó identidad mediante IUnknown y liberación de referencias, y cotejó el proxy cargado con el registro efectivo. El apartamento de la instancia servidora y la relación de esa instancia con los PDB y NDR exactos siguen pendientes de corroboración. [D299](PHASE_08_02_A_D299.md)

## Evidencia directa de G16

Se enumeraron módulos por metadatos del único Explorer de la sesión estándar. Se registraron versión, SHA-256 y CodeView de sus archivos en disco con MSVC Dumpbin 14.44 y se cotejaron los PDB públicos recuperados por GUID y edad con DbgHelp. La enumeración acredita módulos cargados en la muestra. La huella corresponde al archivo en disco. La ruta de consulta analizó archivos y registro en solo lectura, sin activar COM, adjuntar un depurador ni leer la memoria de Explorer. Los GUID de abajo identifican símbolos públicos y contratos de interfaz. [Símbolos públicos y privados](https://learn.microsoft.com/windows-hardware/drivers/debugger/public-and-private-symbols)

| Módulo observado en Explorer (Windows 11 Pro x64 26300.10251) | Versión de archivo | PDB · GUID, edad 1 |
|---|---|---|
| `Explorer.exe` | 10.0.26100.10248 | `explorer.pdb` · `06F7DA19-5EDB-38AC-371D-37E9884D086B` |
| `shell32.dll` | 10.0.26100.10248 | `shell32.pdb` · `DC40DF62-B945-AB9B-2F6B-F7F5036F43EB` |
| `twinui.pcshell.dll` | 10.0.26100.10248 | `twinui.pcshell.pdb` · `21EBF8C7-535E-EFCF-FBA4-3869628C0C28` |
| `ActXPrxy.dll` | 10.0.26100.9818 | `ActXPrxy.pdb` · `6C1A06C8-0561-7391-2B5F-1BB711725A90` |
| `combase.dll` y `rpcrt4.dll` | 10.0.26100.10248 | CodeView y huella en el registro local de la muestra. |

`HKLM\SOFTWARE\Classes` registra la clase candidata ImmersiveShell con AppID `316CDED5-E4AE-4B15-9113-7055D84DCC97`. La muestra no encontró `LocalServer32` en esa clase ni la clave CLSID para el SID de servicio candidato. Ambos IID de lectura están registrados con `ProxyStubClsid32` igual a `C90250F3-4D7D-4991-9B69-A5C5BC1C2AE6`. Su `InprocServer32` apunta a `ActXPrxy.dll` con `ThreadingModel=Both`. Ese atributo describe el proxy registrado. La muestra carece de evidencia del apartamento efectivo del objeto devuelto por `QueryService`. La presencia de implementación y proxy en Explorer apoya la hipótesis de servidor, con la ruta efectiva de adquisición aún pendiente.

## Concordancia PE, PDB y NDR

Los cuatro PDB devolvieron `unmatched=0`, edad 1, `public=1` y `types=0`. Los nombres decorados son evidencia de símbolos y se cotejaron con las entradas de vtable observadas en disco. Los RVA son relativos a cada imagen.

| Capacidad | Implementación estática en `twinui.pcshell.dll` | Registro y proxy estático en `ActXPrxy.dll` |
|---|---|---|
| C01 | La tabla de `CVirtualDesktopManager` para `IVirtualDesktopManagerInternal2` empieza en RVA `7CD570`. Slot 7 → `5B6840`, `GetDesktops` con salida `IObjectArray**`. | IID `53F5CA0B-158F-4124-900C-057158060B27`. Proxy `10450`, stub `105C0`, 25 entradas. Opnum 7 en `6A35A` con salida referida a IID `92CA9DCD-5622-4BBA-A805-5E9F541BD8C9`. |
| C02 | Misma tabla, slot 6 → `5B65B0`, `GetCurrentDesktop` con salida `IVirtualDesktop**`. | Mismo IID. Opnum 6 en `6A334` con salida referida a IID `3F07F4BE-B107-441A-AF0F-39D82529072C`. |
| C03 | Cadena de `CVirtualDesktop` en `7897F0`, slot 4 → `18C5E0`, `GetID` con salida `GUID*`. | IID `3F07F4BE-B107-441A-AF0F-39D82529072C`. Proxy `104F8`, stub `106D8`, siete entradas. Opnum 4 en `6A21E`, salida de 16 bytes compatible con GUID. |

En esta build el PDB distingue **dos IID** de gestor. La etiqueta `_IVirtualDesktopManagerInternalProxyVtbl` a RVA `10480` incorpora `4970BA3D-FD4E-4647-BEA3-D89076EF4B9C` y el stub de 20 entradas. La etiqueta con sufijo `2` incorpora el IID `53F5…` de la referencia externa y el stub de 25 entradas. Ambos remiten a las mismas descripciones NDR de los opnums 6 y 7, con tablas propias. Se comprobó el prefijo IUnknown 0–2 y las entradas intermedias 3–5 antes de las lecturas 6–7. La referencia de 26100.2605 usa otro nombre para el IID `53F5…`. Usar el nombre como sustituto del IID podría seleccionar un contrato diferente. [Referencia externa fijada](https://github.com/Ciantic/VirtualDesktopAccessor/blob/aac8fc6/src/interfaces.rs)

Las firmas candidatas usan el ABI x64 documentado: `this` en RCX, salida por puntero en RDX y `HRESULT` como entero de 32 bits en EAX. Concuerdan nombres decorados y descriptores NDR. Restan por corroborar el comportamiento de la colección y su orden, el apartamento, el contrato de referencias al otro lado de RPC, la semántica concreta de los retornos y las precondiciones del servicio. El diseño exige éxito con salida apta, liberación de referencias dentro del apartamento y retirada ante HRESULT adverso, salida nula, datos incoherentes o caducidad. La colección sin ventanas observadas no acredita ocupación. [ABI x64](https://learn.microsoft.com/cpp/build/x64-calling-convention) · [IObjectArray](https://learn.microsoft.com/windows/win32/api/objectarray/nn-objectarray-iobjectarray)

## Reproducción y decisión

1. En PowerShell x64, enumerar `Get-Process explorer` en el mismo `SessionId` y consultar `Modules` para los nombres de la tabla. Registrar ruta del archivo, `FileVersionInfo.FileVersionRaw`, `Get-FileHash -Algorithm SHA256` y `dumpbin /headers`, entrada `Format: RSDS`. Revisar ambas ramas `Classes` de HKLM y HKCU y los valores `AppID`, `LocalServer32`, `ProxyStubClsid32` e `InprocServer32`.
2. Recuperar únicamente los PDB que coincidan en GUID y edad del [servidor de símbolos de Microsoft](https://learn.microsoft.com/windows-hardware/drivers/debugger/microsoft-public-symbols). El volcado local usó `SymSetOptions(SYMOPT_EXACT_SYMBOLS)`, `SymLoadModuleExW` contra cada archivo PE, `SymGetModuleInfoW64` y `SymEnumSymbolsW` con el filtro `*VirtualDesktop*`. Verificar la cabecera de cada volcado antes de usar sus RVA.
3. Convertir cada RVA a offset de archivo con `PointerToRawData + RVA − VirtualAddress` de su sección PE. Para los slots C01–C03 leer el puntero x64 de ocho bytes y restar `ImageBase` antes de resolverlo a símbolo. Cotejar las cabeceras proxy y stub con `rpcproxy.h` del SDK 10.0.26100.0. Leer el IID apuntado, `DispatchTableCount` y las tablas de offsets de procedimiento y tipos desde `MIDL_STUBLESS_PROXY_INFO`; comparar los opnums y los descriptores de salida. Los originales del lector, volcado y cotejo quedan bajo `out/phase082a-right`. [Manifiesto SHA-256](evidence/08.2-a-d298/abi-static.sha256)

| Revisión independiente | Evidencia de estado y acción |
|---|---|
| Primera · adquisición y servidor | **Pendiente.** Sin informe recibido o localizado en el expediente y sin coincidencias en la búsqueda de GitHub del repositorio. Corroborar la cadena de clase, servicio, IID, servidor efectivo, módulos y apartamento en la G16 exacta, mediante una fuente que no requiera llamar a slots inciertos. |
| Segunda · ABI y vida | **Pendiente.** Sin informe separado recibido o localizado. Reproducir el cotejo de PE, PDB, IID y NDR, confirmar firmas, alcance y referencias, y emitir un dictamen independiente sobre la misma variante y archivos. |

El expediente estático procede de una sola revisión de implementación. Antes de habilitar código deben constar ambos informes, su procedencia y su coincidencia con el servidor y los archivos exactos. Después corresponde el cotejo aislado A01–A09 con Task View y cambios manuales de Renato. La evidencia anterior de aislamiento, timeout y rechazo por código 6 conserva su vigencia. [Guía](PHASE_08_02_A_MANUAL.md)
