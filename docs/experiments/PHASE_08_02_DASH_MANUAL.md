# 08.2 · Recorrido físico del Dash en G16

Recorrido histórico del botón de 08.2. El flujo actual usa el [menú contextual de 08.2-A](PHASE_08_02_A_MANUAL.md#dash--alrededor-de-un-minuto).

Duración prevista de 90–110 segundos. Usar la sesión estándar con los dos monitores, el build Release ordinario y una aplicación que se quiera quitar y volver a marcar. Si el Dash tiene varias favoritas, conservar las demás. El banco automatizado usa un perfil aislado y cubre retirar la última.

```powershell
& .\out\phase082\app\Release\gwinnome.exe --es --overview
```

1. **Selección y foco (25 s).** Haz un clic izquierdo en una favorita. Debe seguir en el Dash, quedar enmarcada y ofrecer **Quitar de favoritas**. Pulsa Tab desde el icono y confirma el foco visible del botón. Si están activos ambos monitores, comprueba que las dos superficies siguen visibles.
2. **Retirada y búsqueda (35 s).** Activa **Quitar de favoritas** con Intro o con un clic. Comprueba que solo desaparece la seleccionada, que se conserva el orden y que el foco vuelve al Dash o a **Aplicaciones** si quedó vacío. Abre **Aplicaciones** y busca esa app. Su tarjeta debe seguir disponible y ofrecer **Marcar favorita**.
3. **Reinicio y restitución (40 s).** Si aparece el aviso de guardado, espera a que se retire. Cierra GWinNOME normalmente, vuelve a ejecutar el comando, comprueba que la app sigue fuera del Dash y vuelve a marcarla desde Grid. Si cambió su posición, colócala en la anterior arrastrando o con Ctrl+izquierda/derecha. Revisa que los iconos conserven su transparencia y que el botón quede separado de la fila de iconos. Si aparece **Cambios de organización sin guardar**, registra el aviso y el paso antes de cerrar.

Para comprobar el rótulo en inglés en una visita posterior, ejecutar el mismo comando con `--en` y comprobar **Remove from favorites**. El resultado general y cualquier incidencia se registran por separado de la automatización.
