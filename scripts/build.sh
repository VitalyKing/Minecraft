#!/usr/bin/env bash
#
# Компилирует ролевой режим в server/gamemodes/roleplay.amx.
#
#   ./scripts/build.sh           сборка под open.mp (по умолчанию)
#   ./scripts/build.sh --samp    сборка под классический SA-MP 0.3.7 R2+
#
# Исходники лежат в UTF-8, а клиент SA-MP рисует кириллицу в CP1251,
# поэтому перед компиляцией тексты перекодируются. Отключается так:
#   GM_CHARSET=utf8 ./scripts/build.sh
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLS="$ROOT/.tools"
BUILD="$ROOT/build"
OUT="$ROOT/server/gamemodes"
CHARSET="${GM_CHARSET:-cp1251}"

log() { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
die() { printf '\033[1;31m[x]\033[0m %s\n' "$*" >&2; exit 1; }

DEFINES=()
TARGET="open.mp"
if [ "${1:-}" = "--samp" ]; then
    DEFINES+=("LEGACY_SAMP=1")
    TARGET="SA-MP 0.3.7"
fi

PAWNCC="${PAWNCC:-$TOOLS/pawncc}"
[ -x "$PAWNCC" ] || die "нет компилятора — сначала запустите ./scripts/setup.sh"

INCLUDE="$ROOT/pawno/include"
[ -f "$INCLUDE/open.mp.inc" ] || die "нет include-файлов — сначала запустите ./scripts/setup.sh"

rm -rf "$BUILD"
mkdir -p "$BUILD/src" "$OUT"

log "Готовлю исходники (кодировка: $CHARSET)"
if [ "$CHARSET" = "utf8" ]; then
    cp -r "$ROOT/gamemodes/." "$BUILD/src/"
else
    (cd "$ROOT/gamemodes" && find . -type d -exec mkdir -p "$BUILD/src/{}" \;)
    while IFS= read -r -d '' file; do
        rel="${file#"$ROOT/gamemodes/"}"
        iconv -c -f UTF-8 -t "$CHARSET//TRANSLIT" "$file" -o "$BUILD/src/$rel" \
            || die "не удалось перекодировать $rel"
    done < <(find "$ROOT/gamemodes" -type f \( -name '*.pwn' -o -name '*.inc' \) -print0)
fi

log "Компилирую режим под $TARGET"
LD_LIBRARY_PATH="$TOOLS:${LD_LIBRARY_PATH:-}" "$PAWNCC" \
    "$BUILD/src/roleplay.pwn" \
    -i"$INCLUDE" \
    -o"$OUT/roleplay.amx" \
    -d3 -Z- -O1 '-;+' '-(+' \
    "${DEFINES[@]}"

[ -f "$OUT/roleplay.amx" ] || die "сборка не дала .amx"
log "Готово: server/gamemodes/roleplay.amx ($(stat -c%s "$OUT/roleplay.amx") байт)"
