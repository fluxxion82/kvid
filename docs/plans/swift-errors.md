# Plan: make kvid's errors reach Swift's `catch`

_Written December 14 by the cloud session, for the owner. It follows the [Swift error check](../measurements/2026-12-14-swift-error-check/README.md) by the local session._

_Revised December 14 after [Codex's review](swift-errors-codex-review-2026-12-14.md) (two P1, four P2, one P3) and the local session's compiler probe (the last section of the check's record). All seven findings and Codex's three answers to the open points are taken up. The first version called this a small fix. It is not: it is a decision about the library's Swift contract, and it is planned in two stages. No code is written yet._

## The problem

- **Every suspend function of the library looks throwing in Swift and is not.** Swift sees `async throws`, but the generated header says only cancellation is converted to an error and every other Kotlin exception is fatal.
- **Confirmed on the simulator** (frameworks built at `49d34fc`): three calls inside `do`/`catch` ended the process with signal 6 instead of reaching `catch`:
  - opening the embedder with a missing model file (`IllegalArgumentException`);
  - updating an unknown note through KvidEmbed (`KvidException.NotFound`);
  - the same through KvidCore.
- **The cause:** the main sources hold no `@Throws` annotations. The headers export 89 suspend declarations in KvidCore and 91 in KvidEmbed, counting interface and generated entries, and each admits cancellation only.
- **Plain members have no error channel at all.** A plain function, a constructor, a generated copy or a property that throws is fatal in Swift, and its header entry carries no note saying so. Examples that validate their arguments: `Float32Blob.decode`, `Limits.init` and its `doCopy`, `BertTokenizer.encode`, `OnnxOptions.init`. None was called to fail in the check.
- **Who is affected:** any Swift app that calls the frameworks directly. The sample app's only Swift code starts the shared Kotlin UI, and Kotlin handles the store's errors there.

## What the compiler does (from the probe, Kotlin/Native 2.5.0-Beta1)

| Declaration | Without `@Throws` | With `@Throws(Exception::class)` |
|---|---|---|
| suspend function | completion handler; cancellation only | the same signature; converts `Exception`. The header note still says other exceptions are fatal, which is true of Kotlin `Error`s |
| plain function | no error channel, no note | gains `error:(NSError **)`: **the selector changes and Swift needs `try`** |
| constructor | no error channel | becomes failable with `error:` |
| generated `doCopy` | no error channel | **cannot be annotated** |
| property | no error channel | **cannot be annotated** for this target |

Swift receives an `NSError` with domain `KotlinException` and numeric code 0. The Kotlin exception is under `kotlinException`, so a caller casts it to `KvidException` and reads its string `code`.

## Decisions this plan takes

1. **`Exception`, not a list and not `Throwable`** (open point 1, Codex agrees).
   - It covers every `KvidException`, the argument and state errors the embedder raises, cancellation, and types that escape later, such as an I/O failure in a cleanup path.
   - `Throwable` would also catch assertion and out-of-memory errors, which is wider than any contract the library should offer.
2. **The guarantee is stated for a named surface, not for "everything exported".** The supported Swift surface is the library's own types. Kotlin stdlib types the headers also export (arrays, iterators, `Result`) are outside it, and the README says so.
3. **Failures delivered as values stay values.** `Kvid.verify` returns a report, and the QR decoder returns results. Annotations do not change them.
4. **The embedder's own exception type is deferred** (open point 3, Codex agrees). It would change documented Kotlin failure types. Until then a missing model file reaches `catch` as an argument error, and Swift cannot tell it apart by type.

## Stage 1: suspend functions

This is where Swift callers already write `try await`, and where the crash was shown.

- **Annotate the root declarations** with `@Throws(Exception::class)`:
  - `Kvid`'s suspend members, including `close()` and the `use` extension;
  - `Transaction`'s members;
  - `Embedder.embed` and `OnnxEmbedder`'s members;
  - the suspend members of the other exported library interfaces.

  Overrides inherit the root's list, and the compiler rejects a list added only on an override.
- **No Swift signature changes.** The functions already import as `async throws`.
- **Java callers.** The JVM backend records `throws Exception` on annotated methods, so Java source that calls a suspend function directly would need to handle it. Kotlin callers see no change. Step 0 probes whether a Native-only alias of the annotation avoids that; if it does not, the Java change is stated in the README.
- **`OnnxEmbedder.open`** is an `expect` with separate actuals. Step 0 probes where the annotation must sit.
- **Callbacks into Swift are part of the contract already.**
  - A Swift `Embedder` can complete with an error today, and Kotlin receives it as a failure. Stage 1 pins that with a test; it does not design a new adapter.
  - `transaction(block:)` takes a Kotlin suspend-function object. The outer annotation covers a failure escaping the transaction. A Swift block that hits an error from the transaction's receiver must pass it back through its own completion so Kotlin rolls back. The README shows that form.
- **Cancellation is observed and documented, not promised.** Codex's recollection, to verify: cancelling a Swift `Task` is not wired to the Kotlin job by this bridge.

## Stage 2: plain members

Each member of the supported surface gets one disposition, recorded in a committed inventory with a reason:

| Disposition | Meaning | Examples |
|---|---|---|
| **throws** | annotated; Swift gets `throws`. The selector changes | functions that fail on data from outside: `Float32Blob.decode`, `BertTokenizer.fromVocabulary` |
| **precondition** | not annotated; an invalid argument ends the process, as a Swift precondition would. Documented | validating constructors and their generated copies: `Limits`, `EmbeddingSpec`, `BertEmbeddingModel`, `OnnxOptions` |
| **safe** | cannot throw; a reason is recorded | stored-value getters such as `Kvid.path` |
| **residual** | can fail and cannot be annotated; the behaviour is documented | `OnnxEmbedder.close()`, which overrides an unannotated stdlib `close` |

- **Why validating constructors are preconditions.** Annotating a constructor leaves its generated copy as a second, unannotatable entry point with the same validation. Treating both as preconditions is at least consistent.
- **Open for the owner (open point 2):** whether `throws` members should also be annotated in common code, which adds a checked exception for Java callers of plain functions, or only for Native through the alias of step 0.

Stage 2 changes Swift call sites. It can follow stage 1 separately.

## The check that keeps it true

Codex's first P1: a scan for the header's "fatal" note would reject the fix itself and pass over plain members. The check is an inventory instead.

- **What it reads:** the generated header of each framework, KvidCore and KvidEmbed, for both release slices.
- **How it keys a member:** declaring type, kind (method, initializer, property) and full selector.
- **What it requires:**
  - every member of the supported surface has an entry in the committed inventory;
  - a member marked **throws** shows an error channel in the header, and for a suspend member the note names `Exception`;
  - an unknown member fails the check, and so does a stale entry.
- **Proof that the gate works:** the script's own tests run it on fixture headers with one unannotated declaration added and with one required annotation removed. Both must fail.
- **Where it runs:** in `scripts/check-local.sh`'s `ios-framework` part, and so in CI.

## Behavioural tests in Swift

Each negative case is its own process, built against each framework that exports the call, for the simulator. It must exit zero and print its own success marker. Unexpected success, another exception, a timeout or a signal fails it.

**Stage 1:**

| Case | Must reach `catch` as |
|---|---|
| update of an unknown note, after a successful put and update | `KvidException.NotFound`, code `KV_NOT_FOUND` |
| second writable `open` of a store held open; then close and reopen | `KvidException.Locked`, code `KV_LOCKED` |
| `get` after `Kvid.close` | `KvidException.Closed`, code `KV_CLOSED` |
| embedder `open` with a missing model file, with a real open as control | the argument error. Its type has no exported Swift name, so a Kotlin-side predicate in the test fixture checks it |
| `embed` of a non-empty batch after the embedder's `close` | the state error, checked the same way |
| a transaction that stages a write and then fails through a receiver call | the exact error; the write is rolled back and the store still works |
| `indexVectors` with a closed real embedder | the state error; the note stays pending |
| `indexVectors` with a Swift `Embedder` that completes with a sentinel error | the sentinel's own domain and code; the note stays pending |
| cancellation, both ways | recorded: a Kotlin-originated cancellation reaching Swift, and what a cancelled Swift `Task` does to a held Kotlin call |

**Stage 2** adds:
- `Float32Blob.decode` with one byte, and `BertTokenizer.encode` with a maximum length of 1;
- for the precondition members, a test that the documented behaviour is what happens.

## Steps

0. **Probes on the Mac, before any annotation** (local session; throwaway files, as in the first probe):
   - the four placements of `@Throws` on an `expect`/`actual` suspend function, with the Native header and the JVM class file read;
   - a Native-only alias: an optional `expect annotation` in common code with an `actual typealias` to `kotlin.Throws` on Native only. Does the header treat it as `@Throws`, and does the JVM class file stay without `throws`?
   - which Swift spellings a conformer of `Embedder` and of the transaction block may use, and whether an error completes the round trip;
   - what cancelling a Swift `Task` does to a suspended Kotlin call.
1. **Baseline inventory** on the base branch: generate both headers and commit the inventory, with every suspend member marked as not yet throwing.
2. **Stage 1:** annotate, add the Swift cases and the inventory check.
3. **Stage 2,** after the owner's decision on it.
4. **Verify on the Mac:**
   ```sh
   bash scripts/check-local.sh --only python,fixtures,portable-store,ios,ios-framework
   bash scripts/check-local.sh --only jvm,android,sample-ios,sample-android
   ```
   - Read the imported Swift interface of both frameworks with `swift-synthesize-interface`.
   - Compile the README's example as part of the Swift consumer.
   - For Java, run `javap -v` on the rebuilt JVM and Android artifacts for `Kvid`, `Transaction`, `Embedder` and `OnnxEmbedder`'s companion, and compile a small Java caller.
5. **Document:** an "Errors in Swift" section in the README:
   - the supported surface;
   - the cast to `KvidException` and its `code`;
   - the transaction-block form;
   - the precondition and residual members;
   - what cancellation does;
   - the Java signature change, if there is one.

## Base and branch

- **Base:** `origin/main` at `173a9a9` ("Merge reviewed iOS ONNX Runtime embedder") or later. That merge has the iOS embedder, the KvidEmbed framework module, the Swift consumer check and the `ios-framework` part. A `main` that does not contain it cannot run steps 1 and 2 (Codex's second P1; the local session's clone was behind it).
- **Branch:** `phase-5-swift-errors` from that base.
- **Not the study branch.** `49d34fc` also exports the study-only marks, which must not enter the inventory.
- **The framework module** has no public function of its own to annotate.

## What stays the same

- Every default of `OnnxOptions`, `Limits` and the model settings.
- Every Kotlin failure type and message.
- The sample app's behaviour.

## What changes for callers

- **Swift:** stage 1 changes no signature; errors that ended the process now arrive in `catch`. Stage 2 adds `throws` to the members marked **throws**.
- **Java:** possibly a checked `throws Exception` on the annotated methods, depending on step 0.
- **Kotlin:** nothing.

## Who does what

- **Local session:** step 0, the baseline inventory's header generation and step 4, all on the Mac. It does not change project code.
- **Cloud session:** the inventory script and its tests, the annotations, the Swift cases and the README. The Swift cases can only be compiled on the Mac, so they go through the local session's check before any merge.
- **Codex:** reviews the diff of each stage.
- **Owner:**
  - the go-ahead for step 0 and stage 1;
  - the stage 2 policy (preconditions for validating constructors; common or Native-only annotation);
  - the merges to `main`.

## Done when

**Stage 1:**
- The inventory check passes on both frameworks and both slices, and its two negative controls fail as they should.
- Every stage 1 Swift case passes in its own process, in each framework that exports the call.
- The sample builds and its smoke run passes; JVM and Android tests are green and unchanged.
- The README states the supported surface and what is still fatal.

**Stage 2:** every plain member of the supported surface has a disposition, the **throws** members are tested, and the README lists the precondition and residual members.

## State of CI

The iOS job could not download the pinned ONNX Runtime archive on December 14: its host served a certificate that does not match its name, and the job's cache had expired. Every run on four branches failed at that step.

**Fixed on December 14.** The build now tries the pinned URL and then a mirror, a copy of the archive attached to the release `third-party-onnxruntime-c-1.30.0` of this repository; the pinned SHA-256 and size decide whatever the source (`main` at `80bb0aa`). The local session uploaded its verified copy and confirmed an anonymous download and a real fallback on the Mac. CI is green on `main` (runs 49408029610 and 49418161228) and the iOS job runs again on every branch. When the pinned archive changes, the mirror needs the new file or the entry must go.

## Stage 1 as implemented (December 14, cloud session)

The owner gave the go-ahead for step 0 and stage 1 on December 14. Step 0 is the local session's ([record](../measurements/2026-12-14-swift-errors-step0/README.md)). Stage 1 is on `phase-5-swift-errors` at `6e4973d`, from `main` at `173a9a9`. **It is not verified on a Mac yet:** the Swift cases and the header check need the frameworks.

- **Decisions taken from step 0:**
  - **`kotlin.Throws` directly in common code** for `kvid-core`. The Native-only alias only builds with a suppression the compiler calls unsupported. So Java sees `throws java.lang.Exception` on the annotated suspend methods, as this plan said it would if the alias failed. The README states it.
  - **`OnnxEmbedder.open` is annotated on its iOS actual only**, which step 0 showed is what decides, with no change for Java.
- **Annotated:** 62 public suspend functions, none of them an override: 37 in `Kvid.kt` (`Kvid`, its companion, `Transaction` and the `use` extension), `Embedder.embed`, 23 in the other exported interfaces and classes of `kvid-core`, and the iOS `open`.
- **The inventory:** `swift-api/KvidCore.tsv` (620 members, 88 of them suspend) and `swift-api/KvidEmbed.tsv` (677 and 90), generated from the headers the local session built at `173a9a9`. Plain members are `undecided` until stage 2, and the check runs with `--allow-undecided`.
- **The check:** `scripts/swift_api_inventory.py`, with 13 tests on fixture headers, including the two negative controls. On the baseline headers it fails every suspend member, as it should before the annotations.
- **The Swift cases:** `swift-check/errors.swift` and `errors.sh`, run per framework, one process per case with a time limit:
  - both frameworks: `not-found`, `locked`, `closed`, `transaction-rollback` (replaced after its first run, see "Stage 1 in CI"), `swift-embedder-error`;
  - KvidEmbed only: `missing-model`, `embed-after-close`, `closed-embedder-index`.
- **Not done in stage 1:**
  - the cancellation cases. Step 0 settled what happens, and the README states it;
  - `javap` and a Java caller on the built artifacts;
  - the Android artifact.
- **Risk:** the Swift code was written without a compiler, from the spellings step 0 verified. The first Mac run may find spelling errors; those come back to the cloud session.
- **Local checks passed:** python, fixtures and jvm. Kotlin behaviour is unchanged and the existing tests pass.

## Stage 1 in CI (December 14 and 15, cloud session)

With the download fixed, CI's iOS job ran the Swift part of stage 1 for the first time. The Mac's own check is still wanted for the parts CI does not run (`javap`, a Java caller, the Android artifact).

- **The Swift code compiled as written**, against both frameworks and both slices, with no warnings.
- **The inventory check passes** on both headers of both frameworks: KvidCore 620 members (88 throws, 532 undecided), KvidEmbed 677 (90 throws, 587 undecided).
- **All cases pass**, each in its own process: 6 for KvidCore and 9 for KvidEmbed (run 49419049670 at `f18a998`).
- **One case was wrong, and it found a limit of the library.** `transaction-rollback` expected a block written in Swift to stage a write and then fail. The block's first call on the receiver failed instead, with `KvidException.Usage`: "the Transaction receiver must not be shared with other coroutines" (run 49410227399 at `db972c2`).

### Transactions are not usable from Swift

- **Why:** the receiver accepts calls only from the coroutine that runs the block (it compares the caller's `Job`). A call from Swift into a suspend function arrives in a coroutine of its own, so every method of the receiver refuses it.
- **Since when:** this is how `main` behaves too. Before stage 1 the refusal ended the process; now it arrives in `catch` and the transaction rolls back.
- **Calling the store's own methods inside the block does not help.** They cannot see that they are inside a transaction, so they wait for the write gate that the transaction holds while it waits for the block. Tried once on the JVM with a caller in an empty context: the call was still waiting when a 3-second limit ended it. That trial is not a committed test.
- **What the branch now does** (`07d0446`, CI run 49432406785 green on every job):
  - `transaction-receiver` requires the `Usage` error in `catch`, an unchanged store and a store that still works;
  - `transaction-swift-error` requires a block's own error to come back unchanged;
  - `TransactionForeignCallerTest` reproduces the refusal on every platform with a caller in an empty context, so the limit is checked without a Mac;
  - the README says not to call `transaction` from Swift and why. Its earlier bullet described blocks as usable; that was never run and was wrong;
  - `errors.sh` runs every case also after a failure and then names each failed case.
- **Open decision for the owner: should Swift get transactions, and how?** Until then a Swift app has single atomic writes only. Three ways, none planned yet:
  1. **Accept calls that carry no `Job`** while the block runs. The existing API then works from Swift unchanged, but the guard against sharing the receiver no longer covers such callers, and the store's own methods inside a block still wait forever.
  2. **A batch call without a block:** a list of writes applied atomically. Small and safe, but a write cannot depend on a read made inside the same transaction.
  3. **A handle with explicit commit and rollback.** The most flexible and the largest change to the contract.
- **Recommendation:** decide with stage 2, since both are about what the Swift surface promises. If one is wanted sooner, option 2 is the smallest that is safe.

