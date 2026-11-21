# rom_sdk.py: which SDK version a DS ROM was built with

`tools/fleet/rom_sdk.py` searches a folder for Nintendo DS ROMs and prints the Nitro SDK (or Twl SDK)
version each one was built with. Its first use is to find more SDK 4.1 ROMs to test the recreated 4.1
libraries against.

The script stands alone. It needs Python 3 and no other file of this project.

## Usage

Run from `nds_bootstrapper`:

```
python tools\fleet\rom_sdk.py <folder>
python tools\fleet\rom_sdk.py <folder> --sdk 4.1
python tools\fleet\rom_sdk.py <folder> --tsv > roms.tsv
```

| Argument | Meaning |
|---|---|
| `<folder>` | The folder to search, with every folder below it. A single ROM file also works. |
| `--sdk X` | List only the ROMs whose version is `X` or starts with `X.` |
| `--tsv` | Tab-separated output without the summary line, for a spreadsheet or another script |

How `--sdk` matches:

| Given | Lists |
|---|---|
| `--sdk 4` | every 4.x ROM |
| `--sdk 4.1` | 4.1.30000 to 4.1.30003, and not 4.10 or later |
| `--sdk 4.1.30002` | that patch level only |

## Output

One line per ROM, sorted by path: version, game code, title from the ROM header, path. A summary line
follows, with the number of ROMs per major.minor version.

```
4.1.30001   YW2E ADWARSDS2    ..\roms_41\Advance Wars - Days of Ruin (U).nds
4.1.30003   CTRP TRACKMANIA   ..\roms_41\TrackMania DS (E).nds
4.1.30003   CP3P VIVAPINATADS ..\roms_41\Viva Pinata - Pocket Paradise (E).nds

15 of 15 ROMs listed: 4.1: 15
```

With `--tsv` the columns are:

| Column | Example |
|---|---|
| Version | `4.1.30002` |
| Version word, hexadecimal | `04017532` |
| Game code | `YXXP` |
| Title | `SIEXTREME` |
| Path | `..\roms_41\Space Invaders Extreme (E).nds` |
| Note | empty, or why no version was found |

## Reading the version

A version has three parts: major, minor and patch level. `4.1.30003` is SDK 4.1 at patch level 30003.

For the SDK 4.1 work the patch level matters, because the levels hold different library code:

| Patch level | ROMs held on 2026-11-17 |
|---|---|
| 4.1.30000 | 1 |
| 4.1.30001 | 2 |
| 4.1.30002 | 2 |
| 4.1.30003 | 10 |

New ROMs of the first three levels add the most evidence.

## How it works

The SDK's startup code (`crt0`) leaves a version word in the ARM9 program, 4 bytes before the marker
`21 06 C0 DE DE C0 06 21`. The word holds the major version in its top byte, the minor version in the next
byte and the patch level in the low 16 bits: `04017533` is 4.1.30003.

The script reads the ROM header to find the ARM9 program, then searches the first 32 KB of it for the
marker. That part of the program is never compressed, so the ROM is not unpacked and a large collection
is read quickly. `fleet.py` reads the same word.

## Limits

- **File types.** Only `.nds`, `.srl`, `.dsi` and `.ids` files are read. ROMs inside `.zip` or `.7z`
  archives are not seen: unpack them first.
- **ROMs without a marker.** An encrypted dump, a homebrew program or a file that is not a DS ROM is
  listed with `?` as its version and a note saying why. It is not skipped. With `--sdk` such ROMs are
  left out.
- **The version is what the ROM states.** A developer can rebuild the SDK from its source and keep the
  word. Viva Pinata - Pocket Paradise is stamped 4.1.30003 but holds SDK code compiled with a later
  compiler than Nintendo's 4.1. The word says which SDK source the game started from, not that its
  library code equals Nintendo's.
- **The ARM7 program** is not read. Its SDK version can differ and is not reported.

## Tested

On 2026-11-17: `roms_41` (15 ROMs, the patch levels above), `roms_22`, `roms_30`, `roms_40`,
`roms_42_plus` and `roms_twl_54` (each folder's ROMs report the version in its name), `--sdk 4.1` over all
of `fsend` (15 of 121 ROMs), and `--tsv` on `roms_41`.
