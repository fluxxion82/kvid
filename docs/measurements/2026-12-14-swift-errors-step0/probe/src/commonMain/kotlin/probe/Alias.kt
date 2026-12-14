package probe

import kotlin.reflect.KClass

// Probe 2: an annotation that is @Throws on Native only. The JVM source set has no actual for it.
@OptIn(ExperimentalMultiplatform::class)
@OptionalExpectation
@Target(AnnotationTarget.FUNCTION, AnnotationTarget.CONSTRUCTOR)
@Retention(AnnotationRetention.BINARY)
expect annotation class NativeThrows(vararg val exceptionClasses: KClass<out Throwable>)

interface AliasRoot {
    @NativeThrows(Exception::class)
    suspend fun aliasInterfaceSuspend(fail: Boolean): String
}

class AliasUser : AliasRoot {
    @NativeThrows(Exception::class)
    suspend fun aliasSuspend(fail: Boolean): String = result(fail, "aliasSuspend")

    @NativeThrows(Exception::class)
    fun aliasPlain(fail: Boolean): String = result(fail, "aliasPlain")

    // for comparison: the stdlib annotation, in common code
    @Throws(Exception::class)
    suspend fun stdlibSuspend(fail: Boolean): String = result(fail, "stdlibSuspend")

    @Throws(Exception::class)
    fun stdlibPlain(fail: Boolean): String = result(fail, "stdlibPlain")

    suspend fun bareSuspend(fail: Boolean): String = result(fail, "bareSuspend")

    fun barePlain(fail: Boolean): String = result(fail, "barePlain")

    override suspend fun aliasInterfaceSuspend(fail: Boolean): String = result(fail, "aliasInterfaceSuspend")
}
