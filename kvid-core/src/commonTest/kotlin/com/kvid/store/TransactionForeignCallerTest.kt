package com.kvid.store

import kotlin.coroutines.Continuation
import kotlin.coroutines.EmptyCoroutineContext
import kotlin.coroutines.startCoroutine
import kotlin.coroutines.suspendCoroutine
import kotlin.test.Test
import kotlin.test.assertEquals
import kotlin.test.assertFailsWith

/**
 * A transaction block whose calls on the receiver arrive in a coroutine of their own, with an empty
 * context. That is how a block written in Swift calls the receiver (the Swift error cases show the same
 * refusal on the simulator), so this is the limit the README states: transactions are not usable from
 * Swift yet.
 */
class TransactionForeignCallerTest {
    private suspend fun <T> foreign(block: suspend () -> T): T = suspendCoroutine { caller ->
        block.startCoroutine(Continuation(EmptyCoroutineContext) { caller.resumeWith(it) })
    }

    @Test fun theReceiverRefusesACallFromAnotherCoroutineAndNothingIsCommitted() = storeTest { dir ->
        val store = Kvid.create(dir.file("notes.kvid"))
        try {
            val before = store.put("committed before")
            val refused = assertFailsWith<KvidException.Usage> {
                store.transaction { foreign { put("refused, so never staged") } }
            }
            assertEquals("KV_USAGE", refused.code)
            assertEquals(listOf(before), store.list().items.map { it.id })
            store.put("committed after")  // the store still works
            assertEquals(2, store.list().items.size)
        } finally { store.close() }
    }
}
