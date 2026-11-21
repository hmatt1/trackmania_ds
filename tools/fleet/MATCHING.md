# How a DS ROM is matched to library releases

This is the matching logic of `rom_sdk.py`, `rom_cw.py`, `rom_mw.py` and `identify_versions.py`, written so
that it can be built again without reading them. It says what is computed, in what order, with every
constant. Where a rule exists because of something measured, the reason is given in one line.

The question answered for each ROM:

| thing | how it is read | exact? |
|---|---|---|
| SDK version | a word the SDK's startup code leaves in the ARM9 program | yes |
| CodeWarrior release (of the libraries, not the compiler) | the library functions found in the ROM's code | candidates |
| NitroSystem release | the same | candidates |
| other middleware (WiFi, DWC, Mobiclip, ...) | the same, plus the `[SDK+...]` tag strings in the ROM | candidates, tag exact |

Contents: [1 inputs](#1-inputs) · [2 unpacking a ROM](#2-unpacking-a-rom) · [3 SDK version](#3-sdk-version) ·
[4 library functions](#4-the-library-side-functions-of-an-archive) · [5 normalizing](#5-normalizing-code) ·
[6 finding functions in a ROM](#6-finding-library-functions-in-a-rom) ·
[7 build per library](#7-choosing-the-build-of-each-library-within-one-release) ·
[8 release per library](#8-choosing-the-release-of-each-library) · [9 fit](#9-which-releases-fit) ·
[10 start test](#10-the-start-test) · [11 candidates](#11-candidates-and-tie-lines) ·
[12 verdict](#12-the-verdict) · [13 products](#13-products-and-kits) · [14 tags](#14-tags) ·
[15 reporting](#15-when-a-product-is-reported) · [16 limits](#16-what-the-method-cannot-do) ·
[17 constants](#17-constants)

## 1. Inputs

- **ROM files**: `*.nds`, `*.srl`, `*.dsi`, `*.ids`.
- **Release folders**: one folder per product, holding one folder per release, holding the release's
  static libraries (`*.a`: `ar` archives of ARM ELF objects). Here: `cw_slim` (CodeWarrior),
  `nitrosystem_slim`, `nitrowifi_slim`, `nitrodwc_slim`, and so on.
- An **order** of each product's releases, oldest first. It is only used to break ties and to print ranges.

Words used below:

- **library** (the code calls it *family*): one library of a product, for example `MSL_C` or `libnnsg2d`.
  Each library is decided on its own.
- **build**: one archive file of a library in one release. A release holds several builds of a library
  (ARM, Thumb, interworking, position-independent, DSi variants).
- **body**: the normalized bytes of one function (section 5). A function is identified by `(mode, body)`,
  mode being `arm` or `thumb`. Names play no part in matching.
- **hit**: a library function whose body is found in the ROM.

## 2. Unpacking a ROM

All numbers are little-endian.

1. Header: title = bytes `0x00..0x0B` up to the first zero; game code = bytes `0x0C..0x0F`. At `0x20`: four
   words, ARM9 file offset, entry address, ARM9 load address (`ram`), ARM9 size.
2. Take the ARM9 program `rom[offset : offset+size]`. Find the marker `21 06 C0 DE DE C0 06 21` in its first
   `0x8000` bytes at position `i`. The ROM is refused ("no SDK marker") when the offset is under `0x200`, the
   size is 0, or `i < 8`. Encrypted ROMs, homebrew and SDK multiboot programs end here.
3. The word at `i-8` is the address where the compressed program ends, or 0 when it is not compressed. If it
   is not 0, decompress with `end = that address - ram` (below).
4. Overlays: at `0x48` the file allocation table offset; at `0x50` the ARM9 overlay table offset and size.
   Each overlay entry is 32 bytes: 8 words, of which word 0 = overlay id, word 1 = load address, word 6 =
   file id, word 7 = flags. The file is `rom[a:b]` with `a, b` the two words at `fat + 8*file_id`. If bit 24
   of the flags is set, decompress with `end = length of the file`.
5. The result is a list of **modules** `(name, base address, bytes)`: `arm9` and `ovNNN`.

**Decompression** (the SDK's backwards LZ), for an image `data` whose compressed part ends at `end`:

```
if end < 8 or end > len(data): return data unchanged
enc, extra = two words at data[end-8]
hdr = enc >> 24;  enc_len = enc & 0xFFFFFF
if not 8 <= hdr <= 11 or enc_len > end: return data unchanged        # no footer: not compressed
out = data[:end] + extra zero bytes
src = end - hdr;  dst = end + extra;  stop = end - enc_len
while src > stop:
    src -= 1; flags = out[src]
    repeat 8 times:
        if src <= stop: break
        if flags & 0x80:
            src -= 2; b1 = out[src+1]; b2 = out[src]
            disp = (((b1 & 0xF) << 8) | b2) + 3
            repeat (b1 >> 4) + 3 times: dst -= 1; out[dst] = out[dst + disp]
        else:
            src -= 1; dst -= 1; out[dst] = out[src]
        flags <<= 1
return out
```

## 3. SDK version

The word 4 bytes before the marker of section 2: `major = word >> 24`, `minor = (word >> 16) & 0xFF`,
`patch = word & 0xFFFF`. Example: `0x04017533` is 4.1.30003. That part of the program is never compressed, so
only the header and the first 32 KB of the ARM9 need to be read. The marker must be at position 4 or later.

## 4. The library side: functions of an archive

For each archive, a table `{(mode, body): name}` is built once and cached by the SHA-1 of the file (releases
repeat many archives byte for byte).

1. Read every member of the `ar` archive as an ELF object (SysV long names and BSD `#1/N` names).
2. **Functions** are the symbols of type FUNC with a size, in an allocated executable section. The address
   has bit 0 cleared. The mode is `thumb` when bit 0 of the symbol value was set, or when the last ARM mapping
   symbol (`$a`, `$t`, `$d`, also with a `.suffix`) at or before it in its section is `$t`; else `arm`.
3. Two repairs for assembler-written code:
   - A global or weak symbol with no type and size 0 at offset 0 of an executable section becomes one
     function of the whole section, when the section has no FUNC symbol, holds one mode only, and does not
     start with data. (The CodeWarrior runtime's division routines are written so.)
   - In an object with exactly one code section that is covered by a single ARM function symbol, a global
     untyped label inside it starts a new function when the word before it is an unconditional transfer of
     control (`bx`, `b`, `ldm` with pc, `ldr pc`, data processing into pc; condition "always") and no branch
     without link in the section goes to it. The section is split at those labels. (CodeWarrior 1.2's
     floating-point archives hold two functions under one symbol; 2.0 has them as two symbols.)
4. The function's bytes are `section[value : value+size]`; a function cut short by the section is dropped.
5. Normalize the bytes (section 5) with the relocation offsets that fall inside the function.
6. Keep functions of **16 bytes or more**. Drop a body that the archive holds under **more than one name**:
   it says nothing about the build (wrappers such as `sinf`, `cosf` share one body).

## 5. Normalizing code

The same rules are applied to a library function and to the ROM bytes it is compared with. Everything the
linker fills in is masked, so a function is equal wherever it was linked.

**Pool references** (the literal words a function loads pc-relative), as offsets into the function:

- ARM: for every word `w` with `(w & 0x0E1F0000) == 0x041F0000` at offset `i`: `i + 8 + (w & 0xFFF)` if bit
  23 is set, else `i + 8 - (w & 0xFFF)`.
- Thumb: for every halfword `hw` with `(hw & 0xF800) == 0x4800` at offset `i`:
  `((phase + i + 4) & ~3) + (hw & 0xFF) * 4 - phase`, where `phase` = the function's address & 3 (for a
  library function, its offset in the section & 3).
- Only references whose 4 bytes lie inside the function are kept.

**ARM**, word by word at offsets 0, 4, 8, ...:

- A branch (`(w & 0x0E000000) == 0x0A000000`: `b`, `bl`, `blx`) whose target
  `i + 8 + 4 * signed24(w)` lies outside the function: zero the low 3 bytes; if the top byte is `0xEB`,
  `0xFA` or `0xFB` set it to `0xEB`. (The linker turns `bl` into `blx` when the target is in the other mode.)
- A pc-relative load (`(w & 0x0E1F0000) == 0x041F0000`): zero byte 0 and the low nibble of byte 1.

**Thumb**, stepping by 2:

- A `bl`/`blx` pair (`(hi & 0xF800) == 0xF000` and `(lo & 0xE800) == 0xE800`) with target
  `i + 4 + signed22(((hi & 0x7FF) << 11 | (lo & 0x7FF)) << 1)` outside the function: replace by
  `hi & 0xF800`, `0xF800`. Step 4 after any such pair.
- A pc-relative load (`(hw & 0xF800) == 0x4800`): zero its low byte.

**Relocations** (library side only): at each relocated offset, a branch is masked as above whatever its
target; any other relocated word is zeroed (4 bytes).

**Pool words**: zero the 4 bytes at every pool reference.

**Self calls**, after all of the above: a `bl`/`blx` whose target is offset 0 of the function itself is
masked like a call leaving the function. (An unrelocated call in an object file often encodes offset 0.)

## 6. Finding library functions in a ROM

The ROM is not disassembled and no function boundaries are known. Each library function is looked for by a
short piece of itself.

**Anchor** of a body: an 8-byte piece, aligned, that normalizing leaves untouched, so it can be compared with
raw ROM bytes.

- ARM: a word is usable when it is not 0, not a branch (`(w & 0x0E000000) != 0x0A000000`) and not a
  pc-relative load. An anchor is two usable words in a row.
- Thumb: a halfword is usable when it is not 0 and `hw & 0xF800` is none of `0x4800`, `0xF000`, `0xF800`,
  `0xE800`. An anchor is four usable halfwords in a row.
- Of all such pieces, take the one with the most different byte values; the first on equal count.
- A function without an anchor is not looked for (819 of 39,498 different functions here, 2%).

Build one index `{8 bytes: [(offset in function, mode, body)]}` over the functions of every build of every
release of every product. The ROM is then searched once for all of them:

```
for each module, for each even offset off:
    for each (k, mode, body) indexed under module.bytes[off : off+8]:
        addr = module.base + off - k
        skip if off < k, or addr is odd, or mode is arm and addr % 4 != 0, or already found at addr
        take len(body) bytes at addr; skip if the module ends before that
        normalize them as mode (section 5; Thumb phase = addr & 3)
        if equal to body: found[(mode, body)] gets addr
```

`found` maps each function to the addresses where it is. The set of its keys is the ROM's **index**.

## 7. Choosing the build of each library within one release

Input: the index, and one release. For each library, for each build `b`:

- `S(b)` = the build's functions of **32 bytes or more** that are in the index (**strong** hits);
- `W(b)` = those of 16 to 31 bytes (**weak** hits). Measured: 16 to 20 byte functions also match unrelated
  game code.

Hits are compared as sets of `(name, mode, body)`.

1. If any build has a strong hit, work with `H = S`; otherwise with `H = W`.
2. Order the builds by: most hits; plain before special (section 13); name. The first is the **winner** `w`.
   No hit at all: status `none`, no build.
3. Status is `clear` (strong) or `weak` (weak hits only).
4. Among the builds whose hits are not exactly the winner's, the **rival** `x` is the one with the most hits
   the winner lacks (then the most hits). `only_w = |H(w) - H(x)|`, `only_x = |H(x) - H(w)|`.
   With strong hits, if `only_x > 0.25 * only_w` the status is `ambiguous` (the winner is still used).
5. Weak only, and the kit gives the build a type: leave the library for step 8.
6. If other builds have exactly the winner's hits, the library is **tied**; a `clear` status becomes
   `same-code` (the code found is the same in those builds).
7. **Wanted type**: the most common build type among the libraries decided on strong hits without a tie.
8. Then:
   - tied library: take, of the equal builds, the first by: plain; of the wanted type; the kit's tie rule;
     name.
   - weak library: if there is a wanted type, take the plain build of that type if it has weak hits, else the
     library is `none`. With no wanted type, the winner stays. (Measured: weak hits cannot tell the type.)

Result per library: build, status, number of strong and weak hits of that build.

## 8. Choosing the release of each library

Run section 7 for every release. Then, per library:

1. `score[release] = (strong, weak)` hits of the build chosen there, for releases where a build was chosen.
2. If any release has strong hits, the **best** releases are those with the most strong hits. Otherwise the
   best are those with the most weak hits and the library is **weak-only**.
3. `weight[release]` += that strong count, for every best release. Summed over all libraries this says which
   release most of the evidence points to.

The **main** release is the one with the most weight; then the product's default release if it has one; then
the earliest. Then, per library:

- weak-only, and there is a main release: if the main release chose a build for it, the library takes the
  main release; otherwise it is `none`. (Measured: one weak hit otherwise sent a 2009 game's library to a
  2006 release.)
- otherwise: of the best releases, the one with the most weight; then the default; then the earliest.

Result per library: release, build, status, hits, and the `(strong, weak, build)` of every release.

Releases are chosen per library because patch releases hold only some libraries, as a patched installation
does.

## 9. Which releases fit

A library is **decided** when it has a release and its status is `clear`, `same-code` or `ambiguous` (that
is, it was decided on strong hits).

A release **fits** when all of these hold:

- at least one library is decided;
- for every decided library: the release's chosen build has as many strong hits as the best release, or the
  release chose no build for it **and its folder holds no archive of that library**;
- the release chose a build for at least one decided library.

The second point matters for products released in parts: a patch folder without a library is excused, a
release that has the library but shows no hit is not.

## 10. The start test

Section 6 can take bytes in the middle of a longer function for a library function. The start test keeps a
function only if the ROM treats one of the addresses where it was found as the start of code.

**Starts** of a ROM, as a set of even addresses:

- the target of every ARM `bl` (`(w & 0x0F000000) == 0x0B000000`) and `blx` (`w >> 25 == 0x7D`, adding
  `(w >> 23) & 2`), reading every 4-aligned word of every module as an instruction;
- the target of every Thumb `bl`/`blx` pair, reading every even offset; a `blx` target is rounded down to 4;
- every 4-aligned word whose value is an address inside a module, with bit 0 cleared (a function pointer).

Data read as code adds false starts; that only makes the test weaker.

Modes: `off` never applies it, `on` always, `auto` (the default) applies it only when no release fits and at
least one library is decided, and keeps its result only if a release then fits.

## 11. Candidates and tie lines

Several releases often fit because they hold the same code. They are grouped:

1. For each fitting release and each library with a chosen build: the table (section 4) of the build that
   release chose. `None` if the release has no build for it.
2. Take the releases in order. A release joins the first group it agrees with: for every library, the set of
   `(mode, body)` is equal, or one side is `None`. A group learns a library from a member that has it.
   Otherwise it starts a new group.

Each group is one **candidate**: nothing in the ROM's code could tell its releases apart. The comparison uses
functions of 16 bytes or more.

For each pair of neighbouring candidates a **tie line** says, per library both hold, which function bodies
are in one and not the other, and which of those the ROM's index has ("the ROM has X in the first's form").

## 12. The verdict

| condition | verdict |
|---|---|
| no library decided | `none` |
| libraries decided, no release fits | `none fits`, with the nearest release: the one most decided libraries chose |
| one candidate | its release, or `first .. last` for a run of releases, or a list |
| several | `N candidates: A  \|  B  \|  ...` |

A candidate release that holds only some of the decided libraries is marked `(holds k of the n libraries
found)`.

## 13. Products and kits

The rules of sections 7 to 12 are the same for every product. A **kit** tells them what they need to know:

| kit entry | meaning |
|---|---|
| libraries | the list; each decided on its own |
| archives(release, library) | the builds of that library in that release |
| type(library, build) | the build type the libraries vote on; empty = takes no part |
| plain(build) | false for special builds, which are taken only when the hits say so |
| tie(build) | false for the build taken when nothing else decides |
| typed(library, type) | the plain build of a type |
| releases | the release folders that hold archives |
| name(build file) | the name a build goes by, where one file name is in several folders |

**CodeWarrior.** Libraries and their folders under `ARM_EABI_Support`:

| library | folder | file prefix |
|---|---|---|
| `MSL_C` | `msl/MSL_C/MSL_ARM/Lib` | `MSL_C_NITRO_` |
| `MSL_CPP` | `msl/MSL_C++/MSL_ARM/Lib` | `MSL_CPP_NITRO_` |
| `MSL_Extras` | `msl/MSL_Extras/MSL_ARM/Lib` | `MSL_Extras_NITRO_` |
| `Runtime` | `Runtime/Runtime_ARM/Runtime_NITRO/Lib` (1.2: `Runtime/Lib`) | `NITRO_Runtime_` |
| `FP` | `Mathlib/lib` | `FP_` |

Type = the part after the prefix up to `_`: `A`, `Ai` or `T`; `FP` has none. Plain = no `_PIC_PID`, no
`_strb`, not ending `_sz.a`. Tie: the build with `_Ai_` or `_v5t_` in its name. Default release:
`DS-2_0_sp1_patch5-20070420`.

**NitroSystem.** Libraries `fnd`, `g2d`, `g3d`, `gfd`, `mcs`, `snd`; builds `libnns<lib>*.a` in the release's
single `lib/ARM9-TS/Rom` folder. Type `thumb` if `.thumb.` is in the name, else `arm`. Plain = no `.TWL.`.
Tie: the ARM build. No default release.

**Every other folder** gets a kit read from its files:

- Archives of a release: those in a folder `Rom` directly under a folder whose name starts with `ARM9`. If
  the release has none, every archive outside folders named `Debug` or `Release`. A file that is in the
  release twice, byte for byte and under one name, is taken once.
- Library = the file name up to its first dot. Build = the file name, or `<folder>/<file>` where the release
  holds the name in several folders.
- Type `thumb` if `.thumb` is in the name. Plain = no `.TWL.`, `.HYB`, `.LTD`, `.tcm.`. Tie: the ARM build.
- Release order: by the 8-digit date in the folder name, then by name.

**Splitting a folder into products.** Releases that share a library name, directly or through another
release, are one product; the rest are separate products. The largest group takes the folder's name, a
smaller one the common start of its releases' names. This keeps an add-on (NitroDWC's lobby add-on, which
holds only its own libraries) from "fitting" every game trivially. A folder of unrelated libraries
(`nitromiddleware_slim`) is split by the release name up to its first `-`.

## 14. Tags

Many middleware libraries carry a string of the form `[SDK+vendor:name version]`, which the linker keeps.

- Pattern: `\[SDK\+[ -Z\\^-~]{3,60}\]` (printable ASCII without `[` and `]`).
- ROM: search every unpacked module.
- Releases: search the raw bytes of every archive whose path has a folder `Rom` and a folder starting with
  `ARM9`. This gives `{tag: [releases that carry it]}`.
- A tag belongs to the first product whose pattern it matches, in this order:

| pattern | product |
|---|---|
| `:DWC-DL5` or `:DWC5` | TwlDWC |
| `:DWC` | NitroDWC |
| `:<digits and dots>_DWC_` | NitroDWC (pre-release tags without the prefix) |
| `:WiFi3` | TwlWiFi |
| `:WiFi` | NitroWiFi |
| `:libVCT` | libVCT |
| `:Mobiclip` | libMobiclip |
| `:VX]` | libVX |
| `:libASR` | libASR |
| `:CRYPTO` | NitroCrypto |

  `[SDK+UBIQUITOUS:CPS]` and `[..:SSL]` are in every WiFi release of both generations and are left unclaimed.

For a product with tags in the ROM:

- **tag releases** = the product's releases that carry every one of the ROM's tags that any release carries.
- **unheld tags** = tags no release of the product carries.
- **agrees** = `yes` if a tag release is among the releases that fit, `no` if none is. It is left empty when
  there is no tag release, an unheld tag, or no release fits.
- If an unheld tag has a digit after its `:` (it names a version) and a release still fits, the verdict is
  worded "nearest held, the tag names a version not held: ...". Measured on 43 such cases: 32 got one
  candidate, so one candidate does not show the exact version.

NitroSystem and CodeWarrior have no tag.

## 15. When a product is reported

Finding some of a product's functions does not show the product is there: short functions repeat, and
products hold each other's code (TwlDWC holds most of NitroDWC and the WiFi libraries).

Per product and ROM:

- **strong** = the sum of the strong hits of the decided libraries' chosen builds.
- **share** = strong / the number of functions of 32 bytes or more in those chosen builds.
- **own** = the product's functions of 32 bytes or more that are in the ROM's index (any build, any release).

A product is skipped when the ROM's index holds none of its functions and no tag of it. CodeWarrior is always
reported. For the others:

1. Take the products in this order: those with a tag first; then by share, largest first.
2. A product **with a tag** is reported.
3. A product **without a tag** is reported only if all three hold:
   - strong ≥ 3;
   - share ≥ 5% (30% for the NitroDWC lobby add-on, whose code turned up in unrelated games at 5% to 23%);
   - at least 3 of its own functions are not among the own functions of products already reported.
4. A reported product without a tag and with a share under 30% is marked **weak**: "code like it is there".
   NitroSystem is never marked weak, because nearly every game links a small part of it.

## 16. What the method cannot do

- **Releases with the same code** cannot be told apart; they are one candidate. More ROMs do not help.
- **A version not held** shows as `none fits`, or as a fit to the nearest held release with equal code in
  what the game links. Only a tag tells these apart.
- **The compiler build** of the game's own code is not read; only the libraries' release.
- **Unknown function boundaries**: a body can match inside a longer function. The start test catches this
  only when no release would otherwise fit.
- **Relocated words outside the literal pool** are zeroed on the library side but not on the ROM side, so a
  function holding one is found only if the ROM has zero there.
- **Functions without an anchor**, under 16 bytes, or held under several names in an archive are not used.
- **Weak rows** were not checked function by function.

Measured agreement (2026-11-19, 7,358 ROMs read): where a tag names a held version, the tagged release was
among those that fit in 1,844 cases, none fit in 15, and another release fit in 0. More in `rom_mw.md`.

## 17. Constants

| constant | value | where |
|---|---|---|
| marker | `21 06 C0 DE DE C0 06 21`, in the first `0x8000` bytes of the ARM9 | 2, 3 |
| anchor length | 8 bytes | 6 |
| smallest function used | 16 bytes | 4 |
| strong hit | 32 bytes or more | 7 |
| ambiguous | rival's own hits > 0.25 × winner's own hits | 7 |
| statuses that count as decided | `clear`, `same-code`, `ambiguous` | 9 |
| least strong hits to report without a tag | 3 | 15 |
| least share to report without a tag | 5% (lobby add-on: 30%) | 15 |
| least functions not shared with a reported product | 3 | 15 |
| weak mark | no tag and share under 30% | 15 |
| tag pattern | `\[SDK\+[ -Z\\^-~]{3,60}\]` | 14 |
