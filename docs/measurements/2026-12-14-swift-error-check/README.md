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
