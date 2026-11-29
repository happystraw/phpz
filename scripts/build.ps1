<#
.SYNOPSIS
    Cross-compiles PHP extensions for Linux, macOS, and Windows.

.DESCRIPTION
    This script is part of phpz.
    Caches SDKs under PHPZ_CACHE_DIR, XDG_CACHE_HOME/phpz or ~/.cache/phpz in that order.
    Preparing the Windows SDK with xwin accepts Microsoft's SDK license.

.PARAMETER Target
    x86_64 or aarch64 with linux-gnu, linux-musl or macos, or x86_64-windows-msvc.
    A Unix version suffix must match the SDK.

.PARAMETER PhpVersion
    Exact release to build against. Defaults to 8.6.0.

.PARAMETER PhpSdkDir
    Local PHP SDK root containing include/main/php.h.

.PARAMETER WindowsSdkDir
    Local xwin splat containing crt/ and sdk/.

.PARAMETER Zts
    Use thread-safe PHP. NTS is the default.

.PARAMETER Nts
    Select NTS explicitly.

.PARAMETER ZigArgs
    Additional zig build arguments in order.

.EXAMPLE

    ./build.ps1 -Target x86_64-linux-musl

.EXAMPLE

    ./build.ps1 -Target aarch64-linux-gnu -Zts -ZigArgs @('-Doptimize=ReleaseFast')

.EXAMPLE

    ./build.ps1 -Target aarch64-macos -PhpVersion 8.5.13

.EXAMPLE

    ./build.ps1 -Target x86_64-windows-msvc -PhpSdkDir ./php-sdk -WindowsSdkDir ./msvc
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string] $Target,
    [string] $PhpVersion = '8.6.0',
    [ValidateNotNullOrEmpty()][string] $PhpSdkDir,
    [ValidateNotNullOrEmpty()][string] $WindowsSdkDir,
    [switch] $Nts, [switch] $Zts,
    [string[]] $ZigArgs = @()
)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
if ($Nts -and $Zts) { throw 'Choose either -Nts or -Zts.' }
if (!(Test-Path -LiteralPath build.zig) -or !(Test-Path -LiteralPath build.zig.zon)) {
    throw 'Run from the extension project directory.'
}
$Target = $Target.ToLowerInvariant()
$base = ($Target -split '\.', 2)[0]
$windows = $Target -eq 'x86_64-windows-msvc'
$mode = if ($Zts) { 'zts' } else { 'nts' }
$fallback = $base
if ($windows) {
    if ($PhpVersion -cnotmatch '^8\.[2-6]\.\d+((alpha|beta|RC)\d+)?$') { throw "Unsupported Windows PHP version: $PhpVersion" }
    $vs = switch -Regex ($PhpVersion) { '^8\.[23]\.' {16} '^8\.[45]\.' {17} '^8\.6\.' {18} }
    $platform = $base
    $importLib = if ($Zts) { 'php8ts.lib' } else { 'php8.lib' }
} else {
    if ($Target -notmatch '^(x86_64|aarch64)-(linux-gnu|linux-musl|macos)(\.\d+)*$') { throw "Unsupported target: $Target" }
    $arch = $Matches[1]
    switch ($Matches[2]) {
        'linux-gnu' { $platform = "linux-$arch-glibc"; $fallback = "$base.2.36" }
        'linux-musl' { $platform = "linux-$arch-musl" }
        'macos' { $platform = "macos-$arch"; $fallback = "$base.15.0" }
    }
    if ($WindowsSdkDir) { throw '-WindowsSdkDir requires x86_64-windows-msvc.' }
    if ($PhpVersion -notmatch '^\d+\.\d+\.\d+$') { throw 'Expected PHP version X.Y.Z.' }
}
foreach ($arg in $ZigArgs) {
    if ($arg -match '^-D(target|php-include-dir)=' -or
        ($windows -and $arg -match '^-D(php-lib-dir|libc-file|windows-zts|windows-debug)=')) { throw "SDK selection already sets $arg" }
}
$cache = if ($env:PHPZ_CACHE_DIR) { $env:PHPZ_CACHE_DIR } elseif ($env:XDG_CACHE_HOME) {
    Join-Path $env:XDG_CACHE_HOME phpz
} else { Join-Path $HOME '.cache/phpz' }
$cache = $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($cache)
$xwinVersion = '0.10.0'
function Require-File($path) {
    $stream = [IO.File]::OpenRead($path)
    try { if ($stream.Length -eq 0) { throw "Empty SDK file: $path" } }
    finally { $stream.Dispose() }
}
function Get-SdkTarget($dir) {
    Require-File "$dir/include/main/php.h"
    if ($windows) { Require-File "$dir/lib/$importLib" }
    $effective = if ($PhpSdkDir) { $base } else { $fallback }
    if (Test-Path -LiteralPath "$dir/include/main/php_version.h") {
        $header = Get-Content -Raw -LiteralPath "$dir/include/main/php_version.h"
        if ($header -cmatch '(?m)^#define PHP_VERSION "([^"]+)"' -and $Matches[1] -cne $PhpVersion) {
            throw "PHP SDK version $($Matches[1]), requested $PhpVersion"
        }
    }
    if (Test-Path -LiteralPath "$dir/include/main/php_config.h") {
        $config = Get-Content -Raw -LiteralPath "$dir/include/main/php_config.h"
        if (!$Zts -and $config -cmatch '(?m)^#define ZTS 1(\s|$)') { throw 'SDK declares ZTS, requested NTS' }
        if ($Zts -and $config.Contains('/* #undef ZTS */')) { throw 'SDK declares NTS, requested ZTS' }
    }
    if (Test-Path -LiteralPath "$dir/build-info.txt") {
        foreach ($line in Get-Content -LiteralPath "$dir/build-info.txt") {
            $key, $value = $line -split '=', 2
            switch ($key) {
                php_version { if ($value -cne $PhpVersion) { throw "SDK PHP version: $value, requested $PhpVersion" } }
                thread_safety { if ($value -cne $mode) { throw "SDK thread safety: $value, requested $mode" } }
                target { if ($value -cne $platform) { throw "SDK platform: $value, requested $platform" } }
                zig_target { if ($value) { $effective = $value } }
            }
        }
    } elseif (!$PhpSdkDir -and !$windows) { throw "Missing $dir/build-info.txt" }
    if (($effective -split '\.',2)[0] -cne $base -or ($effective -cnotmatch '^[a-z0-9_-]+(\.\d+)*$')) {
        throw "SDK target: $effective, requested $Target"
    }
    return $effective
}
function Check-WindowsSdk($dir) {
    foreach ($file in 'sdk/include/ucrt/stdlib.h','crt/include/vcruntime.h','sdk/lib/ucrt/x64/ucrt.lib','crt/lib/x64/vcruntime.lib','sdk/lib/um/x64/kernel32.lib','sdk/include/um/windows.h','crt/lib/x64/MSVCRT.lib') {
        Require-File "$dir/$file"
    }
    foreach ($alias in 'Winsock2.h','Ws2tcpip.h') {
        $path = "$dir/sdk/include/um/$alias"
        if (!(Test-Path -LiteralPath $path) -and !$WindowsSdkDir) {
            $original = if ($alias -ceq 'Winsock2.h') { 'WinSock2.h' } else { 'WS2tcpip.h' }
            Require-File "$dir/sdk/include/um/$original"
            Push-Location -LiteralPath "$dir/sdk/include/um"
            try { $null = New-Item -ItemType SymbolicLink -Path $alias -Target $original } finally { Pop-Location }
        }
        Require-File $path
    }
}
function Publish-Directory($source, $dest) {
    $null = [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($dest))
    if (Test-Path -LiteralPath $dest) { [IO.Directory]::Move($dest, "$tmp/$([guid]::NewGuid())") }
    [IO.Directory]::Move($source, $dest)
}
function Expand-Tar($archive, $dir) {
    & tar -xzf $archive -C $dir
    if ($LASTEXITCODE) { throw "Cannot extract $archive" }
}
function Download($url, $file) { Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile $file }
function Check-Hash($file, $hash) {
    if ($hash -notmatch '^[0-9a-f]{64}$' -or (Get-FileHash -LiteralPath $file -Algorithm SHA256).Hash -ne $hash) {
        throw "SHA-256 mismatch: $file"
    }
}

function Open-PrepareLock($path) {
    while ($true) {
        try {
            return [IO.File]::Open($path, 'OpenOrCreate', 'ReadWrite', 'None')
        } catch [IO.IOException] {
            # FileShare.None takes flock on Unix. Retry only sharing violations
            # (Windows) or EWOULDBLOCK (Linux and macOS).
            if (($_.Exception.HResult -band 0xffff) -notin 11, 32, 33, 35) { throw }
            Start-Sleep -Milliseconds 100
        }
    }
}

$phpSdk = Join-Path $cache "sdk/php/$PhpVersion/$base/$mode"
if ($PhpSdkDir) { $phpSdk = (Resolve-Path -LiteralPath $PhpSdkDir).ProviderPath; $null = Get-SdkTarget $phpSdk }
if ($WindowsSdkDir) { $winSdk = (Resolve-Path -LiteralPath $WindowsSdkDir).ProviderPath; Check-WindowsSdk $winSdk }
$tmp = (New-Item -ItemType Directory -Force -Path "$cache/tmp/$([guid]::NewGuid())").FullName
try {
    $lock = Open-PrepareLock (Join-Path $cache prepare.lock)
    try {
        if (!$PhpSdkDir) {
            $ready = $true
            try { $null = Get-SdkTarget $phpSdk } catch { $ready = $false }
            if (!$ready) {
                if ($windows) {
                    $suffix = if ($Zts) { '' } else { '-nts' }
                    $name = "php-devel-pack-$PhpVersion$suffix-Win32-vs$vs-x64.zip"
                    $url = 'https://downloads.php.net/~windows'
                    if ($PhpVersion -match 'alpha|beta|RC') { Download "$url/qa/$name" "$tmp/php.zip" }
                    else {
                        try { Download "$url/releases/$name" "$tmp/php.zip" } catch {
                            if (!$_.Exception.Response -or [int]$_.Exception.Response.StatusCode -ne 404) { throw }
                            Download "$url/releases/archives/$name" "$tmp/php.zip"
                        }
                    }
                    Expand-Archive -LiteralPath "$tmp/php.zip" -DestinationPath "$tmp/php"
                    $prepared = "$tmp/php/php-$PhpVersion-devel-vs$vs-x64"
                } else {
                    $package = "php-$PhpVersion-$platform-$mode"
                    $archive = "$package.tar.gz"
                    $url = "https://github.com/happystraw/php-extension-sdk/releases/download/php-$PhpVersion"
                    Download "$url/SHA256SUMS" "$tmp/hashes"
                    $entries = @(Select-String -LiteralPath "$tmp/hashes" -Pattern ('^([0-9a-fA-F]{64})  ' + [regex]::Escape($archive) + '$') -CaseSensitive)
                    if ($entries.Count -ne 1) { throw "Missing or duplicate checksum for $archive" }
                    Download "$url/$archive" "$tmp/$archive"
                    Check-Hash "$tmp/$archive" $entries[0].Matches[0].Groups[1].Value
                    Expand-Tar "$tmp/$archive" $tmp
                    $prepared = "$tmp/$package"
                }
                $null = Get-SdkTarget $prepared
                Publish-Directory $prepared $phpSdk
            }
        }
        $effective = Get-SdkTarget $phpSdk
        if ($Target -cne $base -and $Target -cne $effective) { throw "SDK target: $effective, requested $Target" }
        if ($windows -and !$WindowsSdkDir) {
            $winSdk = Join-Path $cache "sdk/msvc/vs$vs/x86_64/$xwinVersion"
            $ready = $true
            try { Check-WindowsSdk $winSdk } catch { $ready = $false }
            if (!$ready) {
                if ($env:PROCESSOR_ARCHITECTURE -ne 'AMD64') { throw 'Windows x64 host required for automatic xwin setup.' }
                $triple = 'x86_64-pc-windows-msvc'
                $dir = Join-Path $cache "tools/xwin/$xwinVersion/$triple"
                $xwin = Join-Path $dir 'xwin.exe'
                if (!(Test-Path -LiteralPath $xwin)) {
                    $name = "xwin-$xwinVersion-$triple"
                    $url = "https://github.com/Jake-Shadle/xwin/releases/download/$xwinVersion/$name.tar.gz"
                    Download "$url.sha256" "$tmp/hash"
                    Download $url "$tmp/tool.tar.gz"
                    Check-Hash "$tmp/tool.tar.gz" (Get-Content -Raw -LiteralPath "$tmp/hash").Trim()
                    Expand-Tar "$tmp/tool.tar.gz" $tmp
                    $actual = & "$tmp/$name/xwin.exe" --version
                    if ($LASTEXITCODE -or $actual -cne "xwin $xwinVersion") { throw "Unexpected version: $actual" }
                    Publish-Directory "$tmp/$name" $dir
                }
                $prepared = (New-Item -ItemType Directory -Path "$tmp/sdk").FullName
                $null = New-Item -ItemType File -Path "$prepared/probe"
                $flags = @()
                if (Test-Path -LiteralPath "$prepared/PROBE") { $flags += '--disable-symlinks' }
                Remove-Item -LiteralPath "$prepared/probe"
                & $xwin --accept-license --manifest-version $vs --arch x86_64 --variant desktop --cache-dir "$cache/downloads/xwin/vs$vs/x86_64/$xwinVersion" splat --copy @flags --preserve-ms-arch-notation --output $prepared
                if ($LASTEXITCODE) { throw "xwin failed: $LASTEXITCODE" }
                Check-WindowsSdk $prepared
                Publish-Directory $prepared $winSdk
            }
        }
    } finally { $lock.Dispose() }
    $options = @("-Dtarget=$effective", "-Dphp-include-dir=$phpSdk/include")
    if ($windows) {
        $fields = @("include_dir=$winSdk/sdk/include/ucrt","sys_include_dir=$winSdk/crt/include","crt_dir=$winSdk/sdk/lib/ucrt/x64",
            "msvc_lib_dir=$winSdk/crt/lib/x64","kernel32_lib_dir=$winSdk/sdk/lib/um/x64",'cc_dir=','darwin_sdk_dir=')
        [IO.File]::WriteAllText("$tmp/libc.txt", ($fields -join [char]10) + [char]10, [Text.UTF8Encoding]::new($false))
        $options += @("-Dlibc-file=$tmp/libc.txt","-Dphp-lib-dir=$phpSdk/lib","-Dwindows-zts=$($Zts.IsPresent.ToString().ToLowerInvariant())",'-Dwindows-debug=false')
    }
    Write-Host "Building $effective with PHP SDK $phpSdk"
    & zig build @options @ZigArgs
    $buildExit = $LASTEXITCODE
} finally {
    Remove-Item -LiteralPath $tmp -Recurse -Force
}
exit $buildExit
