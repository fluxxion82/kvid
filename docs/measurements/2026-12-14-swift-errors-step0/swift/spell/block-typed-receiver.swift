import Foundation
import Probe
final class B: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: PTransaction) async throws -> String { "" }
}
