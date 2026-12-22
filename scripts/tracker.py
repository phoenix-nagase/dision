"""Partition the full jpn1 report into native objdiff progress categories."""
import csv
import json
from collections import defaultdict
from functools import reduce
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from objdiff_report import add, measures, report as build_report

RAW = ROOT / "progress/SLPS_020.20_rev1.json"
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


if __name__ == "__main__":
    live = sys.argv[1:] == ["--live"]
    raw = build_report("jpn1") if live else json.loads(RAW.read_text())
    result = project(raw, inventory())
    m = result["measures"]
    print(f'Code {m["matched_code"]}/{m["total_code"]} ({m["matched_code_percent"]:.2f}%)')
    print(f'All data {m["matched_data"]}/{m["total_data"]} ({m["matched_data_percent"]:.2f}%)')
    for c in result["categories"]:
        if c["id"] in ("assets", "nonasset"):
            data = c["measures"]
            print(f'{c["name"]} (data) {data["matched_data"]}/{data["total_data"]} '
                  f'({data["matched_data_percent"]:.2f}%)')
    if not live and len(sys.argv) == 2:
        dest = Path(sys.argv[1])
        if dest.resolve() == RAW.resolve():
            raise SystemExit("keep the raw report intact")
        dest.write_text(json.dumps(result, indent=0) + "\n")
