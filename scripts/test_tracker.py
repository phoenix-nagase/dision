import json
import unittest

from tracker import RAW, inventory, project


class TrackerTest(unittest.TestCase):
    def setUp(self):
        self.raw = json.loads(RAW.read_text())
        self.spans = inventory()

    def test_totals(self):
        view = project(self.raw, self.spans)
        cats = {c["id"]: c["measures"] for c in view["categories"]}
        self.assertEqual(len(set(u["name"] for u in view["units"])), len(view["units"]))
        self.assertEqual(cats["assets"]["total_data"], 741341)
        self.assertEqual(cats["assets"]["matched_data"], 0)
        self.assertEqual(cats["assets"]["total_units"], 34)
        # Three boot BSS units end before the next four-byte boundary.
        # Linker fill at 801CEB7A, 801CEBD5 and 801CEBF2 belongs to no object.
        bss = {u["name"]: part["size"] for u in self.raw["units"]
               for part in u["sections"] if part["name"] == ".bss"}
        self.assertEqual(bss["ace3/direct_ports"], 0x1E0)
        self.assertEqual(bss["main/vab_tables"], 130)
        self.assertEqual(bss["main/vab_selection"], 9)
        self.assertEqual(bss["main/voice_selection"], 26)
        # The four pairs and six triples end at 800B20D2, two bytes
        # before the first script preset. Exclude this alignment too.
        data = {u["name"]: part["size"] for u in self.raw["units"]
                for part in u["sections"] if part["name"] == ".data"}
        self.assertEqual(data["ace3/actor_shuffle"], 10)
        self.assertEqual(data["ace3/mdec_tables"], 264)
        self.assertEqual(data["ace3/mdec_ports"], 60)
        for unit in ("menu_icons", "picture_catalog", "picture_copy"):
            self.assertEqual(data["ovl2/" + unit], 1560)
        # The two CD state units end in adjacent mode and command bytes.
        # Their trailing two bytes per image are linker alignment.
        for program in ("main", "ace3"):
            self.assertEqual(data[program + "/libc2_putchar"], 8)
            self.assertEqual(data[program + "/libc2_ctype"], 144)
            self.assertEqual(data[program + "/libetc_intr"], 48)
            self.assertEqual(data[program + "/cd_state"], 30)
            self.assertEqual(bss[program + "/gpu_clear"], 36)
            self.assertEqual(bss[program + "/gpu_restore"], 16)
        # The 61 record faction indices end at 0x8010A505. The linker
        # aligns the control maps to 0x8010A508 outside either object.
        self.assertEqual(data["ovl2/record_labels"], 288 + 61)
        # The resident exit message ends at 0x80010011. Three bytes of
        # linker fill precede the next object at 0x80010014.
        rodata = {u["name"]: part["size"] for u in self.raw["units"]
                  for part in u["sections"] if part["name"] == ".rodata"}
        self.assertEqual(rodata["ace3/game_800257E8"], 17)
        self.assertEqual(cats["nonasset"]["total_data"], 488726)
        for k in ("total_code", "matched_code", "total_functions", "matched_functions",
                  "total_data", "matched_data"):
            self.assertEqual(self.raw["measures"][k], view["measures"][k])
            self.assertEqual(cats["nonasset"][k] + cats["assets"][k], view["measures"][k])
            for c in self.raw["categories"]:
                self.assertEqual(c["measures"][k], cats[c["id"]][k])
        for c in view["categories"]:
            units = [u for u in view["units"] if c["id"] in u["metadata"]["progress_categories"]]
            for k in ("total_code", "matched_code", "total_data", "matched_data", "complete_units"):
                self.assertEqual(c["measures"][k], sum(u["measures"][k] for u in units))
        self.assertFalse(any(u["name"] == "main/data/16618.data" for u in view["units"]))
        ovl = next(u for u in view["units"] if u["name"] == "ovl3/game_8011B328")
        original = next(u for u in self.raw["units"] if u["name"] == ovl["name"])
        self.assertEqual(original["measures"]["total_data"] - ovl["measures"]["total_data"], 319424)
        self.assertEqual(original["measures"]["matched_data"], ovl["measures"]["matched_data"])

    def test_initial_menu_boundaries(self):
        units = {u["name"]: u for u in project(self.raw, self.spans)["units"]}
        script = units["ovl1/assets/800DCE68"]
        self.assertEqual(script["measures"]["total_data"], 1044)
        self.assertEqual(script["measures"]["matched_data"], 0)
        self.assertEqual(units["ovl1/data/10E80.data"]["measures"]["total_data"], 12)

    def test_console_script(self):
        units = {u["name"]: u for u in project(self.raw, self.spans)["units"]}
        script = units["ovl4/assets/800D0D50"]["measures"]
        self.assertEqual(script["total_data"], 157 * 4)
        self.assertEqual(script["matched_data"], 0)
        self.assertNotIn("ovl4/data/4D68.data", units)
        self.assertIn("ovl4/console_lines", units)
        self.assertIn("ovl4/purge_names", units)

    def test_overlap(self):
        group = next(iter(self.spans.values()))
        group.append(group[0])
        with self.assertRaisesRegex(ValueError, "overlapping"):
            project(self.raw, self.spans)

    def test_missing(self):
        self.spans["missing", ".data"] = [(0, 1, 0, 1)]
        with self.assertRaisesRegex(ValueError, "missing"):
            project(self.raw, self.spans)

    def test_stale(self):
        group = next(iter(self.spans.values()))
        base, n, a, b = group[0]
        group[0] = base, n+1, a, b
        with self.assertRaisesRegex(ValueError, "stale"):
            project(self.raw, self.spans)


if __name__ == "__main__":
    unittest.main()
