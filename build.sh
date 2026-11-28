#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

OUT="$ROOT/build"
mkdir -p "$OUT"
rm -rf "$OUT/resources" "$OUT"/*.dll

UL_WIN_VERSION="${UL_WIN_VERSION:-2.0.0-beta.2}"
MINGW="${MINGW_PREFIX:-x86_64-w64-mingw32}"

# ---- Linux ---------------------------------------------------------------
LIN_BUILD_ID="$(cat vendor/ultralight/bin/*.so vendor/ultralight/resources/* \
  | sha1sum | cut -c1-16)"

nim c -d:release \
  -d:stellarBuildId:"$LIN_BUILD_ID" \
  --out:"$OUT/stellar_nim_ul" \
  src/main.nim

printf 'Built %s (self-contained)\n' "$OUT/stellar_nim_ul"

# ---- Windows -------------------------------------------------------------
if ! command -v "${MINGW}-gcc" >/dev/null 2>&1; then
  printf 'warning: %s-gcc not found, skipping Windows build (install mingw-w64-gcc)\n' \
    "$MINGW" >&2
  exit 0
fi

WIN_SDK="$ROOT/vendor/ultralight-win"

if [ ! -f "$WIN_SDK/bin/AppCore.dll" ]; then
  printf 'Fetching Windows Ultralight SDK (%s)...\n' "$UL_WIN_VERSION"
  tmp="$(mktemp -d)"
  trap 'rm -rf "$tmp"' EXIT
  curl -fL -o "$tmp/ul-win.7z" \
    "https://ultralig.ht/api/v1/sdk/download?platform=windows-x64&version=${UL_WIN_VERSION}"
  7z x -y -o"$WIN_SDK" "$tmp/ul-win.7z" >/dev/null
fi

WIN_BUILD_ID="$(cat "$WIN_SDK"/bin/*.dll "$WIN_SDK"/resources/* \
  | sha1sum | cut -c1-16)"

nim c -d:release -d:mingw --os:windows --cpu:amd64 \
  -d:stellarBuildId:"$WIN_BUILD_ID" \
  --cc:gcc \
  --gcc.exe:"${MINGW}-gcc" \
  --gcc.linkerexe:"${MINGW}-gcc" \
  --gcc.cpp.exe:"${MINGW}-g++" \
  --gcc.cpp.linkerexe:"${MINGW}-g++" \
  --nimcache:"$ROOT/.nimcache-windows" \
  --out:"$OUT/stellar_nim_ul.exe" \
  src/main.nim

printf 'Built %s (self-contained)\n' "$OUT/stellar_nim_ul.exe"
