# 07.1-B · Dash integrado

[Mandato D253–D257](PHASE_07_01_B_OWNER_MANDATE.md) · [ADR 0028 Accepted](../adr/0028-companion-top-bar-and-dash.md)

## Lanzamiento y autoridad

Dash y Grid comparten el propietario UI del catálogo, un `ControlledLaunch`, un `launch::Gate` y una única ranura de envío. El mismo código valida ambos tipos de gesto. Dash utiliza el ListView enfocado y su fila visible, vinculada a la generación actual del catálogo y la identidad exacta de 06.2. El permiso conserva la comprobación de pulsación y liberación, origen de entrada, coincidencia de fila, sesión, primer plano y plazo. El worker conserva la revalidación del destino y el compromiso atómico con la revocación. Windows decide el efecto del lanzamiento.

Intro o doble clic solicita la apertura directa. La vista informa si el modo experimental está apagado, el destino está pendiente, carece de autoridad o requiere F9. Los perfiles sujetos a revisión requieren F9 sobre la favorita visible en la visita actual y un gesto posterior. Pasar al Grid, actualizar el catálogo o cerrar Overview retira esa revisión. Selección, pérdida de foco, reorganización y límites de sesión retiran permisos en vuelo. **Aplicaciones** abre Grid con su visita propia. D254 extiende dónde se puede expresar el gesto, con los perfiles, el vínculo G16 y el opt-in de 06.2.

## Presentación y orden

El ListView nativo aplica `LVS_EX_HIDELABELS` y `LVS_EX_INFOTIP`. El manifiesto solicita Common Controls v6 de Windows para estos estilos. Sus filas conservan el nombre completo y se usa el tooltip nativo. La fila centrada reúne iconos de tamaño uniforme, **Aplicaciones** y controles de página cuando hacen falta. El ancho limita la página a un máximo de ocho iconos. Se usan el caché de 07.1, recursos de Windows y colores de sistema en alto contraste.

El arrastre del ListView captura solo durante el gesto, muestra la posición de inserción con un control estático propio y cancela al perder captura, pulsar Escape, cambiar la proyección o soltar fuera. Ctrl+Izquierda o Ctrl+Derecha mueve la selección dentro de la página. Una reorganización valida la generación y ambas identidades antes de usar `Organization::relocate`. Dash cambia los puestos de las favoritas presentes y conserva los puestos de las referencias retiradas. Grid utiliza la misma organización y el mismo almacén, incluidas la validación de revisión en disco y la copia de recuperación. La escritura no otorga permisos y un error de persistencia se informa en la superficie.

Fuentes consultadas el 30 y 31 de diciembre de 2026 sobre la base `22cad49`. `ApplicationGrid::launch_input`, `ControlledLaunch::start` y `ControlledLaunch::run` conservan los oráculos de 06.2. `Organization::relocate` y `OrganizationStore::save` preservan la organización local. Las consultas Win32 respaldan `FavoritesDash::create` e `info_tip` y documentan la marca del ListView explorada durante el diagnóstico. [Estilos de ListView](https://learn.microsoft.com/windows/win32/controls/extended-list-view-styles) · [LVN_GETINFOTIP](https://learn.microsoft.com/windows/win32/controls/lvn-getinfotip) · [LVM_SETINSERTMARK](https://learn.microsoft.com/windows/win32/controls/lvm-setinsertmark) · [Manifiesto de Common Controls v6](https://learn.microsoft.com/windows/win32/controls/cookbook-overview).
