# Answer-5 measurements: smoke checks, Codex's reviews, run plan (November 12 to December 1, 2026; no timed run yet)

For "Measurements added for the targets in answer 5" in [docs/plans/mobile-indexing.md](../../plans/mobile-indexing.md). Local session. Code: `phase-5-mobile-indexing` at `6e41d47` (first smoke check), `31f1e0c` (second) and `5afdc3a` (third), clean tree each time. **Nothing here is a measurement result.** The first smoke check (`6e41d47`) found two reporting faults and Codex found the cause of one of them. The cloud session fixed them at `31f1e0c`, and the second smoke check passes on that commit. Codex's second review then found gaps in the checker and a fragile open mark; the cloud session fixed those at `5afdc3a`, and the third smoke check passes there. The owner then decided to hold the display on and to make the runs on the Pixel 4 XL, not the Pixel 8. The timed runs still wait for that phone's idle baseline, the frozen plan and the owner's go-ahead.

| File | Content |
|---|---|
| `smoke-pixel4xl-index.txt` | Raw `[kvid-index-measure]` line of the smoke run (300 notes, 20 edits, 20 queries, 5 s pause) |
| `smoke-pixel4xl-tune.txt` | Raw `[kvid-embedding-tune]` line of one tuning run |
| `smoke2-pixel4xl-index.txt`, `smoke2-pixel4xl-tune.txt` | Second smoke check, APK at `31f1e0c`: the `[kvid-index-measure]` line with its nine `[kvid-index-samples]` lines, and the `[kvid-embedding-tune]` line, as `logcat` printed them |
| `smoke2-checker.txt` | Output of `check_measure_lines.py` (at `31f1e0c`) on the second smoke files, and on the first ones for comparison |
| `smoke3-pixel4xl-index.txt`, `smoke3-pixel4xl-tune.txt`, `smoke3-checker.txt` | Third smoke check, APK at `5afdc3a`, and the output of the checker at `5afdc3a` on the third, second and first smoke files |
| `codex-review-2026-11-12.md`, `codex-review-prompt.txt` | Codex's review of the measurement code, the retained candidates' quality and the notes-evaluation proposal, and the prompt it was given. Local paths are shortened to repository paths; nothing else is changed |
| `codex-review-2-2026-11-12.md`, `codex-review-2-prompt.txt` | Codex's second review: the fixes at `31f1e0c` and the revised documents. Local paths shortened as before |
| `driver/` | The driver for the timed runs, as tried on the Pixel 4 XL. Serials are passed in the environment |
| `plan.txt` | The run plan for the timed runs on the Pixel 4 XL at `5afdc3a`, committed before the first timed run and not changed afterwards |
| `pixel4xl/driver-fault-2026-12-01.md` | A fault in the driver's foreground check, found after the first timed run: what it did, the fix, and what it may mean for Phase B |
| `pixel4xl/baseline-session1.log` | Session 1's own baseline (threshold 30.4 °C) |
| `pixel4xl/baseline-first.log` | The idle baseline that gives the plan's first cooling threshold (30.8 °C) |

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
- **Session 2 started at 19:03 UTC on December 1**, at the watcher's first try: the idle readings had risen from 28.6 to 28.9 °C (15:30 to 18:20 UTC) to 30.7 °C at 19:03. Its baseline (19:03 to 19:23) gave an idle level of 30.90 °C (last 15 readings 30.7 to 31.3) and a threshold of 31.4 °C, 0.6 °C above the first. Run `b3-A` started at 19:23 and is valid. **Block 3 is valid as `b3`** (ended 20:39 UTC; same checks; baseline in `pixel4xl/baseline-session2.log`). With it the plan's minimum is met: three valid blocks over two sessions. Block 4 follows in the same session if the phone cools to the threshold within the gate timer.
- **Draft plan for time-of-day reruns** (`timeofday/plan-draft.txt`, December 1): written at the owner's request after the note on the room; not in force, not seen by the cloud session, no driver change made for it yet. It would run both configurations in four clock-fixed slots a day for two days, each session with its own baseline and no comparison between thresholds.
- **Owner's note, December 1 (about 19:50 UTC):** the office faces the sun, so the air around the phone gets hotter as the day goes on, and a rise in the phone's temperature is not necessarily from what runs on it. This fits the idle levels above: lowest at night, rising late in the morning. It also means session 2 runs in a room that is still warming while session 1 ran in the evening (01:53 to 06:01 UTC, 5:53 to 10:01 p.m. local time). Room temperature was not measured. If the room warms past the session's threshold the phone cannot cool to it, the 2-hour gate timer runs out and the remaining runs are not made, as the plan says.
- **The driver** (`driver/`): `campaign5.sh`, the settling condition and the display exclusion were added on December 1; the settling condition ran in the first baseline, the other two have not run on a phone before the campaign.
