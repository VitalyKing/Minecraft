#!/usr/bin/env bash
#
# Юнит-тесты чистой логики режима: разбор параметров команд, экранирование
# для SQL, проверка ника, форматирование чисел и времени.
#
# Тестируется код прямо из gamemodes/: tests/extract.py вырезает нужные
# функции из боевых исходников, так что копия не может разойтись с оригиналом.
#
# Требуется 32-битный gcc (пакеты gcc-multilib, libc6-dev-i386): AMX-интерпретатор
# работает только когда размер ячейки совпадает с размером указателя.
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLS="$ROOT/.tools"
BUILD="$ROOT/build/tests"
SRC="$TOOLS/compiler-src"

log() { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
die() { printf '\033[1;31m[x]\033[0m %s\n' "$*" >&2; exit 1; }

[ -x "$TOOLS/pawncc" ] || die "нет компилятора — запустите ./scripts/setup.sh"
if [ ! -d "$SRC/source/amx" ]; then
    log "Качаю исходники компилятора (нужны для AMX-интерпретатора)"
    git clone --depth 1 https://github.com/pawn-lang/compiler "$SRC" >/dev/null 2>&1 \
        || die "не удалось скачать исходники компилятора"
fi

mkdir -p "$BUILD"

# --- Интерпретатор -----------------------------------------------------------
if [ ! -x "$BUILD/runner" ]; then
    log "Собираю AMX-интерпретатор для тестов"
    gcc -m32 -O1 -w \
        -DLINUX -DENABLE_BINRELOC -DHAVE_UNISTD_H -DHAVE_INTTYPES_H \
        -DHAVE_STDINT_H -DHAVE_ALLOCA_H -DHAVE_ENDIAN_H \
        -I"$SRC/source/amx" -I"$SRC/source/linux" \
        "$ROOT/tests/runner.c" \
        "$SRC/source/amx/amx.c" "$SRC/source/amx/amxaux.c" \
        "$SRC/source/amx/amxcons.c" "$SRC/source/amx/amxcore.c" \
        "$SRC/source/amx/amxstring.c" "$SRC/source/amx/float.c" \
        "$SRC/source/linux/getch.c" "$SRC/source/linux/binreloc.c" \
        -o "$BUILD/runner" -ldl -lm \
        || die "не удалось собрать интерпретатор (нужен gcc-multilib и libc6-dev-i386)"
fi

# --- Сборка тестового скрипта ------------------------------------------------
log "Собираю тесты из боевых исходников"
python3 "$ROOT/tests/extract.py" >/dev/null

LD_LIBRARY_PATH="$TOOLS:${LD_LIBRARY_PATH:-}" "$TOOLS/pawncc" \
    "$BUILD/logic.pwn" \
    -i"$SRC/include" \
    -o"$BUILD/logic.amx" \
    -d0 -O1 '-;+' '-(+' \
    || die "тестовый скрипт не компилируется"

# --- Прогон ------------------------------------------------------------------
log "Запускаю"
"$BUILD/runner" "$BUILD/logic.amx"
