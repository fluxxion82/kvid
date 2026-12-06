# Plan: save one note's vector without walking the store

_Written December 6 by the cloud session, for the owner and for review by Codex before any code is written. It follows the store work found in the edit path during the answer-5 runs ([cloud review](../measurements/2026-11-12-answer5/cloud-review-2026-12-02.md), section 4 and the addendum; [Codex's third review](../measurements/2026-11-12-answer5/codex-review-3-2026-12-02.md), third P2). No default changes, and the bulk `indexVectors` keeps its behaviour._

## The problem

An app that wants semantic search to cover a note as soon as it is saved has one call today: `indexVectors(embedder, maxDocuments = 1)` after the write. In `kvid-core` (`Kvid.kt` at `5afdc3a`) that call does three things besides embedding:

1. **Finds the note.** `pendingInputs` (line 1001) walks the live notes in version order, looking for one without a vector. The note just written is the newest, so it is found last.
2. **Saves the vector** in a short transaction (`storeVectors`, line 1016), only if the version is still current.
3. **Counts the store twice** for its report (`vectorStatus`, line 995): one join over all embedded live notes and one count of all live notes.

Steps 1 and 3 grow with the number of notes. Step 1 also embeds whichever pending note is oldest, which need not be the one the app just wrote.

### What is measured, and what is not

- **JVM** (x86 container, `minilm-fp32` at 64 tokens, 200 edits): `edit_save` p50 is 11.5 ms with 500 notes, 17.3 ms with 5,000 and 35.0 ms with 20,000. The write itself stays at about 3 ms.
- **Pixel 4 XL, 5,000 notes:** `edit_save` p95 for notes of 65 to 128 tokens was 221.9 and 298.4 ms. Embedding alone had a p95 of 110.1 and 120.8 ms for the same lengths in Phase B.
- **Not measured:** how much of an edit on the phone is store work. Those two phone figures come from different texts, warm-up and sessions, so their difference cannot be assigned to the store. Step 1 below measures it on the same calls.

So the growth with store size is established, and the size of the gain on a phone is not. The change is small, and it also removes a cost that would dominate at larger stores (on the JVM, about 24 of 35 ms at 20,000 notes).

## Design

### A targeted call

```kotlin
/** What one targeted save did. */
data class VectorSaveReport(val embedded: Int, val skipped: Int)

/**
 * Embeds and stores the vector of each of these documents' current versions that has none.
 * Does not look at any other document.
 */
suspend fun indexVectors(embedder: Embedder, ids: Collection<DocumentId>): VectorSaveReport
```

- **By document, not by version.** `put` returns a `DocumentId` and `update` a `VersionId`, so a document id is what an app holds after either. The call embeds whatever version is current when it reads the store. If a newer edit lands while it embeds, the conditional write stores nothing for the superseded version and the document counts as skipped; the newer edit's own call covers it.
- **Lookup by key.** `current.doc_id` is unique and indexed, so finding the versions costs one indexed read per id, whatever the store's size.
- **The same guarantees as the bulk call:**
  - the spec is checked before embedding and again inside the write transaction, and a mismatch raises before anything is written;
  - the embedder runs outside the store lock;
  - the write is the existing conditional insert, so a version that was superseded or deleted meanwhile gets no vector;
  - it is rejected inside a transaction and on a read-only store.
- **No global count.** The report says what this call did: `embedded`, and `skipped` for ids that needed nothing or could not be embedded (already embedded, deleted, superseded during the call, or unknown).
- **Batches.** Ids are embedded in batches of at most the store's embed batch limit, as the bulk call does.
- **The bulk call is unchanged.** `indexVectors(embedder, batchSize, maxDocuments)` keeps its signature, its oldest-first order and its `pending` count. Bulk indexing calls it rarely, and its report is what a progress display needs.

### Not in this plan

- **A pending queue table,** maintained by every write, would make the bulk lookup and the count cheap too. It changes the file format and every write path. It is worth considering only if bulk indexing or `vectorStatus` shows up as a cost; in the 5,000-note runs they do not.
- **Embedding inside the write** (an embedder passed to `put`). The store keeps embedding outside its lock and vectors optional; this plan does not change that.

## Open points for review

1. **Document id or version id.** The plan targets documents, for the reasons above. Codex suggested capturing the exact committed version. A version-id overload is easy to add; whether it is needed is the question.
2. **An unknown id:** counted as skipped (the plan), or an error. Skipping tolerates a delete racing the call.
3. **Whether `skipped` should be split** by reason. A single count is simpler; an app that needs the reason can ask `get`.
4. **Whether the bulk report's `pending` should be made optional** in the same change, for apps that call the bulk form in small steps.

## Steps

1. **Measure first, on the branch that has the measurement tests** (`phase-5-mobile-indexing`). In the edits phase of `IndexingMeasurementTest`, time the parts of the same call:
   - embedding alone on the stored text;
   - the store's lookup;
   - the vector write;
   - the report's counts.

   This needs an internal timing hook in the store or a test-side replay of the steps; the implementer chooses, and says which. One JVM sweep (500, 5,000 and 20,000 notes) and one phone smoke run give the split. No timed campaign is needed for this step.
2. **Implement the targeted call** on a new branch from `main`, `phase-5-targeted-vector-save`, in `kvid-core` only, with unit tests in `VectorSearchTest` (below).
3. **Extend the measurement test** to use either path: a setting `editpath=scan|targeted` (default `scan`, today's behaviour, so earlier lines stay comparable). Update `check_measure_lines.py` and its tests for the new field, and repeat the smoke check.
4. **Measure the difference.**
   - **JVM, cloud session:** the same sweep with both paths. Expected: the targeted save does not grow with the store.
   - **Phone, local session:** after the smoke check, a plan in the style of `plan.txt`, committed before the first run: `editpath=scan` against `editpath=targeted` as the two configurations of a block, at 256 tokens, 5,000 notes, on the Pixel 4 XL. The edit phase is the only phase compared.
5. **Document it:** the README's section on vectors, the KDoc, and an example of "save, then embed this note".

## Tests (step 2)

With fake embedders like those in `VectorSearchTest`, one of them counting its calls:

- embeds exactly the given documents and leaves other pending documents pending;
- skips a document that already has a vector, without calling the embedder for it;
- skips a deleted document and an unknown id;
- an update during embedding (the fake embedder edits the document while it runs): no vector is stored for the superseded version, the document is counted as skipped, and a second call embeds the new version;
- a different spec raises `EmbeddingMismatch` before anything is written;
- rejected inside a transaction and on a read-only store;
- an empty id list returns zero without calling the embedder;
- after targeted saves, the bulk call finds only the remaining pending documents, and `vectorStatus` agrees;
- more ids than one batch are embedded in several embedder calls.

## Who does what

- **Codex:** reviews this plan before step 1.
- **Cloud session:** steps 1 to 3 and the JVM part of step 4. `kvid-core` and the JVM tests build and run in the cloud session, and CI covers Android and iOS.
- **Local session:** the smoke checks and the phone part of step 4. It does not change test code or defaults.
- **Owner:** the go-ahead, the open points above, and whether the targeted call merges to `main` on its own once reviewed, ahead of the study branch.

## Done when

- The targeted call and its tests are reviewed, and CI is green on every job.
- The JVM sweep shows the targeted save flat across store sizes.
- A phone result states, per token-length bucket, the edit p50 and p95 for both paths, and how much of an edit is store work.
- The bulk call's behaviour and every default are unchanged.
