"""python windows/romdiff.py: where build/trackmania_ds.nds differs from the original ROM.
Each run is shown with the module whose bytes it is in (from the original's header and file table): the main module
(arm9), ITCM/DTCM after it in arm9.bin's autoload part, or an overlay file (ov002, ov003) with its RAM address."""
import sys
a = open("rom/TrackMania DS (U).nds", "rb").read(); b = open("build/trackmania_ds.nds", "rb").read()
u32 = lambda d, o: int.from_bytes(d[o:o + 4], "little")  # noqa: E731
# file offset -> (name, RAM address of the region's start): arm9.bin, and each overlay file through the FAT
regions = [(u32(a, 0x20), u32(a, 0x20) + u32(a, 0x2c), "arm9", u32(a, 0x28))]
ovt, ovn, fat = u32(a, 0x50), u32(a, 0x54), u32(a, 0x48)
for k in range(0, ovn, 32):
    ov_id, ram, fid = u32(a, ovt + k), u32(a, ovt + k + 4), u32(a, ovt + k + 0x18)
    regions.append((u32(a, fat + 8 * fid), u32(a, fat + 8 * fid + 4), f"ov{ov_id:03d}", ram))


def where(off):
    for s, e, name, ram in regions:
        if s <= off < e:
            return f"{name} {ram + off - s:#010x}"
    return "other"


diff = [k for k in range(min(len(a), len(b))) if a[k] != b[k]]
runs = []
for k in diff:
    if runs and k - runs[-1][1] <= 16: runs[-1][1] = k
    else: runs.append([k, k])
print(len(a), len(b), "differing bytes:", len(diff), "in", len(runs), "runs")
for s, e in runs[: int(sys.argv[1]) if len(sys.argv) > 1 else 12]:
    print(f"  file {s:#x} ({where(s)})  {e - s + 1:3d} bytes  {a[s:s+8].hex()} -> {b[s:s+8].hex()}")
