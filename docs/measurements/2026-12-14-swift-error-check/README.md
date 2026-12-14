# Swift error check: do kvid's errors reach `catch`? (December 14, 2026 UTC)

Asked by the cloud session after Codex's review of the targeted-save plan (its third P3: without `@Throws`, a Kotlin suspend export bridges cancellation only). Local session, on the Mac. Code: `phase-5-mobile-indexing` at `49d34fc`, clean tree. **Nothing was fixed; this records what happens.**

## Result

**No. In all three calls tried, `catch` did not run and the process was terminated** (signal 6, exit status 134).

| Call, inside `do`/`catch` | Framework | Kotlin exception | `catch` ran | Process |
|---|---|---|---|---|
| `OnnxEmbedder.companion.open` with a model path that does not exist | KvidEmbed | `kotlin.IllegalArgumentException` | no | terminated, signal 6 |
| `Kvid.update` of an unknown id | KvidEmbed | `com.kvid.store.KvidException.NotFound` | no | terminated, signal 6 |
| `Kvid.update` of an unknown id | KvidCore | `com.kvid.store.KvidException.NotFound` | no | terminated, signal 6 |

The Kotlin runtime prints the same two lines before each termination (`output/`):

```text
Exception doesn't match @Throws-specified class list and thus isn't propagated from Kotlin to Objective-C/Swift as NSError.
It is considered unexpected and unhandled instead. Program will be terminated.
```

**Control:** in the two store cases the same program first created a store, put a note and updated it; that `update` returned version 2. So the calls work from Swift, and only the failing call terminates.

## What the headers say

- **Swift sees every suspend function as `async throws`.** Examples (`swift-signatures.txt`):
  - `open func open(modelPath: String, vocabPath: String, model: BertEmbeddingModel, options: OnnxOptions) async throws -> OnnxEmbedder`
  - `open func update(id: String, text: String, options: PutOptions) async throws -> KotlinLong`
- **It throws for cancellation only.** Each of them carries this note in the generated Objective-C header (`header-lines.txt`):

  ```text
   * @note This method converts instances of CancellationException to errors.
   * Other uncaught Kotlin exceptions are fatal.
  ```

- **Counts.** KvidCore's header has 89 functions with a completion handler and KvidEmbed's has 91. Every one carries that note, and none names another exception class.
- **Source.** No `@Throws` annotation exists in the main sources of `kvid-core`, `kvid-embed-onnx` or `kvid-embed-onnx-ios-framework` at `49d34fc`.

So the signature invites `try` and `catch`, and a Swift caller who writes them gets a terminated process for any kvid error: a missing model file, an unknown id, and by the header's note every other `KvidException`.

## What was run

- **Frameworks:** `./gradlew :kvid-embed-onnx-ios-framework:assembleKvidEmbedReleaseXCFramework :kvid-core:assembleKvidCoreReleaseXCFramework` at `49d34fc`. Release builds, static.
- **Program:** a copy of `kvid-embed-onnx-ios-framework/swift-check/main.swift`, changed to make the failing calls (`consumer/main-kvidembed.swift`). `consumer/main-kvidcore.swift` is the same with `import KvidCore` and without the embedder case. Each step prints a line and flushes it, so the last line before a termination is visible.
- **Link:** as `swift-check/check.sh` links, for the simulator only: `xcrun --sdk iphonesimulator swiftc -target arm64-apple-ios15.1-simulator -F <xcframework>/ios-arm64-simulator -framework <KvidEmbed or KvidCore> main.swift`. No warnings.
- **Run:** `xcrun simctl spawn` on an iPhone simulator with iOS 27.1 (the newest available iPhone, chosen as `check.sh` chooses), Xcode 27.1, Swift 6.4. The simulator was booted for this and shut down afterwards.
- **Arguments:** the embedder case got a model path that does not exist and the embedding fixture's real `vocab.txt`; the program prints that the model file is absent and the vocabulary present. The store cases got a new path each.

| File | Content |
|---|---|
| `header-lines.txt` | The header lines of `Kvid.update`, `Kvid.Companion.create` and `open`, `OnnxEmbedder.Companion.open` and `OnnxEmbedder.embed`, with their notes, and the counts |
| `swift-signatures.txt` | The same functions as Swift sees them (`xcrun swift-synthesize-interface`) |
| `consumer/` | The two programs |
| `output/` | Output and exit status of the three runs. Local paths are shortened; nothing else is changed |

## Not checked

- Functions that are not suspend functions (for example `close()`). Kotlin exports them without `throws`, so by the same rule an exception from one of them is fatal too. None was called to fail here.
- A device build, and a debug build of the frameworks.
- The sample app's own handling of errors.

## Added after Codex's review of the plan: what `@Throws` does to the header

Codex's review of [the plan](../../plans/swift-errors.md) ([its text](../../plans/swift-errors-codex-review-2026-12-14.md)) says the plan's header check would reject the plan's own fix. A compile settles it, so the local session compiled a throwaway file (`throws-probe/probe.kt`) into a framework with the standalone Kotlin/Native compiler 2.5.0-Beta1, the project's Kotlin version, for the iOS simulator. It is not project code and nothing in the project was changed. Only the header was read; nothing was run.

| Declaration | Header (`throws-probe/Probe-header-lines-145-240.txt`) |
|---|---|
| suspend function, no annotation | completion handler; note "converts instances of CancellationException to errors. Other uncaught Kotlin exceptions are fatal." |
| suspend function, `@Throws(Exception::class)` | completion handler; note "converts instances of Exception to errors. **Other uncaught Kotlin exceptions are fatal.**" |
| suspend function, `@Throws(Throwable::class)` | completion handler; note "converts all Kotlin exceptions to errors." |
| plain function, no annotation | no `error:` parameter and **no note at all** |
| plain function, `@Throws(Exception::class)` | `error:(NSError **)` parameter and `swift_error`; the same note with the fatal sentence |
| plain function, `@Throws(Throwable::class)` | `error:` parameter; "converts all Kotlin exceptions to errors." |
| constructor with a `require`, no annotation | plain `initWithN:`, no note |
| constructor, `@Throws(Exception::class)` | `initWithN:error:`, nullable result, the note with the fatal sentence |
| data class with a `require` | `initWithN:` and a generated `doCopyN:`, neither with a note; the copy cannot be annotated |
| property getter that throws | a plain property, no note |
| `@get:Throws(Exception::class)` on a property | does not compile for this target: "not applicable to target 'getter' ... Applicable targets: function, constructor" (`throws-probe/getter-annotation-error.txt`) |
| interface suspend function, `@Throws(Exception::class)` | completion handler; the note with the fatal sentence |

So, for the plan:

- **The fatal sentence stays under `@Throws(Exception::class)`.** A check for "no function carries the fatal note" fails on every function the plan annotates. Only `Throwable` removes the sentence.
- **The sentence is absent from every unannotated plain function, constructor, generated copy and property.** The same check passes over all of them, and those are the members that have no error channel at all. In the two real headers no method has an `error:` parameter today (0 in each).
- **A plain function that gains the annotation changes its Objective-C selector and its Swift call** (`try` is then required).
