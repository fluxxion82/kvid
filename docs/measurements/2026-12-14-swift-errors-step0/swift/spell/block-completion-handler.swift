import Foundation
import Probe
final class B: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?, completionHandler: @escaping @Sendable (Any?, (any Error)?) -> Void) { completionHandler(nil, nil) }
}
