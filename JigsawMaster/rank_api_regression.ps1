# Rank API regression test for Puzzle Championship Server
# Usage:  powershell -NoProfile -ExecutionPolicy Bypass -File .\rank_api_regression.ps1

$ErrorActionPreference='Stop'
$server = "http://106.53.189.30:55000"

function Invoke-API {
    param([string]$Json)
    Invoke-WebRequest -Uri $server -Method Post -Body $Json -ContentType 'application/json' -TimeoutSec 15 -SkipCertificateCheck
}

function Check-Case {
    param(
        [string]$Name,
        [string]$Json,
        [int]   $ExpectStatus,
        [string]$ExpectSubstring = $null
    )
    try {
        $resp = Invoke-API $Json
        $ok   = $resp.StatusCode -eq $ExpectStatus
    } catch {
        $resp = $_.Exception.Response
        $ok   = $resp.StatusCode -eq $ExpectStatus
    }
    if ($ExpectSubstring) {
        $body = $resp.Content | ConvertFrom-Json
        $ok   = $ok -and ($body.message -match $ExpectSubstring -or $body.status -eq 'error')
    }
    if ($ok) { Write-Host "PASS" $Name -ForegroundColor Green }
    else     { Write-Host "FAIL" $Name -ForegroundColor Red; exit 1 }
}

# CASE 1 – illegal difficulty in insert
Check-Case "CASE1 invalid difficulty(insert)" '{"action":"insert","username":"tester","difficulty":"10x10","first_time":1,"second_time":1,"third_time":1,"total_time":3}' 400

# CASE 2 – illegal difficulty in query
Check-Case "CASE2 invalid difficulty(query)" '{"action":"query","difficulty":"100x100"}' 400

# CASE 3 – negative time
Check-Case "CASE3 negative time" '{"action":"insert","username":"neg","difficulty":"3x3","first_time":-1,"second_time":2,"third_time":1,"total_time":2}' 400 'Negative time'

# CASE 4 – total mismatch
Check-Case "CASE4 total mismatch" '{"action":"insert","username":"mis","difficulty":"3x3","first_time":1,"second_time":1,"third_time":1,"total_time":100}' 400 'Total time mismatch'

# CASE 5 – concurrent stress
Write-Host "CASE5 concurrent stress (10~15 秒)…"
$fails = 0
$insertJob = {
    param($idx,$srv)
    $payload = @{ action='insert'; username="stress_$idx"; difficulty='3x3'; first_time=1; second_time=1; third_time=1; total_time=3 } | ConvertTo-Json -Compress
    Invoke-WebRequest -Uri $srv -Method Post -Body $payload -ContentType 'application/json' -TimeoutSec 15 -SkipCertificateCheck
}
$queryJob = {
    param($srv)
    Invoke-WebRequest -Uri $srv -Method Post -Body '{"action":"query","difficulty":"3x3"}' -ContentType 'application/json' -TimeoutSec 15 -SkipCertificateCheck
}
for ($i=1; $i -le 500; $i++) { Start-Job $insertJob -ArgumentList $i,$server | Out-Null }
for ($i=1; $i -le 500; $i++) { Start-Job $queryJob  -ArgumentList $server | Out-Null }
Wait-Job *
$errs = (Get-Job | Where-Object { $_.State -ne 'Completed' }).Count
$fails = $errs
Remove-Job *
if ($fails -eq 0) {
    Write-Host "PASS CASE5 concurrent stress" -ForegroundColor Green
} else {
    Write-Host ("FAIL CASE5 concurrent stress - Failed {0} jobs" -f $fails) -ForegroundColor Red
    exit 1
}

Write-Host ''
Write-Host 'All tests passed!' -ForegroundColor Green

