import csv
import hashlib
import json
import re
import struct
from tempfile import TemporaryDirectory
from pathlib import Path
import unittest

from check_images import check_images, fingerprints
from credits_text import ROWS, fields
from tracker import RAW, REPORTS, code_counts, inventory, project, selected_report
from project import load
from ac3disc import RELEASES, unpack_psy


class InternationalDiscTest(unittest.TestCase):
    def test_credit_fields(self):
        # Embedded quotes, a backslash and high bytes must survive preprocessing.
        label = bytes([34, 92, 255, 0]) + bytes(range(60))
        src = bytes(4) + label + bytes(4)
        rows = list(fields(src * 2, 0, 2))
        self.assertEqual(rows[1::2], ["DISC_TEXT(0);", "DISC_TEXT(1);"])
        for row in rows[::2]:
            escaped = re.findall(r"\\([0-7]{3})", row)
            self.assertEqual(bytes(int(n, 8) for n in escaped), label)
        for invalid in (src[:67], bytes([1]) * 72):
            with self.assertRaises(ValueError):
                list(fields(invalid, 0, 1))

    def test_international_assets(self):
        for tag, (offset, rows) in ROWS.items():
            with self.subTest(region=tag):
                root = RAW.parents[1] / "config" / tag
                assets = inventory(root / "assets.tsv")
                intervals = {}
                for (unit, section), spans in assets.items():
                    module = unit.split("/")[0]
                    for base, size, lo, hi in spans:
                        intervals.setdefault(module, []).append((lo, hi))
                for spans in intervals.values():
                    spans.sort()
                    self.assertTrue(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])))
                addr = int(re.search(r"creditsRows = (0x[0-9A-Fa-f]+);",
                                     (root / "symbol_addrs.ovl3.txt").read_text())[1], 16)
                self.assertEqual(addr, (0x800CA908 if tag == "usa" else 0x800C9DC0) + offset)
                self.assertEqual(assets["ovl3/credits_table", ".data"], [
                    (addr, 72 * rows, addr + 72 * i + 4, addr + 72 * i + 68)
                    for i in range(rows)
                ])

    def test_international_retained_assembly(self):
        root = RAW.parents[1] / 'config'
        for tag in ('usa', 'eur'):
            retained = {unit['name']: unit['functions'] for unit in selected_report(tag)['units']
                        if unit['name'].endswith('/asm')}
            self.assertEqual(set(retained), {'main/asm', 'ace3/asm', 'aux/asm'})
            for prog, counts in (('main', (30, 808)), ('ace3', (104, 9688)), ('aux', (17, 652))):
                with self.subTest(tag=tag, prog=prog):
                    config = root / tag
                    table = 'symbol_addrs.txt' if prog == 'main' else f'symbol_addrs.{prog}.txt'
                    symbols = {name: int(address, 16) for name, address in re.findall(
                        r'^(\w+) = (0x[0-9A-Fa-f]+);.*type:func', (config / table).read_text(), re.M)}
                    with (config / f'hasm.{prog}.tsv').open() as stream:
                        spans = list(csv.DictReader(stream, delimiter='\t'))
                    end = total = 0
                    for row in spans:
                        address, size = int(row['address'], 16), int(row['size'])
                        self.assertEqual(symbols[row['name']], address)
                        self.assertGreaterEqual(address, end)
                        self.assertGreater(size, 0)
                        self.assertEqual((address | size) % 4, 0)
                        self.assertTrue(row['evidence'].strip())
                        end = address + size
                        total += size
                    self.assertEqual((len(spans), total), counts)
                    self.assertCountEqual(
                        [(f["name"], f["metadata"]["virtual_address"], f["size"])
                         for f in retained[prog + "/asm"] if f["fuzzy_match_percent"] == 100],
                        [(row["name"], int(row["address"], 16), int(row["size"])) for row in spans])

    @staticmethod
    def packed(stream, image):
        # Synthetic EXEC with a valid checksum, including alignment bytes.
        data = bytearray(0x5C) + stream
        length = len(data)
        data.extend(bytes(-length % 4))
        data[:4] = b"PS-Y"
        struct.pack_into("<4I", data, 8, 0x80010000 + len(image), length, len(image), 0x5C)
        struct.pack_into("<4I", data, 0x1C, 0x80010004, 0, 0x80010000, len(image))
        struct.pack_into("<I", data, 0x58, sum(struct.unpack("<512I", image)) & 0xFFFFFFFF)
        checksum = -sum(x for x, in struct.iter_unpack("<I", data))
        struct.pack_into("<I", data, 4, checksum & 0xFFFFFFFF)
        return data

    def test_release(self):
        game = load()
        for tag, boot in (("usa", "SLUS_009.72"), ("eur", "SCES_020.66")):
            with self.subTest(tag=tag):
                self.assertEqual(game.release_of(boot, "19991209"), tag)
                release = game.release(tag)
                self.assertEqual(release.volume_id, "ACE3ES")
                self.assertEqual(release.files, ("ACE.BIN", "ACE.EXE", "ACE.BPH", "ACE.BPB"))
                self.assertIn("REGION_INTERNATIONAL", release.macros)
                self.assertEqual(set(RELEASES[tag]["overlays"].values()), set(range(1, 6)))
                programs = {"ace3", "aux", *RELEASES[tag]["overlays"]}
                self.assertEqual(set(fingerprints(tag)), {boot, "main.text", "ACE.BIN", "ACE.EXE"} |
                                 {p + ext for p in programs for ext in (".text", ".exe")})
                self.assertEqual({p.name for p in game.region_programs(tag)}, {"main", *programs})
                self.assertIn("src/international/boot.c", game.region_sources("main", tag))
                self.assertIn("src/libc2_memchr.c", game.region_sources("main", tag))
                self.assertEqual(REPORTS[tag].name, boot + ".json")
        for tag in ("jpn1", "jpn"):
            self.assertEqual(len(list(game.region_programs(tag))), 6)

    def test_regional_layouts(self):
        from batch import subsegments
        game = load()
        for tag in ("usa", "eur"):
            for prog in game.region_programs(tag):
                with self.subTest(tag=tag, program=prog.name):
                    root = Path(__file__).resolve().parents[1]
                    cfg = (root / "config" / tag / prog.yaml).read_text().splitlines()
                    self.assertIn(f"  build_path: build/{tag}", cfg)
                    self.assertIn(f"    vram: 0x{prog.load:08X}", cfg)
                    rows = subsegments(prog.name, tag)
                    start = next(a for a, k, _ in rows if k in ("c", "asm", "hasm"))
                    end = next(a for a, k, _ in rows if k in ("data", ".data"))
                    self.assertEqual(prog.text, (start, end))
                    owners = {Path(f).stem for f in game.region_sources(prog.name, tag)}
                    # Some files supply only data, such as the controller tables.
                    selected = [name for _, k, name in rows if k in ("c", ".rodata", ".data")]
                    # A cleared owner may have no loaded section. These
                    # rows use explicit VRAM and share a single file offset.
                    for line in cfg:
                        match = re.search(r"type: \.(?:s?bss|sdata), .*?name: ([\w/]+)", line)
                        if match:
                            selected.append(Path(match[1]).name)
                    self.assertEqual(owners, set(selected))
                    for addr, kind, name in rows:
                        if kind in (".rodata", ".data"):
                            if kind == ".rodata":
                                self.assertLess(addr, start)
                            else:
                                self.assertGreaterEqual(addr, end)

    def test_overlapping_copies(self):
        # Five distance bits. One literal, then copy 2047 bytes at distance one.
        stream = bytes.fromhex("05 05 41 ff e1 00")
        image = b"A" * 2048
        exe = unpack_psy(self.packed(stream, image))
        self.assertEqual(exe[:8], b"PS-X EXE")
        self.assertEqual(struct.unpack_from("<4I", exe, 16), (0x80010004, 0, 0x80010000, 2048))
        self.assertEqual(struct.unpack_from("<I", exe, 0x30), (0x801FFFF0,))
        self.assertEqual(exe[2048:], image)
        european = unpack_psy(self.packed(stream, image), "SCES")
        self.assertIn(b"Europe", european[:2048])
        self.assertEqual(european[2048:], image)

    def test_zero_fields_and_group_boundary(self):
        # One literal and three copies. After the initial 64 bytes,
        # a zero pair selects the maximum run (1024) and distance (64).
        stream = bytes.fromhex("06 01 11 41 0f c1 00 00 f0 00 00")
        self.assertEqual(unpack_psy(self.packed(stream, b"A" * 2048))[2048:], b"A" * 2048)

    def test_reject_bad_streams(self):
        image = b"A" * 2048
        for broken in ("05 02 00 01 00", "05 05 41 00 01 00", "05 05 41 ff",
                       "05 05 41 ff e1", "05 05 41 ff e1 00 00", "10 00", "05 00"):
            with self.subTest(broken=broken), self.assertRaises(ValueError):
                unpack_psy(self.packed(bytes.fromhex(broken), image))
        stream = bytes.fromhex("05 05 41 ff e1 00")
        with self.assertRaisesRegex(ValueError, "image length or checksum"):
            unpack_psy(self.packed(stream, bytes(2048)))
        damaged = self.packed(stream, image)
        damaged[4] ^= 1
        with self.assertRaisesRegex(ValueError, "file checksum"):
            unpack_psy(damaged)
        with self.assertRaises(ValueError):
            unpack_psy(damaged[:20])


class TrackerTest(unittest.TestCase):
    def setUp(self):
        self.raw = json.loads(RAW.read_text())
        self.spans = inventory()

    def test_recomp_manifest(self):
        game = load()
        manifest = json.loads((RAW.parents[1] / ".recomp.json").read_text(encoding="utf-8"))
        self.assertEqual(manifest["game"], game.name)
        self.assertEqual((manifest["system"], manifest["type"]), ("PS1", "decomp"))
        # Both Japanese discs have the same boot filename. Keep Rev 1 first.
        originals = manifest["original"]
        self.assertEqual([disc["serial"] for disc in originals], [
            game.release(tag).boot.replace("_", "-").replace(".", "") for tag in REPORTS
        ])
        self.assertEqual([disc.get("revision") for disc in originals[:2]], ["Rev 1", "Original"])

    def test_reference_layout(self):
        # Sorted (address, size) pairs from the verified jpn1 code milestone.
        # Ignore names, unit layout and whether an entry is C or assembly.
        expected = {
            "main": "e33abab5d89afbab20a304db383d466bbdabc8240aefaf804ab9e58a851779f2",
            "ace3": "5ee91488474327d354eaff1bd93f343885931fcb6deb8d792500c8a59b0bf9f8",
            "ovl1": "ba0fee9e981b039dbe4dd9ef236d709957f07fc800e56acad348bbca5c0eeeeb",
            "ovl2": "b33d31ade4b3b1b81c3db02ef70f1d46704c07e376185fbb7bb8f568b0d092a7",
            "ovl3": "b897aae2bc60c8821401394eadc7d2457b88c550f0c5f74c556e32ac35d98f75",
            "ovl4": "4c707d18a805ea6f39a008ed0a902744bd24cdc60be854ceaab7367fb86ec345",
        }
        self.check_layout(self.raw, expected)

    def test_original_layout(self):
        # The original uses a different text end in five programs.
        self.check_layout(selected_report("jpn"), {
            "main": "e33abab5d89afbab20a304db383d466bbdabc8240aefaf804ab9e58a851779f2",
            "ace3": "a9c0bcc2d66a1cc0a01fb739ea418fdbc10c81e1236d4183aa04e5e3ddd7f8c8",
            "ovl1": "a84194673222d2291db59ae8d5e3ed248da35541046c3b0e48de1c8f35cb4bc2",
            "ovl2": "f87167f09398ec17a8c64e262f067372a02a6cdd88b555cb2f4b3a03377f4c88",
            "ovl3": "b5b89944ef8e50aaf9f4a23194647661393a684bb192cc79cfcba8972b91abc8",
            "ovl4": "c0e58f1b2f40e9be1fd6878a832d6d1892501e50553632881b69728ef5e4ff1d",
        })

    def test_international_reports(self):
        # Individual linked programs share overlay addresses. Check each separately.
        for tag, entries, code, data, assets in (
            ("usa", 2912, 910848, 412151, 632730),
            ("eur", 2906, 904660, 412436, 632177),
        ):
            with self.subTest(region=tag):
                report = selected_report(tag)
                totals = report["measures"]
                self.assertEqual(totals["total_functions"], entries)
                self.assertEqual(totals["matched_functions"], entries)
                self.assertEqual(totals["total_code"], code)
                self.assertEqual(list(map(sum, zip(*code_counts(report).values()))),
                                 [code - 11148, 11148, 0])
                cats = {c["id"]: c["measures"] for c in report["categories"]}
                self.assertEqual(cats["assets"]["total_data"], assets)
                self.assertEqual(cats["assets"]["matched_data"], 0)
                self.assertEqual(cats["nonasset"]["total_data"], data)
                self.assertEqual(cats["nonasset"]["matched_data"], totals["matched_data"])
                self.assertEqual(totals["total_data"], data + assets)
                self.assertEqual(len({u["name"] for u in report["units"]}), len(report["units"]))

    def test_international_layouts(self):
        self.check_layout(selected_report("usa"), {
            "main": "8d730caed0400816d516993023990046451b3d945079f621eb314c1aa696e19e",
            "ace3": "47889fc3f373627387da60f36101e6581b24330ddf5cba974c4b5811fd1bb478",
            "ovl1": "9ad2c55505d021fd44f2ddbf08fe7cc9de4f7abca785880a2b932db5bc5bd5b5",
            "ovl2": "e3bfc808a21b0c3c75e04765ddcb7dbcfa5476e2ed151363fa3b38ee2ff44f40",
            "ovl3": "51b3dbc5a7ec5f35efe01a133b203fbd255fc3508b8a986b9ac70a17e14782f5",
            "ovl4": "8434b280d2479ba275a5a482475695a436534ca74cec4738272446bc8c2275ba",
            "aux": "44ec370421fa788a1ec0cd6cd8e1f5a1005478ddcb2b9812c0223e5708191733",
            "ovl5": "3c65ee86a1a8ff5e08e055e555901ceebc6871c5348dad8c85eeee464154b1af",
        })
        self.check_layout(selected_report("eur"), {
            "main": "81d7b1868f087966ac2fab2b8bd9e6827137c33ca7f984f1bbf88dd18a8c672d",
            "ace3": "003a2a342bb7d037db626240f23faa48e66f161be62375c219b9754d5c6aa675",
            "ovl1": "46c09fdf9bf6be990af56068b074781cbce8423f4c307e8511f4075165d9d5d6",
            "ovl2": "17791982f98b036d9bdc1078ee07a192fa50b22c7a164b84aafeaa17665bf0a8",
            "ovl3": "134e4c5ae03431e0e7eac0669a877ec02a758ee4c4989a02a345e9bb67c7ef5e",
            "ovl4": "dc58c9cc3155a14cc723f7382032189516dca9f2b46f43e7a8d35b10ab3d319b",
            "aux": "d1429c5eb4ad008c1eea85ea22e7d6d24761f790dd91349bc53b42fd9ce56f75",
            "ovl5": "070a6d160c68c8b933f751648aa4ed345428b3ed0275e727e99ca9d5243c0c1c",
        })

    def check_layout(self, report, expected):
        for prog, digest in expected.items():
            with self.subTest(program=prog):
                spans = sorted((f["metadata"]["virtual_address"], f["size"])
                               for u in report["units"] if u["metadata"]["module_name"] == prog
                               for f in u["functions"])
                data = b"".join(struct.pack("<II", *span) for span in spans)
                self.assertEqual(hashlib.sha256(data).hexdigest(), digest)

    def test_reference_images(self):
        names = {"main.text", "SLPS_020.20"}
        names.update(p + ext for p in ("ace3", "ovl1", "ovl2", "ovl3", "ovl4")
                     for ext in (".text", ".exe"))
        self.assertEqual(set(fingerprints("jpn1")), names)
        with TemporaryDirectory() as folder:
            root = Path(folder)
            blob = root / "main.text"
            expected = {blob.name: hashlib.sha256(b"verified").hexdigest()}
            with self.assertRaises(FileNotFoundError):
                check_images(root, expected)
            blob.write_bytes(b"verified")
            check_images(root, expected)
            blob.write_bytes(b"different")
            with self.assertRaisesRegex(ValueError, "main.text"):
                check_images(root, expected)

    def test_japanese_releases(self):
        game = load()
        boot = "SLPS_020.20"
        self.assertEqual(game.release_of(boot, "19990520120000"), "jpn")
        self.assertEqual(game.release_of(boot, "19990527"), "jpn1")
        self.assertIsNone(game.release_of(boot, "19990526"))
        self.assertIsNone(game.release_of(boot))
        original, rev1 = fingerprints("jpn"), fingerprints("jpn1")
        self.assertEqual(original.keys(), rev1.keys())
        self.assertEqual({k for k in original if original[k] == rev1[k]},
                         {"main.text", boot})
        self.assertEqual(RELEASES["jpn"]["overlays"], RELEASES["jpn1"]["overlays"])
        self.assertEqual(RELEASES["jpn"]["slot"], 0x800CC018)
        self.assertEqual(RELEASES["jpn"]["gp"], 0x800BCBA0)

    def test_original_counts(self):
        self.assertEqual(REPORTS["jpn"].name, "SLPS_020.20.json")
        self.assertEqual(REPORTS["jpn1"].name, "SLPS_020.20_rev1.json")
        original = selected_report("jpn")
        cats = {c["id"]: c["measures"] for c in original["categories"]}
        self.assertEqual(cats["assets"]["total_data"], 753506)
        self.assertEqual(cats["assets"]["matched_data"], 0)
        self.assertEqual(cats["assets"]["total_units"], 73)
        self.assertEqual(cats["nonasset"]["total_data"], 476559)
        self.assertGreaterEqual(cats["nonasset"]["matched_data"], 474169)
        self.assertEqual(len({u["name"] for u in original["units"]}), len(original["units"]))
        with self.assertRaises(ValueError):
            project(self.raw, inventory(RAW.parents[1] / "config/jpn/assets.tsv"))

    def test_retained_code(self):
        self.check_retained("jpn1", self.raw, 0, 967616)
        self.check_retained("jpn", selected_report("jpn"), -12, 967780)

    def check_retained(self, region, report, sdk_delta, c_bytes):
        self.assertEqual(list(map(sum, zip(*code_counts(report).values()))),
                         [c_bytes, 10304, 0])
        # Keep the C and retained assembly counts independent of the badge.
        reviewed = set()
        for prog in ('main', 'ace3'):
            with (RAW.parents[1] / 'config' / region / f'hasm.{prog}.tsv').open() as stream:
                for row in csv.DictReader(stream, delimiter='\t'):
                    self.assertTrue(row['evidence'].strip())
                    span = (prog, row['name'], int(row['address'], 0), int(row['size']))
                    self.assertNotIn(span, reviewed)
                    reviewed.add(span)
        units = report['units']
        def identity(u, f):
            return (u['metadata']['module_name'], f['name'],
                    f['metadata']['virtual_address'], f['size'])
        standalone = {identity(u, f) for u in units if u['name'].endswith('/asm')
                      for f in u['functions'] if f['fuzzy_match_percent'] == 100}
        self.assertEqual(standalone, reviewed)
        self.assertEqual((len(reviewed), sum(r[3] for r in reviewed)), (128, 8648))
        retained = {
            ('main', 'setjmp', 0x8012D068, 60), ('main', 'longjmp', 0x8012D0A4, 60),
            ('ace3', 'setjmp', 0x800AF248, 60), ('ace3', 'longjmp', 0x800AF284, 60),
            ('ace3', '_ExitCard', 0x800AD788, 112),
            ('ace3', 'RotMatrix', 0x800A7488, 652), ('ace3', 'RotMatrixYXZ', 0x800A7718, 652),
        }
        retained = {(prog, name, addr + (sdk_delta if prog == "ace3" else 0), size)
                    for prog, name, addr, size in retained}
        matched = {identity(u, f) for u in units for f in u['functions']
                   if f['fuzzy_match_percent'] == 100}
        self.assertTrue(retained <= matched)
        c = matched - reviewed - retained
        self.assertEqual((len(c), sum(r[3] for r in c)), (2914, c_bytes))
        m = report['measures']
        self.assertEqual((len(matched), sum(r[3] for r in matched)),
                         (m['matched_functions'], m['matched_code']))
        self.assertEqual((m['total_functions'], m['total_code']), (3049, c_bytes + 10304))

    def test_japanese_panel_layout(self):
        # The two pressings share function order but have different text extents.
        order = ("panel_choices", "control_pages", "control_bindings", "control_calibration",
                 "panel_options", "audio_meter", "panel_flow", "draw_scripts", "menu_grid",
                 "account_records", "card_io", "menu_viewer", "save_menu")
        names = []
        for raw, start, end in ((self.raw, 0x800D2568, 0x800EBD48),
                                (selected_report("jpn"), 0x800D257C, 0x800EBD90)):
            units = {u["name"]: u for u in raw["units"]}
            functions = []
            addr = start
            for name in order:
                unit = units["ovl2/" + name]
                self.assertEqual(unit["metadata"]["source_path"], f"src/ovl2/{name}.c")
                self.assertTrue(unit["functions"])
                for f in unit["functions"]:
                    self.assertEqual(f["metadata"]["virtual_address"], addr, f["name"])
                    addr += f["size"]
                    functions.append(f["name"])
            self.assertEqual(addr, end)
            self.assertEqual(len(functions), 278)
            names.append(functions)
        self.assertEqual(names[0], names[1])

    def test_voice_cleanup_storage(self):
        unit, = (u for u in self.raw["units"] if u["name"] == "main/voice_cleanup")
        sizes = {s["name"]: s["size"] for s in unit["sections"]}
        self.assertEqual(sizes[".bss"], 1)
        self.assertEqual(sizes[".bss (assembly)"], 7)

    def test_totals(self):
        view = project(self.raw, self.spans)
        cats = {c["id"]: c["measures"] for c in view["categories"]}
        self.assertEqual(len(set(u["name"] for u in view["units"])), len(view["units"]))
        self.assertEqual(cats["nonasset"]["total_data"], 476551)
        self.assertGreaterEqual(cats["nonasset"]["matched_data"], 474169)
        self.assertEqual(cats["assets"]["total_data"], 753506)
        self.assertEqual(cats["assets"]["matched_data"], 0)
        self.assertEqual(cats["assets"]["total_units"], 73)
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
        self.assertEqual(rodata["ace3/resident_startup"], 17)
        # Three bytes of linker fill follow each CD fallback and two
        # follow each SDK notice. Neither object owns that alignment.
        for program in ("main", "ace3"):
            self.assertEqual(rodata[program + "/cd_fallback"], 5)
            self.assertEqual(data[program + "/psyq_notice"], 86)
        for index in range(1, 5):
            self.assertEqual(rodata[f"ovl{index}/overlay_tag"], 4)
        self.assertEqual(cats["nonasset"]["total_data"], 476551)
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
        ovl = next(u for u in view["units"] if u["name"] == "ovl3/credits_images")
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

    def test_text_boundaries(self):
        view = project(self.raw, self.spans)
        units = {u["name"]: u for u in view["units"]}

        def sections(unit):
            return {s["name"]: s["size"] for s in units[unit]["sections"]}

        # The last title label ends three bytes before the next object.
        self.assertEqual(units["ovl1/assets/800CBFEC"]["measures"]["total_data"], 24)
        title = units["ovl1/assets/800CC004"]["measures"]
        self.assertEqual((title["total_data"], title["matched_data"]), (5, 0))
        # All copies of the initial name occupy complete aligned slots.
        # The sample player's format templates stay in C between the captions.
        for program, start, size in (("ovl1", "800CC4BC", 8), ("ovl2", "800CCD6C", 8),
                                     ("ovl4", "800CD6FC", 8),
                                     ("ovl4", "800CC0FC", 88), ("ovl4", "800CC1A8", 16),
                                     ("ovl1", "800CC5B0", 40), ("ace3", "80024548", 36)):
            asset = units[f"{program}/assets/{start}"]["measures"]
            self.assertEqual((asset["total_data"], asset["matched_data"]), (size, 0))
        # Five short titles and the blinking marker precede the next C
        # object in small data. The other titles share a read-only pool.
        for start, size in (("80023638", 812), ("800BCBE4", 40), ("800BCC0C", 4)):
            asset = units[f"ace3/assets/{start}"]["measures"]
            self.assertEqual((asset["total_data"], asset["matched_data"]), (size, 0))
        # A rating at the head of a mixed pool ends before two unexplained
        # bytes and 40 identifiers. Separate captions have nonzero tails.
        for start, size in (("800CD230", 19), ("800CD66C", 9), ("800CD688", 7)):
            asset = units[f"ovl2/assets/{start}"]["measures"]
            self.assertEqual((asset["total_data"], asset["matched_data"]), (size, 0))
        self.assertEqual(sections("ovl2/mission_results")[".rodata (assembly)"], 321)
        self.assertEqual(sections("ovl2/stat_panel")[".rodata (assembly)"], 3)
        self.assertEqual(sections("ovl2/menu_loading")[".rodata (assembly)"], 1)
        self.assertEqual(sections("ovl2/card_io")[".rodata (assembly)"], 12)
        self.assertEqual(sections("ovl2/menu_viewer")[".rodata (assembly)"], 28)
        # C directories retain their own credit, including aliases and nulls.
        for unit in ("ace3/mission_tables", "ovl2/debrief_labels", "ovl2/menu_bg_names",
                     "ovl4/console_lines", "ovl4/purge_names"):
            m = units[unit]["measures"]
            self.assertGreater(m["total_data"], 0)
            self.assertEqual(m["matched_data"], m["total_data"])
        self.assertEqual(sections("ovl4/console_audio")[".data"], 34 * (12 + 4))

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
