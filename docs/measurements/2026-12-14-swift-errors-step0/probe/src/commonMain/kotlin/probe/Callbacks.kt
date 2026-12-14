package probe

import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.update

// Probe 3: Swift implementations called from Kotlin. PEmbedder has today's shape of kvid's Embedder
// (no annotation); PEmbedderT is the same interface with the annotation on the root declaration.
interface PEmbedder {
    suspend fun embed(texts: List<String>): List<FloatArray>
}

interface PEmbedderT {
    @Throws(Exception::class)
    suspend fun embed(texts: List<String>): List<FloatArray>
}

class PTransaction internal constructor() {
    var staged: Int = 0
        private set

    @Throws(Exception::class)
    suspend fun put(text: String): Int {
        staged++
        return staged
    }

    @Throws(Exception::class)
    suspend fun failing(): Int = throw IllegalStateException("receiver call failed")
}

object Journal {
    private val lines = MutableStateFlow(listOf<String>())

    fun add(line: String) = lines.update { it + line }

    fun text(): String = lines.value.joinToString("\n")

    fun clear() {
        lines.value = emptyList()
    }
}

internal fun describe(t: Throwable): String =
    "${t::class.qualifiedName ?: t::class.simpleName} message=${t.message}"

object Calls {
    /** What Kotlin sees when a Swift embedder returns or fails. Never throws. */
    suspend fun describeEmbed(embedder: PEmbedder): String = try {
        val vectors = embedder.embed(listOf("a", "b"))
        "kotlin received ${vectors.size} vectors of ${vectors.firstOrNull()?.size}"
    } catch (t: Throwable) {
        "kotlin caught ${describe(t)}"
    }

    suspend fun describeEmbedT(embedder: PEmbedderT): String = try {
        val vectors = embedder.embed(listOf("a", "b"))
        "kotlin received ${vectors.size} vectors of ${vectors.firstOrNull()?.size}"
    } catch (t: Throwable) {
        "kotlin caught ${describe(t)}"
    }

    /** The round trip: the embedder's failure leaves through an annotated function, as indexVectors would let it. */
    @Throws(Exception::class)
    suspend fun passThrough(embedder: PEmbedder): Int = embedder.embed(listOf("a")).size

    @Throws(Exception::class)
    suspend fun passThroughT(embedder: PEmbedderT): Int = embedder.embed(listOf("a")).size

    /** Today's shape: no annotation on the outer function. */
    suspend fun passThroughBare(embedder: PEmbedder): Int = embedder.embed(listOf("a")).size

    /** kvid's transaction shape: commit when the block returns, roll back and rethrow when it throws. */
    @Throws(Exception::class)
    suspend fun <T> transaction(block: suspend PTransaction.() -> T): T {
        val tx = PTransaction()
        try {
            val value = tx.block()
            Journal.add("transaction committed, staged=${tx.staged}")
            return value
        } catch (t: Throwable) {
            Journal.add("transaction rolled back, staged=${tx.staged}, block threw ${describe(t)}")
            throw t
        }
    }
}
