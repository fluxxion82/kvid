# Answer-5 measurements: smoke checks, Codex's reviews, run plan, and the timed runs on the Pixel 4 XL (November 12 to December 3, 2026)

For "Measurements added for the targets in answer 5" in [docs/plans/mobile-indexing.md](../../plans/mobile-indexing.md). Local session. Code: `phase-5-mobile-indexing` at `6e41d47` (first smoke check), `31f1e0c` (second) and `5afdc3a` (third), clean tree each time. **The smoke checks are not measurement results. The results of the timed runs, made on a Pixel 4 XL on December 1 and December 3 (UTC), are in the last section**, "Results of the timed runs on the Pixel 4 XL"; they are Pixel 4 XL figures and decide no target. (Title and this paragraph changed on December 2 after the cloud session's review; they still said that no timed run existed.) The first smoke check (`6e41d47`) found two reporting faults and Codex found the cause of one of them. The cloud session fixed them at `31f1e0c`, and the second smoke check passes on that commit. Codex's second review then found gaps in the checker and a fragile open mark; the cloud session fixed those at `5afdc3a`, and the third smoke check passes there. The owner then decided to hold the display on and to make the runs on the Pixel 4 XL, not the Pixel 8. The plan was committed, the owner gave the go-ahead, and the runs were made on December 1. The cloud session reviewed them on December 2 (`cloud-review-2026-12-02.md`). A fourth block was run on December 3 (UTC) and added to the results; the cloud session reviewed it on December 6 and it stays pooled.

| File | Content |
|---|---|
| `smoke-pixel4xl-index.txt` | Raw `[kvid-index-measure]` line of the smoke run (300 notes, 20 edits, 20 queries, 5 s pause) |
| `smoke-pixel4xl-tune.txt` | Raw `[kvid-embedding-tune]` line of one tuning run |
| `smoke2-pixel4xl-index.txt`, `smoke2-pixel4xl-tune.txt` | Second smoke check, APK at `31f1e0c`: the `[kvid-index-measure]` line with its nine `[kvid-index-samples]` lines, and the `[kvid-embedding-tune]` line, as `logcat` printed them |
| `smoke2-checker.txt` | Output of `check_measure_lines.py` (at `31f1e0c`) on the second smoke files, and on the first ones for comparison |
| `smoke3-pixel4xl-index.txt`, `smoke3-pixel4xl-tune.txt`, `smoke3-checker.txt` | Third smoke check, APK at `5afdc3a`, and the output of the checker at `5afdc3a` on the third, second and first smoke files |
| `codex-review-2026-11-12.md`, `codex-review-prompt.txt` | Codex's review of the measurement code, the retained candidates' quality and the notes-evaluation proposal, and the prompt it was given. Local paths are shortened to repository paths; nothing else is changed |
| `codex-review-2-2026-11-12.md`, `codex-review-2-prompt.txt` | Codex's second review: the fixes at `31f1e0c` and the revised documents. Local paths shortened as before |
| `driver/` | The driver for the timed runs. Serials are passed in the environment. The eight runs were made with the version at `f65f628`; on December 6 the foreground check was changed for any further campaign (`fg.sh`, new `fgparse.py`, `run5.sh`, `queue5.sh`) and `test_fg.py` tries it on mock logs. The changed check was compared with real dumps from the Pixel 4 XL on December 14 and then used for two smoke runs (State, below) |
| `plan.txt` | The run plan for the timed runs on the Pixel 4 XL at `5afdc3a`, committed before the first timed run and not changed afterwards |
| `pixel4xl/driver-fault-2026-12-01.md` | A fault in the driver's foreground check, found after the first timed run: what it did, the fix, and what it may mean for Phase B |
| `pixel4xl/baseline-session1.log` | Session 1's own baseline (threshold 30.4 °C) |
| `pixel4xl/baseline-first.log` | The idle baseline that gives the plan's first cooling threshold (30.8 °C) |
| `pixel4xl/baseline-session2-try1.log`, `pixel4xl/baseline-session2.log` | Session 2's baselines: the first try at 2 a.m. local (threshold 28.2 °C, session not run) and the one that ran (31.4 °C) |
| `pixel4xl/baseline-session3.log` | Session 3's baseline (threshold 30.5 °C); added December 3 |
| `pixel4xl/raw/`, `pixel4xl/thermal/`, `pixel4xl/check/`, `pixel4xl/instrument/` | Per run, the excluded `b1-A` included: the result and samples lines as `logcat` printed them; the thermal readings every 15 s; the checker's output; the instrumentation output |
| `pixel4xl/runs.log`, `pixel4xl/gate.log`, `pixel4xl/sessions.log`, `pixel4xl/blocks-valid`, `pixel4xl/blocks-excluded` | The driver's logs: each run with its validity, each wait for the cooling threshold, each session with its threshold, and the lists of valid and excluded blocks |
| `pixel4xl/idle-watch.log` | The idle phone read every 10 minutes by `driver/watch5.sh` between sessions (from 10:23 UTC on December 1 to 01:01 UTC on December 3, when session 3 started; no reading from 00:11 to 17:51 UTC on December 2, when the phone was detached) |
| `pixel4xl/analysis.md` | All tables, made by `driver/analyze5.py` from the files above |
| `timeofday/plan-draft.txt` | Draft plan for reruns at fixed times of day. Not in force |
| `cloud-review-2026-12-02.md`, `codex-review-3-prompt.txt` | The cloud session's review of the timed runs, and its prompt for Codex's third review |
| `codex-review-3-2026-12-02.md` | Codex's third review: the results, the deviations, the cloud session's review and the time-of-day draft |

(The rows from `pixel4xl/baseline-session2-try1.log` on were added on December 2 after the cloud session's review, which found them missing.)

## First smoke check (`6e41d47`)

- **APK:** `kvid-embed-onnx-androidTest.apk`, built at `6e41d47` with `-Pkvid.deviceTestAbi=arm64-v8a`, sha256 `56731d10…02b9bf`. The model files already on the phones are reused.
- **Device:** Pixel 4 XL, November 12, 02:04 to 02:06 UTC. The Pixel 8 was tried first and unplugged about a minute into the run; no line was received from it.
- **Not timed:** no cooling rule, the tuning run started straight after the index run. The times in these lines say nothing.

| Check from the brief | Result |
|---|---|
| `edit_write_`, `edit_save_`, `edit_total_` p50 and p95, overall and by token length | Present |
| `query_embed_`, `query_lexical_`, `query_similar_`, `query_hybrid_` p50 and p95 | Present |
| `phase_start_s` | Present: `index:1.0,pause:53.7,edits:58.7,queries:62.4,close:64.8,end:64.9` |
| `mem_before_kb`, `mem_open_peak_kb`, `mem_index_peak_kb`, `mem_pause_peak_kb`, `mem_edits_peak_kb`, `mem_queries_peak_kb`, `mem_lifecycle_peak_kb` | Present, PSS |
| `mem_close_peak_kb` on the index line | **Missing.** The close phase lasted 0.1 s (`close:64.8,end:64.9`), no 100 ms sample fell in it, and `summary()` leaves out a phase without a sample |
| `mem_lifecycle_peak_kb >= mem_peak_kb` on the index line | Holds (425,214 against 400,740) |
| Tuning line: `mem_open_peak_kb`, `mem_embed_peak_kb`, `mem_close_peak_kb` | Present (222,459; 421,099; 427,516) |
| Tuning line: lifecycle peak against `mem_peak_kb` | **`mem_lifecycle_peak_kb` (427,516) is below `mem_peak_kb` (427,532).** `mem_peak_kb` includes the explicit reading after embedding; the lifecycle peak is the largest sampled value only. This is Codex's second finding, seen on a device |

Further observations from the lines, for the cloud session:

- On the tuning line the largest sample is attributed to the close phase (427,516 KiB) although the embedding phase's own peak is 421,099 KiB and the reading taken after embedding is 427,532 KiB. Memory is at its highest when embedding ends, so a sample taken around the phase change lands in "close". Codex's first finding describes how.
- The tuning line still says `mem_peak=sampled-100ms`; the index line says `sampled-100ms-from-before-open`.
- `phase_start_s` counts from just before the open, and the line carries no wall-clock time. To line the phases up with the driver's thermal readings the driver will keep the logcat time of the result line and count back from `end`. A wall-clock time at the open, printed in the line, would be simpler and exact.

## Codex's review (summary; full text in `codex-review-2026-11-12.md`)

`gpt-6.1-sol`, high effort, read-only, on `planning` at `185f5fc` and the code diff `586cbde..6e41d47`. **No P1.** The local session read the sampler code for findings 1 and 2 and confirms both; the others are not independently checked.

| # | Finding | Where |
|---|---|---|
| 1 | P2: a memory read that spans a phase change is attributed to the following phase | `OnnxEmbedderTuningTest.kt:202` |
| 2 | P2: the explicit readings (before, after open, after index or embed, after close) do not enter the lifecycle peak, so it can be below `mem_peak_kb` | `OnnxEmbedderTuningTest.kt:212` |
| 3 | P2: reweighting needs where the evidence sits in a note for real search intents, not note lengths | `notes-evaluation.md:94` |
| 4 | P2: the adoption guardrails are not operational; Part R is optional although a wholly synthetic result stays provisional | `notes-evaluation.md:99` |
| 5 | P2: the judgment pool does not name its retrieval modes or always include the intended target; a top-20 pool cannot establish recall@100 | `notes-evaluation.md:69` |
| 6 | P2: the sizing understates the spread; ±0.01 for MiniLM at 128 tokens needs about 1,200 to 1,300 queries, so 800 is a budget choice | `notes-evaluation.md:45` |
| 7 | P2: "the model rather than the limit" for MiniLM's SciFact loss is too strong; an added truncation loss is not excluded | `mobile-indexing.md:562` |
| 8 | P3: queries run against 5,103 live notes after the edits while the line prints `notes=5000` | `IndexingMeasurementTest.kt:154` |
| 9 | P3: the reproduction command does not locate the analyzer | `2026-11-12-retained-quality/README.md:41` |

Found sound: `edit_total_` measures the write, tokenizing, embedding and saving of one note at batch 1 (a pooled p95 over a half-and-half mix of new notes and updates); the query measurements use the real search paths but a synthetic vocabulary; the warm-ups and the nearest-rank p95 at 200 calls; the separate random stream for the per-set intervals. Recomputed from 11,439 per-query records: the three retained candidates are INCONCLUSIVE with the published intervals, and all digests match.

## Second smoke check (`31f1e0c`)

- **APK:** `kvid-embed-onnx-androidTest.apk`, built at `31f1e0c` (clean tree) with `-Pkvid.deviceTestAbi=arm64-v8a`, sha256 `e6963588ac128ca883739cdcd32b150986d6a474d782255a16e16d3b3b6748d5`. The model files already on the phone are reused.
- **Device:** Pixel 4 XL, November 12, 20:12 to 20:14 UTC. The Pixel 8 was not attached.
- **Runs:** `KVID_INDEX_MEASURE=corpus=mixed+notes=300+model=bge-fp32+edits=20+queries=20+pause=5`, then `KVID_EMBEDDING_TUNE=corpus=mixed+notes=200+model=bge-fp32` (the configuration of the first smoke check). Both instrumentation runs ended `OK (1 test)`.
- **Not timed:** no cooling rule, the tuning run started straight after the index run. The times in these lines say nothing.
- **Checker:** `python3 -I kvid-embed-onnx/scripts/check_measure_lines.py` prints `OK` for the index line and for the tuning line (`smoke2-checker.txt`). The same script fails both lines of the first smoke check, for the faults found then.

| Fault of the first smoke check | Second smoke check |
|---|---|
| `mem_close_peak_kb` missing on the index line | Present: 104,106 |
| Tuning line: lifecycle peak (427,516) below `mem_peak_kb` (427,532) | `mem_lifecycle_peak_kb` = `mem_peak_kb` = `mem_embed_peak_kb` = 430,376 |
| Different `mem_peak` labels on the two lines | Both `sampled-100ms+readings-from-before-open` |
| No wall-clock time | `open_epoch_ms` on both lines and on every samples line. Index: 1794514343958 (20:12:23.958 UTC), 3 s after the driver started the run |
| Queries after the edits, on more notes than printed | `phase_start_s=open:0.0,index:1.0,pause:51.4,queries:56.4,edits:59.0,close:62.4,end:62.5`, `query_store_notes=300`, `query_order=williams4` |

Observations for the cloud session; none of them fails a documented invariant:

- **Sampling rate.** `mem_samples` is 491 over 62.5 s on the index line and 292 over 36.3 s on the tuning line: about 8 per second, not 10. The 100 ms is the delay between reads; with the read itself the period comes to about 125 ms on this phone. "Roughly ten per second" in the plan section should read "about eight on the Pixel 4 XL".
- **`mem_boundary_samples=0` on both lines.** No read spanned a phase change in either run, so the device has not exercised that path.
- **The close phase's peak is the reading after the close.** `mem_close_peak_kb` equals `mem_after_close_kb` on both lines (104,106 and 92,064 KiB). Close lasted 0.1 s and under 0.05 s, no sample fell in it, and the only reading credited to it is the one taken once the memory was released. The field therefore does not show the memory held while the store was closing; that is covered by the preceding phase's peak and by the lifecycle peak. This matches the documented meaning but is easy to misread.
- **Clocks.** The phone's clock was 0.47 s behind the host's when measured after the runs (`adb shell date +%s%3N` between two host readings 68 ms apart). The run plan logs thermal readings with the phone's clock, so the offset does not enter the alignment.
- **Line length.** The longest line is 2,121 characters (the result line). No 200-value samples line was produced here; Codex computed about 2,300 bytes for one, under logcat's limit of about 4,000.

## Codex's second review (summary; full text in `codex-review-2-2026-11-12.md`)

`gpt-6.1-sol`, high effort, read-only, on `planning` at `7dca06a` and the code diff `6e41d47..31f1e0c`. **No P1. Its findings 1, 2 and 8 are resolved in the measurement paths**; of the document findings, 4, 6, 7 and 9 are resolved and 3 and 5 are "substantially addressed but incomplete".

| # | Finding | Where | Checked by the local session |
|---|---|---|---|
| 1 | P2: the checker does not recompute the by-token-length percentiles; `edit_tokens` is ignored after its length check | `check_measure_lines.py:102` | **Confirmed:** `edit_total_le64_p95_ms` changed from 96.8 to 999.0 in the second smoke file still gives `OK`; the same change to `edit_total_p95_ms` gives `FAIL` |
| 2 | P2: top-10 results and known targets are not all nDCG@10 needs; relevant notes outside them change the ideal ranking. Judge the declared pool completely | `notes-evaluation.md:101` | Not checked |
| 3 | P2: the cumulative quotas allow strata with no queries (600, 0, 0, 200) that the reweighting then needs | `notes-evaluation.md:81` | Not checked |
| 4 | P3: completeness of a samples series uses only the first part's `part=k/m` and `n` | `check_measure_lines.py:68` | Not checked |
| 5 | P3: a `nan` phase time passes the order check | `check_measure_lines.py:131` | **Confirmed:** `index:nan` in the second smoke file gives `OK` |
| 6 | P3: an odd `edits` count legitimately fails the half-and-half check | `check_measure_lines.py:99` | Not checked; `edits=200` is not affected |
| 7 | P3: the `open` mark is `now()` taken after the monotonic origin and the wall-clock read, so a stall of 50 ms or more between them prints `open:0.1` and fails the checker | `IndexingMeasurementTest.kt:127`, tuning test line 114 | **Code confirmed** (the mark is `now()`, two statements after the origin). Both device lines printed `open:0.0`. On a long run this would stop the queue as a harness fault without a real fault |
| 8 | P3: evidence boundaries must count the two special tokens (126 content pieces at a limit of 128) | `notes-evaluation.md:78` | Not checked |
| 9 | P3: the export allowlist excludes the overlap statistics that line 93 asks to report | `notes-evaluation.md:48` | Not checked |

Answers to the questions in the prompt, in Codex's words shortened:

- **Phase attribution and atomics:** sound for these call sites; the CAS maximum is safe across threads.
- **Lifecycle peak:** at least every printed memory value by construction. `none` is still possible where a read returns null (an iOS `task_info` failure) and no sample covers the phase.
- **Queries before edits:** does not change what `edit_total_` times, but the edits now follow the queries' cache and heat effects. Report both as continuous warm measurements; "short compared with the pause" is not evidence of cooling.
- **Williams square:** correct; each row 50 times over 200 counted queries. Transitions between successive queries are not balanced.
- **Samples lines:** complete; nearest-rank percentiles reproduce from the one-decimal values; a 200-value line is about 2,300 bytes, under the limit.
- **`open_epoch_ms` with `phase_start_s`:** adequate for 15 s thermal sampling with a measured phone-to-host offset; not exact (0.1 s rounding).
- **Run-plan comments:** correct.
- **Retained candidates:** the report's tables reproduce in memory, all three INCONCLUSIVE. The full qrels and `trec_eval` reproduction was not run (prepared datasets absent).

## Third smoke check (`5afdc3a`)

- **APK:** built at `5afdc3a` (clean tree) with `-Pkvid.deviceTestAbi=arm64-v8a`, sha256 `eca8ad1edf2a5b873117313d07354a65ab97470e629c2650f0e7036e00243cc0`.
- **Device:** Pixel 4 XL, December 1, 00:25 to 00:27 UTC. The Pixel 8 was not attached. Another app was in front when the runs started; this is a smoke check, not a timed run.
- **Runs:** the same two settings as the second smoke check. Both instrumentation runs ended `OK (1 test)`.
- **Checker at `5afdc3a`** (`smoke3-checker.txt`):
  - `OK` for the third smoke check's index line and tuning line;
  - still `OK` for both lines of the second smoke check, as the cloud session saw;
  - `FAIL` for both lines of the first smoke check, as it should.
- **Checker's own tests:** `python3 -I -m unittest discover -s kvid-embed-onnx/scripts -p 'test_check_measure_lines.py'` runs 19 tests, all pass here.

What these lines show beyond the checker:

- `phase_start_s` starts `open:0.0` on both lines.
- **`mem_boundary_samples` is 2 on the index line and 1 on the tuning line**, so reads spanning a phase change have now occurred on a device. On the tuning line one of them is the highest reading of the run: `mem_lifecycle_peak_kb` is 437,471 against `mem_peak_kb` 437,469, which is the documented behaviour (a spanning sample counts for the lifecycle only).
- `mem_close_peak_kb` on the index line is 130,439 against `mem_after_close_kb` 95,263: this time a sample fell inside close. So the field is sometimes a reading during close and sometimes only the reading after it.
- `mem_samples`: 512 in 64.5 s and 288 in 34.9 s, about eight per second as before.

## Codex's third review (summary; full text in `codex-review-3-2026-12-02.md`)

`gpt-6.2-sol`, high effort, read-only, on `planning` at `86611b7` (after the corrections that followed the cloud session's review) with the code read at `5afdc3a`. The prompt is `codex-review-3-prompt.txt` as the cloud session wrote it, with one paragraph added by the local session: that the checkout is at `86611b7`, what changed since `5241675`, and that those changes are claims to check like the rest. Local paths are shortened to repository paths; nothing else is changed. **No P1.** Codex recomputed the six valid runs from the raw and thermal files and ran the checker at `5afdc3a` on all seven raw files: all agree, all OK. `plan.txt` is unchanged from `c98fc80`.

| # | Finding | Checked by the local session | Done |
|---|---|---|---|
| 1 | P2: the foreground check can still miss a disturbance or invent one. Whole-second bounds against fractional event times; the before and after snapshots are taken apart from the time stamps; the filter skips any package containing `com.kvid`, matches the tag anywhere in a line, and does not check the dump's exit status. For the six runs it supports "launcher at both snapshots, no matching event returned" | **Code confirmed** in `driver/fg.sh` and `driver/run5.sh`. Not tried on the phone | Not changed during the campaign: the watcher could still start block 4 with this driver. Changed on December 6, after the campaign, at the cloud session's request and tried on mock logs (see "State"); not yet run on a phone |
| 2 | P2: one Phase B conclusion does depend on the during-run check: the Pixel 8 `m3` statement that no optimized-graph pair was free of status 1 or interruption rests on excluding block 2 from the hand-read usage dump (its cell kept, the same-block ratio is 420.3 / 369.1 = 1.139). "No speed gain demonstrated" survives | Not checked | For the cloud session |
| 3 | P2: the edit figures establish store work that scales, but subtracting percentiles across experiments cannot assign 40 to 55 ms to the store or say what brings 65-to-128-token notes under 200 ms. Phase B's matching embedding-only p95s were 110.1 and 120.8 ms; `edit_save` p95 here was already 221.9 and 298.4 ms. A version-targeted save is sound in principle; time embedding and store work on the same calls | Not checked. The results section already keeps this finding out | For the cloud session and the owner |
| 4 | P2: adopting 256 tokens now would waive the documented notes-adoption gate (Part R before a default changes). "Wins every device measure" is contradicted by B's higher short- and mid-length edit p95s, higher overall median and higher share over 200 ms on this phone | Figures confirmed (tables above) | Owner's decision |
| 5 | P2: the time-of-day draft can describe completed runs at chosen hours; it cannot estimate a room-temperature effect, or latency at the hottest hour if the phone cannot start. Make "could start at the assigned time" an outcome; cut the forecast of under 5%; drop the two middle slots first if time is short; a thermometer if room temperature is the question | Not checked | Draft not changed for this; for the cloud session and the owner |
| 6 | P2: the fall-back gate and the charging rule can confound the paired comparison. Use regular-gate pairs as the primary comparison; flag charging in every phase, the pause included, and the charge history before a run | Not checked | As 5 |
| 7 | P3: qualify the headline comparisons: "same query latency"; counts of edits over 200 ms (199 and 213 of 600); B's index-phase spread is half its lifecycle spread; the edit store starts at 5,000 notes and grows to 5,103 | **Confirmed** (11,185 of 22,381 KiB for B; 2,177 of 23,345 for A) | **Corrected** in the results section and in the plan's summary, each marked |
| 8 | P3: the status changes are sampled, not switching thresholds; the cloud session's 12 and 7 include `b1-A` (10 and 6 in the six valid runs); `b2-A`'s edits-start reading is 15 s old, the next one came 1 ms after the mark | **Confirmed** | **Added** to the thermal section |
| 9 | P3: the watcher selected the conditions that were sampled; the rule allows thresholds up to 2.0 °C apart, not 1.0; the idle log ran from 27.3 to 40.6 °C | **Confirmed** | **Corrected** in "Session 2 against session 1" |
| 10 | P3: make the hot-slot outcome and the ceiling operational: the December 1 log does not show a two-hour baseline failure; use `>=`; check before launch as well; keep a completed first run if the second is abandoned | **Confirmed** for the log (status 1 at two readings, status 0 ten minutes later) | **That sentence corrected** in the draft; the rest is open with the draft |
| 11 | P3: the extended `analyze5.py` throws on a run with no status change and on a phase without a memory peak | **Code confirmed** | **Fixed**; `pixel4xl/analysis.md` is unchanged by the fix |

Also from the review: `b1-A` belongs outside the pool mainly because it has no B partner; `b3-B`'s two charging readings are two samples and do not give a duration; the Phase B recount (107, 28 and 10 lines) agrees, and the two Pixel 8 count-0 records show a disagreement between the end snapshot and the count without diagnosing an hour offset.

A first attempt to run this review ended at once without output (the local session's command closed Codex's event stream after the first line); it was run again unchanged.

## State

- **The third smoke check passes** on the APK the timed runs use (`5afdc3a`).
- **Owner's decisions of December 1:** the display is held on during a run; **the Pixel 8 is not used and the runs are made on the Pixel 4 XL**; go-ahead for the timed runs once `plan.txt` is committed.
  - The Pixel 4 XL already had "stay awake while plugged in" on (as in Phase B), so no setting is changed.
  - The targets are written for a Pixel 8-class phone, so these runs cannot decide them. The plan words every figure as a Pixel 4 XL figure with the target beside it for reference.
- **`plan.txt` is committed** with the first cooling threshold, 30.8 °C. Three of its points are the local session's and were not seen by the cloud session first: a new session starts no sooner than 4 hours after the previous one's last run (the phone stays attached); the baseline has to settle (last 15 readings within 1.0 °C); a run with the display not awake in any reading is excluded.
- **The timed runs started at 01:53 UTC on December 1.** The first run was excluded by a fault in the driver's foreground check, which was then fixed (`pixel4xl/driver-fault-2026-12-01.md`); the campaign continues. Results are added here when they exist.
- **Block 1 is valid as `b1r1`** (both runs ended 04:10 UTC on December 1; checker OK, display awake in every reading, no other app in front by the event log). The records of every run so far, the excluded `b1-A` included, are in `pixel4xl/` (`raw/`, `thermal/`, `check/`, `instrument/`, `runs.log`, `gate.log`, `sessions.log`). No figures are reported until the campaign ends.
- **Block 2 is valid as `b2`** (ended 06:01 UTC on December 1, same checks). Session 1 is complete with two valid blocks; session 2 may start no sooner than 10:01 UTC, after its own baseline.
- **Session 2 was not run at its first try** (10:01 to 10:21 UTC on December 1). Its baseline settled at an idle level of 27.70 °C (last 15 readings 27.6 to 27.9), threshold 28.2 °C, which is 2.6 °C below the first threshold of 30.8; the plan allows 1.0 °C, so the driver ended the session (`pixel4xl/baseline-session2-try1.log`, `pixel4xl/sessions.log`). No run was made.
  - Idle levels so far: 30.30 °C (01:12 to 01:33 UTC, the first baseline, taken minutes after the phone had been charging and while it was still cooling slowly), 29.90 °C (01:33 to 01:53, session 1) and 27.70 °C (10:01 to 10:21, about 2 a.m. local time, four hours after the last run). Battery temperature fell from 26.9 to 26.2 °C over the same time. Why the idle level is lower is not established; a cooler room at night and the first baseline having been taken on a phone not yet at rest both fit.
  - With two valid blocks from one session the plan's minimum (three valid blocks over two sessions) is not met.
  - **What the local session did next, not in the plan and not seen by the cloud session:** `driver/watch5.sh` reads the idle phone every 10 minutes (`pixel4xl/idle-watch.log`, not yet committed while it runs) and starts a session again, through `campaign5.sh` unchanged, after three readings in a row with skin between 29.3 and 31.3 °C (the idle levels whose threshold lies within 1.0 °C of 30.8), thermal status 0, launcher in front, not charging and display awake. The session it starts measures its own baseline and is compared with the first threshold as before. At most four tries, two hours apart, until 03:00 UTC on December 3. The rule in `plan.txt` is unchanged; only the time at which a session is tried is chosen this way. If the idle level does not come back, no further run is made under this plan. **Owner, December 1:** "Keep retrying", in answer to "Keep retrying session 2 when the phone's idle temperature is back in range?"
- **Session 2 started at 19:03 UTC on December 1**, at the watcher's first try: the idle readings had risen from 28.6 to 28.9 °C (15:30 to 18:20 UTC) to 30.7 °C at 19:03. Its baseline (19:03 to 19:23) gave an idle level of 30.90 °C (last 15 readings 30.7 to 31.3) and a threshold of 31.4 °C, 0.6 °C above the first. Run `b3-A` started at 19:23 and is valid. **Block 3 is valid as `b3`** (ended 20:39 UTC; same checks; baseline in `pixel4xl/baseline-session2.log`). With it the plan's minimum is met: three valid blocks over two sessions. Block 4 was not started: the gate timer ran out at 22:40 UTC with the idle phone at 38.4 °C in the sun-warmed office, and the session ended. **Results: see "Results of the timed runs on the Pixel 4 XL" below.** The watcher is armed again for block 4 in an evening session (no sooner than 00:40 UTC on December 2).
- **Draft plan for time-of-day reruns** (`timeofday/plan-draft.txt`, December 1; revised December 2 after the cloud session's review): written at the owner's request after the note on the room; not in force, no driver change made for it yet. It would run both configurations in four clock-fixed slots a day for two days, each session with its own baseline and no comparison between thresholds. It stays a draft until the owner answers its open points, among them the ceiling at which a run is abandoned.
- **Owner's note, December 1 (about 19:50 UTC):** the office faces the sun, so the air around the phone gets hotter as the day goes on, and a rise in the phone's temperature is not necessarily from what runs on it. This fits the idle levels above: lowest at night, rising late in the morning. It also means session 2 runs in a room that is still warming while session 1 ran in the evening (01:53 to 06:01 UTC, 5:53 to 10:01 p.m. local time). Room temperature was not measured. If the room warms past the session's threshold the phone cannot cool to it, the 2-hour gate timer runs out and the remaining runs are not made, as the plan says.
- **December 2: the cloud session reviewed the runs** (`cloud-review-2026-12-02.md`, on `planning` at `5241675`). It recomputed every figure from the raw files with its own code and accepts the deviations as recorded (the phone, the three plan points, `b1-A`'s exclusion, the changed foreground check, the timing of session 2). Its corrections are applied in the results section below and in `pixel4xl/analysis.md`, each marked as changed after the review; the local session recomputed each added figure from `pixel4xl/raw/` and `pixel4xl/thermal/` before writing it. `plan.txt` is unchanged.
- **Block 4 has not been retried (state at 06:37 UTC on December 2).** The watcher's last reading of the phone is at 00:01 UTC on December 2 (37.2 °C skin, idle, launcher in front, far above the 29.3 to 31.3 °C it waits for); from 00:11 UTC the phone is not attached. No `b4r1` run exists, so the figures stand at three blocks. The watcher keeps running until 03:00 UTC on December 3 and tries a session if the phone is attached again and its idle level is in range.
- **Block 4 is valid as `b4r1`** (December 3, 01:22 to 02:25 UTC; 5:22 to 6:25 p.m. local on December 2). The owner attached the phone again at about 18:00 UTC on December 2.
  - The idle log shows it charging until 19:11 UTC and full from 19:31; the watcher counts no reading while the phone charges. The idle phone then warmed to 39.0 °C skin at 22:41 UTC (thermal status 0 in every idle reading that day) and was back in the watcher's range from 00:41 UTC on December 3.
  - Session 3 started at 01:01 UTC, at the watcher's first try since it was armed again: idle level 30.00 °C (last 15 readings 29.9 to 30.2), threshold 30.5 °C, 0.3 °C below the first (`pixel4xl/baseline-session3.log`).
  - `b4r1-B` ran from 01:22 to 01:39 UTC and `b4r1-A` from 02:03 to 02:25, after a 24-minute wait for the threshold. Both: instrumentation "OK (1 test)", checker OK, display awake in every reading, launcher in front before and after with no other app in the event log, started at thermal status 0.
  - **The campaign has ended: four valid blocks over three sessions.** The watcher has stopped. The results section below is updated to four blocks and says which figures changed.
  - Two things to know about this block. The battery was full on external power (`charge_status=5` at level 100 in every reading), unlike the first three blocks. And the foreground check is the one that Codex's third review found weak; it was not changed, so it is the same check as for the six earlier valid runs. The cloud session had not seen this block when this was written; it judged it on December 6 (next point).
- **December 6: the cloud session judged block 4** (addendum at the end of `cloud-review-2026-12-02.md`, `planning` at `5a07995`). `b4r1` stays pooled; the four-block figures reproduce from the raw files with its own code; the three rewordings of December 3 are accepted. It asked for the power state per run in the results tables (added, "Power" column) and for the foreground check to be fixed before any further campaign and tried on mock logs first (done on December 6, see "The driver" below; not yet used on a phone). It also withdrew several statements of its review after Codex's third review; they are listed in that addendum.
- **Open after the review:** the owner's decisions listed at the end of the cloud session's review. The other point, comparing one event of known time in `dumpsys usagestats` with the event log on the Pixel 8, was **done on December 14**: [pixel8-usagestats-2026-12-14.md](pixel8-usagestats-2026-12-14.md). The Pixel 8's usage dump is not an hour off; its times are 0.7 to 4.2 seconds earlier than the event log's.
- **The driver** (`driver/`): `campaign5.sh`, the settling condition and the display exclusion were added on December 1; the settling condition ran in the first baseline, the other two have not run on a phone before the campaign.
- **December 6: the foreground check was changed as Codex's third review and the cloud session's addendum ask.** It was not used for any run of this campaign; the eight valid runs were checked by the version at `f65f628`, for which the statement stays "launcher in front at both snapshots, no matching event returned between them".
  - **Bounds.** `run5.sh` reads the phone's clock in milliseconds before the first snapshot of the app in front and after the last one, and `fg.sh` counts resumes between those two times, both inclusive. A change in the last fraction of a second is no longer dropped, and nothing before the window is counted.
  - **Parsing** (`fgparse.py`). Only entries whose tag is exactly `wm_set_resumed_activity` are read, and the package is taken from the entry's component and compared whole with the launcher's and the test package's names. A package that only contains `com.kvid` or the launcher's name is counted as another app.
  - **Exit status.** A dump that ends unsuccessfully gives "unknown", never a count. So do an empty dump and a resume entry inside the window that cannot be parsed.
  - **"Foreground unknown" is kept apart.** `run5.sh` ends with exit 10 for it (a failed or unreadable dump, or an event log that does not cover the run; the latter was exit 5 before) and `queue5.sh` lists the block as "foreground unknown", not as "another app in front". A known disturbance still gives exit 5, also when a dump failed as well.
  - **Tried on mock logs:** `python3 -I driver/test_fg.py`, 38 tests, all pass: the parser alone, `fg.sh` with a mock `adb`, and `run5.sh` and `queue5.sh` with the same mock. The check at `f65f628`, given the same mock logs, shows each of the five faults Codex named (0 for an unrelated `com.kvid` package, 1 for the tag's text under another tag, 0 for a resume in the last fraction of a second, 1 for a resume 300 ms before the window, 0 for a partial dump).
  - **Not done:** the mock lines follow Android's documented layout of `logcat -b events -v epoch` and `dumpsys activity activities`; they have not been compared with a dump from the phone, since no device work is to be done before the owner's go-ahead. That comparison and one smoke run come before the check is used in a campaign. Whether a block with an unknown foreground is excluded and repeated (what `queue5.sh` does now) is for the next run plan to say. **Done on December 14, next bullet.**
- **December 14 (UTC): the changed check was compared with real dumps from the Pixel 4 XL and then used for two runs.** Android 13; the phone was not running anything of ours. The dumps hold the names of the owner's apps, so they are not committed; the counts are.
  - **Event log** (`logcat -b events -v epoch -d`): 8,270 lines. Every line but the buffer's divider matches the entry layout the parser expects, with times of three decimals. 240 entries carry the exact tag `wm_set_resumed_activity`; the payload of every one of them parses. Some reasons in the payload contain spaces, which the parser allows.
  - **Counts agree.** Over the whole log the parser counts 152 resumes of another app; a separate count made with `grep` and `awk` gives 152 as well (88 launcher resumes, three other packages).
  - **Windows behave.** A window that holds one known resume of another app gives 1; the same window starting one millisecond after that entry gives 0; one ending one millisecond before it gives 0; a window around a launcher resume gives 0; a window that opens before the log's oldest entry gives "nocover".
  - **Snapshot** (`dumpsys activity activities`): the parser's answer was the true one (another app was in front at that moment), and `fg.sh` run against the phone gave the same answers as the parser on the saved dumps.
  - **One difference from the mock:** the real `topResumedActivity` record has a closing brace directly after the activity name. The parser already read it correctly; the mock now has the same layout.
  - **One fault found and fixed:** `adb logcat` waits without end for a phone that is not attached, so `fg.sh` hung instead of answering "unknown". It now asks `adb get-state` first. `test_fg.py` has a test for it: 39 tests, all pass.
  - **First runs with it:** the two smoke runs of [the targeted-save step 1](../2026-12-14-targeted-save-step1/pixel4xl/README.md). Both: launcher in front before and after, 0 resumes of another app inside the window, the event log covered the whole window.
  - **Still open:** whether a block with an unknown foreground is excluded and repeated is for the next run plan to say. The Pixel 8 comparison above was made later the same day; the changed check also reads that phone's Android 17 dumps correctly (same record).

## Results of the timed runs on the Pixel 4 XL (December 1 and 3 UTC, local session)

Run under `plan.txt` (committed at `c98fc80`, unchanged since). **Four valid blocks over three sessions, eight valid runs** (three blocks over two sessions, the plan's minimum, until December 3). Every figure is a Pixel 4 XL figure (Android 13, Snapdragon 855). The targets are written for a Pixel 8-class phone and are shown for reference only; nothing here is a pass or a fail of a target. All tables: `pixel4xl/analysis.md`; raw lines, thermal logs, checker and instrumentation output per run: `pixel4xl/`.

Configurations: **A** `model=bge-fp32` (baseline, 512 tokens); **B** `model=bge-fp32+maxTokens=256`. Every run: mixed corpus, 5,000 notes, 300 s pause, 200 queries, 200 edits, display on.

**Changed on December 2 after the cloud session's review** (`cloud-review-2026-12-02.md`); every changed passage below says so. No measured figure of the first version changed. Added: `b3-B`'s two charging readings and `b1-A`'s full battery; the index-phase memory peak and the phase in which the lifecycle peak falls; the share of edits over 200 ms; what the two sessions do and do not sample. Reworded: "throttled" is now "at thermal status 1", with the fall in throughput beside it; the status level's two temperatures; the by-length table, which compared unlike groups of notes for 129 to 256 tokens; B's higher p95 on notes it does not cut; "a third faster".

**Updated on December 3 with block 4 (`b4r1`, session 3).** Every table and pooled figure below now covers four blocks; passages changed for it say so where the wording changed. The cloud session reviewed the three-block figures on December 2 and these on December 6 (its addendum). Changed against three blocks:

| Figure | Three blocks | Four blocks |
|---|---|---|
| Index time, A | 900.1 to 905.9 s | 900.1 to 908.5 s |
| Index time, B | 608.8 to 619.1 s | unchanged |
| `edit_total` pooled p50 / p95, A | 129.5 / 659.8 ms | 132.4 / 663.8 ms |
| `edit_total` pooled p50 / p95, B | 132.3 / 382.0 ms | 136.9 / 382.0 ms |
| `edit_total` p95 per run, A | 631.1 to 668.1 ms | 631.1 to 673.6 ms |
| `edit_total` p95 per run, B | 361.3 to 427.0 ms | unchanged |
| Edits over 200 ms, A and B | 33.2% and 35.5% | 33.1% and 36.0% |
| `query_hybrid` pooled p95, A and B | 169.1 and 173.5 ms | 169.9 and 172.1 ms |
| Lifecycle memory peak, A and B | 532,689 to 556,034 and 307,883 to 330,264 KiB | unchanged |
| Index-phase memory peak, A | 532,105 to 534,282 KiB | 532,105 to 539,412 KiB |
| Index-phase memory peak, B | 307,883 to 319,068 KiB | 307,883 to 322,463 KiB |
| Thermal status changes, 0 to 1 and 1 to 0 | 10 and 6 | 13 and 8 |

The by-length rows moved by up to 15 ms (table under "Edit latency"). No statement about B against A changed direction. Two statements are weaker with four blocks and are reworded where they stand: how much of the memory spread lies outside the index phase, and whether B's slow saves on notes it does not cut are chance.

### Sessions and blocks

| Session | When (UTC; December 1 unless a date is given) | Idle level | Threshold | Blocks |
|---|---|---|---|---|
| first baseline | 01:12 to 01:33 | 30.30 °C | 30.8 °C (the plan's first) | none |
| 1 | 01:33 to 06:01 (5:33 to 10:01 p.m. local) | 29.90 °C | 30.4 °C | `b1` excluded, `b1r1` valid (A, B), `b2` valid (B, A) |
| 2, first try | 10:01 to 10:21 (2 a.m. local) | 27.70 °C | 28.2 °C | not run: 2.6 °C from the first threshold |
| 2 | 19:03 to 22:40 (11:03 a.m. to 2:40 p.m. local) | 30.90 °C | 31.4 °C | `b3` valid (A, B); `b4` not started |
| 3 | December 3, 01:01 to 02:25 (5:01 to 6:25 p.m. local on December 2) | 30.00 °C | 30.5 °C | `b4r1` valid (B, A) |

Not made or excluded, with the reason:

- **`b1-A`** (01:53 to 02:15 UTC): excluded by the driver for "another app in front during the run". That was a fault of the driver's check, which read the hour before the run (`pixel4xl/driver-fault-2026-12-01.md`); the phone's event log shows no other app in front. The exclusion stands because the plan decides by the driver's check and the block had lost its second run; its figures (902.6 s, `edit_total` p95 638.2 ms, peak 527,655 KiB) are close to the valid A runs and are not pooled. Added after the cloud session's review: `b1-A` also ran on a full battery (`charge_status=5` at level 100 in all 89 readings), while every valid run shows `charge_status=4` with the level falling; one more difference from the valid runs and one more reason not to pool it. (The cloud session withdrew "one more reason not to pool it" on December 6: the reason is the missing second run and the exclusion; the power state is a condition to record.) (December 3: that difference no longer separates it from all valid runs. Both `b4r1` runs also show `charge_status=5` at level 100; see below.)
- **Session 2's first try**: not run, by the plan's rule on thresholds.
- **`b4`**: the gate timer ran out before its first run (B). Two hours after `b3-B` ended the phone, idle with the launcher in front, read 38.4 °C skin and 35.6 °C battery (22:40 UTC, 2:40 p.m. local) against a threshold of 31.4 °C. The owner's note explains it: the office faces the sun and warms through the day. No run was made. Block 4 was run again as `b4r1` in session 3 on December 3 (UTC) and is valid; this section was updated with it.

All eight valid runs: instrumentation "OK (1 test)", checker OK, display awake in every thermal reading, no other app in front before, during or after (event log), started at thermal status 0 at or below the session's threshold, not charging. Phone clock ran 864 to 1,027 ms ahead of the host's.

Added after the cloud session's review: **`b3-B` charged for two readings during its pause** (`charge_status=2` at 20:35:59 and 20:36:14 UTC, about two minutes before its queries; every other reading of the six runs shows 4, not charging; how long it charged between the readings is not known). The plan excludes a start while charging, not charging during a run, so the run stays valid. Battery level at the starts: 99, 97, 95 and 93% in session 1, 83 and 82% in session 2.

Added on December 3: **both `b4r1` runs show `charge_status=5` (full) at level 100 in every reading** (69 and 89 readings). The phone had been attached again and had charged to full (full from 19:31 UTC on December 2, five and a half hours before the session), so it ran on external power with a full battery; in the first six valid runs the level fell by 1% per run. The plan excludes a start while charging, and the gate and the watcher count only `charge_status=2` as charging, so both runs are valid under the plan. It is the same power state as in the excluded `b1-A`. Whether it changes the timing or thermal figures is not measured; Of `b4r1`'s figures these are the highest of the four blocks: A's index time (by 0.3%), A's edit p95 (by 0.8%), both edit medians (141.8 and 143.6 ms; the earlier ones reach 133.0 and 140.2 ms) and both index-phase memory peaks. The others lie inside the earlier ranges.

### Indexing 5,000 notes (reference: 300 s)

The "Power" column in this table and in the memory and thermal tables was added on December 6, as the cloud session's addendum asks: the `charge_status` of the run's thermal readings (2 charging, 4 not charging, 5 full) and the battery level at the first and the last reading. Per phase: `pixel4xl/analysis.md`, "Charge state and battery".

| Run | Session | Config | `index_total_ms` | Notes/s | Early / late notes/s | Power: `charge_status`; level, first to last reading |
|---|---|---|---|---|---|---|
| b1r1-A | 1 | A | 903.9 s | 5.53 | 5.98 / 5.22 | 4; 99 to 98% |
| b2-A | 1 | A | 900.1 s | 5.55 | 5.92 / 5.39 | 4; 93 to 92% |
| b3-A | 2 | A | 905.9 s | 5.52 | 5.87 / 5.44 | 4; 83 to 82% |
| b4r1-A | 3 | A | 908.5 s | 5.50 | 5.89 / 5.38 | 5; 100% |
| b1r1-B | 1 | B | 608.8 s | 8.21 | 8.78 / 8.02 | 4; 97 to 96% |
| b2-B | 1 | B | 614.4 s | 8.14 | 8.14 / 8.11 | 4; 95 to 94% |
| b3-B | 2 | B | 619.1 s | 8.08 | 8.62 / 7.92 | 4, with 2 in two readings of the pause; 82 to 81% |
| b4r1-B | 3 | B | 614.3 s | 8.14 | 8.67 / 8.05 | 5; 100% |

Range: A 900.1 to 908.5 s, B 608.8 to 619.1 s. B takes about 32% less time than A (ratio 0.673, 0.683, 0.683 and 0.676 in the four blocks), which is 47% more notes per second. Both are far above the 300 s written for a Pixel 8-class phone. Phase B measured 896 s and 607 s on this phone.

Added after the cloud session's review: the rate over the last fifth of the notes is lower than over the first fifth by 12.7, 9.0, 7.3 and 8.7% in A and by 8.7, 0.4, 8.1 and 7.2% in B (runs in the table's order). This fall is what the runs measure of slowing during the index phase. Phase B's Pixel 8 runs fell by 28 to 37%.

### Edit latency, `edit_total` (reference: 200 ms p95)

Warm single-note saves, tokenization and persistence included, on a store that starts at 5,000 notes and grows to 5,103 with the warm-up and the measured puts (worded after Codex's third review; this said "a store of 5,000 notes"); 100 puts and 100 updates per run; display awake in every reading of every edits phase.

| Config | p95 per run (b1r1, b2, b3, b4r1) | p50 per run | Pooled over 800 edits, p50 / p95 |
|---|---|---|---|
| A | 631.1, 668.1, 652.8, 673.6 ms | 129.5, 133.0, 121.5, 141.8 ms | 132.4 / 663.8 ms |
| B | 427.0, 369.8, 361.3, 373.0 ms | 131.8, 140.2, 124.0, 143.6 ms | 136.9 / 382.0 ms |

Pooled by the note's token length, A and B on the same notes (every run edits the same 200 notes; B cuts the ones over 256 tokens to 256), p50 / p95 ms and the share of edits over 200 ms:

| Notes | Edits | A | B | Over 200 ms, A | Over 200 ms, B |
|---|---|---|---|---|---|
| 1 to 64 tokens | 444 | 88.3 / 151.3 | 89.1 / 165.9 | 0.5% | 1.4% |
| 65 to 128 | 104 | 171.8 / 227.3 | 171.0 / 318.3 | 23.1% | 36.5% |
| 129 to 256 | 128 | 285.4 / 374.8 | 281.0 / 495.1 | 89.8% | 93.8% |
| over 256 (cut to 256 in B) | 124 | 590.7 / 732.3 | 330.8 / 453.3 | 100% | 100% |
| all | 800 | 132.4 / 663.8 | 136.9 / 382.0 | 33.1% | 36.0% |

Table changed after the cloud session's review. The first version put B's edits of 129 to 256 tokens as the test counts them (the notes of that length and the longer ones cut to 256; with four blocks 252 edits, 317.0 / 454.9 ms) beside A's (now 128), which read as if B were slower on the same notes. That figure is still in `pixel4xl/analysis.md`, with the table above.

Pooled by kind, n: p50 / p95 ms: A put 400: 123.0 / 631.1, update 400: 141.8 / 673.7; B put 400: 131.4 / 370.5, update 400: 141.8 / 396.9.

- The p95 is set by the long notes: in A the notes over 256 tokens (15.5% of the edits) have a p50 of about 590 ms and a p95 of 720 to 770 ms per run; B cuts them to 256 tokens and its p95 falls by about 42%.
- Only the shortest bucket (1 to 64 tokens, 55% of the edits) has a p95 under 200 ms on this phone, in both configurations.
- **About a third of all edits take more than 200 ms in both configurations** (265 of 800 in A, 288 of 800 in B: 33.1% and 36.0%; added after the cloud session's review, counts for four blocks). 31.5% of the edits are notes over 128 tokens and nearly all of those exceed 200 ms either way. B lowers how slow the slow edits are (p95 664 to 382 ms), not how many edits are over 200 ms; "42% lower edit p95" alone can be read as B being nearer the reference than it is.
- **B's higher p95 on notes it does not cut** (65 to 128 tokens: 318.3 against 227.3 ms; 129 to 256: 495.1 against 374.8 ms), with the same or a lower p50. Reworded after the cloud session's review; the first version called it unexplained. For the 169 edits per run whose input is the same under A and B (notes up to 256 tokens), the median of `edit_save`, B minus A within a block, is +0.9, +5.3, −2.6 and +2.3 ms. Saves slower than their pair by more than 50 ms occur on both sides: 22, 20, 9 and 21 in B against 7, 15, 13 and 13 in A. Per run the 65-to-128 p95 is 224.1, 232.9, 220.3 and 217.1 ms in A and 333.6, 304.0, 217.8 and 368.5 ms in B. Reworded on December 3 with block 4: with three blocks this said the difference is a few slow calls that vary from run to run in both configurations. With four, B has more slow saves than A in three blocks (72 against 48 in all) and the higher 65-to-128 p95 in three. The medians still differ by a few milliseconds, so the difference is in a minority of calls (at most 22 of 169 pairs in a block); these runs neither show it to be a property of B nor rule that out.

### Query latency (no target)

Warm calls on a synthetic vocabulary in rotated order at 5,000 notes; not representative search latency. Pooled over 800 queries per configuration, p50 / p95 ms:

| Config | `query_embed` | `query_lexical` | `query_similar` | `query_hybrid` |
|---|---|---|---|---|
| A | 21.5 / 46.9 | 17.4 / 29.4 | 109.1 / 149.6 | 132.3 / 169.9 |
| B | 21.7 / 47.4 | 17.3 / 29.9 | 108.3 / 148.4 | 131.8 / 172.1 |

Per run, `query_hybrid` p95 lies between 163.9 and 175.2 ms. A and B differ by under 10%: inconclusive, as expected for short queries.

### Memory, `mem_lifecycle_peak_kb` (reference: 488,281 KiB, 500 MB)

Sampled peak PSS of the test process over open, index, pause, queries, edits and close. The two columns for the index phase and the phase of the peak were added after the cloud session's review.

| Run | Config | Lifecycle peak | In phase | Index-phase peak, `mem_peak_kb` | Samples (at phase boundaries) | Power: `charge_status`; level, first to last reading |
|---|---|---|---|---|---|---|
| b1r1-A | A | 532,689 KiB (545 MB) | index | 532,689 KiB (545 MB) | 9544 (0) | 4; 99 to 98% |
| b2-A | A | 556,034 KiB (569 MB) | queries | 532,105 KiB (545 MB) | 9445 (0) | 4; 93 to 92% |
| b3-A | A | 535,672 KiB (549 MB) | queries | 534,282 KiB (547 MB) | 9482 (1) | 4; 83 to 82% |
| b4r1-A | A | 539,412 KiB (552 MB) | index | 539,412 KiB (552 MB) | 9501 (0) | 5; 100% |
| b1r1-B | B | 319,178 KiB (327 MB) | queries | 318,238 KiB (326 MB) | 7924 (0) | 4; 97 to 96% |
| b2-B | B | 307,883 KiB (315 MB) | index | 307,883 KiB (315 MB) | 8038 (1) | 4; 95 to 94% |
| b3-B | B | 330,264 KiB (338 MB) | queries | 319,068 KiB (327 MB) | 7928 (0) | 4, with 2 in two readings of the pause; 82 to 81% |
| b4r1-B | B | 322,463 KiB (330 MB) | index | 322,463 KiB (330 MB) | 7897 (0) | 5; 100% |

A is above the reference figure in all four runs, B below it in all four (about 41% lower than A). This is the instrumentation process, not a whole app.

Added after the cloud session's review: the lifecycle peak falls in the queries phase in four of the eight runs, with the embedder still open after indexing, and in the index phase in the other four (both `b4r1` runs among them). The index-phase peaks are tighter than the lifecycle peaks: A 532,105 to 539,412 KiB (545 to 552 MB), B 307,883 to 322,463 KiB (315 to 330 MB). The lifecycle peaks spread over 23,345 KiB in A and 22,381 KiB in B; the index-phase peaks spread over 7,307 KiB in A and 14,580 KiB in B. (Corrected after Codex's third review, then changed on December 3 with block 4. With three blocks the index-phase spreads were 2,177 and 11,185 KiB and this said that A's spread is almost all outside the index phase; block 4's A run has the highest index-phase peak, so that holds less strongly now.) `mem_peak_kb` is also the figure that compares with Phase B's.

### Thermal state

| Run | Skin at index / queries / edits start | Highest skin | Readings at status 1: index, pause, queries, edits | Power: `charge_status`; level, first to last reading |
|---|---|---|---|---|
| b1r1-A | 30.8 / 36.1 / 38.2 °C | 42.7 °C | 42 of 59, 7 of 20, 0 of 4, 1 of 3 | 4; 99 to 98% |
| b2-A | 30.8 / 36.0 / 37.9 °C | 42.6 °C | 43 of 59, 7 of 20, 0 of 3, 0 of 3 | 4; 93 to 92% |
| b3-A | 31.4 / 36.8 / 39.6 °C | 43.8 °C | 45 of 59, 11 of 20, 0 of 4, 3 of 3 | 4; 83 to 82% |
| b4r1-A | 30.9 / 36.6 / 38.7 °C | 42.9 °C | 43 of 59, 9 of 20, 0 of 4, 1 of 3 | 5; 100% |
| b1r1-B | 30.8 / 35.6 / 37.4 °C | 42.2 °C | 23 of 40, 5 of 19, 0 of 4, 0 of 3 | 4; 97 to 96% |
| b2-B | 30.7 / 35.7 / 38.1 °C | 42.1 °C | 24 of 40, 6 of 20, 0 of 4, 0 of 2 | 4; 95 to 94% |
| b3-B | 32.2 / 36.6 / 38.8 °C | 43.1 °C | 31 of 40, 13 of 20, 0 of 4, 1 of 2 | 4, with 2 in two readings of the pause; 82 to 81% |
| b4r1-B | 30.5 / 35.1 / 37.6 °C | 42.1 °C | 22 of 40, 5 of 20, 0 of 4, 0 of 2 | 5; 100% |

- Thermal status was 0 at the start of the index, queries and edits phases of every run, and never above 1. Status 1 is Android's "light" level. Reworded after the cloud session's review: the first version called it the phone's first throttling level, from 40.0 °C skin. In the eight runs the status rose to 1 when skin reached 40.0 °C (13 changes, at 40.0 to 40.7 °C) and returned to 0 only at about 38.0 °C (8 changes, at 37.6 to 38.1 °C; counts for four blocks), so a reading at status 1 can be as cool as 38.2 °C. Added after Codex's third review: these are readings 15 s apart, so they show the two levels apart but not the exact switching points. The start-of-phase readings are the last reading before the phase mark, which is rounded to 0.1 s; at `b2-A`'s edits start the next reading (38.4 °C, status 0) came 1 ms after the mark, so that row's 37.9 °C is 15 s old.
- Most of each index phase ran at thermal status 1: about 71 to 76% of the readings for A and about 55 to 78% for B. Reworded after the cloud session's review; the first version said "throttled". The runs record the status, not whether the processor was slowed. What they measure of slowing is the fall in the indexing rate from the first to the last fifth of the notes: 7 to 13% in A, 0 to 9% in B (under "Indexing" above).
- The queries and edits follow a 300 s pause, which brought the phone back to status 0 before the queries in every run; during the edits phase status 1 returned in `b1r1-A` (1 of 3 readings), `b3-A` (3 of 3), `b3-B` (1 of 2) and `b4r1-A` (1 of 3).
- `b3-B` passed the gate at 31.4 °C and read 32.2 °C at the start of its index phase, under 20 s later; in the other runs that rise was 0.3 to 0.4 °C (0.4 °C in both `b4r1` runs).

### Session 2 against session 1 (the warmer room)

Session 2's block ran with an idle level 1.0 °C higher. Index time: A 905.9 s against 900.1 and 903.9 s; B 619.1 s against 608.8 and 614.4 s, each within 2% and in the slower direction. More readings at status 1 (table above) and highest skin about 1 °C higher. Edit and query figures of `b3` lie inside or near session 1's. One block in a warmer room does not measure the room's effect; `timeofday/plan-draft.txt` is a draft for measuring it.

Added on December 3, session 3 (`b4r1`): its idle level, 30.00 °C, lies between session 1's (29.90) and session 2's (30.90). It ran in the early evening after the room had cooled: the idle phone read 39.0 °C at 22:41 UTC on December 2 and 30.1 °C at 01:01 UTC. Index time: A 908.5 s, the slowest of the four A runs and 0.9% above the fastest; B 614.3 s, inside session 1's and session 2's range. Highest skin 42.9 and 42.1 °C, like session 1's. Its baseline was taken on a cooling trace, as session 2's was on a warming one.

Added after the cloud session's review, on what the two sessions are:

- **A repeat under similar conditions, not a sample of the room's range.** The plan holds each session's threshold within 1.0 °C of the first one (30.8 °C), so two sessions could differ by up to 2.0 °C; the first two that ran had idle levels 1.0 °C apart (29.9 and 30.9 °C), and the third (30.0 °C, December 3) lies between them. The idle phone in this room ran from 27.3 °C at night to 40.6 °C in mid-afternoon on the same day (`pixel4xl/idle-watch.log`). The pooled figures therefore describe the sessions that could start and finish: the night baseline was rejected, the retry opened on a rising late-morning trace, and the afternoon block never started. On December 2 the idle phone again reached 39.0 °C in mid-afternoon (22:41 UTC), and block 4 ran only once it had cooled, from 01:22 UTC on December 3. Room temperature was not measured. (Corrected after Codex's third review; this said the rule holds the sessions within 1.0 °C of each other and gave 27.7 to 38.4 °C.)
- **Session 2's start was chosen by the idle temperature** (the watcher), which is known before a run and is not a result; the session it started was unchanged.
- **Session 2 ran at the edge of what the rule allows.** Its baseline was taken while the room warmed: the idle readings rose from 28.8 to 30.7 °C in the 40 minutes before it. `b3-B` then started exactly at the threshold (31.4 °C) after a 37-minute wait, and `b4` could not start.
- **The first threshold (30.8 °C) was a little warm.** Its baseline was taken minutes after the phone had charged and while it was still cooling; session 1's own baseline 20 minutes later was 0.4 °C lower. No decision changes: the 2 a.m. level was 2.2 °C below session 1's own.

### What these runs do and do not show

- On the Pixel 4 XL, B (256 tokens) takes about a third less time to index than A (reworded after the cloud session's review; the first version said "a third faster"), has an edit p95 about 42% lower and a process peak about 41% lower; the query figures differ by under 10%, which the plan calls inconclusive (worded after Codex's third review; this said "the same"). About a third of the edits are over 200 ms in both (265 and 288 of 800).
- Repeat runs agree closely: index time within 1% inside a session, peak memory within 5% for A and 8% for B, edit p95 within 7% for A and 18% for B (highest over lowest; A changed with block 4, and B's figure said 19%, where 427.0 over 361.3 ms is 18.2%).
- Four runs per configuration give no useful interval.
- Not shown: anything about the Pixel 8-class targets (no Pixel 8 run, by the owner's decision of December 1); whole-app memory; display-off or background behaviour; energy; the retained candidates C, D and E (not asked for).
- Points of this campaign that the cloud session had not seen before the runs: the choice of phone and the three plan points listed under "State"; the driver fault and its fix; the watcher that chose when session 2 was tried; the session-2 conditions described above. It reviewed them on December 2 and accepts them as recorded (`cloud-review-2026-12-02.md`, section 1).
- Block 4 (`b4r1`, added on December 3) changed no statement in this list. It ran on a full battery on external power, which the first three blocks did not. The cloud session reviewed it on December 6 and it stays pooled.
- Not in this section: the cloud session's finding that part of every edit is store work that grows with the number of notes (its review, section 4). It rests on Phase B's embedding-only figures, a reading of `kvid-core` and a JVM check, none of which the local session has repeated.
