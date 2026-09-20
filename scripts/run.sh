#!/usr/bin/env bash
#
# Запускает сервер. Перед первым запуском: ./scripts/setup.sh && ./scripts/build.sh
#
# Пароль RCON берётся из переменной окружения RCON_PASSWORD.
# Если её нет, при первом запуске генерируется случайный и печатается в консоль.
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SERVER="$ROOT/server"

die() { printf '\033[1;31m[x]\033[0m %s\n' "$*" >&2; exit 1; }

[ -f "$SERVER/gamemodes/roleplay.amx" ] || die "режим не собран — запустите ./scripts/build.sh"

# Конфиг не хранится в репозитории: в нём пароль.
if [ ! -f "$SERVER/config.json" ]; then
    password="${RCON_PASSWORD:-$(head -c 18 /dev/urandom | base64 | tr -d '/+=' | cut -c1-16)}"
    sed "s|CHANGE_ME|$password|" "$SERVER/config.json.example" > "$SERVER/config.json"
    printf '\033[1;34m==>\033[0m Создан server/config.json, пароль RCON: \033[1;33m%s\033[0m\n' "$password"
fi

[ -x "$SERVER/omp-server" ] || die "нет server/omp-server — см. ./scripts/setup.sh"

cd "$SERVER"
exec ./omp-server "$@"
