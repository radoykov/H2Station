$keywords = @(
    "Controller.exe",
    "Fuel.exe",
    "Core.exe",
    "Cooler.exe",
    "OutputGasH2.exe",
    "OutputGasO2.exe"
)

$killed = 0

# Kill powershell windows that are running our exes
Get-WmiObject Win32_Process -Filter "Name = 'powershell.exe'" | ForEach-Object {
    $cmdline = $_.CommandLine
    foreach ($kw in $keywords) {
        if ($cmdline -like "*$kw*") {
            Write-Host "Killing PID $($_.ProcessId): $kw"
            Stop-Process -Id $_.ProcessId -Force
            $killed++
            break
        }
    }
}

# Also kill the actual exe processes if they were spawned as children
Get-WmiObject Win32_Process | Where-Object {
    $n = $_.Name
    $keywords | Where-Object { $n -eq $_ }
} | ForEach-Object {
    Write-Host "Killing process: $($_.Name) (PID $($_.ProcessId))"
    Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue
    $killed++
}

Write-Host "Done. Killed $killed process(es)."