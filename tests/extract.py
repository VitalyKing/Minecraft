#!/usr/bin/env python3
"""
Достаёт из боевых исходников функции, которые не зависят от нативов SA-MP,
и собирает из них самостоятельный .pwn для прогона под pawnruns.

Тестируется именно тот код, который уезжает на сервер: копии нет.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

PURE = [
    "FormatNumber", "FormatMoney", "FormatDuration",
    "IsNumericStr", "DB_Escape", "IsValidRPName",
    "GetParamStr", "GetParamRest", "GetParamInt", "CountParams",
]


def take(source: str, name: str) -> str:
    """Вырезает тело функции от заголовка до парной закрывающей скобки."""
    m = re.search(r"^stock\s+(?:\w+:)?%s\s*\(" % re.escape(name), source, re.M)
    if not m:
        sys.exit("не найдена функция %s" % name)
    start = m.start()
    i = source.index("{", m.end())
    depth = 0
    while i < len(source):
        if source[i] == "{":
            depth += 1
        elif source[i] == "}":
            depth -= 1
            if depth == 0:
                return source[start:i + 1]
        i += 1
    sys.exit("не удалось найти конец функции %s" % name)


def main() -> None:
    utils = (ROOT / "gamemodes/modules/core/utils.inc").read_text(encoding="utf-8")
    commands = (ROOT / "gamemodes/modules/core/commands.inc").read_text(encoding="utf-8")

    isnull = re.search(r"#define isnull\(.*?\n.*?\n", commands, re.S)
    if not isnull:
        sys.exit("не найден макрос isnull")

    parts = [
        "// Файл собирается автоматически из gamemodes/. Правьте исходники, не этот файл.\n",
        "#include <core>\n#include <string>\n#include <float>\n#include <console>\n",
        # В SA-MP format() — свой натив; в стандартной библиотеке Pawn его роль
        # играет strformat() с дополнительным флагом упаковки.
        "#define format(%0,%1,%2) strformat(%0, %1, false, %2)\n",
        # Константа приходит из a_samp; для автономного теста задаём её сами.
        "#define MAX_PLAYER_NAME (24)\n",
        isnull.group(0),
    ]
    parts += [take(utils, name) + "\n" for name in PURE]
    parts.append((ROOT / "tests/cases.inc").read_text(encoding="utf-8"))

    out = ROOT / "build/tests/logic.pwn"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(parts), encoding="utf-8")
    print(out)


if __name__ == "__main__":
    main()
