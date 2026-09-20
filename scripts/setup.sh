#!/usr/bin/env bash
#
# Готовит окружение: компилятор Pawn, include-файлы и сам сервер open.mp.
# Запускать один раз после клонирования репозитория.
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TOOLS="$ROOT/.tools"
INCLUDE="$ROOT/pawno/include"
SERVER="$ROOT/server"

log()  { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33m[!]\033[0m %s\n' "$*" >&2; }
die()  { printf '\033[1;31m[x]\033[0m %s\n' "$*" >&2; exit 1; }

mkdir -p "$TOOLS" "$INCLUDE" "$SERVER"

# --- 1. Компилятор Pawn ------------------------------------------------------
install_compiler_from_source() {
    log "Собираю pawncc из исходников (нужны git, cmake, gcc)"
    local src="$TOOLS/compiler-src"
    [ -d "$src" ] || git clone --depth 1 https://github.com/pawn-lang/compiler "$src"
    cmake -S "$src/source/compiler" -B "$src/build" \
          -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5 >/dev/null
    # Цель pawncc собирается отдельно: образец pawnruns на новых glibc не компилируется.
    cmake --build "$src/build" --target pawncc -j "$(nproc)" >/dev/null
    cp "$src/build/pawncc" "$TOOLS/pawncc"
    cp "$src/build/libpawnc.so" "$TOOLS/libpawnc.so"
    chmod +x "$TOOLS/pawncc"
}

if [ -x "$TOOLS/pawncc" ]; then
    log "pawncc уже на месте"
else
    log "Ставлю компилятор Pawn"
    url="https://github.com/pawn-lang/compiler/releases/latest/download/pawnc-3.10.11-linux.tar.gz"
    if curl -fsSL --max-time 120 "$url" -o "$TOOLS/pawnc.tar.gz" 2>/dev/null; then
        tar -xzf "$TOOLS/pawnc.tar.gz" -C "$TOOLS" --strip-components=1
        rm -f "$TOOLS/pawnc.tar.gz"
        [ -x "$TOOLS/bin/pawncc" ] && cp "$TOOLS/bin/pawncc" "$TOOLS/pawncc"
        [ -f "$TOOLS/lib/libpawnc.so" ] && cp "$TOOLS/lib/libpawnc.so" "$TOOLS/libpawnc.so"
    else
        warn "Готовый бинарник скачать не вышло, собираю из исходников"
        install_compiler_from_source
    fi
fi
[ -x "$TOOLS/pawncc" ] || die "pawncc так и не появился"

# --- 2. Include-файлы --------------------------------------------------------
if [ -f "$INCLUDE/open.mp.inc" ]; then
    log "include-файлы уже на месте"
else
    log "Качаю стандартную библиотеку omp-stdlib"
    tmp="$(mktemp -d)"
    git clone --depth 1 https://github.com/openmultiplayer/omp-stdlib "$tmp" >/dev/null 2>&1 \
        || die "не удалось скачать omp-stdlib"
    cp "$tmp"/*.inc "$INCLUDE/"
    rm -rf "$tmp"
fi

# --- 3. Сервер open.mp -------------------------------------------------------
if [ -x "$SERVER/omp-server" ]; then
    log "сервер open.mp уже на месте"
else
    log "Ищу свежий релиз open.mp"
    api="https://api.github.com/repos/openmultiplayer/open.mp/releases/latest"
    asset="$(curl -fsSL --max-time 60 "$api" 2>/dev/null \
        | grep -oE '"browser_download_url": *"[^"]*linux[^"]*\.tar\.gz"' \
        | head -1 | cut -d'"' -f4 || true)"

    if [ -z "$asset" ]; then
        warn "Не удалось получить ссылку на сервер open.mp."
        warn "Скачайте его вручную с https://github.com/openmultiplayer/open.mp/releases"
        warn "и распакуйте omp-server в каталог server/."
    else
        log "Качаю $asset"
        curl -fSL --max-time 600 "$asset" -o "$SERVER/omp.tar.gz" || die "скачивание не удалось"
        tar -xzf "$SERVER/omp.tar.gz" -C "$SERVER" --strip-components=1
        rm -f "$SERVER/omp.tar.gz"
        chmod +x "$SERVER/omp-server" 2>/dev/null || true
    fi
fi

log "Готово. Дальше: ./scripts/build.sh && ./scripts/run.sh"
