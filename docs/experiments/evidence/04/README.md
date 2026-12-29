# Custodia de evidencia · GWinNOME Core

La validación de la corrección posterior y sus binarios constan en
[el expediente de seguimiento](event-followup/README.md).

Fecha local 28-12-2026. Revisión ensayada
`07c28f68a705333141faa55802106e490aabfc47`. La raíz se configuró con Visual
Studio 17 2022 x64 y SDK 10.0.26100.0 en la G16. Entorno y resultados detallados
en [PHASE_04_RESULTS](../../PHASE_04_RESULTS.md). Los originales y el exportado
de prueba se conservan en `out/core04/evidence/` en el checkout de Renato. El
repositorio contiene las trazas saneadas. Se sustituyó la ruta absoluta del
checkout por `<checkout>` y se normalizaron los archivos a UTF-8 sin BOM y LF.
Las huellas saneadas corresponden a esos bytes, antes de cualquier conversión
CRLF del cliente Git. Las trazas de prueba solo muestran detalles del fixture
sintético y agregados de Core.

| Archivo | Original SHA-256 | Saneado SHA-256 |
|---|---|---|
| [configure.log](configure.log) | `5c4f5f2404b02f923b1a7f6fd9f0bb2a2081f3d6a7178ffa2a94910a769066cd` | `6ea60f13d3a882d788eac0158cfd6c0c05f7ede9c3b33463abd69539a8b9dbb0` |
| [build-Release.log](build-Release.log) | `f550fade74cca5b443d4b7c9ab0a334e0530d96cf3ad7147d90b944204011b26` | `f187d598b11301090d8db4b2b6a13af861f9abc7dc471ebc33bade7babd5cb18` |
| [build-Debug.log](build-Debug.log) | `d711a0c97c965e0a4c4c922b3d3df603152bc191a714eead9e42c4aa9685bf54` | `ee0098a053fcd024b8d758914aca7640bef72407d94489e430b96e4ecde82388` |
| [ctest-Release.log](ctest-Release.log) | `5ec708dfe2cc3a21abf2e4f548ae7070b5f2fc4173ad7de2992aaecc498bbfde` | `8b4d83227218f1a98b3b0c487ac9d556df1f706e6741236374d55b88a9dab4a4` |
| [ctest-Debug.log](ctest-Debug.log) | `a66a970e71ffc6a4eebd83225dfa526934b72bbf602c1726fa72f19f6f11a66d` | `6d68d37efef95b861de75f30d438d5fac5e4c04f3631c4d458056373e6568ab3` |
| [01b-release-build.log](01b-release-build.log) | `22f2150fdb860f9227c4a678e5010a75841af3a1d91269f20a4764c652d76ebf` | `227b2f869fb5db77d428f97d7c636df644637b9e24a03e0e87be2232a7ccef67` |
| [01b-release-ctest.log](01b-release-ctest.log) | `0cbc6f463e4022f8c6ccaf75efd4dad60567768bdbec8582b3488b9592fdc4cd` | `de92acc3467c7a1b39442a5e6ef913f16372bfa55ad9f5fd52832691353e685a` |
| [linux-wsl.log](linux-wsl.log) | `f333891ffb62df8427e224d7174a9416b33f440635a9a0938ab2abb82df34128` | `f5d42e225132c4ab16dd34c217dfd4bccad2b1d6ed977a2b863a16aeced5e419` |
| [quiet-Release.log](quiet-Release.log) | `9679091f0d2a23d779c547b9e598bf8d2b293a6280e97812958181e0eb585840` | `ba150e15763fb52a0db046ff068cd2e355167b039cf58901a64836b4aa8ec614` |
| [binary-review.log](binary-review.log) | `6f50e8fd10622eb93a2b83dfcc411559661528a60a5cec653ad58188d0c8c482` | `d7e8cf94e03fb25f7cff2eae7f80478b8516f0824cda256314f55a979af814ec` |
| [export-Release.log](export-Release.log) | `f42c116a195b4af2d4e82dad95afafcc19e9980f40ecb73f548c83c2d0516b04` | `d30874db368e32c130c756bacc2624cfe3f95442b292575bd2625ce9cad80e6b` |
| [export-Release-native.log](export-Release-native.log) | `be12de4cfc2b8db52a3135332bb9cd1cec9e38bfc51ebd87b4dd0bbc6d7d85c3` | `5b788159378ec6e42622e82a71a9e44a6abb7ba75197bf660a4b3b9f279de22c` |
| [export-observed-Release.log](export-observed-Release.log) | `bde1d39c536e5f99fb80a0add98bee00d6a6dca43e50741b8b13dd4ba4f845e7` | `30643ad691e0cc1b3b46f3898cee8077abff53545aa2b853ed4bc8314eceff19` |

## Binarios locales y reproducción

- `out/core04/app/Release/gwinnome.exe` SHA-256
  `ec53205e1076e53dba8cc247626acca76c72cc8ba6d29d344f1a47f547f9f1be`.
- `out/core04/app/Debug/gwinnome.exe` SHA-256
  `d2c88163972700794229bf9dd05aec25e5062368a5f820ec300da18af0077b13`.
- El exportado real de prueba permanece como
  `out/core04/evidence/observed-export-Release.txt`. SHA-256
  `e9671d28c99e8e8c63b0d6bad5112209262cc3314ec5d3ed16d02f26d56444a8`.
  Incluye PID local y diagnóstico agregado. Se conserva fuera de Git.
  La sonda directa observó D2D/DirectWrite. La automatización de un nombre
  personalizado no se verificó. El diálogo confirmó el nombre por defecto y
  la comprobación del archivo exportado salió 0.

Seguir el [procedimiento de compilación](../../../WINDOWS_DEVELOPMENT.md#fase-04--gwinnome-core)
y guardar la revisión antes de reconfigurar. Batería dirigida en ambas
configuraciones con `ctest -C <config> -R '^(core\.|state\.|workspace\.)' -V`
desde el directorio de build. Ejecutar 01B inmediatamente después de compilar
cada configuración o desde directorios de binarios distintos.
La verificación Release aislada usó `out/core04-reg-release`, objetivos
`window_state_tests gwin-window-observer gwin-window-fixture` y
`ctest -C Release -R '^state\.' -V`. Salió 0.
La serie adicional de recursos usó
`ctest -C Release -R '^core.windows.quiet$' -V --repeat until-fail:3`. Salió 0.

En WSL se compiló mediante
`g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic -I. core/state.cpp tests/unit/state_tests.cpp -o out/core04/evidence/linux-core-tests`,
y se ejecutó el binario con cada caso en el orden del log. Es Ubuntu bajo WSL.
La ejecución Fedora 45 de la revisión corregida se conserva en este mismo inventario.

La verificación del binario Release usó `dumpbin /HEADERS /IMPORTS` y la
extracción del manifiesto con `mt.exe`. Ambos salieron 0. El scan de llamadas
excluidas en las fuentes del producto devolvió 1 (sin coincidencias).
Para repetir la exportación, abrir Diagnóstico en una instancia propia,
pulsar Exportar, confirmar un destino local nuevo y comprobar la revisión y los
contadores del archivo. La exportación con nombre elegido y el recorrido físico corresponden a la
revisión corregida y constan en el informe de Renato enlazado abajo.

## Fedora 45 nativo

Renato ejecutó el portable Release en `ea6b8140125ef2de41cccad8a199a42efc566d7c`
el 28-12-2026. Los originales permanecen en
`out/core04-fedora/Testing/Temporary/`. Se verificaron **11 PASS** en
`LastTest.log` y once entradas en `CTestCostData.txt`. En la copia
versionada de `LastTest.log` se sustituyó la ruta absoluta del checkout por
`<checkout>` y se retiró la línea en blanco final. El archivo de costes es idéntico al
original. Se calcularon las huellas directamente sobre los bytes recuperados,
sin regenerar los registros.

| Registro | SHA-256 original | SHA-256 versionado |
|---|---|---|
| [LastTest.log](fedora45/LastTest.log) | `816ea8361a05e78f1abc9b55bb74647b9caaf54daa3018e1bf1c674642bba6c3` | `77f258d4555a72d883b1513d390481f24c7cea8b0a120d15be648b4bf3f2eb8a` |
| [CTestCostData.txt](fedora45/CTestCostData.txt) | `e3d7c09a7739264cbdcfc81cafa22818a930855e920cb3a7cc12493514c47490` | `e3d7c09a7739264cbdcfc81cafa22818a930855e920cb3a7cc12493514c47490` |

El directorio contenía esos dos archivos. No había `LastTestsFailed.log`.
No se localizó una copia independiente de la salida de consola con el
tiempo total real. Entorno, comandos y total comunicado constan en el
[registro físico y portable](../../PHASE_04_PHYSICAL_PORTABLE.md).

## Recorrido físico del propietario · Release corregido

El [registro físico](../../PHASE_04_PHYSICAL_PORTABLE.md#windows-en-la-g16--observaciones-comunicadas-por-renato)
conserva el relato de Renato, los campos comunicados de las tres capturas
de #350 y los valores de un diagnóstico exportado. Las imágenes y el
archivo exportado original no están en el checkout consultado y carecen
de huella verificable aquí. El SHA-256 del Release corresponde a la
[custodia Windows previa](event-followup/README.md); no se localizó el
ejecutable Windows en este checkout Fedora. Las trazas y huellas históricas
de Windows se conservan bajo sus revisiones respectivas.
