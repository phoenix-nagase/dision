"""Partition the selected release report into native objdiff progress categories."""
import argparse
import csv
import json
from collections import defaultdict
from functools import reduce
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from objdiff_report import HASM, P, add, measures, report as build_report

REPORTS = {tag: ROOT / "progress" / (P.release(tag).version + ".json")
           for tag in ("jpn1", "jpn")}
RAW = REPORTS["jpn1"]
ASSETS = ROOT / "config/jpn1/assets.tsv"


def inventory(path=ASSETS):
    spans = defaultdict(list)
    with path.open() as f:
        for row in csv.DictReader(f, delimiter="\t"):
            key = row["unit"], row["section"]
            base, a, b = (int(row[k], 16) for k in ("base", "start", "end"))
            size = int(row["size"])
            if not base <= a < b <= base + size:
                raise ValueError(f"asset outside section {key}")
            spans[key].append((base, size, a, b))
    return spans


def project(report, spans):
    """Split embedded payloads into distinct units under their original program."""
    pending = dict(spans)
    categories = [{"id": c["id"], "name": "Overlay " + c["id"][3:] if
                   c["id"].startswith("ovl") else c["name"]} for c in report["categories"]]
    categories.extend([{"id": "nonasset", "name": "Code and non-asset data"},
                       {"id": "assets", "name": "Embedded assets"}])
    units = []
    for unit in report["units"]:
        name = unit["name"]
        sections = unit["sections"]
        prog = unit["metadata"]["module_name"]
        kept = []
        for part in sections:
            key = name, part["name"].split()[0]
            size = part["size"]
            if key in pending and part["fuzzy_match_percent"] == 0:
                ranges = sorted(pending.pop(key))
                extent = sum(p["size"] for p in sections if p["name"].split()[0] == key[1])
                base = last = ranges[0][0]
                for start, length, a, b in ranges:
                    if (start, length) != (base, extent) or not last <= a < b <= base + extent:
                        raise ValueError(f"stale or overlapping asset ranges {key}")
                    size -= b - a
                    units.append({
                        "name": f"{prog}/assets/{a:08X}",
                        "measures": measures([], [(key[1], b-a, False)]),
                        "functions": [],
                        "sections": [{"name": key[1], "size": b-a, "fuzzy_match_percent": 0.0}],
                        "metadata": {"complete": False, "module_name": prog,
                                     "auto_generated": True,
                                     "progress_categories": [prog, "assets"]},
                    })
                    last = b
                if size < 0:
                    raise ValueError(f"assets exceed unmatched bytes {key}")
            if size:
                kept.append(dict(part, size=size))
        funcs = unit["functions"]
        if not kept and not funcs:
            continue
        m = measures([(f["name"], f["metadata"]["virtual_address"], f["size"],
                       f["fuzzy_match_percent"] == 100) for f in funcs],
                     [(p["name"], p["size"], p["fuzzy_match_percent"] == 100) for p in kept])
        meta = dict(unit["metadata"], complete=bool(m["complete_units"]))
        meta["progress_categories"] = [prog, "nonasset"]
        units.append(dict(unit, sections=kept, measures=m, metadata=meta))
    if pending:
        raise ValueError(f"missing unmatched sections {list(pending)}")
    # Each unit has a program and a kind. Count it only once in All.
    groups = defaultdict(list)
    for u in units:
        for category in u["metadata"]["progress_categories"]:
            groups[category].append(u["measures"])
    for c in categories:
        c["measures"] = reduce(add, groups[c["id"]])
    total = reduce(add, (u["measures"] for u in units))
    before = report["measures"]
    for key in ("total_data", "matched_data", "total_code", "matched_code",
                "total_functions", "matched_functions"):
        if total[key] != before[key]:
            raise ValueError(f"tracker and raw report disagree on {key}")
    return dict(report, units=units, categories=categories, measures=total)


def check_text(name, bounds, spans, image=None):
    """Offsets are relative to the start of the text section, not the image."""
    start, end = bounds
    if image is not None and len(image) != end - start:
        raise ValueError(f"truncated text in {name}")
    cursor = start
    for addr, size in sorted(spans):
        if not start <= addr < addr + size <= end:
            raise ValueError(f"function outside text range in {name}")
        if addr < cursor:
            raise ValueError(f"overlapping functions in {name} at {addr:#x}")
        if image is not None and any(image[cursor-start:addr-start]):
            raise ValueError(f"unreported code in {name} before {addr:#x}")
        cursor = addr + size
    if image is not None and any(image[cursor-start:]):
        raise ValueError(f"unreported code at end of {name}")


def code_counts(report):
    """Count linked entries by owner, including C from shared .inc files."""
    counts = {c["id"]: [0, 0, 0] for c in report["categories"]
              if c["id"] not in ("assets", "nonasset")}
    for unit in report["units"]:
        if not unit["functions"]:
            continue
        meta = unit["metadata"]
        source = meta.get("source_path")
        retained = set(HASM.findall((ROOT / source).read_text())) if source else set()
        row = counts[meta["module_name"]]
        for f in unit["functions"]:
            if f["fuzzy_match_percent"] != 100:
                row[2] += f["size"]
            elif not source or f["name"] in retained:
                row[1] += f["size"]
            else:
                row[0] += f["size"]
    return counts


def selected_report(region, live=False):
    if not live and region not in REPORTS:
        raise ValueError(f"{region} requires --live and a linked build")
    raw = build_report(region) if live else json.loads(REPORTS[region].read_text())
    programs = {p.name: p for p in P.region_programs(region)}
    if {c["id"] for c in raw["categories"]} != set(programs):
        raise ValueError(f"incomplete program set for {region}")
    spans = {name: [] for name in programs}
    for unit in raw["units"]:
        spans[unit["metadata"]["module_name"]].extend(
            (f["metadata"]["virtual_address"], f["size"]) for f in unit["functions"])
    for name, prog in programs.items():
        text = None
        if live:
            image = (ROOT / "build" / region / (name + ".text")).read_bytes()
            start, end = prog.text
            text = image[start - prog.load:end - prog.load]
        check_text(name, prog.text, spans[name], text)
    return project(raw, inventory(ROOT / "config" / region / "assets.tsv"))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group()
    source.add_argument("--region", choices=(*REPORTS, "usa", "eur"), default="jpn1")
    versions = {P.release(tag).version: tag for tag in REPORTS}
    source.add_argument("--version", choices=versions, help="select the CI upload by version")
    parser.add_argument("--live", action="store_true", help="read the linked build")
    parser.add_argument("--by-program", action="store_true", help="show the code byte breakdown")
    parser.add_argument("output", nargs="?", type=Path)
    args = parser.parse_args()
    region = versions[args.version] if args.version else args.region
    if not args.live and region not in REPORTS:
        parser.error(f"{region} requires --live and a linked build")
    result = selected_report(region, args.live)
    print(f"{P.release(region).version} ({region})")
    if args.by_program:
        counts = code_counts(result)
        print(f'{"Program":8} {"C bytes":>10} {"Retained":>10} {"Unmatched":>10}')
        for name, (code, kept, left) in counts.items():
            print(f"{name:8} {code:10,d} {kept:10,d} {left:10,d}")
        code, kept, left = map(sum, zip(*counts.values()))
        print(f'{"Total":8} {code:10,d} {kept:10,d} {left:10,d}')
    m = result["measures"]
    print(f'Code {m["matched_code"]}/{m["total_code"]} ({m["matched_code_percent"]:.2f}%)')
    print(f'All data {m["matched_data"]}/{m["total_data"]} ({m["matched_data_percent"]:.2f}%)')
    for c in result["categories"]:
        if c["id"] in ("assets", "nonasset"):
            data = c["measures"]
            print(f'{c["name"]} (data) {data["matched_data"]}/{data["total_data"]} '
                  f'({data["matched_data_percent"]:.2f}%)')
    if args.output:
        if args.output.resolve() in REPORTS.values():
            raise SystemExit("keep the raw reports intact")
        args.output.write_text(json.dumps(result, indent=0) + "\n")


if __name__ == "__main__":
    main()
