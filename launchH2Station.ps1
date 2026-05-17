$dir = "C:\Users\alexr\Projects\H2Station\cmake-build-debug\hardware"

$processes = @(
    @{ name = "Controller"; cmd = ".\Controller.exe 5244" },
    @{ name = "Fuel-tank1"; cmd = ".\Fuel.exe tank1.json 5000 5001 5244" },
    @{ name = "Fuel-tank2"; cmd = ".\Fuel.exe tank2.json 5000 5001 5244" },
    @{ name = "Core-stack1"; cmd = ".\Core.exe cooler1.json 5000 5001 5244" },
    @{ name = "Core-stack2"; cmd = ".\Core.exe cooler2.json 5000 5001 5244" },
    @{ name = "Cooler-1"; cmd = ".\Cooler.exe cooler1.json 5000 5001 5244" },
    @{ name = "Cooler-2"; cmd = ".\Cooler.exe cooler2.json 5000 5001 5244" },
    @{ name = "OutputGasH2-1"; cmd = ".\OutputGasH2.exe cooler1.json 5000 5001 5244" },
    @{ name = "OutputGasH2-2"; cmd = ".\OutputGasH2.exe cooler2.json 5000 5001 5244" },
    @{ name = "OutputGasO2-1"; cmd = ".\OutputGasO2.exe cooler1.json 5000 5001 5244" },
    @{ name = "OutputGasO2-2"; cmd = ".\OutputGasO2.exe cooler2.json 5000 5001 5244" }
)

foreach ($p in $processes) {
    $title = $p.name
    $cmd = $p.cmd

    Start-Process powershell -WorkingDirectory $dir -ArgumentList @(
        "-NoExit",
        "-Command",
        "`$host.UI.RawUI.WindowTitle = '$title'; & $cmd"
    )

    if ($title -eq "Controller") {
        Start-Sleep -Milliseconds 2000
    } else {
        Start-Sleep -Milliseconds 200
    }
}