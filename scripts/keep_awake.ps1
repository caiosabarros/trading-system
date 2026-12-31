$ErrorActionPreference = "Stop"
Add-Type -Namespace Trading -Name Power -MemberDefinition @'
    [System.Runtime.InteropServices.DllImport("kernel32.dll")]
    public static extern uint SetThreadExecutionState(uint flags);
'@
# ES_CONTINUOUS + ES_SYSTEM_REQUIRED. Leave the display timer alone.
if ([Trading.Power]::SetThreadExecutionState(2147483649) -eq 0) {
    throw "Windows denied the system wake request"
}
try {
    [Console]::WriteLine("awake")
    # The WSL parent holds this pipe open only while the simulator runs.
    $null = [Console]::ReadLine()
} finally {
    if ([Trading.Power]::SetThreadExecutionState(2147483648) -eq 0) {
        throw "Could not release the wake request"
    }
    [Console]::WriteLine("released")
}
