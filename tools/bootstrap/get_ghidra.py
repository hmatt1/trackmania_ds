#!/usr/bin/env python3
# Installs Ghidra 11.2.1 into tools/ghidra/ and the dsd-ghidra extension
# (v0.7.0) into its Extensions folder. Safe to run again: each step is skipped
# when its result is already there. Both downloads are checked against a pinned SHA256.

import hashlib
import shutil
import stat
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
GHIDRA_DIR = ROOT / "tools" / "ghidra"
GHIDRA_HOME = GHIDRA_DIR / "ghidra_11.2.1_PUBLIC"
EXT_DIR = GHIDRA_HOME / "Ghidra" / "Extensions" / "dsd-ghidra"
DOWNLOAD_DIR = GHIDRA_DIR / ".download"
# Our own Ghidra scripts (the C header / type loader), put next to the extension's SyncDsd.java.
SCRIPTS_SRC = Path(__file__).resolve().parent / "ghidra_scripts"
SCRIPTS_DST = EXT_DIR / "ghidra_scripts"

GHIDRA_URL = "https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_11.2.1_build/ghidra_11.2.1_PUBLIC_20241105.zip"
GHIDRA_SHA256 = "ce4db5117da0fbaf8f33863fec4f40902f754f06b68945a59fb1c0f9b1bc461c"

DSD_URL = "https://github.com/AetiasHax/dsd-ghidra/releases/download/v0.7.0/ghidra_11.2.1_PUBLIC_20260814_dsd-ghidra.zip"
DSD_SHA256 = "2016c2c046b64037cee058f5581a0d3f839c149907f75109c480605742e6e56e"


INSTRUCTIONS = """
Next steps: open the dsd symbols in Ghidra

 1. Install JDK 21. Ghidra 11.2.1 does not run on newer JDKs:
        sudo apt install openjdk-21-jdk
 2. Tell Ghidra to use it. In {launch_properties}, set:
        JAVA_HOME_OVERRIDE=/usr/lib/jvm/java-21-openjdk-amd64
 3. Start Ghidra:
        {ghidra_run}
    Create a project, then import rom/atc.nds with the dsd-ghidra-loader
    (Nintendo DS) and open it in CodeBrowser.
 4. In the Script Manager (Window > Script Manager), open the "dsd" folder
    and check SyncDsd.java and ParseAtcHeaders.java.
 5. Run Analysis > Sync DSD and select dsd-config/arm9/config.yaml.
 6. Run Analysis > Parse ATC Headers to load the types and function signatures
    from the C headers the `types` keys of manifest.toml's [lib.*] tables name.

If you have started Ghidra with a JDK other than 21:
 Ghidra remembers the JDK it started with in
 ~/.config/ghidra/ghidra_11.2.1_PUBLIC/java_home.save.
 If that file does not name java-21, Ghidra may have cached scripts compiled
 under the other JDK, and the script will not load ("osgi.ee=UNKNOWN").
 To fix it:
   a. Do steps 1 and 2 above.
   b. Delete the caches:
        rm -rf ~/.config/ghidra/ghidra_11.2.1_PUBLIC/osgi/compiled-bundles
        rm -rf ~/.config/ghidra/ghidra_11.2.1_PUBLIC/osgi/felixcache
   c. Start Ghidra again (step 3).
"""


def progress(label, done, total):
    """Redraw one line: label, a bar (when the total is known), and the counts. Ends the line when done."""
    if total:
        filled = 30 * done // total
        bar = f" [{'#' * filled}{'.' * (30 - filled)}] {100 * done // total:3d}%"
    else:
        bar = ""
    print(f"\r  {label}{bar} {done / 1e6:.1f}" + (f"/{total / 1e6:.1f}" if total else "") + " MB", end="\n" if total and done >= total else "", flush=True)


def download_verified_file(url, sha256, out):
    """Download url to out, after checking its SHA256 matches sha256."""
    DOWNLOAD_DIR.mkdir(parents=True, exist_ok=True)
    part = out.with_name(out.name + ".part")
    print(f"Downloading {url}")
    with urllib.request.urlopen(url) as response, open(part, "wb") as f:
        total, done = int(response.headers.get("Content-Length") or 0), 0
        while chunk := response.read(1 << 20):
            f.write(chunk)
            done += len(chunk)
            progress("download", done, total)
    if not total:
        print()
    print("  checking SHA256 ...")
    digest = hashlib.sha256(part.read_bytes()).hexdigest()
    if digest != sha256:
        part.unlink()
        raise SystemExit(f"SHA256 mismatch for {url}: got {digest}, want {sha256}")
    part.rename(out)


def extract_zip_into_tools(zip_path, dest):
    """Unzip into dest. zipfile drops file modes, so restore the executable bits."""
    print(f"Extracting {zip_path.name} into {dest.relative_to(ROOT)}")
    with zipfile.ZipFile(zip_path) as archive:
        infos = archive.infolist()
        for n, info in enumerate(infos, 1):
            if n % 200 == 0 or n == len(infos):
                print(f"\r  extract [{'#' * (30 * n // len(infos))}{'.' * (30 - 30 * n // len(infos))}] {n}/{len(infos)} files", end="\n" if n == len(infos) else "", flush=True)
            archive.extract(info, dest)
            mode = info.external_attr >> 16
            if mode & stat.S_IXUSR:
                (dest / info.filename).chmod(stat.S_IMODE(mode) | stat.S_IXUSR)


def main():
    if (GHIDRA_HOME / "ghidraRun").is_file():
        print("Ghidra 11.2.1: already installed, skipped")
    else:
        print("Ghidra 11.2.1:")
        zip_path = DOWNLOAD_DIR / "ghidra.zip"
        download_verified_file(GHIDRA_URL, GHIDRA_SHA256, zip_path)
        extract_zip_into_tools(zip_path, GHIDRA_DIR)
        zip_path.unlink()

    # The extension zip has a top folder named dsd-ghidra/, so unzipping into
    # Extensions/ puts it at Extensions/dsd-ghidra/, where Ghidra looks for it.
    if (EXT_DIR / "extension.properties").is_file():
        print("dsd-ghidra 0.7.0: already installed, skipped")
    else:
        print("dsd-ghidra 0.7.0:")
        zip_path = DOWNLOAD_DIR / "dsd-ghidra.zip"
        download_verified_file(DSD_URL, DSD_SHA256, zip_path)
        extract_zip_into_tools(zip_path, GHIDRA_HOME / "Ghidra" / "Extensions")
        zip_path.unlink()

    SCRIPTS_DST.mkdir(exist_ok=True)
    for script in SCRIPTS_SRC.glob("*.java"):
        shutil.copy2(script, SCRIPTS_DST / script.name)
        print(f"Script: {script.name} -> {SCRIPTS_DST.relative_to(ROOT)}")

    try:
        DOWNLOAD_DIR.rmdir()
    except OSError:
        pass

    print(f"Ghidra installed at {GHIDRA_HOME.relative_to(ROOT)}")
    print(INSTRUCTIONS.format(
        ghidra_run=(GHIDRA_HOME / "ghidraRun").relative_to(ROOT),
        launch_properties=(GHIDRA_HOME / "support" / "launch.properties").relative_to(ROOT),
    ))


if __name__ == "__main__":
    main()
