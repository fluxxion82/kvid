# Targeted vector save, step 1: the split inside `indexVectors` (December 14, 2026)

Step 1 of [docs/plans/targeted-vector-save.md](../../plans/targeted-vector-save.md), by the cloud session. Code: `phase-5-mobile-indexing` at `49d34fc`, which adds opt-in marks inside the real `indexVectors` call and `marks=on` to the edits measurement. The marks are study tooling and stay on that branch. **The JVM runs are below; the phone smoke runs, made by the local session on December 14 UTC, are in [pixel4xl/README.md](pixel4xl/README.md).** No default changed.

## What was run

- **Machine:** the cloud session's Linux x86_64 container, 4 cores (Xeon 2.3 GHz), OpenJDK 17, ONNX Runtime 1.30.0 on the CPU provider. Times here do not transfer to phones.
- **Setting:** `KVID_INDEX_MEASURE=corpus=mixed,notes=<n>,maxTokens=64,edits=200[,marks=on]` with the embedding fixture's model (`bge-small-en-v1.5`, fp32). Every note is cut to 64 tokens, so the embedding costs the same at every store size.
- **Runs:** one run with marks at 500, 5,000 and 20,000 notes; then three pairs at 5,000 notes, without and with marks, for the marks' overhead.
- **Checker:** `check_measure_lines.py` at `49d34fc` prints OK for all nine files. With marks it also checks that every edit's parts add up to its `edit_save_ms` within rounding.

| File | Content |
|---|---|
| `jvm/sweep-<n>-on.txt` | The result line and its samples lines for the run with marks at n notes |
| `jvm/ovh-off-<k>.txt`, `jvm/ovh-on-<k>.txt` | The three overhead pairs at 5,000 notes |

## The split, p50 / p95 in ms over 200 edits

Each edit is a write, then `indexVectors(maxDocuments = 1)`. `edit_save` is that second call. Its parts:

| Notes in the store | `edit_save` | `embed` | Store's parts together | `lookup` | `status` | `write` (vector) | `spec` | Residual |
|---|---|---|---|---|---|---|---|---|
| 500 | 13.9 / 25.8 | 11.82 / 18.99 | 1.99 / 5.95 | 0.39 / 0.87 | 0.24 / 0.57 | 1.16 / 4.34 | 0.12 / 0.43 | 0.03 / 0.11 |
| 5,000 | 15.2 / 21.6 | 9.44 / 12.57 | 5.50 / 10.77 | 2.45 / 3.20 | 1.88 / 2.40 | 1.02 / 4.77 | 0.06 / 0.18 | 0.02 / 0.08 |
| 20,000 | 34.4 / 40.5 | 10.78 / 13.71 | 23.42 / 26.67 | 12.17 / 13.45 | 9.85 / 10.45 | 1.23 / 2.41 | 0.07 / 0.14 | 0.04 / 0.15 |

- **Store's parts together** is `spec` + `lookup` + `write` + `status`, per edit. The plan named four spans; the read of the recorded spec is marked as a fifth, so that the residual holds no store read.
- **Each span includes waiting for the store gate.** Nothing else used the store in these runs.
- **The document write** (`edit_write`, not part of `edit_save`) stayed at 1.4 to 1.6 ms at p50.

### Reading

- **The two parts that walk the store grow with it; nothing else does.**
  - `lookup` goes from 0.39 to 2.45 to 12.17 ms at p50.
  - `status` goes from 0.24 to 1.88 to 9.85 ms.
  - Together they are 0.6 ms at 500 notes, 4.3 ms at 5,000 and 22.0 ms at 20,000: about 1.1 ms per 1,000 notes on this machine.
  - The vector write (about 1.0 to 1.2 ms), the spec read and the embedding do not grow.
- **At 20,000 notes the store's parts take longer than the embedding** of a 64-token note on this machine: 23.4 against 10.8 ms at p50.
- **The residual is negligible:** 0.02 to 0.04 ms at p50 and at most 0.15 ms at p95. The five marks account for the call.
- **A targeted save would remove `lookup` and `status`** and replace them with a keyed read. On this machine that is 4.3 of 15.2 ms per edit at 5,000 notes and 22.0 of 34.4 ms at 20,000. What it is on a phone is the phone smoke run's to show.

## Overhead of the marks

Three pairs at 5,000 notes, `edit_save` p50 / p95 in ms:

| Pair | Without marks | With marks |
|---|---|---|
| 1 | 17.7 / 22.6 | 18.1 / 22.7 |
| 2 | 19.0 / 31.7 | 17.4 / 26.8 |
| 3 | 17.6 / 23.4 | 16.6 / 22.2 |

The runs with marks are faster in two pairs and slower in one, by at most 1.6 ms at p50. No overhead shows above the run-to-run variation of this machine.

## CI on `49d34fc`

- **Green:** the JVM job and both Android emulator jobs (run 49191566690).
- **iOS: failed twice before compiling anything, for a reason outside the change.** The job could not download the pinned ONNX Runtime archive for iOS: the download host served a certificate that does not match its name, and the job's cached copy had expired. One re-run failed at the same step.
- **So the iOS build of this commit is not verified by CI.** Until the host recovers, the local session's Mac can verify it with the local check's iOS part, if it still holds the archive.
- **Verified on the Mac (local session, December 13 local time):** `scripts/check-local.sh --only python,fixtures,portable-store,ios` at `49d34fc` PASSED, with the archive from the Mac's cache; its sha256 equals the pin (`mac/check-local-ios-summary.txt`, details in `pixel4xl/README.md`).

## Still to do in step 1

- **Done: one phone smoke run with marks and one without** (local session, [pixel4xl/README.md](pixel4xl/README.md)). Both valid, checker OK. At 5,000 notes on the Pixel 4 XL, `lookup` + `status` take 19.5 / 35.0 ms per edit (p50 / p95) of an `edit_save` of 138.1 / 383.2 ms. Not a timed campaign.
- **The owner's decision after step 1** then follows, as the plan says: whether the phone comparison of step 4 is worth its phone time.
