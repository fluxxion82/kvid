import Foundation
import KvidCore
final class SwiftEmbedder: NSObject, Embedder {
    let spec: EmbeddingSpec
    init(spec: EmbeddingSpec) { self.spec = spec }
    func embed(texts: [String]) async throws -> [KotlinFloatArray] { [] }
}
