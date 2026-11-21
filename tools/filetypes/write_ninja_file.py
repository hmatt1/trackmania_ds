"""ninja.py - write build.ninja files.

    with open("build.ninja", "w") as f:
        n = Writer(f)
        n.variable("cc", "/usr/bin/gcc")
        n.rule("cc", "$cc -c $in -o $out", description="CC $out")
        n.build("build/main.o", "cc", "src/main.c")

This module only knows ninja's syntax, nothing about the project.

Escaping:
  - Paths given to build() and default() are literal file names. They are
    escaped here, so a '$', ':' or space in a name is safe.
  - Values given to variable() and rule() are written as they are, because they
    may contain $variable references. Use escape() for the literal parts.
"""

from __future__ import annotations

import re
import textwrap
from typing import Iterable, Mapping, TextIO

NAME_RE = re.compile(r"^[A-Za-z0-9_.-]+$")   # rule and variable names

PathList = str | Iterable[str] | None


def escape_ninja_text(text: str) -> str:
    """A literal string as a ninja value: '$' becomes '$$'."""
    if "\n" in text:
        raise ValueError(f"ninja values cannot contain newlines: {text!r}")
    return text.replace("$", "$$")


def escape_ninja_path(path: str) -> str:
    """A literal file name as a ninja path."""
    if "\n" in path:
        raise ValueError(f"ninja paths cannot contain newlines: {path!r}")
    return path.replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def _ninja_path_list(value: PathList) -> list[str]:
    if value is None:
        return []
    if isinstance(value, str):
        return [value]
    return list(value)


class NinjaFileWriter:
    def __init__(self, output: TextIO, width: int = 100) -> None:
        self.out = output
        self.width = width

    def _line(self, text: str) -> None:
        self.out.write(text + "\n")

    def comment(self, text: str) -> None:
        for line in textwrap.wrap(text, self.width - 2) or [""]:
            self._line(f"# {line}")

    def newline(self) -> None:
        self._line("")

    def pool(self, name: str, depth: int) -> None:
        if not NAME_RE.match(name):
            raise ValueError(f"invalid ninja pool name {name!r}")
        self._line(f"pool {name}")
        self._line(f"  depth = {depth}")

    def variable(self, name: str, value: str) -> None:
        if not NAME_RE.match(name):
            raise ValueError(f"invalid ninja variable name {name!r}")
        self._line(f"{name} = {value}")

    def rule(self, name: str, command: str, *, description: str = "", depfile: str = "",
             deps: str = "", pool: str = "", generator: bool = False,
             restat: bool = False) -> None:
        if not NAME_RE.match(name):
            raise ValueError(f"invalid ninja rule name {name!r}")
        self._line(f"rule {name}")
        self._line(f"  command = {command}")
        if description:
            self._line(f"  description = {description}")
        if depfile:
            self._line(f"  depfile = {depfile}")
        if deps:
            self._line(f"  deps = {deps}")
        if pool:
            self._line(f"  pool = {pool}")
        if generator:
            self._line("  generator = 1")
        if restat:
            self._line("  restat = 1")

    def build(self, outputs: PathList, rule: str, inputs: PathList = None, *,
              implicit: PathList = None, variables: Mapping[str, str] | None = None) -> None:
        outs = " ".join(escape_ninja_path(p) for p in _ninja_path_list(outputs))
        ins = " ".join(escape_ninja_path(p) for p in _ninja_path_list(inputs))
        imp = _ninja_path_list(implicit)
        line = f"build {outs}: {rule} {ins}"
        if imp:
            line += " | " + " ".join(escape_ninja_path(p) for p in imp)
        self._line(line)
        for k, v in (variables or {}).items():
            self._line(f"  {k} = {v}")

    def phony(self, name: str, inputs: PathList) -> None:
        ins = " ".join(escape_ninja_path(p) for p in _ninja_path_list(inputs))
        self._line(f"build {escape_ninja_path(name)}: phony {ins}")

    def default(self, targets: PathList) -> None:
        self._line("default " + " ".join(escape_ninja_path(p) for p in _ninja_path_list(targets)))
