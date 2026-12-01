#!/usr/bin/env python3
"""analyze5.py OUT_DIR: tables for the answer-5 runs, from the driver's files only.

Reads raw/<label>.txt (result line and samples lines), thermal/<label>.txt and runs.log. A run is used when
runs.log lists its block as valid under that label's tag. Percentiles are nearest-rank, as in the test and in
check_measure_lines.py. Pooled figures are over all counted calls of a configuration's valid runs.
"""
import math, os, re, sys

BUCKETS = [("le64", 1, 64), ("le128", 65, 128), ("le256", 129, 256), ("gt256", 257, math.inf)]
TARGET_KIB = 488281


def fields(line):
    out = {}
    for token in line.split("] ", 1)[1].split():
        if "=" in token:
            key, value = token.split("=", 1)
            out[key] = value
    return out


def nearest_rank(values, p):
    ordered = sorted(values)
    return ordered[max(0, math.ceil(p / 100 * len(ordered)) - 1)]


def pct(values):
    return f"{nearest_rank(values, 50):.1f} / {nearest_rank(values, 95):.1f}" if values else "none"


def read_raw(path):
    result, parts = None, {}
    for line in open(path):
        if "[kvid-index-measure]" in line:
            result = fields(line[line.index("[kvid-index-measure]"):])
        elif "[kvid-index-samples]" in line:
            f = fields(line[line.index("[kvid-index-samples]"):])
            parts.setdefault(f["series"], {})[int(f["part"].split("/")[0])] = f["values"].split(",")
    series = {name: [v for k in sorted(p) for v in p[k]] for name, p in parts.items()}
    return result, series


def read_thermal(path):
    readings = []
    for line in open(path):
        m = re.match(r"(before|during|after) .*phone_ms=(\d+) .*thermal_status=(\d+) skin_c=([0-9.]+) .*wake=(\S*)", line)
        if m:
            readings.append((int(m.group(2)), int(m.group(3)), float(m.group(4)), m.group(5)))
    return readings


def phases(result):
    origin = int(result["open_epoch_ms"])
    marks = [(name, origin + 1000 * float(t)) for name, t in (p.split(":") for p in result["phase_start_s"].split(","))]
    return {name: (start, marks[i + 1][1] if i + 1 < len(marks) else start) for i, (name, start) in enumerate(marks)}


def at_start(readings, start):
    before = [r for r in readings if r[0] <= start]
    if not before:
        return "no reading"
    ms, status, skin, wake = before[-1]
    return f"{status}, {skin:.1f}, {wake} ({(start - ms) / 1000:.0f} s)"


def main(out):
    valid = {}
    for line in open(os.path.join(out, "runs.log")):
        m = re.search(r" (\S+) valid as (\S+)$", line.strip())
        if m:
            valid[m.group(2)] = m.group(1)
    runs = []
    for name in sorted(os.listdir(os.path.join(out, "raw"))):
        label = name[:-4]
        tag, cfg = label.rsplit("-", 1)
        if tag not in valid:
            continue
        result, series = read_raw(os.path.join(out, "raw", name))
        runs.append((label, cfg, result, series, read_thermal(os.path.join(out, "thermal", name))))
    runs.sort(key=lambda r: int(r[2]["open_epoch_ms"]))
    cfgs = sorted({r[1] for r in runs})

    print("### Runs\n")
    print("| Run | Config | Opened (phone clock, epoch ms) | Index s | Notes/s | Early / late notes/s | Lifecycle peak KiB (MB) | Samples (boundary) |")
    print("|---|---|---|---|---|---|---|---|")
    for label, cfg, f, _, _ in runs:
        kib = int(f["mem_lifecycle_peak_kb"])
        print(f"| {label} | {cfg} | {f['open_epoch_ms']} | {int(f['index_total_ms']) / 1000:.1f} | {f['notes_per_s']} | "
              f"{f['early_notes_per_s']} / {f['late_notes_per_s']} | {kib:,} ({kib * 1024 / 1e6:.0f}) | {f['mem_samples']} ({f['mem_boundary_samples']}) |")

    print("\n### Latency per run, p50 / p95 ms\n")
    print("| Run | edit_total | edit_save | edit_write | query_embed | query_lexical | query_similar | query_hybrid | Query store notes |")
    print("|---|---|---|---|---|---|---|---|---|")
    for label, _, f, _, _ in runs:
        cell = lambda k: f"{f[k + '_p50_ms']} / {f[k + '_p95_ms']}"
        print(f"| {label} | " + " | ".join(cell(k) for k in ("edit_total", "edit_save", "edit_write", "query_embed", "query_lexical", "query_similar", "query_hybrid")) + f" | {f['query_store_notes']} |")

    print("\n### edit_total per run by token length and by kind, n: p50 / p95 ms\n")
    print("| Run | le64 | le128 | le256 | gt256 | put | update |")
    print("|---|---|---|---|---|---|---|")
    for label, _, f, s, _ in runs:
        total = [float(v) for v in s["edit_total_ms"]]
        tokens = [int(v) for v in s["edit_tokens"]]
        cells = []
        for name, low, high in BUCKETS:
            sub = [t for t, n in zip(total, tokens) if low <= n <= high]
            line_value = f"{f.get(f'edit_total_{name}_p50_ms')} / {f.get(f'edit_total_{name}_p95_ms')}"
            assert not sub or pct(sub) == line_value, (label, name, pct(sub), line_value)
            cells.append(f"{len(sub)}: {pct(sub)}")
        for kind in ("put", "update"):
            sub = [t for t, k in zip(total, s["edit_kind"]) if k == kind]
            cells.append(f"{len(sub)}: {pct(sub)}")
        print(f"| {label} | " + " | ".join(cells) + " |")

    print("\n### Thermal status, skin C and display at each phase start (age of the reading); readings at status 1 or above / all, per phase\n")
    print("| Run | Index start | Queries start | Edits start | index | pause | queries | edits | Display in edits readings |")
    print("|---|---|---|---|---|---|---|---|---|")
    for label, _, f, _, readings in runs:
        ph = phases(f)
        counts = []
        for name in ("index", "pause", "queries", "edits"):
            inside = [r for r in readings if ph[name][0] <= r[0] < ph[name][1]]
            counts.append(f"{sum(1 for r in inside if r[1] >= 1)} / {len(inside)}")
        wakes = sorted({r[3] for r in readings if ph["edits"][0] <= r[0] < ph["edits"][1]}) or ["no reading"]
        print(f"| {label} | " + " | ".join(at_start(readings, ph[n][0]) for n in ("index", "queries", "edits")) + " | " + " | ".join(counts) + f" | {', '.join(wakes)} |")

    print("\n### Pooled over a configuration's valid runs, n: p50 / p95 ms\n")
    print("| Config | Runs | edit_total | le64 | le128 | le256 | gt256 | put | update | query_embed | query_hybrid | query_lexical | query_similar |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|---|")
    for cfg in cfgs:
        mine = [r for r in runs if r[1] == cfg]
        total = [float(v) for r in mine for v in r[3]["edit_total_ms"]]
        tokens = [int(v) for r in mine for v in r[3]["edit_tokens"]]
        kinds = [v for r in mine for v in r[3]["edit_kind"]]
        cells = [f"{len(total)}: {pct(total)}"]
        for _, low, high in BUCKETS:
            sub = [t for t, n in zip(total, tokens) if low <= n <= high]
            cells.append(f"{len(sub)}: {pct(sub)}")
        for kind in ("put", "update"):
            sub = [t for t, k in zip(total, kinds) if k == kind]
            cells.append(f"{len(sub)}: {pct(sub)}")
        for name in ("query_embed_ms", "query_hybrid_ms", "query_lexical_ms", "query_similar_ms"):
            sub = [float(v) for r in mine for v in r[3][name]]
            cells.append(f"{len(sub)}: {pct(sub)}")
        print(f"| {cfg} | {len(mine)} | " + " | ".join(cells) + " |")

    print("\n### Ranges per configuration\n")
    print("| Config | Index s | edit_total p95 ms | Lifecycle peak KiB | Peak against 488,281 KiB |")
    print("|---|---|---|---|---|")
    for cfg in cfgs:
        mine = [r[2] for r in runs if r[1] == cfg]
        idx = [int(f["index_total_ms"]) / 1000 for f in mine]
        p95 = [float(f["edit_total_p95_ms"]) for f in mine]
        mem = [int(f["mem_lifecycle_peak_kb"]) for f in mine]
        print(f"| {cfg} | {min(idx):.1f} to {max(idx):.1f} | {min(p95):.1f} to {max(p95):.1f} | {min(mem):,} to {max(mem):,} | "
              f"{'all above' if min(mem) > TARGET_KIB else 'all at or below' if max(mem) <= TARGET_KIB else 'mixed'} |")


if __name__ == "__main__":
    main(sys.argv[1])
