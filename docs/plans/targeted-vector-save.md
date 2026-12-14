# Plan: save one note's vector without walking the store

_Written December 6 by the cloud session, for the owner. It follows the store work found in the edit path during the answer-5 runs ([cloud review](../measurements/2026-11-12-answer5/cloud-review-2026-12-02.md), section 4 and the addendum). No default changes, and the bulk `indexVectors` keeps its behaviour._

_Revised December 7 after [Codex's review of this plan](targeted-vector-save-codex-review-2026-12-06.md) (no P1, six P2, three P3). All nine findings and its four answers to the open points are taken up. The parts that changed most: the call targets version ids, a call that inserts nothing leaves no trace, the first step uses marks inside the real call, and the phone comparison is replicated. No code is written yet._

## The problem

An app that wants semantic search to cover a note as soon as it is saved has one call today: `indexVectors(embedder, maxDocuments = 1)` after the write. In `kvid-core` (`Kvid.kt` at `5afdc3a`) that call does three things besides embedding:

1. **Finds a note.** `pendingInputs` (line 1001) walks the live notes in version order, looking for one without a vector. In the benchmark the note just written is the newest and the only pending one, so it is found last. In a general store an older pending note wins, so the call may not embed the note the app just wrote.
2. **Saves the vector** in a short transaction (`storeVectors`, line 1016), only if the version is still current.
3. **Counts the store twice** for its report (`vectorStatus`, line 995): one join over all embedded live notes and one count of all live notes.

Steps 1 and 3 grow with the number of notes.

### What is measured, and what is not

- **JVM** (x86 container, `minilm-fp32` at 64 tokens, 200 edits): `edit_save` p50 is 11.5 ms with 500 notes, 17.3 ms with 5,000 and 35.0 ms with 20,000. `edit_write` p50 is 2.9, 3.2 and 3.4 ms. The 23.5 ms between the smallest and the largest store is an observed contrast between store sizes. It is not a measured component, and not a predicted saving.
- **Pixel 4 XL, 5,000 notes, four blocks:** `edit_save` p95 for notes of 65 to 128 tokens is 212.6 ms at 512 tokens and 309.9 ms at 256. Embedding alone had a p95 of 110.1 and 120.8 ms for the same lengths in Phase B, with different texts, warm-up and sessions.
- **Not measured:** how much of an edit on the phone is store work, and whether the bulk lookup and the counts matter in bulk indexing. The archived timings isolate neither.

So the records support removing the ordered walk and the whole-store counts from the single-note path. They do not say how much that buys on a phone. Step 1 measures it before anything else is built.

## Design

### A targeted call, by version id

```kotlin
/** What one targeted save did. embedded + skipped == the number of distinct ids given. */
data class VectorSaveReport(val embedded: Int, val skipped: Int)

/**
 * Embeds and stores the vector of each given version that is still current and has none.
 * Looks at no other version.
 */
suspend fun indexVersions(embedder: Embedder, versionIds: List<VersionId>): VectorSaveReport
```

- **By version id** (Codex's first P2; open point 1).
  - With a document id, an update landing between the caller's commit and the lookup would make the call embed a version the caller did not write, and report success for it.
  - `update` already returns the `VersionId`. For `put`, the caller captures it inside the same write transaction, and calls `indexVersions` after the commit:

    ```kotlin
    val versionId = store.transaction { get(put(text))!!.version.versionId }
    store.indexVersions(embedder, listOf(versionId))
    ```

  - A `get` after `put` has returned would leave the same race. The README example and the benchmark both use the form above, and the benchmark's `edit_write` timer includes the capture.
- **A distinct name** (Codex's second P3). `DocumentId` and `VersionId` are typealiases of `String` and `Long`, so overloads on collections of them would clash on the JVM. A new name also keeps `store::indexVectors` unambiguous. The parameter is a `List`, which has a documented Swift bridge.
- **How it works.**
  1. The guards run first, also for an empty list: open handle, not read-only, not inside a transaction.
  2. Ids are deduplicated.
  3. For each batch of at most `MAX_EMBED_BATCH` ids, one read snapshot loads the canonical stored title and body of those that are current and have no vector. The lookup is by primary key.
  4. The embedder runs outside the store gate, and the vectors are validated and normalized as in the bulk call.
  5. One write transaction rechecks the spec and inserts by the captured version id, only for versions still current.
- **The report** (open points 2 and 3).
  - `embedded` counts actual inserts.
  - `skipped` counts every other distinct id: unknown, deleted, superseded, already embedded, or lost to a concurrent caller at write time.
  - An unknown id is a skip, not an error. A delete racing the call is an ordinary miss.
- **A batch that inserts nothing leaves no trace** (Codex's second P2).
  - Today's helper records a missing spec before it knows whether any vector is inserted, and every maintenance commit advances `commit_seq`, which expires cursors.
  - The targeted write records the spec only together with at least one insert. If it inserted nothing it rolls back, so the spec and `commit_seq` are untouched.
  - The bulk call keeps its present behaviour.
- **Cancellation** (Codex's second P2).
  - The call checks for cancellation after embedding, and again after acquiring the gate, before the non-cancellable write begins.
  - Once a batch has started committing it completes. A caller cancelled at that moment may not receive the report for work that is durable.
  - Earlier batches survive a later batch's failure.
  - The KDoc says all three.
- **What a caller should know** (documented, not solved here):
  - two callers with the same spec can both compute the same embedding, and only one insert wins;
  - a later update removes a vector this call committed, so the report describes what the call committed, not the store's state afterwards;
  - embedding a later edit is that edit's own call;
  - calls in flight across `resetVectors()` are not fenced.
- **The bulk call is unchanged** (open point 4): its signature, oldest-first order, retry after a missed insert, `maxDocuments = 0` behaviour and its required `pending` count. The measurement harness uses `pending` to end indexing.

### Not in this plan

- **A pending queue table,** maintained by every write, would make the bulk lookup and the count cheap too. It changes the file format and every write path. Whether those cost anything in bulk indexing is not measured.
- **A call by document id** ("index whatever is current"). It can be added under its own name if a use for it appears.
- **Embedding inside the write.** The store keeps embedding outside its gate and vectors optional.
- **Coalescing concurrent embeddings** of one version.

### Noticed, outside this plan

No suspend function of `kvid-core` or `kvid-embed-onnx` carries `@Throws`. Under Kotlin's Objective-C export a suspend function without it passes only cancellation to Swift, so a store error such as `NotFound` or `EmbeddingMismatch` reaching a Swift caller would end the process. This applies to the whole API, not only the new call. It needs its own check against the generated header and a Swift call, and an owner decision. The new call follows whatever is decided there.

## Steps

### 1. Measure the split inside the real call

- **Marks, not a replay** (Codex's fourth P2). A test-side replay embeds a second time on a warm model and changes SQLite's cache and lock order, so it cannot separate the original call.
- **Where.** `kvid-core` gets opt-in monotonic marks around the real lookup, `embedder.embed`, the maintenance write and the final status read of `indexVectors`.
  - They are behind a `@RequiresOptIn` annotation, off unless a collector is installed.
  - **They live on the study branch only and are never merged to `main`.**
- **In the test.** `IndexingMeasurementTest` installs the collector for the edits phase. Samples are buffered per edit and printed after the phase, as `[kvid-index-samples]` series.
- **The residual** (Codex's fifth P2). The four spans need not sum to `edit_save`: argument and spec checks, input-list building, vector validation and normalization, and lock waits fall outside them.
  - The test records, per edit, `edit_save` minus the four spans.
  - "Store work" is defined as lookup + write + status read. The residual is reported beside it and not folded into it.
  - Bucket summaries come from the per-edit samples. Component p95s do not add, and are not subtracted from each other.
- **Overhead.** One run with marks against one without, on the JVM and in the phone smoke: `edit_save` medians, same settings.
- **Runs.** One JVM sweep (500, 5,000 and 20,000 notes) and one phone smoke run. They validate the split and describe those runs. They do not establish repeatable per-bucket phone figures.

**Decision after step 1 (owner).** The split says how much of an edit is store work on the phone. The targeted call is still worth having for stores that grow and because it embeds the note the app wrote. Whether the phone comparison of step 4 is worth its phone time depends on the split.

### 2. Implement `indexVersions`

On a new branch from `main`, `phase-5-targeted-vector-save`, in `kvid-core` only, with the unit tests below. It can merge to `main` on its own once reviewed.

### 3. Extend the measurement test

- **Setting:** `editpath=scan|targeted`, default `scan`.
  - `scan` keeps today's call, timing boundaries, corpus, seeds, warm-up and validation.
  - `targeted` captures the version id in the write transaction and calls `indexVersions`. It asserts one insert and no skip per edit, and checks the store's completeness after the measured loop, with no per-edit global count.
- **The line** (Codex's first P3) keeps `config=` verbatim and adds an effective `editpath=` field.
- **The checker:**
  - accepts archived lines without the field as scan;
  - requires the field on new lines;
  - rejects duplicate, empty or invalid values;
  - cross-checks the field against `config=`;
  - checks any emitted split: series lengths, alignment with the edits, and accounting within rounding.

  Its tests cover legacy, implicit and explicit scan, targeted, malformed and contradictory records.
- **Branches.** The study branch merges the reviewed core change before it can measure `targeted`.
- **Not interchangeable.** Lines from an instrumented APK are not pooled with the answer-5 lines.
- **A new smoke check** follows.

### 4. Measure the difference

- **JVM, cloud session.** Both paths at 500, 5,000 and 20,000 notes, three repeats each.
  - **Criterion** (Codex's third P3, replacing "flat"): the targeted path's `edit_save` median at 20,000 notes exceeds its median at 500 notes by less than 3 ms in every repeat. The scan path's difference was 23.5 ms.
- **Phone, local session, only after the owner's decision above** (Codex's sixth P2). A run plan in the style of `plan.txt`, committed before the first run. This plan fixes its outline:
  - **Configurations:** S `editpath=scan` and T `editpath=targeted`, both at 256 tokens with 5,000 notes. The index, pause and query phases are identical to answer-5's.
  - **Blocks:** two runs per block, in the orders ST, TS, ST, TS. At least four valid blocks over at least two sessions.
  - **Pinned:** the APK, the model and the settings.
  - **Recorded:** the power state, and the temperature and thermal status at the start of the edits.
  - **Foreground check:** the one fixed at `9439846`, after it has been compared with a dump from the phone.
  - **Primary outcome:** per block, the median over the 200 edits of the paired difference in `edit_save`, T minus S. Both runs make the same deterministic edits.
  - **Predeclared reading:**
    - **shown:** every block's median paired difference is at or below −10 ms;
    - **not shown:** every block's is above −5 ms, or the blocks differ in sign;
    - **inconclusive:** anything else.
  - **Descriptive only:** p50 and p95 per bucket and per path. The 65-to-128 bucket has 26 edits per run, and its p95 ran from 217.8 to 368.5 ms across answer-5's four B runs.
  - **Buckets** use effective input tokens, as the test does now: at 256 tokens a longer note counts in the 129-to-256 bucket.

### 5. Document it

The README's section on vectors, the KDoc, the "save, then embed this note" example with the version capture, and a check of the generated Objective-C header with a Swift call to the new method.

## Tests (step 2)

With fake embedders like those in `VectorSearchTest`, one of them recording every batch it is given, and the deferred-barrier pattern already used there (line 216) to pause an embedder mid-call.

- **Basic behaviour.**
  - Embeds exactly the given versions and leaves other pending versions pending.
  - Uses the canonical stored title and body.
  - Skips an already-embedded version without calling the embedder for it; skips unknown and deleted ids.
  - Duplicates are embedded once, and `embedded + skipped` equals the number of distinct ids in a mixed request.
- **Races, with the embedder paused after the lookup.**
  - **An update during embedding:** no row for the old version id exists in `version_vectors` afterwards. This is asserted on the raw table, since status and search join through `current` and would hide a stale row. The version counts as skipped.
  - **A delete during embedding:** the same.
  - **Two targeted calls, and a targeted call against the bulk call, selecting the same version:** one insert, no overwrite, and each report counts what that caller inserted.
- **The write-time spec check.** Start with no spec, pause the targeted embedder after its lookup, let a call with a different spec install vectors, then release. Expect `EmbeddingMismatch`, with the winning spec and vector unchanged. A test that only starts from a different recorded spec would pass with the recheck removed.
- **No trace from a call that inserts nothing.** The spec stays absent, `commit_seq` does not move, and an open cursor stays valid.
- **Cancellation.** An embedder that cancels the calling job and returns normally, with the gate free: nothing is written.
- **Batching.** With `MAX_EMBED_BATCH + 1` eligible ids, every embedder batch is inspected for its size, with a duplicate placed across the batch boundary.
- **Vector validation.** A wrong vector count, wrong dimensions and non-finite values are rejected, and normalization matches the bulk call's.
- **Guards with an empty list.** On a closed handle, on a read-only handle and inside a transaction, the guards fire before any zero-result shortcut.
- **No global count.** Checked at the SQL boundary through a test hook on the statements run, not by timing.
- **Interplay with the bulk call.** After targeted saves, the bulk call finds only the remaining pending versions, and `vectorStatus` agrees.

## Who does what

- **Cloud session:** steps 1 to 3 and the JVM part of step 4. `kvid-core` and the JVM tests build and run in the cloud session, and CI covers Android and iOS.
- **Local session:** the smoke checks and the phone part of step 4. It does not change test code or defaults.
- **Codex:** reviews the code of steps 1 and 2 before any phone run.
- **Owner:**
  - the go-ahead for step 1;
  - the decision after step 1;
  - whether `indexVersions` merges to `main` on its own once reviewed;
  - the `@Throws` question.

## Done when

- The marks of step 1 give a per-edit split with its residual, and their overhead is stated.
- `indexVersions` and its tests are reviewed, and CI is green on every job.
- The JVM criterion of step 4 holds.
- If the phone comparison is run: its predeclared reading is reported with every block shown.
- The bulk call's behaviour and every default are unchanged.

## Step 1 on the JVM (December 14, cloud session)

The owner gave the go-ahead for step 1 on December 14. Records and tables: [docs/measurements/2026-12-14-targeted-save-step1](../measurements/2026-12-14-targeted-save-step1/README.md). Code: `phase-5-mobile-indexing` at `49d34fc`. The phone smoke run is still to do.

- **The marks are in the real call**, behind an opt-in annotation, on the study branch only. A fifth mark covers the read of the recorded spec, so the store's parts are spec, lookup, write and status.
- **The split on the JVM**, `bge-small` at 64 tokens, p50 per edit:

  | Notes | `edit_save` | Embedding | Lookup | Status count | Vector write |
  |---|---|---|---|---|---|
  | 500 | 13.9 ms | 11.8 ms | 0.4 ms | 0.2 ms | 1.2 ms |
  | 5,000 | 15.2 ms | 9.4 ms | 2.5 ms | 1.9 ms | 1.0 ms |
  | 20,000 | 34.4 ms | 10.8 ms | 12.2 ms | 9.9 ms | 1.2 ms |

- **Only the lookup and the status count grow with the store.** Together they are 4.3 ms per edit at 5,000 notes and 22.0 ms at 20,000 on this machine. At 20,000 notes the store's parts take longer than the embedding.
- **The residual** is at most 0.04 ms at p50, so the marks account for the call.
- **Overhead of the marks:** none above the run-to-run variation in three pairs at 5,000 notes.
- **Checker:** with `marks=on` it requires the part series, checks that they add up to each edit's save time, and recomputes their percentiles. Lines without marks are checked as before.

## Step 1 on the phone, and the decision it leaves (December 14, cloud session)

Records: [pixel4xl/README.md](../measurements/2026-12-14-targeted-save-step1/pixel4xl/README.md), by the local session. One smoke run with marks on the Pixel 4 XL, 5,000 notes, 256 tokens, 200 edits. The cloud session recomputed the split from the raw samples; it agrees. The iOS build of `49d34fc` passed the local check on the Mac, which CI could not run.

- **The split, p50 / p95 per edit:**

  | Part | All 200 edits | 1 to 64 tokens (111) | 65 to 128 (26) | 129 to 256 (63) |
  |---|---|---|---|---|
  | `edit_save` | 138.1 / 383.2 ms | 97.6 / 165.3 | 178.3 / 242.6 | 315.3 / 461.6 |
  | Embedding | 95.0 / 333.0 ms | 54.6 / 117.1 | 123.8 / 218.5 | 270.8 / 425.8 |
  | Lookup + status count | 19.5 / 35.0 ms | | | |
  | Vector write | 12.6 / 48.2 ms | 12.9 / 48.2 | 11.1 / 47.7 | 12.3 / 51.3 |
  | `edit_save` without lookup and status | 116.2 / 366.7 ms | 77.1 / 139.4 | 161.5 / 227.0 | 294.4 / 436.7 |

- **What a targeted save would remove on this phone:** the lookup and the status count, about 20 ms per edit at the median at 5,000 notes. That is 11% of all save time in this run. Embedding is 76% and the vector write 12%.
- **It would not bring any length bucket under 200 ms.** For notes of 65 to 128 tokens the embedding alone has a p95 of 218.5 ms in this run. Edits over 200 ms would fall from 69 to 64 of 200.
- **It grows with the store.** On the JVM the two parts grew about fivefold from 5,000 to 20,000 notes. If the phone scales the same way, they would cost roughly 100 ms per edit at 20,000 notes. That is an extrapolation, not a measurement.
- **Overhead of the marks on the phone: not settled.** The run with marks has an `edit_save` p50 of 138.1 ms and the run without 123.7 ms, but the run without started hot and one pair cannot say.

### Recommendation for the owner's decision

- **Build `indexVersions` (steps 2 and 3).** It embeds the note the app wrote, and its cost does not grow with the store. Both hold whatever the phone figure is.
- **Skip the replicated phone comparison of step 4.** The smoke split already gives the size of the gain at 5,000 notes, about 20 ms per edit, and no decision depends on knowing it more exactly. In its place: the JVM criterion, and one phone smoke run on the targeted path to confirm that the lookup and the count are gone.
- **For the 200 ms edit target:** on this phone the embedding is what misses it. The store-side change helps every edit a little and long-lived stores more. It does not change which note lengths meet the target.

## Steps 2 to 4 on the JVM (December 14, cloud session)

The owner decided on December 14 to go with the recommendation above: build `indexVersions`, skip the replicated phone comparison, and make one phone smoke run on the targeted path instead.

- **Step 2, the call:** `phase-5-targeted-vector-save` at `339efec`, from `main` at `173a9a9`.
  - `Kvid.indexVersions(embedder, versionIds)` and `VectorSaveReport`, as designed above. The bulk call is untouched.
  - Eleven tests in `TargetedVectorSaveTest` cover the plan's list. All 193 JVM tests of `kvid-core` pass, and the local check's python, fixtures and jvm parts passed; iOS and Android are not run in the cloud session.
  - One addition: `Sql.trace`, an internal test hook that receives every statement's text. The "no global count" test uses it.
- **Step 3, the measurement:** `phase-5-mobile-indexing` at `3fa1824`, which merges the branch above.
  - `editpath=scan|targeted`, default `scan`. The line prints the path that ran.
  - The study-only marks also cover `indexVersions`; its status part is zero.
  - **One departure from the plan:** the checker cannot require `editpath=` on new lines, because nothing marks a line as new. It accepts a line without the field as a scan line only when the config does not set `editpath`. Lines from `3fa1824` on always print it.
- **Step 4, JVM** ([records](../measurements/2026-12-14-targeted-save-step1/jvm-paths)): both paths at 500, 5,000 and 20,000 notes, three repeats, `bge-small` at 64 tokens, 200 edits. `edit_save` p50 in ms:

  | Notes | Scan, repeats 1 to 3 | Targeted, repeats 1 to 3 |
  |---|---|---|
  | 500 | 18.1, 18.0, 16.5 | 16.5, 18.6, 15.9 |
  | 5,000 | 26.8, 22.2, 23.8 | 21.8, 15.3, 16.7 |
  | 20,000 | 43.8, 40.4, 42.0 | 15.5, 15.5, 17.8 |

  - **The criterion holds.** The targeted path's median at 20,000 notes minus its median at 500 is −1.0, −3.1 and +1.9 ms in the three repeats, under the 3 ms limit each time. The scan path's difference is +25.7, +22.4 and +25.5 ms.
  - **With marks, the targeted lookup is 0.24 to 0.31 ms** at every store size, and there is no status count.
  - **The write** is unchanged: 2.1 to 3.1 ms at p50 on both paths, the version capture included.
  - Repeat 1's first runs shared the machine with a compile. The other two repeats did not, and all three agree.
  - The checker passes all 21 files.
- **Still to do:**
  - Codex's review of the diff of step 2;
  - one phone smoke run on the targeted path (local session);
  - the Mac's iOS check of `339efec`;
  - the owner's decision to merge `phase-5-targeted-vector-save` to `main`.
