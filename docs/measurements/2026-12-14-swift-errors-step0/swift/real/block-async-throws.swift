import Foundation
import KvidCore
final class Block: NSObject, KotlinSuspendFunction1 {
    func invoke(p1: Any?) async throws -> Any? {
        let tx = p1 as! Transaction
        _ = tx
        return nil
    }
}
func use(store: Kvid) async throws { _ = try await store.transaction(block: Block()) }
