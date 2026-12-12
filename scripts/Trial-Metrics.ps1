Add-Type -AssemblyName System.Windows.Forms
if (!('TrialMetrics' -as [type])) {
    Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class TrialMetrics {
    [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr hwnd);
    [DllImport("user32.dll")] public static extern int GetSystemMetrics(int index);
    [DllImport("kernel32.dll", SetLastError=true)] static extern IntPtr OpenProcess(uint rights, bool inherit, int pid);
    [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr handle);
    [DllImport("kernel32.dll")] static extern void SetLastError(uint error);
    [DllImport("user32.dll", SetLastError=true)] static extern uint GetGuiResources(IntPtr handle, uint flag);
    public static long?[] Gui(int pid) {
        long?[] result = new long?[3];
        var handle = OpenProcess(0x1000, false, pid);
        if (handle == IntPtr.Zero) { result[2] = Marshal.GetLastWin32Error(); return result; }
        try {
            for (uint i=0; i<2; i++) {
                SetLastError(0);
                uint count = GetGuiResources(handle,i);
                int error = Marshal.GetLastWin32Error();
                if (count == 0 && error != 0) result[2] = error;
                else result[i] = count;
            }
        } finally { CloseHandle(handle); }
        return result;
    }
}
'@
}
function Write-JsonLine([string]$Path, $Row) {
    [IO.File]::AppendAllText($Path, (ConvertTo-Json -InputObject $Row -Compress) + [Environment]::NewLine)
}
function Format-TrialNumber($Value) {
    if ($null -ne $Value) { ([double]$Value).ToString('R',[Globalization.CultureInfo]::InvariantCulture) }
}
function Export-TrialSummary($Rows, [string]$Path) {
    $result = foreach ($role in ($Rows | Group-Object Role)) {
        $samples = @($role.Group | Group-Object Slot)
        foreach ($metric in 'CpuCorePct','CpuTotalPct','WorkingSet','WorkingSetPrivate','PrivateBytes',
                            'Handles','Threads','GDI','USER','GpuMaxEnginePct') {
            $values = @(foreach ($sample in $samples) {
                $valid = @($sample.Group | Where-Object { $null -ne $_.$metric })
                if ($valid.Count -eq $sample.Count) {
                    if ($metric -eq 'GpuMaxEnginePct') { ($valid | Measure-Object $metric -Maximum).Maximum }
                    else { ($valid | Measure-Object $metric -Sum).Sum }
                }
            })
            $stats = if ($values.Count) { $values | Measure-Object -Average -Minimum -Maximum }
            $key = $role.Group[0]
            [pscustomobject]@{
                Order=$key.Order; N=$key.N; Rep=$key.Rep; Stage=$key.Stage; Role=$key.Role; Metric=$metric
                Slots=$samples.Count; Valid=$values.Count; Mean=(Format-TrialNumber $stats.Average)
                Min=(Format-TrialNumber $stats.Minimum); Max=(Format-TrialNumber $stats.Maximum)
            }
        }
    }
    $result | Export-Csv -LiteralPath $Path -Append -NoTypeInformation -Encoding UTF8
}
