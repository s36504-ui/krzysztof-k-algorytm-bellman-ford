$ErrorActionPreference = "Stop"

$gpp = Get-Command g++ -ErrorAction SilentlyContinue
$clang = Get-Command clang++ -ErrorAction SilentlyContinue

if ($gpp) {
    $compiler = $gpp.Source
} else {
    $wingetPackages = Join-Path $env:LOCALAPPDATA "Microsoft\WinGet\Packages"
    $winlibs = Get-ChildItem $wingetPackages -Directory -Filter "BrechtSanders.WinLibs*" -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($winlibs) {
        $bundledGpp = Join-Path $winlibs.FullName "mingw64\bin\g++.exe"
        if (Test-Path $bundledGpp) {
            $compiler = $bundledGpp
        }
    }

    if (-not $compiler -and $clang) {
        $compiler = $clang.Source
    }

    $vswhereCandidates = @(
        (Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"),
        (Join-Path $env:ProgramFiles "Microsoft Visual Studio\Installer\vswhere.exe")
    )

    $vswhere = $vswhereCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1
    if (-not $compiler -and $vswhere) {
        $installationPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($installationPath) {
            $vcvars = Join-Path $installationPath "VC\Auxiliary\Build\vcvars64.bat"
            if (Test-Path $vcvars) {
                $compileCommand = 'call "' + $vcvars + '" >nul && cl /nologo /std:c++17 /EHsc /Fe:bellman_ford.exe bellman_ford.cpp'
                & $env:ComSpec /d /c $compileCommand
                if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

                $testCommand = 'call "' + $vcvars + '" >nul && cl /nologo /std:c++17 /EHsc /I. /Fe:test_bellman_ford.exe test\test_bellman_ford.cpp'
                & $env:ComSpec /d /c $testCommand
                if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

                & .\test_bellman_ford.exe
                exit $LASTEXITCODE
            }
        }
    }

    if (-not $compiler) {
        Write-Error @"
Nie znaleziono kompilatora C++.
Zainstaluj Visual Studio Build Tools z workloadem "Desktop development with C++"
(w tym MSVC i Windows SDK), albo zainstaluj g++/clang++ i dodaj go do PATH.
Po instalacji zamknij i ponownie otworz terminal, a nastepnie uruchom:
  .\compile_test.ps1
"@
    }
}

if ((Split-Path $compiler -Leaf) -ieq "g++.exe") {
    $compilerDirectory = Split-Path $compiler -Parent
    $env:Path = $compilerDirectory + ";" + $env:Path
}

& $compiler -std=c++17 -Wall -Wextra -pedantic bellman_ford.cpp -o bellman_ford.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $compiler -std=c++17 -Wall -Wextra -pedantic -I. test/test_bellman_ford.cpp -o test_bellman_ford.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& .\test_bellman_ford.exe
