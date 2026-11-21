"""manifest.py - read and check manifest.toml, tools.toml and the fragments they import.

    report    = Report()
    manifest  = Manifest.load("manifest.toml", report)       # with its import list merged
    toolchain = Toolchain.load(manifest.tools_file, report)  # the import named tools.toml
    manifest.check_files()                                     # files and folders exist
    toolchain.resolve(report)                                  # finds the programs
    for p in report.problems: print(p)

Paths stay relative to the project root (the working directory), which is what
ninja wants.

Parsing never raises on a bad manifest: every problem goes into the Report with
its file name and line number, so one run shows all of them. Only an unreadable
file or a TOML syntax error raises ManifestError.
"""

from __future__ import annotations

import os
import re
import shutil
import tomllib
from dataclasses import dataclass, field
from typing import Any


class ManifestError(Exception):
    """A file could not be read, or is not valid TOML."""


# --- constants ---------------------------------------------------------------

NAME_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")  # [profile.X], [rule.X]
ROM_NAME_RE = re.compile(r"^[a-z0-9_]+$")         # the ROM's file name
SHA1_RE = re.compile(r"^[0-9a-f]{40}$")            # a SHA1 as hex
VAR_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")  # tools.toml keys become ninja variables
DIR_REF = re.compile(r"\$(?:(\w+)|\{(\w+)\})")    # $name or ${name} in a path

MANIFEST_VER = "manifest_ver_str"   # required in manifest.toml; its value is not read yet
FRAGMENT_KEYS = {"import"}          # a fragment's own imports: expanded by fragment_files(), not merged

# Keys each table of manifest.toml knows. Anything else is a warning, not silence.
ROM_KEYS = {"name", "long_name", "base", "sha1", "sha1_no_bios", "arm7_bios"}
BUILD_KEYS = {"dir", "extract_dir", "ninja_cpu_core_pool"}
DSD_KEYS = {"config"}
SOURCE_KEYS = {"dirs", "include", "exclude"}
PROFILE_KEYS = {"compiler", "cflags", "dirs"}
# enable: default true (importing the file is the switch). prebuilt: false (default) or the folders
# whose .a files the matcher reads in place; the library is then not compiled.
# context: headers a decomp.me context starts from (tools/decomp_me_scratch_inputs.py), e.g. the
# library's types header; context_defines: macros its headers need under gcc, which makes the context.
# types, types_include, types_prefix, types_defines: the headers Ghidra parses for the library's
# types and how to preprocess them; read by tools/bootstrap/ghidra_scripts/ParseAtcHeaders.java only.
LIB_KEYS = {"enable", "include", "profile", "prebuilt", "context", "context_defines",
            "types", "types_include", "types_prefix", "types_defines"}
LINKER_KEYS = {"flags", "arm9_flags"}
TOP_LEVEL = {"rom", "build", "dsd", "source", "profile", "linker", "lib", "lib_dl", "rule"}

# Programs configure cannot work without. A missing one is an error.
REQUIRED_TOOLS = ("python", "dsd") + (() if os.name == "nt" else ("wibo",))  # Windows runs the .exe tools itself

# Names build.ninja uses itself: a tool with one of these names would clash.
RESERVED_VARS = {"in", "out", "in_newline", "builddir", "cflags", "command", "depfile",
                 "deps", "description", "pool", "generator", "restat", "rspfile",
                 "rspfile_content", "dyndep"}

# Known settings of tools.toml's tables other than [dirs] and [tools.*].
SETTING_KEYS = {"mwcc": {"root"}}
RULE_KEYS = {"output", "command", "description", "pool", "inputs", "vars", "lib",
             "script"}
# Names build.ninja uses for its own rules: a [rule.<name>] may not take one.
RESERVED_RULES = {"configure", "delink", "lcf", "rom_config", "rom_build",
                  "mwcc", "mwld", "sha1", "phony"}


# --- problems ----------------------------------------------------------------

@dataclass
class ManifestProblem:
    severity: str        # "error" or "warning"
    file: str
    line: int            # 0 when the problem is not about one line
    message: str

    def __str__(self) -> str:
        where = f"{self.file}:{self.line}" if self.line else self.file
        return f"{where}: {self.severity}: {self.message}"


class ProblemReport:
    """Every problem found in one run."""

    def __init__(self) -> None:
        self.problems: list[ManifestProblem] = []

    def error(self, file: str, line: int, message: str) -> None:
        self.problems.append(ManifestProblem("error", file, line, message))

    def warn(self, file: str, line: int, message: str) -> None:
        self.problems.append(ManifestProblem("warning", file, line, message))

    @property
    def errors(self) -> list[ManifestProblem]:
        return [p for p in self.problems if p.severity == "error"]

    @property
    def warnings(self) -> list[ManifestProblem]:
        return [p for p in self.problems if p.severity == "warning"]

    @property
    def ok(self) -> bool:
        return not self.errors


# --- reading TOML and finding lines --------------------------------------------

def read_toml_file(path: str) -> tuple[dict[str, Any], str]:
    """The parsed file and its text (the text is used to find line numbers)."""
    try:
        with open(path, "rb") as f:
            raw = f.read()
    except OSError as e:
        raise ManifestError(f"cannot read {path}: {e.strerror}") from e
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError as e:
        raise ManifestError(f"{path}: not UTF-8: {e}") from e
    try:
        return tomllib.loads(text), text
    except tomllib.TOMLDecodeError as e:
        raise ManifestError(f"{path}: {e}") from e


def line_number_of_key(text: str, dotted: str) -> int:
    """The line of `table.key = ...` (or of the [table] header for "table").
    Returns 0 when the text does not say it, e.g. a value the file leaves out."""
    table, _, key = dotted.rpartition(".")
    current = ""
    header = 0
    for n, line in enumerate(text.splitlines(), 1):
        s = line.strip()
        if s.startswith("["):
            current = s.split("#")[0].strip().strip("[]").replace(" ", "")
            if current == dotted and not header:
                header = n
            continue
        if not key and current == "" and s.startswith(dotted + " "):
            return n
        if key and current == table and re.match(re.escape(key) + r"\s*=", s):
            return n
    return header


class TomlDocument:
    """Shared by Manifest and Toolchain: problem reporting against one file."""

    def __init__(self, path: str, text: str, report: ProblemReport) -> None:
        self.path = path
        self.text = text
        self.report = report

    def error(self, dotted: str, message: str) -> None:
        self.report.error(self.path, line_number_of_key(self.text, dotted), message)

    def warn(self, dotted: str, message: str) -> None:
        self.report.warn(self.path, line_number_of_key(self.text, dotted), message)

    def known_keys(self, dotted: str, table: dict[str, Any], known: set[str]) -> None:
        for key in table:
            if key not in known:
                self.warn(f"{dotted}.{key}", f"'{key}' is not a setting of [{dotted}]; "
                                              f"it is ignored (known: {', '.join(sorted(known))})")

    def value(self, dotted: str, table: dict[str, Any], key: str, kind: type,
              required: bool = False, default: Any = None) -> Any:
        """A setting of the given type. A missing one is an error when required,
        otherwise the default. A wrong type is an error and gives the default."""
        if key not in table:
            if required:
                self.error(dotted, f"'{key}' is missing from [{dotted}]")
            return default
        v = table[key]
        if not isinstance(v, kind):
            self.error(f"{dotted}.{key}", f"'{key}' must be {_toml_type_name(kind)}")
            return default
        return v


def _toml_type_name(t: type) -> str:
    return {str: "a string", list: "a list", dict: "a table", bool: "true or false"}.get(t, t.__name__)


def _normalize_path(path: str) -> str:
    return os.path.normpath(path)


# --- tools.toml ----------------------------------------------------------------

@dataclass
class ToolDefinition:
    key: str
    group: str
    configured: str        # as written in tools.toml, $dirs expanded
    path: str = ""         # resolved by Toolchain.resolve()
    found: bool = False

    @property
    def is_python(self) -> bool:
        return self.configured.endswith(".py")


@dataclass
class CustomRule:
    """A [rule.<name>] of tools.toml or libs.toml: one ninja rule, and the build edge that uses it."""
    name: str
    outputs: list[str]
    command: str
    description: str = ""
    pool: str = ""
    inputs: list[str] = field(default_factory=list)
    vars: dict[str, str] = field(default_factory=dict)
    libs: list[str] = field(default_factory=list)   # [lib.X] names: used only if one is enabled
    script: str = ""     # Python the command runs as $script; configure writes it to a file

    @property
    def output(self) -> str:
        return self.outputs[0]


class ToolchainConfig(TomlDocument):
    """tools.toml: [dirs] (folders the paths name as $name), [tools.<group>]
    (where each program lives), [mwcc] (where the compilers go) and [rule.<name>] tables."""

    def __init__(self, path: str, data: dict[str, Any], text: str, report: ProblemReport) -> None:
        super().__init__(path, text, report)
        self.tools: dict[str, ToolDefinition] = {}
        self.missing_unused: list[ToolDefinition] = []
        self.made: list[str] = []      # tools a [rule.<name>] makes: ninja waits for them
        self.dirs: dict[str, str] = {}
        self.mwcc_root = "tools/mwccarm"
        self.rules: list[CustomRule] = []
        self._parse(data)

    @classmethod
    def load(cls, path: str, report: ProblemReport) -> ToolchainConfig:
        data, text = read_toml_file(path)
        return cls(path, data, text, report)

    def _parse(self, data: dict[str, Any]) -> None:
        self._parse_dirs(data.get("dirs", {}))   # first: everything else may use them
        self._parse_rules(data.get("rule", {}))
        for key, table in data.items():
            if key in ("tools", "dirs", "rule", "setup"):   # [setup.*]: tools/bootstrap/setup_tools.py
                continue
            if key not in SETTING_KEYS:
                self.error(key, f"unknown table [{key}]; known: dirs, tools, "
                                f"{', '.join(SETTING_KEYS)}")
            elif not isinstance(table, dict):
                self.error(key, f"'{key}' must be a table: [{key}]")
            else:
                self.known_keys(key, table, SETTING_KEYS[key])

        mwcc = data.get("mwcc", {})
        if isinstance(mwcc, dict):
            root = self.value("mwcc", mwcc, "root", str, required=True, default=self.mwcc_root)
            self.mwcc_root = _normalize_path(self._expand("mwcc.root", root))

        groups = data.get("tools")
        if not isinstance(groups, dict):
            self.error("tools", "no [tools.<group>] tables")
            return
        for group, table in groups.items():
            if not isinstance(table, dict):
                self.error(f"tools.{group}", f"'{group}' must be a table: [tools.{group}]")
                continue
            for key, value in table.items():
                if not isinstance(value, str):
                    self.error(f"tools.{group}.{key}", f"'{key}' must be a string")
                else:
                    self._add_tool(group, key, value)
        for key in REQUIRED_TOOLS:
            if key not in self.tools:
                self.error("tools", f"tool '{key}' is not defined; configure needs it")

    def add_rules(self, tables: Any) -> None:
        """[rule.<name>] tables of a fragment (libs.toml), added after those of tools.toml."""
        self._parse_rules(tables)

    def _parse_rules(self, tables: Any) -> None:
        """[rule.<name>] tables: the name is the key, so a rule two imports share is one rule."""
        if not isinstance(tables, dict) or not all(isinstance(t, dict) for t in tables.values()):
            self.error("rule", "rules are tables: [rule.<name>]")
            return
        for name, table in tables.items():
            dotted = f"rule.{name}"
            self.known_keys(dotted, table, RULE_KEYS)
            if not VAR_RE.match(name):
                self.error(dotted, "the name becomes a ninja rule; use letters, digits and _")
            elif name in RESERVED_RULES:
                self.error(dotted, f"'{name}' is a rule build.ninja uses itself; pick another")
            elif self.rule(name):
                self.error(dotted, f"'{name}' is defined twice")
            command = self.value(dotted, table, "command", str, required=True, default="")
            if "\n" in command:
                self.error(dotted, "'command' must be one line")
            inputs = table.get("inputs", [])
            if not isinstance(inputs, list) or not all(isinstance(i, str) for i in inputs):
                self.error(dotted, "'inputs' must be a list of paths")
                inputs = []
            variables = table.get("vars", {})
            if not isinstance(variables, dict) or not all(
                    isinstance(v, str) and VAR_RE.match(k) for k, v in variables.items()):
                self.error(dotted, "'vars' must be a table of names and strings")
                variables = {}
            libs = table.get("lib", [])
            libs = [libs] if isinstance(libs, str) else libs
            if not isinstance(libs, list) or not all(isinstance(x, str) for x in libs):
                self.error(dotted, "'lib' must be a [lib.*] name or a list of them")
                libs = []
            outputs = table.get("output", "")
            outputs = [outputs] if isinstance(outputs, str) else outputs
            if not isinstance(outputs, list) or not outputs or not all(
                    isinstance(o, str) and o for o in outputs):
                self.error(dotted, "'output' must be a path or a list of paths")
                outputs = [""]
            script = self.value(dotted, table, "script", str, default="")
            if script and "$script" not in command:
                self.error(dotted, "'script' is given but 'command' does not run $script")
            self.rules.append(CustomRule(
                libs=list(libs),
                name=name,
                outputs=[_normalize_path(self._expand(dotted, o)) for o in outputs],
                script=script,
                command=command,
                description=self.value(dotted, table, "description", str, default=""),
                pool=self.value(dotted, table, "pool", str, default=""),
                inputs=[_normalize_path(self._expand(dotted, i)) for i in inputs],
                vars=dict(variables)))

    def rule(self, name: str) -> CustomRule | None:
        return next((r for r in self.rules if r.name == name), None)

    def _parse_dirs(self, table: Any) -> None:
        if not isinstance(table, dict):
            self.error("dirs", "'dirs' must be a table: [dirs]")
            return
        for name, value in table.items():
            if not VAR_RE.match(name):
                self.error(f"dirs.{name}", f"'{name}' is used as ${name}; use letters, digits and _")
            elif not isinstance(value, str) or not value.strip():
                self.error(f"dirs.{name}", f"'{name}' must be a folder")
            else:
                self.dirs[name] = os.path.expanduser(self._expand(f"dirs.{name}", value))

    def _expand(self, dotted: str, value: str) -> str:
        """$name and ${name} become their [dirs] folder; ~ the home folder."""
        def folder(m: re.Match) -> str:
            name = m.group(1) or m.group(2)
            if name not in self.dirs:
                self.error(dotted, f"${name} is not in [dirs] (it has: "
                                   f"{', '.join(self.dirs) or 'nothing'})")
                return m.group(0)
            return self.dirs[name]
        return os.path.expanduser(DIR_REF.sub(folder, value))

    def _add_tool(self, group: str, key: str, value: str) -> None:
        dotted = f"tools.{group}.{key}"
        if not value.strip():
            self.error(dotted, f"'{key}' is empty")
        elif not VAR_RE.match(key):
            self.error(dotted, f"'{key}' becomes a ninja variable; use letters, digits and _")
        elif key in RESERVED_VARS:
            self.error(dotted, f"'{key}' is a name build.ninja uses itself; pick another")
        elif key in self.tools:
            self.error(dotted, f"'{key}' is defined twice")
        else:
            self.tools[key] = ToolDefinition(key, group, self._expand(dotted, value))

    # --- resolving (needs the file system) ---------------------------------------

    def keep_rules_for(self, lib_tables: dict[str, Any], report: ProblemReport) -> None:
        """A rule with `lib` is used only when one of those [lib.*] tables is enabled."""
        enabled = {name for name, t in lib_tables.items()
                   if isinstance(t, dict) and t.get("enable", True) is True}
        # A shared rule names every library that needs it; the ones not imported are simply absent.
        self.rules = [r for r in self.rules if not r.libs or enabled.intersection(r.libs)]

    def resolve(self, report: ProblemReport) -> None:
        """Find every tool. A missing one is an error when configure needs it,
        otherwise only noted."""
        outputs = {o for r in self.rules for o in r.outputs}
        for tool in self.tools.values():
            self._find(tool)
            if tool.configured in outputs:
                self.made.append(tool.configured)   # a rule makes it: missing is fine
                continue
            if tool.found:
                continue
            if tool.key in REQUIRED_TOOLS:
                self.error(f"tools.{tool.group}.{tool.key}",
                           f"tool '{tool.key}' not found: {tool.configured}")
            else:
                self.missing_unused.append(tool)

    @staticmethod
    def _find(tool: ToolDefinition) -> None:
        configured = os.path.expanduser(tool.configured)
        if "/" in configured:
            tool.path = os.path.normpath(configured)   # relative to the project root
            tool.found = os.path.isfile(tool.path) and (
                tool.is_python or os.access(tool.path, os.X_OK))
        else:
            tool.path = shutil.which(configured) or configured
            tool.found = tool.path != configured or os.path.isfile(configured)

    def command(self, key: str) -> list[str]:
        """The argv prefix for a tool. Python scripts run through $python."""
        tool = self.tools[key]
        if tool.is_python and key != "python":
            return [self.tools["python"].path, tool.path]
        return [tool.path]

    def compiler(self, version: str) -> str:
        return os.path.join(self.mwcc_root, version, "mwccarm.exe")

    def linker(self, version: str) -> str:
        return os.path.join(self.mwcc_root, version, "mwldarm.exe")


# --- manifest.toml -------------------------------------------------------------

@dataclass
class PrebuiltLibrary:
    """A [lib.X] with prebuilt = [folders]: its .a files are read by the matcher, not compiled."""
    name: str
    archive_dirs: list[str]


@dataclass
class CompileProfile:
    name: str
    compiler: str
    cflags: list[str]
    dirs: list[str]


class ProjectManifest(TomlDocument):
    """manifest.toml, with the fragments its import list names merged in."""

    def __init__(self, path: str, data: dict[str, Any], text: str, report: ProblemReport,
                 origin: dict[str, str], texts: dict[str, str]) -> None:
        super().__init__(path, text, report)
        self.data = data
        self.origin = origin     # "table.key" -> the fragment file that sets it
        self.texts = texts       # fragment file -> its text, for line numbers
        self.tools_file = ""
        self.name = ""
        self.long_name = ""
        self.base = ""
        self.sha1 = ""
        self.sha1_no_bios = ""
        self.arm7_bios = ""
        self.build_dir = "build"
        self.extract_dir = "extract"
        self.ninja_cpu_core_pool = max(1, (os.cpu_count() or 2) - 1)  # [build] -1
        self.dsd_config = ""
        self.source_dirs: list[str] = []
        self.exclude_dirs: list[str] = []  # [source] exclude: folders never compiled
        self.include_dirs: list[str] = []  # each enabled library's, then the project's
        self.project_include_dirs: list[str] = []  # [source] include only
        self.context_headers: list[str] = []  # each enabled library's `context`, once each
        self.context_defines: list[str] = []  # each enabled library's `context_defines`, once each
        self.profile_include_dirs: dict[str, list[str]] = {}  # library profile -> that library's include
        self.prebuilt_libs: list[PrebuiltLibrary] = []
        self.object_groups: list[tuple[str, str]] = []  # (library, folder its objects are in)
        self.profiles: dict[str, CompileProfile] = {}
        self.default_profile = ""
        self.ld_flags: list[str] = []
        self.arm9_ld_flags: list[str] = []
        self._check()

    @classmethod
    def load(cls, path: str, report: ProblemReport) -> ProjectManifest:
        data, text = read_toml_file(path)
        merged = dict(data)
        origin: dict[str, str] = {}
        imports = data.get("import", [])
        if not isinstance(imports, list):
            report.error(path, line_number_of_key(text, "import"), "'import' must be a list of file names")
            imports = []
        if not all(isinstance(frag, str) for frag in imports):
            report.error(path, line_number_of_key(text, "import"), "each import is a file name")
        for frag in fragment_files([f for f in imports if isinstance(f, str)], report):
            _merge_tables(merged, origin, frag, report)
        disabled: list[str] = []
        try:
            disabled = _drop_profiles_of_disabled_libraries(merged)
        except ManifestError as e:
            report.error(path, 0, str(e))
        texts = {frag: _text_of_value(frag) for frag in set(origin.values())}
        manifest = cls(path, merged, text, report, origin, texts)
        manifest.exclude_dirs += [_normalize_path(d) for d in disabled]
        return manifest

    def _error(self, dotted: str, message: str) -> None:
        file = self.origin.get(dotted, self.path)
        text = self.texts.get(file, self.text)
        self.report.error(file, line_number_of_key(text, dotted), message)

    def _warn(self, dotted: str, message: str) -> None:
        file = self.origin.get(dotted, self.path)
        text = self.texts.get(file, self.text)
        self.report.warn(file, line_number_of_key(text, dotted), message)

    def _check(self) -> None:
        d = self.data
        if MANIFEST_VER not in d:
            self._error(MANIFEST_VER, f"'{MANIFEST_VER}' is missing: say which format this is")
        for key in d:
            if key not in TOP_LEVEL | {MANIFEST_VER, "import"}:
                self._warn(key, f"unknown table [{key}]; it is ignored (known: "
                                f"{', '.join(sorted(TOP_LEVEL))})")

        toolchains = [f for f in d.get("import", []) if isinstance(f, str) and is_toolchain_table(f)]
        if len(toolchains) != 1:
            self._error("import", "'import' must name tools/tools.toml exactly once")
        else:
            self.tools_file = _normalize_path(toolchains[0])

        rom = d.get("rom", {})
        if not isinstance(rom, dict):
            self._error("rom", "'rom' must be a table: [rom]")
            rom = {}
        self.known_keys("rom", rom, ROM_KEYS)
        self.name = self.value("rom", rom, "name", str, required=True, default="")
        if self.name and not ROM_NAME_RE.match(self.name):
            self._error("rom.name", "use lower case letters, digits and _: it names the ROM file")
        self.long_name = self.value("rom", rom, "long_name", str, default=self.name)
        self.base = self.value("rom", rom, "base", str, required=True, default="")
        self.sha1 = self.value("rom", rom, "sha1", str, default="").lower()
        if self.sha1 and not SHA1_RE.match(self.sha1):
            self._error("rom.sha1", "use the 40 hex digits of the SHA1, e.g. 4f36e459...")
        self.sha1_no_bios = self.value("rom", rom, "sha1_no_bios", str, default="").lower()
        if self.sha1_no_bios and not SHA1_RE.match(self.sha1_no_bios):
            self._error("rom.sha1_no_bios", "use the 40 hex digits of the SHA1")
        self.arm7_bios = self.value("rom", rom, "arm7_bios", str, default="")

        build = d.get("build", {})
        if isinstance(build, dict):
            self.known_keys("build", build, BUILD_KEYS)
            self.build_dir = _normalize_path(self.value("build", build, "dir", str, default="build"))
            self.extract_dir = _normalize_path(self.value("build", build, "extract_dir", str,
                                                default="extract"))
            pool = self.value("build", build, "ninja_cpu_core_pool", int, default=-1)
            if pool < -1:
                self.error("build.ninja_cpu_core_pool", "'ninja_cpu_core_pool' must be -1, 0 or a core count")
                pool = -1
            # 0: no pool. -1: one core less than the machine has.
            self.ninja_cpu_core_pool = max(1, (os.cpu_count() or 2) - 1) if pool == -1 else pool

        dsd = d.get("dsd", {})
        if isinstance(dsd, dict):
            self.known_keys("dsd", dsd, DSD_KEYS)
            self.dsd_config = _normalize_path(self.value("dsd", dsd, "config", str, required=True, default=""))

        source = d.get("source", {})
        if isinstance(source, dict):
            self.known_keys("source", source, SOURCE_KEYS)
            self.source_dirs = [_normalize_path(p) for p in self.value("source", source, "dirs", list, default=[])
                                if isinstance(p, str)]
            self.include_dirs = [_normalize_path(p) for p in self.value("source", source, "include", list,
                                                              default=[])
                                 if isinstance(p, str)]
            self.exclude_dirs = [_normalize_path(p) for p in self.value("source", source, "exclude", list,
                                                              default=[])
                                 if isinstance(p, str)]
        # Library folders come first, so a library's own headers win over the project's
        # stash copies with the same names (stash/lib/nitro has its own nitro/gx.h).
        lib_dirs: list[str] = []
        for name, table in d.get("lib", {}).items():
            if not isinstance(table, dict):
                continue
            self.known_keys(f"lib.{name}", table, LIB_KEYS)
            if table.get("enable", True) is True:
                own = [_normalize_path(p) for p in table.get("include", []) if isinstance(p, str)]
                lib_dirs += own
                if isinstance(table.get("profile"), str):
                    self.profile_include_dirs.setdefault(table["profile"], []).extend(own)
                self._parse_prebuilt(name, table)
                self.context_headers += [h for h in table.get("context", [])
                                         if isinstance(h, str) and h not in self.context_headers]
                self.context_defines += [d for d in table.get("context_defines", [])
                                         if isinstance(d, str) and d not in self.context_defines]
        self.project_include_dirs = list(self.include_dirs)
        self.include_dirs = lib_dirs + self.include_dirs

        self._parse_profiles(d.get("profile", {}))
        self._collect_object_groups(d)

        linker = d.get("linker", {})
        if isinstance(linker, dict):
            self.known_keys("linker", linker, LINKER_KEYS)
            self.ld_flags = [f for f in self.value("linker", linker, "flags", list, default=[])
                             if isinstance(f, str)]
            self.arm9_ld_flags = [f for f in self.value("linker", linker, "arm9_flags", list,
                                                        default=[]) if isinstance(f, str)]

    def _parse_prebuilt(self, name: str, table: dict[str, Any]) -> None:
        dotted = f"lib.{name}"
        prebuilt = table.get("prebuilt", False)
        if prebuilt is False:
            return
        if not isinstance(prebuilt, list) or not all(isinstance(p, str) for p in prebuilt):
            self.error(f"{dotted}.prebuilt", "'prebuilt' must be false or a list of folders with .a files")
            return
        self.prebuilt_libs.append(PrebuiltLibrary(name, [_normalize_path(p) for p in prebuilt]))

    def _collect_object_groups(self, d: dict[str, Any]) -> None:
        """Which folder holds the objects of which library: the prebuilt folders as they are, or
        build/<source dir> of a compiled one. The matcher reads this."""
        profiles = d.get("profile", {})
        for p in self.prebuilt_libs:
            self.object_groups += [(p.name, folder) for folder in p.archive_dirs]
        prebuilt = {p.name for p in self.prebuilt_libs}
        for name, table in d.get("lib", {}).items():
            if not isinstance(table, dict) or name in prebuilt or table.get("enable", True) is not True:
                continue
            body = profiles.get(table.get("profile", ""))
            if isinstance(body, dict):
                for folder in body.get("dirs", []):
                    if isinstance(folder, str):
                        self.object_groups.append((name, f"{self.build_dir}/{_normalize_path(folder)}"))

    def _parse_profiles(self, table: Any) -> None:
        if not isinstance(table, dict):
            self._error("profile", "'profile' must be a table: [profile]")
            return
        self.default_profile = self.value("profile", table, "default", str, required=True,
                                          default="")
        for name, body in table.items():
            if name == "default":
                continue
            dotted = f"profile.{name}"
            if not NAME_RE.match(name):
                self._error(dotted, f"'{name}' is a profile name: letters, digits and _")
                continue
            if not isinstance(body, dict):
                self._error(dotted, f"'{name}' must be a table: [profile.{name}]")
                continue
            self.known_keys(dotted, body, PROFILE_KEYS)
            compiler = self.value(dotted, body, "compiler", str, required=True, default="")
            cflags = [f for f in self.value(dotted, body, "cflags", list, default=[])
                      if isinstance(f, str)]
            dirs = [_normalize_path(p) for p in self.value(dotted, body, "dirs", list, default=[])
                    if isinstance(p, str)]
            self.profiles[name] = CompileProfile(name, compiler, cflags, dirs)
        if self.default_profile not in self.profiles:
            self._error("profile.default", f"'{self.default_profile}' has no [profile.*] table")

    def profile_for(self, src: str) -> CompileProfile:
        """The profile whose `dirs` holds the file (the longest match), else the default."""
        best, best_len = self.profiles[self.default_profile], -1
        for p in self.profiles.values():
            for d in p.dirs:
                if (src == d or src.startswith(d + os.sep)) and len(d) > best_len:
                    best, best_len = p, len(d)
        return best

    def sources(self) -> list[str]:
        """Every .c and .cpp file under the source dirs, sorted."""
        out = []
        def excluded(path: str) -> bool:
            return any(path == x or path.startswith(x + os.sep) for x in self.exclude_dirs)
        for folder in self.source_dirs:
            for root, _, files in os.walk(folder, followlinks=True):  # src/lib is a link in others/*
                if excluded(root):
                    continue
                out += [os.path.join(root, f) for f in files
                        if f.endswith((".c", ".cpp")) and not excluded(os.path.join(root, f))]
        return sorted(out)

    # --- checking files that the paths name -------------------------------------

    def check_files(self) -> None:
        if self.base and not os.path.isfile(self.base):
            self._error("rom.base", f"no ROM at '{self.base}': put your own dump there")
        if self.dsd_config and not os.path.isfile(self.dsd_config):
            self._error("dsd.config", f"no dsd config at '{self.dsd_config}'")
        if self.arm7_bios and not os.path.isfile(self.arm7_bios):
            self._warn("rom.arm7_bios", f"no BIOS at '{self.arm7_bios}': the ROM builds "
                                        "but is checked against sha1_no_bios")
        for lib in self.prebuilt_libs:
            for folder in lib.archive_dirs:
                if not os.path.isdir(folder):
                    self._warn(f"lib.{lib.name}.prebuilt", f"no folder '{folder}' yet: nothing to read from it")
        for folder in self.source_dirs:
            if not os.path.isdir(folder):
                self._warn("source.dirs", f"no source folder '{folder}' yet")


# --- merging the import list -----------------------------------------------------

def fragment_files(imports: list[str], report: ProblemReport | None = None) -> list[str]:
    """Every fragment to merge, in import order: a fragment may import others (a shared [rule.<name>],
    say), and each file comes once however many import it. tools.toml is left out: the
    toolchain loads it, and only manifest.toml may name it."""
    found: list[str] = []

    def visit(frag: str) -> None:
        frag = _normalize_path(frag)
        if frag in found or is_toolchain_table(frag):
            return
        found.append(frag)
        try:
            data, _ = read_toml_file(frag)
        except ManifestError:
            return  # _merge_tables reports it
        nested = data.get("import", [])
        if not isinstance(nested, list) or not all(isinstance(f, str) for f in nested):
            if report:
                report.error(frag, 0, "'import' must be a list of file names")
            return
        for sub in nested:
            visit(sub)

    for frag in imports:
        visit(frag)
    return found


def is_toolchain_table(frag: str) -> bool:
    """The import named tools.toml is the toolchain. Every other import is merged."""
    return os.path.basename(frag) == "tools.toml"


def _drop_profiles_of_disabled_libraries(merged: dict[str, Any]) -> list[str]:
    """Each library names one profile. A library with enable = false, or with prebuilt archives,
    drops it, and returns the folders of the dropped profile, which are then never compiled."""
    profiles = merged.get("profile", {})
    dropped: list[str] = []
    for name, table in merged.get("lib", {}).items():
        if not isinstance(table, dict):
            continue
        profile = table.get("profile", "")
        if not isinstance(profile, str):
            raise ManifestError(f"lib.{name}: profile must be one profile name, a string")
        # A library with prebuilt archives is not compiled either: its profile goes the same way.
        if table.get("enable", True) is not True or table.get("prebuilt", False) is not False:
            gone = profiles.pop(profile, None)
            if isinstance(gone, dict):
                dropped += [d for d in gone.get("dirs", []) if isinstance(d, str)]
    return dropped


def _text_of_value(path: str) -> str:
    with open(path, encoding="utf-8") as f:
        return f.read()


def _merge_tables(merged: dict[str, Any], origin: dict[str, str], frag: str, report: ProblemReport) -> None:
    """Add a fragment's tables to the manifest. A key may be set once only."""
    try:
        data, _ = read_toml_file(frag)
    except ManifestError as e:
        report.error(frag, 0, str(e))
        return
    for key, value in data.items():
        if key in FRAGMENT_KEYS:
            continue  # expanded by fragment_files()
        if key not in merged:
            merged[key] = value
            origin[key] = frag
            continue
        if isinstance(value, dict) and isinstance(merged[key], dict):
            for sub, body in value.items():
                if sub in merged[key] and merged[key][sub] == body:
                    continue  # the same table from two files (a shared rule, say): one table
                if sub in merged[key]:
                    report.error(frag, 0, f"'{key}.{sub}' is already set, differently, in another file")
                else:
                    merged[key][sub] = body
                    origin[f"{key}.{sub}"] = frag
        else:
            report.error(frag, 0, f"'{key}' is already set in another file")
