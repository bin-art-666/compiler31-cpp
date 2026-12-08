$ErrorActionPreference = 'Stop'
$compiler = (Get-Command g++.exe -ErrorAction Stop).Source
Push-Location -LiteralPath $PSScriptRoot
try {
    $sources = @(Get-ChildItem src -Filter '*.cpp' | Sort-Object Name | ForEach-Object { Join-Path src $_.Name })
    & $compiler -std=c++17 -O2 -Wall -Wextra -Werror -static -municode '-finput-charset=UTF-8' '-fexec-charset=UTF-8' @sources -o Compiler31.exe
    if ($LASTEXITCODE -ne 0) { throw 'C++ compilation failed.' }
    & .\Compiler31.exe dfa design
    if ($LASTEXITCODE -ne 0) { throw 'DFA export failed.' }
    & .\Compiler31.exe table design/SLR1.md
    if ($LASTEXITCODE -ne 0) { throw 'SLR export failed.' }
} finally {
    Pop-Location
}
