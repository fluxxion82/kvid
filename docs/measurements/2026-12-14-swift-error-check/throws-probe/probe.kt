package probe

class Failing(val n: Int) {
    init { require(n > 0) { "n must be positive" } }
}

class Annotated @Throws(Exception::class) constructor(val n: Int) {
    init { require(n > 0) { "n must be positive" } }
}

data class Opts(val n: Int = 1) {
    init { require(n > 0) { "n must be positive" } }
}

interface Source {
    @Throws(Exception::class)
    suspend fun load(key: String): String
}

object Api {
    fun plainUnannotated(n: Int): Int { require(n > 0); return n }

    @Throws(Exception::class)
    fun plainException(n: Int): Int { require(n > 0); return n }

    @Throws(Throwable::class)
    fun plainThrowable(n: Int): Int { require(n > 0); return n }

    @Throws(IllegalArgumentException::class, kotlin.coroutines.cancellation.CancellationException::class)
    fun plainList(n: Int): Int { require(n > 0); return n }

    suspend fun suspendUnannotated(n: Int): Int { require(n > 0); return n }

    @Throws(Exception::class)
    suspend fun suspendException(n: Int): Int { require(n > 0); return n }

    @Throws(Throwable::class)
    suspend fun suspendThrowable(n: Int): Int { require(n > 0); return n }

    @Throws(Exception::class)
    suspend fun useSource(source: Source): String = source.load("k")

    val unannotatedGetter: Int get() = error("boom")

}
