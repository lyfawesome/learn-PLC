$mingwBin = "C:\msys64\ucrt64\bin"

if (-not (Test-Path "$mingwBin\g++.exe")) {
    Write-Error "Could not find $mingwBin\g++.exe"
    exit 1
}

if (($env:Path -split ';') -notcontains $mingwBin) {
    $env:Path = "$mingwBin;$env:Path"
}

Write-Host "Current PowerShell PATH now includes: $mingwBin"
g++ --version
