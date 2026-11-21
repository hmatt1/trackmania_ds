# Workbench recommendation: dsd import and vtable discovery

Written 2026-11-20 as the brief for a development conversation. It says what to add to the melonDS
workbench so it helps the TrackMania DS decomp, in what order, and what was measured to justify it.
It was written before anything was built; "Outcome" says what was built the same day. The rest is
the brief as written.

## Outcome

Built on 2026-11-20 in the melonDS fork (`hmatt1/melonDS-with-decomp-tools`, branch
`decomp-workbench`, commits `d65207f8` and `72399ca5`; details in its `tools/workbench/README.md`
and `GAPS.md` items 18 to 27). The order changed after review: 1 and 6, then 3, 2, 5; 4 was not
needed.

| Item | Outcome |
|---|---|
| 1. Import `dsd-config` | `python -m dswb.dsd_import <dsd-config> -o dsd.json --apply`: 7,393 functions, 183 labels and 41,065 references in about a second; a second import writes nothing. The importer had to change too: it reloaded every cache per row (minutes for this game) and rewrote unchanged rows |
| 6. Overlay on imported references | Done with item 1: `from_overlay` and `to_overlay` |
| 3. Interrupts recorded as calls | Fixed. The cause was the veneer rule, since workbench commit `e9599af7` (2026-10-13). Sessions saved between then and the fix keep the wrong edges |
| 2. Vtable report | `python -m dswb.vtables`. On the 19 sessions, main: 390 candidates, 315 indirect call sites, 267 with a target in a table; decoding the slot load before the call ties 257, reader addresses 203. 39 tables stored by 71 code addresses |
| 5. Overlay on call edges | Session schema 2: each edge names the overlay of both ends, and session evidence goes to the overlay's own function |
| 4. Slot address in the recorder | Not built: decoding already ties 257 of the 267 sites |

Also built, from what testing showed:

- **Names:** `dsd-config` owns names, sizes and modes (decided). A dsd placeholder
  (`func_02001234`) keeps the store's name, so a name given in the workbench survives; the import
  lists such names to copy into `symbols.txt` by hand. Unnamed functions in overlays show as
  `func_ov003_020ffe00`, as dsd names them.
- **Re-import:** in the ranges dsd covers, the import deletes what dsd no longer lists:
  automatic functions, and the functions, labels and references an earlier dsd import made. A
  person's or agent's function is kept and reported.
- **Calls told from jumps:** Thumb code uses `bl` as a long jump. Each call edge now records
  whether the call came back (only a return instruction counts), and `python -m dswb.dsd_check`
  lists where recordings disagree with dsd's function list.
- **Window:** the Cross-references and Call graph panels and `ui.capture` work when an address
  and a panel are shown together.

**Found:** `dsd_check` on a race recording: `func_0203bfaa` jumps with `bl` into
`luaV_execute+0x4a`. The code agrees with the README's open item: `luaV_execute` is one function
from `0x0203b7d8` to `0x0203c3e0` (size `0xc08`), and `func_0203bc58`, `func_0203bfaa` and
`func_0203c33e` are its later parts. With that change in a copy of `symbols.txt`, a re-import
removed the three and the check found nothing. `symbols.txt` itself is not changed.

**Names back to dsd (2026-11-21):** `python -m dswb.dsd_sync <dsd-config>` writes names given in
the workbench into `symbols.txt` over dsd's default names, records them in `workbench_names.tsv`,
checks the build and imports again; `windows/workbench_names.py --write` puts them back after a
from-scratch dsd-config (README, "The workbench"). It runs when asked, not on every rename.

**Open:** getting indirect call targets into Ghidra was not designed.

## Summary

1. The workbench's knowledge store knows almost none of what this project already knows. Importing
   `dsd-config` into it is the first job, and it needs no C++.
2. Finding the game's C++ classes through their vtables works with data the workbench already records.
   A script over saved sessions tied 200 of 318 indirect call sites to an exact table and slot.
3. Four small C++ changes in the recorder and importer remove the limits the script runs into.
4. Class tables, a Classes panel and header import should wait until the scripts have settled the data
   model.

## The two repositories

| | Path | Holds |
|---|---|---|
| Decomp project | `C:\Users\Matt\Projects\fsend\trackmania_ds` (this repository) | `dsd-config/` (names, units, references), `extract/` (unpacked ROM), the build |
| Workbench | `C:\Users\Matt\Projects\melonDS` (commits start with "Workbench:") | The melonDS fork. Recorder in `src/workbench/`. Window, knowledge store and API in `src/frontend/qt_sdl/workbench/`. Python client, tests and docs in `tools/workbench/` |
| Workbench data for this game | `C:\Users\Matt\Projects\melonDS\build\workbench\CTRE_94fc15cb8376\` | `knowledge.db` and `sessions/` (19 saved recording sessions). `build-dbg\workbench\` has a second, separate store |

Both use the same ROM: SHA-1 `cb3d7bc711edd63b3a079375bbab719d8f6f1ade`.

Read first in the workbench: `DS Decomp Workbench Vision and Requirements.md`, `tools/workbench/README.md`
and `tools/workbench/GAPS.md`. The items below are written in the style of `GAPS.md`.

## Background: vtables in this game

The game's own code is C++. A class with virtual functions has one vtable in the data section, and every
object of the class holds a pointer to it. A virtual call loads the object's vtable pointer, loads a
function pointer from a slot of the table, and calls it through a register.

What the ROM shows:

- **Layout.** Two zero words, then the function pointers. The two words are the offset field and the
  type-info slot, which is empty because RTTI is off. The pointer stored in objects is the address of the
  first function pointer. Checked at `0x020db6a8`: `0, 0, func_0200656c, func_02006540, func_02042790`.
- **Other pointer tables have no such header.** The file system's command table at `0x020d8ff4` follows
  ordinary data.
- **Exceptions are off in main.** The `.exceptix` section is empty.
- **Static initialisers** (`__sinit_…`) sit together in the `.init` section, with a `.ctor` list of
  pointers to them: 37 in main, 8 in overlay 2, 14 in overlay 3.
- **Overlays 2 and 3 load at the same address**, `0x020ffe00`. Overlays 0 and 1 are 32 bytes each at
  `0x020ffde0`. An address in that range does not say which overlay it belongs to.

## What was measured

### Static: candidate tables from `dsd-config`

A candidate is a run of consecutive words in `.data` or `.rodata` that `relocs.txt` marks as `kind:load`
pointers to function starts in `symbols.txt`.

| Module | Runs of any length | With the two-zero header | Header and 2+ slots | Header and 3+ slots |
|---|---|---|---|---|
| main | 488 | 392 | 388 | 140 |
| overlay 2 | 112 | 86 | 27 | 15 |
| overlay 3 | 335 | 84 | 82 | 76 |

An earlier count of 345 tables asked for 3 or more slots and did not test the header. It missed the small
classes. The header with 2 or more slots is the better rule: about 500 tables.

### Runtime: the 19 saved sessions, main module only

| Measure | Result |
|---|---|
| ARM9 call edges after merging the sessions | 6,507 |
| Call sites in main whose instruction is `blx` or `bx` to a register | 318 |
| Of those, sites whose target sits in a candidate table slot | 262 (82%) |
| Of those, sites tied to one table and slot (see the rule below) | 200 (63%), which confirms 55 tables |
| Indirect call sites that reach more than one target | 22; one site reaches 37 |
| Candidate tables with at least one slot read during play | 107 of 488 (56 with the header) |
| Tables whose address was written into memory (write history, 21.5 million entries) | 39, by 71 code addresses; all 39 have the header |
| Call sites inside the range overlays 2 and 3 share | 595, which cannot be attributed |

- **The tying rule.** The workbench keeps the last two code addresses that read each memory word. A call
  site is tied to a slot when the slot's word holds the site's target and one of the slot's two reader
  addresses lies up to 24 bytes before the call.
- **Why 63% and not 82%.** Two readers per word is not enough for a slot that many sites use.
- **Constructors show up in write history.** Example: `func_02070e28` stores `0x020dfef8` (at
  `0x02070e7c`) and `0x020dff28` (at `0x02070e88`). That class has two vtables: two parent classes, or a
  member object built in place.
- **Write history has limits.** It must be switched on, and its default filter drops stack writes, so
  objects built on the stack are missed.

### State of the knowledge store

| | Knowledge store today | `dsd-config` |
|---|---|---|
| Functions | 2,100 | 7,393 |
| Functions with a real name | 2 | about 1,750 |
| Data labels | 0 | 2,258 data and bss symbols in main alone |
| References | 0 | 40,481 |
| Types | 0 | none (dsd has no types) |

## What the workbench already has

Checked in the code on 2026-11-20:

- **Calls are found by behaviour.** A jump that leaves `LR` equal to the return address is a call,
  whatever the instruction (`Recorder::OnPostExec`, `src/workbench/Recorder.cpp:610-702`). Indirect calls
  are recorded with their real target.
- **Edges are keyed by (call site, callee)** (`src/workbench/Workbench.h:148`), so one site with several
  targets gives several edges. An edge holds cpu, kind, thumb, one unused pad byte, call site, callee,
  caller function, count, first and last frame (28 bytes). It has no indirect flag and no overlay.
- **A ring of the last 16 loads per CPU** (`Loads`, `Workbench.h:700-702`): address, value and size of
  each load, without literal-pool loads. It is filled in `Recorder::OnRead` (`Recorder.cpp:887-893`) and
  used for copy tracking in `OnWrite` (`:934-945`).
- **Last two reader addresses per 32-bit word** (`RecordPage::Readers`, `Recorder.cpp:908-914`), saved in
  the session file's `Readers` section. Bit 0 of a reader address marks ARM7.
- **A static-analysis importer** that reads one JSON file: `ImportAnalysisJson`,
  `src/frontend/qt_sdl/workbench/Dialogs.cpp:650-695`, also the API method `kb.import.static_analysis`.
  The format is in `tools/workbench/README.md` under "Static analysis import".
- **A Python session reader**: `tools/workbench/python/dswb/session.py`.
- **Overlay ownership per word** in the recorder (`MarkOverlayLoaded`, `Recorder.cpp:383-429`).

From a survey of the code that was only partly re-checked: the knowledge store has `function`,
`data_object`, `type`, `label`, `annotation` and `xref` tables and no vtable or class tables; nothing
reads dsd files or C headers; nothing exports names; the type parser (`ParseTypeDefinition`,
`KnowledgeStore.cpp:1709`) has no function-pointer fields; the MCP servers are not started.

## Recommended work, in order

### 1. Import `dsd-config` into the knowledge store (Python only)

A script reads a `dsd-config` folder and writes the importer's JSON. The existing importer does the rest.

- **Functions:** from each `symbols.txt` line of the form
  `name kind:function(arm,size=0x2c) addr:0x02026dd0`. Give `addr`, `size`, `mode`, `name`, `cpu` and
  `overlay`.
- **Labels:** from `kind:data(...)`, `kind:bss` and `kind:label(...)` lines.
- **References:** from `relocs.txt` lines of the form
  `from:0x02000814 kind:arm_call to:0x02000ab0 module:main`. The file a line is in gives the module of
  `from`. The `module:` field gives the module of `to`: `main`, `itcm`, `dtcm`, `overlay(N)`, or
  `overlays(N,M)` when dsd could not decide (2 lines in main).
- **Kinds:** the four call kinds become `call`, `arm_branch` becomes `jump`, `load` becomes `data_ref`.
  Skip `link_time_const`.
- **Modules:** `dsd-config/arm9` is the static module. `arm9/itcm` and `arm9/dtcm` are autoloads.
  `arm9/overlays/ovNNN` is overlay N. Main, ITCM and DTCM take `overlay: -1`.

Things to know:

- The importer overwrites the name, size and mode of a function that already exists
  (`KnowledgeStore::UpsertFunction`, `KnowledgeStore.cpp:1097`). The change is logged and can be undone.
  A name given by hand in the workbench is lost on the next import.
- Imported references carry no overlay (item 6). Until that is fixed, leave out references that start or
  end in an overlay.
- The script is not specific to this game. `tools/workbench/` in the workbench repository is the natural
  place for it.

*Done when:* after an import, every function in `symbols.txt` is in the store with the same name, mode
and size (7,393 in all; spot check `_ZNSs6resizeEmc` at `0x02026f64`, ARM, size `0x68`); a second import
changes nothing; a test covers a small fixture with an overlay.

### 2. Vtable report from saved sessions (Python only)

Turn the measurement above into a tool.

- **Static part:** the candidate rule above, for main and both overlays. Record start address, slot
  count, header present or not, and the function in each slot. Also list the functions whose literal
  pool holds a table's address: those are constructor and destructor candidates.
- **Runtime part:** per slot, the read count and reader addresses; per indirect call site, the tables
  and slots it is tied to and the targets seen; per table, the code addresses that stored it (from write
  history).
- **Shared slots:** a function that sits in many tables is a base-class method or the pure-virtual
  placeholder, and points at a common parent. Tables with the same leading slots are related classes.
- **Output:** a JSON report, and optionally labels (`vt_<address>`) and annotations in the knowledge
  store through the API.

The appendix gives the session-file details.

*Done when:* on the 19 sessions the tool gives the main-module numbers in "What was measured" (388
candidates, 318 indirect sites, 200 tied sites, 55 confirmed tables, 39 stored tables); the report lists
every table with its slots, call sites and storing functions; overlay tables appear in the static part.

### 3. Fix: interrupts and BIOS calls are recorded as ordinary calls (C++, about one line)

In the eight sessions saved since 2026-10-14, 247 call sites in main sit on instructions that are not
branches (`cmp`, `ldrb`, `str`, `swi`). All of them "call" `0xFFFF06D8` or `0xFFFF0108`, inside the ARM9
BIOS. The sessions before that date have none.

- **Likely cause:** the veneer rule at `Recorder.cpp:674-687`. The exception vector's first instruction
  is a branch, so the rule forwards the edge to the branch target and adds it with `CallKind::Call`,
  which drops the exception kind.
- **Likely fix:** pass the frame's own kind instead of `CallKind::Call`. Not tested.

*Done when:* a recorded session has no call-kind edge from a non-branch instruction into the BIOS, and
the test ROM covers an interrupt and a `swi`.

### 4. Record the slot address of an indirect call (small C++)

At the point where `OnPostExec` records a call (`Recorder.cpp:654-670`), when the instruction is not an
immediate `bl` or `blx`:

- **Slot:** search `Loads[cpu]` backwards for a 4-byte load whose value equals the call target (compare
  without bit 0). Its address is the slot.
- **Table and object:** search further back for a load whose value is at or just below the slot address
  and 4-byte aligned to it. That value is the table start, and that load's address is where the object
  keeps its vtable pointer.
- **No match:** the target came from a literal pool or from arithmetic. Record the call as indirect
  with no slot. It is a callback or a function pointer, not a virtual call.

Design points:

- The edge needs a new field for the slot address, so the schema
  (`src/workbench/schema/workbench.schema.json`), the generated code (`tools/workbench/wbgen.py`) and
  the session version change. The indirect flag fits in the edge's unused pad byte.
- The same site and callee can be reached through different tables, when subclasses inherit a method.
  Keeping the table means keying edges by (site, callee, slot) or keeping a side map from site to slots.
- The ring fills only while recording is on.
- The veneer rule rewrites the callee after the call is recorded. The slot must survive that.

*Done when:* the test ROM has a virtual call whose edge carries the right slot address; on TrackMania
the share of indirect sites tied to a slot rises from 63% towards the 82% whose target is in a table.

### 5. Record the overlay on call edges (small to medium C++)

Edges hold raw addresses, so evidence from overlays 2 and 3 lands on the same keys. The recorder already
knows which overlay owns each word. Add the owning overlay of the call site and of the callee to the
edge and to its key, and carry it through `calls.get`, the cross-reference query, the session file and
the session import.

*Done when:* a test with two overlays at one address keeps their edges apart; TrackMania's 595 call
sites in the shared range each name an overlay; the vtable report covers overlay tables at runtime.

### 6. Accept an overlay on imported references (C++, a few lines)

`KnowledgeStore::AddXref` (`KnowledgeStore.cpp:1555`) resolves both ends with no overlay, and
`ModuleFor` (`:462-484`) then returns the first overlay that contains the address. Every reference into
the shared range lands on overlay 2. Let the importer take an overlay for each end, with -1 as the
default.

*Done when:* a reference from overlay 3 code imports onto module `ov9_0003`, covered by a test; item 1
then imports overlay references too.

## Deferred

| Idea | Why it waits |
|---|---|
| Tracking which address each register was loaded from | Not needed. The load ring answers the question at the moment of the call |
| A hook that watches for stores of table addresses | Write history already finds them. Worth doing later for objects built on the stack |
| `class`, `vtable` and `vtable_slot` tables, a Classes panel, name propagation in the window | Do the class logic in the report script first. Move it into the workbench when the data model has stopped changing |
| Function-pointer fields in the type parser | Only needed to show a vtable as a struct in the memory view |
| Importing C headers (what `ParseAtcHeaders` does for Ghidra) | The workbench needs this project's own headers, and there are none yet |

## Open decisions

- **Who owns names.** Recommended: `dsd-config` owns names, sizes, modes and units, because the build
  reads them and git shows their changes. The knowledge store owns annotations, types, classes and
  evidence. Item 1 works this way, since an import overwrites names. Matt has not confirmed this. The
  workbench's vision document says the knowledge store is the source of truth.
- **Where the two scripts live.** Recommended: the workbench repository.
- **The edge key in item 4.** (site, callee, slot), or a side map.
- **Getting indirect call targets into Ghidra.** `SyncDsd` brings in only what dsd knows. A small Ghidra
  script that adds references from an exported file would cover it. Not designed.

## Not verified

- The effort sizes are estimates from reading the code.
- The cause and the fix in item 3 come from reading the code and the session data. No build was made.
- Whether the Disassembly panel already shows the observed targets on an indirect call row.
- How many 2-slot candidates with a header are not vtables. All 39 tables seen stored into objects have
  the header, which is the only check made.
- All runtime numbers are for the main module. Nothing was measured at runtime for the overlays.
- The API method names and the knowledge-store schema come from the code survey.

## Appendix: reading the session files

The prototype used `dswb.session.load(path)` on each `*.dswbs` file in the sessions folder and merged
the results.

| Data | Where | Layout |
|---|---|---|
| Call edges | `session.call_edges()` | `cpu`, `kind` (0 call, 1 exception, 2 interrupt, 3 tail call), `thumb`, `call_site`, `callee`, `count`. Use ARM9 edges of kind 0 |
| Read counts | Section `ByteRecords` | Per page: an 8-byte header (`region` u16, pad u16, `page` u32), then 4,096 records of 32 bytes. `read_count` is the u32 at offset 4 of a record |
| Reader addresses | Section `Readers` | Per page: the same header, then 1,024 pairs of u32, one pair per 32-bit word. Skip values with bit 0 set (ARM7) and zeros |
| Write history | `session.write_history()`, or `dswb.session.load_history(path)` when a `.dswbh` file sits next to the session | `pc`, `addr`, `new_value`, `size`, `cpu`. A 4-byte ARM9 write whose `new_value` is a table start is a vtable store |

- **Addresses to records:** main RAM is region 1, and the offset is the address minus `0x02000000`. The
  page is the offset shifted right by 12.
- **Indirect call instructions:** ARM `blx reg` is `(instr & 0x0FFFFFF0) == 0x012FFF30`, ARM `bx reg` is
  `0x012FFF10` under the same mask. Thumb `blx reg` is `(instr & 0xFF80) == 0x4780`, Thumb `bx reg` is
  `0x4700` under the same mask. The instruction is read from `extract/arm9/arm9.bin` at the call site,
  with the mode taken from the function in `symbols.txt` that contains it.
- **Overlay images** are `extract/arm9_overlays/ov002.bin` and `ov003.bin`, unpacked, loaded at
  `0x020ffe00`.
