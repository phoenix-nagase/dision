"""Project the full jpn1 report onto code and non-asset data for trackers."""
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
    """Remove only validated unmatched spans. Preserve the input report."""
    pending = dict(spans)
    groups = defaultdict(list)
    units = []
    for unit in report["units"]:
        name = unit["name"]
        sections = unit["sections"]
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
        groups[meta["module_name"]].append(m)
        units.append(dict(unit, sections=kept, measures=m, metadata=meta))
    if pending:
        raise ValueError(f"missing unmatched sections {list(pending)}")
    cats = [dict(c, measures=reduce(add, groups[c["id"]])) for c in report["categories"]]
    total = reduce(add, (c["measures"] for c in cats))
    before = report["measures"]
    removed = sum(b-a for group in spans.values() for _, _, a, b in group)
    if (before["total_data"] - total["total_data"] != removed or
            any(total[k] != before[k] for k in ("matched_data", "total_code", "matched_code",
                                                "total_functions", "matched_functions"))):
        raise ValueError("tracker and raw report disagree")
    return dict(report, units=units, categories=cats, measures=total)


if __name__ == "__main__":
    live = sys.argv[1:] == ["--live"]
    raw = build_report("jpn1") if live else json.loads(RAW.read_text())
    result = project(raw, inventory())
    m = result["measures"]
    print(f'Code {m["matched_code"]}/{m["total_code"]} ({m["matched_code_percent"]:.2f}%)')
    print(f'Non-asset data {m["matched_data"]}/{m["total_data"]} ({m["matched_data_percent"]:.2f}%)')
    print(f'Embedded assets {raw["measures"]["total_data"] - m["total_data"]} bytes excluded')
    if not live and len(sys.argv) == 2:
        dest = Path(sys.argv[1])
        if dest.resolve() == RAW.resolve():
            raise SystemExit("keep the raw report intact")
        dest.write_text(json.dumps(result, indent=0) + "\n")
