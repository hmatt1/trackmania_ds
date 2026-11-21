"""Full-screen interactive matcher (Textual): decide what the auto matcher could not. Started by interactive_matcher.py.

Left box: the dsd symbols around the address, paired by name with the functions of the highlighted candidate's
object, in the order the linker keeps them. h/ = a header declares it, o/ = only the object has it (static).
Grey object function: no sure function has that name (the ROM probably has a gap there). An arrow joins a name
present on both sides. Right: the suggestions (best-paired object first), then the naming contentions.

Up/Down (k/j) move through the suggestions, Enter picks one, Left/Right (h/l) go to the previous/next address.
A name already taken at another address (sure there, or picked there) is shown crossed with x; Enter on it only warns.
Space tags the highlighted name for the `// alternatives:` comment in symbols.txt, A tags or untags every name,
Backspace shows the end of long names, Q saves and quits. Decisions go to build/interactive_matcher.toml and
apply_matches.py writes them (renames and comments) into symbols.txt.
"""

import os
import re
import struct
import subprocess
import tempfile
import tomllib
from difflib import SequenceMatcher
from pathlib import Path

from rich.text import Text
from textual.app import App
from textual.binding import Binding
from textual.containers import Horizontal, Vertical, VerticalScroll
from textual.screen import ModalScreen
from textual.widgets import Label, ListItem, ListView, Static

from filetypes import elf
from filetypes.toml import Hex, table
import ds_lib
import extract_member

WINDOW = 12     # dsd symbols shown above and below the address
NAME_WIDTH = 30  # longer names are cut to this many characters
ARROW = " ------> "
NO_ARROW = " " * len(ARROW)
DIM, GOOD = "bright_black", "bright_green"
TOAST_SECONDS = 4


def rom_object(code, name, thumb):
    """A minimal ELF relocatable holding one function's bytes, so the MW linker can disassemble it."""
    shstr, strtab = b"\0.text\0.symtab\0.strtab\0.shstrtab\0", b"\0$" + (b"t" if thumb else b"a") + b"\0" + name.encode() + b"\0"
    sym = struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0) + struct.pack("<IIIBBH", 1, 0, 0, 0, 0, 1) \
        + struct.pack("<IIIBBH", 4, 0, len(code), 0x12, 0, 1)
    text = 52
    sym_off = (text + len(code) + 3) // 4 * 4
    str_off = sym_off + len(sym)
    shs_off = str_off + len(strtab)
    sh_off = (shs_off + len(shstr) + 3) // 4 * 4

    def sh(*f):
        return struct.pack("<IIIIIIIIII", *f)

    shdrs = sh(0, 0, 0, 0, 0, 0, 0, 0, 0, 0) + sh(1, 1, 6, 0, text, len(code), 0, 0, 4, 0) \
        + sh(7, 2, 0, 0, sym_off, len(sym), 3, 2, 4, 16) + sh(15, 3, 0, 0, str_off, len(strtab), 0, 0, 1, 0) \
        + sh(23, 3, 0, 0, shs_off, len(shstr), 0, 0, 1, 0)
    head = b"\x7fELF\x01\x01\x01" + b"\0" * 9 + struct.pack("<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, sh_off, 0x02100000, 52, 0, 0, 40, 5, 4)
    body = code + b"\0" * (sym_off - text - len(code)) + sym + strtab + shstr
    return head + body + b"\0" * (sh_off - 52 - len(body)) + shdrs


def listing(text, name):
    """The instruction lines of one function from `mwldarm -dis` output: ["0000 E3A01000 mov r1,#0", ...]."""
    out, on = [], False
    for line in text.splitlines():
        if re.match(r"^0x[0-9A-F]{8}\s+" + re.escape(name) + r":\s*$", line):
            on = True
        elif on:
            m = re.match(r"^0x([0-9A-F]{8})\s+0x([0-9A-F]{4,8})\s+(.*?)\s*(;.*)?$", line)
            if m:
                out.append(f"{m[1][-4:]} {m[2]} {m[3]}")
            elif out:
                break
    return out


class DisasmScreen(ModalScreen):
    """The ROM function and the highlighted candidate side by side. Escape or Ctrl+A closes it."""
    DEFAULT_CSS = """
    DisasmScreen { align: center middle; background: $background 60%; }
    #dis { width: 90%; height: 85%; border: round ansi_blue; background: $surface; padding: 0 1; }
    #dis-cols { height: 1fr; }
    .dis-col { width: 1fr; height: 100%; border: round ansi_blue; }
    """
    BINDINGS = [Binding("escape,ctrl+a", "close", show=False)]

    def __init__(self, left, right):
        super().__init__()
        self.left, self.right = left, right  # (title, [lines])

    def compose(self):
        with Vertical(id="dis"):
            with Horizontal(id="dis-cols"):
                for title, lines in (self.left, self.right):
                    box = VerticalScroll(classes="dis-col")
                    box.border_title = title
                    with box:
                        yield Static(Text("\n".join(lines) or "(nothing to show)"))

    def action_close(self):
        self.dismiss()


def pair_rows(left, right, here, fn):
    """Align symbols and object functions by name, as Text. left [(addr, name, size)], right [(tag, name, dead, size)]."""
    width = max([len(f"{a:08x} {z:>6}  {n}") + 2 for a, n, z in left] + [20])
    ops = SequenceMatcher(None, [n for _, n, _ in left], [n for _, n, _, _ in right], autojunk=False).get_opcodes()

    def left_cell(i):
        if i is None:
            return " " * width
        a, n, z = left[i]
        return f"{'>' if a == here else ' '}{a:08x} {z:>6}  {n}".ljust(width)

    def right_cell(j):
        if j is None:
            return Text("")
        tag, n, dead, z = right[j]
        return Text(f"{z:>6} " + (f">> {tag}{n} <<" if n == fn else f"   {tag}{n}"), style=DIM if dead else "")

    rows = Text()
    for op, i1, i2, j1, j2 in ops:
        if op == "equal":
            pairs = [(i1 + k, j1 + k, ARROW) for k in range(i2 - i1)]
        else:
            pairs = [(i1 + k if i1 + k < i2 else None, j1 + k if j1 + k < j2 else None, NO_ARROW)
                     for k in range(max(i2 - i1, j2 - j1))]
        for i, j, arrow in pairs:
            if rows:
                rows.append("\n")
            rows.append(left_cell(i) + arrow)
            rows.append(right_cell(j))
    return rows


class Matcher(App):
    CSS = """
    Screen { background: ansi_default; color: ansi_default; }
    #body { height: 1fr; }
    #left { width: 1fr; }
    #top { height: 1fr; }
    #pairs { width: 1fr; height: 100%; border: round ansi_blue; }
    #pairs-text { width: auto; padding: 0 1; }
    #lower { height: 14; }
    #lowleft { width: 52; }
    #status, #controls { height: auto; border: round ansi_blue; padding: 0 1; }
    #info { width: 1fr; height: 100%; border: round ansi_blue; }
    #info-text { padding: 0 1; }
    #status { text-align: center; }
    #suggestions { height: 100%; border: round ansi_blue; }
    #suggestions > ListItem.-highlight, #suggestions:focus > ListItem.-highlight { background: ansi_bright_black; }
    #contention { height: 1fr; padding: 0 1; border: round #4b3a6b; }
    #contention.busy { border: round ansi_red; }
    """
    BINDINGS = [
        Binding("up,k", "cursor(-1)", show=False), Binding("down,j", "cursor(1)", show=False),
        Binding("left,h", "move(-1)", show=False), Binding("right,l", "move(1)", show=False),
        Binding("backspace", "flip", show=False), Binding("space", "tag", show=False),
        Binding("a", "tag_all", show=False), Binding("q,escape", "save_quit", show=False),
        Binding("ctrl+a", "disasm", show=False),
    ]

    def __init__(self, root, data, build, log, decisions):
        super().__init__()
        self.root, self.path = root, build / "interactive_matcher.toml"
        self.mods = {m.name: m for m in ds_lib.load_modules(data)}
        self.mwld = self.find_mwld(root, data)
        self.dis_cache = {}
        cands = log.get("candidate", [])
        self.sure = {}  # key -> (module, addr) of a sure candidate
        groups = {}
        for c in cands:
            if c["band"] == "sure":
                self.sure.setdefault(c["key"], (c["module"], c["addr"]))
            groups.setdefault((c["module"], c["addr"]), []).append(c)
        self.todo = sorted((k, [c for c in g if c["band"] == "plausible"]) for k, g in groups.items()
                           if not any(c["band"] == "sure" for c in g) and any(c["band"] == "plausible" for c in g))
        self.opts = dict(self.todo)
        self.pick, self.tags, self.kept = {}, {}, []
        for d in decisions:
            k = (d["module"], d["addr"])
            if d["action"] == "pick" and k in self.opts:
                self.pick[k] = next((c for c in self.opts[k] if c["key"] == d["key"]), None)
            elif d["action"] == "alternatives" and k in self.opts:
                self.tags[k] = set(d["names"])
            else:
                self.kept.append(d)  # rejects, and decisions for addresses the matcher no longer asks about
        self.pick = {k: c for k, c in self.pick.items() if c}
        self.objects, self.archives = {}, {}
        self.declared = self.read_headers()
        self.arrows = {}
        for k, cs in self.todo:
            near = self.window(k)
            left = [n for _, n, _ in near]
            self.arrows[k] = {}
            for o in {c["objs"][0] for c in cs if c["objs"]}:
                right = [n for _, n, _, _ in self.object_functions(o)]
                self.arrows[k][o] = sum(b.size for b in SequenceMatcher(None, left, right, autojunk=False).get_matching_blocks())
            cs.sort(key=lambda c: -self.arrows[k].get(c["objs"][0] if c["objs"] else "", 0))
        self.position, self.show_end = 0, False
        self.widest = max([len(c["name"]) for _, cs in self.todo for c in cs] + [12])

    @staticmethod
    def find_mwld(root, data):
        """tools/wibo and the mwldarm.exe of the manifest's default profile compiler."""
        profile = data.get("profile", {})
        version = profile.get(profile.get("default", "game"), {}).get("compiler", "")
        for exe in sorted((root / "tools" / "mwccarm").glob("*/*/mwldarm.exe")):
            if exe.parent.parent.name + "/" + exe.parent.name == version or not version:
                return [str(root / "tools" / "wibo"), str(exe), "-dis"]
        return None

    def disassemble(self, path):
        done = subprocess.run([*self.mwld, str(path)], capture_output=True, text=True, errors="replace")
        return done.stdout

    def rom_lines(self, k):
        m = self.mods[k[0]]
        f = next((f for f in m.funcs if f[0] == k[1]), None)
        if not f:
            return [], "no dsd function at the address"
        name = f[1]
        with tempfile.TemporaryDirectory() as tmp:
            obj = Path(tmp) / "rom.o"
            obj.write_bytes(rom_object(m.code[k[1] - m.base:k[1] - m.base + f[3]], name, f[2] == "thumb"))
            return listing(self.disassemble(obj), name), f"ROM {name}  0x{k[1]:08x}  {f[3]} bytes ({f[2]})"

    def candidate_lines(self, c):
        label = c["objs"][0]
        archive, paren, member = label.partition("(")
        key = (label, c["name"])
        if key not in self.dis_cache:
            with tempfile.TemporaryDirectory() as tmp:
                obj = Path(tmp) / "lib.o"
                extract_member.extract(str(self.root / archive) if paren else "", member.rstrip(")") if paren else "",
                                       str(obj), str(self.root / archive))
                self.dis_cache[key] = listing(self.disassemble(obj), c["name"])
        return self.dis_cache[key]

    def action_disasm(self):
        if isinstance(self.screen, DisasmScreen):
            return self.screen.dismiss()
        if not self.mwld:
            return self.say("no mwldarm.exe found under tools/mwccarm", warn=True)
        k, c = self.key, self.highlighted()
        rom, title = self.rom_lines(k)
        right = (f"{c['name']}  {c['objs'][0].rsplit('/', 1)[-1]}", self.candidate_lines(c)) if c and c["objs"] \
            else ("(no choice) highlighted", [])
        self.push_screen(DisasmScreen((title, rom), right))

    def read_headers(self):
        declared = {}
        for p in sorted((self.root / "src").rglob("*.h")):
            for line in p.read_text(errors="ignore").splitlines():
                if ";" in line:
                    for n in re.findall(r"\b(\w+)\s*\(", line):
                        declared.setdefault(n, p)
        return declared

    def object_functions(self, label):
        """[(tag, name, dead)] of one object's functions in emission order."""
        if label not in self.objects:
            archive, paren, member = label.partition("(")
            path = self.root / archive
            if archive not in self.archives:
                self.archives[archive] = {o.member: o for o in elf.read_objects(path)} if path.exists() else {}
            obj = self.archives[archive].get(member.rstrip(")") if paren else path.name)
            fns = sorted(obj.functions(), key=lambda s: (s.shndx, s.value)) if obj else []
            self.objects[label] = [(ds_lib.sym_key(obj, s), s.name, s.size, obj, s) for s in fns]
        taken = {c["key"] for c in self.pick.values()}
        return [("h/" if n in self.declared else "o/", n, key not in self.sure and key not in taken, z)
                for key, n, z, _, _ in self.objects[label]]

    def window(self, k):
        """[(addr, name)] of the dsd functions around the address."""
        funcs = self.mods[k[0]].funcs
        here = next((i for i, f in enumerate(funcs) if f[0] >= k[1]), len(funcs))
        return [(f[0], f[1], f[3]) for f in funcs[max(0, here - WINDOW): here + WINDOW + 1]]

    def say(self, text, warn=False):
        """Every popup goes through here, so they all look the same."""
        self.notify(text, severity="warning" if warn else "information", timeout=TOAST_SECONDS)

    def taken(self, k, c):
        """Where this candidate's name is already used: "sure at module:addr", "picked at ...", or None."""
        s = self.sure.get(c["key"])
        if s:
            return f"sure at {s[0]}:0x{s[1]:08x}"
        for o, p in self.pick.items():
            if o != k and p["key"] == c["key"]:
                return f"picked at {o[0]}:0x{o[1]:08x}"
        return None

    def fit(self, n):
        if len(n) <= NAME_WIDTH:
            return n
        return "…" + n[-(NAME_WIDTH - 1):] if self.show_end else n[:NAME_WIDTH - 1] + "…"

    def compose(self):
        with Horizontal(id="body"):
            with Vertical(id="left"):
                with Horizontal(id="top"):
                    with VerticalScroll(id="pairs"):
                        yield Static("", id="pairs-text")
                    yield ListView(id="suggestions")
                with Horizontal(id="lower"):
                    with Vertical(id="lowleft"):
                        yield Static("", id="status")
                        yield Static("", id="controls")
                    with VerticalScroll(id="info"):
                        yield Static("", id="info-text")
            with VerticalScroll(id="contention"):
                yield Static("", id="contention-text")

    async def on_mount(self):
        w = min(self.widest, NAME_WIDTH)
        self.query_one("#suggestions").styles.width = w + 8
        self.query_one("#suggestions").border_title = "suggestions"
        self.query_one("#contention").styles.width = w + 20
        for b in ("#pairs", "#contention", "#info"):
            self.query_one(b).can_focus = False
        self.query_one("#suggestions").focus()
        self.query_one("#controls").update(Text("\n".join([
            "hjkl, arrows: move", "right/left: next/previous address", "enter: pick",
            "space: tag the name for the comment", "a: tag or untag all", "backspace: end of long names", "q: save and quit"])))
        if not self.todo:
            self.exit(message="nothing to decide")
            return
        await self.show()

    @property
    def key(self):
        return self.todo[self.position][0]

    def highlighted(self):
        i = self.query_one("#suggestions", ListView).index
        return self.opts[self.key][i - 1] if i else None

    async def show(self, cursor=None):
        k = self.key
        lv = self.query_one("#suggestions", ListView)
        await lv.clear()
        picked = self.pick.get(k)
        green = f"bold {GOOD}"
        items = [ListItem(Label(Text("[ (no choice) ]", style=green) if picked is None else Text("  (no choice)  ")))]
        tags = self.tags.get(k, set())
        arrows = self.arrows[k]
        for c in self.opts[k]:
            plus = "+" if c["name"] in tags else " "
            if c is picked:
                items.append(ListItem(Label(Text(f"[{plus}{self.fit(c['name'])} ]", style=green))))
            elif self.taken(k, c):
                items.append(ListItem(Label(Text(f"x{plus}{self.fit(c['name'])} ", style=f"{DIM} strike"))))
            else:
                grey = "" if arrows.get(c["objs"][0] if c["objs"] else "") else DIM
                items.append(ListItem(Label(Text(f"{plus} {self.fit(c['name'])}  ", style=grey))))
        await lv.extend(items)
        lv.index = 0 if cursor is None else cursor
        self.show_pairs()
        self.show_contention()

    def show_pairs(self):
        k = self.key
        c = self.highlighted()
        box = self.query_one("#pairs", VerticalScroll)
        obj = c["objs"][0] if c and c["objs"] else None
        right = self.object_functions(obj) if obj else []
        header = self.declared.get(c["name"]) if c else None
        box.border_title = "symbols" if not obj else f"symbols  |  {obj}  |  " + (
            str(header.relative_to(self.root)) if header else "no header declares this name")
        rows = pair_rows(self.window(k), right, k[1], c["name"] if c else None)
        self.query_one("#pairs-text", Static).update(rows)
        row = next((i for i, t in enumerate(rows.plain.splitlines()) if t.startswith(">")), 0)
        self.call_after_refresh(lambda: box.scroll_to(y=max(0, row - box.content_size.height // 2), animate=False))
        now = next((f[1] for f in self.mods[k[0]].funcs if f[0] == k[1]), "(no dsd function)")
        self.show_info(c, now)
        self.query_one("#status", Static).update(Text(
            f"{self.position + 1} / {len(self.todo)}\n{k[0]}:0x{k[1]:08x}  {now}\n{len(self.tags.get(k, ()))} names tagged +"))

    def show_info(self, c, rom_name):
        """The candidate under the cursor: sizes, how its bytes compare with the ROM function here, where it comes from."""
        box = self.query_one("#info", VerticalScroll)
        box.border_title = "candidate"
        if not c:
            self.query_one("#info-text", Static).update(Text("(no choice) highlighted"))
            return
        k = self.key
        m = self.mods[k[0]]
        label = c["objs"][0] if c["objs"] else None
        self.object_functions(label) if label else None
        entry = next((e for e in self.objects.get(label, []) if e[0] == c["key"]), None)
        lines = [f"{c['name']}", f"  mode {c['mode']}, {c['size']} bytes"]
        if c["why"] != "hint":  # the log does not record a specific reason yet
            lines.append(f"  reason: {c['why']}")
        rom = next((f for f in m.funcs if f[0] == k[1]), None)
        if entry and rom:
            _, _, size, obj, sym = entry
            lib = obj.sections[sym.shndx].data[sym.value:sym.value + sym.size]
            code = m.code[k[1] - m.base:k[1] - m.base + rom[3]]
            n = min(len(lib), len(code))
            same = sum(a == b for a, b in zip(lib, code))
            sites = {r.offset - sym.value + i for r in obj.relocs.get(sym.shndx, ()) if sym.value <= r.offset < sym.value + sym.size for i in range(4)}
            diff = {i for i in range(n) if lib[i] != code[i]}
            lines += [f"  {rom_name}: {rom[3]} bytes ({rom[2]})",
                      f"  library {size} bytes" + ("  = same size" if size == rom[3] else f"  ({size - rom[3]:+d} vs ROM)"),
                      f"  bytes equal: {same} / {max(len(lib), len(code))}",
                      f"  differing bytes at relocation sites: {len(diff & sites)} / {len(diff)}"]
        elif entry:
            lines.append(f"  library {entry[2]} bytes; no dsd function at the address")
        lines.append(f"  object: {label}")
        found = self.declared.get(c["name"])
        lines.append("  header: " + (str(found.relative_to(self.root)) if found else "none declares it"))
        taken = self.taken(k, c)
        if taken:
            lines.append(f"  NAME TAKEN: {taken}")
        self.query_one("#info-text", Static).update(Text("\n".join(lines)))

    def show_contention(self):
        """Names this address shares with other undecided addresses (grouped by address), and names sure elsewhere."""
        k = self.key
        mine = {c["name"] for c in self.opts[k]}
        lines = []
        for n, (o, cs) in enumerate(self.todo, 1):
            if o == k:
                continue
            shared = [c["name"] for c in cs if c["name"] in mine]
            if shared:
                p = self.pick.get(o)
                lines += [f"( {n} / {len(self.todo)} ) {o[0]}:0x{o[1]:08x}", f"  [ {self.fit(p['name']) if p else '(no choice)'} ]"]
                lines += [f"    {self.fit(s)}" for s in shared]
        for c in self.opts[k]:
            if c["key"] in self.sure:
                lines.append(f"{c['name']}: {self.taken(k, c)}")
        box = self.query_one("#contention")
        box.border_title = "naming contentions"
        box.set_class(bool(lines), "busy")
        self.query_one("#contention-text", Static).update(Text("\n".join(lines) or "no names in contention"))

    def on_list_view_highlighted(self, event):
        self.show_pairs()

    async def on_list_view_selected(self, event):
        k, i = self.key, event.list_view.index
        if not i:
            self.pick.pop(k, None)
            self.say(f"0x{k[1]:08x}: no choice")
        else:
            c = self.opts[k][i - 1]
            where = self.taken(k, c)
            if where:
                self.say(f"{c['name']} is already taken: {where}", warn=True)
                return
            self.pick[k] = c
            self.say(f"0x{k[1]:08x} -> {c['name']}")
        await self.show(i)

    def action_cursor(self, step):
        lv = self.query_one("#suggestions", ListView)
        if lv.index is not None:
            lv.index = min(max(lv.index + step, 0), len(lv.children) - 1)

    async def action_move(self, step):
        p = min(max(self.position + step, 0), len(self.todo) - 1)
        if p != self.position:
            self.position = p
            await self.show()

    async def action_flip(self):
        self.show_end = not self.show_end
        await self.show(self.query_one("#suggestions", ListView).index)

    async def action_tag(self):
        c = self.highlighted()
        if c:
            self.tags.setdefault(self.key, set()).symmetric_difference_update({c["name"]})
            await self.show(self.query_one("#suggestions", ListView).index)

    async def action_tag_all(self):
        k, names = self.key, {c["name"] for c in self.opts[self.key]}
        self.tags[k] = set() if names <= self.tags.get(k, set()) else names
        await self.show(self.query_one("#suggestions", ListView).index)

    def action_save_quit(self):
        rows = [d for d in self.kept if (d["module"], d["addr"]) not in self.pick]
        rows += [dict(module=k[0], addr=k[1], key=c["key"], name=c["name"], action="pick") for k, c in self.pick.items()]
        for k, cs in self.todo:  # tagged names in suggestion order, so the comment reads best-first
            names = [c["name"] for c in cs if c["name"] in self.tags.get(k, ())]
            if names:
                rows.append(dict(module=k[0], addr=k[1], action="alternatives", names=names))
        with open(self.path, "w", encoding="utf-8") as f:
            f.write("# The interactive matcher's decisions; apply_matches.py applies them. Only the user's choices.\n")
            for d in rows:
                table(f, "decision", {a: Hex(v) if a == "addr" else v for a, v in d.items()})
        self.exit(message=f"saved {len(rows)} decisions to {self.path}")
