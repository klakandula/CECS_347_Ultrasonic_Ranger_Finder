#!/usr/bin/env python3

import csv
import sys
from pathlib import Path

REQUIRED_COLS = [
    "Req ID","Type","Requirement","Spec reference",
    "Implementation (file:function)","Verification (TC IDs)","Evidence path(s)","Status"
]

EXPECTED_REQ_IDS = [
    "RQ-01","RQ-02","RQ-03","RQ-04","RQ-05","RQ-06","RQ-07",
    "RQ-08","RQ-09","RQ-10","RQ-11","RQ-12","RQ-13",
    "CN-01","CN-02","CN-03"
]

# Scoring (tweak to taste)
PTS_HAVE_ALL_ROWS = 25
PTS_REQUIRED_FIELDS = 50
PTS_EVIDENCE_EXISTS = 25

def die(msg, code=2):
    print(f"ERROR: {msg}")
    sys.exit(code)

def read_rows_from_csv(path: Path):
    with path.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames is None:
            die("CSV has no header row.")
        missing_cols = [c for c in REQUIRED_COLS if c not in reader.fieldnames]
        if missing_cols:
            die("Missing required columns: " + ", ".join(missing_cols))
        return list(reader)

def read_rows_from_md(path: Path):
    lines = path.read_text(encoding="utf-8").splitlines()

    # find header line for the traceability table
    header_idx = None
    for i, line in enumerate(lines):
        s = line.strip()
        if s.startswith("|") and s.endswith("|"):
            cols = [c.strip() for c in s.strip("|").split("|")]
            if all(c in cols for c in REQUIRED_COLS):
                header_idx = i
                header_cols = cols
                break

    if header_idx is None:
        die("Could not find a markdown table header containing all REQUIRED_COLS.")

    col_index = {name: header_cols.index(name) for name in REQUIRED_COLS}

    rows = []
    # start after separator row
    for line in lines[header_idx + 2:]:
        s = line.strip()
        if not (s.startswith("|") and s.endswith("|")):
            break
        vals = [v.strip() for v in s.strip("|").split("|")]
        r = {k: (vals[col_index[k]] if col_index[k] < len(vals) else "") for k in REQUIRED_COLS}
        rows.append(r)

    return rows

def main():
    if len(sys.argv) != 2:
        print("Usage: python3 scripts/check_traceability.py <docs/traceability.csv OR docs/traceability.md>")
        sys.exit(2)

    in_path = Path(sys.argv[1])
    if not in_path.exists():
        die(f"Missing file: {in_path}")

    if in_path.suffix.lower() == ".md":
        rows = read_rows_from_md(in_path)
    else:
        rows = read_rows_from_csv(in_path)

    # Build index
    by_id = {r["Req ID"].strip(): r for r in rows if r.get("Req ID")}
    missing_ids = [rid for rid in EXPECTED_REQ_IDS if rid not in by_id]

    score = 0
    details = []

    # 1) Required IDs
    if not missing_ids:
        score += PTS_HAVE_ALL_ROWS
        details.append(f"+{PTS_HAVE_ALL_ROWS} All required Req IDs present.")
    else:
        details.append(f"+0 Missing Req IDs: {', '.join(missing_ids)}")

    # 2) Required fields filled
    filled = 0
    total = 0
    for rid in EXPECTED_REQ_IDS:
        r = by_id.get(rid, {})
        # If row missing, count as not filled
        for c in REQUIRED_COLS[2:]:  # skip Req ID, Type
            total += 1
            val = (r.get(c) or "").strip()
            if val:
                filled += 1
    if total > 0:
        frac = filled / total
        pts = round(PTS_REQUIRED_FIELDS * frac)
        score += pts
        details.append(f"+{pts} Required fields filled: {filled}/{total} ({frac:.0%}).")

    # 3) Evidence paths exist (only check non-empty evidence entries)
    repo_root = Path(".").resolve()
    ev_ok = 0
    ev_total = 0

    for rid in EXPECTED_REQ_IDS:
        r = by_id.get(rid, {})
        ev = (r.get("Evidence path(s)") or "").strip()
        if not ev:
            continue
        # allow multiple paths separated by ; or ,
        parts = [p.strip() for sep in [";"] for p in ev.split(sep)]
        parts2 = []
        for p in parts:
            if "," in p:
                parts2.extend([x.strip() for x in p.split(",") if x.strip()])
            elif p:
                parts2.append(p)
        paths = [p for p in parts2 if p]
        for p in paths:
            ev_total += 1
            # allow URLs (skip existence check)
            if p.startswith("http://") or p.startswith("https://"):
                ev_ok += 1
                continue
            if (repo_root / p).exists():
                ev_ok += 1

    if ev_total == 0:
        pts = 0
        details.append("+0 No evidence paths provided yet (skipping existence check).")
    else:
        frac = ev_ok / ev_total
        pts = round(PTS_EVIDENCE_EXISTS * frac)
        score += pts
        details.append(f"+{pts} Evidence files present: {ev_ok}/{ev_total} ({frac:.0%}).")

    # Clamp
    score = max(0, min(100, score))

    print("TRACEABILITY AUTOGRADE")
    print("----------------------")
    for d in details:
        print(d)
    print("----------------------")
    print(f"SCORE: {score}/100")

    # Exit code: fail (<60) so students get a red X if very incomplete
    sys.exit(0 if score >= 60 else 1)

if __name__ == "__main__":
    main()
