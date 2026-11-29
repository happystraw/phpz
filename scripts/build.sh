#!/usr/bin/env bash
# Part of phpz. Cross-compile PHP extensions for Linux, macOS, and Windows.

set -euo pipefail

die() { printf 'error: %s\n' "$*" >&2; exit 1; }
usage() {
    cat <<'HELP'
Usage: build.sh --target TARGET [OPTIONS] [-- ZIG_BUILD_ARGS...]
  --target TARGET          {x86_64,aarch64}-{linux-gnu,linux-musl,macos}
                           or x86_64-windows-msvc. A Unix version suffix must match the SDK.
  --php-version VERSION    Exact PHP release (default: 8.6.0)
  --nts / --zts            Thread safety (default: NTS)
  --php-sdk-dir PATH       Local PHP SDK containing include/main/php.h
  --windows-sdk-dir PATH   Local xwin splat containing crt/ and sdk/
  -h, --help               Show help

Run from the extension project directory. Cache: PHPZ_CACHE_DIR, then
XDG_CACHE_HOME/phpz, then ~/.cache/phpz.
Preparing a Windows SDK with xwin accepts Microsoft's SDK license.

Examples:
  build.sh --target x86_64-linux-musl
  build.sh --target aarch64-linux-gnu --zts -- -Doptimize=ReleaseFast
  build.sh --target aarch64-macos --php-version 8.5.13
  build.sh --target x86_64-windows-msvc
  build.sh --target x86_64-windows-msvc --php-sdk-dir ./php-sdk --windows-sdk-dir ./msvc
HELP
}

version=8.6.0
target=
ts=
local_php=
local_win=
while (( $# )); do
    case "$1" in
        --php-version|--target|--php-sdk-dir|--windows-sdk-dir)
            [[ $# -ge 2 && -n "$2" && "$2" != -* ]] || die "$1 requires a value"
            case "$1" in
                --php-version) version=$2 ;;
                --target) target=$2 ;;
                --php-sdk-dir) local_php=$2 ;;
                --windows-sdk-dir) local_win=$2 ;;
            esac
            shift 2 ;;
        --nts|--zts)
            [[ -z "$ts" || "$ts" == "${1#--}" ]] || die "choose either --nts or --zts"
            ts=${1#--}; shift ;;
        --) shift; break ;;
        -h|--help) usage; exit 0 ;;
        *) die "unknown option: $1 (see --help)" ;;
    esac
done
ts=${ts:-nts}
base=${target%%.*}
arch=${base%%-*}
if [[ "$target" == x86_64-windows-msvc ]]; then
    [[ "$version" =~ ^8\.[2-6]\.[0-9]+((alpha|beta|RC)[0-9]+)?$ ]] || die "unsupported Windows PHP version: $version"
    case "$version" in 8.[23].*) vs=16 ;; 8.[45].*) vs=17 ;; *) vs=18 ;; esac
    platform=$base
    case "$ts" in nts) suffix=-nts; import_lib=php8.lib ;; zts) suffix=; import_lib=php8ts.lib ;; esac
else
    [[ "$target" =~ ^(x86_64|aarch64)-(linux-gnu|linux-musl|macos)(\.[0-9]+)*$ ]] || die "unsupported --target: $target"
    [[ "$version" =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || die "expected PHP version X.Y.Z"
    [[ -z "$local_win" ]] || die "--windows-sdk-dir requires x86_64-windows-msvc"
    case "${base#*-}" in
        linux-gnu) platform=linux-$arch-glibc; fallback=$base.2.36 ;;
        linux-musl) platform=linux-$arch-musl; fallback=$base ;;
        macos) platform=macos-$arch; fallback=$base.15.0 ;;
    esac
fi
for arg in "$@"; do
    case "$arg" in
        -Dtarget=*|-Dphp-include-dir=*) die "SDK selection already sets $arg" ;;
        -Dlibc-file=*|-Dphp-lib-dir=*|-Dwindows-zts=*|-Dwindows-debug=*)
            [[ "$base" != x86_64-windows-msvc ]] || die "SDK selection already sets $arg" ;;
    esac
done
[[ -f build.zig && -f build.zig.zon ]] || die "run from the extension project directory"
xwin_version=0.10.0
host=$(uname -s)
cache=${PHPZ_CACHE_DIR:-${XDG_CACHE_HOME:-$HOME/.cache}/phpz}
mkdir -p "$cache/tmp"
cache=$(cd "$cache" && pwd -P)
tmp=$(mktemp -d "$cache/tmp/build.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

usable_file() { [[ -f "$1" && -r "$1" && -s "$1" ]]; }
require_file() { usable_file "$1" || die "missing or empty SDK file: $1"; }
download() { curl -fLsS --retry 2 --connect-timeout 20 "$1" -o "$2"; }
check_hash() {
    local actual
    if command -v sha256sum >/dev/null; then actual=$(sha256sum < "$1"); else actual=$(shasum -a 256 < "$1"); fi
    [[ "${actual%% *}" == "$2" ]] || die "SHA-256 mismatch: $1"
}
php_target=$base
check_php() {
    local dir=$1 key value actual
    require_file "$dir/include/main/php.h"
    if [[ "$base" == x86_64-windows-msvc ]]; then require_file "$dir/lib/$import_lib"; fi
    if [[ -f "$dir/include/main/php_version.h" ]]; then
        actual=$(sed -n 's/^#define PHP_VERSION "\([^"]*\)".*/\1/p' "$dir/include/main/php_version.h")
        [[ -z "$actual" || "$actual" == "$version" ]] || die "PHP SDK declares $actual, requested $version"
    fi
    php_target=${fallback:-$base}
    if [[ -n "$local_php" ]]; then php_target=$base; fi
    if [[ -f "$dir/include/main/php_config.h" ]]; then
        if grep -Eq '^#define ZTS 1([[:space:]]|$)' "$dir/include/main/php_config.h"; then
            [[ "$ts" == zts ]] || die "SDK declares ZTS, requested NTS"
        elif grep -Fq '/* #undef ZTS */' "$dir/include/main/php_config.h"; then
            [[ "$ts" == nts ]] || die "SDK declares NTS, requested ZTS"
        fi
    fi
    if [[ -f "$dir/build-info.txt" ]]; then
        while IFS='=' read -r key value || [[ -n "$key" ]]; do
            value=${value%$'\r'}
            case "$key" in
                php_version) [[ "$value" == "$version" ]] || die "SDK PHP version: $value, requested $version" ;;
                target) [[ "$value" == "$platform" ]] || die "SDK platform: $value, requested $platform" ;;
                thread_safety) [[ "$value" == "$ts" ]] || die "SDK thread safety: $value, requested $ts" ;;
                zig_target) php_target=${value:-$php_target} ;;
            esac
        done < "$dir/build-info.txt"
    elif [[ -z "$local_php" && "$base" != x86_64-windows-msvc ]]; then die "missing $dir/build-info.txt"; fi
    [[ "${php_target%%.*}" == "$base" && "$php_target" =~ ^[a-z0-9_-]+(\.[0-9]+)*$ ]] ||
        die "SDK target: $php_target, requested $target"
}
win_files=(
    sdk/include/ucrt/stdlib.h crt/include/vcruntime.h sdk/lib/ucrt/x64/ucrt.lib
    crt/lib/x64/vcruntime.lib sdk/lib/um/x64/kernel32.lib
    sdk/include/um/windows.h crt/lib/x64/MSVCRT.lib
)
check_windows_sdk() {
    local dir=$1/sdk/include/um file pair source name
    for file in "${win_files[@]}"; do require_file "$1/$file"; done
    for pair in Winsock2.h:WinSock2.h Ws2tcpip.h:WS2tcpip.h; do
        name=${pair%:*}; source=${pair#*:}
        if [[ -z "$local_win" ]] && ! usable_file "$dir/$name"; then
            require_file "$dir/$source"
            [[ ! -d "$dir/$name" ]] || die "expected header file: $dir/$name"
            ln -sfn "$source" "$dir/$name"
        fi
        require_file "$dir/$name"
    done
}
if [[ -n "$local_php" ]]; then local_php=$(cd "$local_php" && pwd -P); check_php "$local_php"; fi
if [[ -n "$local_win" ]]; then
    local_win=$(cd "$local_win" && pwd -P)
    check_windows_sdk "$local_win"
fi

# Children inherit the open file description. Closing fd 9 releases the lock.
exec 9>"$cache/prepare.lock"
if [[ "$host" == Darwin ]]; then perl -MFcntl=:flock -e 'flock(STDIN, LOCK_EX) or die $!' <&9
else flock -x 9; fi
sdk=${local_php:-$cache/sdk/php/$version/$base/$ts}
package=php-$version-$platform-$ts
publish() {
    mkdir -p "$(dirname "$2")"
    if [[ -e "$2" ]]; then mv "$2" "$tmp/replaced-$3"; fi
    mv "$1" "$2"
}
if [[ -z "$local_php" ]] && ! (check_php "$sdk") 2>/dev/null; then
    if [[ "$base" == x86_64-windows-msvc ]]; then
        pack_dir=php-$version-devel-vs$vs-x64
        name=php-devel-pack-$version$suffix-Win32-vs$vs-x64.zip
        url=https://downloads.php.net/~windows
        if [[ "$version" =~ (alpha|beta|RC) ]]; then download "$url/qa/$name" "$tmp/php.zip"
        else download "$url/releases/$name" "$tmp/php.zip" || download "$url/releases/archives/$name" "$tmp/php.zip"; fi
        unzip -q "$tmp/php.zip" -d "$tmp/extract"
        mv "$tmp/extract/$pack_dir" "$tmp/php"
    else
        url=https://github.com/happystraw/php-extension-sdk/releases/download/php-$version
        download "$url/SHA256SUMS" "$tmp/hashes"
        hash=$(awk -v a="$package.tar.gz" '$2==a {sum=$1;n++} END {if(n!=1) exit 1; print sum}' "$tmp/hashes")
        download "$url/$package.tar.gz" "$tmp/php.tar.gz"
        check_hash "$tmp/php.tar.gz" "$hash"
        tar -xzf "$tmp/php.tar.gz" -C "$tmp"
        mv "$tmp/$package" "$tmp/php"
    fi
    check_php "$tmp/php"
    publish "$tmp/php" "$sdk" php
fi
check_php "$sdk"
[[ "$target" == "$base" || "$target" == "$php_target" ]] || die "SDK target: $php_target, requested $target"
args=("-Dtarget=$php_target" "-Dphp-include-dir=$sdk/include")
if [[ "$base" == x86_64-windows-msvc ]]; then
    win=${local_win:-$cache/sdk/msvc/vs$vs/x86_64/$xwin_version}
    if [[ -z "$local_win" ]] && ! (check_windows_sdk "$win") 2>/dev/null; then
        cpu=$(uname -m)
        [[ "$cpu" != arm64 ]] || cpu=aarch64
        case "$cpu" in aarch64|x86_64) ;; *) die "unsupported xwin host: $cpu" ;; esac
        if [[ "$host" == Linux ]]; then triple=$cpu-unknown-linux-musl; else triple=$cpu-apple-darwin; fi
        tool=$cache/tools/xwin/$xwin_version/$triple
        if [[ ! -x "$tool/xwin" ]]; then
            name=xwin-$xwin_version-$triple
            if [[ "$host" == Darwin ]]; then
                url=https://github.com/cargo-bins/cargo-quickinstall/releases/download/xwin-$xwin_version/$name.tar.gz
                case "$name" in
                    xwin-0.10.0-aarch64-apple-darwin) hash=4ce5755b3986ae7540f63237f899716d080126a147585c54b2731955b34e2307 ;;
                    xwin-0.10.0-x86_64-apple-darwin) hash=a663a1615c0817f0f1228e00c880ab60c7670b2eefefa025f5be37ee88453a7d ;;
                    *) die "no pinned checksum for $name" ;;
                esac
                download "$url" "$tmp/tool.tar.gz" || die "cannot download $name"
                check_hash "$tmp/tool.tar.gz" "$hash"
                mkdir "$tmp/$name"
                tar -xzf "$tmp/tool.tar.gz" -C "$tmp/$name" xwin
            else
                url=https://github.com/Jake-Shadle/xwin/releases/download/$xwin_version/$name.tar.gz
                download "$url.sha256" "$tmp/hash" && download "$url" "$tmp/tool.tar.gz" || die "cannot download $name"
                check_hash "$tmp/tool.tar.gz" "$(tr -d '[:space:]' < "$tmp/hash")"
                tar -xzf "$tmp/tool.tar.gz" -C "$tmp"
            fi
            [[ "$("$tmp/$name/xwin" --version)" == "xwin $xwin_version" ]] || die "unexpected $name version"
            publish "$tmp/$name" "$tool" tool
        fi
        mkdir "$tmp/sdk"
        touch "$tmp/sdk/probe"
        extra=()
        if [[ -e "$tmp/sdk/PROBE" ]]; then extra+=(--disable-symlinks); fi
        rm "$tmp/sdk/probe"
        "$tool/xwin" --accept-license --manifest-version "$vs" --arch x86_64 --variant desktop \
            --cache-dir "$cache/downloads/xwin/vs$vs/x86_64/$xwin_version" splat --copy \
            ${extra[@]+"${extra[@]}"} --preserve-ms-arch-notation --output "$tmp/sdk"
        check_windows_sdk "$tmp/sdk"
        publish "$tmp/sdk" "$win" msvc
    fi
    cat >"$tmp/libc.txt" <<CFG
include_dir=$win/sdk/include/ucrt
sys_include_dir=$win/crt/include
crt_dir=$win/sdk/lib/ucrt/x64
msvc_lib_dir=$win/crt/lib/x64
kernel32_lib_dir=$win/sdk/lib/um/x64
cc_dir=
darwin_sdk_dir=
CFG
    zts=false; [[ "$ts" != zts ]] || zts=true
    args+=("-Dlibc-file=$tmp/libc.txt" "-Dphp-lib-dir=$sdk/lib" "-Dwindows-zts=$zts" -Dwindows-debug=false)
fi
exec 9>&-
printf 'Building %s with PHP SDK %s\n' "$php_target" "$sdk"
zig build "${args[@]}" "$@"
