import Foundation
import Probe
final class E: NSObject, PEmbedder {
    func embed(texts: [String], completionHandler: @escaping @Sendable ([KotlinFloatArray]?, (any Error)?) -> Void) { completionHandler([], nil) }
}
