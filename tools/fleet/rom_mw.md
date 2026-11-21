# rom_mw.py and identify_versions.py: NitroSystem, the middleware, and one table per ROM

Two scripts that read versions from a bare ROM. Neither needs a game folder, `dsd`, or any setup per ROM.

- `tools/fleet/rom_mw.py` prints, for each ROM, which release of NitroSystem and of every other
  middleware product it was linked with.
- `tools/fleet/identify_versions.py` prints everything in one table per ROM: the SDK version
  (`rom_sdk.py`), the CodeWarrior libraries (`rom_cw.py`), NitroSystem and the middleware.

Both use the method of `rom_cw.py` with another product in CodeWarrior's place. Read `rom_cw.md` first:
what a candidate, a tie and `none fits` mean is the same here.

The matching logic of all the scripts, written so it can be built again, is in `MATCHING.md`.

## What they need

- This project (`tools/bootstrap/ds_lib.py`, `tools/filetypes`, and `fleet.py`, `select_mw.py`,
  `rom_cw.py`, `rom_sdk.py` in `tools/fleet`).
- The `*_slim` folders of releases, by default beside `nds_bootstrapper`; elsewhere with `--coll`.
- `numpy` if installed, as for `rom_cw.py`.

## Usage

Run from `nds_bootstrapper`:

```
python tools\fleet\identify_versions.py <folder>
python tools\fleet\identify_versions.py <folder> --detail
python tools\fleet\identify_versions.py <folder> --tsv > versions.tsv
python tools\fleet\rom_mw.py <folder>
python tools\fleet\rom_mw.py <folder> --only NitroSystem,NitroDWC --detail
python tools\fleet\rom_mw.py <folder> --tsv > mw.tsv
```

| Argument | Script | Meaning |
|---|---|---|
| `<folder>` | both | Searched with every folder below it for `.nds`, `.srl`, `.dsi`, `.ids`. A single ROM file also works |
| `--coll DIR` | both | The folder holding the `*_slim` folders (default `..`) |
| `--detail` | both | `identify_versions.py`: the libraries and tie lines of each product. `rom_mw.py`: per library, the hits of every release, and the products that were not reported with the reason |
| `--tsv` | both | Tab-separated. `identify_versions.py`: one row per ROM. `rom_mw.py`: one row per ROM and product, including the products not reported |
| `--only A,B` | `rom_mw.py` | Only these products. The test for shared code (below) then sees only these |
| `--min-hits N` | both | The least number of strong hits for a product without a tag (default 3) |
| `--starts`, `--cache` | both | As in `rom_cw.py` |

The first run reads about 1,700 archives and takes several minutes; they are then kept in the cache
folder. After that: about 10 seconds to start, and 7 seconds a ROM.

## Output

`identify_versions.py`:

```
YR9P CASTLEVANIA3 ..\roms_41\Castlevania - Order of Ecclesia (E).nds
   SDK           4.1.30003
   CodeWarrior   2 candidates: DS-2_0_sp1 .. DS-2_0_sp1_patch2-20061122  |  DS-2_0_sp1_patch5-20070420 .. DS-2_0_sp1_patch7-20070807
   NitroSystem   NNS_Library-20071126
   NitroDWC      none fits (nearest: NitroDWC-2_2-plus8-20080630)   (...)   [tag [SDK+NINTENDO:DWC2.2.30000.070824.2002_DWC_2_2] (no release held carries it)]
   libVX         libVX-1_6_0_5-20080314   [tag [SDK+Actimagine:VX] (carried by libVX-1_4_0_0-20060215, libVX-1_5_0_0-20060905, libVX-1_6_0_5-20080314; the code agrees)]
   NitroWiFi     NitroWiFi-2_1-patch-plus3-20070920   [tag [SDK+NINTENDO:WiFi2.1.30003.0709200229] (carried by NitroWiFi-2_1-patch-plus3-20070920; the code agrees)]
   other tags    [SDK+NINTENDO:BACKUP] [SDK+UBIQUITOUS:CPS] [SDK+UBIQUITOUS:SSL]
```

`rom_mw.py` prints the same products without the SDK and CodeWarrior lines, each with a line of its
libraries (`fnd arm 30, g2d arm 31, g3d arm 73, gfd arm~ 0+2, snd arm 136; 270 strong hits, 21% of the
builds chosen`), its tag, and its tie lines.

| Shown | Meaning |
|---|---|
| A release name, `A .. B`, `n candidates: X \| Y`, `none` | As in `rom_cw.md` |
| `none fits (nearest: R)` | The libraries point to different releases. `R` is the release most libraries were chosen from. With a tag of a version that is not held, this is the expected answer: the nearest release held |
| `(holds k of the n libraries found)` | The release fits, but its folder holds only `k` of the libraries the ROM links (a patch folder). It says nothing of the others |
| `fnd arm 30` | Library, build (`arm`, `thumb`, `TWL.HYB`, ...), strong hits. `~`: chosen on weak hits only, shown as `0+2` |
| `21% of the builds chosen` | The share: strong hits as a part of all functions of 32 bytes or more in the builds chosen |
| `tag ... (carried by R; the code agrees)` | The ROM names the library in a tag, release `R` carries the same tag, and `R` is among the releases that fit |
| `tag ... (no release held carries it)` | The ROM's version of the library is not in the `*_slim` folders |
| `WEAK` | Reported without a tag on a share under 30%. Read it as "code like this library's is in the ROM" |
| `other tags` | Tags that belong to no product held |

## The products

Every `*_slim` folder beside the project except `cw_slim`. NitroSystem uses the fleet's kit (variant E).
The others use one kit made from the files: the library is the archive's file name up to its first dot,
the builds are the files of that library in the folders `ARM9*/Rom`. Release folders that share no library
name are separate products; `nitromiddleware_slim` is one product per library.

| Product | Releases | Libraries |
|---|---|---|
| NitroSystem | 9 | 6 |
| NitroDWC | 7 (full and download-only releases together) | 23 |
| NitroDWC-addon-ppwlobby | 2 | 3 |
| NitroWiFi | 5 | 7 |
| TwlDWC | 8 | 34 |
| TwlWiFi | 3 | 7 |
| NitroCrypto | 2, and `1_0rc2` as a product of its own (its library has another name) | 1 |
| DSProtect | 4 | 2 |
| libVCT, libVX, libASR | 3 each | 1, 1, 2 |
| libMobiclip | 2 | 1 |
| libFSE, libPEDM, libUVS, libWXC, BlendMagic | 1 each | |

30,669 different functions of 16 bytes or more; 756 have no anchor and are not looked for.

## When a product is reported

Finding some functions of a product does not show the product is in the ROM. Two things were measured:

- **Products hold each other's code.** TwlDWC holds most of NitroDWC and bundles the WiFi libraries; a
  2008 game with NitroDWC 2.2 shows about 1,100 strong hits for TwlDWC. libMobiclip and libVX share a
  decoder (6 hits of the one in every ROM that has the other).
- **Large libraries give a few hits anywhere.** Games without any Wi-Fi code show up to 22 strong hits for
  NitroDWC (mostly `libdwcutil`), up to 6 for libASR.

So a product is reported when:

1. the ROM carries a tag of it; or
2. it has 3 strong hits, a share of 5%, and 3 functions that no product reported before it holds. The
   products are taken in this order: tagged ones, then by share, largest first.

`rom_mw.py --detail` and `--tsv` show the products that failed, with the test that failed.

## How well it agrees

All measured on 2026-11-18. Tables: `results/versions-20261118/`.

**NitroSystem against the fleet.** The fleet's variant E chooses NitroSystem with `dsd`'s function bounds
(`mw_selection.csv` of run `fleet-20261115-E4`, 86 ROMs, 516 library rows). From the bare ROM:

| Per library | Rows |
|---|---|
| Decided by both, the same best releases and the same build | 333 |
| Decided by neither | 182 |
| The best releases overlap | 1 (Trauma Center 2, `g3d`: 114 strong hits against the fleet's 111) |
| Decided by one only, or different releases | 0 |

85 of 86 ROMs are the same in every library. The start test was never needed for a middleware product.

**Tags against code.** Where the ROM's tag is carried by a release held and some release fits, the tagged
release is among those that fit in all 114 cases: NitroWiFi 56, NitroDWC 21, libVX 20, libVCT 10,
libMobiclip 5, libASR 2. No case disagrees.

**Presence.** Every one of the 230 tagged products was found by its code. The least strong hits per
product: libVX 1 (one ROM), libMobiclip 12, libASR 29, libVCT 63, NitroDWC 200, NitroWiFi 207.

## What it gives

On the 211 ROMs under `fsend` (10 more files are SDK multiboot programs without a marker):

| Product | Reported in | One candidate | Several | None fits | Tagged | Weak |
|---|---|---|---|---|---|---|
| NitroSystem | 200 | 127 | 35 | 38 | (no tag exists) | |
| NitroWiFi | 70 | 67 | 0 | 3 | 68 | 1 |
| NitroDWC | 69 | 38 | 0 | 31 | 66 | 2 |
| libMobiclip | 38 | 38 | 0 | 0 | 38 | |
| libVX | 20 | 19 | 1 | 0 | 20 | |
| libVCT | 16 | 16 | 0 | 0 | 16 | |
| NitroDWC-addon-ppwlobby | 15 | 13 | 2 | 0 | 0 | 11 |
| DSProtect | 13 | 13 | 0 | 0 | 0 | 13 |
| TwlDWC | 12 | 8 | 1 | 3 | 6 | |
| TwlWiFi | 11 | 11 | 0 | 0 | 11 | |
| NitroCrypto | 7 | 7 | 0 | 0 | 0 | |
| libASR | 5 | 2 | 3 | 0 | 5 | |
| libWXC | 5 | 5 | 0 | 0 | 0 | 4 |

CodeWarrior in the combined table: 72 one candidate, 133 several, 6 none fits, as `rom_cw.py` gives.

What is new against the fleet's tag pairing:

- **NitroSystem from a bare ROM**, for all 200 ROMs that link it.
- **The nearest release for a version that is not held.** 113 of the 230 tagged products carry a version
  no folder holds (NitroDWC 43, libMobiclip 33, NitroWiFi 11, TwlWiFi 11, libVCT 6, TwlDWC 6, libASR 3). The
  fleet leaves them out; the code names the nearest release, or says that none fits (NitroDWC 31 of the
  43, NitroWiFi 2, TwlDWC 1). A "nearest" release is not the ROM's version: functions that changed between
  the two will not match.
- **VX decided.** `[SDK+Actimagine:VX]` is carried by all three releases. The code picks one in 19 of 20
  ROMs (R2).
- **Libraries without a tag:** NitroCrypto in 7 ROMs (the Pokemon games and Band Brothers DX; R1),
  DSProtect in 13, the ppwlobby add-on in Pokemon Platinum, HeartGold and SoulSilver, and NitroDWC in three
  early ROMs without a DWC tag (Metroid Prime Hunters, Tetris DS, Tony Hawk's American Sk8land).

## Full scan, 2026-11-19

All 7,470 ROMs under `fsend` (7,368 in `Nintendo_DS_ROMs`, 102 in `roms_*`); 112 have no SDK marker and
were not read. Tables: `results/versions-20261119/`. Counts are ROM files; regional copies count separately
(3,993 different games by the first three letters of the game code).

Two rules were changed before it, after a sample of 259 ROMs not seen before
(`results/versions-20261118/sample_259.tsv`):

- A verdict starts with "nearest held, the tag names a version not held:" when the ROM's tag names a version
  no release held carries and a release still fits. In the sample 32 of 43 such products got one candidate,
  so one candidate alone does not show the exact version.
- The ppwlobby add-on needs a share of 30% without a tag. In the sample it was reported in 10 unrelated games
  at 5% to 23%.

| | ROMs |
|---|---|
| tag of a held version, tagged release among the fitting ones | 1,844 |
| tag of a held version, none fits | 15 |
| tag of a held version, another release fits | 0 |
| tag of a version not held, "nearest held" | 1,436 |
| tag of a version not held, none fits | 406 |
| tagged product without code found | 0 |

| product | one candidate | several | none fits |
|---|---|---|---|
| CodeWarrior | 2,672 | 4,569 | 105 |
| NitroSystem | 4,266 | 1,361 | 884 |

CodeWarrior "none fits" is spread over 25 SDK version words and is at most 11% (14 of 123) in any word with more
than 5 ROMs. NitroSystem "none fits" is 570 on SDK 3.0 to 3.2 (23 of 25 on 3.0.10400, 15 of 15 on 3.0.20102,
208 of 513 on 3.2.30002): `g2d` is chosen from the release of September 2005 and `snd`, `fnd` from March 2007.

Reported without a tag: DSProtect 223 (all `WEAK`, 22% to 28%; 202 on SDK 5, 21 on SDK 4.2), libWXC 61 (53 `WEAK`), TwlDWC 61,
NitroCrypto 56, NitroDWC 49, NitroWiFi 32 (25 `WEAK`), the ppwlobby add-on 31 (Pokemon titles and Quiz Magic
Academy, 48% or more), libASR 26 (24 `WEAK`, 7% to 9%), BlendMagic 13, libVX 9, libVCT 9, libMobiclip 4,
libFSE 4. None of the `WEAK` rows was checked function by function. 23 of the untagged TwlDWC rows are in
games of an NTR SDK and are probably NitroDWC of a version not held.

## Limits

- **`WEAK` includes known false reports.** The ppwlobby add-on is reported in 11 ROMs on a share of 6% to
  24% (Drawn to Life, Peggle, Scribblenauts, Lock's Quest, ...). Its two large libraries are C++, and what
  is found there is most likely template code the games' own C++ also holds; in the Pokemon games the
  share is 92% and more. The same may hold for other weak rows. Not looked at function by function.
- **NitroSystem is never marked weak**, though its share is 6% to 100%: nearly every game links a small
  part of its libraries.
- **The thresholds (3 hits, 5%, 30%) were chosen after seeing these 211 ROMs.** That they separate the
  cases here is not an independent test.
- **DSProtect, libWXC, NitroCrypto have no tag and no other check.** WXC also became part of the SDK, so
  those hits may be the SDK's own library.
- **`none fits` for NitroSystem in 38 ROMs.** `CHANGES.md` ("NitroSystem libraries chosen from more than
  one release") found 23 of the fleet's ROMs with a library no folder holds; these are the same finding by
  another rule, on more ROMs. Not compared ROM by ROM.
- **A tag makes a product reported whatever its code.** A tag whose product is not in `TAG_PRODUCT`
  (Bink, SCRLIB, BACKUP) is only printed.
- **Only the `Rom` builds**, only the ARM9 program and its overlays, only code. Everything under "Limits"
  in `rom_cw.md` holds here too.
- **TwlWiFi's tag `WiFi3.3.30001`** is carried only by a TwlDWC folder (R3), so it reads "no release held
  carries it" for TwlWiFi.

## Changes to the shared code

- `select_mw.py`: a kit may give `name` (how a build is called when one file name is in several folders),
  and `archive_table` reads and hashes a path once per process. No change to what the fleet chooses.
- `rom_cw.py`: its functions take a kit; the verdict is in `verdict()`. A release without a hit for a
  library is now excused only if its folder holds no archive of that library, as the text always said
  (before: also when it held one with no hit). Output on `roms_41` (`--detail`) and `roms_22` (`--tsv`) is
  byte for byte the same as before, and the tally over all 211 ROMs is the same (72, 133, 6).

## Tested

On 2026-11-18: both scripts with `--tsv` over all of `fsend` (the tables above); `identify_versions.py` in
the plain form on `roms_41` and with `--detail` on `roms_22`; `rom_mw.py` in the plain form on `roms_41`
and on one ROM; `rom_mw.py --only NitroSystem,NitroDWC --detail --starts on` on one ROM. Not run:
`--starts off`, `--min-hits` other than 3, `--coll` and `--cache` with other folders.
