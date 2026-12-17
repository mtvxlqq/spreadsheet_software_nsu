"""Собирает manual.html из частей и печатает его в PDF через Chrome."""

import subprocess
import sys
from pathlib import Path

import lib
import part1, part2, part3, part4
import part_core2, part_app2, part_tui

HERE = Path(__file__).parent

part1.build()
part2.build()
part_core2.build()
part3.build()
part_app2.build()
part_tui.build()
part4.build()

css = (HERE / "style.css").read_text(encoding="utf-8")
html = lib.render(
    "Электронная таблица в терминале",
    "Полный разбор кода: ядро, логика приложения, интерфейс и редактор. Архитектура, паттерны, SOLID, "
    "тесты и уязвимые места",
    css,
)
(HERE / "manual.html").write_text(html, encoding="utf-8")
out = sys.argv[1] if len(sys.argv) > 1 else str(HERE / "manual.pdf")
subprocess.run(["node", str(HERE / "print.mjs"), str(HERE / "manual.html"), out], check=True)
print("готово:", out)
