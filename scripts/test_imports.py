"""Cross-check overlay imports against the resident functions and shared pointer slots."""
import json
from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "config/jpn1"


def bindings(path, suffix):
    result = {}
    pattern = re.compile(r"^(\w+)\s*=\s*(0x[\da-fA-F]+);" + suffix, re.M)
    for name, value in pattern.findall(path.read_text()):
        if name in result:
            raise ValueError(f"duplicate binding for {name} in {path.name}")
        result[name] = int(value, 16)
    return result


def shared_slots(overlay):
    slots = {"displayControl": 0x800BCE48, "gameDisplayState": 0x800BCE60}
    if overlay in ("ovl1", "ovl2"):
        slots["displayScene"] = 0x800BCE50
    if overlay == "ovl2":
        slots.update(extendedSceneObjects=0x800BCE4C, stageScene=0x800BCE54,
                     gameFrames=0x800BCE58, sceneObjectSlots=0x800BCE5C,
                     flightAxisFilter=0x800BD090)
        slots["movieRequest"] = 0x800BD044
    if overlay == "ovl3":
        slots.update(menuStreamTable=0x800BCD94, movieDisplayState=0x800BD050,
                     movieStreamState=0x800BD054)
    return slots


class OverlayImports(unittest.TestCase):
    # Overlay callers retain six Rev 1 address aliases for named SDK entries.
    aliases = {
        "func_800A6748": "CompMatrix", "func_800A6ED8": "TransMatrix",
        "func_800A79A8": "RotMatrix_gte", "func_800AD808": "_card_format",
        "func_800ADD48": "rand", "func_800AF3E8": "lseek",
    }

    def test_international_menu_imports(self):
        for tag in ("usa", "eur"):
            folder = CONFIG.parent / tag
            for overlay in ("ovl1", "ovl2", "ovl3", "ovl4", "ovl5"):
                linked = bindings(folder / f"code_labels.{overlay}.txt", "")
                named = bindings(folder / f"symbol_addrs.{overlay}.txt", r" // (?:type:func )?absolute:True")
                resident = bindings(folder / "symbol_addrs.ace3.txt", "")
                self.assertTrue(linked)
                self.assertEqual(linked, named)
                if overlay == "ovl4":
                    # The simulator reads 32 KiB into scratch space beyond the overlay.
                    self.assertEqual(linked.pop("consoleMessages"),
                                     {"usa": 0x800F7108, "eur": 0x800F6748}[tag])
                for name, address in linked.items():
                    with self.subTest(tag=tag, overlay=overlay, symbol=name):
                        self.assertEqual(address, resident[self.aliases.get(name, name)])

    def test_original_resident_addresses(self):
        other = CONFIG.parent / "jpn"
        resident = bindings(other / "symbol_addrs.ace3.txt", "")
        for overlay in ("ovl1", "ovl2", "ovl3", "ovl4"):
            imports = bindings(other / f"code_labels.{overlay}.txt", "")
            self.assertTrue(imports)
            for name, address in imports.items():
                with self.subTest(overlay=overlay, symbol=name):
                    self.assertEqual(resident.get(self.aliases.get(name, name)), address)

    def test_original_menu_imports(self):
        other = CONFIG.parent / "jpn"
        # These callers still use address aliases from the reference source.
        aliases = {"func_800AD808", "func_800AF3E8", "func_800AFD08"}
        extra = {
            "ovl1": aliases | {"resetPadProfiles"},
            "ovl2": aliases | {"func_800A6748", "func_800A6ED8", "func_800A7138",
                               "func_800A79A8", "func_800ADD48"},
        }
        resident = {}
        for overlay in ("ovl1", "ovl2", "ovl3", "ovl4"):
            labels = f"code_labels.{overlay}.txt"
            imports = bindings(other / labels, "")
            for name, address in imports.items():
                self.assertEqual(resident.setdefault(name, address), address, name)
            if overlay not in extra:
                continue
            symbols = other / f"symbol_addrs.{overlay}.txt"
            self.assertEqual(imports, bindings(symbols, r"[^\n]*\babsolute:True\b"))
            # Both save packers gained a diagnostic call in Rev 1.
            shared = bindings(CONFIG / labels, "").keys() - {"printf"}
            self.assertEqual(imports.keys(), shared | extra[overlay])
            self.assertEqual(len(set(imports.values())), len(imports))
            for name, addr in shared_slots(overlay).items():
                self.assertEqual(imports[name], addr + 0x30, name)

    def test_original_overlay_layouts(self):
        # Compare local symbols separately from resident imports. The
        # console's name writer grows by 24 bytes in the first pressing.
        other = CONFIG.parent / "jpn"
        for overlay in ("ovl3", "ovl4"):
            with self.subTest(overlay=overlay):
                symbols = f"symbol_addrs.{overlay}.txt"
                labels = f"code_labels.{overlay}.txt"
                base = bindings(CONFIG / symbols, "")
                original = bindings(other / symbols, "")
                imports = bindings(other / symbols, r"[^\n]*\babsolute:True\b")
                extra = {"strlen"} if overlay == "ovl4" else set()
                self.assertEqual(imports, bindings(other / labels, ""))
                self.assertEqual(imports.keys(), bindings(CONFIG / labels, "").keys() | extra)
                self.assertEqual(original.keys(), base.keys() | extra)
                for name in base.keys() - imports.keys():
                    delta = 0x30
                    if overlay == "ovl4" and base[name] >= base["drawConsoleText"]:
                        delta += 24
                    self.assertEqual(original[name], base[name] + delta, name)
                for name, addr in shared_slots(overlay).items():
                    delta = 0x2C if name == "menuStreamTable" else 0x30
                    self.assertEqual(imports[name], addr + delta, name)

    def test_resident_slots(self):
        resident = bindings(CONFIG / "symbol_addrs.ace3.txt", "")
        for overlay in ("ovl1", "ovl2", "ovl3", "ovl4"):
            with self.subTest(overlay=overlay):
                slots = shared_slots(overlay)
                imports = bindings(CONFIG / f"symbol_addrs.{overlay}.txt",
                                   r"(?![^\n]*\btype:func\b)[^\n]*\babsolute:True\b")
                self.assertEqual(imports, slots)
                for name, address in slots.items():
                    self.assertEqual(imports.get(name), address)
                    self.assertEqual(resident.get(name), address)

    def test_resident_addresses(self):
        report = json.loads((ROOT / "progress/SLPS_020.20_rev1.json").read_text())
        resident = {f["name"]: int(f["metadata"]["virtual_address"])
                    for u in report["units"] if u["name"].startswith("ace3/")
                    for f in u["functions"]}
        for overlay in ("ovl1", "ovl2", "ovl3", "ovl4"):
            with self.subTest(overlay=overlay):
                imports = bindings(CONFIG / f"symbol_addrs.{overlay}.txt",
                                   r"[^\n]*\btype:func\b[^\n]*\babsolute:True\b")
                labels = bindings(CONFIG / f"code_labels.{overlay}.txt", "")
                self.assertTrue(imports)
                self.assertEqual(set(imports).intersection(shared_slots(overlay)), set())
                self.assertEqual(imports | shared_slots(overlay), labels)
                self.assertEqual(len(set(labels.values())), len(labels))
                # An address-based declaration can bypass the shared SDK header.
                for folder, pattern in (("src", "*.c"), ("include", "*.h")):
                    for path in (ROOT / folder / overlay).glob(pattern):
                        aliases = {int(x, 16) for x in re.findall(
                            r"\b(?:func_|D_)([0-9A-Fa-f]{8})\b", path.read_text())}
                        self.assertFalse(aliases.intersection(labels.values()), path.name)
                for name, address in imports.items():
                    self.assertEqual(resident.get(name), address, name)


if __name__ == "__main__":
    unittest.main()
