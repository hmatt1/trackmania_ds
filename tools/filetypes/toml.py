"""The project's own TOML writing (the standard library only reads TOML). Read with tomllib."""

import json


def q(s):
    """A TOML basic string: JSON's escapes, minus surrogate pairs and a raw DEL, which TOML forbids."""
    return json.dumps(str(s), ensure_ascii=False).replace("\x7f", "\\u007f")


def value(v):
    """A TOML value for str, bool, int (hex for addresses is up to the caller), float, list, dict."""
    if isinstance(v, bool):
        return "true" if v else "false"
    if isinstance(v, (int, float)):
        return str(v)
    if isinstance(v, (list, tuple)):
        return "[" + ", ".join(value(x) for x in v) + "]"
    if isinstance(v, dict):
        return "{ " + ", ".join(f"{k} = {value(x)}" for k, x in v.items()) + " }"
    return q(v)


class Hex(int):
    """An int written as 0x... (addresses, sizes)."""


def _val(v):
    if isinstance(v, Hex):
        if v < 0:
            raise ValueError(f"negative hex value {int(v)}")
        return f"0x{int(v):08x}" if v > 0xFFFF else f"0x{int(v):x}"
    if isinstance(v, list) and v and isinstance(v[0], dict):
        return "[\n  " + ",\n  ".join(value(x) for x in v) + ",\n]"
    return value(v)


def table(f, name, fields):
    """Write one [[name]] array-of-tables entry; None values are left out."""
    f.write(f"\n[[{name}]]\n")
    for k, v in fields.items():
        if v is not None:
            f.write(f"{k} = {_val(v)}\n")
