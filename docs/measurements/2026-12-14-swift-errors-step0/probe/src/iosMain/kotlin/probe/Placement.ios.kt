package probe

actual class Opener {
    actual companion object {
        actual suspend fun neither(fail: Boolean): String = result(fail, "neither")

        actual suspend fun expectOnly(fail: Boolean): String = result(fail, "expectOnly")

        @Throws(Exception::class)
        actual suspend fun actualOnly(fail: Boolean): String = result(fail, "actualOnly")

        @Throws(Exception::class)
        actual suspend fun both(fail: Boolean): String = result(fail, "both")

        @Throws(Exception::class)
        actual suspend fun iosActualOnly(fail: Boolean): String = result(fail, "iosActualOnly")
    }
}

actual suspend fun topNeither(fail: Boolean): String = result(fail, "topNeither")

actual suspend fun topExpectOnly(fail: Boolean): String = result(fail, "topExpectOnly")

@Throws(Exception::class)
actual suspend fun topActualOnly(fail: Boolean): String = result(fail, "topActualOnly")

@Throws(Exception::class)
actual suspend fun topBoth(fail: Boolean): String = result(fail, "topBoth")
