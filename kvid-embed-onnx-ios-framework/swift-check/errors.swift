// Error cases of the Swift export (planning: docs/plans/swift-errors.md, stage 1). Each case makes a call
// that must fail and requires the failure to arrive in `catch` with the right Kotlin exception; before
// the library declared its exceptions, every one of these calls ended the process instead.
//
// errors.sh builds this file once against KvidCore and once against KvidEmbed, and runs each case in a
// process of its own: a case that terminates the process cannot hide another case's result.
//
// Usage: kvid-swift-errors CASE WORK_DIR [MODEL_ONNX VOCAB_TXT]
// A case that passes prints "[kvid-swift-errors] PASSED case=<name> ..." as its last line and exits 0.
// Anything else is a failure: another exit status, a signal, or no PASSED line.
import Foundation
#if canImport(KvidEmbed)
import KvidEmbed
let framework = "KvidEmbed"
#else
import KvidCore
let framework = "KvidCore"
#endif

func say(_ text: String) { print("[kvid-swift-errors] \(text)"); fflush(stdout) }
func fail(_ text: String) -> Never { say("FAILED \(text)"); exit(1) }
func passed(_ name: String, _ detail: String) -> Never { say("PASSED case=\(name) framework=\(framework) \(detail)"); exit(0) }

/// The Kotlin exception an error from the library carries, or nil for an error that is not Kotlin's.
func kotlinException(_ error: Error) -> Any? { (error as NSError).kotlinException }

func describe(_ error: Error) -> String {
    let ns = error as NSError
    let kotlin = ns.kotlinException.map { "\(type(of: $0)): \($0)" } ?? "nil"
    return "domain=\(ns.domain) code=\(ns.code) kotlinException=\(kotlin)"
}

// The exported API has no default arguments, so the Kotlin defaults are spelled out.
let limits = Limits(bodyBytes: 16 * 1024 * 1024, metadataBytes: 64 * 1024, titleBytes: 1024, tagsPerVersion: 256,
                    tagCodePoints: 128, uriBytes: 2048, queryBytes: 4096, pageSize: 500)
let storeOptions = StoreOptions(uniqueUri: false, busyTimeoutMs: 5000, limits: limits)
let noOptions = PutOptions(title: nil, metadata: nil, uri: nil, tags: [], eventTimeMs: nil, documentId: nil)
let firstPage = ListOptions(limit: 50, cursor: nil, sinceEventTimeMs: nil, untilEventTimeMs: nil, tags: [], uriPrefix: nil)

/// Requires `error` to carry a KvidException of type T with the given code.
func requireKvid<T: KvidException>(_ error: Error, _ type: T.Type, code: String, in name: String) -> String {
    guard let exception = kotlinException(error) as? KvidException else { fail("case=\(name): not a KvidException: \(describe(error))") }
    guard exception is T else { fail("case=\(name): expected \(T.self), got \(Swift.type(of: exception)): \(describe(error))") }
    guard exception.code == code else { fail("case=\(name): expected code \(code), got \(exception.code)") }
    return "type=\(T.self) code=\(exception.code)"
}

/// The error that the Swift code of these cases throws.
let sentinel = NSError(domain: "KvidSwiftErrorsSentinel", code: 42, userInfo: [NSLocalizedDescriptionKey: "sentinel from Swift code"])

/// A transaction block that calls the transaction's receiver. A call from Swift into a suspend function runs
/// in a coroutine of its own, and the receiver refuses every caller but the transaction's coroutine, so the
/// call fails with KvidException.Usage: a block written in Swift cannot read or write through the
/// transaction yet. The error is not caught here, so it travels back to Kotlin, which rolls back.
final class ReceiverBlock: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?) async throws -> Any? {
        let tx = p1 as! Transaction
        _ = try await tx.put(text: "refused, so never staged", options: noOptions)
        return nil
    }
}

/// A transaction block that fails with an error of its own, without touching the receiver.
final class ThrowingBlock: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?) async throws -> Any? { throw sentinel }
}

/// An Embedder written in Swift that fails with an error of its own.
final class SentinelEmbedder: NSObject, Embedder {
    let spec = EmbeddingSpec(model: "swift-sentinel", modelDigest: "test:1", tokenizer: "none", dimensions: 3, pooling: "none",
                             normalized: false, metric: VectorMetric.cosine, maxInputTokens: nil)
    func embed(texts: [String]) async throws -> [KotlinFloatArray] { throw sentinel }
}

let args = CommandLine.arguments
guard args.count >= 3 else { say("usage: kvid-swift-errors CASE WORK_DIR [MODEL_ONNX VOCAB_TXT]"); exit(64) }
let name = args[1]
let storePath = args[2] + "/" + name + ".kvid"

do {
    switch name {
    case "not-found":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        let id = try await store.put(text: "first", options: noOptions)
        let version = try await store.update(id: id, text: "second", options: noOptions)  // control: the same call succeeds
        guard version.int64Value > 0 else { fail("case=\(name): the control update returned \(version)") }
        do {
            _ = try await store.update(id: "no-such-document", text: "third", options: noOptions)
            fail("case=\(name): update of an unknown id returned")
        } catch {
            let detail = requireKvid(error, KvidException.NotFound.self, code: "KV_NOT_FOUND", in: name)
            try await store.close()
            passed(name, detail)
        }

    case "locked":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        do {
            _ = try await Kvid.companion.open(path: storePath, options: storeOptions)  // the first writer is still open
            fail("case=\(name): a second writable open returned")
        } catch {
            let detail = requireKvid(error, KvidException.Locked.self, code: "KV_LOCKED", in: name)
            try await store.close()
            let reopened = try await Kvid.companion.open(path: storePath, options: storeOptions)  // and the path is free again
            try await reopened.close()
            passed(name, detail)
        }

    case "closed":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        let id = try await store.put(text: "first", options: noOptions)
        try await store.close()
        do {
            _ = try await store.get(id: id, asOfSeq: nil)
            fail("case=\(name): get after close returned")
        } catch {
            passed(name, requireKvid(error, KvidException.Closed.self, code: "KV_CLOSED", in: name))
        }

    case "transaction-receiver":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        _ = try await store.put(text: "committed before", options: noOptions)
        do {
            _ = try await store.transaction(block: ReceiverBlock())
            fail("case=\(name): the transaction returned although its block called the receiver from Swift")
        } catch {
            let detail = requireKvid(error, KvidException.Usage.self, code: "KV_USAGE", in: name)
            let count = try await store.list(options: firstPage).items.count
            guard count == 1 else { fail("case=\(name): \(count) documents after the failed transaction, expected 1") }
            _ = try await store.put(text: "committed after", options: noOptions)  // the store still works
            try await store.close()
            passed(name, detail + " documents_after=1")
        }

    case "transaction-swift-error":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        _ = try await store.put(text: "committed before", options: noOptions)
        do {
            _ = try await store.transaction(block: ThrowingBlock())
            fail("case=\(name): the transaction returned although its block failed")
        } catch {
            let ns = error as NSError
            guard ns.domain == sentinel.domain, ns.code == sentinel.code else { fail("case=\(name): not the block's own error: \(describe(error))") }
            let count = try await store.list(options: firstPage).items.count
            guard count == 1 else { fail("case=\(name): \(count) documents after the failed transaction, expected 1") }
            _ = try await store.put(text: "committed after", options: noOptions)  // the store still works
            try await store.close()
            passed(name, "domain=\(ns.domain) code=\(ns.code) documents_after=1")
        }

    case "swift-embedder-error":
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        _ = try await store.put(text: "a note to embed", options: noOptions)
        do {
            _ = try await store.indexVectors(embedder: SentinelEmbedder(), batchSize: 32, maxDocuments: Int32.max)
            fail("case=\(name): indexVectors returned although the embedder failed")
        } catch {
            let ns = error as NSError
            guard ns.domain == sentinel.domain, ns.code == sentinel.code else { fail("case=\(name): not the embedder's own error: \(describe(error))") }
            let pending = try await store.vectorStatus().pending
            guard pending == 1 else { fail("case=\(name): \(pending) documents pending, expected 1") }
            try await store.close()
            passed(name, "domain=\(ns.domain) code=\(ns.code) pending=1")
        }

#if canImport(KvidEmbed)
    case "missing-model", "embed-after-close", "closed-embedder-index":
        guard args.count == 5 else { fail("case=\(name) needs MODEL_ONNX and VOCAB_TXT") }
        let options = OnnxOptions(intraOpThreads: nil, maxBatchSize: 4, sortByLength: true, cpuMemoryArena: true, memoryPattern: true)
        let model = BertEmbeddingModel.companion.BGE_SMALL_EN_V1_5
        // control: the real model opens
        let embedder = try await OnnxEmbedder.companion.open(modelPath: args[3], vocabPath: args[4], model: model, options: options)
        if name == "missing-model" {
            embedder.close()
            do {
                _ = try await OnnxEmbedder.companion.open(modelPath: args[3] + ".missing", vocabPath: args[4], model: model, options: options)
                fail("case=\(name): open of a missing model returned")
            } catch {
                // The embedder has no exception type of its own yet: Kotlin's IllegalArgumentException has no
                // Swift name, so the Kotlin class is read from the exception's description.
                guard let exception = kotlinException(error) else { fail("case=\(name): not a Kotlin exception: \(describe(error))") }
                guard "\(exception)".hasPrefix("kotlin.IllegalArgumentException") else { fail("case=\(name): \(describe(error))") }
                passed(name, "kotlin=IllegalArgumentException")
            }
        }
        embedder.close()
        if name == "embed-after-close" {
            do {
                _ = try await embedder.embed(texts: ["a non-empty batch"])
                fail("case=\(name): embed after close returned")
            } catch {
                guard let exception = kotlinException(error) as? KotlinIllegalStateException else { fail("case=\(name): \(describe(error))") }
                passed(name, "kotlin=IllegalStateException message=\(exception.message ?? "")")
            }
        }
        // closed-embedder-index: a closed real embedder inside indexVectors
        let store = try await Kvid.companion.create(path: storePath, options: storeOptions)
        _ = try await store.put(text: "a note to embed", options: noOptions)
        do {
            _ = try await store.indexVectors(embedder: embedder, batchSize: 32, maxDocuments: Int32.max)
            fail("case=\(name): indexVectors returned with a closed embedder")
        } catch {
            guard kotlinException(error) is KotlinIllegalStateException else { fail("case=\(name): \(describe(error))") }
            let pending = try await store.vectorStatus().pending
            guard pending == 1 else { fail("case=\(name): \(pending) documents pending, expected 1") }
            try await store.close()
            passed(name, "kotlin=IllegalStateException pending=1")
        }
#endif

    default:
        say("unknown case \(name) for \(framework)")
        exit(64)
    }
} catch {
    fail("case=\(name): a call that should succeed failed: \(describe(error))")
}
