#!/usr/bin/env python3
"""analyze5.py OUT_DIR: tables for the answer-5 runs, from the driver's files only.

Reads raw/<label>.txt (result line and samples lines), thermal/<label>.txt and runs.log. A run is used when
runs.log lists its block as valid under that label's tag. Percentiles are nearest-rank, as in the test and in
check_measure_lines.py. Pooled figures are over all counted calls of a configuration's valid runs.

The tables from "Memory by phase" on were added on December 2, 2026, after the cloud session's review
(cloud-review-2026-12-02.md): index-phase peaks, charge state, status changes, edits over 200 ms, and the
comparison of A and B on the same notes. Those that compare A with B need configurations named A and B.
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
        m = re.match(r"(before|during|after) .*phone_ms=(\d+) .*thermal_status=(\d+) skin_c=([0-9.]+) charge_status=(\d+) level=(\d+) wake=(\S*)", line)
        if m:
            readings.append((int(m.group(2)), int(m.group(3)), float(m.group(4)), m.group(7), int(m.group(5)), int(m.group(6))))
    return readings


def phases(result):
    origin = int(result["open_epoch_ms"])
    marks = [(name, origin + 1000 * float(t)) for name, t in (p.split(":") for p in result["phase_start_s"].split(","))]
    return {name: (start, marks[i + 1][1] if i + 1 < len(marks) else start) for i, (name, start) in enumerate(marks)}


def at_start(readings, start):
    before = [r for r in readings if r[0] <= start]
    if not before:
        return "no reading"
    ms, status, skin, wake = before[-1][:4]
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

    review_tables(runs, cfgs)


MEM_PHASES = ("open", "index", "pause", "queries", "edits", "close")


def review_tables(runs, cfgs):
    print("\n### Memory by phase, KiB; the lifecycle peak is the largest of them\n")
    print("| Run | Index-phase peak, `mem_peak_kb` (MB) | pause | queries | edits | Lifecycle peak | Phase of the lifecycle peak | Late against early notes/s |")
    print("|---|---|---|---|---|---|---|---|")
    for label, _, f, _, _ in runs:
        peaks = {n: int(f[f"mem_{n}_peak_kb"]) for n in MEM_PHASES if f.get(f"mem_{n}_peak_kb", "none").isdigit()}
        life = int(f["mem_lifecycle_peak_kb"])
        where = [n for n, v in peaks.items() if v == life] or ["a reading between phases"]
        kib = int(f["mem_peak_kb"])
        fall = 100 * (1 - float(f["late_notes_per_s"]) / float(f["early_notes_per_s"]))
        cell = lambda n: f"{peaks[n]:,}" if n in peaks else "none"
        print(f"| {label} | {kib:,} ({kib * 1024 / 1e6:.0f}) | {cell('pause')} | {cell('queries')} | {cell('edits')} | "
              f"{life:,} | {', '.join(where)} | {fall:.1f}% lower |")

    print("\n### Charge state and battery, from the thermal readings (charge_status 2 is charging, 4 not charging, 5 full)\n")
    print("| Run | Level, first to last reading | Readings by charge_status | Charging readings by phase | Highest battery C |")
    print("|---|---|---|---|---|")
    for label, _, f, _, _ in runs:
        ph = phases(f)
        readings = read_charge(label)
        by = {}
        for r in readings:
            by[r[1]] = by.get(r[1], 0) + 1
        charging = {}
        for ms, chg, _, _ in readings:
            if chg == 2:
                name = next((n for n, (a, b) in ph.items() if a <= ms < b), "outside the run")
                charging[name] = charging.get(name, 0) + 1
        print(f"| {label} | {readings[0][2]} to {readings[-1][2]} | " + ", ".join(f"{k}: {v}" for k, v in sorted(by.items())) + " | "
              + (", ".join(f"{k}: {v}" for k, v in charging.items()) or "none") + f" | {max(r[3] for r in readings):.1f} |")

    ups, downs, coolest = [], [], None
    for _, _, _, _, readings in runs:
        for a, b in zip(readings, readings[1:]):
            if a[1] == 0 and b[1] >= 1:
                ups.append(b[2])
            if a[1] >= 1 and b[1] == 0:
                downs.append(b[2])
        for r in readings:
            if r[1] >= 1 and (coolest is None or r[2] < coolest):
                coolest = r[2]
    print("\n### Thermal status changes between successive readings (15 s apart), skin C at the later reading\n")
    span = lambda v: f"{len(v)} changes, at {min(v):.1f} to {max(v):.1f}" if v else "no change"
    print(f"- status 0 to 1: {span(ups)}")
    print(f"- status 1 to 0: {span(downs)}")
    print("- coolest reading at status 1: " + (f"{coolest:.1f}" if coolest is not None else "no reading at status 1"))

    if cfgs != ["A", "B"]:
        return
    a_runs = [r for r in runs if r[1] == "A"]
    b_runs = [r for r in runs if r[1] == "B"]
    ta = [int(v) for v in a_runs[0][3]["edit_tokens"]]
    assert all([int(v) for v in r[3]["edit_tokens"]] == ta for r in a_runs), "A runs edit different notes"
    assert all([int(v) for v in r[3]["edit_tokens"]] == [min(t, 256) for t in ta] for r in b_runs), "B runs do not edit A's notes cut to 256"
    groups = [("1 to 64", 1, 64), ("65 to 128", 65, 128), ("129 to 256", 129, 256), ("over 256 (cut to 256 in B)", 257, math.inf), ("all", 1, math.inf)]

    def pooled(mine, low, high):
        return [float(v) for r in mine for v, t in zip(r[3]["edit_total_ms"], ta) if low <= t <= high]

    print("\n### edit_total pooled, A and B on the same notes (grouped by the note's token count under A)\n")
    print("Every run edits the same 200 notes; B's token counts are A's cut to 256.\n")
    print("| Notes, tokens | Edits | A p50 / p95 ms | B p50 / p95 ms | A over 200 ms | B over 200 ms |")
    print("|---|---|---|---|---|---|")
    for name, low, high in groups:
        a, b = pooled(a_runs, low, high), pooled(b_runs, low, high)
        share = lambda v: f"{100 * sum(1 for x in v if x > 200) / len(v):.1f}%"
        print(f"| {name} | {len(a)} | {pct(a)} | {pct(b)} | {share(a)} | {share(b)} |")
    over128 = sum(1 for t in ta if t > 128)
    over256 = sum(1 for t in ta if t > 256)
    print(f"\nNotes over 128 tokens: {over128} of {len(ta)} edits per run ({100 * over128 / len(ta):.1f}%); over 256: {over256} ({100 * over256 / len(ta):.1f}%).")

    print("\n### edit_save, B minus A within a block, for the notes whose input is the same under both (up to 256 tokens)\n")
    print("| Block | Edits | Median of B minus A, ms | B slower by more than 50 ms | A slower by more than 50 ms |")
    print("|---|---|---|---|---|")
    blocks = {}
    for r in runs:
        blocks.setdefault(r[0].rsplit("-", 1)[0], {})[r[1]] = r
    for tag in sorted(blocks):
        if set(blocks[tag]) != {"A", "B"}:
            continue
        sa = [float(v) for v in blocks[tag]["A"][3]["edit_save_ms"]]
        sb = [float(v) for v in blocks[tag]["B"][3]["edit_save_ms"]]
        diff = sorted(y - x for x, y, t in zip(sa, sb, ta) if t <= 256)
        mid = len(diff) // 2
        median = diff[mid] if len(diff) % 2 else (diff[mid - 1] + diff[mid]) / 2
        print(f"| {tag} | {len(diff)} | {median:+.1f} | {sum(1 for d in diff if d > 50)} | {sum(1 for d in diff if d < -50)} |")


CHARGE_DIR = None


def read_charge(label):
    out = []
    for line in open(os.path.join(CHARGE_DIR, label + ".txt")):
        m = re.match(r"(before|during|after) .*phone_ms=(\d+) battery_c=([0-9.]+) .*charge_status=(\d+) level=(\d+) ", line)
        if m:
            out.append((int(m.group(2)), int(m.group(4)), int(m.group(5)), float(m.group(3))))
    return out


if __name__ == "__main__":
    CHARGE_DIR = os.path.join(sys.argv[1], "thermal")
    main(sys.argv[1])
