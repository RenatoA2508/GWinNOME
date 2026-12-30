# Demostración de cinco minutos · 06.1-B

Desde la raíz del repositorio, abre la compilación Release en la sesión estándar de la G16. Para probar Debug sustituye `Release` por `Debug`.

```powershell
.\out\phase061b\app\Release\gwinnome.exe --overview --es
```

1. Abre **Aplicaciones**. Busca `vis stu cod`, `adm tar` y `bloc not` si esas aplicaciones están en AppsFolder. Prueba `adm tár` y mayúsculas. Repite con `--en` para comprobar los alias bilingües donde cambie el nombre visible.
2. Escribe `adt` y `at` para Administrador de tareas, `bn` para Bloc de notas y `dmw` para Diagnóstico de memoria de Windows. Si está instalado WhatsApp, compara `wp` con `wpp`. Prueba una búsqueda sin resultados.
3. Marca una favorita de sesión, borra la consulta y comprueba que aparece primero. Escribe el nombre exacto de otra aplicación y verifica que manda la relevancia. Selecciona con ratón o flechas. Edita la consulta hasta ocultar la selección y vuelve a mostrarla. Comprueba que no se transfiere a otra entrada por posición.
4. Actualiza con F5 con una consulta activa. Comprueba que el resultado conserva la consulta. Enter y doble clic seleccionan dentro de la cuadrícula. Escape vuelve a Overview con foco en **Aplicaciones**. Cierra Overview y después el Inspector.

Los ejemplos dependen del nombre publicado y de la presencia de cada aplicación. Los alias de identidad siguen disponibles con el nombre localizado correspondiente. [Algoritmo y resultados](PHASE_06_01_B_RESULTS.md).
