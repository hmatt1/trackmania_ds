#!/usr/bin/env python3
"""configure.py - check manifest.toml and tools/tools.toml, then write build.ninja.

Run it from the project root, then build with ninja:

    ./tools/configure.py            # check everything, write build.ninja
    ./tools/configure.py --check    # only check
    ninja                           # delink, compile, link, build the ROM,
                                    # and check its SHA1

The pipeline, with dsd (ds-decomp) doing most of the work:

    extract/ (from the bootstrap) --delink--> build/delinks/*.o
    src/**/*.c (not src/lib/) --mwcc--> build/src/*.o
    the delinked and compiled objects --mwld--> build/arm9.o
    build/arm9.o --rom config, rom build--> build/atc.nds --sha1--> OK?

extract/, dsd-config/ and the tools (compilers, wibo) come from the bootstrap; no edge here
makes them. The libraries in src/lib/ are not compiled here. Their objects come from a separate, run-once
step (tools/bootstrap/configure_libs.py, then ninja -f build_libs.ninja).

build.ninja re-runs configure by itself when the manifests, tools.toml or these
scripts change.

Exit status: 0 = build.ninja written (or --check passed), 1 = problems found
(build.ninja left alone), 2 = a file could not be read.
"""

from __future__ import annotations

import argparse
import io
import json
import os
import shlex
import subprocess
import sys

sys.dont_write_bytecode = True   # no __pycache__ in tools/
TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
PROJECT_DIR = os.path.dirname(TOOLS_DIR)
sys.path.insert(0, TOOLS_DIR)

from filetypes.parse_manifest_and_toolchain import (ProjectManifest, ManifestError, ProblemReport,  # noqa: E402
                                CustomRule, ToolchainConfig)
from filetypes.write_ninja_file import NinjaFileWriter, escape_ninja_text  # noqa: E402

# What build.ninja is made from: it is rewritten when any of these change.
CONFIGURE = ("configure.py", "filetypes/parse_manifest_and_toolchain.py", "filetypes/write_ninja_file.py")

RED, YELLOW, BOLD, RESET = "\033[31m", "\033[33m", "\033[1m", "\033[0m"


def shell_quote_path(path: str) -> str:
    """A path or word inside a ninja command: shell-quoted, '$' escaped."""
    if os.name == "nt":  # ninja hands the command to CreateProcess: Windows quoting, not a shell's
        return escape_ninja_text(subprocess.list2cmdline([path]))
    return escape_ninja_text(shlex.quote(path))


def join_compiler_flags(words: list[str]) -> str:
    """Compiler flags. Some are two words ("-enum int"), so they are not quoted."""
    return escape_ninja_text(" ".join(words))


def c_or_cpp_language_flag(src: str) -> str:
    """The -lang for a source: C++ for .cpp, else C99."""
    return "c++" if src.endswith(".cpp") else "c99"


def path_relative_to_project(path: str) -> str:
    """A path relative to the project root when it lies inside it."""
    rel = os.path.relpath(path)
    return path if rel.startswith(os.pardir) else rel


class DsdProject:
    """What `dsd json delinks` says: which objects are delinked, which are linked,
    and where the linker script and the object list go."""

    def __init__(self, data: dict) -> None:
        self.lcf_file: str = data["arm9_lcf_file"]
        self.objects_file: str = data["arm9_objects_file"]
        self.files: list[dict[str, str]] = data["files"]

    @classmethod
    def query(cls, dsd: str, config: str, report: ProblemReport) -> DsdProject | None:
        cmd = [dsd, "json", "delinks", "--config-path", config]
        try:
            r = subprocess.run(cmd, capture_output=True, text=True, timeout=60, check=False)
        except (OSError, subprocess.TimeoutExpired) as e:
            report.error(config, 0, f"could not run {' '.join(cmd)}: {e}")
            return None
        if r.returncode != 0:
            first = r.stderr.strip().splitlines()[0] if r.stderr.strip() else "no output"
            report.error(config, 0, f"{' '.join(cmd)} failed: {first}")
            return None
        return cls(json.loads(r.stdout))

    def delink_files(self) -> list[str]:
        return sorted({f["delink_file"] for f in self.files})

    def objects_to_link(self) -> list[str]:
        return [f["object_to_link"] for f in self.files]


class NinjaBuildPlan:
    """Turns a checked Manifest, Toolchain and dsd project into build.ninja."""

    def __init__(self, manifest: ProjectManifest, toolchain: ToolchainConfig, dsd: DsdProject,
                 config_files: list[str], output: str, configure_args: list[str]) -> None:
        self.m = manifest
        self.t = toolchain
        self.dsd = dsd
        self.config_files = config_files
        self.output = output
        self.configure_args = configure_args
        b = manifest.build_dir
        self.arm9_o = f"{b}/arm9.o"
        # dsd writes rom_config.yaml next to the module objects its config names
        # (build_path/build/ in dsd-config), so that is where ninja finds it.
        self.rom_config = f"{b}/build/rom_config.yaml"
        self.rom_out = f"{b}/{manifest.name}.nds"
        # Written by `dsd rom extract` in the bootstrap; no edge here makes it.
        self.extract_config = f"{manifest.extract_dir}/config.yaml"
        bios = manifest.arm7_bios
        self.bios = bios if bios and os.path.isfile(bios) else ""   # "" when absent
        self.n: NinjaFileWriter

    def tool(self, key: str) -> str:
        return " ".join(shell_quote_path(w) for w in self.t.command(key))

    def exe(self) -> str:
        """What runs the Metrowerks .exe tools: wibo on Linux and macOS, nothing on Windows."""
        return "" if os.name == "nt" else self.tool("wibo") + " "

    def write(self, out: io.TextIOBase) -> None:
        """build.ninja: the game's own sources, delink, link, ROM. Library objects are inputs that
        tools/bootstrap/configure_libs.py and build_libs.ninja make, not edges of this graph."""
        self.header(out, "Generated by tools/configure.py from manifest.toml and tools/tools.toml. "
                         "Do not edit: change those files, ninja re-runs configure by itself.")
        n = self.n
        self.regenerate()
        self.custom_steps()
        self.rom_steps()
        self.compile_steps(game_sources(self.m))
        self.link_steps()
        self.checks()
        n.default(self.rom_out)

    def write_libs(self, out: io.TextIOBase) -> None:
        """build_libs.ninja: every source of every imported library that is compiled, not prebuilt."""
        self.header(out, "Generated by tools/bootstrap/configure_libs.py. Builds every object of the "
                         "compiled libraries: ninja -f build_libs.ninja")
        self.custom_steps()
        objects = self.compile_steps(library_sources(self.m))
        self.n.default(objects or ["build.ninja"])

    def header(self, out: io.TextIOBase, comment: str) -> None:
        self.n = NinjaFileWriter(out)
        n = self.n
        n.comment(comment)
        n.newline()
        n.variable("builddir", self.m.build_dir)
        n.comment("Every tool in tools.toml, as $name for the rules below.")
        for key in self.t.tools:
            n.variable(key, self.tool(key))
        n.variable("mwcc_root", shell_quote_path(self.t.mwcc_root))
        n.variable("arm7_bios_flag", f"--arm7-bios {shell_quote_path(self.bios)}" if self.bios else "")
        n.newline()
        n.comment("Compiling shares this many slots; ninja -jN can only lower it. [build] ninja_cpu_core_pool.")
        if self.m.ninja_cpu_core_pool:
            n.pool("cpu", self.m.ninja_cpu_core_pool)

    @property
    def cpu_pool(self) -> str:
        return "cpu" if self.m.ninja_cpu_core_pool else ""

    def regenerate(self) -> None:
        n = self.n
        n.comment("build.ninja itself: re-run configure when what it reads changes.")
        n.rule("configure", " ".join(shell_quote_path(w) for w in [self.t.tools["python"].path,
                                                     *self.configure_args]),
               description="CONFIGURE", generator=True,
               restat=True)   # a script it leaves unchanged keeps its old time
        scripts = [path_relative_to_project(os.path.join(TOOLS_DIR, f)) for f in CONFIGURE]
        n.build([self.output, *self.scripts()], "configure",
                implicit=[*self.m.texts.keys(), self.m.path, self.m.tools_file,
                          self.m.dsd_config, *self.config_files, *scripts])
        n.newline()

    def scripts(self) -> list[str]:
        """The file each [rule.<name>] with a script runs. Configure writes them, so the
        configure edge makes them: a deleted one makes ninja run configure again."""
        return [script_path(self.m.build_dir, r) for r in self.t.rules if r.script]

    def custom_steps(self) -> None:
        """The [rule.<name>] tables of tools.toml and libs.toml, written as they are, in the order listed."""
        n = self.n
        n.comment("Custom rules from tools/tools.toml and libs.toml.")
        for r in self.t.rules:
            n.rule(r.name, r.command, description=r.description or r.name, pool=r.pool)
            script = [script_path(self.m.build_dir, r)] if r.script else []
            n.build(r.outputs, r.name, r.inputs, implicit=script,
                    variables={**r.vars, **({"script": script[0]} if script else {})})
            n.newline()

    def rom_steps(self) -> None:
        n, dsd = self.n, self.tool("dsd")
        cfg = shell_quote_path(self.m.dsd_config)
        bios = [self.bios] if self.bios else []
        n.comment("Cut the extracted code into objects, as the delinks.txt files say.")
        n.rule("delink", f"{dsd} delink --config-path {cfg}", description="DELINK")
        n.build(self.dsd.delink_files(), "delink", [self.extract_config, *self.config_files])
        n.newline()

        n.comment("The linker script, and the objects it links in their order.")
        # lcf_keep.py runs dsd lcf and adds the keep list of the units linked from their archives (see its text);
        # lcf_symbols.py runs that, then defines the values of lcf_symbols.txt that Nintendo's script defined
        matched = f"{self.m.build_dir}/matched_link.toml"
        keep = path_relative_to_project(os.path.join(TOOLS_DIR, "bootstrap", "lcf_keep.py"))
        defs_py = path_relative_to_project(os.path.join(TOOLS_DIR, "bootstrap", "lcf_symbols.py"))
        defs = path_relative_to_project(os.path.join(os.path.dirname(self.m.dsd_config), "lcf_symbols.txt"))
        game_keep = path_relative_to_project(os.path.join(os.path.dirname(self.m.dsd_config), "keep.txt"))
        py = self.tool('python')
        n.rule("lcf", f"{py} {shell_quote_path(defs_py)} {shell_quote_path(self.dsd.lcf_file)} {shell_quote_path(defs)} -- "
                      f"{py} {shell_quote_path(keep)} {shell_quote_path(self.dsd.lcf_file)} "
                      f"{shell_quote_path(matched)} -- {dsd} lcf --config-path {cfg}", description="LCF")
        n.build([self.dsd.lcf_file, self.dsd.objects_file], "lcf",
                [self.extract_config, *self.config_files],
                implicit=[keep, defs_py, *([matched] if os.path.isfile(matched) else []),
                          *([defs] if os.path.isfile(defs) else []),
                          *([game_keep] if os.path.isfile(game_keep) else [])])
        n.newline()

        n.comment(f"From the linked ELF to {self.rom_out}.")
        n.rule("rom_config", f"{dsd} rom config --elf $in --config {cfg}",
               description="ROM CONFIG")
        n.build(self.rom_config, "rom_config", self.arm9_o)
        n.rule("rom_build", f"{dsd} rom build --config $in --rom $out $arm7_bios_flag",
               description="ROM $out")
        n.build(self.rom_out, "rom_build", self.rom_config, implicit=bios)
        n.newline()

    def compile_steps(self, sources: list[str]) -> list[str]:
        """One mwcc edge per source; returns the objects."""
        n = self.n
        objects = []
        n.comment("Compile a C file with mwccarm, run through wibo on Linux.")
        n.comment("A library's source sees its own include folders first, then every imported library's, then the project's; the game's "
                  "sees every imported library's, then the project's.")
        # On Windows mwccarm also writes the headers each source includes (-MD -gccdep: a gcc-style
        # <object>.d next to the object), and ninja rebuilds the object when one of them changes. Under
        # wibo it would write Windows paths, which ninja would never find, so there it stays off.
        if os.name == "nt":
            n.comment("-MD -gccdep: the headers it includes, in $basedir/<name>.d, for ninja to rebuild on.")
            n.rule("mwcc", f"{self.exe()}$cc $cflags $includes -MD -gccdep -c $in -o $basedir/",
                   description="MWCC $in", pool=self.cpu_pool, depfile="$out_d", deps="gcc")
        else:
            n.rule("mwcc", f"{self.exe()}$cc $cflags $includes -c $in -o $basedir/",
                   description="MWCC $in", pool=self.cpu_pool)
        for src in sources:
            p = self.m.profile_for(src)
            own = self.m.profile_include_dirs.get(p.name)
            dirs = self.m.include_dirs if own is None else own + [d for d in self.m.include_dirs if d not in own]
            base = os.path.join(self.m.build_dir, os.path.splitext(src)[0])
            cc = self.t.compiler(p.compiler)
            n.build(base + ".o", "mwcc", src, implicit=self.t.made,
                    variables={"cc": shell_quote_path(cc),
                               "cflags": join_compiler_flags([*p.cflags, f"-lang={c_or_cpp_language_flag(src)}"]),
                               "includes": " ".join(f"-i {shell_quote_path(d)}" for d in dirs),
                               "basedir": shell_quote_path(os.path.dirname(base)),
                               "out_d": shell_quote_path(base + ".d")})
            objects.append(base + ".o")
        n.newline()
        return objects

    def link_steps(self) -> None:
        n = self.n
        ld = self.t.linker(self.m.profiles[self.m.default_profile].compiler)
        n.comment("Link every object, delinked or compiled, into one ELF.")
        n.rule("mwld", f"{self.exe()}{shell_quote_path(ld)} {join_compiler_flags(self.m.ld_flags)} "
                       "$extra_ld_flags @$objects_file $lcf_file -o $out", description="MWLD $out")
        n.build(self.arm9_o, "mwld", [*self.dsd.objects_to_link(), self.dsd.lcf_file,
                                      self.dsd.objects_file],
                implicit=self.t.made,
                variables={"extra_ld_flags": join_compiler_flags(self.m.arm9_ld_flags),
                           "lcf_file": shell_quote_path(self.dsd.lcf_file),
                           "objects_file": shell_quote_path(self.dsd.objects_file)})
        n.newline()

    def checks(self) -> None:
        n = self.n
        n.comment("Does the built ROM hash to what it should? With the BIOS that is the base "
                  "ROM's SHA1; without it, [rom] sha1_no_bios.")
        want = self.m.sha1 if self.bios else self.m.sha1_no_bios
        check = ("import hashlib,sys; h=hashlib.sha1(open(sys.argv[1],'rb').read()).hexdigest(); "
                 "ok=h==sys.argv[2]; print(sys.argv[1]+': '+('OK' if ok else 'FAILED, sha1 '+h)); "
                 "ok and open(sys.argv[3],'w').close(); sys.exit(0 if ok else 1)")
        n.rule("sha1", f'{self.tool("python")} -c "{check}" $in $want $out', description="SHA1 $in")
        n.build(f"{self.m.build_dir}/sha1.ok", "sha1", self.rom_out,
                variables={"want": want})
        n.phony("check", f"{self.m.build_dir}/sha1.ok")
        n.newline()


LIB_DIR = "src/lib" + os.sep


def game_sources(manifest: ProjectManifest) -> list[str]:
    """The sources build.ninja compiles: every one outside src/lib/."""
    return [s for s in manifest.sources() if not s.startswith(LIB_DIR)]


def library_sources(manifest: ProjectManifest) -> list[str]:
    """The sources build_libs.ninja compiles: those under src/lib/ that an imported library's
    profile claims. A file only the default profile would take belongs to no imported library."""
    default = manifest.profiles.get(manifest.default_profile)
    return [s for s in manifest.sources()
            if s.startswith(LIB_DIR) and manifest.profile_for(s) is not default]


def missing_library_objects(manifest: ProjectManifest, dsd: DsdProject) -> list[str]:
    """Objects the link needs from build/src/lib/ that are not built yet."""
    lib_build = f"{manifest.build_dir}/{LIB_DIR}"
    return [o for o in dsd.objects_to_link() if o.startswith(lib_build) and not os.path.isfile(o)]


def main() -> int:
    ap = argparse.ArgumentParser(description="Check manifest.toml and tools/tools.toml, "
                                             "then write build.ninja.")
    ap.add_argument("--manifest", default="manifest.toml")
    ap.add_argument("-o", "--output", default="build.ninja")
    ap.add_argument("--check", action="store_true", help="check only, do not write build.ninja")
    args = ap.parse_args()
    os.chdir(PROJECT_DIR)

    color = sys.stderr.isatty()
    paint = (lambda c, s: f"{c}{s}{RESET}") if color else (lambda c, s: s)
    report = ProblemReport()
    try:
        manifest = ProjectManifest.load(args.manifest, report)
        toolchain = ToolchainConfig.load(manifest.tools_file, report)
    except ManifestError as e:
        print(paint(RED, str(e)), file=sys.stderr)
        return 2
    toolchain.add_rules(manifest.data.get("rule", {}))
    toolchain.keep_rules_for(manifest.data.get("lib", {}), report)
    toolchain.resolve(report)
    manifest.check_files()

    text = None
    if report.ok:
        config_files = list_dsd_config_text_files(manifest.dsd_config)
        dsd = DsdProject.query(toolchain.tools["dsd"].path, manifest.dsd_config, report)
        if dsd is not None and report.ok:
            configure_args = [path_relative_to_project(os.path.join(TOOLS_DIR, "configure.py"))] + sys.argv[1:]
            buf = io.StringIO()
            NinjaBuildPlan(manifest, toolchain, dsd, config_files, args.output, configure_args).write(buf)
            text = buf.getvalue()

    for p in report.problems:
        print(paint(RED if p.severity == "error" else YELLOW, str(p)), file=sys.stderr)
    if toolchain.missing_unused:
        names = ", ".join(t.key for t in toolchain.missing_unused)
        print(f"note: tools not found but not needed yet: {names}", file=sys.stderr)
    print(f"{len(report.errors)} error(s), {len(report.warnings)} warning(s)", file=sys.stderr)
    if not report.ok or text is None:
        return 1
    if args.check:
        return 0
    tmp = args.output + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        f.write(text)
    os.replace(tmp, args.output)
    for r in toolchain.rules:
        if r.script:
            write_if_changed(script_path(manifest.build_dir, r), r.script)
    missing = missing_library_objects(manifest, dsd)
    if missing:
        print(paint(YELLOW, f"note: the link needs {len(missing)} library object(s) not built yet, e.g. "
                            f"{missing[0]}. Build them first:\n  python3 tools/bootstrap/configure_libs.py "
                            "&& ninja -f build_libs.ninja"), file=sys.stderr)
    print(paint(BOLD, f"wrote {args.output}"), file=sys.stderr)
    return 0


def script_path(build_dir: str, rule: CustomRule) -> str:
    return f"{build_dir}/rules/{rule.name}.py"


def write_if_changed(path: str, text: str) -> None:
    """Leave an unchanged file alone, so ninja does not rebuild what reads it."""
    if os.path.isfile(path):
        with open(path, encoding="utf-8") as f:
            if f.read() == text:
                return
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)


def list_dsd_config_text_files(config: str) -> list[str]:
    """Every delinks/symbols/relocs.txt of the dsd project, sorted."""
    out = []
    for root, _, files in os.walk(os.path.dirname(config)):
        out += [os.path.join(root, f) for f in files
                if f in ("delinks.txt", "symbols.txt", "relocs.txt")]
    return sorted(out)


if __name__ == "__main__":
    sys.exit(main())
