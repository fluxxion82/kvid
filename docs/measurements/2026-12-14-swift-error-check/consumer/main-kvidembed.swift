// Error check for the Swift export (targeted-vector-save step 1, local session). A copy of
// kvid-embed-onnx-ios-framework/swift-check/main.swift changed to make calls that must fail, each inside
// do/catch, to see whether `catch` runs or the process terminates. Not part of any check; nothing is fixed here.
//
// Usage: kvid-error-check embedder MISSING_MODEL_ONNX VOCAB_TXT
//        kvid-error-check store NEW_STORE_PATH
// Every step prints a [kvid-error-check] line and flushes it, so the last line before a termination is visible.
import Foundation
import KvidEmbed

func say(_ s: String) { print("[kvid-error-check] \(s)"); fflush(stdout) }
let args = CommandLine.arguments
guard args.count >= 3 else { say("usage: embedder MISSING_MODEL VOCAB | store NEW_STORE_PATH"); exit(64) }

switch args[1] {
case "embedder":
    say("model file exists: \(FileManager.default.fileExists(atPath: args[2])); vocab file exists: \(FileManager.default.fileExists(atPath: args[3]))")
    say("calling OnnxEmbedder.open inside do/catch")
    do {
        let options = OnnxOptions(intraOpThreads: nil, maxBatchSize: 4, sortByLength: true, cpuMemoryArena: true, memoryPattern: true)
        let embedder = try await OnnxEmbedder.companion.open(
            modelPath: args[2], vocabPath: args[3], model: BertEmbeddingModel.companion.BGE_SMALL_EN_V1_5, options: options)
        say("no error: the embedder opened")
        embedder.close()
        exit(2)
    } catch {
        say("catch ran: \(type(of: error)): \(error)")
        exit(0)
    }
case "store":
    let limits = Limits(bodyBytes: 16 * 1024 * 1024, metadataBytes: 64 * 1024, titleBytes: 1024, tagsPerVersion: 256,
                        tagCodePoints: 128, uriBytes: 2048, queryBytes: 4096, pageSize: 500)
    let storeOptions = StoreOptions(uniqueUri: false, busyTimeoutMs: 5000, limits: limits)
    let put = PutOptions(title: nil, metadata: nil, uri: nil, tags: [], eventTimeMs: nil, documentId: nil)
    do {
        let store = try await Kvid.companion.create(path: args[2], options: storeOptions)
        say("store created")
        // control: the same call on a document that exists
        let id = try await store.put(text: "first", options: put)
        let version = try await store.update(id: id, text: "second", options: put)
        say("control: update of an existing document returned version \(version)")
        say("calling update of an unknown id inside do/catch")
        do {
            let v = try await store.update(id: "no-such-document", text: "third", options: put)
            say("no error: update returned \(v)")
            exit(2)
        } catch {
            say("catch ran: \(type(of: error)): \(error)")
            exit(0)
        }
    } catch {
        say("an earlier call failed: \(type(of: error)): \(error)")
        exit(3)
    }
default:
    say("unknown case \(args[1])"); exit(64)
}
