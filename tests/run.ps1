$ErrorActionPreference = 'Stop'
$program = Join-Path (Split-Path -Parent $PSScriptRoot) 'Compiler31.exe'

function Invoke-Analyzer([string]$mode, [string]$file) {
    $start = New-Object System.Diagnostics.ProcessStartInfo
    $start.FileName = $program
    $start.Arguments = '{0} "{1}"' -f $mode, $file
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    $start.StandardOutputEncoding = [Text.Encoding]::UTF8
    $start.StandardErrorEncoding = [Text.Encoding]::UTF8
    $process = [Diagnostics.Process]::Start($start)
    try {
        $output = $process.StandardOutput.ReadToEndAsync()
        $errors = $process.StandardError.ReadToEndAsync()
        if (-not $process.WaitForExit(10000)) {
            $process.Kill()
            throw "Timed out: $file"
        }
        [pscustomobject]@{
            Code = $process.ExitCode
            Output = $output.GetAwaiter().GetResult()
            Errors = $errors.GetAwaiter().GetResult()
        }
    }
    finally {
        $process.Dispose()
    }
}

$cases = @(
    @{ Name = 'L01'; Mode = 'lex'; Code = 0; Pattern = '(?m)^\d+\trop\t>=\t1\t10\r?$' }
    @{ Name = 'L02'; Mode = 'lex'; Code = 0; Pattern = '(?m)^1\tid\twhile10\t1\t1\r?$' }
    @{ Name = 'L03'; Mode = 'lex'; Code = 2; Line = 2; Column = 5 }
    @{ Name = 'L04'; Mode = 'lex'; Code = 2; Line = 2; Column = 7 }
    @{ Name = 'L05'; Mode = 'lex'; Code = 2; Line = 1; Column = 9 }
    @{ Name = 'S01'; Mode = 'syntax'; Code = 0; Rules = '12,12,14,12,12,14,19,17,16,13,13,6,11,10,13,8,1,13,1,5,13,13,7,13,7,1,3,2' }
    @{ Name = 'S02'; Mode = 'syntax'; Code = 0; Rules = '12,13,14,12,13,6,1,13,13,13,8,6,1,5,18,19,12,12,14,16,15,12,13,9,1,2,5,4' }
    @{ Name = 'S03'; Mode = 'syntax'; Code = 3; Line = 2; Column = 5 }
    @{ Name = 'S04'; Mode = 'syntax'; Code = 3; Line = 2; Column = 2 }
    @{ Name = 'S05'; Mode = 'syntax'; Code = 3; Line = 2; Column = 1 }
)

foreach ($case in $cases) {
    $file = Join-Path (Join-Path $PSScriptRoot $case.Mode) ($case.Name + '.txt')
    $result = Invoke-Analyzer $case.Mode $file
    if ($result.Code -ne $case.Code) {
        throw "$($case.Name): expected exit $($case.Code), got $($result.Code). $($result.Errors)"
    }
    if ($case.Line) {
        $position = [regex]::Match($result.Errors, '^[^\d\r\n]+(\d+)[^\d\r\n]+(\d+)')
        if (-not $position.Success -or [int]$position.Groups[1].Value -ne $case.Line -or
            [int]$position.Groups[2].Value -ne $case.Column) {
            throw "$($case.Name): expected line $($case.Line), column $($case.Column). $($result.Errors)"
        }
    }
    if ($case.Pattern -and $result.Output -notmatch $case.Pattern) {
        throw "$($case.Name): expected token is missing from the token table."
    }
    if ($case.Rules) {
        $actual = @([regex]::Matches($result.Output, '(?m)^\s*\d+\. r(\d+)') |
            ForEach-Object { $_.Groups[1].Value }) -join ','
        if ($actual -ne $case.Rules) { throw "$($case.Name): unexpected reduction order: $actual" }
    }
    Write-Output "$($case.Name) PASS"
}

$invalidPath = Invoke-Analyzer 'syntax' 'invalid?.txt'
if ($invalidPath.Code -ne 1 -or -not $invalidPath.Errors.Trim()) {
    throw 'Expected a file error with exit code 1 for the invalid path.'
}
Write-Output 'Invalid path PASS'
