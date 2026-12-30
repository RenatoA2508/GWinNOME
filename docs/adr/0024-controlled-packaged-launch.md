# ADR 0024 · Controlled packaged application launch

**Status** Accepted under D209 within the accredited D200–D205 and D207 scope. [Closure](../experiments/PHASE_06_02_C_CLOSURE.md). [Mandate](../experiments/PHASE_06_02_C_OWNER_MANDATE.md).

The integrated opt-in admits only the three exact packaged AUMIDs. A descriptor binds the manifest application to the package family and the registered full package name. Discovery and revalidation use current-user deployment metadata. A changed package invalidates the descriptor until a new catalog generation. The Win32 and packaged targets share the visible-selection permit and UI. Backend and identity are separate correlated permit fields.

The existing temporary STA uses the public ApplicationActivationManager COM server for the Windows.Launch request. Out-of-process COM lets Windows retain activation arguments independently of the temporary caller. ShellExecuteExW remains the direct Win32 adapter. Alternatives considered include AppsFolder verbs, which broaden shell delegation, and calling the package executable, which substitutes a file path for the registered activation contract.

HRESULT, PID, process identity, process reuse and window effects have separate oracles. Session and generation barriers apply before dispatch. Package registration and COM activation remain separate OS calls. Closing the UI is independent of the worker. Windows owns foreground and the effect of a dispatched request. [Design](../experiments/PHASE_06_02_C_DESIGN.md).
