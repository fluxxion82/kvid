#!/usr/bin/env python3
"""Tables for the phone smoke runs of step 1, from the raw lines in this directory.

  python3 -I marks_tables.py            (run in this directory; prints Markdown)

Reads raw/marks-on.txt and raw/marks-off.txt (the [kvid-index-measure] line and its [kvid-index-samples]
lines as logcat printed them) and thermal/<run>.txt. Percentiles are nearest-rank over the samples, as in
the test and the checker. The buckets are by the edit's token count as the test reports it (edit_tokens):
with maxTokens=256 a longer note counts as 256.
"""
import math
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PARTS = ("embed", "lookup", "status", "write", "spec", "residual")
BUCKETS = (("1 to 64", 1, 64), ("65 to 128", 65, 128), ("129 to 256", 129, 256))


def fields(line):
    out = {}
    for token in line.split("] ", 1)[1].split():
        if "=" in token:
            key, value = token.split("=", 1)
            out[key] = value
    return out


def read_raw(path):
    result, parts = None, {}
    for line in open(path):
        if "[kvid-index-measure]" in line:
            result = fields(line[line.index("[kvid-index-measure]"):])
        elif "[kvid-index-samples]" in line:
            f = fields(line[line.index("[kvid-index-samples]"):])
            parts.setdefault(f["series"], {})[int(f["part"].split("/")[0])] = f["values"].split(",")
    return result, {name: [v for k in sorted(p) for v in p[k]] for name, p in parts.items()}


def rank(values, p):
    ordered = sorted(values)
    return ordered[max(0, math.ceil(p / 100 * len(ordered)) - 1)]


def pp(values, digits=1):
    return f"{rank(values, 50):.{digits}f} / {rank(values, 95):.{digits}f}" if values else "none"


def floats(series, name):
    return [float(v) for v in series[name]]


def thermal(run):
    rows = []
    for line in open(os.path.join(HERE, "thermal", run + ".txt")):
        m = re.search(r"thermal_status=(\d+) skin_c=([0-9.]+) charge_status=(\d+) level=(\d+) wake=(\w+)", line)
        if m and not line.startswith("###"):
            rows.append((int(m.group(1)), float(m.group(2)), m.group(3), int(m.group(4)), m.group(5)))
    return rows


def main():
    runs = {}
    for run in ("marks-on", "marks-off"):
        path = os.path.join(HERE, "raw", run + ".txt")
        if os.path.exists(path):
            runs[run] = read_raw(path)

    print("### The two runs\n")
    print("| Run | `index_total_ms` | Notes/s | `edit_total` p50 / p95 ms | `edit_save` | `edit_write` | `query_hybrid` | "
          "Lifecycle peak KiB | Skin at first reading, highest | Readings at status 1 / all | Power: `charge_status`; level | Display |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|")
    for run, (res, s) in runs.items():
        t = thermal(run)
        cs = sorted(set(r[2] for r in t))
        print(f"| {run} | {int(res['index_total_ms']) / 1000:.1f} s | {res['notes_per_s']} | {pp(floats(s, 'edit_total_ms'))} | "
              f"{pp(floats(s, 'edit_save_ms'))} | {pp(floats(s, 'edit_write_ms'))} | {pp(floats(s, 'query_hybrid_ms'))} | "
              f"{int(res['mem_lifecycle_peak_kb']):,} | {t[0][1]:.1f}, {max(r[1] for r in t):.1f} C | "
              f"{sum(1 for r in t if r[0] >= 1)} / {len(t)} | {', '.join(cs)}; {t[0][3]} to {t[-1][3]}% | "
              f"{', '.join(sorted(set(r[4] for r in t)))} |")

    if "marks-on" not in runs:
        return
    res, s = runs["marks-on"]
    tokens = [int(v) for v in s["edit_tokens"]]
    save = floats(s, "edit_save_ms")
    store = floats(s, "edit_store_ms")
    part = {p: floats(s, f"edit_part_{p}_ms") for p in PARTS}
    walk = [a + b for a, b in zip(part["lookup"], part["status"])]

    def rows(pick):
        idx = [i for i, t in enumerate(tokens) if pick(t)]
        def col(values, digits=1):
            return pp([values[i] for i in idx], digits)
        return len(idx), [col(save), col(part["embed"]), col(store), col(part["lookup"]), col(part["status"]),
                          col(walk), col(part["write"]), col(part["spec"], 2), col(part["residual"], 2)]

    print("\n### The run with marks: parts of `edit_save`, p50 / p95 in ms\n")
    print("| Notes, tokens | Edits | `edit_save` | `embed` | `edit_store_` (store's parts together) | `lookup` | `status` | "
          "`lookup` + `status` | `write` | `spec` | `residual` |")
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    n, cells = rows(lambda t: True)
    print(f"| all | {n} | " + " | ".join(cells) + " |")
    for name, lo, hi in BUCKETS:
        n, cells = rows(lambda t, lo=lo, hi=hi: lo <= t <= hi)
        print(f"| {name} | {n} | " + " | ".join(cells) + " |")

    print("\n### The store's share of each edit's `edit_save`, per edit, p50 / p95 in percent\n")
    print("| Notes, tokens | Edits | `edit_store_` / `edit_save` | (`lookup` + `status`) / `edit_save` |")
    print("|---|---|---|---|")
    for name, lo, hi in (("all", 1, 10 ** 9),) + BUCKETS:
        idx = [i for i, t in enumerate(tokens) if lo <= t <= hi]
        print(f"| {name} | {len(idx)} | {pp([100 * store[i] / save[i] for i in idx])} | "
              f"{pp([100 * walk[i] / save[i] for i in idx])} |")

    print("\n### Sums over the 200 edits, ms\n")
    total = sum(save)
    print("| `edit_save` | `embed` | `lookup` | `status` | `write` | `spec` | `residual` |")
    print("|---|---|---|---|---|---|---|")
    print(f"| {total:.0f} | " + " | ".join(f"{sum(part[p]):.0f} ({100 * sum(part[p]) / total:.1f}%)"
                                         for p in ("embed", "lookup", "status", "write", "spec", "residual")) + " |")
    worst = max(abs(sum(part[p][i] for p in PARTS) - save[i]) for i in range(len(save)))
    print(f"\nLargest difference between an edit's six parts and its `edit_save_ms`: {worst:.2f} ms. "
          f"Line's own fields: edit_marks={res.get('edit_marks')}, edits={len(save)}, store at the edits' start "
          f"{res.get('notes')} notes.")


if __name__ == "__main__":
    sys.exit(main())
