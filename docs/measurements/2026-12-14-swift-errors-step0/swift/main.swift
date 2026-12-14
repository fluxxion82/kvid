// Throwaway consumer for step 0 of docs/plans/swift-errors.md. One case per process:
//   probe-consumer <case>
// A case that reaches its end prints "CASE <name> DONE" and exits 0.
import Foundation
import Probe

enum ProbeError: Error { case sentinel }

let sentinel = NSError(domain: "ProbeSentinel", code: 42, userInfo: [NSLocalizedDescriptionKey: "sentinel from Swift"])

func describe(_ error: Error) -> String {
    let ns = error as NSError
    var parts = ["swiftType=\(type(of: error))", "domain=\(ns.domain)", "code=\(ns.code)"]
    if let k = ns.kotlinException {
        parts.append("kotlinException=\(type(of: k)) \"\(k)\"")
    } else {
        parts.append("kotlinException=nil")
    }
    parts.append("sameObjectAsSentinel=\(ns === sentinel)")
    parts.append("isProbeError=\((error as? ProbeError) != nil)")
    parts.append("isSwiftCancellationError=\(error is CancellationError)")
    return parts.joined(separator: " ")
}

func vectors(_ count: Int) -> [KotlinFloatArray] { (0..<count).map { _ in KotlinFloatArray(size: 3) } }

enum Outcome { case ok, nsError, swiftError }

/// The `async throws` spelling. One class can serve both protocols: the selector is the same.
final class AsyncEmbedder: NSObject, PEmbedder, PEmbedderT {
    let outcome: Outcome
    init(_ outcome: Outcome) { self.outcome = outcome }
    func embed(texts: [String]) async throws -> [KotlinFloatArray] {
        switch outcome {
        case .ok: return vectors(texts.count)
        case .nsError: throw sentinel
        case .swiftError: throw ProbeError.sentinel
        }
    }
}

/// The completion-handler spelling.
final class HandlerEmbedder: NSObject, PEmbedder, PEmbedderT {
    let outcome: Outcome
    init(_ outcome: Outcome) { self.outcome = outcome }
    func embed(texts: [String], completionHandler: @escaping @Sendable ([KotlinFloatArray]?, (any Error)?) -> Void) {
        switch outcome {
        case .ok: completionHandler(vectors(texts.count), nil)
        case .nsError: completionHandler(nil, sentinel)
        case .swiftError: completionHandler(nil, ProbeError.sentinel)
        }
    }
}

enum BlockMode { case ok, propagate, swallow, ownError }

/// A transaction block in the `async throws` spelling.
final class AsyncBlock: NSObject, KotlinSuspendFunction1 {
    let mode: BlockMode
    init(_ mode: BlockMode) { self.mode = mode }
    func invoke(p1: Any?) async throws -> Any? {
        let tx = p1 as! PTransaction
        _ = try await tx.put(text: "a")
        switch mode {
        case .ok:
            return "block value"
        case .propagate:
            _ = try await tx.failing()
            return "not reached"
        case .swallow:
            do { _ = try await tx.failing() } catch { print("swift block caught and kept:", describe(error)) }
            return "block value after keeping the error"
        case .ownError:
            throw sentinel
        }
    }
}

/// A transaction block in the completion-handler spelling; it passes the receiver's error on.
final class HandlerBlock: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?, completionHandler: @escaping @Sendable (Any?, (any Error)?) -> Void) {
        let tx = p1 as! PTransaction
        tx.put(text: "a") { _, _ in
            tx.failing { value, error in completionHandler(error == nil ? value : nil, error) }
        }
    }
}

func report<T>(_ label: String, _ body: () async throws -> T) async {
    do {
        let value = try await body()
        print("\(label): returned \(value)")
    } catch {
        print("\(label): swift caught \(describe(error))")
    }
}

func cancelSwiftTask(annotated: Bool) async {
    let start = Date()
    let task = Task { () -> String in
        do {
            let value = annotated ? try await Cancel.shared.hangT(millis: 3000) : try await Cancel.shared.hang(millis: 3000)
            return "the call returned \"\(value)\"; Task.isCancelled=\(Task.isCancelled)"
        } catch {
            return "the call threw \(describe(error))"
        }
    }
    try? await Task.sleep(nanoseconds: 500_000_000)
    task.cancel()
    let cancelled = Date().timeIntervalSince(start)
    let result = await task.value
    let finished = Date().timeIntervalSince(start)
    print(String(format: "task.cancel() at %.2f s; the task ended at %.2f s", cancelled, finished))
    print(result)
}

let name = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : ""
setvbuf(stdout, nil, _IONBF, 0)
print("CASE \(name) START")
switch name {
// Probe 1 at run time: which placements reach catch
case "place-neither": await report(name) { try await Opener.companion.neither(fail: true) }
case "place-expectOnly": await report(name) { try await Opener.companion.expectOnly(fail: true) }
case "place-actualOnly": await report(name) { try await Opener.companion.actualOnly(fail: true) }
case "place-both": await report(name) { try await Opener.companion.both(fail: true) }
case "place-iosActualOnly": await report(name) { try await Opener.companion.iosActualOnly(fail: true) }
case "place-control": await report(name) { try await Opener.companion.neither(fail: false) }

// Probe 3: what Kotlin sees from a Swift embedder
case "embed-async-ok": print(try await Calls.shared.describeEmbed(embedder: AsyncEmbedder(.ok)))
case "embed-async-nserror": print(try await Calls.shared.describeEmbed(embedder: AsyncEmbedder(.nsError)))
case "embed-async-swifterror": print(try await Calls.shared.describeEmbed(embedder: AsyncEmbedder(.swiftError)))
case "embed-handler-ok": print(try await Calls.shared.describeEmbed(embedder: HandlerEmbedder(.ok)))
case "embed-handler-nserror": print(try await Calls.shared.describeEmbed(embedder: HandlerEmbedder(.nsError)))
case "embed-annotated-async-nserror": print(try await Calls.shared.describeEmbedT(embedder: AsyncEmbedder(.nsError)))
case "embed-annotated-handler-swifterror": print(try await Calls.shared.describeEmbedT(embedder: HandlerEmbedder(.swiftError)))

// Probe 3: the round trip Swift -> Kotlin -> Swift
case "round-async-nserror": await report(name) { try await Calls.shared.passThrough(embedder: AsyncEmbedder(.nsError)) }
case "round-async-swifterror": await report(name) { try await Calls.shared.passThrough(embedder: AsyncEmbedder(.swiftError)) }
case "round-handler-nserror": await report(name) { try await Calls.shared.passThrough(embedder: HandlerEmbedder(.nsError)) }
case "round-annotated-async-nserror": await report(name) { try await Calls.shared.passThroughT(embedder: AsyncEmbedder(.nsError)) }
case "round-ok": await report(name) { try await Calls.shared.passThrough(embedder: AsyncEmbedder(.ok)) }
case "round-bare-async-nserror": await report(name) { try await Calls.shared.passThroughBare(embedder: AsyncEmbedder(.nsError)) }

// Probe 3: the transaction block
case "tx-async-ok": await report(name) { try await Calls.shared.transaction(block: AsyncBlock(.ok)) ?? "nil" }
case "tx-async-propagate": await report(name) { try await Calls.shared.transaction(block: AsyncBlock(.propagate)) ?? "nil" }
case "tx-async-swallow": await report(name) { try await Calls.shared.transaction(block: AsyncBlock(.swallow)) ?? "nil" }
case "tx-async-ownerror": await report(name) { try await Calls.shared.transaction(block: AsyncBlock(.ownError)) ?? "nil" }
case "tx-handler-propagate": await report(name) { try await Calls.shared.transaction(block: HandlerBlock()) ?? "nil" }

// Probe 4: cancellation
case "cancel-swift-task": await cancelSwiftTask(annotated: false)
case "cancel-swift-task-annotated": await cancelSwiftTask(annotated: true)
case "cancel-kotlin-timeout": await report(name) { try await Cancel.shared.kotlinTimeout() }
case "cancel-kotlin-timeout-annotated": await report(name) { try await Cancel.shared.kotlinTimeoutT() }
case "cancel-kotlin-throws": await report(name) { try await Cancel.shared.kotlinThrowsCancellation() }
default:
    print("unknown case")
    exit(2)
}
let journal = Journal.shared.text()
if !journal.isEmpty { print("kotlin journal:\n" + journal.split(separator: "\n").map { "  " + $0 }.joined(separator: "\n")) }
print("CASE \(name) DONE")
