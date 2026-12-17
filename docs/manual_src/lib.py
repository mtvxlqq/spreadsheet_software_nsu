"""Помощники для сборки пособия: разметка, вставка кода из репозитория, графы."""

import html
import re
import subprocess
from pathlib import Path

from pygments import highlight
from pygments.formatters import HtmlFormatter
from pygments.lexers import get_lexer_by_name

REPO = Path("/home/mtvxlqq/Documents/Programming/C++/spreadsheet_software_nsu")

_parts: list[str] = []
_toc: list[tuple[int, str, str]] = []
_counters = [0, 0, 0]
_figure = [0]


def out(s: str) -> None:
    _parts.append(s)


def inline(text: str) -> str:
    """`код`, **жирный**, *курсив*; остальное экранируется."""
    codes = []

    def keep(m):
        codes.append("<code>" + html.escape(m.group(1)) + "</code>")
        return f"\x00{len(codes) - 1}\x00"

    s = html.escape(re.sub(r"`([^`]+)`", keep, text))
    s = re.sub(r"\*\*(.+?)\*\*", r"<b>\1</b>", s)
    s = re.sub(r"(?<![\w*])\*(?!\s)(.+?)(?<!\s)\*(?![\w*])", r"<i>\1</i>", s)
    return re.sub(r"\x00(\d+)\x00", lambda m: codes[int(m.group(1))], s)


def H(level: int, title: str) -> None:
    _counters[level - 1] += 1
    for i in range(level, 3):
        _counters[i] = 0
    number = ".".join(str(c) for c in _counters[:level])
    anchor = "s" + number.replace(".", "-")
    _toc.append((level, number, title, anchor))
    cls = ' class="chapter"' if level == 1 else ""
    out(f'<h{level} id="{anchor}"{cls}><span class="num">{number}</span> {inline(title)}</h{level}>')


def P(*texts: str) -> None:
    for t in texts:
        out(f"<p>{inline(t)}</p>")


def UL(items, ordered=False) -> None:
    tag = "ol" if ordered else "ul"
    out(f"<{tag}>" + "".join(f"<li>{inline(i)}</li>" for i in items) + f"</{tag}>")


def OL(items) -> None:
    UL(items, ordered=True)


def NOTE(kind: str, *texts: str) -> None:
    titles = {
        "idea": "Идея",
        "warn": "Осторожно",
        "defense": "На защите",
        "vuln": "Уязвимое место",
        "theory": "Теория",
    }
    body = "".join(f"<p>{inline(t)}</p>" for t in texts)
    out(f'<div class="note {kind}"><div class="note-title">{titles[kind]}</div>{body}</div>')


def TABLE(headers, rows, widths=None) -> None:
    cols = ""
    if widths:
        cols = "<colgroup>" + "".join(f'<col style="width:{w}">' for w in widths) + "</colgroup>"
    head = "".join(f"<th>{inline(h)}</th>" for h in headers)
    body = "".join("<tr>" + "".join(f"<td>{inline(str(c))}</td>" for c in r) + "</tr>" for r in rows)
    out(f"<table>{cols}<thead><tr>{head}</tr></thead><tbody>{body}</tbody></table>")


_formatter = HtmlFormatter(nowrap=True)


def CODE(src: str, lang: str = "cpp", title: str | None = None) -> None:
    src = src.strip("\n")
    lexer = get_lexer_by_name(lang)
    body = highlight(src, lexer, _formatter)
    cap = f'<div class="code-title">{html.escape(title)}</div>' if title else ""
    out(f'<div class="code">{cap}<pre class="highlight">{body}</pre></div>')


def excerpt(path: str, start: str, end: str | None = None, lines: int | None = None) -> str:
    """Кусок файла от строки с start до строки с end (включительно).

    start и end это регулярные выражения. Если фрагмент не нашёлся, падаем:
    пособие не должно цитировать код, которого нет.
    """
    text = (REPO / path).read_text(encoding="utf-8").splitlines()
    begin = next((i for i, l in enumerate(text) if re.search(start, l)), None)
    if begin is None:
        raise SystemExit(f"не найдено начало {start!r} в {path}")
    if lines is not None:
        stop = begin + lines - 1
    elif end is None:
        # до конца функции/класса: первая строка "}" или "};" в нулевой колонке
        stop = next(i for i in range(begin, len(text)) if re.match(r"^\}", text[i]))
    else:
        stop = next((i for i in range(begin, len(text)) if re.search(end, text[i])), None)
        if stop is None:
            raise SystemExit(f"не найден конец {end!r} в {path}")
    return "\n".join(text[begin : stop + 1])


def SRC(path: str, start: str, end: str | None = None, lines: int | None = None, note: str = "") -> None:
    title = path + (f" — {note}" if note else "")
    CODE(excerpt(path, start, end, lines), "cpp", title)


def GRAPH(dot: str, caption: str, width: str = "100%") -> None:
    _figure[0] += 1
    svg = subprocess.run(["dot", "-Tsvg"], input=dot.encode(), capture_output=True, check=True).stdout.decode()
    svg = svg[svg.index("<svg") :]
    svg = re.sub(r'width="[^"]+" height="[^"]+"', f'width="{width}"', svg, count=1)
    out(
        f'<figure><div class="svg">{svg}</div>'
        f"<figcaption>Рис. {_figure[0]}. {inline(caption)}</figcaption></figure>"
    )


def test_count(layer: str) -> int:
    """Сколько тестов в tests/<layer>, считаем по макросам TEST и TEST_F."""
    total = 0
    for f in (REPO / "tests" / layer).glob("test_*.cpp"):
        total += len(re.findall(r"^(?:TEST|TEST_F|TEST_P)\(", f.read_text(encoding="utf-8"), re.M))
    return total


def PAGEBREAK() -> None:
    out('<div class="pagebreak"></div>')


def RAW(s: str) -> None:
    out(s)


def render(title: str, subtitle: str, css: str) -> str:
    toc = ['<nav class="toc"><h1 class="toc-title">Оглавление</h1><ul>']
    for level, number, t, anchor in _toc:
        if level > 2:
            continue
        toc.append(f'<li class="l{level}"><a href="#{anchor}"><span class="num">{number}</span> {inline(t)}</a></li>')
    toc.append("</ul></nav>")
    cover = (
        '<section class="cover">'
        f'<div class="cover-kicker">Методическое пособие</div>'
        f"<h1>{html.escape(title)}</h1>"
        f'<div class="cover-sub">{html.escape(subtitle)}</div>'
        '<div class="cover-meta">Лабораторная работа №2 по основам ООП · вариант Г<br>'
        "C++20 · CMake · GoogleTest · FTXUI · оба этапа: движок, интерфейс и редактор<br>"
        "Издание второе, дополненное</div>"
        "</section>"
    )
    pyg = HtmlFormatter(style="friendly").get_style_defs(".highlight")
    return (
        "<!doctype html><html lang=ru><head><meta charset=utf-8>"
        f"<title>{html.escape(title)}</title><style>{css}\n{pyg}</style></head><body>"
        + cover
        + "".join(toc)
        + "".join(_parts)
        + "</body></html>"
    )
