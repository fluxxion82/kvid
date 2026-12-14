package com.kvid.store

import androidx.sqlite.driver.bundled.BundledSQLiteDriver
import kotlinx.coroutines.CancellationException
import kotlinx.coroutines.CompletableDeferred
import kotlinx.coroutines.Job
import kotlinx.coroutines.async
import kotlinx.coroutines.launch
import kotlin.test.Test
import kotlin.test.assertEquals
import kotlin.test.assertFailsWith
import kotlin.test.assertFalse
import kotlin.test.assertNull
import kotlin.test.assertTrue

/** Records the size of every batch it is given. */
private class BatchRecordingEmbedder : Embedder {
    private val inner = HashingEmbedder()
    override val spec = inner.spec
    val batches = ArrayList<Int>()
    override suspend fun embed(texts: List<String>): List<FloatArray> {
        batches += texts.size
        return texts.map { inner.vectorOf(it) }
    }
}

/** [Kvid.indexVersions]: the vector of the versions an edit just wrote, without looking at the rest of the store. */
class TargetedVectorSaveTest {

    private fun rawCount(path: String, sql: String): Long = BundledSQLiteDriver().open(path).use { raw ->
        raw.prepare(sql).use { st -> st.step(); st.getLong(0) }
    }

    /** A new document and its version id, taken inside the write transaction as the KDoc says. */
    private suspend fun Kvid.putVersion(text: String): Pair<DocumentId, VersionId> =
        transaction { val id = put(text); id to get(id)!!.version.versionId }

    @Test fun embedsExactlyTheGivenVersionsWithTheirStoredText() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        store.put("an older note that stays pending")
        val (_, second) = store.transaction { val id = put("body of the second", PutOptions(title = "Second title")); id to get(id)!!.version.versionId }
        val (thirdId, _) = store.putVersion("third note")
        val third = store.update(thirdId, "third note, edited")
        val embedder = HashingEmbedder()

        assertEquals(VectorSaveReport(embedded = 2, skipped = 0), store.indexVersions(embedder, listOf(second, third)))
        assertEquals(listOf("Second title\n\nbody of the second", "third note, edited"), embedder.inputs, "the canonical stored title and body")
        assertEquals(1, embedder.calls)
        assertEquals(VectorStatus(embedder.spec, embedded = 2, pending = 1), store.vectorStatus())

        // The bulk call afterwards finds only what is left.
        assertEquals(VectorIndexReport(embedded = 1, pending = 0), store.indexVectors(embedder))
        assertEquals("an older note that stays pending", embedder.inputs.last())
        store.close()
    }

    @Test fun skipsWhatNeedsNothingAndCountsDistinctIds() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        val embedder = HashingEmbedder()
        val (_, done) = store.putVersion("already embedded")
        assertEquals(VectorSaveReport(1, 0), store.indexVersions(embedder, listOf(done)))
        val (editedId, old) = store.putVersion("edited later")
        val current = store.update(editedId, "edited later, new text")
        val (deletedId, deleted) = store.putVersion("deleted later")
        store.delete(deletedId)
        val (_, fresh) = store.putVersion("fresh")
        embedder.inputs.clear(); embedder.calls = 0

        // already embedded, superseded, deleted, unknown, a duplicate, and two that need a vector
        val report = store.indexVersions(embedder, listOf(done, old, deleted, 999_999L, fresh, current, fresh))
        assertEquals(VectorSaveReport(embedded = 2, skipped = 4), report, "embedded + skipped is the number of distinct ids")
        assertEquals(listOf("edited later, new text", "fresh"), embedder.inputs, "the embedder sees only what is stored")
        assertEquals(1, embedder.calls)

        embedder.calls = 0
        assertEquals(VectorSaveReport(0, 2), store.indexVersions(embedder, listOf(done, fresh)))
        assertEquals(0, embedder.calls, "nothing to embed, so the embedder is not called")
        store.close()
    }

    @Test fun anUpdateOrDeleteWhileEmbeddingStoresNothingForTheOldVersion() = storeTest { dir ->
        val path = dir.file("a.kvid")
        val store = Kvid.create(path)
        val (updatedId, updatedOld) = store.putVersion("updated while embedding")
        val (deletedId, deletedOld) = store.putVersion("deleted while embedding")
        val (_, kept) = store.putVersion("kept")
        val embedder = HashingEmbedder().apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val saving = async { store.indexVersions(embedder, listOf(updatedOld, deletedOld, kept)) }
        embedder.entered!!.await()
        val updatedNew = store.update(updatedId, "updated while embedding, new text")
        store.delete(deletedId)
        embedder.release!!.complete(Unit)
        assertEquals(VectorSaveReport(embedded = 1, skipped = 2), saving.await())

        embedder.entered = null; embedder.release = null
        assertEquals(VectorSaveReport(1, 0), store.indexVersions(embedder, listOf(updatedNew)), "the successor is its own call")
        assertEquals(VectorStatus(embedder.spec, 2, 0), store.vectorStatus())
        store.close()
        // On the raw table: status and search join through `current` and would hide a stale row.
        assertEquals(0L, rawCount(path, "SELECT count(*) FROM version_vectors WHERE version_id IN ($updatedOld, $deletedOld)"))
        assertEquals(2L, rawCount(path, "SELECT count(*) FROM version_vectors"))
    }

    @Test fun twoCallersOfOneVersionStoreOneVector() = storeTest { dir ->
        val path = dir.file("a.kvid")
        val store = Kvid.create(path)
        val (_, version) = store.putVersion("wanted by two callers")
        val first = HashingEmbedder().apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val second = HashingEmbedder().apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val a = async { store.indexVersions(first, listOf(version)) }
        val b = async { store.indexVersions(second, listOf(version)) }
        first.entered!!.await(); second.entered!!.await()  // both selected the version before either wrote
        first.release!!.complete(Unit)
        assertEquals(VectorSaveReport(1, 0), a.await())
        second.release!!.complete(Unit)
        assertEquals(VectorSaveReport(0, 1), b.await(), "the report counts what this caller inserted")

        // The same against the bulk call.
        val (_, other) = store.putVersion("wanted by the bulk call too")
        val targeted = HashingEmbedder().apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val c = async { store.indexVersions(targeted, listOf(other)) }
        targeted.entered!!.await()
        assertEquals(VectorIndexReport(embedded = 1, pending = 0), store.indexVectors(HashingEmbedder()))
        targeted.release!!.complete(Unit)
        assertEquals(VectorSaveReport(0, 1), c.await())
        store.close()
        assertEquals(2L, rawCount(path, "SELECT count(*) FROM version_vectors"))
    }

    @Test fun theSpecIsCheckedAgainInsideTheWrite() = storeTest { dir ->
        val path = dir.file("a.kvid")
        val store = Kvid.create(path)
        val (_, version) = store.putVersion("embedded by two models")
        assertNull(store.embeddingSpec())
        // No spec is recorded when the targeted call looks, so only the check inside its write can catch this.
        val late = HashingEmbedder(model = "late-model").apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val saving = async { runCatching { store.indexVersions(late, listOf(version)) } }
        late.entered!!.await()
        val winner = HashingEmbedder(model = "winning-model")
        assertEquals(VectorIndexReport(1, 0), store.indexVectors(winner))
        late.release!!.complete(Unit)
        assertTrue(saving.await().exceptionOrNull() is KvidException.EmbeddingMismatch, "${saving.await()}")
        assertEquals(winner.spec, store.embeddingSpec(), "the winning spec is unchanged")
        assertEquals(1, store.findSimilar("embedded by two models", winner).items.size)

        // A different recorded spec raises before the embedder is called.
        val other = HashingEmbedder(model = "another-model")
        assertFailsWith<KvidException.EmbeddingMismatch> { store.indexVersions(other, listOf(version)) }
        assertEquals(0, other.calls)
        store.close()
        assertEquals(1L, rawCount(path, "SELECT count(*) FROM version_vectors"))
    }

    @Test fun aCallThatInsertsNothingLeavesNoTrace() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        store.put("first"); store.put("second")
        val (deletedId, version) = store.putVersion("deleted while embedding")
        val embedder = HashingEmbedder().apply { entered = CompletableDeferred(); release = CompletableDeferred() }
        val saving = async { store.indexVersions(embedder, listOf(version)) }
        embedder.entered!!.await()
        store.delete(deletedId)
        // Taken after the delete, which is a write of its own: only the targeted call's write lies between here and the checks.
        val page = store.list(ListOptions(limit = 1))
        val before = store.stats().commitSeq
        embedder.release!!.complete(Unit)
        assertEquals(VectorSaveReport(0, 1), saving.await())

        assertNull(store.embeddingSpec(), "the spec is recorded only together with a vector")
        assertEquals(before, store.stats().commitSeq, "commit_seq does not move")
        assertEquals(1, store.list(ListOptions(limit = 1, cursor = page.nextCursor)).items.size, "an open cursor stays valid")
        assertEquals(VectorStatus(null, 0, 2), store.vectorStatus())
        store.close()
    }

    @Test fun cancellationBeforeTheWriteStoresNothing() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        val (_, version) = store.putVersion("never embedded")
        val inner = HashingEmbedder()
        lateinit var job: Job
        val cancelling = object : Embedder {
            override val spec = inner.spec
            // Cancels its caller and returns normally, so nothing but the call's own check can stop the write.
            override suspend fun embed(texts: List<String>): List<FloatArray> { job.cancel(); return texts.map { inner.vectorOf(it) } }
        }
        var failure: Throwable? = null
        job = launch { try { store.indexVersions(cancelling, listOf(version)) } catch (t: Throwable) { failure = t; throw t } }
        job.join()
        assertTrue(job.isCancelled)
        assertTrue(failure is CancellationException, "$failure")
        assertEquals(VectorStatus(null, 0, 1), store.vectorStatus())
        store.close()
    }

    @Test fun idsAreEmbeddedInBatchesOfAtMostTheLimit() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        val versions = store.transaction { (1..Kvid.MAX_EMBED_BATCH + 1).map { get(put("note $it"))!!.version.versionId } }
        val embedder = BatchRecordingEmbedder()
        // A duplicate of the first id sits across the batch boundary.
        val report = store.indexVersions(embedder, versions.take(Kvid.MAX_EMBED_BATCH) + versions.first() + versions.last())
        assertEquals(VectorSaveReport(embedded = Kvid.MAX_EMBED_BATCH + 1, skipped = 0), report)
        assertEquals(listOf(Kvid.MAX_EMBED_BATCH, 1), embedder.batches, "every batch is within the limit")
        assertEquals(0L, store.vectorStatus().pending)
        store.close()
    }

    @Test fun vectorsAreValidatedAsInTheBulkCall() = storeTest { dir ->
        val path = dir.file("a.kvid")
        val store = Kvid.create(path)
        val (_, version) = store.putVersion("validated")
        assertFailsWith<KvidException.InvalidVector> { store.indexVersions(BrokenEmbedder { emptyList() }, listOf(version)) }
        assertFailsWith<KvidException.InvalidVector> { store.indexVersions(BrokenEmbedder { listOf(FloatArray(3)) }, listOf(version)) }
        assertFailsWith<KvidException.InvalidVector> { store.indexVersions(BrokenEmbedder { listOf(floatArrayOf(1f, Float.NaN, 0f, 0f)) }, listOf(version)) }
        assertNull(store.embeddingSpec(), "a rejected vector records nothing")

        // The stored vector equals the bulk call's for the same text.
        val embedder = HashingEmbedder()
        store.indexVersions(embedder, listOf(version))
        val targeted = store.findSimilar("validated", embedder).items.single().score
        store.resetVectors()
        store.indexVectors(embedder)
        assertEquals(targeted, store.findSimilar("validated", embedder).items.single().score)
        store.close()
    }

    @Test fun theGuardsFireForAnEmptyListToo() = storeTest { dir ->
        val path = dir.file("a.kvid")
        val store = Kvid.create(path)
        val embedder = HashingEmbedder()
        assertEquals(VectorSaveReport(0, 0), store.indexVersions(embedder, emptyList()))
        assertEquals(0, embedder.calls)
        assertFailsWith<KvidException.Usage> { store.transaction { store.indexVersions(embedder, emptyList()) } }
        store.close()
        assertFailsWith<KvidException.Closed> { store.indexVersions(embedder, emptyList()) }
        Kvid.openReadOnly(path).use { readOnly ->
            assertFailsWith<KvidException.ReadOnly> { readOnly.indexVersions(embedder, emptyList()) }
        }
    }

    @Test fun noStatementWalksOrCountsTheStore() = storeTest { dir ->
        val store = Kvid.create(dir.file("a.kvid"))
        store.transaction { (1..20).forEach { put("background note $it") } }
        val (_, version) = store.putVersion("the note just written")
        val embedder = HashingEmbedder()
        val statements = ArrayList<String>()
        Sql.trace = { statements += it }
        try {
            assertEquals(VectorSaveReport(1, 0), store.indexVersions(embedder, listOf(version)))
        } finally {
            Sql.trace = null
        }
        assertTrue(statements.any { it.contains("c.version_id IN (?)") }, "the lookup is by key: $statements")
        assertFalse(statements.any { it.contains("count(", ignoreCase = true) }, "no count: $statements")
        assertFalse(statements.any { it.contains("LIMIT") }, "no ordered walk for pending versions: $statements")
        // The bulk call, for contrast, does both.
        statements.clear()
        store.put("another")
        Sql.trace = { statements += it }
        try { store.indexVectors(embedder, maxDocuments = 1) } finally { Sql.trace = null }
        assertTrue(statements.any { it.contains("count(") } && statements.any { it.contains("LIMIT") })
        store.close()
    }
}
