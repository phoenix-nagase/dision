"""Cross-check overlay imports against the committed resident function map."""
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


class OverlayImports(unittest.TestCase):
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
                self.assertEqual(imports, labels)
                for name, address in imports.items():
                    self.assertEqual(resident.get(name), address, name)


if __name__ == "__main__":
    unittest.main()
