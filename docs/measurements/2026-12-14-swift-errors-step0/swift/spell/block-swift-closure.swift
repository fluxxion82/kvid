import Foundation
import Probe
func use() async throws {
    _ = try await Calls.shared.transaction(block: { (tx: PTransaction) async throws -> Any? in try await tx.put(text: "a") })
}
