"""Read manifest.toml (in the project root) and the files its `import` names.

Only what the auto and interactive matchers need: the [lib.*] tables, [source], [dsd], [build].
Toolchain and ninja settings are passed through unread.
"""

import sys
import tomllib
from pathlib import Path


def load(path):
    """The root manifest as a dict, with every imported file's tables merged in.

    An imported table never replaces one of the root's: [lib.X] from both is an error.
    A missing import is a warning, so the matchers still run without the toolchain file.
    """
    path = Path(path)
    root = path.parent
    data = tomllib.loads(path.read_text(encoding="utf-8"))
    for name in data.pop("import", []):
        imp = root / name
        if not imp.is_file():
            print(f"manifest: warning: {path.name} imports {name}, which does not exist", file=sys.stderr)
            continue
        for key, value in tomllib.loads(imp.read_text(encoding="utf-8")).items():
            if key == "lib":
                libs = data.setdefault("lib", {})
                for lib in value:
                    if lib in libs:
                        raise ValueError(f"[lib.{lib}] is in both {path.name} and {name}")
                    libs[lib] = value[lib]
            else:
                data.setdefault(key, value)
    return data


def prebuilt_dirs(data, root):
    """{library: [absolute folder]} for every [lib.X] with `prebuilt` folders. A missing folder is an error."""
    found = {}
    for lib, table in data.get("lib", {}).items():
        dirs = [Path(root) / d for d in table.get("prebuilt", [])]
        for d in dirs:
            if not d.is_dir():
                raise FileNotFoundError(f"[lib.{lib}] prebuilt folder {d} does not exist")
        if dirs:
            found[lib] = dirs
    return found
