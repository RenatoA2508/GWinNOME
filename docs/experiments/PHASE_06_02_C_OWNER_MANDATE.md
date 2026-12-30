# 06.2-C · Controlled Packaged Application Launch

Mandato expreso de Renato del 30 de diciembre de 2026. G16 acreditada, sesión local estándar y configuración experimental. Main y commits locales. Se aplican D79, D103 y D137.

| Decisión | Alcance |
|---|---|
| D198 | Cerrar 06.2-B como ACCEPTED WITH LIMITATIONS. |
| D199 | Aceptar ADR 0023 para la clase Win32 directa acreditada. |
| D200 | Integrar una ruta empaquetada. Candidatos Bloc de notas, Calculadora y Paint registrados para el usuario actual. |
| D201 | Evaluar y utilizar IApplicationActivationManager::ActivateApplication con AUMID exacto, argumentos vacíos y AO_NONE. |
| D202 | Verificar registro y vigencia por usuario, familia, paquete y aplicación del manifiesto. |
| D203 | Reutilizar selección, catálogo, búsqueda, gestos, permiso consumible y recuperación. |
| D204 | Distinguir despacho, HRESULT, PID, proceso nuevo, reutilización y efecto. |
| D205 | Mantener adaptadores separados y una sola cuadrícula en el modo experimental integrado. |
| D206 | Preparar 06.2-D documentalmente, incluida una política para instalaciones por usuario. |
| D207 | Reservar recuperación de ventanas existentes para una política distinta. Preservar D22 y D168. |

Los pilotos reales empaquetados quedan autorizados tras aprobar las pruebas dirigidas Release y Debug. Preservar las sesiones del propietario y separar arranque frío, instancia existente y efecto desconocido. 06.2-C requiere auditoría independiente y aprobación para su cierre. La implementación de 06.2-D y las fases posteriores requiere otro mandato.
