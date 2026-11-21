# rom_cw.py: which CodeWarrior release's libraries a DS ROM was linked with

`tools/fleet/rom_cw.py` searches a folder for Nintendo DS ROMs and prints, for each, the CodeWarrior
releases whose libraries fit the code in the ROM, grouped into candidates that the ROM could tell apart.

It answers one question only: CodeWarrior. For the SDK version use `rom_sdk.py`; for NitroSystem and the
other middleware `rom_mw.py`; for all of them in one table per ROM `identify_versions.py` (both in
`rom_mw.md`).

## What it needs

Unlike `rom_sdk.py`, this script does not stand alone:

- This project: `tools/bootstrap/ds_lib.py`, `tools/filetypes`, `tools/fleet/select_mw.py` and `fleet.py`.
- The folder of CodeWarrior releases to compare with, `cw_slim`. By default the one beside
  `nds_bootstrapper`; another with `--cw`.
- `numpy` is used if it is installed. Without it the start test (below) is slower; nothing else changes.

It does not need a game folder, `dsd`, or any setup per ROM.

## Usage

Run from `nds_bootstrapper`:

```
python tools\fleet\rom_cw.py <folder>
python tools\fleet\rom_cw.py <folder> --detail
python tools\fleet\rom_cw.py <folder> --tsv > cw.tsv
```

| Argument | Meaning |
|---|---|
| `<folder>` | The folder to search, with every folder below it, for `.nds`, `.srl`, `.dsi` and `.ids`. A single ROM file also works. |
| `--cw DIR` | The folder of CodeWarrior releases (default `..\cw_slim`) |
| `--detail` | Two more lines per library: the release and build chosen, its hits, and the hits of every release |
| `--tsv` | Tab-separated, one row per ROM, without the summary line |
| `--starts auto` | The start test (see "How it works"): `auto` (default) only where no release fits without it, `on` always, `off` never |
| `--cache DIR` | Where parsed library archives are kept (default `..\fleet\_shared\mw_cache`, shared with the fleet) |

A ROM takes about 3 seconds.

## Output

Two lines per ROM, and one more for each tie:

```
CTRP TRACKMANIA   DS-1_2_sp3
       C Ai, C++ Ai, extras Ai, runtime Ai, FP FP_fastI_v5t; 171 strong hits; ..\roms_41\TrackMania DS (E).nds
YEXP EXIT DS      2 candidates: DS-2_0_sp1 .. DS-2_0_sp1_patch2-20061122  |  DS-2_0_sp1_patch5-20070420 .. DS-2_0_sp1_patch7-20070807
       C Ai, C++ -, extras Ai, runtime Ai, FP FP_fastI_v5t; 127 strong hits; ..\roms_41\Exit DS (E).nds
       tie DS-2_0_sp1 .. DS-2_0_sp1_patch2-20061122 / DS-2_0_sp1_patch5-20070420 .. DS-2_0_sp1_patch7-20070807: 1 functions differ (Runtime 1: longjmp); the ROM has none of them
```

### The first line: the verdict

| Verdict | Meaning |
|---|---|
| One release name | Only that release fits |
| `A .. B` with the note "n releases with the same code in the builds linked" | Several releases fit, and they are one candidate: nothing in the ROM's code could tell them apart |
| `n candidates: X  \|  Y` | The fitting releases fall into n groups that do differ in code. Each group is written as one release or as `A .. B` |
| `none fits` | The libraries point to different releases (see Limits) |
| `none` | No library was decided on strong hits: too little library code was found |

A **candidate** is a group of releases in which the builds this ROM links hold the same function code
(functions of 16 bytes or more). The grouping is made per ROM, from the builds that ROM links: a Thumb game
is grouped by the Thumb builds, a game with a Thumb C library and an ARM runtime by that pair.

### The second line: the builds

| Shown | Meaning |
|---|---|
| `Ai` | ARM code that can call Thumb code (interworking) |
| `A` | ARM code |
| `T` | Thumb code |
| `FP_fastI_v5t` and the like | The floating-point library's build |
| `~` after a build | Chosen on weak hits only (functions of 16 to 31 bytes) |
| `-` | The library was not found |

### The tie lines

One line for each pair of neighbouring candidates. It says how many functions differ between the two,
names up to six per library, and says what the ROM has of them:

| Ending | Meaning |
|---|---|
| `the ROM has none of them` | The game links none of the functions that differ, in either form. The tie cannot be broken from this ROM's code |
| `the ROM has NAME (n bytes) in the first's form` | The game holds one of them, in the form of the candidate named first (or second). It did not decide because it is under 32 bytes, or because the other candidate has an equal hit. It is a hint, not a verdict |

### `--tsv` columns

`game_code`, `title`, `candidates` (their number), `candidate_groups` (groups separated by `|`),
`releases_that_fit`, `fitting` (their number), `chosen_release` (the release most libraries were chosen
from), `msl_c`, `msl_cpp`, `msl_extras`, `runtime`, `fp`, `strong_hits`, `ties` (the tie lines, separated
by `||`), `path`, `note`.

## How to read a tie

Most ROMs get two candidates. That is the true answer, not a weakness of the script. The boundaries
between neighbouring releases often rest on very few functions:

| Boundary | What differs in the common builds |
|---|---|
| `DS-2_0_sp1_patch2` / `DS-2_0_sp1_patch5` | `longjmp` in the runtime, three functions of the C++ library |
| `DS-2_0-sp2` / `DS-2_0-sp2-patch3` | `__kernel_standard` and `atan` in the C library |
| `DS-2_0_patch4` / `DS-2_0_sp1` | 12 functions of the floating-point library |
| The 1.2, 2.0 and DSi families | hundreds of functions |

A game that does not link `longjmp` cannot say on which side of the first boundary it lies. For matching
the library code that is harmless: the candidates give the matcher the same functions.

The verdict is about the **libraries**. It is not the compiler build that compiled the game's own code:
a ROM does not record that, and a developer can use a newer compiler with older libraries.

## How it works

Nothing in a ROM names the CodeWarrior release, so it is read from the code.

1. Every function of every library archive of every release is read (five libraries: MSL C, MSL C++,
   MSL Extras, the runtime, the floating-point library; every build of each). In the 18 releases of
   `cw_slim` that is 8,857 different functions of 16 bytes or more.
2. For each function an "anchor" is chosen: 8 bytes of it that hold no call, branch or address, so they
   are the same wherever the function is linked. 69 functions have no such piece and are not looked for.
3. The ROM's ARM9 program and its overlays are unpacked and searched for the anchors. Where one is found,
   the whole function is compared there, with call targets and addresses masked.
4. The functions found are handed to the fleet's own rules (`select_mw.py`, variant D): per library, the
   build and the release with the most strong hits (functions of 32 bytes or more).
5. A release **fits** when, for every library decided on strong hits, it has the most strong hits of all
   releases, or its folder holds no archive of that library (the patch folders). This is the rule of
   `cw_ties.py`. (Since 2026-11-18 the folder is looked at: before, a release holding the archive without
   any hit was excused too. The output is the same on `roms_41` and `roms_22`, and the tally over the 211
   ROMs is the same; the other ROMs were not compared verdict by verdict.)
6. The fitting releases are grouped into candidates, and each pair of neighbours is explained.

Steps 4 and 5 are the fleet's. Step 3 is what differs: the fleet asks `dsd` where each function of the ROM
starts and ends, which needs a game folder per ROM; this script looks at every aligned place instead.

### The start test

Looking at every place has one weakness: the bytes of a short library function can lie in the middle of a
longer function. The start test keeps a function only where the ROM calls its first byte (`bl`, `blx`) or
holds its address as a word.

It is not applied to every ROM, because it also throws away real evidence: a function reached in another
way is dropped (about 7% of the strong hits in the 102 ROMs measured). With `--starts auto` it is applied
only to a ROM where no release fits without it, and the result is kept only if a release then fits. The
verdict line says so: "with the start test, without it no release fits".

## How well it agrees with the fleet

Measured on 2026-11-17 on the 101 ROMs the fleet has results for (`cw_ties.tsv` of run
`fleet-20261115-E4` and of the 4.1 run). The fleet uses `dsd`'s function bounds.

| `--starts` | The same releases fit | Different |
|---|---|---|
| `auto` (default) | 101 | 0 |
| `off` | 99 | 2 |
| `on` | 98 | 3 |

- `off`: New Super Mario Bros. (E) and its patched (U) copy get `none fits`. The floating-point library of
  the 2.0 releases holds two short functions (`_ll_mod`, `_ull_div`) whose bytes are a piece of longer
  functions of the 1.2 library, which is the one these ROMs link.
- `on`: those two are right, and three others move away from the fleet's answer (Touch Detective 2 and a
  Half, Bangai-O Spirits, Blue Dragon Plus) because real hits are dropped.
- `auto` was chosen after seeing these results, on these ROMs. That it agrees on all 101 is therefore not
  an independent test of the rule.

Also tried and not adopted: leaving the floating-point library out of the rule (72 the same, 29 with more
releases than the fleet's); dropping hits that lie inside a longer hit (no change); accepting a place that
follows another hit or is a branch target as a start (New Super Mario Bros. wrong again).

## Library data: tried, not adopted

Tried on 2026-11-17 as a way to break ties; the script does not use it.

- **Data content does not separate the close releases.** Compared by content (relocated words masked),
  no data object of the common builds differs between `DS-2_0_patch4`, `sp1`, `sp1_patch2`, `sp1_patch5`
  or between `sp2` and `sp2-patch3`. Data changes only where a function of the same object changes, and
  the wide boundaries (1.2 / 2.0 / DSi) are decided by code already.
- **Data is found in ROMs.** In three ROMs, 10 to 59 library data objects of 16 bytes or more lay at
  exactly one place. That is of use for naming data in the matcher, not for the release.
- **Data layout looked promising and failed the test.** The compiler of `sp2-patch3` puts large arrays in
  sections of their own, so the order of data within an object differs from `sp2` (`locale.o`,
  `wctype.o`, `math.o`). A "piece" was two neighbouring data symbols in the object's section order,
  looked for in the ROM. Over 211 ROMs exactly one piece ever decided anything: `char_coll_tableC`
  followed by the string `@378` of `locale.o`, the `sp2` order, in 30 ROMs tied between `sp2` and
  `sp2-patch3`. The same piece lies in both copies of Grand Theft Auto: Chinatown Wars, whose code fits
  only `sp2-patch3` and later, and no ROM shows the order predicted for `sp2-patch3`. So either the linker
  does not keep the object's section order, or that game was built with a release between the two that
  `cw_slim` does not hold. Either way the piece does not prove `sp2`.
- **Pieces that are mostly addresses match anywhere.** A first version counted pieces such as a vtable
  beside a string (16 bytes to compare, all zero): up to 41,000 places in one ROM, and 59 ROMs "decided"
  against their code. Each of the two symbols must have bytes of its own to compare.

Not tried: the exception index table (`.exceptix`: address, size and record of each function). It is in
some ROMs (Viva Pinata) and not in others (Exit DS, TrackMania), and would give function starts and sizes.

## What the grouping gives

On the 211 ROMs under `fsend` on 2026-11-17 (the fleet's, the 4.1 ROMs, 100 more in `Nintendo_DS_ROMs`,
and the SDK's own demo programs):

| Candidates | ROMs |
|---|---|
| 1 | 72 |
| 2 | 119 |
| 3 to 7 | 14 |
| none fits | 6 |

Without the grouping, 44 ROMs had a single release fitting and 161 had 2 to 11. Of the 186 tie lines,
182 end with "the ROM has none of them" and 4 name a function under 32 bytes.

The six `none fits`: Final Fantasy III (E and USA; the fleet says the same of it), Final Fantasy IV,
Avalon Code, Nostalgia, and Dragon Quest Heroes Rocket Slime (10 strong hits). The first five link much
library code (146 to 172 strong hits), so "a release that is not in `cw_slim`" is the likely reading. Not
looked at further.

## Limits

- **Only the releases in `cw_slim` can be named.** A ROM linked with a release that is not there gets the
  nearest ones, or `none fits`.
- **`none fits` needs `--detail`.** It shows which libraries point where; the libraries with many hits are
  the ones to trust.
- **Few hits, weak verdict.** A game that links little library code gives a wide answer: Touch Detective
  2 and a Half has 5 strong hits and 7 candidates.
- **Bytes, not names.** A function is found by its bytes. Two different functions with the same bytes
  cannot be told apart; a function held under several names in one archive is left out for that reason.
- **"The same code" means functions of 16 bytes or more.** Two releases in one candidate can still differ
  in shorter functions and in data. Some cannot differ at all: of the common build of the C library, the
  17 releases hold 14 different files.
- **The tie line looks for the two candidates' forms only.** A game that holds a function in a third form
  is reported as having none.
- **Only code is compared**, and only the ARM9 program and its overlays.
- **File types and unreadable ROMs** as in `rom_sdk.py`: no archives, and a ROM without the SDK marker is
  listed with `?` and the reason.

## Tested

On 2026-11-17: all 211 ROMs under `fsend` with `--tsv` (the tables above); the 101 of them the fleet has
results for with `--starts auto`, `on` and `off`; `roms_41` in the plain form with `--starts off`; New
Super Mario Bros. in the plain form; `--detail` and `--starts on` on Exit DS (E).
