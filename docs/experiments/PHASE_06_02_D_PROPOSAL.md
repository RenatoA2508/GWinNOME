# 06.2-D · Application Launch Coverage and Consolidation · propuesta

Propuesta histórica bajo D206. La implementación pasó al [mandato 06.2-D](PHASE_06_02_D_OWNER_MANDATE.md). Objetivo conseguir una política común verificable, con altas por datos revisables y comprobaciones acotadas en vez de ramas de código por aplicación.

| Clase | Evidencia para admitir una entrada | Representantes propuestos |
|---|---|---|
| Win32 administrada | Identidad exacta, registro de instalación y editor, ruta final local en una raíz protegida, política normal de privilegios, argumentos vacíos y sin redirección. Renovar por generación y revalidar antes del despacho. | Edge como control y Word como candidato observado en Inicio con identidad Microsoft.Office.WINWORD.EXE.15, todavía por correlacionar con la instalación y una ruta directa. |
| Win32 instalada por usuario | Procedencia de instalación por usuario, cadena editorial y evidencia del código o payload que se carga realmente. Proponer un manifiesto verificable del editor o una cadena de instalación que garantice integridad de los componentes relevantes. Comprobar sustitución, actualizaciones, redirecciones y permisos efectivos. | VS Code y su payload versionado. La localización por usuario por sí sola no decide elegibilidad. La firma del ejecutable tampoco acredita todo el payload. |
| Empaquetada | Familia e identidad de aplicación exactas, inscripción vigente para el usuario, firma y estado aceptables, manifiesto y contrato público comprobados. Renovar el nombre completo dentro de la misma familia y aplicación. | Bloc de notas o Paint para escritorio empaquetado y Calculadora para una entrada diferente. |

## Cobertura observacional en la G16

Una lectura de Get-StartApps devolvió 143 filas. 45 AUMID coincidieron con familias de paquetes registradas para el usuario y 98 quedaron en otras categorías. La muestra acotada de 32 accesos directos, hasta 16 por cada raíz Inicio de usuario y máquina, produjo 2 ejecutables directos en rutas administradas como candidatos, 3 directos en LocalAppData, 8 rutas de acceso directo con argumentos, 2 formatos excluidos y 17 ambiguos o fuera de las raíces examinadas. Las categorías de muestra tienen precedencia por argumentos y no equivalen a elegibilidad. No se resolvió el contenido ni se invocó ningún acceso directo. [Evidencia observacional](PHASE_06_02_C_RESULTS.md).

## Alta, cambios y puertas

Proponer un registro declarativo versionado con identidad, clase y restricciones. El resolvedor común verifica los metadatos actuales y entrega un descriptor inmutable. La política aprobada puede admitir entradas explícitamente autorizadas con evidencias de identidad y procedencia, una prueba funcional corta y el banco común de seguridad. Una actualización válida del mismo editor, identidad y clase exige revalidación y puede renovar sin recompilar. Una ambigüedad retira autoridad. Una nueva clase, cambios de editor o privilegios, argumentos, protocolos o redirecciones requieren una decisión adicional.

Los alias de consola, scripts, documentos, rutas remotas, instalación bajo demanda y destinos Shell arbitrarios quedan fuera de esta propuesta. Recuperar una ventana existente y pedir una ventana nueva necesitan sus propios oráculos y autorización. La observación de Renato en 06.2-B demuestra aperturas visibles de Edge en esa sesión, sin establecer una garantía general de reutilización.
