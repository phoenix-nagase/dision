#!/usr/bin/env python3
"""Ace Combat 3's programs that are not the boot file, read out of a release's
files: the game program and the code overlays in the archive.

The game program, `ace3`:

- Japan (`jpn1`, and `jpn`): `ACE3.BIN`, a plain PS-X EXE, copied as is.
- Ace Combat 3 International (USA and Europe): `ACE.BIN`, a PS-Y stream unpacked by the boot program. The
  separate `ACE.EXE` is preserved unchanged as `aux.exe`.

The archive, `ACE.BPH` (its table) over `ACE.BPB` (its body), little endian:

    char magic[4]      "AC3E"
    u32  version       3
    u32  ?, ?
    u32  count         number of entries
    entry[count]:
        u32 size       low 24 bits: size in 4-byte words; top 4 bits: kind (0xE)
        u32 offset     offset in 2048-byte sectors from the start of ACE.BPB

Ace Combat 2's ACE2.DAT has the same entry layout with the table inline.
Some entries are code overlays: each is a bare image (no header) that the
game loads into one slot, right after its own cleared data, and that calls
into the game. Its first word is an id. The hook writes each one as
<name>.text, the image, and <name>.exe, the image behind a PS-X EXE header
written for it here (load address the slot, entry 0, `$gp` the game's), so
that the tools read its load address as they do any program's; the build
writes the same header (tools/mkexe.py).

This is the game's extract hook (stagecoach.toml, `disc.extract_hook`):
tools/extract.py copies the files out of the disc and then calls extract().

Usage:  scripts/ac3disc.py disc/<release>    write the programs into it
"""
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__))), "tools"))
import psxexe

SECTOR = 2048
EXE_HEADER = 0x800
ARCHIVE_MAGIC = b"AC3E"

# Per release: the overlays, as {program: entry index} of ACE.BPH, the
# address they load at (one slot for all of them), the game program's $gp
# (the overlays reach the game's small data through it) and the region
# string of the boot file's header.
RELEASES = {
    "eur": {
        "overlays": {"ovl1": 1, "ovl2": 2, "ovl3": 3, "ovl4": 4, "ovl5": 5},
        "slot": 0x800C9DC0,
        "gp": 0x800BA9F4,
        "area": "SCES",
    },
    "usa": {
        "overlays": {"ovl1": 1, "ovl2": 2, "ovl3": 3, "ovl4": 4, "ovl5": 5},
        "slot": 0x800CA908,
        "gp": 0x800BB454,
        "area": "SLUS",
    },
    "jpn": {
        "overlays": {"ovl1": 1, "ovl2": 2, "ovl3": 3, "ovl4": 4},
        "slot": 0x800CC018,
        "gp": 0x800BCBA0,
        "area": "SLPS",
    },
    "jpn1": {
        "overlays": {"ovl1": 1, "ovl2": 2, "ovl3": 3, "ovl4": 4},
        "slot": 0x800CBFE8,
        "gp": 0x800BCB74,
        "area": "SLPS",
    },
}


def _sha1(data):
    return hashlib.sha1(data).hexdigest()


class Archive:
    """ACE.BPH's table over ACE.BPB."""

    def __init__(self, region_dir):
        with open(os.path.join(region_dir, "ACE.BPH"), "rb") as f:
            table = f.read()
        if table[:4] != ARCHIVE_MAGIC:
            raise ValueError(f"ACE.BPH: magic {table[:4]!r}, want {ARCHIVE_MAGIC!r}")
        self.version, self.unk0, self.unk1, count = struct.unpack_from("<4I", table, 4)
        self.entries = []
        for i in range(count):
            word, sectors = struct.unpack_from("<2I", table, 20 + 8 * i)
            self.entries.append(((word & 0xFFFFFF) * 4, word >> 28, sectors * SECTOR))
        self.body = os.path.join(region_dir, "ACE.BPB")

    def validate(self):
        """Problems with the table: an entry that runs into the next one or
        past the end of the body."""
        problems = []
        end = os.path.getsize(self.body)
        for i, (size, _, offset) in enumerate(self.entries):
            limit = self.entries[i + 1][2] if i + 1 < len(self.entries) else end
            if offset + size > limit:
                problems.append(f"entry {i} (0x{offset:X} + 0x{size:X}) runs past 0x{limit:X}")
        return problems

    def data(self, index):
        size, _, offset = self.entries[index]
        with open(self.body, "rb") as f:
            f.seek(offset)
            return f.read(size)


def _word_sum(data):
    return sum(word for (word,) in struct.iter_unpack("<I", data)) & 0xFFFFFFFF


def unpack_psy(packed, area="SLUS"):
    """Decode the International boot loader's PS-Y stream into a synthetic PS-X EXE.

    The file sum covers the last padded word. The stream itself ends at
    the declared byte length. The unpacked image has a separate word sum.
    """
    if len(packed) < 0x5C or packed[:4] != b"PS-Y":
        raise ValueError("invalid PS-Y header")
    end, length, size, pos = struct.unpack_from("<4I", packed, 8)
    pc, gp, addr, count = struct.unpack_from("<4I", packed, 0x1C)
    expected, = struct.unpack_from("<I", packed, 0x58)
    if pos != 0x5C or pos >= length or ((length + 3) & ~3) != len(packed):
        raise ValueError("invalid PS-Y file length or stream offset")
    if (size != count or size % SECTOR or addr + size != end or
            not 0x80000000 <= addr <= pc < end <= 0x80200000):
        raise ValueError("invalid PS-Y executable bounds")
    if _word_sum(packed):
        raise ValueError("PS-Y file checksum differs")

    def take():
        nonlocal pos
        if pos >= length:
            raise ValueError("truncated PS-Y stream")
        pos += 1
        return packed[pos - 1]

    bits = take()
    if not 0 < bits < 16:
        raise ValueError("invalid PS-Y distance width")
    window = 1 << bits
    image = bytearray()
    # Each flag group has a high sentinel bit. Read the other bits low
    # first. A zero group ends the stream. Copies may overlap their source.
    while (flags := take()):
        while flags > 1:
            if flags & 1:
                if len(image) >= size:
                    raise ValueError("PS-Y literal exceeds image")
                image.append(take())
            else:
                pair = (take() << 8) | take()
                distance = (pair & (window - 1)) or window
                run = (pair >> bits) or (1 << (16 - bits))
                if distance > len(image) or len(image) + run > size:
                    raise ValueError("invalid PS-Y copy")
                for _ in range(run):
                    image.append(image[-distance])
            flags >>= 1
    if pos != length or len(image) != size or _word_sum(image) != expected:
        raise ValueError("PS-Y image length or checksum differs")

    # startPsyExecutable sets this stack just before the BIOS Exec call.
    header = psxexe.build({"pc": pc, "gp": gp, "text_addr": addr, "text_size": size,
                           "sp_addr": 0x801FFFF0}, psxexe.REGION_STRINGS[area])
    return header + image


def _write(region_dir, name, exe, text):
    for suffix, blob in ((".exe", exe), (".text", text)):
        with open(os.path.join(region_dir, name + suffix), "wb") as f:
            f.write(blob)
    return {"size": len(exe), "sha1": _sha1(exe), "text_sha1": _sha1(text)}


def overlay_exe(image, slot, gp, area):
    """The header the build writes for an overlay (tools/mkexe.py's), with
    the image padded to a whole sector behind it."""
    body = image + b"\x00" * (-len(image) % SECTOR)
    header = psxexe.build({"pc": 0, "gp": gp, "text_addr": slot, "text_size": len(body),
                           "sp_addr": 0x801FFFF0}, psxexe.REGION_STRINGS[area])
    return header + body


def extract_programs(region_dir):
    tag = os.path.basename(os.path.normpath(region_dir))
    if tag not in RELEASES:
        raise SystemExit(f"scripts/ac3disc.py: no overlay table for release {tag!r}")
    rel = RELEASES[tag]
    out = {}

    if tag in ("usa", "eur"):
        with open(os.path.join(region_dir, "ACE.EXE"), "rb") as f:
            aux = f.read()
        if len(aux) < EXE_HEADER or psxexe.parse(aux[:EXE_HEADER])["text_size"] != len(aux) - EXE_HEADER:
            raise ValueError("invalid ACE.EXE length")
        out["aux"] = _write(region_dir, "aux", aux, aux[EXE_HEADER:])
        with open(os.path.join(region_dir, "ACE.BIN"), "rb") as f:
            exe = unpack_psy(f.read(), rel["area"])
    else:
        with open(os.path.join(region_dir, "ACE3.BIN"), "rb") as f:
            exe = f.read()
    if exe[:8] != b"PS-X EXE":
        raise ValueError("the game program is not a PS-X EXE")
    size = struct.unpack_from("<I", exe, 0x1C)[0]
    out["ace3"] = _write(region_dir, "ace3", exe, exe[EXE_HEADER:EXE_HEADER + size])

    arch = Archive(region_dir)
    for name, index in rel["overlays"].items():
        image = arch.data(index)
        out[name] = _write(region_dir, name,
                           overlay_exe(image, rel["slot"], rel["gp"], rel["area"]), image)
        out[name].update(entry=index, id=struct.unpack_from("<I", image)[0],
                         image_size=len(image))
    return out


def extract(region_dir):
    """The extract hook: check the archive, write the programs and return
    their manifest entries ({name: {"size", "sha1", ...}})."""
    arch = Archive(region_dir)
    problems = arch.validate()
    if problems:
        print("  archive warnings:", *problems, sep="\n    ")
    print(f"  ACE.BPH: {len(arch.entries)} entries; extracting the programs")
    return extract_programs(region_dir)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    for name, info in extract_programs(sys.argv[1]).items():
        print(f"  {name}.exe  {info['size']:>10,} bytes  {info['sha1']}")
