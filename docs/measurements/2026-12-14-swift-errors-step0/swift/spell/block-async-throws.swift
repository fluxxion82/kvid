import Foundation
import Probe
final class B: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?) async throws -> Any? { nil }
}
func use() async throws { _ = try await Calls.shared.transaction(block: B()) }
