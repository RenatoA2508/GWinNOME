# 07.2 · Recuperación independiente

El recuperador se ejecuta con la cuenta estándar y en la misma sesión de consola de la reserva. Puede iniciarse desde Administrador de tareas con **Ejecutar nueva tarea**, usando la ruta del mismo `gwinnome.exe` y sin marcar la elevación.

```text
"C:\ruta\gwinnome.exe" --recover --es
```

La instancia solicita la retirada cooperativa y espera una confirmación acotada. Si el propietario salió, verifica el área útil directamente. Comprueba dos observaciones del mismo Explorer y las áreas útiles y topología completas, separadas al menos 250 ms. El diálogo indica el resultado. Desde una consola se puede usar `Start-Process -Wait -PassThru` para consultar el código de salida.

| Código | Significado |
|---|---|
| 0 | Restitución comprobada con la base registrada. |
| 2 | Diario ausente en esta sesión. |
| 3 | Recuperación no disponible, concurrente o diario inválido. |
| 4 | Restitución sin verificar, propietario aún pendiente o terminación declinada. |

Si el propietario queda bloqueado y el diario identifica inequívocamente una reserva pendiente, usar la ruta de escalamiento explícita.

```text
"C:\ruta\gwinnome.exe" --recover --terminate-owner --es
```

La ruta vuelve a pedir retirada cooperativa. Solo ofrece terminar el propietario si coinciden sesión, usuario, ruta ejecutable, PID y tiempo de creación. Verificar el PID de la instancia de prueba en Administrador de tareas antes de confirmar. La confirmación mantiene retenido el handle del proceso y vuelve a cotejar propietario, generación y estado antes de actuar. La muerte del propietario y la restitución son comprobaciones separadas.

Ante conflicto, conservar el archivo privado `%LOCALAPPDATA%\GWinNOME-07.2-<sesión>.bin`. El formato guarda identidades de proceso, etapa, causa y geometría. Si cambió la topología, restablecer la disposición original cuando sea posible y repetir la verificación. En caso de corrupción, conservar el archivo y usar el modo flotante o `--safe-mode`. Los operadores deben conservar el diagnóstico incluso cuando recuperen el acceso desde Windows. Mantener los diarios originales fuera del repositorio y del ZIP saneado.
