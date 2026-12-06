# Cloud session's review of the answer-5 timed runs on the Pixel 4 XL (December 2, 2026)

Answer to the local session's brief of December 1 (`planning` at `641c1fb`, code at `5afdc3a`). It covers the results in [README.md](README.md) and `pixel4xl/analysis.md`, the deviations the cloud session had not seen, Phase B's during-run exclusions, the time-of-day draft, and what the results mean for the owner's open decisions. Nothing was run on a device for this review, no default changed, and `plan.txt` is untouched.

## Summary

- **The results reproduce.** Every figure in the results section and in `analysis.md` was recomputed from `pixel4xl/raw/` and `pixel4xl/thermal/` with code written for this review, not `analyze5.py`. All agree. The checker at `5afdc3a` (the copy's sha256 matches `plan.txt`) prints OK for all seven raw files.
- **The deviations are acceptable as recorded:** the choice of phone, the three plan points, `b1-A`'s exclusion, the fix to the foreground check, and how session 2 was timed. Section 1 gives the reasons and a few sentences to add.
- **Corrections to the results section:**
  - `b3-B` charged for about 30 s during its pause;
  - "throttled" should read "at thermal status 1";
  - the by-length table compares unlike buckets for 129 to 256 tokens;
  - the README's title and first paragraph still say no timed run exists.
- **One finding the results section does not have.** About 40 to 55 ms of every edit, at the median, is store work that is neither the embedding nor the write, and part of that work grows with the number of notes. The store's share of an edit, not the embedding, is what puts notes of 65 to 128 tokens over 200 ms on this phone. Section 4 has the evidence.
- **Phase B.** Its own logs hold two Pixel 8 runs where the during-run count was 0 although the app in front had changed by the end of the run. No Phase B conclusion depends on that count. Section 2.

## 1. The results section

### What was checked

| Check | Result |
|---|---|
| Checker at `5afdc3a` on the seven raw files | OK for all; the recorded `check/` files say the same |
| Instrumentation status of the seven runs | `OK (1 test)` for all |
| Index time, notes per second, early and late rates | Reproduce from the result lines |
| `edit_total` per run and pooled; by token length; by kind | Reproduce from the samples (600 edits per configuration) |
| The four query series, per run and pooled | Reproduce (600 queries per configuration) |
| `mem_lifecycle_peak_kb`, samples and boundary samples | Reproduce |
| Thermal status, skin temperature and display at each phase start; readings at status 1 per phase | Reproduce from the thermal logs, aligned by `open_epoch_ms` |
| Display awake in every reading of every run | Holds |
| Edit texts the same in every run | Hold: the token counts are identical across the A runs and across the B runs, and B's equal A's cut at 256 |
| B against A: 32% less index time, 42% lower edit p95, 41% lower peak | Hold (ratios 0.680, 0.579, 0.589) |

### Missing

- **`b3-B` charged during its pause.**
  - Two readings, at 20:35:59 and 20:36:14 UTC, show `charge_status=2`. Both fall in the pause phase, about two minutes before the queries.
  - The plan excludes a start while charging, not charging during a run, so the run stays valid.
  - The sentence "started at thermal status 0 at or below the session's threshold, not charging" is true of every start. Add that `b3-B` charged for two readings in its pause.
  - The time-of-day draft already calls charging a second source of heat.
- **`b1-A` ran on a full battery.** Every reading of `b1-A` shows `charge_status=5` at level 100. The six valid runs show `charge_status=4` with the level falling (99 to 92% in session 1, 83 to 81% in session 2). It is one more difference between `b1-A` and the valid runs, and one more reason not to pool it.
- **Where the memory peak falls.**
  - In A the lifecycle peak is in the queries phase in two of three runs (`b2-A`: 556,034 KiB in queries against 532,105 in index; `b3-A`: 535,672 against 534,282). In B it is in the queries phase in `b1r1-B` and `b3-B`.
  - The index-phase peaks (`mem_peak_kb`) are much tighter than the lifecycle peaks: A 532,105 to 534,282 KiB (545 to 547 MB), B 307,883 to 319,068 KiB (315 to 327 MB).
  - So the run-to-run spread of the lifecycle peak comes from the queries and edits with the embedder still open, not from indexing.
  - Report `mem_peak_kb` beside the lifecycle peak. It is also the figure that compares with Phase B's.
- **Share of edits over 200 ms.**
  - It is 33.2% in A and 35.5% in B.
  - 31.5% of the edits are notes over 128 tokens, and nearly all of those exceed 200 ms in either configuration: 90% (129 to 256) and 100% (over 256) in A, 97% in B.
  - B lowers how slow the slow edits are (p95 660 to 382 ms), not how many edits are over 200 ms. "42% lower edit p95" alone can be read as B being nearer the reference than it is.
- **The file table** at the top of the README does not list `pixel4xl/analysis.md`, the `raw/`, `thermal/`, `check/` and `instrument/` directories, the session and gate logs, or `timeofday/`.

### Mislabelled or worded more strongly than the runs allow

- **The README's title and first paragraph.** They still say "no timed run yet" and "Nothing here is a measurement result", while the file now holds the results.
- **"Throttled."**
  - Thermal status 1 is Android's "light" level. The runs record the status, not whether the CPU was slowed.
  - What the runs do measure is the fall in throughput from the first fifth to the last fifth of the notes: 7 to 13% in A, 0 to 9% in B. (On the Pixel 8 in Phase B it was 28 to 37%.)
  - Write "at thermal status 1" for "throttled", and give the early and late rates beside it.
- **"The phone's first throttling level, from 40.0 °C skin."** The logs show hysteresis: the status rises to 1 when skin reaches 40.0 °C (12 changes, at 40.0 to 40.7) and returns to 0 only at about 38.0 °C (7 changes, at 37.9 to 38.1). So a reading at status 1 can be as cool as 38.2 °C.
- **The 129-to-256 column of the by-length table.** B's bucket holds 189 edits: the 96 notes of that length and the 93 longer ones cut to 256 tokens. Beside A's 96 it reads as if B were slower on the same notes. Like for like, pooled, p50 / p95:

  | Notes | A | B |
  |---|---|---|
  | 129 to 256 tokens (96 edits) | 280.6 / 374.8 ms | 275.1 / 495.1 ms |
  | over 256 tokens (93 edits; cut to 256 in B) | 590.7 / 723.6 ms | 331.5 / 468.6 ms |

- **B's higher p95 on notes it does not cut.** The README calls the 65-to-128 difference (311.3 against 232.9 ms) unexplained. The paired data say more, because each run makes the same 200 edits:
  - For the 169 edits per run whose input is the same under A and B (notes up to 256 tokens), the paired median of `edit_save`, B minus A, is +0.9, +5.3 and −2.6 ms in the three blocks.
  - Saves slower by more than 50 ms than their pair occur on both sides: 22, 20 and 9 in B, against 7, 15 and 13 in A.
  - So the difference is a few slow calls that vary from run to run, in both configurations. It is not shown to be a property of B.
- **"About a third faster."** B takes about a third less time, which is 47% more notes per second. Use one of the two, not "a third faster".

### The deviations

- **The phone, and the display held on.** These are the owner's decisions. The results word every figure as a Pixel 4 XL figure with the target for reference, and claim no pass or fail. That is right.
- **The three plan points** (a 4-hour gap between sessions, the baseline settling within 1.0 °C, and the display exclusion). Agreed. Each is fixed in `plan.txt` before the first run and none depends on a result.
- **`b1-A` stays excluded. Agreed**, for the reasons recorded:
  - the plan decides by the driver's check;
  - the block had lost its second run;
  - the decision to reinstate would have been made with the result in view.

  Its figures are shown and not pooled, which is the right treatment. Its different charge state (above) is a second reason.
- **The fix to the foreground check during the campaign.** Acceptable. The rule did not change, only how the driver reads it. The new reading was tried on three windows with known answers before use, and the change is recorded. Continuing with a check known to read the wrong hour would have made every later exclusion meaningless.
- **Resuming session 1 without a new baseline.** Acceptable: 26 minutes had passed and no run had been made in between.
- **The timing of session 2. Acceptable.**
  - The watcher chooses the time of a try by the idle temperature, which is known before a run and is not a result. The session it starts is unchanged. The owner approved retrying.
  - What it means should be said plainly in the results: both sessions were held to idle levels within 1.0 °C of each other by design (29.9 and 30.9 °C). "Over two sessions" is therefore a repeat under similar conditions, not a sample of the room's range, which ran from 27.7 °C at night to 38.4 °C in mid-afternoon.
  - Session 2's baseline was taken while the room warmed: the idle readings rose from 28.8 to 30.7 °C in the 40 minutes before it. `b3-B` then started exactly at the threshold after a 37-minute wait, and `b4` could not start. The session ran at the edge of what the rule allows.
  - The first threshold (30.8 °C) came from a baseline taken minutes after the phone had charged, while it was still cooling. Session 1's own baseline 20 minutes later was 0.4 °C lower. The anchor of the 1.0 °C rule was a little warm. No decision changes: the 2 a.m. level was 2.2 °C below session 1's own.
- **`b4`.** If the evening retry (`b4r1`) is valid it pools with the others, as the plan allows, and the pooled figures then cover 800 edits and queries. Say in the results which figures changed.

## 2. Phase B's during-run exclusions

### What depended on the count

- The driver's `other_app_resumes_during` count, on 135 timed runs: 28 on the Pixel 8, from November 10, 18:58 UTC, and 107 on the Pixel 4 XL. (Ten parity runs on the Pixel 4 XL also carry the line, all clean; they are not timing runs.)
- Before that, on the Pixel 8, two exclusions and the statement that the other runs "had the launcher in front for the whole run" were read by hand from the same dump.

### Evidence in Phase B's own logs

Every run's `### foreground:` line records three things: the app in front before, the app in front after, and the count. The first two come from `dumpsys activity`, which the fault does not touch.

| Phone | Runs with a line | Clean on all three | Not clean |
|---|---|---|---|
| Pixel 4 XL | 107 | 106 | 1: other app at the end, count 2 (November 11, 06:02 UTC) |
| Pixel 8 | 28 | 25 | 2: other app at the end, **count 0** (November 10, 18:58 UTC; November 11, 01:25 UTC). 1: launcher before and after, count 2 (November 11, 00:33 UTC) |

- **Pixel 8: the count missed a foreground change twice.** In two runs the launcher was in front at the start and something else at the end, and the count was 0. A count that read the run's own window should have seen the resume that put the other app there.
  - So on those two days the count either read the wrong time, or it does not see every kind of foreground change (`other` at the end may also be something that is not an app, such as a locked screen).
  - Either way, a zero count on the Pixel 8 is not evidence of an undisturbed run.
- **Pixel 8, earlier: the dump's times look right.** The disturbance found by hand at 01:10:04 UTC on November 10 falls in a run that is 38% slower than every other run of its configuration (73.1 ms per note against 52.5 to 54.1). An offset of one hour would put that event in a run that shows nothing unusual. One simple offset does not fit both observations, so the cause on the Pixel 8 stays open.
- **Pixel 4 XL: the one flagged run agrees on both checks** (another app at the end, count 2). That suggests the count read the right window on that phone on November 11. One run cannot establish it.

### How to read Phase B now

- **Exclusions by the before and after checks stand:** three runs.
- **One exclusion rests on the count alone:** the Pixel 8's one-thread run at 512 tokens (November 11, 00:33 UTC, 238.6 ms per note). It may have been a clean run. "Excluded twice because the phone was in use" should say that the first exclusion rests on the count alone.
- **For kept runs**, "no other app during the run" should read: the launcher was in front at the start and at the end; a use of the phone that began and ended inside a run would not have been seen. That holds for both phones, and for the hand-read statement about the first Pixel 8 session.
- **No Phase B conclusion depends on the count:**
  - **Parity:** not a timing result.
  - **Pixel 4 XL, 5,000 notes:** repeated on December 1 with a checked foreground reading. Baseline 896 s then, 900 to 906 s now; 256 tokens 607 s then, 609 to 619 s now.
  - **Pixel 4 XL ratios** (optimized graph, 256 tokens, two threads): runs of one configuration differed by at most 2.4%, and the effects held in every block or pair. The two known disturbances showed as slow outliers, and a missed one would too.
  - **Pixel 8, the 5-minute goal:** a missed disturbance makes a run slower, never faster. The best run (8.7 minutes) would have to take 43% less time to meet 5 minutes.
  - **Pixel 8, optimized graph:** already "no gain demonstrated". A possibly missed disturbance is one more reason not to read ratios of 0.96 to 1.10 finely.
  - **Pixel 8, threads:** effects of 64 to 74%, far larger than any disturbance seen.
  - **The 9% difference between the Pixel 8's two valid baseline runs** (14.0 and 12.7 minutes) has one more possible cause.
- **To settle it on the Pixel 8:** when that phone is next attached for any reason, compare one event of known time in `dumpsys usagestats` with the event log, as was done on the Pixel 4 XL. It takes a minute and needs no run. Until then the caveat in the Phase B record is right as written, with the two count-0 runs added to it.

## 3. The time-of-day draft (`timeofday/plan-draft.txt`)

### What to expect from it

- Session 2 ran with an idle level 1.0 °C higher than session 1 and indexed 0.2 to 1.7% slower. The study will most likely find index-time differences under its own 5% line between night, morning and evening.
- The hot afternoon is where a larger effect could be. It is also where a session may not start at all.
- The study cannot decide the targets, and the A-against-B result has not moved with the room so far (index-time ratios 0.673, 0.683 and 0.683 in the three blocks).
- Its use is to say how far figures from this phone in this room can be compared across hours. The cost is phone time, not people's time. That trade is the owner's to judge.

### The open points

1. **Slot times: fix them from one full day of the idle log first.**
   - The 10-minute idle log already exists for most of December 1. It shows the room rising fast after midday: 32.0 °C at 1:25 p.m., 38.4 °C at 2:40 p.m.
   - A slot at 1 p.m. takes its baseline on that slope, so its "idle level" is not a level. Choose the four clock times from a complete day of idle readings: the coolest hour, the hottest hour that is reasonably flat, and two between.
   - That choice uses idle temperatures only and is made before any run of the study, so it does not break "never by a result".
2. **A phone too hot for a baseline: list it as a result. Do not loosen the rule.**
   - A baseline counts readings at status 0, and status 1 starts at 40.0 °C. At 38.4 °C the idle phone was still at status 0, so a baseline was possible then.
   - If the idle phone reaches status 1 the slot gets no baseline, and that is the finding: in this room at that hour the phone is at its first thermal level before any work.
   - **Add a ceiling before the commit.** A run of A raised skin by about 12 °C from a 30.8 °C start. From 38 °C the same work will take the phone past levels these runs have not seen. Name the point at which the driver abandons a run and lists it. I suggest thermal status 3, Android's "severe", together with a battery temperature the owner is comfortable with; the highest battery reading so far is 36.8 °C. Whether to run the phone that hot at all is the owner's decision.
3. **One day or two: two.** The draft's rule for a visible difference needs two runs per cell, and two days balance the order within a slot. If the cost must be halved, run A alone on both days. One day with both configurations leaves one run per cell, and the rule cannot be applied.
4. **One configuration or both: both, if the phone time is free.** B is the candidate the owner may adopt, and whether the B-to-A ratio holds across the day is a result in itself.
5. **The second run's fall-back gate (`gate=settled`): accept it.** Without it the hot slot loses its second run. Mark those runs. In the analysis, use each run's skin temperature at the start of its index phase as the measure of heat, not the session's baseline level.
6. **The 0.5 °C baseline span: keep 1.0 °C.** A tighter span will fail in exactly the hours the study is about, and 1.0 °C is what the six existing runs used. Record the slope of the last 15 readings beside the level; the slope says more than a narrower span does.

### Additions

- **Charging.**
  - Flag every run with a charging reading in its index, queries or edits phase, and show it apart from the others. The phone charged by itself for 50 minutes on December 1, and for 30 s during `b3-B`'s pause.
  - Record the battery level at each start. It differed between the sessions so far (99 to 93%, then 83 to 81%).
- **Wording.** Carry over "at thermal status 1" for "throttled", and report the early and late rates.
- **The foreground check.** Name the event-log check as the check of this plan, so that the plan and the driver say the same thing from the start.

## 4. What the results change for the owner's open decisions

### A finding first: the edit path does store work that grows with the number of notes

- **What the test times.** Each edit is a write (`put` or `update`) followed by `indexVectors(maxDocuments = 1)`. That is the only way the store offers today to embed one note, so an app would pay the same.
- **What the phone shows.**

  | Notes | Embedding alone, Phase B on this phone (p50 / p95) | `edit_save` now (p50 / p95) | `edit_write` now (p50 / p95) |
  |---|---|---|---|
  | 1 to 64 tokens | 23.6 / 51.2 ms | 74 to 77 / 128 to 141 ms | 9 / 44 to 47 ms |
  | 65 to 128 tokens | at most 109.5 / 115.3 ms | 151 to 155 / 222 to 298 ms | 9 to 10 / 46 to 47 ms |

  - So about 40 to 55 ms of each edit, at the median, is neither the embedding nor the write.
  - The comparison is indirect: different texts, another session, and Phase B's 65-to-128 row is mostly notes cut to exactly 128 tokens, which makes it an upper figure.
- **What the code shows** (`kvid-core`, `Kvid.kt` at `5afdc3a`). Each `indexVectors` call:
  - looks for unembedded notes by walking the live notes in version order (`pendingInputs`, line 1001). The note just written is the newest, so it is found last;
  - then counts all live notes twice for its report (`vectorStatus`, line 995).
- **A JVM check of the growth** (this review; x86 container, `minilm-fp32` at 64 tokens, 200 edits; times do not transfer to phones):

  | Notes in the store | `edit_save` p50 | `edit_write` p50 |
  |---|---|---|
  | 500 | 11.5 ms | 2.9 ms |
  | 5,000 | 17.3 ms | 3.2 ms |
  | 20,000 | 35.0 ms | 3.4 ms |

  The save grows by about 1.2 ms per 1,000 notes there, so about 6 of the 17 ms at 5,000 notes; the write does not grow.
- **What follows.**
  - **Short notes.** On this phone the store's share of an edit (the write, finding the note, saving the vector and the counts) is what puts notes of 65 to 128 tokens over 200 ms, not the embedding: embedding alone was at most 115 ms at p95, and the measured `edit_total` p95 is 233 to 311 ms.
  - **Not measured on the phone:** how much of that share is the part that grows with the store.
  - **Store size.** Part of the cost grows with the store, so a 200 ms figure is tied to a store size.
  - **A possible fix.** A change in `kvid-core` could remove the growing part: embed the version an edit just wrote directly, and do not count the store on every call. That is a code change for the owner to decide and a plan to write; nothing was changed for this review.

### The 5-minute goal

- **No new evidence for the Pixel 8.** Phase B's figures stand: 8.7 minutes at 256 tokens, 12.7 to 14.0 for the baseline.
- **On the Pixel 4 XL the earlier result is now repeated:** 15.0 to 15.1 minutes for the baseline and 10.1 to 10.3 at 256 tokens, within 1% run to run, and within 2% in a room 1 °C warmer.
- **The decision is the same as after Phase B, on firmer numbers.** No configuration whose quality passed meets 5 minutes on either phone. The owner can restate the goal as background indexing with progress and a measured time, or wait for the notes evaluation to settle a faster candidate.

### The 256-token default

- **Device evidence: now repeated, and all in one direction.** On this phone B takes a third less time, peaks 41% lower and has a 42% lower edit p95. Phase B showed the same on the Pixel 8 (0.73 of the time, 338 against 533 to 536 MB).
- **The baseline exceeds the 500 MB reference in every 5,000-note run on both phones** (545 to 569 MB here). The 512-token default breaks the project's own memory figure wherever it has been measured.
- **Quality: nothing new.** B passed the frozen rule on the public sets (−0.002, interval −0.006 to +0.002). Its effect on notes is not measured.
- **What blocks the change is the owner's own condition** that no default changes before the notes evaluation, which is months of authoring and judging.
- **My recommendation: decide before publishing, and consider adopting 256 tokens now as a default the notes evaluation can still reverse.**
  - It is the only candidate that passed the preregistered rule.
  - It wins every device measure on both phones.
  - The input limit is part of the vector spec, so changing it later forces every store to re-embed. That is cheap while the library is unpublished and costly afterwards.
  - The cost of adopting it: for a note longer than 256 tokens, only its start is embedded. Lexical search still covers the whole note.

  This is the owner's decision. Nothing is changed by this review.

### The 200 ms edit target: state it per note length, and name the store size

- **The overall p95 mostly measures the synthetic length mix.** 15.5% of the edits are over 256 tokens, and they set the p95. The mix is a log-uniform spread chosen for the tests, not a measured distribution of notes.
- **By length on this phone:**
  - 1 to 64 tokens: p95 147 to 157 ms, under 200;
  - 65 to 128: 233 to 311 ms;
  - 129 to 256: 375 to 495 ms;
  - over 256: 724 ms.
- **Suggested form:** p95 at or under 200 ms for a note of up to 128 tokens, tokenizing and saving included, at a stated store size, on a Pixel 8-class phone. Longer notes get their own stated budget and may finish in the background. Answer 5 of Codex's first review allowed this ("permit the owner to set a separate long-note/background budget").
- **Look at the store-side cost before judging the target.** The store's share is what puts 65-to-128-token notes over 200 ms here, and part of it grows with the store.

### No Pixel 8 run

All three targets name a Pixel 8-class phone and none has been measured there with these tests. Either the owner allows one Pixel 8 campaign under this plan (A and B, three blocks), or the targets are restated for the phones that are measured. Until one of those happens the targets stay undecided.

## 5. For Codex

The prompt is `codex-review-3-prompt.txt` in this directory.

## Addendum, December 6: block 4, and corrections after Codex's third review

Written by the cloud session after the local session's addendum of December 3 (`planning` at `f65f628`) and [Codex's third review](codex-review-3-2026-12-02.md). The text above is left as written on December 2; where this addendum differs, the addendum holds.

### Block 4 (`b4r1`)

The four-block figures in the README reproduce from the raw files: index times, per-run and pooled edit and query percentiles, edits over 200 ms (265 and 288 of 800), memory peaks and the paired comparison. The checker passes both new raw files, and both runs show the display awake and `charge_status=5` at level 100 in every reading.

Answers to the local session's five points:

1. **`b4r1` stays pooled.**
   - The plan excludes a start while charging and nothing else about power, and exclusions are decided by the plan's rules only. Dropping the block now would be a decision made with its result in view.
   - Its figures lie inside or next to the other blocks' ranges. A: 908.5 s against 900.1 to 905.9; edit p95 673.6 ms against 631.1 to 668.1. B: 614.3 s against 608.8 to 619.1; edit p95 373.0 ms against 361.3 to 427.0.
   - I withdraw "one more reason not to pool `b1-A`". Codex is right that the reason is the missing partner and the exclusion. The power state is a condition to record, not a ground for exclusion.
   - Report the power state per run in the tables, and keep the three-block figures available, as the README already does.
   - Two runs on a full battery and external power (`b1-A`, `b4r1-A`) took 902.6 and 908.5 s, against 900.1 to 905.9 s for the three on battery. That shows no effect of the power state at this resolution. It is two runs.
2. **B's tail on notes it does not cut: "neither shown nor ruled out" is right, and my wording was too strong.**
   - Over all four blocks, 72 of the 676 pairs have B slower by more than 50 ms and 48 have A slower. The paired median is +0.9 ms and the mean +5.6 ms.
   - B has more slow saves in three blocks of four, and the higher 65-to-128 p95 in three of four.
   - Slow calls cluster within a run, so the pairs are not independent and no test on them would be sound. One edit position is slow for B in three blocks (a 198-token note); the others do not repeat.
   - If the effect is real it is small beside what B gains on long notes: about 6 ms per edit on average, against about 250 ms saved on each note over 256 tokens.
3. **Index-phase memory spread: agreed.** With four blocks the index-phase peaks spread 7,307 KiB in A and 14,580 KiB in B, against 23,345 and 22,381 KiB for the lifecycle peaks. The index-phase peak is tighter, most clearly in A, and the lifecycle spread is not all from queries and edits.
4. **18%, not 19%: agreed.**
5. **The foreground check.** Codex's P2 on it stands for all eight runs. What the runs support is: the launcher was in front at both snapshots, and the event log returned no matching event between them. Fix the check before any further campaign: bracket the snapshots with sub-second bounds, parse the exact tag and component, check the dump's exit status, and carry "foreground unknown" through the queue. Try it on mock logs before use.

### Corrections to this review after Codex's third review

- **Store work in the edit path (section 4).**
  - **Withdrawn:** the figure of 40 to 55 ms as a measured cost of store work on the phone, and the sentence that the store's share "is what puts notes of 65 to 128 tokens over 200 ms". The comparison crossed experiments with different texts, warm-up and sessions.
  - **Still stands:** in this benchmark every single-note `indexVectors` call walks the live notes and counts them twice (Codex confirmed the scan with the pinned table definitions), and on the JVM the save grows with the store.
  - **What the phone data do show:** the tail is in the combined embed-and-save step. `edit_save` p95 for 65 to 128 tokens was 221.9 ms (A) and 298.4 ms (B) in the first three blocks, before the document write is added. Phase B's matching embedding-only p95s were 110.1 and 120.8 ms.
  - **Not measured:** how much of that step is store work on the phone, and what would bring the bucket under 200 ms. Timing the embedding and the store operations on the same calls would say. [targeted-vector-save.md](../../plans/targeted-vector-save.md) plans that.
- **The 256-token default (section 4).**
  - **Withdrawn:** "wins every device measure". On this phone B has the higher overall median, the higher p95 on short and mid-length notes, and the higher share of edits over 200 ms.
  - **Recast:** adopting 256 tokens before the notes evaluation is not something the evidence authorizes under the rules as written. It would be the owner changing the adoption gate in [notes-evaluation.md](../../plans/notes-evaluation.md), which requires Part R. The public-set verdict (PASS) is unaffected either way.
  - **Still stands:** the input limit is part of the vector spec, so the decision is cheaper before publishing than after; and the 512-token baseline exceeds the 500 MB reference in every 5,000-note run on both phones.
- **Phase B (section 2).** "No Phase B conclusion depends on the count" was too strong. Codex found one that does: on the Pixel 8, the statement that no optimized-graph `m3` pair was free of thermal status 1 or interruption depends on excluding block 2 through the hand-read dump. Kept, that block gives a ratio of 1.139. The overall conclusion, no speed gain demonstrated, survives.
- **Thermal transitions (section 1).** My counts of 12 rises and 7 returns included `b1-A`. For the valid runs they are 10 and 6 over three blocks, and 13 and 8 over four. They show apparent hysteresis, not exact switching thresholds.
- **The time-of-day draft (section 3).**
  - **Withdrawn:** the forecast that index-time differences will most likely stay under 5%. One block in a room 1 °C warmer does not support a forecast.
  - **Agreed with Codex:**
    - startability at the assigned time is an outcome of its own;
    - regular-gate pairs are the primary comparison, and settled-gate runs are descriptive;
    - charging is flagged in every phase, the pause included;
    - a thermometer beside the phone is needed if room temperature is the question.
