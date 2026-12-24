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
