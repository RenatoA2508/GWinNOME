# Custodia · seguimiento del recorrido físico

G16, Windows 11 x64 26300.10251, sesión interactiva estándar. SDK
10.0.26100.0, MSVC 19.44.35230 y CMake/CTest 3.31.6-msvc6.
Revisión corregida `8181c3ddfd2431d3209ffc22b931771688771da9`.
Los originales permanecen en `out/core04-followup/`. Las copias de esta
carpeta sustituyen la ruta del checkout por `<checkout>` y normalizan a
UTF-8 y LF, sin espacios de fin de línea.

| Registro | SHA-256 original | SHA-256 normalizado |
|---|---|---|
| [Baseline](baseline-final.log) | `ff9cbb9db2c1d0733508f18a15987bc29f0850167ecf5938ad8486bd16e33f90` | `32d3901b70608c1f66a0cfec31552723f10a75197be2e2ffeb6384be12d19cfd` |
| [Build Release](build-Release.log) | `c877a732c17650ef9e5d188e17439f9d101a29c6c9658ca55e794f7de7fb2aca` | `63fb419d51c7d223b6a24ece457977f79aec03a6b1b9d8f268754372bfcb7fdb` |
| [Build Debug](build-Debug.log) | `813797f6ce82e431f0bc4c54027e08c9a2bb7f47ff1cc927c273798340ff65d1` | `a7fdfc0cc4ab7179d5808cfdac3a1595ff3521897ca6370f6dd90912244876bb` |
| [CTest Release](ctest-Release.log) | `423fded6d673c6146af674e448017e4ffc833a631ab7473534acf619a4e2464f` | `e2fdc03791cd621d093007d2bb1e0ca056b0babc255b70c59c81976cbc4ba095` |
| [CTest Debug](ctest-Debug.log) | `17e86f479c8eadd600416308f25947e1c21c959a6477ef68655e0d919993416b` | `8b40c9e661a8a03c3a154b74f6b938b201d17c73fbf23c249d80837cc024e47f` |

Binarios locales bajo `out/core04-followup`.

- `baseline/gwinnome.exe`, Release anterior.
  `ec53205e1076e53dba8cc247626acca76c72cc8ba6d29d344f1a47f547f9f1be`.
- `build/app/Release/gwinnome.exe`, Release corregido.
  `66c7c0fb86c1324477b66a5ab84ac27bd0e04913cb174c8149bfafcaf2d3c383`.
- `build/app/Debug/gwinnome.exe`, Debug corregido.
  `c22dbeb3c22abf6983e92ffbe7bcaddb17dd4b145e7bbbd4a2332614201292d0`.

## Reproducción

Desde la raíz en PowerShell estándar, con CMake y CTest del mismo entorno de
Visual Studio. Ejecuta la batería inmediatamente después de compilar cada
configuración. El binario histórico de pruebas 01B comparte ruta de salida.

```powershell
$b = 'out/core04-followup/build'
$r = '^(core\.|state\.(identity|lifecycle|overflow|delayed|incremental|intake)$|workspace\.(membership|generations)$)'
cmake -S . -B $b -G 'Visual Studio 17 2022' -A x64
foreach ($c in 'Release','Debug') {
    cmake --build $b --config $c --target gwinnome gwin-core-tests gwin-core-native-tests window_state_tests workspace_tests
    ctest --test-dir $b -C $c -R $r -V
}
$old = (Resolve-Path 'out/core04-followup/baseline/gwinnome.exe').Path
& "$b/tests/Release/gwin-core-native-tests.exe" baseline-churn $old
& "$b/tests/Release/gwin-core-native-tests.exe" quiet $old
```

La secuencia comparativa y los límites están en el
[informe del hallazgo](../../../PHASE_04_EVENT_FOLLOWUP.md).
