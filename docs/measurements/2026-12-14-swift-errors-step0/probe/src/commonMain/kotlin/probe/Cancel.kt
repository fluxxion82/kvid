package probe

import kotlin.coroutines.cancellation.CancellationException
import kotlin.coroutines.coroutineContext
import kotlinx.coroutines.Job
import kotlinx.coroutines.delay
import kotlinx.coroutines.withTimeout

// Probe 4: cancellation in both directions.
object Cancel {
    /** Suspends for [millis]. Records whether the coroutine was cancelled while it waited. */
    suspend fun hang(millis: Long): String {
        Journal.add("hang: started, job in context=${coroutineContext[Job] != null}")
        try {
            delay(millis)
            Journal.add("hang: delay finished normally")
            return "completed"
        } catch (e: CancellationException) {
            Journal.add("hang: cancelled in Kotlin: ${describe(e)}")
            throw e
        }
    }

    @Throws(Exception::class)
    suspend fun hangT(millis: Long): String = hang(millis)

    /** A cancellation that starts in Kotlin: withTimeout cancels the wait. No annotation. */
    suspend fun kotlinTimeout(): String = withTimeout(100) { delay(10_000); "not reached" }

    @Throws(Exception::class)
    suspend fun kotlinTimeoutT(): String = withTimeout(100) { delay(10_000); "not reached" }

    /** A CancellationException thrown directly. No annotation. */
    suspend fun kotlinThrowsCancellation(): String = throw CancellationException("cancelled by Kotlin")
}
