#!/usr/bin/env pwsh
#Requires -Version 7.0

$srcDir   = Join-Path $PSScriptRoot "../src"
$example  = Join-Path $PSScriptRoot "SerialXNetCompleteExample.cpp"
$buildDir = Join-Path $PSScriptRoot "build"
New-Item -ItemType Directory -Path $buildDir -Force | Out-Null

$out      = Join-Path $buildDir ($IsWindows ? "SerialXNetExample.exe" : "SerialXNetExample")
$srcFiles = @((Get-ChildItem -Path $srcDir -Recurse -File -Filter *.cpp).FullName)

g++ -Wall -std=c++11 "-I$srcDir" "-I$srcDir/net" $example @srcFiles -o $out -static

if ($LASTEXITCODE -ne 0) {
    Write-Error "Compilazione fallita (exit code $LASTEXITCODE)"
    exit $LASTEXITCODE
}

& $out