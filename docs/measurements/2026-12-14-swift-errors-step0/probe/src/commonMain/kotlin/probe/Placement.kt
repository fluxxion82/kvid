package probe

// Probe 1: where @Throws must sit on an expect/actual suspend function.
// The shape is OnnxEmbedder's: an expect class with a companion `open`.
expect class Opener {
    companion object {
        suspend fun neither(fail: Boolean): String

        @Throws(Exception::class)
        suspend fun expectOnly(fail: Boolean): String

        suspend fun actualOnly(fail: Boolean): String

        @Throws(Exception::class)
        suspend fun both(fail: Boolean): String

        // annotated on the iOS actual only
        suspend fun iosActualOnly(fail: Boolean): String
    }
}

// The same four placements on top-level functions.
expect suspend fun topNeither(fail: Boolean): String

@Throws(Exception::class)
expect suspend fun topExpectOnly(fail: Boolean): String

expect suspend fun topActualOnly(fail: Boolean): String

@Throws(Exception::class)
expect suspend fun topBoth(fail: Boolean): String

internal fun result(fail: Boolean, name: String): String {
    require(!fail) { "$name failed" }
    return name
}
