"""Граф зависимостей модулей по настоящим #include в исходниках.

Модуль это пара header + cpp с одним именем. После сборки рёбер граф
прореживается утилитой tred (транзитивная редукция): ребро A -> C убирается,
если уже есть A -> B -> C. Так на рисунке остаются только прямые зависимости,
без которых связь пропала бы.
"""

import re
import subprocess
from pathlib import Path

from lib import REPO

INCLUDE = re.compile(r'#include "([^"]+)"')


def module_name(path: Path) -> str:
    rel = path.relative_to(REPO)
    parts = rel.with_suffix("").parts
    layer = parts[0].removeprefix("ss_")  # core или app
    if parts[1] == "include":
        return f"{layer}/" + "/".join(parts[3:])
    return f"{layer}/" + "/".join(parts[2:])


def resolve(layer: str, include: str) -> str:
    stem = include.rsplit(".", 1)[0]
    if stem.startswith(("core/", "app/", "tui/")):
        return stem
    # "builtins/x.hpp", "actions/x.hpp", "sheet_eval_context.hpp" лежат в src
    return f"{layer}/{stem}"


def collect(layer: str):
    files = [p for p in (REPO / f"ss_{layer}").rglob("*") if p.suffix in (".hpp", ".cpp")]
    edges = set()
    nodes = set()
    for f in files:
        mod = collapse(module_name(f))
        nodes.add(mod)
        for inc in INCLUDE.findall(f.read_text(encoding="utf-8")):
            dep = collapse(resolve(layer, inc))
            if dep != mod:
                edges.add((mod, dep))
    return nodes, edges


def short(mod: str) -> str:
    return mod.split("/", 1)[1]


GROUPS_CORE = {
    "Базовые типы": ["errors", "address", "value", "date", "number_format", "text"],
    "Формулы": ["token", "lexer", "expr", "expr_visitor", "parser", "formula_printer", "ref_collector",
                "ref_mapping", "ref_shifter", "formula_rewrite"],
    "Функции и вычисление": ["function", "eval_context", "function_registry", "builtins", "evaluator",
                             "builtins/*"],
    "Лист и пересчёт": ["cell", "cell_input", "value_parser", "sheet", "dependency_graph", "recalculator",
                        "sheet_eval_context", "cell_observer", "cell_io", "spreadsheet"],
    "Оформление и правки": ["cell_style", "style_table", "column_widths", "number_format_registry",
                            "document_edit", "structure_edit"],
    "Файлы": ["io/file_reader", "io/file_writer", "io/native_format", "io/csv_reader", "io/csv_writer",
              "io/format_registry", "io/register_formats"],
}

COLORS = ["#e8f0fb", "#eef7ee", "#fdf3e3", "#f4eefb", "#fbecec", "#eaf6f6"]


def collapse(mod: str) -> str:
    # одиннадцать файлов встроенных функций на рисунке это одна вершина
    if mod.startswith("core/builtins/"):
        return "core/builtins/*"
    # реализация разборщиков лежит в value_parsers.cpp, заголовок один
    if mod == "core/value_parsers":
        return "core/value_parser"
    # действия на рисунке слоя app тоже одна вершина, их два десятка файлов
    if mod.startswith("app/actions/"):
        return "app/actions/*"
    return mod


def dot_for(layer: str, groups: dict[str, list[str]] | None, external_label: str | None,
            rankdir: str = "BT"):
    nodes, edges = collect(layer)
    nodes = {collapse(n) for n in nodes}
    edges = {(collapse(a), collapse(b)) for a, b in edges}
    edges = {(a, b) for a, b in edges if a != b}
    if external_label:
        # все модули ядра в графе app схлопываем в одну вершину
        edges = {(a, "EXT" if not b.startswith(layer + "/") else b) for a, b in edges}
        edges = {(a, b) for a, b in edges if a != b}
    lines = [
        "digraph G {",
        f'rankdir={rankdir}; newrank=true; nodesep=0.16; ranksep=0.4;',
        'node [shape=box, style="rounded,filled", fillcolor="#ffffff", fontname="Liberation Sans", fontsize=10, height=0.28, margin="0.06,0.03"];',
        'edge [color="#7a8394", arrowsize=0.55, penwidth=0.8];',
        'graph [fontname="Liberation Sans", fontsize=10];',
    ]
    placed = set()
    if groups:
        for i, (title, members) in enumerate(groups.items()):
            lines.append(f'subgraph cluster_{i} {{ label="{title}"; style="rounded,filled"; fillcolor="{COLORS[i]}"; color="#c9ced8";')
            for m in members:
                full = f"{layer}/{m}"
                if full in nodes:
                    lines.append(f'"{full}" [label="{m}"];')
                    placed.add(full)
            lines.append("}")
    for n in sorted(nodes - placed):
        lines.append(f'"{n}" [label="{short(n)}"];')
    if external_label:
        lines.append(f'"EXT" [label="{external_label}", fillcolor="#e8f0fb", shape=box3d];')
    for a, b in sorted(edges):
        lines.append(f'"{a}" -> "{b}";')
    lines.append("}")
    reduced = subprocess.run(["tred"], input="\n".join(lines).encode(), capture_output=True, check=True)
    return reduced.stdout.decode(), len(nodes), len(edges)


def has_cycle(layer: str) -> bool:
    nodes, edges = collect(layer)
    graph = {n: [] for n in nodes}
    for a, b in edges:
        graph.setdefault(a, []).append(b)
    state = {}

    def visit(n):
        state[n] = 1
        for m in graph.get(n, []):
            if state.get(m) == 1 or (m not in state and visit(m)):
                return True
        state[n] = 2
        return False

    return any(n not in state and visit(n) for n in list(graph))
