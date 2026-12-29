"""Exercise tracker splits in a section shared by C and assembly."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tracker import check_text, code_counts, inventory, project


def mixed_report():
    return {
        "categories": [{"id": "ovl1", "name": "Overlay 1"}],
        "measures": {
            "total_data": 16, "matched_data": 4,
            "total_code": 8, "matched_code": 8,
            "total_functions": 1, "matched_functions": 1,
        },
        "units": [{
            "name": "ovl1/mixed",
            "metadata": {"module_name": "ovl1", "complete": False},
            "sections": [
                {"name": ".data", "size": 4, "fuzzy_match_percent": 100},
                {"name": ".data (assembly)", "size": 12, "fuzzy_match_percent": 0},
            ],
            "functions": [{
                "name": "example", "size": 8, "fuzzy_match_percent": 100,
                "metadata": {"virtual_address": 0x2000},
            }],
        }],
    }


def ranges(*pairs):
    with TemporaryDirectory() as directory:
        path = Path(directory) / "ranges.tsv"
        path.write_text("unit\tsection\tbase\tsize\tstart\tend\n" + "".join(
            f"ovl1/mixed\t.data\t1000\t16\t{start:X}\t{end:X}\n"
            for start, end in pairs))
        return inventory(path)


class TrackerSplit(unittest.TestCase):
    def test_linked_text_gaps(self):
        bounds = (0x8000, 0x8010)
        spans = [(0x8008, 4), (0x8000, 4)]
        check_text("boot", bounds, spans, bytes(16))
        for index in (4, 15):
            image = bytearray(16)
            image[index] = 1
            with self.assertRaisesRegex(ValueError, "unreported code"):
                check_text("boot", bounds, spans, image)
        with self.assertRaisesRegex(ValueError, "overlapping"):
            check_text("boot", bounds, spans + [(0x8000, 8)])
        with self.assertRaisesRegex(ValueError, "truncated"):
            check_text("boot", bounds, spans, bytes(12))

    def test_code_ownership(self):
        report = mixed_report()
        unit = report["units"][0]
        unit["metadata"]["source_path"] = "src/international/ovl2/menu_mission_list.c"
        self.assertEqual(code_counts(report)["ovl1"], [8, 0, 0])
        del unit["metadata"]["source_path"]
        self.assertEqual(code_counts(report)["ovl1"], [0, 8, 0])
        unit["functions"][0]["fuzzy_match_percent"] = 0
        self.assertEqual(code_counts(report)["ovl1"], [0, 0, 8])

    def test_adjacent_ranges_complete_original_unit(self):
        # Reverse inventory order. The shared endpoint belongs to the second range.
        spans = ranges((0x1009, 0x1010), (0x1004, 0x1009))
        view = project(mixed_report(), spans)
        units = {u["name"]: u for u in view["units"]}
        self.assertEqual({name: u["measures"]["total_data"] for name, u in units.items()},
                         {"ovl1/mixed": 4, "ovl1/assets/00001004": 5, "ovl1/assets/00001009": 7})
        original = units["ovl1/mixed"]
        self.assertTrue(original["metadata"]["complete"])
        self.assertEqual(original["sections"], mixed_report()["units"][0]["sections"][:1])
        self.assertEqual(view["measures"]["complete_units"], 1)
        self.assertEqual(view["measures"]["complete_code"], 8)
        self.assertEqual(view["measures"]["complete_data"], 4)
        self.assertEqual(view["measures"]["matched_data_percent"], 25)

    def test_gap_keeps_unit_incomplete(self):
        view = project(mixed_report(), ranges((0x1004, 0x1008), (0x100B, 0x1010)))
        cats = {c["id"]: c["measures"] for c in view["categories"]}
        self.assertEqual(cats["assets"]["total_data"], 9)
        self.assertEqual(cats["assets"]["matched_data"], 0)
        self.assertEqual(cats["nonasset"]["total_data"], 7)
        self.assertEqual(cats["nonasset"]["matched_data"], 4)
        self.assertEqual(cats["nonasset"]["matched_code"], 8)
        self.assertEqual(cats["nonasset"]["complete_code"], 0)
        self.assertEqual(view["measures"]["complete_units"], 0)

    def test_cannot_consume_matched_bytes(self):
        # Both ranges fit the section but together exceed its 12 unmatched bytes.
        with self.assertRaisesRegex(ValueError, "exceed unmatched bytes"):
            project(mixed_report(), ranges((0x1003, 0x1008), (0x1008, 0x1010)))

    def test_invalid_inventory_bounds(self):
        for start, end in ((0xFFF, 0x1004), (0x1004, 0x1011),
                           (0x1004, 0x1004), (0x1005, 0x1004)):
            with self.subTest(start=start, end=end):
                with self.assertRaisesRegex(ValueError, "outside section"):
                    ranges((start, end))

    def test_inconsistent_raw_counts(self):
        for key in mixed_report()["measures"]:
            with self.subTest(key=key):
                raw = mixed_report()
                raw["measures"][key] += 1
                with self.assertRaisesRegex(ValueError, f"disagree on {key}"):
                    project(raw, ranges((0x1004, 0x1010)))


if __name__ == "__main__":
    unittest.main()
