#!/usr/bin/env pwsh
#Requires -Version 7.0

$buildDir = Join-Path $PSScriptRoot "build"
New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

$out = Join-Path $buildDir ($IsWindows ? "main.exe" : "main")

# Implementazione seriale specifica per OS
$serialName = $IsWindows ? "serial_port_win.cpp" : "serial_port_posix.cpp"
$serialImpl = Join-Path $PSScriptRoot "emulator" $serialName

$srcPath = (Resolve-Path "$PSScriptRoot/../../src").ProviderPath

# @() garantisce un array anche con un solo file: splattare una stringa
# la spezzerebbe in singoli caratteri.
$srcFiles = @((Get-ChildItem -Path $srcPath -Recurse -File -Filter *.cpp).FullName)

g++ -std=c++17 -DARDUINO=1 `
    -I"$srcPath" `
    -I"$PSScriptRoot/emulator" `
    -I"$PSScriptRoot/sketch" `
    "$PSScriptRoot/runner/main.cpp" `
    "$PSScriptRoot/sketch/sketch.ino.cpp" `
    "$PSScriptRoot/emulator/Arduino.cpp" `
    "$serialImpl" `
    @srcFiles `
    -o "$out" -static

if ($LASTEXITCODE -ne 0) {
    Write-Warning "❌ Errore di compilazione"
    exit $LASTEXITCODE
}
Write-Host "✅ Ok: $out" -ForegroundColor Green