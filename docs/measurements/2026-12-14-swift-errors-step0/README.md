# Swift errors, step 0: four probes on the Mac (December 14, 2026)

Local session. For step 0 of [docs/plans/swift-errors.md](../../plans/swift-errors.md), with the owner's go-ahead of December 14. A throwaway Kotlin Multiplatform project and a Swift consumer, outside the repository; no kvid code was built or changed. This follows the first compiler probe in [the Swift error check](../2026-12-14-swift-error-check/README.md).

## Answers

| Probe | Answer |
|---|---|
| 1. `@Throws` on an `expect`/`actual` suspend function | **The annotation on the `actual` decides, for each target separately.** On the `expect` alone it does nothing, on either target, and the compiler warns |
| 2. A Native-only alias of `@Throws` | **The compiler rejects it.** An `actual typealias` to `kotlin.Throws` is an error. It builds only with that error suppressed, which the compiler calls unspecified behaviour |
| 3. Swift conformers and the error round trip | **Both spellings compile** (`async throws` and completion handler) for an embedder and for a transaction block, also against the real KvidCore. **A Swift error goes into Kotlin and comes back to Swift with its own domain and code** |
| 4. Cancelling a Swift `Task` | **Nothing reaches Kotlin.** The suspended call runs to its end and returns its value. A cancellation that starts in Kotlin reaches `catch` as a Kotlin exception |

## How it was made

- **Kotlin:** 2.5.0-Beta1, kotlinx-coroutines 1.11.0, JVM toolchain 17, `-Xexpect-actual-classes`: the versions and options kvid uses. Targets `jvm` and `iosSimulatorArm64`. The framework is a static release framework with a minimum iOS of 15.1, as kvid's are. Sources: [probe/](probe/).
- **Swift:** Xcode 27.1, Swift 6.4, `xcrun --sdk iphonesimulator swiftc -target arm64-apple-ios15.1-simulator -F <framework dir> -framework Probe main.swift`. No warnings. Source: [swift/main.swift](swift/main.swift).
- **Runs:** `xcrun simctl spawn` on an iPhone simulator with iOS 27.1, booted for this and shut down afterwards. **One case per process**, 29 cases; each file in [runs/](runs/) ends with the process's exit status.
- **Generated files:** the framework's header ([generated/Probe.h](generated/Probe.h)), its Swift view from `swift-synthesize-interface` ([generated/Probe-swift-interface.txt](generated/Probe-swift-interface.txt)), `javap -p` of the JVM classes ([generated/javap.txt](generated/javap.txt)) and the compiler's warnings ([generated/build-warnings.txt](generated/build-warnings.txt)).

## Probe 1: where `@Throws` must sit on `expect`/`actual`

The shape is `OnnxEmbedder.open`'s: an `expect class` whose companion has a suspend function, with one `actual` for the JVM and one for iOS. Each function fails with an `IllegalArgumentException` when asked to. Sources: `probe/src/*/kotlin/probe/Placement*.kt`.

| `@Throws(Exception::class)` on | Header note (Native) | Failing call from Swift | JVM class file | Compiler |
|---|---|---|---|---|
| neither | converts `CancellationException` only | process ends, signal 6 | no `throws` | no warning |
| the `expect` only | converts `CancellationException` only | **process ends, signal 6** | **no `throws`** | warning on each `actual`: the annotation is missing there |
| each `actual` only | converts `Exception` | reaches `catch` | `throws java.lang.Exception` | no warning |
| `expect` and each `actual` | converts `Exception` | reaches `catch` | `throws java.lang.Exception` | no warning |
| the iOS `actual` only | converts `Exception` | reaches `catch` | no `throws` | no warning |

- A control call that does not fail returns its value.
- **The same four placements on top-level `expect` functions** give the same header notes and the same class-file signatures (not run).
- **In `catch`,** Swift has an `NSError` with domain `KotlinException` and code 0. Its `kotlinException` prints as `kotlin.IllegalArgumentException: ...`, but its Swift type is an unnamed wrapper class, because the header does not export `IllegalArgumentException`. kvid's real KvidCore header exports `KotlinException`, `KotlinRuntimeException`, `KotlinIllegalStateException` and `KotlinCancellationException`, and not the argument error.

**What follows for `OnnxEmbedder.open`:**
- The annotation must be on the iOS `actual`. On the `expect` alone it changes nothing.
- On the `expect` and both `actual`s it builds without a warning and adds `throws Exception` for Java callers.
- **On the iOS `actual` alone it builds without a warning and leaves the JVM class file as it is.** For an `expect`/`actual` function this is a supported way to have the annotation on Native only.

## Probe 2: a Native-only alias

Common code declares an optional `expect annotation class NativeThrows`; iOS has `actual typealias NativeThrows = kotlin.Throws`; the JVM has no `actual`. Sources: `probe/src/commonMain/kotlin/probe/Alias.kt`, `probe/src/iosMain/kotlin/probe/Alias.ios.kt`.

- **It does not compile** ([generated/alias-typealias-error.txt](generated/alias-typealias-error.txt)):
  > 'actual typealias' to annotation which affects code compilation can lead to incorrect behavior. Instead, use 'kotlin.Throws' annotation directly.
- **With `@Suppress("ACTUAL_TYPEALIAS_TO_SPECIAL_ANNOTATION")` on the alias it compiles,** with this warning: "Suppression of error ... might compile and work, but the compiler behavior is UNSPECIFIED and WILL NOT BE PRESERVED." The committed probe has the suppression so that the rest could be built.
- **What the suppressed build does:** the header treats the alias as `@Throws` (a suspend function's note names `Exception`, a plain function gains `error:`, an interface member too), and the JVM class file has no `throws` for those functions. The same functions with `kotlin.Throws` written directly have `throws java.lang.Exception` on the JVM.

**So there is no supported alias.** For code that lives in common source, such as `Kvid` and `Transaction`, this probe found no supported way to annotate for Native only. The choice there is `kotlin.Throws` in common code, with the Java signature change, or the unsupported suppression.

## Probe 3: Swift implementations called from Kotlin

`PEmbedder` has the shape of kvid's `Embedder` today (no annotation); `PEmbedderT` is the same with the annotation on the interface. `Calls.transaction` has the shape of `Kvid.transaction`: it commits when the block returns and rolls back and rethrows when it throws. Source: `probe/src/commonMain/kotlin/probe/Callbacks.kt`.

### Spellings

Type-checked alone, one file each in [swift/spell/](swift/spell/); the compiler's errors are beside the files that fail.

| Conformer | Result |
|---|---|
| class (subclass of `NSObject`) with `func embed(texts:) async throws -> [KotlinFloatArray]` | compiles |
| the same with `func embed(texts:completionHandler:)` | compiles |
| the same with `async` and no `throws` | compiles |
| class that does not subclass `NSObject` | compiles |
| `actor` | compiles |
| `struct` | error: a non-class type cannot conform to a class protocol |
| block: class conforming to `KotlinSuspendFunction1` with `func invoke(p1: Any?) async throws -> Any?` | compiles |
| block: the same with `func invoke(p1:completionHandler:)` | compiles |
| block: `invoke(p1: PTransaction) async throws -> String` (typed receiver and result) | error: does not conform. The receiver arrives as `Any?` and must be cast |
| block: a Swift closure passed to `transaction(block:)` | error: the parameter does not accept a closure |

**Against the real KvidCore framework** (the build of `49d34fc`, simulator slice; type-check only, [swift/real/](swift/real/)): an `Embedder` in both spellings and a transaction block in the `async throws` spelling compile without a warning.

Only the two `NSObject` class spellings and the two block spellings were run.

### What Kotlin sees, and what comes back

| Case | Kotlin sees | Swift's `catch` receives |
|---|---|---|
| Swift embedder returns two vectors | two vectors of three values | (no error) |
| Swift embedder throws an `NSError` (domain `ProbeSentinel`, code 42), either spelling | `kotlin.native.internal.ObjCErrorException`, message = the error's description | from an annotated outer function: **domain `ProbeSentinel`, code 42**, `kotlinException` nil |
| Swift embedder throws a Swift `enum` error | the same Kotlin type | the `enum` value: `error as? ProbeError` succeeds |
| the same through the annotated interface `PEmbedderT` | the same | the same |
| **the same through an outer function without `@Throws`** | the same | **also reaches `catch`, with domain `ProbeSentinel` and code 42.** The process does not end |

- The `NSError` that comes back is not the same object as the one thrown (`===` is false); its domain and code are.
- **The last row** means a Swift embedder's own error already passes through an unannotated Kotlin suspend function today. What is fatal today is a Kotlin exception, not a forwarded Swift error.
- `ObjCErrorException` is an internal Kotlin type. Kotlin code can catch it as a `Throwable`; the probe did not try to read the `NSError` from it.

### The transaction block

| Block | Kotlin | Swift |
|---|---|---|
| returns a value | commits | receives the value (as `Any?`) |
| a receiver call fails and the block lets the error pass (`try await` without `catch`) | sees the original `kotlin.IllegalStateException`, **rolls back** | `catch`: domain `KotlinException`, `kotlinException` is the `IllegalStateException`, with the Swift type `KotlinIllegalStateException` |
| the same in the completion-handler spelling, passing the error to its completion | the same | the same |
| **a receiver call fails, the block catches the error and returns a value** | **commits** | receives the value |
| the block throws its own `NSError` | sees `ObjCErrorException`, rolls back | `catch`: domain `ProbeSentinel`, code 42 |

- A Kotlin exception that crosses into Swift and is handed back arrives in Kotlin as the original exception, not as a wrapper.
- The fourth row is the case the plan's README text has to warn about: a block that keeps the error commits what it staged.

## Probe 4: cancellation

Source: `probe/src/commonMain/kotlin/probe/Cancel.kt`. `hang` suspends in `delay(3000)` and records what it sees.

| Case | Result |
|---|---|
| Swift `Task` awaiting `hang`, `task.cancel()` after 0.5 s | **the call returned "completed" at 3.0 s.** Kotlin recorded no cancellation. `Task.isCancelled` was true afterwards |
| the same with `@Throws(Exception::class)` on the function | the same (3.1 s) |
| Kotlin `withTimeout(100)` around a long `delay`, no annotation | Swift `catch`: domain `KotlinException`, `kotlinException` prints as `kotlinx.coroutines.TimeoutCancellationException` |
| the same with the annotation | the same |
| Kotlin throws `CancellationException` directly, no annotation | Swift `catch`: `kotlinException` has the Swift type `KotlinCancellationException` |

- **The coroutine the bridge starts has no `Job` in its context** (`hang` records this), so there is nothing a Swift cancellation could cancel.
- **A Kotlin cancellation is not Swift's `CancellationError`.** `error is CancellationError` is false in all three cases.

## Baseline headers for step 1

For the plan's step 1 (the baseline inventory), both frameworks were built from `main` at `173a9a9`, the plan's base, with a clean tree: `./gradlew :kvid-embed-onnx-ios-framework:assembleKvidEmbedReleaseXCFramework :kvid-core:assembleKvidCoreReleaseXCFramework`, build successful. The generated headers and their Swift views are in [baseline-headers/](baseline-headers/), for the inventory script to be written and tried against.

| Framework | Header | Completion handlers | Notes ending "are fatal" | `error:` parameters | `async throws` in the Swift view |
|---|---|---|---|---|---|
| KvidCore | 4,621 lines | 89 | 89 | 0 | 89 |
| KvidEmbed | 4,875 lines | 91 | 91 | 0 | 91 |

- **The device and simulator slices have byte-identical headers** in each framework, so one copy of each is committed; `baseline-headers/sha256.txt` has their hashes.
- **No plain function throws in the Swift view** of either framework.
- **These headers have no study marks.** Against the headers built at `49d34fc` each differs by 19 lines, all of them the `VectorIndexMarks` protocol and the `vectorIndexMarks` property.
- The Swift views are from `swift-synthesize-interface` for the simulator slice, as in the Swift error check.
- No inventory was made here; the inventory script is the cloud session's.

## Not shown

- **This is a probe framework, not kvid.** It shows what the compiler and the bridge do with these shapes. It does not show that kvid's own code lets a forwarded Swift error pass unchanged, for example through `indexVectors`.
- **Simulator only,** one release build, one run of each case.
- **JVM class files only.** Android uses the same compiler backend; its artifacts were not built. No Java caller was compiled; step 4 of the plan does both.
- **`Kvid.use`,** an inline extension that takes a plain block, was not probed.
- **Wiring a Swift cancellation to Kotlin** (a cancellation handler on the Swift side) was not tried.
