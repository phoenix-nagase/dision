"""Check the two jpn1 ASCII tables and their boundaries after extraction."""
from pathlib import Path
import re
import string
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import project
from rename import SYMLINE


def bindings(text):
    sizes = {"asciiFlags": 128, "consoleColumn": 4, "consolePending": 4}
    addresses = {}
    for line in text.splitlines():
        match = SYMLINE.match(line)
        if not match:
            continue
        _, name, _, address, options = match.groups()
        if name in sizes:
            size = re.search(r"\bsize:(0x[\da-fA-F]+|\d+)\b", options)
            if not size or int(size[1], 0) != sizes[name]:
                raise ValueError(f"invalid {name} size")
            if name in addresses:
                raise ValueError(f"duplicate {name}")
        addresses[name] = int(address, 16)
    return addresses


def ascii_flags(c):
    if c in string.ascii_letters:
        case = 1 if c.isupper() else 2
        return case | (0x40 if c in string.hexdigits else 0)
    if c in string.digits:
        return 4
    if c == " ":
        return 0x18
    if c in string.whitespace:
        return 8
    if c in string.punctuation:
        return 0x10
    return 0x20


def check(image, base, addresses):
    # Locate the table independently of the declared address. Only the
    # seven-bit domain has character classes in both programs.
    flags = bytes(ascii_flags(chr(i)) for i in range(128))
    offset = image.find(flags)
    if offset < 0 or image.find(flags, offset + 1) >= 0:
        raise ValueError("expected one ASCII table")
    start = base + offset
    if (addresses["asciiClassTable"] != start - 1 or not offset
            or image[offset - 1] != 0):
        raise ValueError("ASCII table prefix")
    if image[offset + 128:offset + 143] != bytes(15):
        raise ValueError("ASCII table alignment")
    if addresses["asciiFlags"] != start:
        raise ValueError("asciiFlags address")
    end = min((a for a in addresses.values() if a > start), default=None)
    if end != start + len(flags):
        raise ValueError("asciiFlags boundary")

    # The byte index used by the original readers can reach live words.
    # Leave the 15 intervening bytes outside the table.
    column = addresses["consoleColumn"]
    if column != start + 0x8F or addresses["consolePending"] != column + 4:
        raise ValueError("console counter offsets")


if __name__ == "__main__":
    game = project.load()
    for name in ("main", "ace3"):
        path = ROOT / "disc/jpn1" / (name + ".text")
        try:
            program = game.program(name)
            labels = ROOT / "config/jpn1" / program.symbols
            check(path.read_bytes(), program.load, bindings(labels.read_text()))
        except (OSError, KeyError, ValueError) as error:
            sys.exit(f"{name} ASCII check failed ({error})")
        print(f"{name} ASCII classes and boundaries verified")
