"""python windows/romdiff.py: where build/trackmania_ds.nds differs from the original ROM."""
import sys
a = open("rom/TrackMania DS (U).nds", "rb").read(); b = open("build/trackmania_ds.nds", "rb").read()
diff = [k for k in range(min(len(a), len(b))) if a[k] != b[k]]
runs = []
for k in diff:
    if runs and k - runs[-1][1] <= 16: runs[-1][1] = k
    else: runs.append([k, k])
print(len(a), len(b), "differing bytes:", len(diff), "in", len(runs), "runs")
for s, e in runs[: int(sys.argv[1]) if len(sys.argv) > 1 else 12]:
    print(f"  file {s:#x} (arm9 {0x02000000 + s - 0x4000:#010x})  {e - s + 1:3d} bytes  {a[s:s+8].hex()} -> {b[s:s+8].hex()}")
