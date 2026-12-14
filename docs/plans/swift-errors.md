# Plan: make kvid's errors reach Swift's `catch`

_Written December 14 by the cloud session, for the owner and for review by Codex before any code is written. It follows the [Swift error check](../measurements/2026-12-14-swift-error-check/README.md) by the local session. No default changes._

## The problem

- **Every suspend function of the library looks throwing in Swift and is not.** Swift sees `async throws`, but the generated header says only cancellation is converted to an error and every other Kotlin exception is fatal.
- **Confirmed on the simulator.** Three calls inside `do`/`catch` ended the process instead of reaching `catch`:
  - opening the embedder with a missing model file;
  - updating an unknown note through KvidEmbed;
  - the same through KvidCore.
- **The cause** is that no function in the main sources declares what it throws (`@Throws`). There are 89 exported suspend functions in KvidCore and 91 in KvidEmbed.
- **Who is affected:** any Swift app that calls the frameworks directly. The sample app is not, because it handles errors in its shared Kotlin code.
- **Not suspend functions are affected too.** Kotlin exports them without `throws`, so an exception from one of them is also fatal. None was called to fail in the check.

## Design

### Declare the errors

- **Every exported function that can fail declares `@Throws(Exception::class)`.** That covers suspend functions and plain ones, in `kvid-core`, `kvid-embed-onnx` and the framework module.
  - `Exception` includes cancellation, every `KvidException`, and the argument and state errors the embedder raises today (a missing model file is an `IllegalArgumentException`).
  - Errors that are not exceptions (out of memory, assertion failures) stay fatal, which is right.
  - Swift receives an `NSError` that carries the Kotlin exception, so a caller can read the `KvidException` subclass and its `code`.
- **Why the broad class and not a list.**
  - A list such as `KvidException` and `CancellationException` would leave the embedder's errors fatal, since it has no exception type of its own.
  - A list also breaks silently when a function starts throwing a new type.
  - The cost is that a programming error, such as an invalid argument, reaches `catch` instead of stopping the app. For a library that is the safer side.
- **Kotlin callers see no change.** `@Throws` only affects the exported header.

### Keep it true

- **A header check in the local check and CI:** after the frameworks are built, no exported function may carry the note "Other uncaught Kotlin exceptions are fatal", apart from an explicit allowlist of functions that cannot throw.
- **The Swift consumer check gains failing calls** that must reach `catch`, and reads the error:
  - a missing model file;
  - an update of an unknown note, with the `KvidException` code checked;
  - a second open of a store that is already open for writing.

### Not in this plan

- **An exception type for the embedder.** A missing model file as `IllegalArgumentException` is awkward to tell apart in Swift. Worth its own decision; this plan only makes it catchable.
- **Swift implementations of `Embedder`** that throw into Kotlin.
- **The sample app,** which already handles errors in Kotlin.

## Open points for review

1. **`Exception` or a narrower list.** The plan takes `Exception`, for the reasons above.
2. **Whether plain functions that cannot realistically fail** (getters, `close()` on an embedder) are annotated anyway or put on the allowlist.
3. **Whether to add the embedder's own exception type now,** since the library is unpublished and the change is cheap today.

## Steps

1. **Annotate,** on a new branch from `main`, `phase-5-swift-errors`. No behaviour changes in Kotlin, so the existing tests must pass unchanged.
2. **Add the header check and the Swift cases** to `scripts/check-local.sh` (the `ios-framework` part) and so to CI.
3. **Verify on a Mac.** The cloud session cannot build the frameworks. CI's iOS job does, but it cannot download the ONNX Runtime archive at present (its host serves a wrong certificate and CI's cache expired), so until that recovers the local session runs the `ios` and `ios-framework` parts.
4. **Document:** a short "Errors in Swift" section in the README, with one `do`/`catch` example that reads a `KvidException` code.

## Who does what

- **Codex:** reviews this plan, then the diff.
- **Cloud session:** steps 1, 2 and 4.
- **Local session:** step 3 on the Mac. It does not change code.
- **Owner:** the go-ahead, the open points, and the merge to `main`.

## Done when

- The three calls of the check, and the new cases, reach `catch` on the simulator with the right error.
- The header check passes: no exported function is left with the fatal note outside the allowlist.
- JVM and Android tests are unchanged and green.
