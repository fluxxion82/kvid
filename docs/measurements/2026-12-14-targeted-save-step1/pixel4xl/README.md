# Targeted vector save, step 1: phone smoke with marks (Pixel 4 XL, December 14, 2026 UTC)

The phone part of step 1, by the local session. **One smoke run with marks and one without, not a timed campaign:** one run each, no cool-down between them, no repeat. Every figure is a Pixel 4 XL figure (Android 13, Snapdragon 855). No test code and no default was changed.

## Result

**Both runs are valid and the checker prints OK for both.** From the run with marks, at 5,000 notes:

- **The two parts that walk the store, `lookup` and `status`, take 19.5 ms at p50 and 35.0 ms at p95 per edit together.** That is 14.6% of an edit's `edit_save` at p50, and 11.4% of all `edit_save` time in the run.
- **They do not depend on the note's length.** 19.4, 18.5 and 20.3 ms at p50 in the three token buckets. Their share does: 20.6% of `edit_save` at p50 for notes up to 64 tokens, 6.4% for notes over 128.
- **The embedding is the largest part:** 95.0 / 333.0 ms, 76.4% of all `edit_save` time.
- **The vector write has a long tail:** 12.6 ms at p50, 48.2 ms at p95. It is 11.6% of all `edit_save` time, as much as `lookup` and `status` together.
- **The residual is negligible:** 0.31 / 0.56 ms. The marks account for the call on the phone too.

## Before the runs

- **iOS check on the Mac: PASSED.** `scripts/check-local.sh --only python,fixtures,portable-store,ios` at `49d34fc`; the iOS part took 946 s (`../mac/check-local-ios-summary.txt`).
  - The cloud session asked for `--only ios`. That part needs the fixtures and the portable store, which CI makes in earlier steps, so those parts ran too.
  - The ONNX Runtime archive came from the Mac's cache, not from the download host: the cached `pod-archive-onnxruntime-c-1.30.0.zip` is dated October 25, has 63,965,603 bytes and its sha256 `e6f1670c…2b54a2ea` equals the pin. The build verified it and the eight files made from it.
- **Foreground check compared with real dumps from the phone:** it agrees. Record: [the answer-5 README](../../2026-11-12-answer5/README.md), State, December 14. One fault was found and fixed there (`fg.sh` hung when no phone was attached).
- **APK:** `./gradlew :kvid-embed-onnx:assembleAndroidDeviceTest -Pkvid.deviceTestAbi=arm64-v8a` at `49d34fc`, clean tree.
  - 37,775,289 bytes, arm64-v8a libraries only.
  - sha256 `a264b8bd5d2ab0781809427bb5076ac46260124aadc0df7057106486947a5c48`. The package installed on the phone has the same sha256.
  - One APK for both runs.

## What was run

- **Settings**, in this order, the second starting in the same second the first ended:
  - `marks-on`: `KVID_INDEX_MEASURE=corpus=mixed+notes=5000+model=bge-fp32+maxTokens=256+edits=200+queries=200+pause=300+marks=on`
  - `marks-off`: the same without `marks=on`
- **Test:** `com.kvid.embed.IndexingMeasurementTest`, through the answer-5 driver's `run5.sh` with the display required awake.
- **Phone state at the start** (04:17 UTC, 20:17 local): launcher in front, display awake, skin 29.8 °C, thermal status 0, battery full on external power (`charge_status=5`, level 100). The battery stayed at 100 in every reading of both runs.
- **Foreground, both runs:** launcher in front before and after, 0 resumes of another app inside the window, the event log covered the whole window.
- **Checker:** `check_measure_lines.py` at `49d34fc`. It printed OK on each raw file during the run. `check/` holds its output when run again on the committed copies, from the root of `planning`; the verdicts are the same.

| File | Content |
|---|---|
| `raw/<run>.txt` | The three tags' lines as `logcat` printed them |
| `check/<run>.txt` | Checker output and exit status |
| `thermal/<run>.txt` | The driver's readings every 15 s, the clock offset and the foreground line |
| `instrument/<run>.txt` | Output of `am instrument` |
| `runs.log` | The driver's verdict for each run |
| `marks_tables.py` | Makes every table below from `raw/` and `thermal/`: `python3 -I marks_tables.py` |

## The two runs

p50 / p95 in ms.

| Run | Index | Notes/s | `edit_total` | `edit_save` | `edit_write` | `query_hybrid` | Lifecycle peak KiB | Skin: first reading, highest | Readings at status 1 / all | Power: `charge_status`; level | Display |
|---|---|---|---|---|---|---|---|---|---|---|---|
| marks-on | 612.5 s | 8.16 | 156.1 / 422.8 | 138.1 / 383.2 | 10.8 / 51.7 | 134.5 / 176.0 | 327,665 | 29.9, 41.8 °C | 24 / 69 | 5; 100% | Awake |
| marks-off | 630.3 s | 7.93 | 144.9 / 425.3 | 123.7 / 397.8 | 9.2 / 46.8 | 132.5 / 177.1 | 325,206 | 38.4, 42.4 °C | 44 / 71 | 5; 100% | Awake |

- **The run without marks started hot.** Its first skin reading is 38.4 °C against 29.9 °C, and 44 of its 71 readings are at thermal status 1 against 24 of 69. Its index took 630.3 s; the four answer-5 blocks of the same configuration (B), each started from idle, took 608.8 to 619.1 s.
- **The edits of both runs ran at thermal status 0.** Status 1 was read during indexing and the first part of the pause only (from 334 s to 684 s after the start with marks, from 75 s to 729 s without). During the edits the skin read 36.6 to 38.0 °C with marks and 36.6 to 38.9 °C without.
- **This pair does not settle the marks' overhead on the phone.** `edit_save` is 14.4 ms higher at p50 with marks and 14.6 ms lower at p95.
  - Answer-5's four B runs, all without marks, gave `edit_save` p50 from 112.5 to 126.6 ms and p95 from 346.8 to 413.6 ms.
  - The run without marks is inside both ranges. The run with marks is 11.5 ms above the p50 range and inside the p95 range.
  - One run with marks cannot say whether that is the marks or the run.
- **For orientation only:** answer-5's B runs gave `edit_total` 136.9 / 382.0 ms pooled over four blocks, with p95 per run from 361.3 to 427.0 ms. Both smoke runs are inside that p95 range.

## The run with marks: parts of `edit_save`

One smoke run, 200 edits, 5,000 notes in the store. p50 / p95 in ms, nearest rank over the samples. For all edits together, each p50 and p95 equals the result line's own field (the checker verifies that).

| Notes, tokens | Edits | `edit_save` | `embed` | `edit_store_` (store's parts together) | `lookup` | `status` | `lookup` + `status` | `write` (vector) | `spec` | `residual` |
|---|---|---|---|---|---|---|---|---|---|---|
| all | 200 | 138.1 / 383.2 | 95.0 / 333.0 | 33.6 / 78.2 | 9.5 / 25.3 | 9.4 / 14.1 | 19.5 / 35.0 | 12.6 / 48.2 | 0.48 / 2.04 | 0.31 / 0.56 |
| 1 to 64 | 111 | 97.6 / 165.3 | 54.6 / 117.1 | 34.8 / 78.4 | 9.3 / 24.2 | 9.4 / 15.2 | 19.4 / 35.0 | 12.9 / 48.2 | 0.47 / 2.16 | 0.32 / 0.58 |
| 65 to 128 | 26 | 178.3 / 242.6 | 123.8 / 218.5 | 29.9 / 69.0 | 9.5 / 13.7 | 7.2 / 12.6 | 18.5 / 22.8 | 11.1 / 47.7 | 0.49 / 1.46 | 0.27 / 0.48 |
| 129 to 256 | 63 | 315.3 / 461.6 | 270.8 / 425.8 | 34.9 / 79.9 | 9.9 / 27.0 | 9.4 / 13.2 | 20.3 / 35.2 | 12.3 / 51.3 | 0.50 / 2.01 | 0.34 / 0.56 |

- **Buckets** are by `edit_tokens` as the test reports it. With `maxTokens=256` a longer note counts as 256, so the last bucket holds the notes of 129 to 256 tokens and the longer ones cut to 256.
- **The 65 to 128 bucket has 26 edits;** its p95 is the second highest value.
- **`edit_store_`** is `spec` + `lookup` + `write` + `status` per edit, as the test reports it. `lookup` + `status` is added here, per edit, from the two series.
- **`edit_write`** in the table of the two runs is the document write before `indexVectors`; it is not part of `edit_save`. `write` here is the vector write inside it.
- **Each edit's six parts add up to its `edit_save_ms`** within 0.06 ms, which is rounding (`edit_save_ms` has one decimal).

### The store's share of each edit's `edit_save`

Per edit, p50 / p95 in percent.

| Notes, tokens | Edits | `edit_store_` / `edit_save` | (`lookup` + `status`) / `edit_save` |
|---|---|---|---|
| all | 200 | 28.8 / 63.1 | 14.6 / 33.2 |
| 1 to 64 | 111 | 42.5 / 66.7 | 20.6 / 39.6 |
| 65 to 128 | 26 | 18.5 / 39.4 | 10.1 / 15.4 |
| 129 to 256 | 63 | 12.5 / 23.9 | 6.4 / 10.6 |

### Sums over the 200 edits

| `edit_save` | `embed` | `lookup` | `status` | `write` (vector) | `spec` | `residual` |
|---|---|---|---|---|---|---|
| 36,636 ms | 27,976 ms (76.4%) | 2,244 ms (6.1%) | 1,941 ms (5.3%) | 4,257 ms (11.6%) | 151 ms (0.4%) | 68 ms (0.2%) |

## Beside the JVM figures

At 5,000 notes the JVM run in `../README.md` gave `lookup` 2.45 ms and `status` 1.88 ms at p50, 4.3 ms together. The phone gives 9.5 and 9.4 ms, 19.5 ms together: about four and a half times the JVM machine's. The two machines, their storage and their settings differ (64 tokens there, 256 here), so this is no more than the size of the step.

## Not shown by this smoke

- **How the parts grow with the store on the phone.** One store size was run.
- **The marks' overhead on the phone.** The one run with marks has a higher `edit_save` p50 than any run without (above); more pairs would be needed to say why.
- **Run-to-run variation.** One run with marks.
- **What a targeted save would cost in place of `lookup` and `status`.** The keyed read that replaces them is not measured.
