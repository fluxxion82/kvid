#import <Foundation/NSArray.h>
#import <Foundation/NSDictionary.h>
#import <Foundation/NSError.h>
#import <Foundation/NSObject.h>
#import <Foundation/NSSet.h>
#import <Foundation/NSString.h>
#import <Foundation/NSValue.h>

@class KvidEmbedBertEmbeddingModel, KvidEmbedBertEmbeddingModelCompanion, KvidEmbedBertEmbeddingModelPooling, KvidEmbedBertTokenizer, KvidEmbedBertTokenizerCompanion, KvidEmbedBertTokenizerEncoding, KvidEmbedBertTokenizerOptions, KvidEmbedChunkMetadata, KvidEmbedDecodedFrame, KvidEmbedDocument, KvidEmbedEmbeddingSpec, KvidEmbedEmbeddingSpecCompanion, KvidEmbedEncoderStats, KvidEmbedEncodingPreset, KvidEmbedEncodingStats, KvidEmbedExportedChunk, KvidEmbedExportedChunkCompanion, KvidEmbedExportedIndex, KvidEmbedExportedIndexCompanion, KvidEmbedFindOptions, KvidEmbedFlatVectorIndex, KvidEmbedFloat32Blob, KvidEmbedFloatArraySerializer, KvidEmbedFrameData, KvidEmbedFusionOptions, KvidEmbedHit, KvidEmbedHnswVectorIndex, KvidEmbedIosFlatVectorIndex, KvidEmbedIosFlatVectorIndexCompanion, KvidEmbedIosHnswVectorIndex, KvidEmbedIosHnswVectorIndexCompanion, KvidEmbedKotlinArray<T>, KvidEmbedKotlinByteArray, KvidEmbedKotlinByteIterator, KvidEmbedKotlinEnum<E>, KvidEmbedKotlinEnumCompanion, KvidEmbedKotlinException, KvidEmbedKotlinFloatArray, KvidEmbedKotlinFloatIterator, KvidEmbedKotlinIllegalStateException, KvidEmbedKotlinIntArray, KvidEmbedKotlinIntIterator, KvidEmbedKotlinIntProgression, KvidEmbedKotlinIntProgressionCompanion, KvidEmbedKotlinIntRange, KvidEmbedKotlinIntRangeCompanion, KvidEmbedKotlinNothing, KvidEmbedKotlinRuntimeException, KvidEmbedKotlinThrowable, KvidEmbedKotlinx_serialization_coreSerialKind, KvidEmbedKotlinx_serialization_coreSerializersModule, KvidEmbedKotlinx_serialization_jsonJsonElement, KvidEmbedKotlinx_serialization_jsonJsonElementCompanion, KvidEmbedKvid, KvidEmbedKvidCompanion, KvidEmbedKvidException, KvidEmbedLimits, KvidEmbedLimitsCompanion, KvidEmbedListOptions, KvidEmbedMatchMode, KvidEmbedMessage, KvidEmbedMessageCompanion, KvidEmbedOnnxEmbedder, KvidEmbedOnnxEmbedderCompanion, KvidEmbedOnnxOptions, KvidEmbedPage<T>, KvidEmbedPixelFormat, KvidEmbedPutOptions, KvidEmbedQRCapabilities, KvidEmbedQRCodeData, KvidEmbedQuerySyntax, KvidEmbedRetention, KvidEmbedSearchResult, KvidEmbedSimilarOptions, KvidEmbedStoreOptions, KvidEmbedStoreStats, KvidEmbedStoreStats_, KvidEmbedStoredChunk, KvidEmbedStoredChunkCompanion, KvidEmbedTagCount, KvidEmbedTextChunk, KvidEmbedTextChunkerCompanion, KvidEmbedTextCompression, KvidEmbedVectorIndexReport, KvidEmbedVectorMetric, KvidEmbedVectorSearchResult, KvidEmbedVectorStatus, KvidEmbedVerifyReport, KvidEmbedVersion, KvidEmbedVideoCodec, KvidEmbedVideoEncodingParams, KvidEmbedVideoInfo;

@protocol KvidEmbedEmbedder, KvidEmbedKotlinAnnotation, KvidEmbedKotlinAutoCloseable, KvidEmbedKotlinClosedRange, KvidEmbedKotlinComparable, KvidEmbedKotlinFunction, KvidEmbedKotlinIterable, KvidEmbedKotlinIterator, KvidEmbedKotlinKAnnotatedElement, KvidEmbedKotlinKClass, KvidEmbedKotlinKClassifier, KvidEmbedKotlinKDeclarationContainer, KvidEmbedKotlinOpenEndRange, KvidEmbedKotlinSuspendFunction1, KvidEmbedKotlinx_serialization_coreCompositeDecoder, KvidEmbedKotlinx_serialization_coreCompositeEncoder, KvidEmbedKotlinx_serialization_coreDecoder, KvidEmbedKotlinx_serialization_coreDeserializationStrategy, KvidEmbedKotlinx_serialization_coreEncoder, KvidEmbedKotlinx_serialization_coreKSerializer, KvidEmbedKotlinx_serialization_coreSerialDescriptor, KvidEmbedKotlinx_serialization_coreSerializationStrategy, KvidEmbedKotlinx_serialization_coreSerializersModuleCollector, KvidEmbedQRCodeDecoder, KvidEmbedQRCodeGenerator, KvidEmbedSemanticEmbedding, KvidEmbedVectorIndex, KvidEmbedVideoDecoder, KvidEmbedVideoEncoder;

NS_ASSUME_NONNULL_BEGIN
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wincompatible-property-type"
#pragma clang diagnostic ignored "-Wnullability"

#pragma push_macro("_Nullable_result")
#if !__has_feature(nullability_nullable_result)
#undef _Nullable_result
#define _Nullable_result _Nullable
#endif

__attribute__((swift_name("KotlinBase")))
@interface KvidEmbedBase : NSObject
- (instancetype)init __attribute__((unavailable));
+ (instancetype)new __attribute__((unavailable));
+ (void)initialize __attribute__((objc_requires_super));
@end

@interface KvidEmbedBase (KvidEmbedBaseCopying) <NSCopying>
@end

__attribute__((swift_name("KotlinMutableSet")))
@interface KvidEmbedMutableSet<ObjectType> : NSMutableSet<ObjectType>
@end

__attribute__((swift_name("KotlinMutableDictionary")))
@interface KvidEmbedMutableDictionary<KeyType, ObjectType> : NSMutableDictionary<KeyType, ObjectType>
@end

@interface NSError (NSErrorKvidEmbedKotlinException)
@property (readonly) id _Nullable kotlinException;
@end

__attribute__((swift_name("KotlinNumber")))
@interface KvidEmbedNumber : NSNumber
- (instancetype)initWithChar:(char)value __attribute__((unavailable));
- (instancetype)initWithUnsignedChar:(unsigned char)value __attribute__((unavailable));
- (instancetype)initWithShort:(short)value __attribute__((unavailable));
- (instancetype)initWithUnsignedShort:(unsigned short)value __attribute__((unavailable));
- (instancetype)initWithInt:(int)value __attribute__((unavailable));
- (instancetype)initWithUnsignedInt:(unsigned int)value __attribute__((unavailable));
- (instancetype)initWithLong:(long)value __attribute__((unavailable));
- (instancetype)initWithUnsignedLong:(unsigned long)value __attribute__((unavailable));
- (instancetype)initWithLongLong:(long long)value __attribute__((unavailable));
- (instancetype)initWithUnsignedLongLong:(unsigned long long)value __attribute__((unavailable));
- (instancetype)initWithFloat:(float)value __attribute__((unavailable));
- (instancetype)initWithDouble:(double)value __attribute__((unavailable));
- (instancetype)initWithBool:(BOOL)value __attribute__((unavailable));
- (instancetype)initWithInteger:(NSInteger)value __attribute__((unavailable));
- (instancetype)initWithUnsignedInteger:(NSUInteger)value __attribute__((unavailable));
+ (instancetype)numberWithChar:(char)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedChar:(unsigned char)value __attribute__((unavailable));
+ (instancetype)numberWithShort:(short)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedShort:(unsigned short)value __attribute__((unavailable));
+ (instancetype)numberWithInt:(int)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedInt:(unsigned int)value __attribute__((unavailable));
+ (instancetype)numberWithLong:(long)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedLong:(unsigned long)value __attribute__((unavailable));
+ (instancetype)numberWithLongLong:(long long)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedLongLong:(unsigned long long)value __attribute__((unavailable));
+ (instancetype)numberWithFloat:(float)value __attribute__((unavailable));
+ (instancetype)numberWithDouble:(double)value __attribute__((unavailable));
+ (instancetype)numberWithBool:(BOOL)value __attribute__((unavailable));
+ (instancetype)numberWithInteger:(NSInteger)value __attribute__((unavailable));
+ (instancetype)numberWithUnsignedInteger:(NSUInteger)value __attribute__((unavailable));
@end

__attribute__((swift_name("KotlinByte")))
@interface KvidEmbedByte : KvidEmbedNumber
- (instancetype)initWithChar:(char)value;
+ (instancetype)numberWithChar:(char)value;
@end

__attribute__((swift_name("KotlinUByte")))
@interface KvidEmbedUByte : KvidEmbedNumber
- (instancetype)initWithUnsignedChar:(unsigned char)value;
+ (instancetype)numberWithUnsignedChar:(unsigned char)value;
@end

__attribute__((swift_name("KotlinShort")))
@interface KvidEmbedShort : KvidEmbedNumber
- (instancetype)initWithShort:(short)value;
+ (instancetype)numberWithShort:(short)value;
@end

__attribute__((swift_name("KotlinUShort")))
@interface KvidEmbedUShort : KvidEmbedNumber
- (instancetype)initWithUnsignedShort:(unsigned short)value;
+ (instancetype)numberWithUnsignedShort:(unsigned short)value;
@end

__attribute__((swift_name("KotlinInt")))
@interface KvidEmbedInt : KvidEmbedNumber
- (instancetype)initWithInt:(int)value;
+ (instancetype)numberWithInt:(int)value;
@end

__attribute__((swift_name("KotlinUInt")))
@interface KvidEmbedUInt : KvidEmbedNumber
- (instancetype)initWithUnsignedInt:(unsigned int)value;
+ (instancetype)numberWithUnsignedInt:(unsigned int)value;
@end

__attribute__((swift_name("KotlinLong")))
@interface KvidEmbedLong : KvidEmbedNumber
- (instancetype)initWithLongLong:(long long)value;
+ (instancetype)numberWithLongLong:(long long)value;
@end

__attribute__((swift_name("KotlinULong")))
@interface KvidEmbedULong : KvidEmbedNumber
- (instancetype)initWithUnsignedLongLong:(unsigned long long)value;
+ (instancetype)numberWithUnsignedLongLong:(unsigned long long)value;
@end

__attribute__((swift_name("KotlinFloat")))
@interface KvidEmbedFloat : KvidEmbedNumber
- (instancetype)initWithFloat:(float)value;
+ (instancetype)numberWithFloat:(float)value;
@end

__attribute__((swift_name("KotlinDouble")))
@interface KvidEmbedDouble : KvidEmbedNumber
- (instancetype)initWithDouble:(double)value;
+ (instancetype)numberWithDouble:(double)value;
@end

__attribute__((swift_name("KotlinBoolean")))
@interface KvidEmbedBoolean : KvidEmbedNumber
- (instancetype)initWithBool:(BOOL)value;
+ (instancetype)numberWithBool:(BOOL)value;
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ChunkMetadata")))
@interface KvidEmbedChunkMetadata : KvidEmbedBase
- (instancetype)initWithMessageId:(int32_t)messageId timestamp:(int64_t)timestamp source:(NSString *)source sequenceNumber:(int32_t)sequenceNumber tags:(NSArray<NSString *> *)tags __attribute__((swift_name("init(messageId:timestamp:source:sequenceNumber:tags:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedChunkMetadata *)doCopyMessageId:(int32_t)messageId timestamp:(int64_t)timestamp source:(NSString *)source sequenceNumber:(int32_t)sequenceNumber tags:(NSArray<NSString *> *)tags __attribute__((swift_name("doCopy(messageId:timestamp:source:sequenceNumber:tags:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t messageId __attribute__((swift_name("messageId")));
@property (readonly) int32_t sequenceNumber __attribute__((swift_name("sequenceNumber")));
@property (readonly) NSString *source __attribute__((swift_name("source")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) int64_t timestamp __attribute__((swift_name("timestamp")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("DecodedFrame")))
@interface KvidEmbedDecodedFrame : KvidEmbedBase
- (instancetype)initWithFrameNumber:(int32_t)frameNumber data:(KvidEmbedKotlinByteArray *)data width:(int32_t)width height:(int32_t)height format:(KvidEmbedPixelFormat *)format __attribute__((swift_name("init(frameNumber:data:width:height:format:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedDecodedFrame *)doCopyFrameNumber:(int32_t)frameNumber data:(KvidEmbedKotlinByteArray *)data width:(int32_t)width height:(int32_t)height format:(KvidEmbedPixelFormat *)format __attribute__((swift_name("doCopy(frameNumber:data:width:height:format:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedKotlinByteArray *data __attribute__((swift_name("data")));
@property (readonly) KvidEmbedPixelFormat *format __attribute__((swift_name("format")));
@property (readonly) int32_t frameNumber __attribute__((swift_name("frameNumber")));
@property (readonly) int32_t height __attribute__((swift_name("height")));
@property (readonly) int32_t width __attribute__((swift_name("width")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("EncoderStats")))
@interface KvidEmbedEncoderStats : KvidEmbedBase
- (instancetype)initWithTotalChunks:(int32_t)totalChunks totalCharacters:(int32_t)totalCharacters averageChunkSize:(int32_t)averageChunkSize isEncoding:(BOOL)isEncoding __attribute__((swift_name("init(totalChunks:totalCharacters:averageChunkSize:isEncoding:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedEncoderStats *)doCopyTotalChunks:(int32_t)totalChunks totalCharacters:(int32_t)totalCharacters averageChunkSize:(int32_t)averageChunkSize isEncoding:(BOOL)isEncoding __attribute__((swift_name("doCopy(totalChunks:totalCharacters:averageChunkSize:isEncoding:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t averageChunkSize __attribute__((swift_name("averageChunkSize")));
@property (readonly) BOOL isEncoding __attribute__((swift_name("isEncoding")));
@property (readonly) int32_t totalCharacters __attribute__((swift_name("totalCharacters")));
@property (readonly) int32_t totalChunks __attribute__((swift_name("totalChunks")));
@end

__attribute__((swift_name("KotlinComparable")))
@protocol KvidEmbedKotlinComparable
@required
- (int32_t)compareToOther:(id _Nullable)other __attribute__((swift_name("compareTo(other:)")));
@end

__attribute__((swift_name("KotlinEnum")))
@interface KvidEmbedKotlinEnum<E> : KvidEmbedBase <KvidEmbedKotlinComparable>
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedKotlinEnumCompanion *companion __attribute__((swift_name("companion")));
- (int32_t)compareToOther:(E)other __attribute__((swift_name("compareTo(other:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *name __attribute__((swift_name("name")));
@property (readonly) int32_t ordinal __attribute__((swift_name("ordinal")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("EncodingPreset")))
@interface KvidEmbedEncodingPreset : KvidEmbedKotlinEnum<KvidEmbedEncodingPreset *>
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedEncodingPreset *ultrafast __attribute__((swift_name("ultrafast")));
@property (class, readonly) KvidEmbedEncodingPreset *fast __attribute__((swift_name("fast")));
@property (class, readonly) KvidEmbedEncodingPreset *medium __attribute__((swift_name("medium")));
@property (class, readonly) KvidEmbedEncodingPreset *slow __attribute__((swift_name("slow")));
@property (class, readonly) KvidEmbedEncodingPreset *veryslow __attribute__((swift_name("veryslow")));
+ (KvidEmbedKotlinArray<KvidEmbedEncodingPreset *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedEncodingPreset *> *entries __attribute__((swift_name("entries")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("EncodingStats")))
@interface KvidEmbedEncodingStats : KvidEmbedBase
- (instancetype)initWithTotalFrames:(int32_t)totalFrames fileSize:(int64_t)fileSize durationSeconds:(double)durationSeconds averageBitrate:(int64_t)averageBitrate codec:(KvidEmbedVideoCodec *)codec encodingTimeMs:(int64_t)encodingTimeMs __attribute__((swift_name("init(totalFrames:fileSize:durationSeconds:averageBitrate:codec:encodingTimeMs:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedEncodingStats *)doCopyTotalFrames:(int32_t)totalFrames fileSize:(int64_t)fileSize durationSeconds:(double)durationSeconds averageBitrate:(int64_t)averageBitrate codec:(KvidEmbedVideoCodec *)codec encodingTimeMs:(int64_t)encodingTimeMs __attribute__((swift_name("doCopy(totalFrames:fileSize:durationSeconds:averageBitrate:codec:encodingTimeMs:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int64_t averageBitrate __attribute__((swift_name("averageBitrate")));
@property (readonly) KvidEmbedVideoCodec *codec __attribute__((swift_name("codec")));
@property (readonly) double durationSeconds __attribute__((swift_name("durationSeconds")));
@property (readonly) int64_t encodingTimeMs __attribute__((swift_name("encodingTimeMs")));
@property (readonly) int64_t fileSize __attribute__((swift_name("fileSize")));
@property (readonly) int32_t totalFrames __attribute__((swift_name("totalFrames")));
@end


/**
 * @note annotations
 *   kotlinx.serialization.Serializable
*/
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ExportedChunk")))
@interface KvidEmbedExportedChunk : KvidEmbedBase
- (instancetype)initWithId:(int32_t)id content:(NSString *)content messageId:(int32_t)messageId __attribute__((swift_name("init(id:content:messageId:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedExportedChunkCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedExportedChunk *)doCopyId:(int32_t)id content:(NSString *)content messageId:(int32_t)messageId __attribute__((swift_name("doCopy(id:content:messageId:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *content __attribute__((swift_name("content")));
@property (readonly) int32_t id __attribute__((swift_name("id")));
@property (readonly) int32_t messageId __attribute__((swift_name("messageId")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ExportedChunk.Companion")))
@interface KvidEmbedExportedChunkCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedExportedChunkCompanion *shared __attribute__((swift_name("shared")));
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@end


/**
 * @note annotations
 *   kotlinx.serialization.Serializable
*/
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ExportedIndex")))
@interface KvidEmbedExportedIndex : KvidEmbedBase
- (instancetype)initWithChunks:(NSArray<KvidEmbedExportedChunk *> *)chunks __attribute__((swift_name("init(chunks:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedExportedIndexCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedExportedIndex *)doCopyChunks:(NSArray<KvidEmbedExportedChunk *> *)chunks __attribute__((swift_name("doCopy(chunks:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSArray<KvidEmbedExportedChunk *> *chunks __attribute__((swift_name("chunks")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ExportedIndex.Companion")))
@interface KvidEmbedExportedIndexCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedExportedIndexCompanion *shared __attribute__((swift_name("shared")));
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@end


/**
 * Vector similarity search index
 */
__attribute__((swift_name("VectorIndex")))
@protocol KvidEmbedVectorIndex
@required

/**
 * Add vector to index
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addId:(int32_t)id vector:(KvidEmbedKotlinFloatArray *)vector completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("add(id:vector:completionHandler:)")));

/**
 * Add batch of vectors
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addBatchVectors:(NSDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *)vectors completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addBatch(vectors:completionHandler:)")));

/**
 * Clear all vectors
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)clearWithCompletionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("clear(completionHandler:)")));

/**
 * Get vector by ID
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVectorId:(int32_t)id completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVector(id:completionHandler:)")));

/**
 * Load index from storage
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)loadPath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("load(path:completionHandler:)")));

/**
 * Persist index to storage
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)savePath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("save(path:completionHandler:)")));

/**
 * Search for similar vectors
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)searchQueryVector:(KvidEmbedKotlinFloatArray *)queryVector topK:(int32_t)topK completionHandler:(void (^)(NSArray<KvidEmbedVectorSearchResult *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("search(queryVector:topK:completionHandler:)")));

/**
 * Number of vectors in index
 */
- (int32_t)size __attribute__((swift_name("size()")));
@end


/**
 * Flat vector index using exhaustive linear search
 * Best for small to medium datasets (<100K vectors)
 * Provides exact nearest neighbor search
 */
__attribute__((swift_name("FlatVectorIndex")))
@interface KvidEmbedFlatVectorIndex : KvidEmbedBase <KvidEmbedVectorIndex>
- (instancetype)initWithEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding __attribute__((swift_name("init(embedding:)"))) __attribute__((objc_designated_initializer));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addId:(int32_t)id vector:(KvidEmbedKotlinFloatArray *)vector completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("add(id:vector:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addBatchVectors:(NSDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *)vectors completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addBatch(vectors:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)clearWithCompletionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("clear(completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVectorId:(int32_t)id completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVector(id:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)loadPath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("load(path:completionHandler:)")));

/**
 * Platform-specific: Load data from disk (implemented by platform-specific code)
 *
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (NSString * _Nullable)loadFromDiskPath:(NSString *)path __attribute__((swift_name("loadFromDisk(path:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)savePath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("save(path:completionHandler:)")));

/**
 * Platform-specific: Save data to disk (implemented by platform-specific code)
 *
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (void)saveToDiskPath:(NSString *)path content:(NSString *)content __attribute__((swift_name("saveToDisk(path:content:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)searchQueryVector:(KvidEmbedKotlinFloatArray *)queryVector topK:(int32_t)topK completionHandler:(void (^)(NSArray<KvidEmbedVectorSearchResult *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("search(queryVector:topK:completionHandler:)")));
- (int32_t)size __attribute__((swift_name("size()")));

/**
 * @note This property has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
@property (readonly) int32_t dimension __attribute__((swift_name("dimension")));

/**
 * @note This property has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
@property (readonly) id<KvidEmbedSemanticEmbedding> embedding __attribute__((swift_name("embedding")));

/**
 * @note This property has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
@property (readonly) KvidEmbedMutableDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *vectors __attribute__((swift_name("vectors")));
@end


/**
 * Serialization strategy defines the serial form of a type [T], including its structural description,
 * declared by the [descriptor] and the actual serialization process, defined by the implementation
 * of the [serialize] method.
 *
 * [serialize] method takes an instance of [T] and transforms it into its serial form (a sequence of primitives),
 * calling the corresponding [Encoder] methods.
 *
 * A serial form of the type is a transformation of the concrete instance into a sequence of primitive values
 * and vice versa. The serial form is not required to completely mimic the structure of the class, for example,
 * a specific implementation may represent multiple integer values as a single string, omit or add some
 * values that are present in the type, but not in the instance.
 *
 * For a more detailed explanation of the serialization process, please refer to [KSerializer] documentation.
 */
__attribute__((swift_name("Kotlinx_serialization_coreSerializationStrategy")))
@protocol KvidEmbedKotlinx_serialization_coreSerializationStrategy
@required

/**
 * Serializes the [value] of type [T] using the format that is represented by the given [encoder].
 * [serialize] method is format-agnostic and operates with a high-level structured [Encoder] API.
 * Throws [SerializationException] if value cannot be serialized.
 *
 * Example of serialize method:
 * ```
 * class MyData(int: Int, stringList: List<String>, alwaysZero: Long)
 *
 * fun serialize(encoder: Encoder, value: MyData): Unit = encoder.encodeStructure(descriptor) {
 *     // encodeStructure encodes beginning and end of the structure
 *     // encode 'int' property as Int
 *     encodeIntElement(descriptor, index = 0, value.int)
 *     // encode 'stringList' property as List<String>
 *     encodeSerializableElement(descriptor, index = 1, serializer<List<String>>, value.stringList)
 *     // don't encode 'alwaysZero' property because we decided to do so
 * } // end of the structure
 * ```
 *
 * @throws SerializationException in case of any serialization-specific error
 * @throws IllegalArgumentException if the supplied input does not comply encoder's specification
 * @see KSerializer for additional information about general contracts and exception specifics
 */
- (void)serializeEncoder:(id<KvidEmbedKotlinx_serialization_coreEncoder>)encoder value:(id _Nullable)value __attribute__((swift_name("serialize(encoder:value:)")));

/**
 * Describes the structure of the serializable representation of [T], produced
 * by this serializer.
 */
@property (readonly) id<KvidEmbedKotlinx_serialization_coreSerialDescriptor> descriptor __attribute__((swift_name("descriptor")));
@end


/**
 * Deserialization strategy defines the serial form of a type [T], including its structural description,
 * declared by the [descriptor] and the actual deserialization process, defined by the implementation
 * of the [deserialize] method.
 *
 * [deserialize] method takes an instance of [Decoder], and, knowing the serial form of the [T],
 * invokes primitive retrieval methods on the decoder and then transforms the received primitives
 * to an instance of [T].
 *
 * A serial form of the type is a transformation of the concrete instance into a sequence of primitive values
 * and vice versa. The serial form is not required to completely mimic the structure of the class, for example,
 * a specific implementation may represent multiple integer values as a single string, omit or add some
 * values that are present in the type, but not in the instance.
 *
 * For a more detailed explanation of the serialization process, please refer to [KSerializer] documentation.
 */
__attribute__((swift_name("Kotlinx_serialization_coreDeserializationStrategy")))
@protocol KvidEmbedKotlinx_serialization_coreDeserializationStrategy
@required

/**
 * Deserializes the value of type [T] using the format that is represented by the given [decoder].
 * [deserialize] method is format-agnostic and operates with a high-level structured [Decoder] API.
 * As long as most of the formats imply an arbitrary order of properties, deserializer should be able
 * to decode these properties in an arbitrary order and in a format-agnostic way.
 * For that purposes, [CompositeDecoder.decodeElementIndex]-based loop is used: decoder firstly
 * signals property at which index it is ready to decode and then expects caller to decode
 * property with the given index.
 *
 * Throws [SerializationException] if value cannot be deserialized.
 *
 * Example of deserialize method:
 * ```
 * class MyData(int: Int, stringList: List<String>, alwaysZero: Long)
 *
 * fun deserialize(decoder: Decoder): MyData = decoder.decodeStructure(descriptor) {
 *     // decodeStructure decodes beginning and end of the structure
 *     var int: Int? = null
 *     var list: List<String>? = null
 *     loop@ while (true) {
 *         when (val index = decodeElementIndex(descriptor)) {
 *             DECODE_DONE -> break@loop
 *             0 -> {
 *                 // Decode 'int' property as Int
 *                 int = decodeIntElement(descriptor, index = 0)
 *             }
 *             1 -> {
 *                 // Decode 'stringList' property as List<String>
 *                 list = decodeSerializableElement(descriptor, index = 1, serializer<List<String>>())
 *             }
 *             else -> throw SerializationException("Unexpected index $index")
 *         }
 *      }
 *     if (int == null || list == null) throwMissingFieldException()
 *     // Always use 0 as a value for alwaysZero property because we decided to do so.
 *     return MyData(int, list, alwaysZero = 0L)
 * }
 * ```
 *
 * @throws MissingFieldException if non-optional fields were not found during deserialization
 * @throws SerializationException in case of any deserialization-specific error
 * @throws IllegalArgumentException if the decoded input is not a valid instance of [T]
 * @see KSerializer for additional information about general contracts and exception specifics
 */
- (id _Nullable)deserializeDecoder:(id<KvidEmbedKotlinx_serialization_coreDecoder>)decoder __attribute__((swift_name("deserialize(decoder:)")));

/**
 * Describes the structure of the serializable representation of [T], that current
 * deserializer is able to deserialize.
 */
@property (readonly) id<KvidEmbedKotlinx_serialization_coreSerialDescriptor> descriptor __attribute__((swift_name("descriptor")));
@end


/**
 * KSerializer is responsible for the representation of a serial form of a type [T]
 * in terms of [encoders][Encoder] and [decoders][Decoder] and for constructing and deconstructing [T]
 * from/to a sequence of encoding primitives. For classes marked with [@Serializable][Serializable], can be
 * obtained from generated companion extension `.serializer()` or from [serializer<T>()][serializer] function.
 *
 * Serialization is decoupled from the encoding process to make it completely format-agnostic.
 * Serialization represents a type as its serial form and is abstracted from the actual
 * format (whether its JSON, ProtoBuf or a hashing) and unaware of the underlying storage
 * (whether it is a string builder, byte array or a network socket), while
 * encoding/decoding is abstracted from a particular type and its serial form and is responsible
 * for transforming primitives ("here in an int property 'foo'" call from a serializer) into a particular
 * format-specific representation ("for a given int, append a property name in quotation marks,
 * then append a colon, then append an actual value" for JSON) and how to retrieve a primitive
 * ("give me an int that is 'foo' property") from the underlying representation ("expect the next string to be 'foo',
 * parse it, then parse colon, then parse a string until the next comma as an int and return it).
 *
 * Serial form consists of a structural description, declared by the [descriptor] and
 * actual serialization and deserialization processes, defined by the corresponding
 * [serialize] and [deserialize] methods implementation.
 *
 * Structural description specifies how the [T] is represented in the serial form:
 * its [kind][SerialKind] (e.g. whether it is represented as a primitive, a list or a class),
 * its [elements][SerialDescriptor.elementNames] and their [positional names][SerialDescriptor.getElementName].
 *
 * Serialization process is defined as a sequence of calls to an [Encoder], and transforms a type [T]
 * into a stream of format-agnostic primitives that represent [T], such as "here is an int, here is a double
 * and here is another nested object". It can be demonstrated by the example:
 * ```
 * class MyData(int: Int, stringList: List<String>, alwaysZero: Long)
 *
 * // .. serialize method of a corresponding serializer
 * fun serialize(encoder: Encoder, value: MyData): Unit = encoder.encodeStructure(descriptor) {
 *     // encodeStructure encodes beginning and end of the structure
 *     // encode 'int' property as Int
 *     encodeIntElement(descriptor, index = 0, value.int)
 *     // encode 'stringList' property as List<String>
 *     encodeSerializableElement(descriptor, index = 1, serializer<List<String>>, value.stringList)
 *     // don't encode 'alwaysZero' property because we decided to do so
 * } // end of the structure
 * ```
 *
 * Deserialization process is symmetric and uses [Decoder].
 *
 * ### Exception types for `KSerializer` implementation
 *
 * Implementations of [serialize] and [deserialize] methods are allowed to throw
 * any subtype of [IllegalArgumentException] in order to indicate serialization
 * and deserialization errors.
 *
 * For serializer implementations, it is recommended to throw subclasses of [SerializationException] for
 * any serialization-specific errors related to invalid or unsupported format of the data
 * and [IllegalStateException] for errors during validation of the data.
 */
__attribute__((swift_name("Kotlinx_serialization_coreKSerializer")))
@protocol KvidEmbedKotlinx_serialization_coreKSerializer <KvidEmbedKotlinx_serialization_coreSerializationStrategy, KvidEmbedKotlinx_serialization_coreDeserializationStrategy>
@required
@end


/**
 * Serialize FloatArray as a list of floats for multiplatform compatibility.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("FloatArraySerializer")))
@interface KvidEmbedFloatArraySerializer : KvidEmbedBase <KvidEmbedKotlinx_serialization_coreKSerializer>
+ (instancetype)alloc __attribute__((unavailable));

/**
 * Serialize FloatArray as a list of floats for multiplatform compatibility.
 */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)floatArraySerializer __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedFloatArraySerializer *shared __attribute__((swift_name("shared")));
- (KvidEmbedKotlinFloatArray *)deserializeDecoder:(id<KvidEmbedKotlinx_serialization_coreDecoder>)decoder __attribute__((swift_name("deserialize(decoder:)")));
- (void)serializeEncoder:(id<KvidEmbedKotlinx_serialization_coreEncoder>)encoder value:(KvidEmbedKotlinFloatArray *)value __attribute__((swift_name("serialize(encoder:value:)")));
@property (readonly) id<KvidEmbedKotlinx_serialization_coreSerialDescriptor> descriptor __attribute__((swift_name("descriptor")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("FrameData")))
@interface KvidEmbedFrameData : KvidEmbedBase
- (instancetype)initWithData:(KvidEmbedKotlinByteArray *)data format:(KvidEmbedPixelFormat *)format width:(int32_t)width height:(int32_t)height timestamp:(int64_t)timestamp __attribute__((swift_name("init(data:format:width:height:timestamp:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedFrameData *)doCopyData:(KvidEmbedKotlinByteArray *)data format:(KvidEmbedPixelFormat *)format width:(int32_t)width height:(int32_t)height timestamp:(int64_t)timestamp __attribute__((swift_name("doCopy(data:format:width:height:timestamp:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedKotlinByteArray *data __attribute__((swift_name("data")));
@property (readonly) KvidEmbedPixelFormat *format __attribute__((swift_name("format")));
@property (readonly) int32_t height __attribute__((swift_name("height")));
@property (readonly) int64_t timestamp __attribute__((swift_name("timestamp")));
@property (readonly) int32_t width __attribute__((swift_name("width")));
@end


/**
 * HNSW (Hierarchical Navigable Small World) vector index
 * Best for large datasets (>100K vectors) with fast approximate nearest neighbor search
 * Implements proper multi-layer HNSW algorithm with:
 * - Logarithmic insertion: O(log n)
 * - Sub-linear search: O(log n)
 * - 99%+ accuracy for typical use cases
 *
 * Parameters:
 * - maxM: Maximum connections per node (default 16)
 * - maxM0: Maximum connections at layer 0 (default 32, equals 2*maxM)
 * - efConstruction: Size of dynamic candidate list during construction (default 200)
 * - ml: Probability multiplier for layer assignment (default 1.0/ln(2.0))
 * - seed: Random seed for reproducibility
 */
__attribute__((swift_name("HnswVectorIndex")))
@interface KvidEmbedHnswVectorIndex : KvidEmbedBase <KvidEmbedVectorIndex>
- (instancetype)initWithEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding maxM:(int32_t)maxM efConstruction:(int32_t)efConstruction ml:(float)ml seed:(int64_t)seed __attribute__((swift_name("init(embedding:maxM:efConstruction:ml:seed:)"))) __attribute__((objc_designated_initializer));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addId:(int32_t)id vector:(KvidEmbedKotlinFloatArray *)vector completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("add(id:vector:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addBatchVectors:(NSDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *)vectors completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addBatch(vectors:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)clearWithCompletionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("clear(completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVectorId:(int32_t)id completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVector(id:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)loadPath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("load(path:completionHandler:)")));

/**
 * Platform-specific: Load data from disk (implemented by platform-specific code)
 *
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (NSString * _Nullable)loadFromDiskPath:(NSString *)path __attribute__((swift_name("loadFromDisk(path:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)savePath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("save(path:completionHandler:)")));

/**
 * Platform-specific: Save data to disk (implemented by platform-specific code)
 *
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (void)saveToDiskPath:(NSString *)path content:(NSString *)content __attribute__((swift_name("saveToDisk(path:content:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)searchQueryVector:(KvidEmbedKotlinFloatArray *)queryVector topK:(int32_t)topK completionHandler:(void (^)(NSArray<KvidEmbedVectorSearchResult *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("search(queryVector:topK:completionHandler:)")));
- (int32_t)size __attribute__((swift_name("size()")));

/**
 * Protected accessor for vectors (needed by subclasses)
 *
 * @note This property has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
@property (readonly) NSDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *vectorsAccess __attribute__((swift_name("vectorsAccess")));
@end


/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("InMemoryVectorIndex")))
@interface KvidEmbedInMemoryVectorIndex : KvidEmbedBase <KvidEmbedVectorIndex>
- (instancetype)initWithEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding __attribute__((swift_name("init(embedding:)"))) __attribute__((objc_designated_initializer));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addId:(int32_t)id vector:(KvidEmbedKotlinFloatArray *)vector completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("add(id:vector:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addBatchVectors:(NSDictionary<KvidEmbedInt *, KvidEmbedKotlinFloatArray *> *)vectors completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addBatch(vectors:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)clearWithCompletionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("clear(completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVectorId:(int32_t)id completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVector(id:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)loadPath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("load(path:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)savePath:(NSString *)path completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("save(path:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)searchQueryVector:(KvidEmbedKotlinFloatArray *)queryVector topK:(int32_t)topK completionHandler:(void (^)(NSArray<KvidEmbedVectorSearchResult *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("search(queryVector:topK:completionHandler:)")));

/**
 * In-memory vector index using simple linear search (alias for FlatVectorIndex)
 */
- (int32_t)size __attribute__((swift_name("size()")));
@end


/**
 * iOS-specific Flat Vector Index implementation with file persistence
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosFlatVectorIndex")))
@interface KvidEmbedIosFlatVectorIndex : KvidEmbedFlatVectorIndex
- (instancetype)initWithEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding __attribute__((swift_name("init(embedding:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedIosFlatVectorIndexCompanion *companion __attribute__((swift_name("companion")));

/**
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (NSString * _Nullable)loadFromDiskPath:(NSString *)path __attribute__((swift_name("loadFromDisk(path:)")));

/**
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (void)saveToDiskPath:(NSString *)path content:(NSString *)content __attribute__((swift_name("saveToDisk(path:content:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosFlatVectorIndex.Companion")))
@interface KvidEmbedIosFlatVectorIndexCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedIosFlatVectorIndexCompanion *shared __attribute__((swift_name("shared")));

/**
 * Create a flat vector index that persists to app's cache directory
 */
- (KvidEmbedIosFlatVectorIndex *)createInCacheDirEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName __attribute__((swift_name("createInCacheDir(embedding:fileName:)")));

/**
 * Create a flat vector index that persists to app's documents directory
 */
- (KvidEmbedIosFlatVectorIndex *)createInDocumentsDirEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName __attribute__((swift_name("createInDocumentsDir(embedding:fileName:)")));
@end


/**
 * iOS-specific HNSW implementation with file persistence
 *
 * Uses Foundation's FileManager to store index files in the app's documents
 * or cache directories
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosHnswVectorIndex")))
@interface KvidEmbedIosHnswVectorIndex : KvidEmbedHnswVectorIndex
- (instancetype)initWithEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding maxM:(int32_t)maxM efConstruction:(int32_t)efConstruction ml:(float)ml seed:(int64_t)seed __attribute__((swift_name("init(embedding:maxM:efConstruction:ml:seed:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedIosHnswVectorIndexCompanion *companion __attribute__((swift_name("companion")));

/**
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (NSString * _Nullable)loadFromDiskPath:(NSString *)path __attribute__((swift_name("loadFromDisk(path:)")));

/**
 * @note This method has protected visibility in Kotlin source and is intended only for use by subclasses.
*/
- (void)saveToDiskPath:(NSString *)path content:(NSString *)content __attribute__((swift_name("saveToDisk(path:content:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosHnswVectorIndex.Companion")))
@interface KvidEmbedIosHnswVectorIndexCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedIosHnswVectorIndexCompanion *shared __attribute__((swift_name("shared")));

/**
 * Create a vector index that persists to app's cache directory
 * Files are cleaned up when app cache is cleared
 */
- (KvidEmbedIosHnswVectorIndex *)createInCacheDirEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName maxM:(int32_t)maxM efConstruction:(int32_t)efConstruction __attribute__((swift_name("createInCacheDir(embedding:fileName:maxM:efConstruction:)")));

/**
 * Create a vector index that persists to app's documents directory
 * Files persist across app sessions
 */
- (KvidEmbedIosHnswVectorIndex *)createInDocumentsDirEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName maxM:(int32_t)maxM efConstruction:(int32_t)efConstruction __attribute__((swift_name("createInDocumentsDir(embedding:fileName:maxM:efConstruction:)")));

/**
 * Get path to app's cache directory
 */
- (NSString *)getCacheDirectoryPath __attribute__((swift_name("getCacheDirectoryPath()")));

/**
 * Get path to app's documents directory
 */
- (NSString *)getDocumentsDirectoryPath __attribute__((swift_name("getDocumentsDirectoryPath()")));
@end


/**
 * Interface for QR code decoding
 */
__attribute__((swift_name("QRCodeDecoder")))
@protocol KvidEmbedQRCodeDecoder
@required

/**
 * Batch decode multiple frames
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)decodeBatchFrames:(NSArray<KvidEmbedDecodedFrame *> *)frames completionHandler:(void (^)(NSArray<id> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("decodeBatch(frames:completionHandler:)")));

/**
 * Decode QR code from frame data
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)decodeQRCodeFrameData:(KvidEmbedDecodedFrame *)frameData completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("decodeQRCode(frameData:completionHandler:)")));
@end


/**
 * iOS implementation of QR code decoding using the Vision framework
 *
 * This implementation uses Apple's Vision framework (available on iOS 11+)
 * for efficient QR code detection and decoding.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosQRCodeDecoder")))
@interface KvidEmbedIosQRCodeDecoder : KvidEmbedBase <KvidEmbedQRCodeDecoder>

/**
 * iOS implementation of QR code decoding using the Vision framework
 *
 * This implementation uses Apple's Vision framework (available on iOS 11+)
 * for efficient QR code detection and decoding.
 */
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));

/**
 * iOS implementation of QR code decoding using the Vision framework
 *
 * This implementation uses Apple's Vision framework (available on iOS 11+)
 * for efficient QR code detection and decoding.
 */
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)decodeBatchFrames:(NSArray<KvidEmbedDecodedFrame *> *)frames completionHandler:(void (^)(NSArray<id> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("decodeBatch(frames:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)decodeQRCodeFrameData:(KvidEmbedDecodedFrame *)frameData completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("decodeQRCode(frameData:completionHandler:)")));
@end


/**
 * Platform-independent interface for QR code generation
 */
__attribute__((swift_name("QRCodeGenerator")))
@protocol KvidEmbedQRCodeGenerator
@required

/**
 * Generate a QR code from the given text data
 * @param data Text data to encode
 * @param version QR code version (1-40, higher = more data capacity)
 * @param errorCorrection Error correction level (L, M, Q, H)
 * @return Raw pixel data as ByteArray (grayscale or RGB)
 */
- (KvidEmbedQRCodeData *)generateQRCodeData:(NSString *)data version:(int32_t)version errorCorrection:(NSString *)errorCorrection __attribute__((swift_name("generateQRCode(data:version:errorCorrection:)")));

/**
 * Get metadata about QR code generation
 */
- (KvidEmbedQRCapabilities *)getCapabilities __attribute__((swift_name("getCapabilities()")));
@end


/**
 * iOS implementation of QR code generation using CIFilter (Core Image)
 *
 * This implementation uses Apple's built-in QR code generation via CIFilter,
 * which is efficient and doesn't require external dependencies.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosQRCodeGenerator")))
@interface KvidEmbedIosQRCodeGenerator : KvidEmbedBase <KvidEmbedQRCodeGenerator>

/**
 * iOS implementation of QR code generation using CIFilter (Core Image)
 *
 * This implementation uses Apple's built-in QR code generation via CIFilter,
 * which is efficient and doesn't require external dependencies.
 */
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));

/**
 * iOS implementation of QR code generation using CIFilter (Core Image)
 *
 * This implementation uses Apple's built-in QR code generation via CIFilter,
 * which is efficient and doesn't require external dependencies.
 */
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (KvidEmbedQRCodeData *)generateQRCodeData:(NSString *)data version:(int32_t)version errorCorrection:(NSString *)errorCorrection __attribute__((swift_name("generateQRCode(data:version:errorCorrection:)")));
- (KvidEmbedQRCapabilities *)getCapabilities __attribute__((swift_name("getCapabilities()")));
@end


/**
 * Interface for decoding messages from video files
 */
__attribute__((swift_name("VideoDecoder")))
@protocol KvidEmbedVideoDecoder
@required

/**
 * Extract frames from video file
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)extractFramesVideoPath:(NSString *)videoPath frameIndices:(NSArray<KvidEmbedInt *> * _Nullable)frameIndices completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("extractFrames(videoPath:frameIndices:completionHandler:)")));

/**
 * Get video metadata
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVideoInfoVideoPath:(NSString *)videoPath completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVideoInfo(videoPath:completionHandler:)")));
@end


/**
 * iOS implementation of video decoding using AVFoundation
 *
 * This implementation uses AVAssetReader for efficient frame extraction
 * from MP4 video files without requiring external dependencies.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosVideoDecoder")))
@interface KvidEmbedIosVideoDecoder : KvidEmbedBase <KvidEmbedVideoDecoder>

/**
 * iOS implementation of video decoding using AVFoundation
 *
 * This implementation uses AVAssetReader for efficient frame extraction
 * from MP4 video files without requiring external dependencies.
 */
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));

/**
 * iOS implementation of video decoding using AVFoundation
 *
 * This implementation uses AVAssetReader for efficient frame extraction
 * from MP4 video files without requiring external dependencies.
 */
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)extractFramesVideoPath:(NSString *)videoPath frameIndices:(NSArray<KvidEmbedInt *> * _Nullable)frameIndices completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("extractFrames(videoPath:frameIndices:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVideoInfoVideoPath:(NSString *)videoPath completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVideoInfo(videoPath:completionHandler:)")));
@end


/**
 * Platform-independent interface for video encoding
 */
__attribute__((swift_name("VideoEncoder")))
@protocol KvidEmbedVideoEncoder
@required

/**
 * Add a frame to the video
 * @param frameData Raw image data (RGB or YUV)
 * @param frameNumber Sequential frame number
 */
- (id _Nullable)addFrameFrameData:(KvidEmbedFrameData *)frameData frameNumber:(int32_t)frameNumber __attribute__((swift_name("addFrame(frameData:frameNumber:)")));

/**
 * Cancel encoding and cleanup
 */
- (void)cancel __attribute__((swift_name("cancel()")));

/**
 * Finalize and write the video file
 */
- (id _Nullable)finalizeOutputPath:(NSString *)outputPath __attribute__((swift_name("finalize(outputPath:)")));

/**
 * Initialize video encoding with specified parameters
 */
- (id _Nullable)initializeParams:(KvidEmbedVideoEncodingParams *)params __attribute__((swift_name("initialize(params:)")));
@end


/**
 * Simplified iOS video encoder that stores frames in memory and writes a raw stream to disk.
 *
 * This lightweight implementation keeps behaviour deterministic for tests without depending on
 * device-specific encoders that are unavailable in the current environment.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosVideoEncoder")))
@interface KvidEmbedIosVideoEncoder : KvidEmbedBase <KvidEmbedVideoEncoder>

/**
 * Simplified iOS video encoder that stores frames in memory and writes a raw stream to disk.
 *
 * This lightweight implementation keeps behaviour deterministic for tests without depending on
 * device-specific encoders that are unavailable in the current environment.
 */
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));

/**
 * Simplified iOS video encoder that stores frames in memory and writes a raw stream to disk.
 *
 * This lightweight implementation keeps behaviour deterministic for tests without depending on
 * device-specific encoders that are unavailable in the current environment.
 */
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (id _Nullable)addFrameFrameData:(KvidEmbedFrameData *)frameData frameNumber:(int32_t)frameNumber __attribute__((swift_name("addFrame(frameData:frameNumber:)")));
- (void)cancel __attribute__((swift_name("cancel()")));
- (id _Nullable)finalizeOutputPath:(NSString *)outputPath __attribute__((swift_name("finalize(outputPath:)")));
- (id _Nullable)initializeParams:(KvidEmbedVideoEncodingParams *)params __attribute__((swift_name("initialize(params:)")));
@end


/**
 * Main API for decoding messages from video files
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("MemoryDecoder")))
@interface KvidEmbedMemoryDecoder : KvidEmbedBase
- (instancetype)initWithVideoDecoder:(id<KvidEmbedVideoDecoder>)videoDecoder qrDecoder:(id<KvidEmbedQRCodeDecoder>)qrDecoder __attribute__((swift_name("init(videoDecoder:qrDecoder:)"))) __attribute__((objc_designated_initializer));

/**
 * Get video information without decoding
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getVideoInfoVideoPath:(NSString *)videoPath completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("getVideoInfo(videoPath:completionHandler:)")));

/**
 * Retrieve messages from video file
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)retrieveVideoPath:(NSString *)videoPath completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("retrieve(videoPath:completionHandler:)")));

/**
 * Retrieve specific frames by indices
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)retrieveFramesVideoPath:(NSString *)videoPath frameIndices:(NSArray<KvidEmbedInt *> *)frameIndices completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("retrieveFrames(videoPath:frameIndices:completionHandler:)")));
@end


/**
 * Main API for encoding messages into video files
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("MemoryEncoder")))
@interface KvidEmbedMemoryEncoder : KvidEmbedBase
- (instancetype)initWithQrGenerator:(id<KvidEmbedQRCodeGenerator>)qrGenerator videoEncoder:(id<KvidEmbedVideoEncoder>)videoEncoder chunkSize:(int32_t)chunkSize __attribute__((swift_name("init(qrGenerator:videoEncoder:chunkSize:)"))) __attribute__((objc_designated_initializer));

/**
 * Add a single message
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addMessageMessage:(NSString *)message completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addMessage(message:completionHandler:)")));

/**
 * Add messages to be encoded
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addMessagesMessages:(NSArray<NSString *> *)messages completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addMessages(messages:completionHandler:)")));

/**
 * Build the video file with all added messages
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)buildVideoOutputPath:(NSString *)outputPath params:(KvidEmbedVideoEncodingParams *)params completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("buildVideo(outputPath:params:completionHandler:)")));

/**
 * Clear all chunks
 */
- (void)clear __attribute__((swift_name("clear()")));

/**
 * Get encoding statistics
 */
- (KvidEmbedEncoderStats *)getStats __attribute__((swift_name("getStats()")));
@end


/**
 * High-level API for storing and searching messages/data
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("MemoryStore")))
@interface KvidEmbedMemoryStore : KvidEmbedBase
- (instancetype)initWithChunkSize:(int32_t)chunkSize embedModel:(id<KvidEmbedSemanticEmbedding>)embedModel vectorIndex:(id<KvidEmbedVectorIndex>)vectorIndex __attribute__((swift_name("init(chunkSize:embedModel:vectorIndex:)"))) __attribute__((objc_designated_initializer));

/**
 * Add a single message
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addMessageMessage:(KvidEmbedMessage *)message completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addMessage(message:completionHandler:)")));

/**
 * Add messages to the store
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)addMessagesMessages:(NSArray<KvidEmbedMessage *> *)messages completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("addMessages(messages:completionHandler:)")));

/**
 * Clear all data
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)clearWithCompletionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("clear(completionHandler:)")));

/**
 * Export all chunks (without embeddings) as a JSON string.
 */
- (NSString *)exportIndex __attribute__((swift_name("exportIndex()")));

/**
 * Get statistics about stored data
 */
- (KvidEmbedStoreStats *)getStats __attribute__((swift_name("getStats()")));

/**
 * Search for similar messages
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)searchQuery:(NSString *)query topK:(int32_t)topK completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("search(query:topK:completionHandler:)")));
@end


/**
 * @note annotations
 *   kotlinx.serialization.Serializable
*/
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Message")))
@interface KvidEmbedMessage : KvidEmbedBase
- (instancetype)initWithId:(int32_t)id content:(NSString *)content timestamp:(int64_t)timestamp source:(NSString *)source tags:(NSArray<NSString *> *)tags __attribute__((swift_name("init(id:content:timestamp:source:tags:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedMessageCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedMessage *)doCopyId:(int32_t)id content:(NSString *)content timestamp:(int64_t)timestamp source:(NSString *)source tags:(NSArray<NSString *> *)tags __attribute__((swift_name("doCopy(id:content:timestamp:source:tags:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *content __attribute__((swift_name("content")));
@property (readonly) int32_t id __attribute__((swift_name("id")));
@property (readonly) NSString *source __attribute__((swift_name("source")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) int64_t timestamp __attribute__((swift_name("timestamp")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Message.Companion")))
@interface KvidEmbedMessageCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedMessageCompanion *shared __attribute__((swift_name("shared")));
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("PixelFormat")))
@interface KvidEmbedPixelFormat : KvidEmbedKotlinEnum<KvidEmbedPixelFormat *>
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedPixelFormat *rgb888 __attribute__((swift_name("rgb888")));
@property (class, readonly) KvidEmbedPixelFormat *yuv420p __attribute__((swift_name("yuv420p")));
+ (KvidEmbedKotlinArray<KvidEmbedPixelFormat *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedPixelFormat *> *entries __attribute__((swift_name("entries")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("QRCapabilities")))
@interface KvidEmbedQRCapabilities : KvidEmbedBase
- (instancetype)initWithMaxDataCapacity:(int32_t)maxDataCapacity supportedVersions:(KvidEmbedKotlinIntRange *)supportedVersions supportedErrorCorrection:(NSArray<NSString *> *)supportedErrorCorrection supportsAnimation:(BOOL)supportsAnimation __attribute__((swift_name("init(maxDataCapacity:supportedVersions:supportedErrorCorrection:supportsAnimation:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedQRCapabilities *)doCopyMaxDataCapacity:(int32_t)maxDataCapacity supportedVersions:(KvidEmbedKotlinIntRange *)supportedVersions supportedErrorCorrection:(NSArray<NSString *> *)supportedErrorCorrection supportsAnimation:(BOOL)supportsAnimation __attribute__((swift_name("doCopy(maxDataCapacity:supportedVersions:supportedErrorCorrection:supportsAnimation:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t maxDataCapacity __attribute__((swift_name("maxDataCapacity")));
@property (readonly) NSArray<NSString *> *supportedErrorCorrection __attribute__((swift_name("supportedErrorCorrection")));
@property (readonly) KvidEmbedKotlinIntRange *supportedVersions __attribute__((swift_name("supportedVersions")));
@property (readonly) BOOL supportsAnimation __attribute__((swift_name("supportsAnimation")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("QRCodeData")))
@interface KvidEmbedQRCodeData : KvidEmbedBase
- (instancetype)initWithWidth:(int32_t)width height:(int32_t)height pixels:(KvidEmbedKotlinByteArray *)pixels version:(int32_t)version dataCapacity:(int32_t)dataCapacity __attribute__((swift_name("init(width:height:pixels:version:dataCapacity:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedQRCodeData *)doCopyWidth:(int32_t)width height:(int32_t)height pixels:(KvidEmbedKotlinByteArray *)pixels version:(int32_t)version dataCapacity:(int32_t)dataCapacity __attribute__((swift_name("doCopy(width:height:pixels:version:dataCapacity:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t dataCapacity __attribute__((swift_name("dataCapacity")));
@property (readonly) int32_t height __attribute__((swift_name("height")));
@property (readonly) KvidEmbedKotlinByteArray *pixels __attribute__((swift_name("pixels")));
@property (readonly) int32_t version __attribute__((swift_name("version")));
@property (readonly) int32_t width __attribute__((swift_name("width")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("SearchResult")))
@interface KvidEmbedSearchResult : KvidEmbedBase
- (instancetype)initWithMessageId:(int32_t)messageId content:(NSString *)content relevance:(float)relevance timestamp:(int64_t)timestamp source:(NSString *)source __attribute__((swift_name("init(messageId:content:relevance:timestamp:source:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedSearchResult *)doCopyMessageId:(int32_t)messageId content:(NSString *)content relevance:(float)relevance timestamp:(int64_t)timestamp source:(NSString *)source __attribute__((swift_name("doCopy(messageId:content:relevance:timestamp:source:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *content __attribute__((swift_name("content")));
@property (readonly) int32_t messageId __attribute__((swift_name("messageId")));
@property (readonly) float relevance __attribute__((swift_name("relevance")));
@property (readonly) NSString *source __attribute__((swift_name("source")));
@property (readonly) int64_t timestamp __attribute__((swift_name("timestamp")));
@end


/**
 * Interface for semantic embeddings (vector representations of text)
 */
__attribute__((swift_name("SemanticEmbedding")))
@protocol KvidEmbedSemanticEmbedding
@required

/**
 * Calculate distance between two embeddings
 */
- (float)distanceEmbedding1:(KvidEmbedKotlinFloatArray *)embedding1 embedding2:(KvidEmbedKotlinFloatArray *)embedding2 __attribute__((swift_name("distance(embedding1:embedding2:)")));

/**
 * Generate embedding vector for text
 * @param text Input text to embed
 * @return Embedding vector (float array)
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedText:(NSString *)text completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embed(text:completionHandler:)")));

/**
 * Batch embed multiple texts
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedBatchTexts:(NSArray<NSString *> *)texts completionHandler:(void (^)(NSArray<KvidEmbedKotlinFloatArray *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embedBatch(texts:completionHandler:)")));

/**
 * Get embedding dimensions
 */
- (int32_t)getDimension __attribute__((swift_name("getDimension()")));

/**
 * Calculate similarity between two embeddings (0-1)
 */
- (float)similarityEmbedding1:(KvidEmbedKotlinFloatArray *)embedding1 embedding2:(KvidEmbedKotlinFloatArray *)embedding2 __attribute__((swift_name("similarity(embedding1:embedding2:)")));
@end


/**
 * Simple cosine similarity based embedding (for testing/fallback)
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("SimpleEmbedding")))
@interface KvidEmbedSimpleEmbedding : KvidEmbedBase <KvidEmbedSemanticEmbedding>

/**
 * Simple cosine similarity based embedding (for testing/fallback)
 */
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));

/**
 * Simple cosine similarity based embedding (for testing/fallback)
 */
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (float)distanceEmbedding1:(KvidEmbedKotlinFloatArray *)embedding1 embedding2:(KvidEmbedKotlinFloatArray *)embedding2 __attribute__((swift_name("distance(embedding1:embedding2:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedText:(NSString *)text completionHandler:(void (^)(KvidEmbedKotlinFloatArray * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embed(text:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedBatchTexts:(NSArray<NSString *> *)texts completionHandler:(void (^)(NSArray<KvidEmbedKotlinFloatArray *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embedBatch(texts:completionHandler:)")));
- (int32_t)getDimension __attribute__((swift_name("getDimension()")));
- (float)similarityEmbedding1:(KvidEmbedKotlinFloatArray *)embedding1 embedding2:(KvidEmbedKotlinFloatArray *)embedding2 __attribute__((swift_name("similarity(embedding1:embedding2:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("StoreStats")))
@interface KvidEmbedStoreStats : KvidEmbedBase
- (instancetype)initWithTotalChunks:(int32_t)totalChunks totalMessages:(int32_t)totalMessages vectorIndexSize:(int32_t)vectorIndexSize averageChunkSize:(double)averageChunkSize __attribute__((swift_name("init(totalChunks:totalMessages:vectorIndexSize:averageChunkSize:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedStoreStats *)doCopyTotalChunks:(int32_t)totalChunks totalMessages:(int32_t)totalMessages vectorIndexSize:(int32_t)vectorIndexSize averageChunkSize:(double)averageChunkSize __attribute__((swift_name("doCopy(totalChunks:totalMessages:vectorIndexSize:averageChunkSize:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) double averageChunkSize __attribute__((swift_name("averageChunkSize")));
@property (readonly) int32_t totalChunks __attribute__((swift_name("totalChunks")));
@property (readonly) int32_t totalMessages __attribute__((swift_name("totalMessages")));
@property (readonly) int32_t vectorIndexSize __attribute__((swift_name("vectorIndexSize")));
@end


/**
 * @note annotations
 *   kotlinx.serialization.Serializable
*/
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("StoredChunk")))
@interface KvidEmbedStoredChunk : KvidEmbedBase
- (instancetype)initWithId:(int32_t)id content:(NSString *)content embedding:(KvidEmbedKotlinFloatArray *)embedding messageId:(int32_t)messageId __attribute__((swift_name("init(id:content:embedding:messageId:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedStoredChunkCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedStoredChunk *)doCopyId:(int32_t)id content:(NSString *)content embedding:(KvidEmbedKotlinFloatArray *)embedding messageId:(int32_t)messageId __attribute__((swift_name("doCopy(id:content:embedding:messageId:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *content __attribute__((swift_name("content")));

/**
 * @note annotations
 *   kotlinx.serialization.Serializable(with=NormalClass(value=com/kvid/core/FloatArraySerializer))
*/
@property (readonly) KvidEmbedKotlinFloatArray *embedding __attribute__((swift_name("embedding")));
@property (readonly) int32_t id __attribute__((swift_name("id")));
@property (readonly) int32_t messageId __attribute__((swift_name("messageId")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("StoredChunk.Companion")))
@interface KvidEmbedStoredChunkCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedStoredChunkCompanion *shared __attribute__((swift_name("shared")));
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("TextChunk")))
@interface KvidEmbedTextChunk : KvidEmbedBase
- (instancetype)initWithContent:(NSString *)content startOffset:(int32_t)startOffset endOffset:(int32_t)endOffset sequenceNumber:(int32_t)sequenceNumber parentChunkIndex:(int32_t)parentChunkIndex metadata:(NSDictionary<NSString *, NSString *> *)metadata __attribute__((swift_name("init(content:startOffset:endOffset:sequenceNumber:parentChunkIndex:metadata:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedTextChunk *)doCopyContent:(NSString *)content startOffset:(int32_t)startOffset endOffset:(int32_t)endOffset sequenceNumber:(int32_t)sequenceNumber parentChunkIndex:(int32_t)parentChunkIndex metadata:(NSDictionary<NSString *, NSString *> *)metadata __attribute__((swift_name("doCopy(content:startOffset:endOffset:sequenceNumber:parentChunkIndex:metadata:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *content __attribute__((swift_name("content")));
@property (readonly) int32_t endOffset __attribute__((swift_name("endOffset")));
@property (readonly) int32_t length __attribute__((swift_name("length")));
@property (readonly) NSDictionary<NSString *, NSString *> *metadata __attribute__((swift_name("metadata")));
@property (readonly) int32_t parentChunkIndex __attribute__((swift_name("parentChunkIndex")));
@property (readonly) int32_t sequenceNumber __attribute__((swift_name("sequenceNumber")));
@property (readonly) int32_t startOffset __attribute__((swift_name("startOffset")));
@property (readonly) int32_t tokenCount __attribute__((swift_name("tokenCount")));
@end


/**
 * Intelligent text chunking with semantic awareness
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("TextChunker")))
@interface KvidEmbedTextChunker : KvidEmbedBase
- (instancetype)initWithChunkSize:(int32_t)chunkSize overlapSize:(int32_t)overlapSize preserveSentences:(BOOL)preserveSentences __attribute__((swift_name("init(chunkSize:overlapSize:preserveSentences:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedTextChunkerCompanion *companion __attribute__((swift_name("companion")));

/**
 * Chunk text into semantically meaningful pieces
 */
- (NSArray<KvidEmbedTextChunk *> *)chunkText:(NSString *)text __attribute__((swift_name("chunk(text:)")));

/**
 * Split already-chunked text into smaller pieces
 */
- (NSArray<KvidEmbedTextChunk *> *)rechunkChunks:(NSArray<NSString *> *)chunks __attribute__((swift_name("rechunk(chunks:)")));
@property (readonly) int32_t chunkSize __attribute__((swift_name("chunkSize")));
@property (readonly) int32_t overlapSize __attribute__((swift_name("overlapSize")));
@property (readonly) BOOL preserveSentences __attribute__((swift_name("preserveSentences")));
@end


/**
 * Estimate token count (rough approximation)
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("TextChunker.Companion")))
@interface KvidEmbedTextChunkerCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));

/**
 * Estimate token count (rough approximation)
 */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedTextChunkerCompanion *shared __attribute__((swift_name("shared")));
- (int32_t)estimateChunkTokensChunk:(NSString *)chunk __attribute__((swift_name("estimateChunkTokens(chunk:)")));
- (int32_t)estimateTokensText:(NSString *)text __attribute__((swift_name("estimateTokens(text:)")));
@end


/**
 * Text compression utilities for QR code data
 *
 * This provides a platform-independent interface for compressing text data
 * before encoding into QR codes, similar to memvid's gzip compression.
 *
 * The compression format uses a "GZ:" prefix to indicate compressed data,
 * allowing transparent compression/decompression.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("TextCompression")))
@interface KvidEmbedTextCompression : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));

/**
 * Text compression utilities for QR code data
 *
 * This provides a platform-independent interface for compressing text data
 * before encoding into QR codes, similar to memvid's gzip compression.
 *
 * The compression format uses a "GZ:" prefix to indicate compressed data,
 * allowing transparent compression/decompression.
 */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)textCompression __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedTextCompression *shared __attribute__((swift_name("shared")));

/**
 * Compress text data if beneficial
 * @param data The text to compress
 * @param threshold Minimum length to attempt compression (default: 100)
 * @return Compressed data with GZ: prefix, or original if compression not beneficial
 */
- (NSString *)compressData:(NSString *)data threshold:(int32_t)threshold __attribute__((swift_name("compress(data:threshold:)")));

/**
 * Decompress text data if it was compressed
 * @param data The text to decompress
 * @return Decompressed data or original if not compressed
 */
- (NSString *)decompressData:(NSString *)data __attribute__((swift_name("decompress(data:)")));

/**
 * Check if data is compressed
 */
- (BOOL)isCompressedData:(NSString *)data __attribute__((swift_name("isCompressed(data:)")));
@property (readonly) NSString *COMPRESSION_PREFIX __attribute__((swift_name("COMPRESSION_PREFIX")));
@property (readonly) int32_t MIN_COMPRESSION_LENGTH __attribute__((swift_name("MIN_COMPRESSION_LENGTH")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VectorSearchResult")))
@interface KvidEmbedVectorSearchResult : KvidEmbedBase <KvidEmbedKotlinComparable>
- (instancetype)initWithId:(int32_t)id similarity:(float)similarity distance:(float)distance __attribute__((swift_name("init(id:similarity:distance:)"))) __attribute__((objc_designated_initializer));
- (int32_t)compareToOther:(KvidEmbedVectorSearchResult *)other __attribute__((swift_name("compareTo(other:)")));
- (KvidEmbedVectorSearchResult *)doCopyId:(int32_t)id similarity:(float)similarity distance:(float)distance __attribute__((swift_name("doCopy(id:similarity:distance:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) float distance __attribute__((swift_name("distance")));
@property (readonly) int32_t id __attribute__((swift_name("id")));
@property (readonly) float similarity __attribute__((swift_name("similarity")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VideoCodec")))
@interface KvidEmbedVideoCodec : KvidEmbedKotlinEnum<KvidEmbedVideoCodec *>
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedVideoCodec *h264 __attribute__((swift_name("h264")));
@property (class, readonly) KvidEmbedVideoCodec *h265 __attribute__((swift_name("h265")));
@property (class, readonly) KvidEmbedVideoCodec *vp9 __attribute__((swift_name("vp9")));
@property (class, readonly) KvidEmbedVideoCodec *av1 __attribute__((swift_name("av1")));
+ (KvidEmbedKotlinArray<KvidEmbedVideoCodec *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedVideoCodec *> *entries __attribute__((swift_name("entries")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VideoEncodingParams")))
@interface KvidEmbedVideoEncodingParams : KvidEmbedBase
- (instancetype)initWithWidth:(int32_t)width height:(int32_t)height fps:(int32_t)fps codec:(KvidEmbedVideoCodec *)codec preset:(KvidEmbedEncodingPreset *)preset qualityFactor:(int32_t)qualityFactor __attribute__((swift_name("init(width:height:fps:codec:preset:qualityFactor:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVideoEncodingParams *)doCopyWidth:(int32_t)width height:(int32_t)height fps:(int32_t)fps codec:(KvidEmbedVideoCodec *)codec preset:(KvidEmbedEncodingPreset *)preset qualityFactor:(int32_t)qualityFactor __attribute__((swift_name("doCopy(width:height:fps:codec:preset:qualityFactor:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedVideoCodec *codec __attribute__((swift_name("codec")));
@property (readonly) int32_t fps __attribute__((swift_name("fps")));
@property (readonly) int32_t height __attribute__((swift_name("height")));
@property (readonly) KvidEmbedEncodingPreset *preset __attribute__((swift_name("preset")));
@property (readonly) int32_t qualityFactor __attribute__((swift_name("qualityFactor")));
@property (readonly) int32_t width __attribute__((swift_name("width")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VideoInfo")))
@interface KvidEmbedVideoInfo : KvidEmbedBase
- (instancetype)initWithTotalFrames:(int32_t)totalFrames width:(int32_t)width height:(int32_t)height fps:(int32_t)fps duration:(double)duration codec:(KvidEmbedVideoCodec *)codec __attribute__((swift_name("init(totalFrames:width:height:fps:duration:codec:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVideoInfo *)doCopyTotalFrames:(int32_t)totalFrames width:(int32_t)width height:(int32_t)height fps:(int32_t)fps duration:(double)duration codec:(KvidEmbedVideoCodec *)codec __attribute__((swift_name("doCopy(totalFrames:width:height:fps:duration:codec:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedVideoCodec *codec __attribute__((swift_name("codec")));
@property (readonly) double duration __attribute__((swift_name("duration")));
@property (readonly) int32_t fps __attribute__((swift_name("fps")));
@property (readonly) int32_t height __attribute__((swift_name("height")));
@property (readonly) int32_t totalFrames __attribute__((swift_name("totalFrames")));
@property (readonly) int32_t width __attribute__((swift_name("width")));
@end


/**
 * The contract of a BERT-style sentence embedding model: what its graph returns and how one vector is
 * made from it. The output name and pooling belong to the model, so two embedders with equal
 * [EmbeddingSpec]s always read the same output the same way. Only [BGE_SMALL_EN_V1_5] is
 * offered for now; opening other models is a later API decision.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertEmbeddingModel")))
@interface KvidEmbedBertEmbeddingModel : KvidEmbedBase
@property (class, readonly, getter=companion) KvidEmbedBertEmbeddingModelCompanion *companion __attribute__((swift_name("companion")));
- (NSString *)description __attribute__((swift_name("description()")));

/** Hidden size of [outputName], and so the length of every vector. */
@property (readonly) int32_t dimensions __attribute__((swift_name("dimensions")));

/** Longest input in tokens, `[CLS]` and `[SEP]` included; longer texts are truncated. */
@property (readonly) int32_t maxInputTokens __attribute__((swift_name("maxInputTokens")));

/** Model name recorded in the spec, such as "BAAI/bge-small-en-v1.5". */
@property (readonly) NSString *name __attribute__((swift_name("name")));

/** Whether vectors are L2-normalized after pooling. */
@property (readonly) BOOL normalize __attribute__((swift_name("normalize")));

/** The graph output holding the token hidden states, shaped `[batch, sequence, dimensions]`. */
@property (readonly) NSString *outputName __attribute__((swift_name("outputName")));
@property (readonly) KvidEmbedBertEmbeddingModelPooling *pooling __attribute__((swift_name("pooling")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertEmbeddingModel.Companion")))
@interface KvidEmbedBertEmbeddingModelCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedBertEmbeddingModelCompanion *shared __attribute__((swift_name("shared")));

/** `BAAI/bge-small-en-v1.5` (ADR 0002): 384 dimensions, CLS pooling, normalized, 512 tokens. */
@property (readonly) KvidEmbedBertEmbeddingModel *BGE_SMALL_EN_V1_5 __attribute__((swift_name("BGE_SMALL_EN_V1_5")));
@end


/** How token hidden states become one vector; [id] is the spec's `pooling` value. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertEmbeddingModel.Pooling")))
@interface KvidEmbedBertEmbeddingModelPooling : KvidEmbedKotlinEnum<KvidEmbedBertEmbeddingModelPooling *>
+ (instancetype)alloc __attribute__((unavailable));

/** How token hidden states become one vector; [id] is the spec's `pooling` value. */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedBertEmbeddingModelPooling *cls __attribute__((swift_name("cls")));
@property (class, readonly) KvidEmbedBertEmbeddingModelPooling *mean __attribute__((swift_name("mean")));
+ (KvidEmbedKotlinArray<KvidEmbedBertEmbeddingModelPooling *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedBertEmbeddingModelPooling *> *entries __attribute__((swift_name("entries")));
@property (readonly) NSString *id __attribute__((swift_name("id")));
@end


/**
 * The BERT uncased WordPiece tokenizer of `bert-base-uncased`-derived models such as
 * `BAAI/bge-small-en-v1.5` (ADR 0002). It reproduces Hugging Face `tokenizers` token for token, with the
 * same result on every platform:
 *
 * 1. Special tokens ([Options.specialTokens]) are matched in the raw text, case-sensitively and even
 *    inside words, and passed through unchanged.
 * 2. The rest is normalized: control, format and private-use characters are removed, whitespace becomes
 *    a space, CJK ideographs are surrounded by spaces, accents are stripped and text is lowercased.
 * 3. It is split on whitespace, and every punctuation character becomes its own word.
 * 4. Each word is split into the longest vocabulary pieces from the left, later pieces carrying the
 *    `##` prefix. A word with no complete split, or longer than [Options.maxInputCharsPerWord] code
 *    points, becomes the unknown token.
 *
 * Normalization works code point by code point from tables generated from the reference library; it
 * differs from whole-string normalization only in the canonical order of combining marks that accent
 * stripping keeps, which does not occur in practice.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertTokenizer")))
@interface KvidEmbedBertTokenizer : KvidEmbedBase
@property (class, readonly, getter=companion) KvidEmbedBertTokenizerCompanion *companion __attribute__((swift_name("companion")));

/**
 * Model input for [text]: `[CLS]`, its pieces, `[SEP]`, truncating the pieces so the whole has at
 * most [maxLength] ids (the model's limit, 512 for BERT-sized models).
 */
- (KvidEmbedBertTokenizerEncoding *)encodeText:(NSString *)text maxLength:(int32_t)maxLength __attribute__((swift_name("encode(text:maxLength:)")));
- (KvidEmbedInt * _Nullable)idOfToken:(NSString *)token __attribute__((swift_name("idOf(token:)")));
- (NSString * _Nullable)tokenOfId:(int32_t)id __attribute__((swift_name("tokenOf(id:)")));

/** The word pieces of [text], without the `[CLS]`/`[SEP]` frame and without truncation. */
- (NSArray<NSString *> *)tokenizeText:(NSString *)text __attribute__((swift_name("tokenize(text:)")));
@property (readonly) KvidEmbedBertTokenizerOptions *options __attribute__((swift_name("options")));
@property (readonly) int32_t vocabularySize __attribute__((swift_name("vocabularySize")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertTokenizer.Companion")))
@interface KvidEmbedBertTokenizerCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedBertTokenizerCompanion *shared __attribute__((swift_name("shared")));

/** A tokenizer over `vocab.txt` content: one token per line, the id being the line number. */
- (KvidEmbedBertTokenizer *)fromVocabularyVocabText:(NSString *)vocabText options:(KvidEmbedBertTokenizerOptions *)options __attribute__((swift_name("fromVocabulary(vocabText:options:)")));
@end


/** Token ids and their pieces, framed as `[CLS] … [SEP]`. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertTokenizer.Encoding")))
@interface KvidEmbedBertTokenizerEncoding : KvidEmbedBase
- (instancetype)initWithIds:(KvidEmbedKotlinIntArray *)ids tokens:(NSArray<NSString *> *)tokens __attribute__((swift_name("init(ids:tokens:)"))) __attribute__((objc_designated_initializer));
@property (readonly) KvidEmbedKotlinIntArray *ids __attribute__((swift_name("ids")));
@property (readonly) NSArray<NSString *> *tokens __attribute__((swift_name("tokens")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("BertTokenizer.Options")))
@interface KvidEmbedBertTokenizerOptions : KvidEmbedBase
- (instancetype)initWithUnknownToken:(NSString *)unknownToken classifierToken:(NSString *)classifierToken separatorToken:(NSString *)separatorToken specialTokens:(NSArray<NSString *> *)specialTokens continuingSubwordPrefix:(NSString *)continuingSubwordPrefix maxInputCharsPerWord:(int32_t)maxInputCharsPerWord __attribute__((swift_name("init(unknownToken:classifierToken:separatorToken:specialTokens:continuingSubwordPrefix:maxInputCharsPerWord:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedBertTokenizerOptions *)doCopyUnknownToken:(NSString *)unknownToken classifierToken:(NSString *)classifierToken separatorToken:(NSString *)separatorToken specialTokens:(NSArray<NSString *> *)specialTokens continuingSubwordPrefix:(NSString *)continuingSubwordPrefix maxInputCharsPerWord:(int32_t)maxInputCharsPerWord __attribute__((swift_name("doCopy(unknownToken:classifierToken:separatorToken:specialTokens:continuingSubwordPrefix:maxInputCharsPerWord:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *classifierToken __attribute__((swift_name("classifierToken")));
@property (readonly) NSString *continuingSubwordPrefix __attribute__((swift_name("continuingSubwordPrefix")));
@property (readonly) int32_t maxInputCharsPerWord __attribute__((swift_name("maxInputCharsPerWord")));
@property (readonly) NSString *separatorToken __attribute__((swift_name("separatorToken")));
@property (readonly) NSArray<NSString *> *specialTokens __attribute__((swift_name("specialTokens")));
@property (readonly) NSString *unknownToken __attribute__((swift_name("unknownToken")));
@end


/**
 * Produces vectors for text. Implementations live outside the core library (for example an ONNX
 * Runtime module); the store never downloads or runs a model by itself.
 */
__attribute__((swift_name("Embedder")))
@protocol KvidEmbedEmbedder
@required

/** One vector of [EmbeddingSpec.dimensions] finite values per text, in the same order.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedTexts:(NSArray<NSString *> *)texts completionHandler:(void (^)(NSArray<KvidEmbedKotlinFloatArray *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embed(texts:completionHandler:)")));
@property (readonly) KvidEmbedEmbeddingSpec *spec __attribute__((swift_name("spec")));
@end


/**
 * @note annotations
 *   kotlin.SinceKotlin(version="2.0")
*/
__attribute__((swift_name("KotlinAutoCloseable")))
@protocol KvidEmbedKotlinAutoCloseable
@required
- (void)close __attribute__((swift_name("close()")));
@end


/**
 * The iOS [OnnxEmbedder]: ONNX Runtime 1.30's C API through cinterop, linked from the pinned archive
 * (scripts/runtime-pins.json) into every binary built from this module. The open, its checks and its
 * error messages follow the JVM/Android actual; [OrtIosBackend] runs the session.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("OnnxEmbedder")))
@interface KvidEmbedOnnxEmbedder : KvidEmbedBase <KvidEmbedEmbedder, KvidEmbedKotlinAutoCloseable>
@property (class, readonly, getter=companion) KvidEmbedOnnxEmbedderCompanion *companion __attribute__((swift_name("companion")));
- (void)close __attribute__((swift_name("close()")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embedTexts:(NSArray<NSString *> *)texts completionHandler:(void (^)(NSArray<KvidEmbedKotlinFloatArray *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("embed(texts:completionHandler:)")));
@property (readonly) KvidEmbedEmbeddingSpec *spec __attribute__((swift_name("spec")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("OnnxEmbedder.Companion")))
@interface KvidEmbedOnnxEmbedderCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedOnnxEmbedderCompanion *shared __attribute__((swift_name("shared")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)openModelPath:(NSString *)modelPath vocabPath:(NSString *)vocabPath model:(KvidEmbedBertEmbeddingModel *)model options:(KvidEmbedOnnxOptions *)options completionHandler:(void (^)(KvidEmbedOnnxEmbedder * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("open(modelPath:vocabPath:model:options:completionHandler:)")));
@end


/**
 * Runtime settings of an [OnnxEmbedder]; none of them change the vectors beyond float rounding. The
 * defaults come from measurements on Android (roadmap, Milestone 5): sorted batches of 4 were the fastest
 * setting on notes of mixed length, and the CPU arena is on because turning it off made inference 1.6 to
 * 1.9 times slower on a Pixel 8.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("OnnxOptions")))
@interface KvidEmbedOnnxOptions : KvidEmbedBase
- (instancetype)initWithIntraOpThreads:(KvidEmbedInt * _Nullable)intraOpThreads maxBatchSize:(int32_t)maxBatchSize sortByLength:(BOOL)sortByLength cpuMemoryArena:(BOOL)cpuMemoryArena memoryPattern:(BOOL)memoryPattern __attribute__((swift_name("init(intraOpThreads:maxBatchSize:sortByLength:cpuMemoryArena:memoryPattern:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedOnnxOptions *)doCopyIntraOpThreads:(KvidEmbedInt * _Nullable)intraOpThreads maxBatchSize:(int32_t)maxBatchSize sortByLength:(BOOL)sortByLength cpuMemoryArena:(BOOL)cpuMemoryArena memoryPattern:(BOOL)memoryPattern __attribute__((swift_name("doCopy(intraOpThreads:maxBatchSize:sortByLength:cpuMemoryArena:memoryPattern:)")));

/**
 * Runtime settings of an [OnnxEmbedder]; none of them change the vectors beyond float rounding. The
 * defaults come from measurements on Android (roadmap, Milestone 5): sorted batches of 4 were the fastest
 * setting on notes of mixed length, and the CPU arena is on because turning it off made inference 1.6 to
 * 1.9 times slower on a Pixel 8.
 */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/**
 * Runtime settings of an [OnnxEmbedder]; none of them change the vectors beyond float rounding. The
 * defaults come from measurements on Android (roadmap, Milestone 5): sorted batches of 4 were the fastest
 * setting on notes of mixed length, and the CPU arena is on because turning it off made inference 1.6 to
 * 1.9 times slower on a Pixel 8.
 */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/**
 * Runtime settings of an [OnnxEmbedder]; none of them change the vectors beyond float rounding. The
 * defaults come from measurements on Android (roadmap, Milestone 5): sorted batches of 4 were the fastest
 * setting on notes of mixed length, and the CPU arena is on because turning it off made inference 1.6 to
 * 1.9 times slower on a Pixel 8.
 */
- (NSString *)description __attribute__((swift_name("description()")));

/**
 * ONNX Runtime's CPU memory arena, which keeps its peak allocation for reuse while the embedder is open
 * and releases it on [OnnxEmbedder.close]. With the default batch size the process holds about 460 MB
 * after embedding on Android, against about 220 MB without the arena. Set it to false in
 * memory-constrained processes that keep the embedder open: memory then returns to its level after
 * open once each call finishes, but inference took 1.6 to 1.9 times as long on a Pixel 8 (about 1.1
 * times on an emulator).
 */
@property (readonly) BOOL cpuMemoryArena __attribute__((swift_name("cpuMemoryArena")));

/** Threads ONNX Runtime uses inside one inference; null keeps its default (one per physical core). */
@property (readonly) KvidEmbedInt * _Nullable intraOpThreads __attribute__((swift_name("intraOpThreads")));

/** Most texts run in one inference; larger requests are split. Larger batches raise peak memory. */
@property (readonly) int32_t maxBatchSize __attribute__((swift_name("maxBatchSize")));

/** ONNX Runtime's memory pattern planning, which caches allocation plans per input shape. */
@property (readonly) BOOL memoryPattern __attribute__((swift_name("memoryPattern")));

/** Group texts of similar token length into one inference, so they pad less; results keep input order. */
@property (readonly) BOOL sortByLength __attribute__((swift_name("sortByLength")));
@end


/** A document as seen at a point in commit order: its visible version. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Document")))
@interface KvidEmbedDocument : KvidEmbedBase
- (instancetype)initWithId:(NSString *)id version:(KvidEmbedVersion *)version __attribute__((swift_name("init(id:version:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedDocument *)doCopyId:(NSString *)id version:(KvidEmbedVersion *)version __attribute__((swift_name("doCopy(id:version:)")));

/** A document as seen at a point in commit order: its visible version. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** A document as seen at a point in commit order: its visible version. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** A document as seen at a point in commit order: its visible version. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *body __attribute__((swift_name("body")));
@property (readonly) NSString *id __attribute__((swift_name("id")));
@property (readonly) NSString * _Nullable title __attribute__((swift_name("title")));
@property (readonly) KvidEmbedVersion *version __attribute__((swift_name("version")));
@end


/**
 * Identity of the embedding model that produced a store's vectors (persistence contract, section 8).
 * A store records the spec of its first indexed vectors, and every later embedder must present an
 * equal spec: vectors from different models are never mixed. Change models with [Kvid.resetVectors].
 *
 * @note annotations
 *   kotlinx.serialization.Serializable
*/
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("EmbeddingSpec")))
@interface KvidEmbedEmbeddingSpec : KvidEmbedBase
- (instancetype)initWithModel:(NSString *)model modelDigest:(NSString *)modelDigest tokenizer:(NSString *)tokenizer dimensions:(int32_t)dimensions pooling:(NSString *)pooling normalized:(BOOL)normalized metric:(KvidEmbedVectorMetric *)metric maxInputTokens:(KvidEmbedInt * _Nullable)maxInputTokens __attribute__((swift_name("init(model:modelDigest:tokenizer:dimensions:pooling:normalized:metric:maxInputTokens:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedEmbeddingSpecCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedEmbeddingSpec *)doCopyModel:(NSString *)model modelDigest:(NSString *)modelDigest tokenizer:(NSString *)tokenizer dimensions:(int32_t)dimensions pooling:(NSString *)pooling normalized:(BOOL)normalized metric:(KvidEmbedVectorMetric *)metric maxInputTokens:(KvidEmbedInt * _Nullable)maxInputTokens __attribute__((swift_name("doCopy(model:modelDigest:tokenizer:dimensions:pooling:normalized:metric:maxInputTokens:)")));

/**
 * Identity of the embedding model that produced a store's vectors (persistence contract, section 8).
 * A store records the spec of its first indexed vectors, and every later embedder must present an
 * equal spec: vectors from different models are never mixed. Change models with [Kvid.resetVectors].
 */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/**
 * Identity of the embedding model that produced a store's vectors (persistence contract, section 8).
 * A store records the spec of its first indexed vectors, and every later embedder must present an
 * equal spec: vectors from different models are never mixed. Change models with [Kvid.resetVectors].
 */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/**
 * Identity of the embedding model that produced a store's vectors (persistence contract, section 8).
 * A store records the spec of its first indexed vectors, and every later embedder must present an
 * equal spec: vectors from different models are never mixed. Change models with [Kvid.resetVectors].
 */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t dimensions __attribute__((swift_name("dimensions")));

/** Longest input, in model tokens, before the embedder truncates; null when not applicable. */
@property (readonly) KvidEmbedInt * _Nullable maxInputTokens __attribute__((swift_name("maxInputTokens")));
@property (readonly) KvidEmbedVectorMetric *metric __attribute__((swift_name("metric")));

/** Model name, such as "BAAI/bge-small-en-v1.5". */
@property (readonly) NSString *model __attribute__((swift_name("model")));

/** Content identity of the weights, such as "sha256:…", or a provider-specific revision. */
@property (readonly) NSString *modelDigest __attribute__((swift_name("modelDigest")));

/** Whether the embedder L2-normalizes its output. */
@property (readonly) BOOL normalized __attribute__((swift_name("normalized")));

/** Pooling applied by the embedder, such as "cls" or "mean". */
@property (readonly) NSString *pooling __attribute__((swift_name("pooling")));

/** Tokenizer identity, such as a digest of tokenizer.json. */
@property (readonly) NSString *tokenizer __attribute__((swift_name("tokenizer")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("EmbeddingSpec.Companion")))
@interface KvidEmbedEmbeddingSpecCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedEmbeddingSpecCompanion *shared __attribute__((swift_name("shared")));
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@property (readonly) int32_t MAX_DIMENSIONS __attribute__((swift_name("MAX_DIMENSIONS")));
@end


/** See [ListOptions] for the filter semantics and [QuerySyntax] for the query string. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("FindOptions")))
@interface KvidEmbedFindOptions : KvidEmbedBase
- (instancetype)initWithLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor syntax:(KvidEmbedQuerySyntax *)syntax match:(KvidEmbedMatchMode *)match prefixLastTerm:(BOOL)prefixLastTerm sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("init(limit:cursor:syntax:match:prefixLastTerm:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedFindOptions *)doCopyLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor syntax:(KvidEmbedQuerySyntax *)syntax match:(KvidEmbedMatchMode *)match prefixLastTerm:(BOOL)prefixLastTerm sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("doCopy(limit:cursor:syntax:match:prefixLastTerm:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)")));

/** See [ListOptions] for the filter semantics and [QuerySyntax] for the query string. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** See [ListOptions] for the filter semantics and [QuerySyntax] for the query string. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** See [ListOptions] for the filter semantics and [QuerySyntax] for the query string. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString * _Nullable cursor __attribute__((swift_name("cursor")));
@property (readonly) int32_t limit __attribute__((swift_name("limit")));

/** [QuerySyntax.PLAIN] only; ignored for [QuerySyntax.FTS5]. */
@property (readonly) KvidEmbedMatchMode *match __attribute__((swift_name("match")));

/**
 * [QuerySyntax.PLAIN] only: the last searchable piece also matches words that start with it, so
 * `budget pla` finds "budget planning". For search while typing. Off by default: every piece
 * matches whole words. Ignored for [QuerySyntax.FTS5], which has its own `*` prefix syntax.
 */
@property (readonly) BOOL prefixLastTerm __attribute__((swift_name("prefixLastTerm")));
@property (readonly) KvidEmbedLong * _Nullable sinceEventTimeMs __attribute__((swift_name("sinceEventTimeMs")));
@property (readonly) KvidEmbedQuerySyntax *syntax __attribute__((swift_name("syntax")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) KvidEmbedLong * _Nullable untilEventTimeMs __attribute__((swift_name("untilEventTimeMs")));
@property (readonly) NSString * _Nullable uriPrefix __attribute__((swift_name("uriPrefix")));
@end


/** Little-endian float32 encoding for vectors stored as BLOBs (contract, section 8). Raw bits are preserved. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Float32Blob")))
@interface KvidEmbedFloat32Blob : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));

/** Little-endian float32 encoding for vectors stored as BLOBs (contract, section 8). Raw bits are preserved. */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)float32Blob __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedFloat32Blob *shared __attribute__((swift_name("shared")));
- (KvidEmbedKotlinFloatArray *)decodeBytes:(KvidEmbedKotlinByteArray *)bytes __attribute__((swift_name("decode(bytes:)")));
- (KvidEmbedKotlinByteArray *)encodeValues:(KvidEmbedKotlinFloatArray *)values __attribute__((swift_name("encode(values:)")));
@end


/**
 * Reciprocal rank fusion for [Kvid.findHybrid]: a document's score is the sum over the lexical and
 * semantic rankings of `weight / (k + rank)`, with 1-based ranks among each ranking's top [candidates].
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("FusionOptions")))
@interface KvidEmbedFusionOptions : KvidEmbedBase
- (instancetype)initWithK:(int32_t)k candidates:(int32_t)candidates lexicalWeight:(double)lexicalWeight semanticWeight:(double)semanticWeight __attribute__((swift_name("init(k:candidates:lexicalWeight:semanticWeight:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedFusionOptions *)doCopyK:(int32_t)k candidates:(int32_t)candidates lexicalWeight:(double)lexicalWeight semanticWeight:(double)semanticWeight __attribute__((swift_name("doCopy(k:candidates:lexicalWeight:semanticWeight:)")));

/**
 * Reciprocal rank fusion for [Kvid.findHybrid]: a document's score is the sum over the lexical and
 * semantic rankings of `weight / (k + rank)`, with 1-based ranks among each ranking's top [candidates].
 */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/**
 * Reciprocal rank fusion for [Kvid.findHybrid]: a document's score is the sum over the lexical and
 * semantic rankings of `weight / (k + rank)`, with 1-based ranks among each ranking's top [candidates].
 */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/**
 * Reciprocal rank fusion for [Kvid.findHybrid]: a document's score is the sum over the lexical and
 * semantic rankings of `weight / (k + rank)`, with 1-based ranks among each ranking's top [candidates].
 */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t candidates __attribute__((swift_name("candidates")));
@property (readonly) int32_t k __attribute__((swift_name("k")));
@property (readonly) double lexicalWeight __attribute__((swift_name("lexicalWeight")));
@property (readonly) double semanticWeight __attribute__((swift_name("semanticWeight")));
@end


/** A full-text hit over current live versions. [score] is higher-is-better (negated SQLite bm25). */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Hit")))
@interface KvidEmbedHit : KvidEmbedBase
- (instancetype)initWithDocument:(KvidEmbedDocument *)document score:(double)score snippet:(NSString * _Nullable)snippet __attribute__((swift_name("init(document:score:snippet:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedHit *)doCopyDocument:(KvidEmbedDocument *)document score:(double)score snippet:(NSString * _Nullable)snippet __attribute__((swift_name("doCopy(document:score:snippet:)")));

/** A full-text hit over current live versions. [score] is higher-is-better (negated SQLite bm25). */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** A full-text hit over current live versions. [score] is higher-is-better (negated SQLite bm25). */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** A full-text hit over current live versions. [score] is higher-is-better (negated SQLite bm25). */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedDocument *document __attribute__((swift_name("document")));
@property (readonly) double score __attribute__((swift_name("score")));
@property (readonly) NSString * _Nullable snippet __attribute__((swift_name("snippet")));
@end


/**
 * A kvid document store: one SQLite file holding documents, their retained versions, and a
 * full-text index over the current live versions. See docs/PERSISTENCE_CONTRACT.md on the
 * `planning` branch for the guarantees this class implements.
 *
 * Writes outside [transaction] commit before they return. Inside a [transaction] block, operations
 * go through the [Transaction] receiver, stage work, and commit together when the block completes.
 *
 * **Lifecycle.**
 * - A process holds at most one writable handle per canonical path; a second [open] or [create] of the
 *   same path fails with [KvidException.Locked] until the first handle is closed. Read-only handles from
 *   [openReadOnly] may coexist with it. Another process can open the file too; SQLite then serializes
 *   their writes and a contended write waits up to [StoreOptions.busyTimeoutMs].
 * - Own a writable handle at a scope that outlives individual screens, such as an Android `Application`
 *   or a `ViewModel` retained across configuration changes, or the iOS app or scene delegate, and
 *   [close] it when that owner is destroyed. Use [use] for scoped work such as tools and tests.
 * - Operations on one handle are serialized and safe to call from any coroutine. A [Transaction]
 *   receiver belongs to the coroutine that started the block; it must not escape the block or be used
 *   from another coroutine.
 * - Process death needs no special handling for data safety: committed transactions are durable, and
 *   SQLite rolls back an interrupted transaction on the next open, which also runs a quick integrity
 *   check because the store was not closed cleanly.
 * - [close] waits for running operations, cannot be cancelled once called, and is idempotent. Every
 *   other call on a closed handle fails with [KvidException.Closed].
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Kvid")))
@interface KvidEmbedKvid : KvidEmbedBase
@property (class, readonly, getter=companion) KvidEmbedKvidCompanion *companion __attribute__((swift_name("companion")));

/**
 * Serialises with running operations, waits for an active transaction, marks a clean close, and
 * releases resources. Not cancellable once called, so a cancelled owner cannot leave the handle open
 * and its path reserved; idempotent.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)closeWithCompletionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("close(completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)deleteId:(NSString *)id completionHandler:(void (^)(KvidEmbedLong * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("delete(id:completionHandler:)")));

/** The spec recorded with the store's vectors, or null before any vector was indexed.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)embeddingSpecWithCompletionHandler:(void (^)(KvidEmbedEmbeddingSpec * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("embeddingSpec(completionHandler:)")));

/** Exports every retained version as JSON Lines, oldest first, for inspection and recovery.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)exportJsonLinesDestination:(NSString *)destination completionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("exportJsonLines(destination:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)findQuery:(NSString *)query options:(KvidEmbedFindOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedHit *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("find(query:options:completionHandler:)")));

/**
 * Hybrid search: reciprocal rank fusion of [find]'s lexical ranking and [findSimilar]'s vector
 * ranking, each over its top [FusionOptions.candidates], with [options]' query syntax and filters
 * applied to both. [Hit.score] is the fused score and [Hit.snippet] comes from the lexical match when
 * there is one. Until the store has vectors, results follow the lexical ranking alone.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)findHybridQuery:(NSString *)query embedder:(id<KvidEmbedEmbedder>)embedder options:(KvidEmbedFindOptions *)options fusion:(KvidEmbedFusionOptions *)fusion completionHandler:(void (^)(KvidEmbedPage<KvidEmbedHit *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("findHybrid(query:embedder:options:fusion:completionHandler:)")));

/** As [findSimilar] with a query vector the caller already has, produced by a model with [spec].
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)findSimilarVector:(KvidEmbedKotlinFloatArray *)vector spec:(KvidEmbedEmbeddingSpec *)spec options:(KvidEmbedSimilarOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedHit *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("findSimilar(vector:spec:options:completionHandler:)")));

/**
 * Exact nearest-neighbour search over live embedded documents: the query is embedded with [embedder]
 * and compared with every stored vector passing the filters, best first, ties by newer version.
 * Returns an empty page while the store has no vectors; raises [KvidException.EmbeddingMismatch] if
 * the embedder's spec differs from the recorded one. [Hit.snippet] is null.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)findSimilarQuery:(NSString *)query embedder:(id<KvidEmbedEmbedder>)embedder options:(KvidEmbedSimilarOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedHit *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("findSimilar(query:embedder:options:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getId:(NSString *)id asOfSeq:(KvidEmbedLong * _Nullable)asOfSeq completionHandler:(void (^)(KvidEmbedDocument * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("get(id:asOfSeq:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)historyId:(NSString *)id completionHandler:(void (^)(NSArray<KvidEmbedVersion *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("history(id:completionHandler:)")));

/**
 * Imports the live current versions from a JSON Lines export as new documents, keeping their ids,
 * event times, titles, metadata, uris and tags. Superseded and tombstoned versions are skipped.
 * Returns the number of documents created. Everything is imported in one transaction.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)importJsonLinesSource:(NSString *)source completionHandler:(void (^)(KvidEmbedInt * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("importJsonLines(source:completionHandler:)")));

/**
 * Embeds live documents that have no vector yet, in batches of [batchSize], until none remain or
 * [maxDocuments] were embedded. The text of a version is its title, a blank line and its body.
 *
 * The embedder runs outside the store lock, so reads and writes continue meanwhile; each batch is
 * then written in its own short transaction, skipping versions that were superseded or deleted while
 * it was embedding. The first batch records the embedder's spec; a different spec raises
 * [KvidException.EmbeddingMismatch] before anything is written. Vectors are derived data: deleting
 * them never loses documents, and lexical search never depends on them.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)indexVectorsEmbedder:(id<KvidEmbedEmbedder>)embedder batchSize:(int32_t)batchSize maxDocuments:(int32_t)maxDocuments completionHandler:(void (^)(KvidEmbedVectorIndexReport * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("indexVectors(embedder:batchSize:maxDocuments:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)listOptions:(KvidEmbedListOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedDocument *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("list(options:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)putText:(NSString *)text options:(KvidEmbedPutOptions *)options completionHandler:(void (^)(NSString * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("put(text:options:completionHandler:)")));

/** Rebuilds the current-version projection and its full-text index from the authoritative versions.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)rebuildIndexWithCompletionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("rebuildIndex(completionHandler:)")));

/** Deletes every vector and the recorded spec, so a different embedding model can be indexed.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)resetVectorsWithCompletionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("resetVectors(completionHandler:)")));

/**
 * Writes a consistent single-file copy of the committed state to [destination], which must not exist.
 * The copy is produced through a fresh read-only connection into a temporary file next to the
 * destination, validated, synced, and then atomically renamed into place (contract, section 2).
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)snapshotDestination:(NSString *)destination completionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("snapshot(destination:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)statsWithCompletionHandler:(void (^)(KvidEmbedStoreStats_ * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("stats(completionHandler:)")));

/** Tags of live current versions, most used first, ties by tag; at most [limit], capped by [Limits.pageSize].
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)tagCountsLimit:(int32_t)limit completionHandler:(void (^)(NSArray<KvidEmbedTagCount *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("tagCounts(limit:completionHandler:)")));

/**
 * Runs [block] in one write transaction. Normal completion commits; any exception, including
 * cancellation, rolls back and propagates. The receiver must not escape the block or be shared
 * with other coroutines. Nested [Transaction.transaction] calls use savepoints.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)transactionBlock:(id<KvidEmbedKotlinSuspendFunction1>)block completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("transaction(block:completionHandler:)")));

/** Creates a new version with exactly the supplied fields; nothing is inherited from the previous version.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)updateId:(NSString *)id text:(NSString *)text options:(KvidEmbedPutOptions *)options completionHandler:(void (^)(KvidEmbedLong * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("update(id:text:options:completionHandler:)")));

/**
 * Applies [retention] transactionally, then shrinks the file with `VACUUM`. With [Retention.KEEP_LATEST]
 * superseded versions are removed, the history floor rises to the current commit sequence, and all
 * cursors expire. A failure during the physical shrink does not undo committed retention.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)vacuumRetention:(KvidEmbedRetention *)retention completionHandler:(void (^)(NSError * _Nullable))completionHandler __attribute__((swift_name("vacuum(retention:completionHandler:)")));

/** The recorded spec and how many live documents have, or still lack, a vector.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)vectorStatusWithCompletionHandler:(void (^)(KvidEmbedVectorStatus * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("vectorStatus(completionHandler:)")));

/** Full integrity and invariant check (contract, section 4).
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)verifyWithCompletionHandler:(void (^)(KvidEmbedVerifyReport * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("verify(completionHandler:)")));

/** Canonical path of the store file. */
@property (readonly) NSString *path __attribute__((swift_name("path")));
@property (readonly) BOOL readOnly __attribute__((swift_name("readOnly")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Kvid.Companion")))
@interface KvidEmbedKvidCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedKvidCompanion *shared __attribute__((swift_name("shared")));

/** Creates a new store. Fails with [KvidException.AlreadyExists] if the path exists.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)createPath:(NSString *)path options:(KvidEmbedStoreOptions *)options completionHandler:(void (^)(KvidEmbedKvid * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("create(path:options:completionHandler:)")));

/** Opens an existing store for reading and writing. One writable handle per path per process.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)openPath:(NSString *)path options:(KvidEmbedStoreOptions *)options completionHandler:(void (^)(KvidEmbedKvid * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("open(path:options:completionHandler:)")));

/** Opens a store read-only. Sees committed state only; writes raise [KvidException.ReadOnly].
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)openReadOnlyPath:(NSString *)path options:(KvidEmbedStoreOptions *)options completionHandler:(void (^)(KvidEmbedKvid * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("openReadOnly(path:options:completionHandler:)")));

/** Largest [indexVectors] batch. */
@property (readonly) int32_t MAX_EMBED_BATCH __attribute__((swift_name("MAX_EMBED_BATCH")));
@end

__attribute__((swift_name("KotlinThrowable")))
@interface KvidEmbedKotlinThrowable : KvidEmbedBase
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));

/**
 * @note annotations
 *   kotlin.experimental.ExperimentalNativeApi
*/
- (KvidEmbedKotlinArray<NSString *> *)getStackTrace __attribute__((swift_name("getStackTrace()")));
- (void)printStackTrace __attribute__((swift_name("printStackTrace()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) KvidEmbedKotlinThrowable * _Nullable cause __attribute__((swift_name("cause")));
@property (readonly) NSString * _Nullable message __attribute__((swift_name("message")));
- (NSError *)asError __attribute__((swift_name("asError()")));
@end

__attribute__((swift_name("KotlinException")))
@interface KvidEmbedKotlinException : KvidEmbedKotlinThrowable
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end

__attribute__((swift_name("KotlinRuntimeException")))
@interface KvidEmbedKotlinRuntimeException : KvidEmbedKotlinException
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/**
 * Failures of the kvid document store. Every subclass carries a stable [code] string for logging and
 * for non-Kotlin consumers. Causes are preserved. `CancellationException` is never wrapped.
 */
__attribute__((swift_name("KvidException")))
@interface KvidEmbedKvidException : KvidEmbedKotlinRuntimeException
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
+ (instancetype)new __attribute__((unavailable));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (readonly) NSString *code __attribute__((swift_name("code")));
@end


/** A file or document that must not exist already does. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.AlreadyExists")))
@interface KvidEmbedKvidExceptionAlreadyExists : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** The store or session has been closed. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.Closed")))
@interface KvidEmbedKvidExceptionClosed : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** A recognised store whose contents fail integrity or invariant checks. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.Corrupt")))
@interface KvidEmbedKvidExceptionCorrupt : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** The cursor was issued before a write or compaction and is no longer valid. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.CursorExpired")))
@interface KvidEmbedKvidExceptionCursorExpired : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** The underlying storage reported that the device is full. The transaction was rolled back. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.DiskFull")))
@interface KvidEmbedKvidExceptionDiskFull : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** An embedder's spec differs from the one recorded with the store's vectors; nothing was written. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.EmbeddingMismatch")))
@interface KvidEmbedKvidExceptionEmbeddingMismatch : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message recorded:(KvidEmbedEmbeddingSpec * _Nullable)recorded provided:(KvidEmbedEmbeddingSpec *)provided __attribute__((swift_name("init(message:recorded:provided:)"))) __attribute__((objc_designated_initializer));
@property (readonly) KvidEmbedEmbeddingSpec *provided __attribute__((swift_name("provided")));
@property (readonly) KvidEmbedEmbeddingSpec * _Nullable recorded __attribute__((swift_name("recorded")));
@end


/** The requested as-of sequence is below the store's history floor. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.HistoryUnavailable")))
@interface KvidEmbedKvidExceptionHistoryUnavailable : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** A [QuerySyntax.FTS5] expression the full-text engine rejected. [QuerySyntax.PLAIN] queries never raise this. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.InvalidQuery")))
@interface KvidEmbedKvidExceptionInvalidQuery : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** A vector has the wrong number of dimensions or a non-finite value. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.InvalidVector")))
@interface KvidEmbedKvidExceptionInvalidVector : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** An I/O or sync failure, or any storage failure kvid does not classify more precisely. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.Io")))
@interface KvidEmbedKvidExceptionIo : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** Input exceeds a configured bound. Raised before anything is written. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.LimitExceeded")))
@interface KvidEmbedKvidExceptionLimitExceeded : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** Another handle holds the write lock, or the same path is already open for writing in this process. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.Locked")))
@interface KvidEmbedKvidExceptionLocked : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** The file is not a kvid store (not SQLite, or SQLite without kvid's application id and metadata). */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.NotAStore")))
@interface KvidEmbedKvidExceptionNotAStore : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** The document does not exist (or is deleted, for operations that need a live document). */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.NotFound")))
@interface KvidEmbedKvidExceptionNotFound : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** A write was attempted through a read-only handle. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.ReadOnly")))
@interface KvidEmbedKvidExceptionReadOnly : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/** The store's format version is newer than this library supports. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.UnsupportedFormat")))
@interface KvidEmbedKvidExceptionUnsupportedFormat : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message fileMajor:(int32_t)fileMajor fileMinor:(int32_t)fileMinor __attribute__((swift_name("init(message:fileMajor:fileMinor:)"))) __attribute__((objc_designated_initializer));
@property (readonly) int32_t fileMajor __attribute__((swift_name("fileMajor")));
@property (readonly) int32_t fileMinor __attribute__((swift_name("fileMinor")));
@end


/** The API was used outside its contract (reentry, session escaping its scope, bad argument). */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KvidException.Usage")))
@interface KvidEmbedKvidExceptionUsage : KvidEmbedKvidException
- (instancetype)initWithMessage:(NSString *)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
@end


/** Hard caps protect the library; configured limits may only tighten them. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Limits")))
@interface KvidEmbedLimits : KvidEmbedBase
- (instancetype)initWithBodyBytes:(int32_t)bodyBytes metadataBytes:(int32_t)metadataBytes titleBytes:(int32_t)titleBytes tagsPerVersion:(int32_t)tagsPerVersion tagCodePoints:(int32_t)tagCodePoints uriBytes:(int32_t)uriBytes queryBytes:(int32_t)queryBytes pageSize:(int32_t)pageSize __attribute__((swift_name("init(bodyBytes:metadataBytes:titleBytes:tagsPerVersion:tagCodePoints:uriBytes:queryBytes:pageSize:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedLimitsCompanion *companion __attribute__((swift_name("companion")));
- (KvidEmbedLimits *)doCopyBodyBytes:(int32_t)bodyBytes metadataBytes:(int32_t)metadataBytes titleBytes:(int32_t)titleBytes tagsPerVersion:(int32_t)tagsPerVersion tagCodePoints:(int32_t)tagCodePoints uriBytes:(int32_t)uriBytes queryBytes:(int32_t)queryBytes pageSize:(int32_t)pageSize __attribute__((swift_name("doCopy(bodyBytes:metadataBytes:titleBytes:tagsPerVersion:tagCodePoints:uriBytes:queryBytes:pageSize:)")));

/** Hard caps protect the library; configured limits may only tighten them. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** Hard caps protect the library; configured limits may only tighten them. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** Hard caps protect the library; configured limits may only tighten them. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t bodyBytes __attribute__((swift_name("bodyBytes")));
@property (readonly) int32_t metadataBytes __attribute__((swift_name("metadataBytes")));
@property (readonly) int32_t pageSize __attribute__((swift_name("pageSize")));
@property (readonly) int32_t queryBytes __attribute__((swift_name("queryBytes")));
@property (readonly) int32_t tagCodePoints __attribute__((swift_name("tagCodePoints")));
@property (readonly) int32_t tagsPerVersion __attribute__((swift_name("tagsPerVersion")));
@property (readonly) int32_t titleBytes __attribute__((swift_name("titleBytes")));
@property (readonly) int32_t uriBytes __attribute__((swift_name("uriBytes")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Limits.Companion")))
@interface KvidEmbedLimitsCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedLimitsCompanion *shared __attribute__((swift_name("shared")));
@property (readonly) int32_t MAX_BODY_BYTES __attribute__((swift_name("MAX_BODY_BYTES")));
@property (readonly) int32_t MAX_METADATA_BYTES __attribute__((swift_name("MAX_METADATA_BYTES")));
@property (readonly) int32_t MAX_PAGE_SIZE __attribute__((swift_name("MAX_PAGE_SIZE")));
@property (readonly) int32_t MAX_QUERY_BYTES __attribute__((swift_name("MAX_QUERY_BYTES")));

/** UTF-8 budget for the serialized query and filters used by pagination. */
@property (readonly) int32_t MAX_QUERY_IDENTITY_BYTES __attribute__((swift_name("MAX_QUERY_IDENTITY_BYTES")));

/** Distinct pieces a [QuerySyntax.PLAIN] query may contain. */
@property (readonly) int32_t MAX_QUERY_TERMS __attribute__((swift_name("MAX_QUERY_TERMS")));
@property (readonly) int32_t MAX_TAGS __attribute__((swift_name("MAX_TAGS")));
@property (readonly) int32_t MAX_TAG_CODE_POINTS __attribute__((swift_name("MAX_TAG_CODE_POINTS")));
@property (readonly) int32_t MAX_TITLE_BYTES __attribute__((swift_name("MAX_TITLE_BYTES")));
@property (readonly) int32_t MAX_URI_BYTES __attribute__((swift_name("MAX_URI_BYTES")));
@end


/**
 * Filters shared by [ListOptions] and [FindOptions] combine with AND: a document qualifies only when it
 * satisfies every supplied filter. [tags] requires every listed tag on the current version. [uriPrefix]
 * compares the stored uri's leading characters exactly (case-sensitive, no normalization); an empty
 * prefix selects every document that has a uri.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("ListOptions")))
@interface KvidEmbedListOptions : KvidEmbedBase
- (instancetype)initWithLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("init(limit:cursor:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedListOptions *)doCopyLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("doCopy(limit:cursor:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)")));

/**
 * Filters shared by [ListOptions] and [FindOptions] combine with AND: a document qualifies only when it
 * satisfies every supplied filter. [tags] requires every listed tag on the current version. [uriPrefix]
 * compares the stored uri's leading characters exactly (case-sensitive, no normalization); an empty
 * prefix selects every document that has a uri.
 */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/**
 * Filters shared by [ListOptions] and [FindOptions] combine with AND: a document qualifies only when it
 * satisfies every supplied filter. [tags] requires every listed tag on the current version. [uriPrefix]
 * compares the stored uri's leading characters exactly (case-sensitive, no normalization); an empty
 * prefix selects every document that has a uri.
 */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/**
 * Filters shared by [ListOptions] and [FindOptions] combine with AND: a document qualifies only when it
 * satisfies every supplied filter. [tags] requires every listed tag on the current version. [uriPrefix]
 * compares the stored uri's leading characters exactly (case-sensitive, no normalization); an empty
 * prefix selects every document that has a uri.
 */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString * _Nullable cursor __attribute__((swift_name("cursor")));
@property (readonly) int32_t limit __attribute__((swift_name("limit")));
@property (readonly) KvidEmbedLong * _Nullable sinceEventTimeMs __attribute__((swift_name("sinceEventTimeMs")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) KvidEmbedLong * _Nullable untilEventTimeMs __attribute__((swift_name("untilEventTimeMs")));
@property (readonly) NSString * _Nullable uriPrefix __attribute__((swift_name("uriPrefix")));
@end


/** For [QuerySyntax.PLAIN]: whether a document must contain every piece or any piece of the query. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("MatchMode")))
@interface KvidEmbedMatchMode : KvidEmbedKotlinEnum<KvidEmbedMatchMode *>
+ (instancetype)alloc __attribute__((unavailable));

/** For [QuerySyntax.PLAIN]: whether a document must contain every piece or any piece of the query. */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedMatchMode *all __attribute__((swift_name("all")));
@property (class, readonly) KvidEmbedMatchMode *any __attribute__((swift_name("any")));
+ (KvidEmbedKotlinArray<KvidEmbedMatchMode *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedMatchMode *> *entries __attribute__((swift_name("entries")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Page")))
@interface KvidEmbedPage<T> : KvidEmbedBase
- (instancetype)initWithItems:(NSArray<id> *)items nextCursor:(NSString * _Nullable)nextCursor __attribute__((swift_name("init(items:nextCursor:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedPage<T> *)doCopyItems:(NSArray<id> *)items nextCursor:(NSString * _Nullable)nextCursor __attribute__((swift_name("doCopy(items:nextCursor:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSArray<id> *items __attribute__((swift_name("items")));
@property (readonly) NSString * _Nullable nextCursor __attribute__((swift_name("nextCursor")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("PutOptions")))
@interface KvidEmbedPutOptions : KvidEmbedBase
- (instancetype)initWithTitle:(NSString * _Nullable)title metadata:(NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable)metadata uri:(NSString * _Nullable)uri tags:(NSArray<NSString *> *)tags eventTimeMs:(KvidEmbedLong * _Nullable)eventTimeMs documentId:(NSString * _Nullable)documentId __attribute__((swift_name("init(title:metadata:uri:tags:eventTimeMs:documentId:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedPutOptions *)doCopyTitle:(NSString * _Nullable)title metadata:(NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable)metadata uri:(NSString * _Nullable)uri tags:(NSArray<NSString *> *)tags eventTimeMs:(KvidEmbedLong * _Nullable)eventTimeMs documentId:(NSString * _Nullable)documentId __attribute__((swift_name("doCopy(title:metadata:uri:tags:eventTimeMs:documentId:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));

/** Caller-supplied id; must be unique in the store. Only honoured by `put`. */
@property (readonly) NSString * _Nullable documentId __attribute__((swift_name("documentId")));

/** Application event time in epoch milliseconds; defaults to the wall clock at put time. */
@property (readonly) KvidEmbedLong * _Nullable eventTimeMs __attribute__((swift_name("eventTimeMs")));
@property (readonly) NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable metadata __attribute__((swift_name("metadata")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) NSString * _Nullable title __attribute__((swift_name("title")));
@property (readonly) NSString * _Nullable uri __attribute__((swift_name("uri")));
@end


/** How [Kvid.find] interprets its query string (persistence contract, section 7). */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("QuerySyntax")))
@interface KvidEmbedQuerySyntax : KvidEmbedKotlinEnum<KvidEmbedQuerySyntax *>
+ (instancetype)alloc __attribute__((unavailable));

/** How [Kvid.find] interprets its query string (persistence contract, section 7). */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedQuerySyntax *plain __attribute__((swift_name("plain")));
@property (class, readonly) KvidEmbedQuerySyntax *fts5 __attribute__((swift_name("fts5")));
+ (KvidEmbedKotlinArray<KvidEmbedQuerySyntax *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedQuerySyntax *> *entries __attribute__((swift_name("entries")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Retention")))
@interface KvidEmbedRetention : KvidEmbedKotlinEnum<KvidEmbedRetention *>
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedRetention *keepAll __attribute__((swift_name("keepAll")));
@property (class, readonly) KvidEmbedRetention *keepLatest __attribute__((swift_name("keepLatest")));
+ (KvidEmbedKotlinArray<KvidEmbedRetention *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedRetention *> *entries __attribute__((swift_name("entries")));
@end


/** Options for [Kvid.findSimilar]; filters behave exactly as in [ListOptions]. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("SimilarOptions")))
@interface KvidEmbedSimilarOptions : KvidEmbedBase
- (instancetype)initWithLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("init(limit:cursor:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedSimilarOptions *)doCopyLimit:(int32_t)limit cursor:(NSString * _Nullable)cursor sinceEventTimeMs:(KvidEmbedLong * _Nullable)sinceEventTimeMs untilEventTimeMs:(KvidEmbedLong * _Nullable)untilEventTimeMs tags:(NSArray<NSString *> *)tags uriPrefix:(NSString * _Nullable)uriPrefix __attribute__((swift_name("doCopy(limit:cursor:sinceEventTimeMs:untilEventTimeMs:tags:uriPrefix:)")));

/** Options for [Kvid.findSimilar]; filters behave exactly as in [ListOptions]. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** Options for [Kvid.findSimilar]; filters behave exactly as in [ListOptions]. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** Options for [Kvid.findSimilar]; filters behave exactly as in [ListOptions]. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString * _Nullable cursor __attribute__((swift_name("cursor")));
@property (readonly) int32_t limit __attribute__((swift_name("limit")));
@property (readonly) KvidEmbedLong * _Nullable sinceEventTimeMs __attribute__((swift_name("sinceEventTimeMs")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) KvidEmbedLong * _Nullable untilEventTimeMs __attribute__((swift_name("untilEventTimeMs")));
@property (readonly) NSString * _Nullable uriPrefix __attribute__((swift_name("uriPrefix")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("StoreOptions")))
@interface KvidEmbedStoreOptions : KvidEmbedBase
- (instancetype)initWithUniqueUri:(BOOL)uniqueUri busyTimeoutMs:(int32_t)busyTimeoutMs limits:(KvidEmbedLimits *)limits __attribute__((swift_name("init(uniqueUri:busyTimeoutMs:limits:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedStoreOptions *)doCopyUniqueUri:(BOOL)uniqueUri busyTimeoutMs:(int32_t)busyTimeoutMs limits:(KvidEmbedLimits *)limits __attribute__((swift_name("doCopy(uniqueUri:busyTimeoutMs:limits:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t busyTimeoutMs __attribute__((swift_name("busyTimeoutMs")));
@property (readonly) KvidEmbedLimits *limits __attribute__((swift_name("limits")));

/** Store-wide schema option fixed at create time: `uri` values of live documents must be unique. */
@property (readonly) BOOL uniqueUri __attribute__((swift_name("uniqueUri")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("StoreStats_")))
@interface KvidEmbedStoreStats_ : KvidEmbedBase
- (instancetype)initWithDocuments:(int64_t)documents liveDocuments:(int64_t)liveDocuments versions:(int64_t)versions commitSeq:(int64_t)commitSeq historyFloorSeq:(int64_t)historyFloorSeq fileBytes:(int64_t)fileBytes formatMajor:(int32_t)formatMajor formatMinor:(int32_t)formatMinor __attribute__((swift_name("init(documents:liveDocuments:versions:commitSeq:historyFloorSeq:fileBytes:formatMajor:formatMinor:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedStoreStats_ *)doCopyDocuments:(int64_t)documents liveDocuments:(int64_t)liveDocuments versions:(int64_t)versions commitSeq:(int64_t)commitSeq historyFloorSeq:(int64_t)historyFloorSeq fileBytes:(int64_t)fileBytes formatMajor:(int32_t)formatMajor formatMinor:(int32_t)formatMinor __attribute__((swift_name("doCopy(documents:liveDocuments:versions:commitSeq:historyFloorSeq:fileBytes:formatMajor:formatMinor:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int64_t commitSeq __attribute__((swift_name("commitSeq")));
@property (readonly) int64_t documents __attribute__((swift_name("documents")));
@property (readonly) int64_t fileBytes __attribute__((swift_name("fileBytes")));
@property (readonly) int32_t formatMajor __attribute__((swift_name("formatMajor")));
@property (readonly) int32_t formatMinor __attribute__((swift_name("formatMinor")));
@property (readonly) int64_t historyFloorSeq __attribute__((swift_name("historyFloorSeq")));
@property (readonly) int64_t liveDocuments __attribute__((swift_name("liveDocuments")));
@property (readonly) int64_t versions __attribute__((swift_name("versions")));
@end


/** A tag and the number of live documents whose current version carries it. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("TagCount")))
@interface KvidEmbedTagCount : KvidEmbedBase
- (instancetype)initWithTag:(NSString *)tag documents:(int64_t)documents __attribute__((swift_name("init(tag:documents:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedTagCount *)doCopyTag:(NSString *)tag documents:(int64_t)documents __attribute__((swift_name("doCopy(tag:documents:)")));

/** A tag and the number of live documents whose current version carries it. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** A tag and the number of live documents whose current version carries it. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** A tag and the number of live documents whose current version carries it. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int64_t documents __attribute__((swift_name("documents")));
@property (readonly) NSString *tag __attribute__((swift_name("tag")));
@end


/** Operations available inside a [Kvid.transaction] block. Reads see the block's staged writes. */
__attribute__((swift_name("Transaction")))
@protocol KvidEmbedTransaction
@required

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)deleteId:(NSString *)id completionHandler:(void (^)(KvidEmbedLong * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("delete(id:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)findQuery:(NSString *)query options:(KvidEmbedFindOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedHit *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("find(query:options:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)getId:(NSString *)id asOfSeq:(KvidEmbedLong * _Nullable)asOfSeq completionHandler:(void (^)(KvidEmbedDocument * _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("get(id:asOfSeq:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)historyId:(NSString *)id completionHandler:(void (^)(NSArray<KvidEmbedVersion *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("history(id:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)listOptions:(KvidEmbedListOptions *)options completionHandler:(void (^)(KvidEmbedPage<KvidEmbedDocument *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("list(options:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)putText:(NSString *)text options:(KvidEmbedPutOptions *)options completionHandler:(void (^)(NSString * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("put(text:options:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)tagCountsLimit:(int32_t)limit completionHandler:(void (^)(NSArray<KvidEmbedTagCount *> * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("tagCounts(limit:completionHandler:)")));

/** Nested scope backed by a savepoint: its failure rolls back only its own work.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)transactionBlock:(id<KvidEmbedKotlinSuspendFunction1>)block completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("transaction(block:completionHandler:)")));

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)updateId:(NSString *)id text:(NSString *)text options:(KvidEmbedPutOptions *)options completionHandler:(void (^)(KvidEmbedLong * _Nullable, NSError * _Nullable))completionHandler __attribute__((swift_name("update(id:text:options:completionHandler:)")));
@end


/** Result of one [Kvid.indexVectors] call. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VectorIndexReport")))
@interface KvidEmbedVectorIndexReport : KvidEmbedBase
- (instancetype)initWithEmbedded:(int32_t)embedded pending:(int64_t)pending __attribute__((swift_name("init(embedded:pending:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVectorIndexReport *)doCopyEmbedded:(int32_t)embedded pending:(int64_t)pending __attribute__((swift_name("doCopy(embedded:pending:)")));

/** Result of one [Kvid.indexVectors] call. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** Result of one [Kvid.indexVectors] call. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** Result of one [Kvid.indexVectors] call. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t embedded __attribute__((swift_name("embedded")));
@property (readonly) int64_t pending __attribute__((swift_name("pending")));
@end


/** How stored vectors are compared. Both rank higher-is-better. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VectorMetric")))
@interface KvidEmbedVectorMetric : KvidEmbedKotlinEnum<KvidEmbedVectorMetric *>
+ (instancetype)alloc __attribute__((unavailable));

/** How stored vectors are compared. Both rank higher-is-better. */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (instancetype)initWithName:(NSString *)name ordinal:(int32_t)ordinal __attribute__((swift_name("init(name:ordinal:)"))) __attribute__((objc_designated_initializer)) __attribute__((unavailable));
@property (class, readonly) KvidEmbedVectorMetric *cosine __attribute__((swift_name("cosine")));
@property (class, readonly) KvidEmbedVectorMetric *dot __attribute__((swift_name("dot")));
+ (KvidEmbedKotlinArray<KvidEmbedVectorMetric *> *)values __attribute__((swift_name("values()")));
@property (class, readonly) NSArray<KvidEmbedVectorMetric *> *entries __attribute__((swift_name("entries")));
@end


/** The store's vector state: the recorded spec, and how many live documents have or lack a vector. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VectorStatus")))
@interface KvidEmbedVectorStatus : KvidEmbedBase
- (instancetype)initWithSpec:(KvidEmbedEmbeddingSpec * _Nullable)spec embedded:(int64_t)embedded pending:(int64_t)pending __attribute__((swift_name("init(spec:embedded:pending:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVectorStatus *)doCopySpec:(KvidEmbedEmbeddingSpec * _Nullable)spec embedded:(int64_t)embedded pending:(int64_t)pending __attribute__((swift_name("doCopy(spec:embedded:pending:)")));

/** The store's vector state: the recorded spec, and how many live documents have or lack a vector. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** The store's vector state: the recorded spec, and how many live documents have or lack a vector. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** The store's vector state: the recorded spec, and how many live documents have or lack a vector. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int64_t embedded __attribute__((swift_name("embedded")));
@property (readonly) int64_t pending __attribute__((swift_name("pending")));
@property (readonly) KvidEmbedEmbeddingSpec * _Nullable spec __attribute__((swift_name("spec")));
@end


/** [ok] covers performed checks only; inspect [unchecked] before treating verification as complete. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("VerifyReport")))
@interface KvidEmbedVerifyReport : KvidEmbedBase
- (instancetype)initWithOk:(BOOL)ok problems:(NSArray<NSString *> *)problems unchecked:(NSArray<NSString *> *)unchecked __attribute__((swift_name("init(ok:problems:unchecked:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVerifyReport *)doCopyOk:(BOOL)ok problems:(NSArray<NSString *> *)problems unchecked:(NSArray<NSString *> *)unchecked __attribute__((swift_name("doCopy(ok:problems:unchecked:)")));

/** [ok] covers performed checks only; inspect [unchecked] before treating verification as complete. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** [ok] covers performed checks only; inspect [unchecked] before treating verification as complete. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** [ok] covers performed checks only; inspect [unchecked] before treating verification as complete. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) BOOL ok __attribute__((swift_name("ok")));
@property (readonly) NSArray<NSString *> *problems __attribute__((swift_name("problems")));
@property (readonly) NSArray<NSString *> *unchecked __attribute__((swift_name("unchecked")));
@end


/** One retained version of a document, as stored. */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Version")))
@interface KvidEmbedVersion : KvidEmbedBase
- (instancetype)initWithDocumentId:(NSString *)documentId versionId:(int64_t)versionId seq:(int64_t)seq eventTimeMs:(int64_t)eventTimeMs commitTimeMs:(int64_t)commitTimeMs title:(NSString * _Nullable)title body:(NSString *)body metadata:(NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable)metadata uri:(NSString * _Nullable)uri tags:(NSArray<NSString *> *)tags tombstone:(BOOL)tombstone supersedesVersionId:(KvidEmbedLong * _Nullable)supersedesVersionId __attribute__((swift_name("init(documentId:versionId:seq:eventTimeMs:commitTimeMs:title:body:metadata:uri:tags:tombstone:supersedesVersionId:)"))) __attribute__((objc_designated_initializer));
- (KvidEmbedVersion *)doCopyDocumentId:(NSString *)documentId versionId:(int64_t)versionId seq:(int64_t)seq eventTimeMs:(int64_t)eventTimeMs commitTimeMs:(int64_t)commitTimeMs title:(NSString * _Nullable)title body:(NSString *)body metadata:(NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable)metadata uri:(NSString * _Nullable)uri tags:(NSArray<NSString *> *)tags tombstone:(BOOL)tombstone supersedesVersionId:(KvidEmbedLong * _Nullable)supersedesVersionId __attribute__((swift_name("doCopy(documentId:versionId:seq:eventTimeMs:commitTimeMs:title:body:metadata:uri:tags:tombstone:supersedesVersionId:)")));

/** One retained version of a document, as stored. */
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));

/** One retained version of a document, as stored. */
- (NSUInteger)hash __attribute__((swift_name("hash()")));

/** One retained version of a document, as stored. */
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) NSString *body __attribute__((swift_name("body")));
@property (readonly) int64_t commitTimeMs __attribute__((swift_name("commitTimeMs")));
@property (readonly) NSString *documentId __attribute__((swift_name("documentId")));
@property (readonly) int64_t eventTimeMs __attribute__((swift_name("eventTimeMs")));
@property (readonly) NSDictionary<NSString *, KvidEmbedKotlinx_serialization_jsonJsonElement *> * _Nullable metadata __attribute__((swift_name("metadata")));

/** Commit sequence of the transaction that committed this version. */
@property (readonly) int64_t seq __attribute__((swift_name("seq")));
@property (readonly) KvidEmbedLong * _Nullable supersedesVersionId __attribute__((swift_name("supersedesVersionId")));
@property (readonly) NSArray<NSString *> *tags __attribute__((swift_name("tags")));
@property (readonly) NSString * _Nullable title __attribute__((swift_name("title")));
@property (readonly) BOOL tombstone __attribute__((swift_name("tombstone")));
@property (readonly) NSString * _Nullable uri __attribute__((swift_name("uri")));
@property (readonly) int64_t versionId __attribute__((swift_name("versionId")));
@end

@interface KvidEmbedKvid (Extensions)

/**
 * Runs [block] with this store and closes it afterwards, including when [block] throws or the calling
 * coroutine is cancelled.
 *
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)useBlock:(id _Nullable (^)(KvidEmbedKvid *))block completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("use(block:completionHandler:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("IosHnswVectorIndexKt")))
@interface KvidEmbedIosHnswVectorIndexKt : KvidEmbedBase
+ (id<KvidEmbedVectorIndex>)createIosFlatIndexEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName __attribute__((swift_name("createIosFlatIndex(embedding:fileName:)")));

/**
 * Factory functions for creating the appropriate indexes for iOS
 */
+ (id<KvidEmbedVectorIndex>)createIosHnswIndexEmbedding:(id<KvidEmbedSemanticEmbedding>)embedding fileName:(NSString *)fileName maxM:(int32_t)maxM efConstruction:(int32_t)efConstruction __attribute__((swift_name("createIosHnswIndex(embedding:fileName:maxM:efConstruction:)")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinByteArray")))
@interface KvidEmbedKotlinByteArray : KvidEmbedBase
+ (instancetype)arrayWithSize:(int32_t)size __attribute__((swift_name("init(size:)")));
+ (instancetype)arrayWithSize:(int32_t)size init:(KvidEmbedByte *(^)(KvidEmbedInt *))init __attribute__((swift_name("init(size:init:)")));
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (int8_t)getIndex:(int32_t)index __attribute__((swift_name("get(index:)")));
- (KvidEmbedKotlinByteIterator *)iterator __attribute__((swift_name("iterator()")));
- (void)setIndex:(int32_t)index value:(int8_t)value __attribute__((swift_name("set(index:value:)")));
@property (readonly) int32_t size __attribute__((swift_name("size")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinEnumCompanion")))
@interface KvidEmbedKotlinEnumCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedKotlinEnumCompanion *shared __attribute__((swift_name("shared")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinArray")))
@interface KvidEmbedKotlinArray<T> : KvidEmbedBase
+ (instancetype)arrayWithSize:(int32_t)size init:(T _Nullable (^)(KvidEmbedInt *))init __attribute__((swift_name("init(size:init:)")));
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (T _Nullable)getIndex:(int32_t)index __attribute__((swift_name("get(index:)")));
- (id<KvidEmbedKotlinIterator>)iterator __attribute__((swift_name("iterator()")));
- (void)setIndex:(int32_t)index value:(T _Nullable)value __attribute__((swift_name("set(index:value:)")));
@property (readonly) int32_t size __attribute__((swift_name("size")));
@end

__attribute__((swift_name("KotlinIllegalStateException")))
@interface KvidEmbedKotlinIllegalStateException : KvidEmbedKotlinRuntimeException
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end


/**
 * @note annotations
 *   kotlin.SinceKotlin(version="1.4")
*/
__attribute__((swift_name("KotlinCancellationException")))
@interface KvidEmbedKotlinCancellationException : KvidEmbedKotlinIllegalStateException
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (instancetype)initWithMessage:(NSString * _Nullable)message __attribute__((swift_name("init(message:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithCause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(cause:)"))) __attribute__((objc_designated_initializer));
- (instancetype)initWithMessage:(NSString * _Nullable)message cause:(KvidEmbedKotlinThrowable * _Nullable)cause __attribute__((swift_name("init(message:cause:)"))) __attribute__((objc_designated_initializer));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinFloatArray")))
@interface KvidEmbedKotlinFloatArray : KvidEmbedBase
+ (instancetype)arrayWithSize:(int32_t)size __attribute__((swift_name("init(size:)")));
+ (instancetype)arrayWithSize:(int32_t)size init:(KvidEmbedFloat *(^)(KvidEmbedInt *))init __attribute__((swift_name("init(size:init:)")));
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (float)getIndex:(int32_t)index __attribute__((swift_name("get(index:)")));
- (KvidEmbedKotlinFloatIterator *)iterator __attribute__((swift_name("iterator()")));
- (void)setIndex:(int32_t)index value:(float)value __attribute__((swift_name("set(index:value:)")));
@property (readonly) int32_t size __attribute__((swift_name("size")));
@end


/**
 * Encoder is a core serialization primitive that encapsulates the knowledge of the underlying
 * format and its storage, exposing only structural methods to the serializer, making it completely
 * format-agnostic. Serialization process transforms a single value into the sequence of its
 * primitive elements, also called its serial form, while encoding transforms these primitive elements into an actual
 * format representation: JSON string, ProtoBuf ByteArray, in-memory map representation etc.
 *
 * Encoder provides high-level API that operates with basic primitive types, collections
 * and nested structures. Internally, encoder represents output storage and operates with its state
 * and lower level format-specific details.
 *
 * To be more specific, serialization transforms a value into a sequence of "here is an int, here is
 * a double, here a list of strings and here is another object that is a nested int", while encoding
 * transforms this sequence into a format-specific commands such as "insert opening curly bracket
 * for a nested object start, insert a name of the value, and the value separated with colon for an int etc."
 *
 * The symmetric interface for the deserialization process is [Decoder].
 *
 * ### Serialization. Primitives
 *
 * If a class is represented as a single [primitive][PrimitiveKind] value in its serialized form,
 * then one of the `encode*` methods (e.g. [encodeInt]) can be used directly.
 *
 * ### Serialization. Structured types.
 *
 * If a class is represented as a structure or has multiple values in its serialized form,
 * `encode*` methods are not that helpful, because they do not allow working with collection types or establish structure boundaries.
 * All these capabilities are delegated to the [CompositeEncoder] interface with a more specific API surface.
 * To denote a structure start, [beginStructure] should be used.
 * ```
 * // Denote the structure start,
 * val composite = encoder.beginStructure(descriptor)
 * // Encoding all elements within the structure using 'composite'
 * ...
 * // Denote the structure end
 * composite.endStructure(descriptor)
 * ```
 *
 * E.g. if the encoder belongs to JSON format, then [beginStructure] will write an opening bracket
 * (`{` or `[`, depending on the descriptor kind), returning the [CompositeEncoder] that is aware of colon separator,
 * that should be appended between each key-value pair, whilst [CompositeEncoder.endStructure] will write a closing bracket.
 *
 * ### Exception guarantees
 *
 * For the regular exceptions, such as invalid input, conflicting serial names,
 * [SerializationException] can be thrown by any encoder methods.
 * It is recommended to declare a format-specific subclass of [SerializationException] and throw it.
 *
 * ### Exception safety
 *
 * In general, catching [SerializationException] from any of `encode*` methods is not allowed and produces unspecified behaviour.
 * After thrown exception, the current encoder is left in an arbitrary state, no longer suitable for further encoding.
 *
 * ### Format encapsulation
 *
 * For example, for the following serializer:
 * ```
 * class StringHolder(val stringValue: String)
 *
 * object StringPairDeserializer : SerializationStrategy<StringHolder> {
 *    override val descriptor = ...
 *
 *    override fun serializer(encoder: Encoder, value: StringHolder) {
 *        // Denotes start of the structure, StringHolder is not a "plain" data type
 *        val composite = encoder.beginStructure(descriptor)
 *        // Encode the nested string value
 *        composite.encodeStringElement(descriptor, index = 0)
 *        // Denotes end of the structure
 *        composite.endStructure(descriptor)
 *    }
 * }
 * ```
 *
 * This serializer does not know anything about the underlying storage and will work with any properly-implemented encoder.
 * JSON, for example, writes an opening bracket `{` during the `beginStructure` call, writes `stringValue` key along
 * with its value in `encodeStringElement` and writes the closing bracket `}` during the `endStructure`.
 * XML would do roughly the same, but with different separators and structures, while ProtoBuf
 * machinery could be completely different.
 * In any case, all these parsing details are encapsulated by an encoder.
 *
 * ### Encoder implementation.
 *
 * While being strictly typed, an underlying format can transform actual types in the way it wants.
 * For example, a format can support only string types and encode/decode all primitives in a string form:
 * ```
 * StringFormatEncoder : Encoder {
 *
 *     ...
 *     override fun encodeDouble(value: Double) = encodeString(value.toString())
 *     override fun encodeInt(value: Int) = encodeString(value.toString())
 *     ...
 * }
 * ```
 *
 * ### Not stable for inheritance
 *
 * `Encoder` interface is not stable for inheritance in 3rd party libraries, as new methods
 * might be added to this interface or contracts of the existing methods can be changed.
 */
__attribute__((swift_name("Kotlinx_serialization_coreEncoder")))
@protocol KvidEmbedKotlinx_serialization_coreEncoder
@required

/**
 * Encodes the beginning of the collection with size [collectionSize] and the given serializer of its type parameters.
 * This method has to be implemented only if you need to know collection size in advance, otherwise, [beginStructure] can be used.
 */
- (id<KvidEmbedKotlinx_serialization_coreCompositeEncoder>)beginCollectionDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor collectionSize:(int32_t)collectionSize __attribute__((swift_name("beginCollection(descriptor:collectionSize:)")));

/**
 * Encodes the beginning of the nested structure in a serialized form
 * and returns [CompositeDecoder] responsible for encoding this very structure.
 * E.g the hierarchy:
 * ```
 * class StringHolder(val stringValue: String)
 * class Holder(val stringHolder: StringHolder)
 * ```
 *
 * with the following serialized form in JSON:
 * ```
 * {
 *   "stringHolder" : { "stringValue": "value" }
 * }
 * ```
 *
 * will be roughly represented as the following sequence of calls:
 * ```
 * // Holder serializer
 * fun serialize(encoder: Encoder, value: Holder) {
 *     val composite = encoder.beginStructure(descriptor) // the very first opening bracket '{'
 *     composite.encodeSerializableElement(descriptor, 0, value.stringHolder) // Serialize nested StringHolder
 *     composite.endStructure(descriptor) // The very last closing bracket
 * }
 *
 * // StringHolder serializer
 * fun serialize(encoder: Encoder, value: StringHolder) {
 *     val composite = encoder.beginStructure(descriptor) // One more '{' when the key "stringHolder" is already written
 *     composite.encodeStringElement(descriptor, 0, value.stringValue) // Serialize actual value
 *     composite.endStructure(descriptor) // Closing bracket
 * }
 * ```
 */
- (id<KvidEmbedKotlinx_serialization_coreCompositeEncoder>)beginStructureDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("beginStructure(descriptor:)")));

/**
 * Encodes a boolean value.
 * Corresponding kind is [PrimitiveKind.BOOLEAN].
 */
- (void)encodeBooleanValue:(BOOL)value __attribute__((swift_name("encodeBoolean(value:)")));

/**
 * Encodes a single byte value.
 * Corresponding kind is [PrimitiveKind.BYTE].
 */
- (void)encodeByteValue:(int8_t)value __attribute__((swift_name("encodeByte(value:)")));

/**
 * Encodes a 16-bit unicode character value.
 * Corresponding kind is [PrimitiveKind.CHAR].
 */
- (void)encodeCharValue:(unichar)value __attribute__((swift_name("encodeChar(value:)")));

/**
 * Encodes a 64-bit IEEE 754 floating point value.
 * Corresponding kind is [PrimitiveKind.DOUBLE].
 */
- (void)encodeDoubleValue:(double)value __attribute__((swift_name("encodeDouble(value:)")));

/**
 * Encodes a enum value that is stored at the [index] in [enumDescriptor] elements collection.
 * Corresponding kind is [SerialKind.ENUM].
 *
 * E.g. for the enum `enum class Letters { A, B, C, D }` and
 * serializable value "C", [encodeEnum] method should be called with `2` as am index.
 *
 * This method does not imply any restrictions on the output format,
 * the format is free to store the enum by its name, index, ordinal or any other
 */
- (void)encodeEnumEnumDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)enumDescriptor index:(int32_t)index __attribute__((swift_name("encodeEnum(enumDescriptor:index:)")));

/**
 * Encodes a 32-bit IEEE 754 floating point value.
 * Corresponding kind is [PrimitiveKind.FLOAT].
 */
- (void)encodeFloatValue:(float)value __attribute__((swift_name("encodeFloat(value:)")));

/**
 * Returns [Encoder] for encoding an underlying type of a value class in an inline manner.
 * [descriptor] describes a serializable value class.
 *
 * Namely, for the `@Serializable @JvmInline value class MyInt(val my: Int)`,
 * the following sequence is used:
 * ```
 * thisEncoder.encodeInline(MyInt.serializer().descriptor).encodeInt(my)
 * ```
 *
 * Current encoder may return any other instance of [Encoder] class, depending on the provided [descriptor].
 * For example, when this function is called on Json encoder with `UInt.serializer().descriptor`, the returned encoder is able
 * to encode unsigned integers.
 *
 * Note that this function returns [Encoder] instead of the [CompositeEncoder]
 * because value classes always have the single property.
 * Calling [Encoder.beginStructure] on returned instance leads to an unspecified behavior and, in general, is prohibited.
 */
- (id<KvidEmbedKotlinx_serialization_coreEncoder>)encodeInlineDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("encodeInline(descriptor:)")));

/**
 * Encodes a 32-bit integer value.
 * Corresponding kind is [PrimitiveKind.INT].
 */
- (void)encodeIntValue:(int32_t)value __attribute__((swift_name("encodeInt(value:)")));

/**
 * Encodes a 64-bit integer value.
 * Corresponding kind is [PrimitiveKind.LONG].
 */
- (void)encodeLongValue:(int64_t)value __attribute__((swift_name("encodeLong(value:)")));

/**
 * Notifies the encoder that value of a nullable type that is
 * being serialized is not null. It should be called before writing a non-null value
 * of nullable type:
 * ```
 * // Could be String? serialize method
 * if (value != null) {
 *     encoder.encodeNotNullMark()
 *     encoder.encodeStringValue(value)
 * } else {
 *     encoder.encodeNull()
 * }
 * ```
 *
 * This method has a use in highly-performant binary formats and can
 * be safely ignore by most of the regular formats.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (void)encodeNotNullMark __attribute__((swift_name("encodeNotNullMark()")));

/**
 * Encodes `null` value.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (void)encodeNull __attribute__((swift_name("encodeNull()")));

/**
 * Encodes the nullable [value] of type [T] by delegating the encoding process to the given [serializer].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (void)encodeNullableSerializableValueSerializer:(id<KvidEmbedKotlinx_serialization_coreSerializationStrategy>)serializer value:(id _Nullable)value __attribute__((swift_name("encodeNullableSerializableValue(serializer:value:)")));

/**
 * Encodes the [value] of type [T] by delegating the encoding process to the given [serializer].
 * For example, `encodeInt` call is equivalent to delegating integer encoding to [Int.serializer][Int.Companion.serializer]:
 * `encodeSerializableValue(Int.serializer())`
 */
- (void)encodeSerializableValueSerializer:(id<KvidEmbedKotlinx_serialization_coreSerializationStrategy>)serializer value:(id _Nullable)value __attribute__((swift_name("encodeSerializableValue(serializer:value:)")));

/**
 * Encodes a 16-bit short value.
 * Corresponding kind is [PrimitiveKind.SHORT].
 */
- (void)encodeShortValue:(int16_t)value __attribute__((swift_name("encodeShort(value:)")));

/**
 * Encodes a string value.
 * Corresponding kind is [PrimitiveKind.STRING].
 */
- (void)encodeStringValue:(NSString *)value __attribute__((swift_name("encodeString(value:)")));

/**
 * Context of the current serialization process, including contextual and polymorphic serialization and,
 * potentially, a format-specific configuration.
 */
@property (readonly) KvidEmbedKotlinx_serialization_coreSerializersModule *serializersModule __attribute__((swift_name("serializersModule")));
@end


/**
 * Serial descriptor is an inherent property of [KSerializer] that describes the structure of the serializable type.
 * The structure of the serializable type is not only the characteristic of the type itself, but also of the serializer as well,
 * meaning that one type can have multiple descriptors that have completely different structures.
 *
 * For example, the class `class Color(val rgb: Int)` can have multiple serializable representations,
 * such as `{"rgb": 255}`, `"#0000FF"`, `[0, 0, 255]` and `{"red": 0, "green": 0, "blue": 255}`.
 * Representations are determined by serializers, and each such serializer has its own descriptor that identifies
 * each structure in a distinguishable and format-agnostic manner.
 *
 * ### Structure
 * Serial descriptor is identified by its [name][serialName] and consists of a kind, potentially empty set of
 * children elements, and additional metadata.
 *
 * * [serialName] uniquely identifies the descriptor (and the corresponding serializer) for non-generic types.
 *   For generic types, the actual type substitution is omitted from the string representation, and the name
 *   identifies the family of the serializers without type substitutions. However, type substitution is accounted for
 *   in [equals] and [hashCode] operations, meaning that descriptors of generic classes with the same name but different type
 *   arguments are not equal to each other.
 *   [serialName] is typically used to specify the type of the target class during serialization of polymorphic and sealed
 *   classes, for observability and diagnostics.
 * * [Kind][SerialKind] defines what this descriptor represents: primitive, enum, object, collection, etc.
 * * Children elements are represented as serial descriptors as well and define the structure of the type's elements.
 * * Metadata carries additional information, such as [nullability][nullable], [optionality][isElementOptional]
 *   and [serial annotations][getElementAnnotations].
 *
 * ### Usages
 * There are two general usages of the descriptors: THE serialization process and serialization introspection.
 *
 * #### Serialization
 * Serial descriptor is used as a bridge between decoders/encoders and serializers.
 * When asking for a next element, the serializer provides an expected descriptor to the decoder, and,
 * based on the descriptor content, the decoder decides how to parse its input.
 * In JSON, for example, when the encoder is asked to encode the next element and this element
 * is a subtype of [List], the encoder receives a descriptor with [StructureKind.LIST] and, based on that,
 * first writes an opening square bracket before writing the content of the list.
 *
 * Serial descriptor _encapsulates_ the structure of the data, so serializers can be free from
 * format-specific details. `ListSerializer` knows nothing about JSON and square brackets, providing
 * only the structure of the data and delegating encoding decision to the format itself.
 *
 * #### Introspection
 * Another usage of a serial descriptor is type introspection without its serialization.
 * Introspection can be used to check whether the given serializable class complies the
 * corresponding scheme and to generate JSON or ProtoBuf schema from the given class.
 *
 * ### Indices
 * Serial descriptor API operates with children indices.
 * For the fixed-size structures, such as regular classes, index is represented by a value in
 * the range from zero to [elementsCount] and represent and index of the property in this class.
 * Consequently, primitives do not have children and their element count is zero.
 *
 * For collections and maps indices do not have a fixed bound. Regular collections descriptors usually
 * have one element (`T`, maps have two, one for keys and one for values), but potentially unlimited
 * number of actual children values. Valid indices range is not known statically,
 * and implementations of such a descriptor should provide consistent and unbounded names and indices.
 *
 * In practice, for regular classes it is allowed to invoke `getElement*(index)` methods
 * with an index from `0` to [elementsCount] range and the element at the particular index corresponds to the
 * serializable property at the given position.
 * For collections and maps, index parameter for `getElement*(index)` methods is effectively bounded
 * by the maximal number of collection/map elements.
 *
 * ### Thread-safety and mutability
 * Serial descriptor implementation should be immutable and, thus, thread-safe.
 *
 * ### Equality and caching
 * Serial descriptor can be used as a unique identifier for format-specific data or schemas and
 * this implies the following restrictions on its `equals` and `hashCode`:
 *
 * An [equals] implementation should use both [serialName] and elements structure.
 * Comparing [elementDescriptors] directly is discouraged,
 * because it may cause a stack overflow error, e.g., if a serializable class `T` contains elements of type `T`.
 * To avoid it, a serial descriptor implementation should compare only descriptors
 * of class' type parameters, in a way that `serializer<Box<Int>>().descriptor != serializer<Box<String>>().descriptor`.
 * If type parameters are equal, descriptor structure should be compared by using children elements
 * descriptors' [serialName]s, which correspond to class names
 * (do not confuse with elements' own names, which correspond to properties' names); and/or other [SerialDescriptor]
 * properties, such as [kind].
 * An example of [equals] implementation:
 * ```
 * if (this === other) return true
 * if (other::class != this::class) return false
 * if (serialName != other.serialName) return false
 * if (!typeParametersAreEqual(other)) return false
 * if (this.elementDescriptors().map { it.serialName } != other.elementDescriptors().map { it.serialName }) return false
 * return true
 * ```
 *
 * [hashCode] implementation should use the same properties for computing the result.
 *
 * ### User-defined serial descriptors
 * The best way to define a custom descriptor is to use [buildClassSerialDescriptor] builder function, where
 * for each serializable property the corresponding element is declared.
 *
 * Example:
 * ```
 * // Class with custom serializer and custom serial descriptor
 * class Data(
 *     val intField: Int, // This field is ignored by custom serializer
 *     val longField: Long, // This field is written as long, but in serialized form is named as "_longField"
 *     val stringList: List<String> // This field is written as regular list of strings
 * )
 *
 * // Descriptor for such class:
 * buildClassSerialDescriptor("my.package.Data") {
 *     // intField is deliberately ignored by serializer -- not present in the descriptor as well
 *     element<Long>("_longField") // longField is named as _longField
 *     element("stringField", listSerialDescriptor<String>())
 * }
 *
 * // Example of 'serialize' function for such descriptor
 * override fun serialize(encoder: Encoder, value: Data) {
 *     encoder.encodeStructure(descriptor) {
 *         encodeLongElement(descriptor, 0, value.longField) // Will be written as "_longField" because descriptor's child at index 0 says so
 *         encodeSerializableElement(descriptor, 1, ListSerializer(String.serializer()), value.stringList)
 *     }
 * }
 * ```
 *
 * For classes that are represented as a single primitive value, [PrimitiveSerialDescriptor] builder function can be used instead.
 *
 * ### Consistency violations
 * An implementation of [SerialDescriptor] should be consistent with the implementation of the corresponding [KSerializer].
 * Yet it is not type-checked statically, thus making it possible to declare a non-consistent implementation of descriptor and serializer.
 * In such cases, the behavior of an underlying format is unspecified and may lead to both runtime errors and encoding of
 * corrupted data that is impossible to decode back.
 *
 * ### Not for implementation
 *
 * `SerialDescriptor` interface should not be implemented in 3rd party libraries, as new methods
 * might be added to this interface when kotlinx.serialization adds support for new Kotlin features.
 * This interface is safe to use and construct via [buildClassSerialDescriptor], [PrimitiveSerialDescriptor], and `SerialDescriptor` factory function.
 *
 * @note annotations
 *   kotlin.SubclassOptInRequired(markerClass=[NormalClass(value=kotlinx/serialization/SealedSerializationApi)])
*/
__attribute__((swift_name("Kotlinx_serialization_coreSerialDescriptor")))
@protocol KvidEmbedKotlinx_serialization_coreSerialDescriptor
@required

/**
 * Returns serial annotations of the child element at the given [index].
 * This method differs from `getElementDescriptor(index).annotations` by reporting only
 * element-specific annotations:
 * ```
 * @Serializable
 * @OnClassSerialAnnotation
 * class Nested(...)
 *
 * @Serializable
 * class Outer(@OnPropertySerialAnnotation val nested: Nested)
 *
 * val outerDescriptor = Outer.serializer().descriptor
 *
 * outerDescriptor.getElementAnnotations(0) // Returns [@OnPropertySerialAnnotation]
 * outerDescriptor.getElementDescriptor(0).annotations // Returns [@OnClassSerialAnnotation]
 * ```
 * Only annotations marked with [SerialInfo] are added to the resulting list.
 *
 * @throws IndexOutOfBoundsException for an illegal [index] values.
 * @throws IllegalStateException if the current descriptor does not support children elements (e.g. is a primitive).
 */
- (NSArray<id<KvidEmbedKotlinAnnotation>> *)getElementAnnotationsIndex:(int32_t)index __attribute__((swift_name("getElementAnnotations(index:)")));

/**
 * Retrieves the descriptor of the child element for the given [index].
 * For the property of type `T` on the position `i`, `getElementDescriptor(i)` yields the same result
 * as for `T.serializer().descriptor`, if the serializer for this property is not explicitly overridden
 * with `@Serializable(with = ...`)`, [Polymorphic] or [Contextual].
 * This method can be used to completely introspect the type that the current descriptor describes.
 *
 * Example:
 * ```
 * @Serializable
 * @OnClassSerialAnnotation
 * class Nested(...)
 *
 * @Serializable
 * class Outer(val nested: Nested)
 *
 * val outerDescriptor = Outer.serializer().descriptor
 *
 * outerDescriptor.getElementDescriptor(0).serialName // Returns "Nested"
 * outerDescriptor.getElementDescriptor(0).annotations // Returns [@OnClassSerialAnnotation]
 * ```
 *
 * @throws IndexOutOfBoundsException for illegal [index] values.
 * @throws IllegalStateException if the current descriptor does not support children elements (e.g. is a primitive).
 */
- (id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)getElementDescriptorIndex:(int32_t)index __attribute__((swift_name("getElementDescriptor(index:)")));

/**
 * Returns an index in the children list of the given element by its name or [CompositeDecoder.UNKNOWN_NAME]
 * if there is no such element.
 * The resulting index, if it is not [CompositeDecoder.UNKNOWN_NAME], is guaranteed to be usable with [getElementName].
 *
 * Example:
 *
 * ```
 * @Serializable
 * class User(val name: String, val alias: String?)
 *
 * val userDescriptor = User.serializer().descriptor
 *
 * userDescriptor.getElementIndex("name") // Returns 0
 * userDescriptor.getElementIndex("alias") // Returns 1
 * userDescriptor.getElementIndex("lastName") // Returns CompositeDecoder.UNKNOWN_NAME = -3
 * ```
 */
- (int32_t)getElementIndexName:(NSString *)name __attribute__((swift_name("getElementIndex(name:)")));

/**
 * Returns a positional name of the child at the given [index].
 * Positional name represents a corresponding property name in the class, associated with
 * the current descriptor.
 *
 * Do not confuse with [serialName], which returns class name:
 *
 * ```
 * package my.app
 *
 * @Serializable
 * class User(val name: String)
 *
 * val userDescriptor = User.serializer().descriptor
 *
 * userDescriptor.serialName // Returns "my.app.User"
 * userDescriptor.getElementName(0) // Returns "name"
 * ```
 *
 * @throws IndexOutOfBoundsException for an illegal [index] values.
 * @throws IllegalStateException if the current descriptor does not support children elements (e.g. is a primitive)
 */
- (NSString *)getElementNameIndex:(int32_t)index __attribute__((swift_name("getElementName(index:)")));

/**
 * Whether the element at the given [index] is optional (can be absent in serialized form).
 * For generated descriptors, all elements that have a corresponding default parameter value are
 * marked as optional. Custom serializers can treat optional values in a serialization-specific manner
 * without a default parameters constraint.
 *
 * Example of optionality:
 * ```
 * @Serializable
 * class Holder(
 *     val a: Int, // isElementOptional(0) == false
 *     val b: Int?, // isElementOptional(1) == false
 *     val c: Int? = null, // isElementOptional(2) == true
 *     val d: List<Int>, // isElementOptional(3) == false
 *     val e: List<Int> = listOf(1), // isElementOptional(4) == true
 * )
 * ```
 * Returns `false` for valid indices of collections, maps, and enums.
 *
 * @throws IndexOutOfBoundsException for an illegal [index] values.
 * @throws IllegalStateException if the current descriptor does not support children elements (e.g. is a primitive).
 */
- (BOOL)isElementOptionalIndex:(int32_t)index __attribute__((swift_name("isElementOptional(index:)")));

/**
 * Returns serial annotations of the associated class.
 * Serial annotations can be used to specify additional metadata that may be used during serialization.
 * Only annotations marked with [SerialInfo] are added to the resulting list.
 *
 * Do not confuse with [getElementAnnotations]:
 * ```
 * @Serializable
 * @OnClassSerialAnnotation
 * class Nested(...)
 *
 * @Serializable
 * class Outer(@OnPropertySerialAnnotation val nested: Nested)
 *
 * val outerDescriptor = Outer.serializer().descriptor
 *
 * outerDescriptor.getElementAnnotations(0) // Returns [@OnPropertySerialAnnotation]
 * outerDescriptor.getElementDescriptor(0).annotations // Returns [@OnClassSerialAnnotation]
 * ```
 */
@property (readonly) NSArray<id<KvidEmbedKotlinAnnotation>> *annotations __attribute__((swift_name("annotations")));

/**
 * The number of elements this descriptor describes, besides from the class itself.
 * [elementsCount] describes the number of **semantic** elements, not the number
 * of actual fields/properties in the serialized form, even though they frequently match.
 *
 * For example, for the following class
 * `class Complex(val real: Long, val imaginary: Long)` the corresponding descriptor
 * and the serialized form both have two elements, while for `List<Int>`
 * the corresponding descriptor has a single element (`IntDescriptor`, the type of list element),
 * but from zero up to `Int.MAX_VALUE` values in the serialized form:
 *
 * ```
 * @Serializable
 * class Complex(val real: Long, val imaginary: Long)
 *
 * Complex.serializer().descriptor.elementsCount // Returns 2
 *
 * @Serializable
 * class OuterList(val list: List<Int>)
 *
 * OuterList.serializer().descriptor.getElementDescriptor(0).elementsCount // Returns 1
 * ```
 */
@property (readonly) int32_t elementsCount __attribute__((swift_name("elementsCount")));

/**
 * Returns `true` if this descriptor describes a serializable value class which underlying value
 * is serialized directly.
 *
 * This property is true for serializable `@JvmInline value` classes:
 * ```
 * @Serializable
 * class User(val name: Name)
 *
 * @Serializable
 * @JvmInline
 * value class Name(val value: String)
 *
 * User.serializer().descriptor.isInline // false
 * User.serializer().descriptor.getElementDescriptor(0).isInline // true
 * Name.serializer().descriptor.isInline // true
 * ```
 */
@property (readonly) BOOL isInline __attribute__((swift_name("isInline")));

/**
 * Whether the descriptor describes a nullable type.
 * Returns `true` if associated serializer can serialize/deserialize nullable elements of the described type.
 *
 * Example:
 *
 * ```
 * @Serializable
 * class User(val name: String, val alias: String?)
 *
 * val userDescriptor = User.serializer().descriptor
 *
 * userDescriptor.isNullable // Returns false
 * userDescriptor.getElementDescriptor(0).isNullable // Returns false
 * userDescriptor.getElementDescriptor(1).isNullable // Returns true
 * ```
 */
@property (readonly) BOOL isNullable __attribute__((swift_name("isNullable")));

/**
 * The kind of the serialized form that determines **the shape** of the serialized data.
 * Formats use serial kind to add and parse serializer-agnostic metadata to the result.
 *
 * For example, JSON format wraps [classes][StructureKind.CLASS] and [StructureKind.MAP] into
 * brackets, while ProtoBuf just serialize these types in separate ways.
 *
 * Kind should be consistent with the implementation, for example, if it is a [primitive][PrimitiveKind],
 * then its element count should be zero and vice versa.
 *
 * Example of introspecting kinds:
 *
 * ```
 * @Serializable
 * class User(val name: String)
 *
 * val userDescriptor = User.serializer().descriptor
 *
 * userDescriptor.kind // Returns StructureKind.CLASS
 * userDescriptor.getElementDescriptor(0).kind // Returns PrimitiveKind.STRING
 * ```
 */
@property (readonly) KvidEmbedKotlinx_serialization_coreSerialKind *kind __attribute__((swift_name("kind")));

/**
 * Serial name of the descriptor that identifies a pair of the associated serializer and target class.
 *
 * For generated and default serializers, the serial name is equal to the corresponding class's fully qualified name
 * or, if overridden, [SerialName].
 * Custom serializers should provide a unique serial name that identifies both the serializable class and
 * the serializer itself, ignoring type arguments if they are present, for example: `my.package.LongAsTrimmedString`.
 *
 * Do not confuse with [getElementName], which returns property name:
 *
 * ```
 * package my.app
 *
 * @Serializable
 * class User(val name: String)
 *
 * val userDescriptor = User.serializer().descriptor
 *
 * userDescriptor.serialName // Returns "my.app.User"
 * userDescriptor.getElementName(0) // Returns "name"
 * ```
 */
@property (readonly) NSString *serialName __attribute__((swift_name("serialName")));
@end


/**
 * Decoder is a core deserialization primitive that encapsulates the knowledge of the underlying
 * format and an underlying storage, exposing only structural methods to the deserializer, making it completely
 * format-agnostic. Deserialization process takes a decoder and asks him for a sequence of primitive elements,
 * defined by a deserializer serial form, while decoder knows how to retrieve these primitive elements from an actual format
 * representations.
 *
 * Decoder provides high-level API that operates with basic primitive types, collections
 * and nested structures. Internally, the decoder represents input storage, and operates with its state
 * and lower level format-specific details.
 *
 * To be more specific, serialization asks a decoder for a sequence of "give me an int, give me
 * a double, give me a list of strings and give me another object that is a nested int", while decoding
 * transforms this sequence into a format-specific commands such as "parse the part of the string until the next quotation mark
 * as an int to retrieve an int, parse everything within the next curly braces to retrieve elements of a nested object etc."
 *
 * The symmetric interface for the serialization process is [Encoder].
 *
 * ### Deserialization. Primitives
 *
 * If a class is represented as a single [primitive][PrimitiveKind] value in its serialized form,
 * then one of the `decode*` methods (e.g. [decodeInt]) can be used directly.
 *
 * ### Deserialization. Structured types
 *
 * If a class is represented as a structure or has multiple values in its serialized form,
 * `decode*` methods are not that helpful, because format may not require a strict order of data
 * (e.g. JSON or XML), do not allow working with collection types or establish structure boundaries.
 * All these capabilities are delegated to the [CompositeDecoder] interface with a more specific API surface.
 * To denote a structure start, [beginStructure] should be used.
 * ```
 * // Denote the structure start,
 * val composite = decoder.beginStructure(descriptor)
 * // Decode all elements within the structure using 'composite'
 * ...
 * // Denote the structure end
 * composite.endStructure(descriptor)
 * ```
 *
 * E.g. if the decoder belongs to JSON format, then [beginStructure] will parse an opening bracket
 * (`{` or `[`, depending on the descriptor kind), returning the [CompositeDecoder] that is aware of colon separator,
 * that should be read after each key-value pair, whilst [CompositeDecoder.endStructure] will parse a closing bracket.
 *
 * ### Exception guarantees
 *
 * For the regular exceptions, such as invalid input, missing control symbols or attributes, and unknown symbols,
 * [SerializationException] can be thrown by any decoder methods. It is recommended to declare a format-specific
 * subclass of [SerializationException] and throw it.
 *
 * ### Exception safety
 *
 * In general, catching [SerializationException] from any of `decode*` methods is not allowed and produces unspecified behavior.
 * After thrown exception, the current decoder is left in an arbitrary state, no longer suitable for further decoding.
 *
 * ### Format encapsulation
 *
 * For example, for the following deserializer:
 * ```
 * class StringHolder(val stringValue: String)
 *
 * object StringPairDeserializer : DeserializationStrategy<StringHolder> {
 *    override val descriptor = ...
 *
 *    override fun deserializer(decoder: Decoder): StringHolder {
 *        // Denotes start of the structure, StringHolder is not a "plain" data type
 *        val composite = decoder.beginStructure(descriptor)
 *        if (composite.decodeElementIndex(descriptor) != 0)
 *            throw MissingFieldException("Field 'stringValue' is missing")
 *        // Decode the nested string value
 *        val value = composite.decodeStringElement(descriptor, index = 0)
 *        // Denotes end of the structure
 *        composite.endStructure(descriptor)
 *    }
 * }
 * ```
 *
 * This deserializer does not know anything about the underlying data and will work with any properly-implemented decoder.
 * JSON, for example, parses an opening bracket `{` during the `beginStructure` call, checks that the next key
 * after this bracket is `stringValue` (using the descriptor), returns the value after the colon as string value
 * and parses closing bracket `}` during the `endStructure`.
 * XML would do roughly the same, but with different separators and parsing structures, while ProtoBuf
 * machinery could be completely different.
 * In any case, all these parsing details are encapsulated by a decoder.
 *
 * ### Decoder implementation
 *
 * While being strictly typed, an underlying format can transform actual types in the way it wants.
 * For example, a format can support only string types and encode/decode all primitives in a string form:
 * ```
 * StringFormatDecoder : Decoder {
 *
 *     ...
 *     override fun decodeDouble(): Double = decodeString().toDouble()
 *     override fun decodeInt(): Int = decodeString().toInt()
 *     ...
 * }
 * ```
 *
 * ### Not stable for inheritance
 *
 * `Decoder` interface is not stable for inheritance in 3rd-party libraries, as new methods
 * might be added to this interface or contracts of the existing methods can be changed.
 */
__attribute__((swift_name("Kotlinx_serialization_coreDecoder")))
@protocol KvidEmbedKotlinx_serialization_coreDecoder
@required

/**
 * Decodes the beginning of the nested structure in a serialized form
 * and returns [CompositeDecoder] responsible for decoding this very structure.
 *
 * Typically, classes, collections and maps are represented as a nested structure in a serialized form.
 * E.g. the following JSON
 * ```
 * {
 *     "a": 2,
 *     "b": { "nested": "c" }
 *     "c": [1, 2, 3],
 *     "d": null
 * }
 * ```
 * has three nested structures: the very beginning of the data, "b" value and "c" value.
 */
- (id<KvidEmbedKotlinx_serialization_coreCompositeDecoder>)beginStructureDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("beginStructure(descriptor:)")));

/**
 * Decodes a boolean value.
 * Corresponding kind is [PrimitiveKind.BOOLEAN].
 */
- (BOOL)decodeBoolean __attribute__((swift_name("decodeBoolean()")));

/**
 * Decodes a single byte value.
 * Corresponding kind is [PrimitiveKind.BYTE].
 */
- (int8_t)decodeByte __attribute__((swift_name("decodeByte()")));

/**
 * Decodes a 16-bit unicode character value.
 * Corresponding kind is [PrimitiveKind.CHAR].
 */
- (unichar)decodeChar __attribute__((swift_name("decodeChar()")));

/**
 * Decodes a 64-bit IEEE 754 floating point value.
 * Corresponding kind is [PrimitiveKind.DOUBLE].
 */
- (double)decodeDouble __attribute__((swift_name("decodeDouble()")));

/**
 * Decodes a enum value and returns its index in [enumDescriptor] elements collection.
 * Corresponding kind is [SerialKind.ENUM].
 *
 * E.g. for the enum `enum class Letters { A, B, C, D }` and
 * underlying input "C", [decodeEnum] method should return `2` as a result.
 *
 * This method does not imply any restrictions on the input format,
 * the format is free to store the enum by its name, index, ordinal or any other enum representation.
 */
- (int32_t)decodeEnumEnumDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)enumDescriptor __attribute__((swift_name("decodeEnum(enumDescriptor:)")));

/**
 * Decodes a 32-bit IEEE 754 floating point value.
 * Corresponding kind is [PrimitiveKind.FLOAT].
 */
- (float)decodeFloat __attribute__((swift_name("decodeFloat()")));

/**
 * Returns [Decoder] for decoding an underlying type of a value class in an inline manner.
 * [descriptor] describes a target value class.
 *
 * Namely, for the `@Serializable @JvmInline value class MyInt(val my: Int)`, the following sequence is used:
 * ```
 * thisDecoder.decodeInline(MyInt.serializer().descriptor).decodeInt()
 * ```
 *
 * Current decoder may return any other instance of [Decoder] class, depending on the provided [descriptor].
 * For example, when this function is called on `Json` decoder with
 * `UInt.serializer().descriptor`, the returned decoder is able to decode unsigned integers.
 *
 * Note that this function returns [Decoder] instead of the [CompositeDecoder]
 * because value classes always have the single property.
 *
 * Calling [Decoder.beginStructure] on returned instance leads to an unspecified behavior and, in general, is prohibited.
 */
- (id<KvidEmbedKotlinx_serialization_coreDecoder>)decodeInlineDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("decodeInline(descriptor:)")));

/**
 * Decodes a 32-bit integer value.
 * Corresponding kind is [PrimitiveKind.INT].
 */
- (int32_t)decodeInt __attribute__((swift_name("decodeInt()")));

/**
 * Decodes a 64-bit integer value.
 * Corresponding kind is [PrimitiveKind.LONG].
 */
- (int64_t)decodeLong __attribute__((swift_name("decodeLong()")));

/**
 * Returns `true` if the current value in decoder is not null, false otherwise.
 * This method is usually used to decode potentially nullable data:
 * ```
 * // Could be String? deserialize() method
 * public fun deserialize(decoder: Decoder): String? {
 *     if (decoder.decodeNotNullMark()) {
 *         return decoder.decodeString()
 *     } else {
 *         return decoder.decodeNull()
 *     }
 * }
 * ```
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (BOOL)decodeNotNullMark __attribute__((swift_name("decodeNotNullMark()")));

/**
 * Decodes the `null` value and returns it.
 *
 * It is expected that `decodeNotNullMark` was called
 * prior to `decodeNull` invocation and the case when it returned `true` was handled.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (KvidEmbedKotlinNothing * _Nullable)decodeNull __attribute__((swift_name("decodeNull()")));

/**
 * Decodes the nullable value of type [T] by delegating the decoding process to the given [deserializer].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (id _Nullable)decodeNullableSerializableValueDeserializer:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy>)deserializer __attribute__((swift_name("decodeNullableSerializableValue(deserializer:)")));

/**
 * Decodes the value of type [T] by delegating the decoding process to the given [deserializer].
 * For example, `decodeInt` call is equivalent to delegating integer decoding to [Int.serializer][Int.Companion.serializer]:
 * `decodeSerializableValue(Int.serializer())`
 */
- (id _Nullable)decodeSerializableValueDeserializer:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy>)deserializer __attribute__((swift_name("decodeSerializableValue(deserializer:)")));

/**
 * Decodes a 16-bit short value.
 * Corresponding kind is [PrimitiveKind.SHORT].
 */
- (int16_t)decodeShort __attribute__((swift_name("decodeShort()")));

/**
 * Decodes a string value.
 * Corresponding kind is [PrimitiveKind.STRING].
 */
- (NSString *)decodeString __attribute__((swift_name("decodeString()")));

/**
 * Context of the current serialization process, including contextual and polymorphic serialization and,
 * potentially, a format-specific configuration.
 */
@property (readonly) KvidEmbedKotlinx_serialization_coreSerializersModule *serializersModule __attribute__((swift_name("serializersModule")));
@end

__attribute__((swift_name("KotlinIterable")))
@protocol KvidEmbedKotlinIterable
@required
- (id<KvidEmbedKotlinIterator>)iterator __attribute__((swift_name("iterator()")));
@end

__attribute__((swift_name("KotlinIntProgression")))
@interface KvidEmbedKotlinIntProgression : KvidEmbedBase <KvidEmbedKotlinIterable>
@property (class, readonly, getter=companion) KvidEmbedKotlinIntProgressionCompanion *companion __attribute__((swift_name("companion")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (BOOL)isEmpty __attribute__((swift_name("isEmpty()")));
- (KvidEmbedKotlinIntIterator *)iterator __attribute__((swift_name("iterator()")));
- (NSString *)description __attribute__((swift_name("description()")));
@property (readonly) int32_t first __attribute__((swift_name("first")));
@property (readonly) int32_t last __attribute__((swift_name("last")));
@property (readonly) int32_t step __attribute__((swift_name("step")));
@end

__attribute__((swift_name("KotlinClosedRange")))
@protocol KvidEmbedKotlinClosedRange
@required
- (BOOL)containsValue:(id)value __attribute__((swift_name("contains(value:)")));
- (BOOL)isEmpty __attribute__((swift_name("isEmpty()")));
@property (readonly) id endInclusive __attribute__((swift_name("endInclusive")));
@property (readonly) id start __attribute__((swift_name("start")));
@end


/**
 * @note annotations
 *   kotlin.SinceKotlin(version="1.9")
*/
__attribute__((swift_name("KotlinOpenEndRange")))
@protocol KvidEmbedKotlinOpenEndRange
@required
- (BOOL)containsValue_:(id)value __attribute__((swift_name("contains(value_:)")));
- (BOOL)isEmpty __attribute__((swift_name("isEmpty()")));
@property (readonly) id endExclusive __attribute__((swift_name("endExclusive")));
@property (readonly) id start __attribute__((swift_name("start")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinIntRange")))
@interface KvidEmbedKotlinIntRange : KvidEmbedKotlinIntProgression <KvidEmbedKotlinClosedRange, KvidEmbedKotlinOpenEndRange>
- (instancetype)initWithStart:(int32_t)start endInclusive:(int32_t)endInclusive __attribute__((swift_name("init(start:endInclusive:)"))) __attribute__((objc_designated_initializer));
@property (class, readonly, getter=companion) KvidEmbedKotlinIntRangeCompanion *companion __attribute__((swift_name("companion")));
- (BOOL)containsValue:(KvidEmbedInt *)value __attribute__((swift_name("contains(value:)")));
- (BOOL)containsValue_:(KvidEmbedInt *)value __attribute__((swift_name("contains(value_:)")));
- (BOOL)isEqual:(id _Nullable)other __attribute__((swift_name("isEqual(_:)")));
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (BOOL)isEmpty __attribute__((swift_name("isEmpty()")));
- (NSString *)description __attribute__((swift_name("description()")));

/**
 * @note annotations
 *   kotlin.SinceKotlin(version="1.9")
*/
@property (readonly) KvidEmbedInt *endExclusive __attribute__((swift_name("endExclusive"))) __attribute__((deprecated("Can throw an exception when it's impossible to represent the value with Int type, for example, when the range includes MAX_VALUE. It's recommended to use 'endInclusive' property that doesn't throw.")));
@property (readonly) KvidEmbedInt *endInclusive __attribute__((swift_name("endInclusive")));
@property (readonly) KvidEmbedInt *start __attribute__((swift_name("start")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinIntArray")))
@interface KvidEmbedKotlinIntArray : KvidEmbedBase
+ (instancetype)arrayWithSize:(int32_t)size __attribute__((swift_name("init(size:)")));
+ (instancetype)arrayWithSize:(int32_t)size init:(KvidEmbedInt *(^)(KvidEmbedInt *))init __attribute__((swift_name("init(size:init:)")));
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
- (int32_t)getIndex:(int32_t)index __attribute__((swift_name("get(index:)")));
- (KvidEmbedKotlinIntIterator *)iterator __attribute__((swift_name("iterator()")));
- (void)setIndex:(int32_t)index value:(int32_t)value __attribute__((swift_name("set(index:value:)")));
@property (readonly) int32_t size __attribute__((swift_name("size")));
@end

__attribute__((swift_name("KotlinFunction")))
@protocol KvidEmbedKotlinFunction
@required
@end

__attribute__((swift_name("KotlinSuspendFunction1")))
@protocol KvidEmbedKotlinSuspendFunction1 <KvidEmbedKotlinFunction>
@required

/**
 * @note This method converts instances of CancellationException to errors.
 * Other uncaught Kotlin exceptions are fatal.
*/
- (void)invokeP1:(id _Nullable)p1 completionHandler:(void (^)(id _Nullable_result, NSError * _Nullable))completionHandler __attribute__((swift_name("invoke(p1:completionHandler:)")));
@end


/**
 * Class representing single JSON element.
 * Can be [JsonPrimitive], [JsonArray] or [JsonObject].
 *
 * [JsonElement.toString] properly prints JSON tree as valid JSON, taking into account quoted values and primitives.
 * Whole hierarchy is serializable, but only when used with [Json] as [JsonElement] is purely JSON-specific structure
 * which has a meaningful schemaless semantics only for JSON.
 *
 * The whole hierarchy is [serializable][Serializable] only by [Json] format.
 *
 * @note annotations
 *   kotlinx.serialization.Serializable(with=NormalClass(value=kotlinx/serialization/json/JsonElementSerializer))
*/
__attribute__((swift_name("Kotlinx_serialization_jsonJsonElement")))
@interface KvidEmbedKotlinx_serialization_jsonJsonElement : KvidEmbedBase
@property (class, readonly, getter=companion) KvidEmbedKotlinx_serialization_jsonJsonElementCompanion *companion __attribute__((swift_name("companion")));
@end

__attribute__((swift_name("KotlinIterator")))
@protocol KvidEmbedKotlinIterator
@required
- (BOOL)hasNext __attribute__((swift_name("hasNext()")));
- (id _Nullable)next __attribute__((swift_name("next()")));
@end

__attribute__((swift_name("KotlinByteIterator")))
@interface KvidEmbedKotlinByteIterator : KvidEmbedBase <KvidEmbedKotlinIterator>
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (KvidEmbedByte *)next __attribute__((swift_name("next()")));
- (int8_t)nextByte __attribute__((swift_name("nextByte()")));
@end

__attribute__((swift_name("KotlinFloatIterator")))
@interface KvidEmbedKotlinFloatIterator : KvidEmbedBase <KvidEmbedKotlinIterator>
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (KvidEmbedFloat *)next __attribute__((swift_name("next()")));
- (float)nextFloat __attribute__((swift_name("nextFloat()")));
@end


/**
 * [CompositeEncoder] is a part of encoding process that is bound to a particular structured part of
 * the serialized form, described by the serial descriptor passed to [Encoder.beginStructure].
 *
 * All `encode*` methods have `index` and `serialDescriptor` parameters with a strict semantics and constraints:
 *   * `descriptor` is always the same as one used in [Encoder.beginStructure]. While this parameter may seem redundant,
 *      it is required for efficient serialization process to avoid excessive field spilling.
 *      If you are writing your own format, you can safely ignore this parameter and use one used in `beginStructure`
 *      for simplicity.
 *   * `index` of the element being encoded. This element at this index in the descriptor should be associated with
 *      the one being written.
 *
 * The symmetric interface for the deserialization process is [CompositeDecoder].
 *
 * ### Not stable for inheritance
 *
 * `CompositeEncoder` interface is not stable for inheritance in 3rd party libraries, as new methods
 * might be added to this interface or contracts of the existing methods can be changed.
 */
__attribute__((swift_name("Kotlinx_serialization_coreCompositeEncoder")))
@protocol KvidEmbedKotlinx_serialization_coreCompositeEncoder
@required

/**
 * Encodes a boolean [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.BOOLEAN] kind.
 */
- (void)encodeBooleanElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(BOOL)value __attribute__((swift_name("encodeBooleanElement(descriptor:index:value:)")));

/**
 * Encodes a single byte [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.BYTE] kind.
 */
- (void)encodeByteElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(int8_t)value __attribute__((swift_name("encodeByteElement(descriptor:index:value:)")));

/**
 * Encodes a 16-bit unicode character [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.CHAR] kind.
 */
- (void)encodeCharElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(unichar)value __attribute__((swift_name("encodeCharElement(descriptor:index:value:)")));

/**
 * Encodes a 64-bit IEEE 754 floating point [value] associated with an element
 * at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.DOUBLE] kind.
 */
- (void)encodeDoubleElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(double)value __attribute__((swift_name("encodeDoubleElement(descriptor:index:value:)")));

/**
 * Encodes a 32-bit IEEE 754 floating point [value] associated with an element
 * at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.FLOAT] kind.
 */
- (void)encodeFloatElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(float)value __attribute__((swift_name("encodeFloatElement(descriptor:index:value:)")));

/**
 * Returns [Encoder] for decoding an underlying type of a value class in an inline manner.
 * Serializable value class is described by the [child descriptor][SerialDescriptor.getElementDescriptor]
 * of given [descriptor] at [index].
 *
 * Namely, for the `@Serializable @JvmInline value class MyInt(val my: Int)`,
 * and `@Serializable class MyData(val myInt: MyInt)` the following sequence is used:
 * ```
 * thisEncoder.encodeInlineElement(MyData.serializer.descriptor, 0).encodeInt(my)
 * ```
 *
 * This method provides an opportunity for the optimization to avoid boxing of a carried value
 * and its invocation should be equivalent to the following:
 * ```
 * thisEncoder.encodeSerializableElement(MyData.serializer.descriptor, 0, MyInt.serializer(), myInt)
 * ```
 *
 * Current encoder may return any other instance of [Encoder] class, depending on provided descriptor.
 * For example, when this function is called on Json encoder with descriptor that has
 * `UInt.serializer().descriptor` at the given [index], the returned encoder is able
 * to encode unsigned integers.
 *
 * Note that this function returns [Encoder] instead of the [CompositeEncoder]
 * because value classes always have the single property.
 * Calling [Encoder.beginStructure] on returned instance leads to an unspecified behavior and, in general, is prohibited.
 *
 * @see Encoder.encodeInline
 * @see SerialDescriptor.getElementDescriptor
 */
- (id<KvidEmbedKotlinx_serialization_coreEncoder>)encodeInlineElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("encodeInlineElement(descriptor:index:)")));

/**
 * Encodes a 32-bit integer [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.INT] kind.
 */
- (void)encodeIntElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(int32_t)value __attribute__((swift_name("encodeIntElement(descriptor:index:value:)")));

/**
 * Encodes a 64-bit integer [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.LONG] kind.
 */
- (void)encodeLongElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(int64_t)value __attribute__((swift_name("encodeLongElement(descriptor:index:value:)")));

/**
 * Delegates nullable [value] encoding of the type [T] to the given [serializer].
 * [value] is associated with an element at the given [index] in [serial descriptor][descriptor].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (void)encodeNullableSerializableElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index serializer:(id<KvidEmbedKotlinx_serialization_coreSerializationStrategy>)serializer value:(id _Nullable)value __attribute__((swift_name("encodeNullableSerializableElement(descriptor:index:serializer:value:)")));

/**
 * Delegates [value] encoding of the type [T] to the given [serializer].
 * [value] is associated with an element at the given [index] in [serial descriptor][descriptor].
 */
- (void)encodeSerializableElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index serializer:(id<KvidEmbedKotlinx_serialization_coreSerializationStrategy>)serializer value:(id _Nullable)value __attribute__((swift_name("encodeSerializableElement(descriptor:index:serializer:value:)")));

/**
 * Encodes a 16-bit short [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.SHORT] kind.
 */
- (void)encodeShortElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(int16_t)value __attribute__((swift_name("encodeShortElement(descriptor:index:value:)")));

/**
 * Encodes a string [value] associated with an element at the given [index] in [serial descriptor][descriptor].
 * The element at the given [index] should have [PrimitiveKind.STRING] kind.
 */
- (void)encodeStringElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index value:(NSString *)value __attribute__((swift_name("encodeStringElement(descriptor:index:value:)")));

/**
 * Denotes the end of the structure associated with current encoder.
 * For example, composite encoder of JSON format will write
 * a closing bracket in the underlying input and reduce the number of nesting for pretty printing.
 */
- (void)endStructureDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("endStructure(descriptor:)")));

/**
 * Whether the format should encode values that are equal to the default values.
 * This method is used by plugin-generated serializers for properties with default values:
 * ```
 * @Serializable
 * class WithDefault(val int: Int = 42)
 * // serialize method
 * if (value.int != 42 || output.shouldEncodeElementDefault(serialDesc, 0)) {
 *    encoder.encodeIntElement(serialDesc, 0, value.int);
 * }
 * ```
 *
 * This method is never invoked for properties annotated with [EncodeDefault].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (BOOL)shouldEncodeElementDefaultDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("shouldEncodeElementDefault(descriptor:index:)")));

/**
 * Context of the current serialization process, including contextual and polymorphic serialization and,
 * potentially, a format-specific configuration.
 */
@property (readonly) KvidEmbedKotlinx_serialization_coreSerializersModule *serializersModule __attribute__((swift_name("serializersModule")));
@end


/**
 * [SerializersModule] is a collection of serializers used by [ContextualSerializer] and [PolymorphicSerializer]
 * to override or provide serializers at the runtime, whereas at the compile-time they provided by the serialization plugin.
 * It can be considered as a map where serializers can be found using their statically known KClasses.
 *
 * To enable runtime serializers resolution, one of the special annotations must be used on target types
 * ([Polymorphic] or [Contextual]), and a serial module with serializers should be used during construction of [SerialFormat].
 *
 * Serializers module can be built with `SerializersModule {}` builder function.
 * Empty module can be obtained with `EmptySerializersModule()` factory function.
 *
 * @see Contextual
 * @see Polymorphic
 */
__attribute__((swift_name("Kotlinx_serialization_coreSerializersModule")))
@interface KvidEmbedKotlinx_serialization_coreSerializersModule : KvidEmbedBase

/**
 * Copies contents of this module to the given [collector].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (void)dumpToCollector:(id<KvidEmbedKotlinx_serialization_coreSerializersModuleCollector>)collector __attribute__((swift_name("dumpTo(collector:)")));

/**
 * Returns a contextual serializer associated with a given [kClass].
 * If given class has generic parameters and module has provider for [kClass],
 * [typeArgumentsSerializers] are used to create serializer.
 * This method is used in context-sensitive operations on a property marked with [Contextual] by a [ContextualSerializer].
 *
 * @see SerializersModuleBuilder.contextual
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (id<KvidEmbedKotlinx_serialization_coreKSerializer> _Nullable)getContextualKClass:(id<KvidEmbedKotlinKClass>)kClass typeArgumentsSerializers:(NSArray<id<KvidEmbedKotlinx_serialization_coreKSerializer>> *)typeArgumentsSerializers __attribute__((swift_name("getContextual(kClass:typeArgumentsSerializers:)")));

/**
 * Returns a polymorphic serializer registered for a class of the given [value] in the scope of [baseClass].
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (id<KvidEmbedKotlinx_serialization_coreSerializationStrategy> _Nullable)getPolymorphicBaseClass:(id<KvidEmbedKotlinKClass>)baseClass value:(id)value __attribute__((swift_name("getPolymorphic(baseClass:value:)")));

/**
 * Returns a polymorphic deserializer registered for a [serializedClassName] in the scope of [baseClass]
 * or default value constructed from [serializedClassName] if a default serializer provider was registered.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy> _Nullable)getPolymorphicBaseClass:(id<KvidEmbedKotlinKClass>)baseClass serializedClassName:(NSString * _Nullable)serializedClassName __attribute__((swift_name("getPolymorphic(baseClass:serializedClassName:)")));
@end

__attribute__((swift_name("KotlinAnnotation")))
@protocol KvidEmbedKotlinAnnotation
@required
@end


/**
 * Serial kind is an intrinsic property of [SerialDescriptor] that indicates how
 * the corresponding type is structurally represented by its serializer.
 *
 * Kind is used by serialization formats to determine how exactly the given type
 * should be serialized. For example, JSON format detects the kind of the value and,
 * depending on that, may write it as a plain value for primitive kinds, open a
 * curly brace '{' for class-like structures and square bracket '[' for list- and array- like structures.
 *
 * Kinds are used both during serialization, to serialize a value properly and statically, and
 * to introspect the type structure or build serialization schema.
 *
 * Kind should match the structure of the serialized form, not the structure of the corresponding Kotlin class.
 * Meaning that if serializable class `class IntPair(val left: Int, val right: Int)` is represented by the serializer
 * as a single `Long` value, its descriptor should have [PrimitiveKind.LONG] without nested elements even though the class itself
 * represents a structure with two primitive fields.
 */
__attribute__((swift_name("Kotlinx_serialization_coreSerialKind")))
@interface KvidEmbedKotlinx_serialization_coreSerialKind : KvidEmbedBase
- (NSUInteger)hash __attribute__((swift_name("hash()")));
- (NSString *)description __attribute__((swift_name("description()")));
@end


/**
 * [CompositeDecoder] is a part of decoding process that is bound to a particular structured part of
 * the serialized form, described by the serial descriptor passed to [Decoder.beginStructure].
 *
 * Typically, for unordered data, [CompositeDecoder] is used by a serializer withing a [decodeElementIndex]-based
 * loop that decodes all the required data one-by-one in any order and then terminates by calling [endStructure].
 * Please refer to [decodeElementIndex] for example of such loop.
 *
 * All `decode*` methods have `index` and `serialDescriptor` parameters with a strict semantics and constraints:
 *   * `descriptor` argument is always the same as one used in [Decoder.beginStructure].
 *   * `index` of the element being decoded. For [sequential][decodeSequentially] decoding, it is always a monotonic
 *      sequence from `0` to `descriptor.elementsCount` and for indexing-loop it is always an index that [decodeElementIndex]
 *      has returned from the last call.
 *
 * The symmetric interface for the serialization process is [CompositeEncoder].
 *
 * ### Not stable for inheritance
 *
 * `CompositeDecoder` interface is not stable for inheritance in 3rd party libraries, as new methods
 * might be added to this interface or contracts of the existing methods can be changed.
 */
__attribute__((swift_name("Kotlinx_serialization_coreCompositeDecoder")))
@protocol KvidEmbedKotlinx_serialization_coreCompositeDecoder
@required

/**
 * Decodes a boolean value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.BOOLEAN] kind.
 */
- (BOOL)decodeBooleanElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeBooleanElement(descriptor:index:)")));

/**
 * Decodes a single byte value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.BYTE] kind.
 */
- (int8_t)decodeByteElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeByteElement(descriptor:index:)")));

/**
 * Decodes a 16-bit unicode character value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.CHAR] kind.
 */
- (unichar)decodeCharElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeCharElement(descriptor:index:)")));

/**
 * Method to decode collection size that may be called before the collection decoding.
 * Collection type includes [Collection], [Map] and [Array] (including primitive arrays).
 * Method can return `-1` if the size is not known in advance, though for [sequential decoding][decodeSequentially]
 * knowing precise size is a mandatory requirement.
 */
- (int32_t)decodeCollectionSizeDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("decodeCollectionSize(descriptor:)")));

/**
 * Decodes a 64-bit IEEE 754 floating point value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.DOUBLE] kind.
 */
- (double)decodeDoubleElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeDoubleElement(descriptor:index:)")));

/**
 *  Decodes the index of the next element to be decoded.
 *  Index represents a position of the current element in the serial descriptor element that can be found
 *  with [SerialDescriptor.getElementIndex].
 *
 *  If this method returns non-negative index, the caller should call one of the `decode*Element` methods
 *  with a resulting index.
 *  Apart from positive values, this method can return [DECODE_DONE] to indicate that no more elements
 *  are left or [UNKNOWN_NAME] to indicate that symbol with an unknown name was encountered.
 *
 * Example of usage:
 * ```
 * class MyPair(i: Int, d: Double)
 *
 * object MyPairSerializer : KSerializer<MyPair> {
 *     // ... other methods omitted
 *
 *    fun deserialize(decoder: Decoder): MyPair {
 *        val composite = decoder.beginStructure(descriptor)
 *        var i: Int? = null
 *        var d: Double? = null
 *        while (true) {
 *            when (val index = composite.decodeElementIndex(descriptor)) {
 *                0 -> i = composite.decodeIntElement(descriptor, 0)
 *                1 -> d = composite.decodeDoubleElement(descriptor, 1)
 *                DECODE_DONE -> break // Input is over
 *                else -> error("Unexpected index: $index)
 *            }
 *        }
 *        composite.endStructure(descriptor)
 *        require(i != null && d != null)
 *        return MyPair(i, d)
 *    }
 * }
 * ```
 * This example is a rough equivalent of what serialization plugin generates for serializable pair class.
 *
 * The need in such a loop comes from unstructured nature of most serialization formats.
 * For example, JSON for the following input `{"d": 2.0, "i": 1}`, will first read `d` key with index `1`
 * and only after `i` with the index `0`.
 *
 * A potential implementation of this method for JSON format can be the following:
 * ```
 * fun decodeElementIndex(descriptor: SerialDescriptor): Int {
 *     // Ignore arrays
 *     val nextKey: String? = myStringJsonParser.nextKey()
 *     if (nextKey == null) return DECODE_DONE
 *     return descriptor.getElementIndex(nextKey) // getElementIndex can return UNKNOWN_NAME
 * }
 * ```
 *
 * If [decodeSequentially] returns `true`, the caller might skip calling this method.
 */
- (int32_t)decodeElementIndexDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("decodeElementIndex(descriptor:)")));

/**
 * Decodes a 32-bit IEEE 754 floating point value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.FLOAT] kind.
 */
- (float)decodeFloatElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeFloatElement(descriptor:index:)")));

/**
 * Returns [Decoder] for decoding an underlying type of a value class in an inline manner.
 * Serializable value class is described by the [child descriptor][SerialDescriptor.getElementDescriptor]
 * of given [descriptor] at [index].
 *
 * Namely, for the `@Serializable @JvmInline value class MyInt(val my: Int)`,
 * and `@Serializable class MyData(val myInt: MyInt)` the following sequence is used:
 * ```
 * thisDecoder.decodeInlineElement(MyData.serializer().descriptor, 0).decodeInt()
 * ```
 *
 * This method provides an opportunity for the optimization to avoid boxing of a carried value
 * and its invocation should be equivalent to the following:
 * ```
 * thisDecoder.decodeSerializableElement(MyData.serializer.descriptor, 0, MyInt.serializer())
 * ```
 *
 * Current decoder may return any other instance of [Decoder] class, depending on the provided descriptor.
 * For example, when this function is called on `Json` decoder with descriptor that has
 * `UInt.serializer().descriptor` at the given [index], the returned decoder is able
 * to decode unsigned integers.
 *
 * Note that this function returns [Decoder] instead of the [CompositeDecoder]
 * because value classes always have the single property.
 * Calling [Decoder.beginStructure] on returned instance leads to an unspecified behavior and, in general, is prohibited.
 *
 * @see Decoder.decodeInline
 * @see SerialDescriptor.getElementDescriptor
 */
- (id<KvidEmbedKotlinx_serialization_coreDecoder>)decodeInlineElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeInlineElement(descriptor:index:)")));

/**
 * Decodes a 32-bit integer value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.INT] kind.
 */
- (int32_t)decodeIntElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeIntElement(descriptor:index:)")));

/**
 * Decodes a 64-bit integer value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.LONG] kind.
 */
- (int64_t)decodeLongElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeLongElement(descriptor:index:)")));

/**
 * Decodes nullable value of the type [T] with the given [deserializer].
 *
 * If value at given [index] was already decoded with previous [decodeSerializableElement] call with the same index,
 * [previousValue] would contain a previously decoded value.
 * This parameter can be used to aggregate multiple values of the given property to the only one.
 * Implementation can safely ignore it and return a new value, efficiently using 'the last one wins' strategy,
 * or apply format-specific aggregating strategies, e.g. appending scattered Protobuf lists to a single one.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (id _Nullable)decodeNullableSerializableElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index deserializer:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy>)deserializer previousValue:(id _Nullable)previousValue __attribute__((swift_name("decodeNullableSerializableElement(descriptor:index:deserializer:previousValue:)")));

/**
 * Checks whether the current decoder supports strictly ordered decoding of the data
 * without calling to [decodeElementIndex].
 * If the method returns `true`, the caller might skip [decodeElementIndex] calls
 * and start invoking `decode*Element` directly, incrementing the index of the element one by one.
 * This method can be called by serializers (either generated or user-defined) as a performance optimization,
 * but there is no guarantee that the method will be ever called. Practically, it means that implementations
 * that may benefit from sequential decoding should also support a regular [decodeElementIndex]-based decoding as well.
 *
 * Example of usage:
 * ```
 * class MyPair(i: Int, d: Double)
 *
 * object MyPairSerializer : KSerializer<MyPair> {
 *     // ... other methods omitted
 *
 *    fun deserialize(decoder: Decoder): MyPair {
 *        val composite = decoder.beginStructure(descriptor)
 *        if (composite.decodeSequentially()) {
 *            val i = composite.decodeIntElement(descriptor, index = 0) // Mind the sequential indexing
 *            val d = composite.decodeIntElement(descriptor, index = 1)
 *            composite.endStructure(descriptor)
 *            return MyPair(i, d)
 *        } else {
 *            // Fallback to `decodeElementIndex` loop, refer to its documentation for details
 *        }
 *    }
 * }
 * ```
 * This example is a rough equivalent of what serialization plugin generates for serializable pair class.
 *
 * Sequential decoding is a performance optimization for formats with strictly ordered schema,
 * usually binary ones. Regular formats such as JSON or ProtoBuf cannot use this optimization,
 * because e.g. in the latter example, the same data can be represented both as
 * `{"i": 1, "d": 1.0}` and `{"d": 1.0, "i": 1}` (thus, unordered).
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
- (BOOL)decodeSequentially __attribute__((swift_name("decodeSequentially()")));

/**
 * Decodes value of the type [T] with the given [deserializer].
 *
 * Implementations of [CompositeDecoder] may use their format-specific deserializers
 * for particular data types, e.g. handle [ByteArray] specifically if format is binary.
 *
 * If value at given [index] was already decoded with previous [decodeSerializableElement] call with the same index,
 * [previousValue] would contain a previously decoded value.
 * This parameter can be used to aggregate multiple values of the given property to the only one.
 * Implementation can safely ignore it and return a new value, effectively using 'the last one wins' strategy,
 * or apply format-specific aggregating strategies, e.g. appending scattered Protobuf lists to a single one.
 */
- (id _Nullable)decodeSerializableElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index deserializer:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy>)deserializer previousValue:(id _Nullable)previousValue __attribute__((swift_name("decodeSerializableElement(descriptor:index:deserializer:previousValue:)")));

/**
 * Decodes a 16-bit short value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.SHORT] kind.
 */
- (int16_t)decodeShortElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeShortElement(descriptor:index:)")));

/**
 * Decodes a string value from the underlying input.
 * The resulting value is associated with the [descriptor] element at the given [index].
 * The element at the given index should have [PrimitiveKind.STRING] kind.
 */
- (NSString *)decodeStringElementDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor index:(int32_t)index __attribute__((swift_name("decodeStringElement(descriptor:index:)")));

/**
 * Denotes the end of the structure associated with current decoder.
 * For example, composite decoder of JSON format will expect (and parse)
 * a closing bracket in the underlying input.
 */
- (void)endStructureDescriptor:(id<KvidEmbedKotlinx_serialization_coreSerialDescriptor>)descriptor __attribute__((swift_name("endStructure(descriptor:)")));

/**
 * Context of the current decoding process, including contextual and polymorphic serialization and,
 * potentially, a format-specific configuration.
 */
@property (readonly) KvidEmbedKotlinx_serialization_coreSerializersModule *serializersModule __attribute__((swift_name("serializersModule")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinNothing")))
@interface KvidEmbedKotlinNothing : KvidEmbedBase
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinIntProgression.Companion")))
@interface KvidEmbedKotlinIntProgressionCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedKotlinIntProgressionCompanion *shared __attribute__((swift_name("shared")));
- (KvidEmbedKotlinIntProgression *)fromClosedRangeRangeStart:(int32_t)rangeStart rangeEnd:(int32_t)rangeEnd step:(int32_t)step __attribute__((swift_name("fromClosedRange(rangeStart:rangeEnd:step:)")));
@end

__attribute__((swift_name("KotlinIntIterator")))
@interface KvidEmbedKotlinIntIterator : KvidEmbedBase <KvidEmbedKotlinIterator>
- (instancetype)init __attribute__((swift_name("init()"))) __attribute__((objc_designated_initializer));
+ (instancetype)new __attribute__((availability(swift, unavailable, message="use object initializers instead")));
- (KvidEmbedInt *)next __attribute__((swift_name("next()")));
- (int32_t)nextInt __attribute__((swift_name("nextInt()")));
@end

__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("KotlinIntRange.Companion")))
@interface KvidEmbedKotlinIntRangeCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedKotlinIntRangeCompanion *shared __attribute__((swift_name("shared")));
@property (readonly) KvidEmbedKotlinIntRange *EMPTY __attribute__((swift_name("EMPTY")));
@end


/**
 * Class representing single JSON element.
 * Can be [JsonPrimitive], [JsonArray] or [JsonObject].
 *
 * [JsonElement.toString] properly prints JSON tree as valid JSON, taking into account quoted values and primitives.
 * Whole hierarchy is serializable, but only when used with [Json] as [JsonElement] is purely JSON-specific structure
 * which has a meaningful schemaless semantics only for JSON.
 *
 * The whole hierarchy is [serializable][Serializable] only by [Json] format.
 */
__attribute__((objc_subclassing_restricted))
__attribute__((swift_name("Kotlinx_serialization_jsonJsonElement.Companion")))
@interface KvidEmbedKotlinx_serialization_jsonJsonElementCompanion : KvidEmbedBase
+ (instancetype)alloc __attribute__((unavailable));

/**
 * Class representing single JSON element.
 * Can be [JsonPrimitive], [JsonArray] or [JsonObject].
 *
 * [JsonElement.toString] properly prints JSON tree as valid JSON, taking into account quoted values and primitives.
 * Whole hierarchy is serializable, but only when used with [Json] as [JsonElement] is purely JSON-specific structure
 * which has a meaningful schemaless semantics only for JSON.
 *
 * The whole hierarchy is [serializable][Serializable] only by [Json] format.
 */
+ (instancetype)allocWithZone:(struct _NSZone *)zone __attribute__((unavailable));
+ (instancetype)companion __attribute__((swift_name("init()")));
@property (class, readonly, getter=shared) KvidEmbedKotlinx_serialization_jsonJsonElementCompanion *shared __attribute__((swift_name("shared")));

/**
 * Class representing single JSON element.
 * Can be [JsonPrimitive], [JsonArray] or [JsonObject].
 *
 * [JsonElement.toString] properly prints JSON tree as valid JSON, taking into account quoted values and primitives.
 * Whole hierarchy is serializable, but only when used with [Json] as [JsonElement] is purely JSON-specific structure
 * which has a meaningful schemaless semantics only for JSON.
 *
 * The whole hierarchy is [serializable][Serializable] only by [Json] format.
 */
- (id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("serializer()")));
@end


/**
 * [SerializersModuleCollector] can introspect and accumulate content of any [SerializersModule] via [SerializersModule.dumpTo],
 * using a visitor-like pattern: [contextual] and [polymorphic] functions are invoked for each registered serializer.
 *
 * ### Not stable for inheritance
 *
 * `SerializersModuleCollector` interface is not stable for inheritance in 3rd party libraries, as new methods
 * might be added to this interface or contracts of the existing methods can be changed.
 *
 * @note annotations
 *   kotlinx.serialization.ExperimentalSerializationApi
*/
__attribute__((swift_name("Kotlinx_serialization_coreSerializersModuleCollector")))
@protocol KvidEmbedKotlinx_serialization_coreSerializersModuleCollector
@required

/**
 * Accept a provider, associated with generic [kClass] for contextual serialization.
 */
- (void)contextualKClass:(id<KvidEmbedKotlinKClass>)kClass provider:(id<KvidEmbedKotlinx_serialization_coreKSerializer> (^)(NSArray<id<KvidEmbedKotlinx_serialization_coreKSerializer>> *))provider __attribute__((swift_name("contextual(kClass:provider:)")));

/**
 * Accept a serializer, associated with [kClass] for contextual serialization.
 */
- (void)contextualKClass:(id<KvidEmbedKotlinKClass>)kClass serializer:(id<KvidEmbedKotlinx_serialization_coreKSerializer>)serializer __attribute__((swift_name("contextual(kClass:serializer:)")));

/**
 * Accept a serializer, associated with [actualClass] for polymorphic serialization.
 */
- (void)polymorphicBaseClass:(id<KvidEmbedKotlinKClass>)baseClass actualClass:(id<KvidEmbedKotlinKClass>)actualClass actualSerializer:(id<KvidEmbedKotlinx_serialization_coreKSerializer>)actualSerializer __attribute__((swift_name("polymorphic(baseClass:actualClass:actualSerializer:)")));

/**
 * Accept a default deserializer provider, associated with the [baseClass] for polymorphic deserialization.
 *
 * This function affect only deserialization process. To avoid confusion, it was deprecated and replaced with [polymorphicDefaultDeserializer].
 * To affect serialization process, use [SerializersModuleCollector.polymorphicDefaultSerializer].
 *
 * [defaultDeserializerProvider] is invoked when no polymorphic serializers associated with the `className`
 * in the scope of [baseClass] were found. `className` could be `null` for formats that support nullable class discriminators
 * (currently only `Json` with `useArrayPolymorphism` set to `false`).
 *
 * [defaultDeserializerProvider] can be stateful and lookup a serializer for the missing type dynamically.
 *
 * @see SerializersModuleCollector.polymorphicDefaultDeserializer
 * @see SerializersModuleCollector.polymorphicDefaultSerializer
 */
- (void)polymorphicDefaultBaseClass:(id<KvidEmbedKotlinKClass>)baseClass defaultDeserializerProvider:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy> _Nullable (^)(NSString * _Nullable))defaultDeserializerProvider __attribute__((swift_name("polymorphicDefault(baseClass:defaultDeserializerProvider:)"))) __attribute__((deprecated("Deprecated in favor of function with more precise name: polymorphicDefaultDeserializer")));

/**
 * Accept a default deserializer provider, associated with the [baseClass] for polymorphic deserialization.
 * [defaultDeserializerProvider] is invoked when no polymorphic serializers associated with the `className`
 * in the scope of [baseClass] were found. `className` could be `null` for formats that support nullable class discriminators
 * (currently only `Json` with `useArrayPolymorphism` set to `false`).
 *
 * Default deserializers provider affects only deserialization process. Serializers are accepted in the
 * [SerializersModuleCollector.polymorphicDefaultSerializer] method.
 *
 * [defaultDeserializerProvider] can be stateful and lookup a serializer for the missing type dynamically.
 */
- (void)polymorphicDefaultDeserializerBaseClass:(id<KvidEmbedKotlinKClass>)baseClass defaultDeserializerProvider:(id<KvidEmbedKotlinx_serialization_coreDeserializationStrategy> _Nullable (^)(NSString * _Nullable))defaultDeserializerProvider __attribute__((swift_name("polymorphicDefaultDeserializer(baseClass:defaultDeserializerProvider:)")));

/**
 * Accept a default serializer provider, associated with the [baseClass] for polymorphic serialization.
 * [defaultSerializerProvider] is invoked when no polymorphic serializers for `value` in the scope of [baseClass] were found.
 *
 * Default serializers provider affects only serialization process. Deserializers are accepted in the
 * [SerializersModuleCollector.polymorphicDefaultDeserializer] method.
 *
 * [defaultSerializerProvider] can be stateful and lookup a serializer for the missing type dynamically.
 */
- (void)polymorphicDefaultSerializerBaseClass:(id<KvidEmbedKotlinKClass>)baseClass defaultSerializerProvider:(id<KvidEmbedKotlinx_serialization_coreSerializationStrategy> _Nullable (^)(id))defaultSerializerProvider __attribute__((swift_name("polymorphicDefaultSerializer(baseClass:defaultSerializerProvider:)")));
@end

__attribute__((swift_name("KotlinKDeclarationContainer")))
@protocol KvidEmbedKotlinKDeclarationContainer
@required
@end

__attribute__((swift_name("KotlinKAnnotatedElement")))
@protocol KvidEmbedKotlinKAnnotatedElement
@required
@end


/**
 * @note annotations
 *   kotlin.SinceKotlin(version="1.1")
*/
__attribute__((swift_name("KotlinKClassifier")))
@protocol KvidEmbedKotlinKClassifier
@required
@end

__attribute__((swift_name("KotlinKClass")))
@protocol KvidEmbedKotlinKClass <KvidEmbedKotlinKDeclarationContainer, KvidEmbedKotlinKAnnotatedElement, KvidEmbedKotlinKClassifier>
@required

/**
 * @note annotations
 *   kotlin.SinceKotlin(version="1.1")
*/
- (BOOL)isInstanceValue:(id _Nullable)value __attribute__((swift_name("isInstance(value:)")));
@property (readonly) NSString * _Nullable qualifiedName __attribute__((swift_name("qualifiedName")));
@property (readonly) NSString * _Nullable simpleName __attribute__((swift_name("simpleName")));
@end

#pragma pop_macro("_Nullable_result")
#pragma clang diagnostic pop
NS_ASSUME_NONNULL_END
