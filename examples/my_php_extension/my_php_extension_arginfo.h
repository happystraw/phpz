/* This is a generated file, edit my_php_extension.stub.php instead.
 * Stub hash: 98ba40bbb0b33544378a7b9460ad3a7b95551e99 */

#include "zend_attributes.h"
#include "zend_constants.h"
#include "zend_enum.h"

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_hello, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_greet, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_increment, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, by, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_mapValues, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, mapper, IS_CALLABLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_MyPHPExt_makeSumClosure, 0, 0, Closure, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_MyPHPExt_makeCounter, 0, 0, Closure, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, start, IS_LONG, 0, "0")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, held, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_MyPHPExt_makeReference, 0, 1, Closure, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_serializeValue, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_unserializeValue, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, input, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, options, IS_ARRAY, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_checkSerializationOptions arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_encodeJson, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, partial, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_decodeJson, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, input, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, associative, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_exportValue arginfo_MyPHPExt_Test_serializeValue

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_dumpValue, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_writeOutput, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_checkJsonOptions arginfo_hello

#define arginfo_MyPHPExt_Test_checkStreams arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkSocketOptions, 0, 1, IS_VOID, 0)
	ZEND_ARG_INFO(0, stream)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_MyPHPExt_Test_openStream, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_openPersistentStream arginfo_MyPHPExt_Test_openStream

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkPersistentStreams, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_openStreamDir arginfo_MyPHPExt_Test_openStream

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readStreamDir, 0, 1, IS_STRING, 1)
	ZEND_ARG_INFO(0, resource)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_rewindStreamDir, 0, 1, IS_VOID, 0)
	ZEND_ARG_INFO(0, resource)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readStream, 0, 2, IS_STRING, 0)
	ZEND_ARG_INFO(0, resource)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_nullableStream, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, resource, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_optionalStream, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, resource, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_optionalNullableStream arginfo_MyPHPExt_Test_optionalStream

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_closeStream, 0, 1, IS_LONG, 0)
	ZEND_ARG_INFO(0, resource)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_syncStream arginfo_MyPHPExt_Test_rewindStreamDir

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkStreamFailures, 0, 2, IS_VOID, 0)
	ZEND_ARG_INFO(0, source)
	ZEND_ARG_INFO(0, destination)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_typedArgument, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, single, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_optionalTypedArgument, 0, 2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, single, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, value, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkArgumentDeclaration, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, value, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkStringArguments, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkZvalStrings, 0, 2, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, fixture, IS_OBJECT, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkStringWriteFailure, 0, 3, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, fixture, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, exception, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_checkZendStrings arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkNativeTsrmThreads, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_objectView, 0, 2, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, purpose, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readObjectNative, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_writeObjectNative, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, input, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkCallIfExists, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_OBJECT, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_objectFromArray, 0, 1, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, properties, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_objectWithProperties, 0, 2, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, properties, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_objectDimension, 0, 4, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, action, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, input, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkObjectViews, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, empty, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkWriteOwnership, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, immutable, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_checkArrayCallbacks arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readLastError, 0, 1, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, clear_exception, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_rethrowPendingException arginfo_hello

#define arginfo_MyPHPExt_Test_reportPendingException arginfo_MyPHPExt_Test_checkNativeTsrmThreads

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkExceptionBoundary, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkArrayHashTable, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, references, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_isArrayList, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, source, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_arrayToList, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, source, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_iterateArray, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_lookupKey, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, symtable, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_storeKey, 0, 3, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_deleteKey, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, values, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, key, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_iterateWhileMutating, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_buildList, 0, 3, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, capacity, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkObjectPropertyHandlers, 0, 0, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, lazy, IS_OBJECT, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkObjectCreation, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, stage, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_separateArray arginfo_MyPHPExt_Test_iterateArray

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_compareArrays, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, left, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, right, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, ordered, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, strict, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_setSlicedKeys arginfo_MyPHPExt_Test_iterateWhileMutating

#define arginfo_MyPHPExt_Test_checkArraySort arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_copyArray, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, source, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_mergeArray, 0, 3, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, source, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, overwrite, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_constructObject, 0, 3, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, args, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, guarded, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_initObject, 0, 1, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_cloneObject, 0, 1, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_objectProperties, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, standard, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_hasObjectProperty, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, standard, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_enumCase, 0, 2, IS_OBJECT, 1)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, case, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_lookupClass, 0, 2, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, autoload, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readStaticProperty, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, silent, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_checkConstantMetadata arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readConstant, 0, 2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, silent, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_readClassConstant arginfo_MyPHPExt_Test_readStaticProperty

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_setMixedProperty, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_setMixedReferenceProperty, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, api, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_newObject, 0, 4, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO(0, bare, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, positional, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, named_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, guarded, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_failNextFallible arginfo_MyPHPExt_Test_checkObjectCreation

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_castValue, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, convert, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_castReferenceValue, 0, 3, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, convert, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkedNamedArguments, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, age, IS_LONG, 0, "2")
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_collectArguments, 0, 0, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, name, IS_LONG, 0, "1")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, age, IS_LONG, 0, "2")
	ZEND_ARG_VARIADIC_TYPE_INFO(0, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_collectReferenceArguments, 0, 0, IS_ARRAY, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(1, args, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_invokeArguments, 0, 5, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, positional, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, named_params, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, guarded, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_invokeTyped, 0, 2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, target, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, value, IS_LONG, 0, "42")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_invokeImported, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, operation, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, input, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_makeHandlerClosure arginfo_MyPHPExt_makeSumClosure

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_MyPHPExt_Test_makeFnClosure, 0, 0, Closure, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, kind, IS_STRING, 0, "\"sum\"")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_MyPHPExt_Test_wrapClosure, 0, 1, Closure, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, object, IS_OBJECT, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, class, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_allocatorBailout arginfo_hello

#define arginfo_MyPHPExt_Test_allocatorAlignment arginfo_MyPHPExt_Test_checkNativeTsrmThreads

#define arginfo_MyPHPExt_Test_nativeOutOfMemory arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_guardResources, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, label, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, callback, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, fail, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_superglobalsSnapshot arginfo_MyPHPExt_Test_iterateWhileMutating

#define arginfo_MyPHPExt_Test_mutateSuperglobals arginfo_hello

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_referenceArgument, 0, 4, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, single, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_createReference, 1, 2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_makeReference, 1, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_checkReferenceRelease, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, class, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_setReference, 0, 3, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, target, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_setReferenceSelf, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(1, target, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_markOptionalReference, 0, 0, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(1, value, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_createReferenceCopy, 1, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(1, source, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_optionalReferenceArgument, 0, 3, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, mode, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, single, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(1, value, IS_MIXED, 0, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_createResource, 0, 2, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, number, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, other, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_readResource, 0, 2, IS_LONG, 0)
	ZEND_ARG_INFO(0, resource)
	ZEND_ARG_TYPE_INFO(0, other, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_MyPHPExt_Test_closeResource arginfo_MyPHPExt_Test_rewindStreamDir

#define arginfo_MyPHPExt_Test_resourceTypeName arginfo_MyPHPExt_Test_readStreamDir

#define arginfo_MyPHPExt_Test_checkResourceRelease arginfo_MyPHPExt_Test_checkNativeTsrmThreads

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_resourceDestructions, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_iterateObject, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, limit, IS_LONG, 0, "-1")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_MyPHPExt_Test_incrementObjectIterator, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, object, IS_OBJECT, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_ClosureCounter___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_ClosureCounter___invoke, 0, 0, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, step, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_ClosureRef___construct arginfo_class_MyPHPExt_ClosureCounter___construct

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_ClosureRef___invoke, 1, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Identifiable_getId arginfo_MyPHPExt_Test_resourceDestructions

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Tag___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, description, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Entity___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Entity_getId arginfo_MyPHPExt_Test_resourceDestructions

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Entity_label, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_User___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, age, IS_LONG, 1, "null")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, role, MyPHPExt\\Role, 0, "MyPHPExt\\Role::User")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, status, MyPHPExt\\Status, 0, "MyPHPExt\\Status::Active")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_User_label arginfo_class_MyPHPExt_Entity_label

#define arginfo_class_MyPHPExt_User___toString arginfo_class_MyPHPExt_Entity_label

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_BigInteger___construct, 0, 0, 0)
	ZEND_ARG_TYPE_MASK(0, value, MAY_BE_LONG|MAY_BE_STRING, "0")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_BigInteger_value arginfo_class_MyPHPExt_Entity_label

#define arginfo_class_MyPHPExt_BigInteger___toString arginfo_class_MyPHPExt_Entity_label

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Counter___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, value, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Counter_increment, 0, 0, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, by, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Counter_decrement arginfo_class_MyPHPExt_Counter_increment

#define arginfo_class_MyPHPExt_Counter_value arginfo_MyPHPExt_Test_resourceDestructions

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Counter_reset, 0, 0, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, value, IS_LONG, 0, "0")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Dumper_dump, 0, 0, IS_VOID, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, values, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Collection___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, values, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Collection_toArray arginfo_MyPHPExt_Test_iterateWhileMutating

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Collection_offsetExists, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Collection_offsetGet, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Collection_offsetSet, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Collection_offsetUnset, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Collection_count arginfo_MyPHPExt_Test_resourceDestructions

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Collection_current, 0, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Collection_key arginfo_class_MyPHPExt_Collection_current

#define arginfo_class_MyPHPExt_Collection_next arginfo_hello

#define arginfo_class_MyPHPExt_Collection_rewind arginfo_hello

#define arginfo_class_MyPHPExt_Collection_valid arginfo_MyPHPExt_Test_checkNativeTsrmThreads

#define arginfo_class_MyPHPExt_Config_greeting arginfo_class_MyPHPExt_Entity_label

#define arginfo_class_MyPHPExt_Config_maxUsers arginfo_MyPHPExt_Test_resourceDestructions

#define arginfo_class_MyPHPExt_Config_debugEnabled arginfo_MyPHPExt_Test_checkNativeTsrmThreads

#define arginfo_class_MyPHPExt_Config_mode arginfo_class_MyPHPExt_Entity_label

#define arginfo_class_MyPHPExt_Metrics_snapshot arginfo_MyPHPExt_Test_iterateWhileMutating

#define arginfo_class_MyPHPExt_Metrics_reset arginfo_hello

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Test_NewValue___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, first, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, second, IS_LONG, 0, "7")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, fail, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Test_NewValue_values arginfo_MyPHPExt_Test_iterateWhileMutating

#define arginfo_class_MyPHPExt_Test_NewValue___destruct arginfo_class_MyPHPExt_ClosureCounter___construct

#define arginfo_class_MyPHPExt_Test_FallibleValue_value arginfo_MyPHPExt_Test_resourceDestructions

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Test_SerializableValue___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_MyPHPExt_Test_SerializableValue_value arginfo_MyPHPExt_Test_resourceDestructions

#define arginfo_class_MyPHPExt_Test_SerializableValue___serialize arginfo_MyPHPExt_Test_iterateWhileMutating

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Test_SerializableValue___unserialize, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_MyPHPExt_Test_GcNode___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, first, IS_MIXED, 0, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, second, IS_MIXED, 0, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, callback, IS_CALLABLE, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_MyPHPExt_Test_GcNode_invokeCallback, 0, 1, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_MIXED, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, guarded, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

ZEND_FUNCTION(hello);
ZEND_FUNCTION(greet);
ZEND_FUNCTION(MyPHPExt_increment);
ZEND_FUNCTION(MyPHPExt_mapValues);
ZEND_FUNCTION(MyPHPExt_makeSumClosure);
ZEND_FUNCTION(MyPHPExt_makeCounter);
ZEND_FUNCTION(MyPHPExt_makeReference);
ZEND_FUNCTION(MyPHPExt_Test_serializeValue);
ZEND_FUNCTION(MyPHPExt_Test_unserializeValue);
ZEND_FUNCTION(MyPHPExt_Test_checkSerializationOptions);
ZEND_FUNCTION(MyPHPExt_Test_encodeJson);
ZEND_FUNCTION(MyPHPExt_Test_decodeJson);
ZEND_FUNCTION(MyPHPExt_Test_exportValue);
ZEND_FUNCTION(MyPHPExt_Test_dumpValue);
ZEND_FUNCTION(MyPHPExt_Test_writeOutput);
ZEND_FUNCTION(MyPHPExt_Test_checkJsonOptions);
ZEND_FUNCTION(MyPHPExt_Test_checkStreams);
ZEND_FUNCTION(MyPHPExt_Test_checkSocketOptions);
ZEND_FUNCTION(MyPHPExt_Test_openStream);
ZEND_FUNCTION(MyPHPExt_Test_openPersistentStream);
ZEND_FUNCTION(MyPHPExt_Test_checkPersistentStreams);
ZEND_FUNCTION(MyPHPExt_Test_openStreamDir);
ZEND_FUNCTION(MyPHPExt_Test_readStreamDir);
ZEND_FUNCTION(MyPHPExt_Test_rewindStreamDir);
ZEND_FUNCTION(MyPHPExt_Test_readStream);
ZEND_FUNCTION(MyPHPExt_Test_nullableStream);
ZEND_FUNCTION(MyPHPExt_Test_optionalStream);
ZEND_FUNCTION(MyPHPExt_Test_optionalNullableStream);
ZEND_FUNCTION(MyPHPExt_Test_closeStream);
ZEND_FUNCTION(MyPHPExt_Test_syncStream);
ZEND_FUNCTION(MyPHPExt_Test_checkStreamFailures);
ZEND_FUNCTION(MyPHPExt_Test_typedArgument);
ZEND_FUNCTION(MyPHPExt_Test_optionalTypedArgument);
ZEND_FUNCTION(MyPHPExt_Test_checkArgumentDeclaration);
ZEND_FUNCTION(MyPHPExt_Test_checkStringArguments);
ZEND_FUNCTION(MyPHPExt_Test_checkZvalStrings);
ZEND_FUNCTION(MyPHPExt_Test_checkStringWriteFailure);
ZEND_FUNCTION(MyPHPExt_Test_checkZendStrings);
ZEND_FUNCTION(MyPHPExt_Test_checkNativeTsrmThreads);
ZEND_FUNCTION(MyPHPExt_Test_objectView);
ZEND_FUNCTION(MyPHPExt_Test_readObjectNative);
ZEND_FUNCTION(MyPHPExt_Test_writeObjectNative);
ZEND_FUNCTION(MyPHPExt_Test_checkCallIfExists);
ZEND_FUNCTION(MyPHPExt_Test_objectFromArray);
ZEND_FUNCTION(MyPHPExt_Test_objectWithProperties);
ZEND_FUNCTION(MyPHPExt_Test_objectDimension);
ZEND_FUNCTION(MyPHPExt_Test_checkObjectViews);
ZEND_FUNCTION(MyPHPExt_Test_checkWriteOwnership);
ZEND_FUNCTION(MyPHPExt_Test_checkArrayCallbacks);
ZEND_FUNCTION(MyPHPExt_Test_readLastError);
ZEND_FUNCTION(MyPHPExt_Test_rethrowPendingException);
ZEND_FUNCTION(MyPHPExt_Test_reportPendingException);
ZEND_FUNCTION(MyPHPExt_Test_checkExceptionBoundary);
ZEND_FUNCTION(MyPHPExt_Test_checkArrayHashTable);
ZEND_FUNCTION(MyPHPExt_Test_isArrayList);
ZEND_FUNCTION(MyPHPExt_Test_arrayToList);
ZEND_FUNCTION(MyPHPExt_Test_iterateArray);
ZEND_FUNCTION(MyPHPExt_Test_lookupKey);
ZEND_FUNCTION(MyPHPExt_Test_storeKey);
ZEND_FUNCTION(MyPHPExt_Test_deleteKey);
ZEND_FUNCTION(MyPHPExt_Test_iterateWhileMutating);
ZEND_FUNCTION(MyPHPExt_Test_buildList);
ZEND_FUNCTION(MyPHPExt_Test_checkObjectPropertyHandlers);
ZEND_FUNCTION(MyPHPExt_Test_checkObjectCreation);
ZEND_FUNCTION(MyPHPExt_Test_separateArray);
ZEND_FUNCTION(MyPHPExt_Test_compareArrays);
ZEND_FUNCTION(MyPHPExt_Test_setSlicedKeys);
ZEND_FUNCTION(MyPHPExt_Test_checkArraySort);
ZEND_FUNCTION(MyPHPExt_Test_copyArray);
ZEND_FUNCTION(MyPHPExt_Test_mergeArray);
ZEND_FUNCTION(MyPHPExt_Test_constructObject);
ZEND_FUNCTION(MyPHPExt_Test_initObject);
ZEND_FUNCTION(MyPHPExt_Test_cloneObject);
ZEND_FUNCTION(MyPHPExt_Test_objectProperties);
ZEND_FUNCTION(MyPHPExt_Test_hasObjectProperty);
ZEND_FUNCTION(MyPHPExt_Test_enumCase);
ZEND_FUNCTION(MyPHPExt_Test_lookupClass);
ZEND_FUNCTION(MyPHPExt_Test_readStaticProperty);
ZEND_FUNCTION(MyPHPExt_Test_checkConstantMetadata);
ZEND_FUNCTION(MyPHPExt_Test_readConstant);
ZEND_FUNCTION(MyPHPExt_Test_readClassConstant);
ZEND_FUNCTION(MyPHPExt_Test_setMixedProperty);
ZEND_FUNCTION(MyPHPExt_Test_setMixedReferenceProperty);
ZEND_FUNCTION(MyPHPExt_Test_newObject);
ZEND_FUNCTION(MyPHPExt_Test_failNextFallible);
ZEND_FUNCTION(MyPHPExt_Test_castValue);
ZEND_FUNCTION(MyPHPExt_Test_castReferenceValue);
ZEND_FUNCTION(MyPHPExt_Test_checkedNamedArguments);
ZEND_FUNCTION(MyPHPExt_Test_collectArguments);
ZEND_FUNCTION(MyPHPExt_Test_collectReferenceArguments);
ZEND_FUNCTION(MyPHPExt_Test_invokeArguments);
ZEND_FUNCTION(MyPHPExt_Test_invokeTyped);
ZEND_FUNCTION(MyPHPExt_Test_invokeImported);
ZEND_FUNCTION(MyPHPExt_Test_makeHandlerClosure);
ZEND_FUNCTION(MyPHPExt_Test_makeFnClosure);
ZEND_FUNCTION(MyPHPExt_Test_wrapClosure);
ZEND_FUNCTION(MyPHPExt_Test_allocatorBailout);
ZEND_FUNCTION(MyPHPExt_Test_allocatorAlignment);
ZEND_FUNCTION(MyPHPExt_Test_nativeOutOfMemory);
ZEND_FUNCTION(MyPHPExt_Test_guardResources);
ZEND_FUNCTION(MyPHPExt_Test_superglobalsSnapshot);
ZEND_FUNCTION(MyPHPExt_Test_mutateSuperglobals);
ZEND_FUNCTION(MyPHPExt_Test_referenceArgument);
ZEND_FUNCTION(MyPHPExt_Test_createReference);
ZEND_FUNCTION(MyPHPExt_Test_makeReference);
ZEND_FUNCTION(MyPHPExt_Test_checkReferenceRelease);
ZEND_FUNCTION(MyPHPExt_Test_setReference);
ZEND_FUNCTION(MyPHPExt_Test_setReferenceSelf);
ZEND_FUNCTION(MyPHPExt_Test_markOptionalReference);
ZEND_FUNCTION(MyPHPExt_Test_createReferenceCopy);
ZEND_FUNCTION(MyPHPExt_Test_optionalReferenceArgument);
ZEND_FUNCTION(MyPHPExt_Test_createResource);
ZEND_FUNCTION(MyPHPExt_Test_readResource);
ZEND_FUNCTION(MyPHPExt_Test_closeResource);
ZEND_FUNCTION(MyPHPExt_Test_resourceTypeName);
ZEND_FUNCTION(MyPHPExt_Test_checkResourceRelease);
ZEND_FUNCTION(MyPHPExt_Test_resourceDestructions);
ZEND_FUNCTION(MyPHPExt_Test_iterateObject);
ZEND_FUNCTION(MyPHPExt_Test_incrementObjectIterator);
ZEND_METHOD(MyPHPExt_ClosureCounter, __construct);
ZEND_METHOD(MyPHPExt_ClosureCounter, __invoke);
ZEND_METHOD(MyPHPExt_ClosureRef, __construct);
ZEND_METHOD(MyPHPExt_ClosureRef, __invoke);
ZEND_METHOD(MyPHPExt_Tag, __construct);
ZEND_METHOD(MyPHPExt_Entity, __construct);
ZEND_METHOD(MyPHPExt_Entity, getId);
ZEND_METHOD(MyPHPExt_User, __construct);
ZEND_METHOD(MyPHPExt_User, label);
ZEND_METHOD(MyPHPExt_BigInteger, __construct);
ZEND_METHOD(MyPHPExt_BigInteger, value);
ZEND_METHOD(MyPHPExt_Counter, __construct);
ZEND_METHOD(MyPHPExt_Counter, increment);
ZEND_METHOD(MyPHPExt_Counter, decrement);
ZEND_METHOD(MyPHPExt_Counter, value);
ZEND_METHOD(MyPHPExt_Counter, reset);
ZEND_METHOD(MyPHPExt_Dumper, dump);
ZEND_METHOD(MyPHPExt_Collection, __construct);
ZEND_METHOD(MyPHPExt_Collection, toArray);
ZEND_METHOD(MyPHPExt_Collection, offsetExists);
ZEND_METHOD(MyPHPExt_Collection, offsetGet);
ZEND_METHOD(MyPHPExt_Collection, offsetSet);
ZEND_METHOD(MyPHPExt_Collection, offsetUnset);
ZEND_METHOD(MyPHPExt_Collection, count);
ZEND_METHOD(MyPHPExt_Collection, current);
ZEND_METHOD(MyPHPExt_Collection, key);
ZEND_METHOD(MyPHPExt_Collection, next);
ZEND_METHOD(MyPHPExt_Collection, rewind);
ZEND_METHOD(MyPHPExt_Collection, valid);
ZEND_METHOD(MyPHPExt_Config, greeting);
ZEND_METHOD(MyPHPExt_Config, maxUsers);
ZEND_METHOD(MyPHPExt_Config, debugEnabled);
ZEND_METHOD(MyPHPExt_Config, mode);
ZEND_METHOD(MyPHPExt_Metrics, snapshot);
ZEND_METHOD(MyPHPExt_Metrics, reset);
ZEND_METHOD(MyPHPExt_Test_NewValue, __construct);
ZEND_METHOD(MyPHPExt_Test_NewValue, values);
ZEND_METHOD(MyPHPExt_Test_NewValue, __destruct);
ZEND_METHOD(MyPHPExt_Test_FallibleValue, value);
ZEND_METHOD(MyPHPExt_Test_SerializableValue, __construct);
ZEND_METHOD(MyPHPExt_Test_SerializableValue, value);
ZEND_METHOD(MyPHPExt_Test_SerializableValue, __serialize);
ZEND_METHOD(MyPHPExt_Test_SerializableValue, __unserialize);
ZEND_METHOD(MyPHPExt_Test_GcNode, __construct);
ZEND_METHOD(MyPHPExt_Test_GcNode, invokeCallback);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(hello, arginfo_hello)
	ZEND_FE(greet, arginfo_greet)
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "increment"), zif_MyPHPExt_increment, arginfo_MyPHPExt_increment, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "increment"), zif_MyPHPExt_increment, arginfo_MyPHPExt_increment, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "mapValues"), zif_MyPHPExt_mapValues, arginfo_MyPHPExt_mapValues, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "mapValues"), zif_MyPHPExt_mapValues, arginfo_MyPHPExt_mapValues, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeSumClosure"), zif_MyPHPExt_makeSumClosure, arginfo_MyPHPExt_makeSumClosure, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeSumClosure"), zif_MyPHPExt_makeSumClosure, arginfo_MyPHPExt_makeSumClosure, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeCounter"), zif_MyPHPExt_makeCounter, arginfo_MyPHPExt_makeCounter, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeCounter"), zif_MyPHPExt_makeCounter, arginfo_MyPHPExt_makeCounter, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeReference"), zif_MyPHPExt_makeReference, arginfo_MyPHPExt_makeReference, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt", "makeReference"), zif_MyPHPExt_makeReference, arginfo_MyPHPExt_makeReference, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "serializeValue"), zif_MyPHPExt_Test_serializeValue, arginfo_MyPHPExt_Test_serializeValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "serializeValue"), zif_MyPHPExt_Test_serializeValue, arginfo_MyPHPExt_Test_serializeValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "unserializeValue"), zif_MyPHPExt_Test_unserializeValue, arginfo_MyPHPExt_Test_unserializeValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "unserializeValue"), zif_MyPHPExt_Test_unserializeValue, arginfo_MyPHPExt_Test_unserializeValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkSerializationOptions"), zif_MyPHPExt_Test_checkSerializationOptions, arginfo_MyPHPExt_Test_checkSerializationOptions, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkSerializationOptions"), zif_MyPHPExt_Test_checkSerializationOptions, arginfo_MyPHPExt_Test_checkSerializationOptions, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "encodeJson"), zif_MyPHPExt_Test_encodeJson, arginfo_MyPHPExt_Test_encodeJson, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "encodeJson"), zif_MyPHPExt_Test_encodeJson, arginfo_MyPHPExt_Test_encodeJson, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "decodeJson"), zif_MyPHPExt_Test_decodeJson, arginfo_MyPHPExt_Test_decodeJson, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "decodeJson"), zif_MyPHPExt_Test_decodeJson, arginfo_MyPHPExt_Test_decodeJson, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "exportValue"), zif_MyPHPExt_Test_exportValue, arginfo_MyPHPExt_Test_exportValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "exportValue"), zif_MyPHPExt_Test_exportValue, arginfo_MyPHPExt_Test_exportValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "dumpValue"), zif_MyPHPExt_Test_dumpValue, arginfo_MyPHPExt_Test_dumpValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "dumpValue"), zif_MyPHPExt_Test_dumpValue, arginfo_MyPHPExt_Test_dumpValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "writeOutput"), zif_MyPHPExt_Test_writeOutput, arginfo_MyPHPExt_Test_writeOutput, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "writeOutput"), zif_MyPHPExt_Test_writeOutput, arginfo_MyPHPExt_Test_writeOutput, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkJsonOptions"), zif_MyPHPExt_Test_checkJsonOptions, arginfo_MyPHPExt_Test_checkJsonOptions, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkJsonOptions"), zif_MyPHPExt_Test_checkJsonOptions, arginfo_MyPHPExt_Test_checkJsonOptions, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStreams"), zif_MyPHPExt_Test_checkStreams, arginfo_MyPHPExt_Test_checkStreams, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStreams"), zif_MyPHPExt_Test_checkStreams, arginfo_MyPHPExt_Test_checkStreams, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkSocketOptions"), zif_MyPHPExt_Test_checkSocketOptions, arginfo_MyPHPExt_Test_checkSocketOptions, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkSocketOptions"), zif_MyPHPExt_Test_checkSocketOptions, arginfo_MyPHPExt_Test_checkSocketOptions, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openStream"), zif_MyPHPExt_Test_openStream, arginfo_MyPHPExt_Test_openStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openStream"), zif_MyPHPExt_Test_openStream, arginfo_MyPHPExt_Test_openStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openPersistentStream"), zif_MyPHPExt_Test_openPersistentStream, arginfo_MyPHPExt_Test_openPersistentStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openPersistentStream"), zif_MyPHPExt_Test_openPersistentStream, arginfo_MyPHPExt_Test_openPersistentStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkPersistentStreams"), zif_MyPHPExt_Test_checkPersistentStreams, arginfo_MyPHPExt_Test_checkPersistentStreams, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkPersistentStreams"), zif_MyPHPExt_Test_checkPersistentStreams, arginfo_MyPHPExt_Test_checkPersistentStreams, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openStreamDir"), zif_MyPHPExt_Test_openStreamDir, arginfo_MyPHPExt_Test_openStreamDir, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "openStreamDir"), zif_MyPHPExt_Test_openStreamDir, arginfo_MyPHPExt_Test_openStreamDir, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStreamDir"), zif_MyPHPExt_Test_readStreamDir, arginfo_MyPHPExt_Test_readStreamDir, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStreamDir"), zif_MyPHPExt_Test_readStreamDir, arginfo_MyPHPExt_Test_readStreamDir, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "rewindStreamDir"), zif_MyPHPExt_Test_rewindStreamDir, arginfo_MyPHPExt_Test_rewindStreamDir, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "rewindStreamDir"), zif_MyPHPExt_Test_rewindStreamDir, arginfo_MyPHPExt_Test_rewindStreamDir, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStream"), zif_MyPHPExt_Test_readStream, arginfo_MyPHPExt_Test_readStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStream"), zif_MyPHPExt_Test_readStream, arginfo_MyPHPExt_Test_readStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "nullableStream"), zif_MyPHPExt_Test_nullableStream, arginfo_MyPHPExt_Test_nullableStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "nullableStream"), zif_MyPHPExt_Test_nullableStream, arginfo_MyPHPExt_Test_nullableStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalStream"), zif_MyPHPExt_Test_optionalStream, arginfo_MyPHPExt_Test_optionalStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalStream"), zif_MyPHPExt_Test_optionalStream, arginfo_MyPHPExt_Test_optionalStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalNullableStream"), zif_MyPHPExt_Test_optionalNullableStream, arginfo_MyPHPExt_Test_optionalNullableStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalNullableStream"), zif_MyPHPExt_Test_optionalNullableStream, arginfo_MyPHPExt_Test_optionalNullableStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "closeStream"), zif_MyPHPExt_Test_closeStream, arginfo_MyPHPExt_Test_closeStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "closeStream"), zif_MyPHPExt_Test_closeStream, arginfo_MyPHPExt_Test_closeStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "syncStream"), zif_MyPHPExt_Test_syncStream, arginfo_MyPHPExt_Test_syncStream, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "syncStream"), zif_MyPHPExt_Test_syncStream, arginfo_MyPHPExt_Test_syncStream, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStreamFailures"), zif_MyPHPExt_Test_checkStreamFailures, arginfo_MyPHPExt_Test_checkStreamFailures, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStreamFailures"), zif_MyPHPExt_Test_checkStreamFailures, arginfo_MyPHPExt_Test_checkStreamFailures, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "typedArgument"), zif_MyPHPExt_Test_typedArgument, arginfo_MyPHPExt_Test_typedArgument, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "typedArgument"), zif_MyPHPExt_Test_typedArgument, arginfo_MyPHPExt_Test_typedArgument, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalTypedArgument"), zif_MyPHPExt_Test_optionalTypedArgument, arginfo_MyPHPExt_Test_optionalTypedArgument, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalTypedArgument"), zif_MyPHPExt_Test_optionalTypedArgument, arginfo_MyPHPExt_Test_optionalTypedArgument, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArgumentDeclaration"), zif_MyPHPExt_Test_checkArgumentDeclaration, arginfo_MyPHPExt_Test_checkArgumentDeclaration, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArgumentDeclaration"), zif_MyPHPExt_Test_checkArgumentDeclaration, arginfo_MyPHPExt_Test_checkArgumentDeclaration, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStringArguments"), zif_MyPHPExt_Test_checkStringArguments, arginfo_MyPHPExt_Test_checkStringArguments, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStringArguments"), zif_MyPHPExt_Test_checkStringArguments, arginfo_MyPHPExt_Test_checkStringArguments, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkZvalStrings"), zif_MyPHPExt_Test_checkZvalStrings, arginfo_MyPHPExt_Test_checkZvalStrings, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkZvalStrings"), zif_MyPHPExt_Test_checkZvalStrings, arginfo_MyPHPExt_Test_checkZvalStrings, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStringWriteFailure"), zif_MyPHPExt_Test_checkStringWriteFailure, arginfo_MyPHPExt_Test_checkStringWriteFailure, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkStringWriteFailure"), zif_MyPHPExt_Test_checkStringWriteFailure, arginfo_MyPHPExt_Test_checkStringWriteFailure, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkZendStrings"), zif_MyPHPExt_Test_checkZendStrings, arginfo_MyPHPExt_Test_checkZendStrings, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkZendStrings"), zif_MyPHPExt_Test_checkZendStrings, arginfo_MyPHPExt_Test_checkZendStrings, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkNativeTsrmThreads"), zif_MyPHPExt_Test_checkNativeTsrmThreads, arginfo_MyPHPExt_Test_checkNativeTsrmThreads, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkNativeTsrmThreads"), zif_MyPHPExt_Test_checkNativeTsrmThreads, arginfo_MyPHPExt_Test_checkNativeTsrmThreads, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectView"), zif_MyPHPExt_Test_objectView, arginfo_MyPHPExt_Test_objectView, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectView"), zif_MyPHPExt_Test_objectView, arginfo_MyPHPExt_Test_objectView, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readObjectNative"), zif_MyPHPExt_Test_readObjectNative, arginfo_MyPHPExt_Test_readObjectNative, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readObjectNative"), zif_MyPHPExt_Test_readObjectNative, arginfo_MyPHPExt_Test_readObjectNative, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "writeObjectNative"), zif_MyPHPExt_Test_writeObjectNative, arginfo_MyPHPExt_Test_writeObjectNative, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "writeObjectNative"), zif_MyPHPExt_Test_writeObjectNative, arginfo_MyPHPExt_Test_writeObjectNative, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkCallIfExists"), zif_MyPHPExt_Test_checkCallIfExists, arginfo_MyPHPExt_Test_checkCallIfExists, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkCallIfExists"), zif_MyPHPExt_Test_checkCallIfExists, arginfo_MyPHPExt_Test_checkCallIfExists, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectFromArray"), zif_MyPHPExt_Test_objectFromArray, arginfo_MyPHPExt_Test_objectFromArray, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectFromArray"), zif_MyPHPExt_Test_objectFromArray, arginfo_MyPHPExt_Test_objectFromArray, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectWithProperties"), zif_MyPHPExt_Test_objectWithProperties, arginfo_MyPHPExt_Test_objectWithProperties, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectWithProperties"), zif_MyPHPExt_Test_objectWithProperties, arginfo_MyPHPExt_Test_objectWithProperties, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectDimension"), zif_MyPHPExt_Test_objectDimension, arginfo_MyPHPExt_Test_objectDimension, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectDimension"), zif_MyPHPExt_Test_objectDimension, arginfo_MyPHPExt_Test_objectDimension, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectViews"), zif_MyPHPExt_Test_checkObjectViews, arginfo_MyPHPExt_Test_checkObjectViews, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectViews"), zif_MyPHPExt_Test_checkObjectViews, arginfo_MyPHPExt_Test_checkObjectViews, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkWriteOwnership"), zif_MyPHPExt_Test_checkWriteOwnership, arginfo_MyPHPExt_Test_checkWriteOwnership, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkWriteOwnership"), zif_MyPHPExt_Test_checkWriteOwnership, arginfo_MyPHPExt_Test_checkWriteOwnership, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArrayCallbacks"), zif_MyPHPExt_Test_checkArrayCallbacks, arginfo_MyPHPExt_Test_checkArrayCallbacks, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArrayCallbacks"), zif_MyPHPExt_Test_checkArrayCallbacks, arginfo_MyPHPExt_Test_checkArrayCallbacks, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readLastError"), zif_MyPHPExt_Test_readLastError, arginfo_MyPHPExt_Test_readLastError, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readLastError"), zif_MyPHPExt_Test_readLastError, arginfo_MyPHPExt_Test_readLastError, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "rethrowPendingException"), zif_MyPHPExt_Test_rethrowPendingException, arginfo_MyPHPExt_Test_rethrowPendingException, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "rethrowPendingException"), zif_MyPHPExt_Test_rethrowPendingException, arginfo_MyPHPExt_Test_rethrowPendingException, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "reportPendingException"), zif_MyPHPExt_Test_reportPendingException, arginfo_MyPHPExt_Test_reportPendingException, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "reportPendingException"), zif_MyPHPExt_Test_reportPendingException, arginfo_MyPHPExt_Test_reportPendingException, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkExceptionBoundary"), zif_MyPHPExt_Test_checkExceptionBoundary, arginfo_MyPHPExt_Test_checkExceptionBoundary, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkExceptionBoundary"), zif_MyPHPExt_Test_checkExceptionBoundary, arginfo_MyPHPExt_Test_checkExceptionBoundary, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArrayHashTable"), zif_MyPHPExt_Test_checkArrayHashTable, arginfo_MyPHPExt_Test_checkArrayHashTable, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArrayHashTable"), zif_MyPHPExt_Test_checkArrayHashTable, arginfo_MyPHPExt_Test_checkArrayHashTable, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "isArrayList"), zif_MyPHPExt_Test_isArrayList, arginfo_MyPHPExt_Test_isArrayList, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "isArrayList"), zif_MyPHPExt_Test_isArrayList, arginfo_MyPHPExt_Test_isArrayList, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "arrayToList"), zif_MyPHPExt_Test_arrayToList, arginfo_MyPHPExt_Test_arrayToList, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "arrayToList"), zif_MyPHPExt_Test_arrayToList, arginfo_MyPHPExt_Test_arrayToList, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateArray"), zif_MyPHPExt_Test_iterateArray, arginfo_MyPHPExt_Test_iterateArray, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateArray"), zif_MyPHPExt_Test_iterateArray, arginfo_MyPHPExt_Test_iterateArray, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "lookupKey"), zif_MyPHPExt_Test_lookupKey, arginfo_MyPHPExt_Test_lookupKey, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "lookupKey"), zif_MyPHPExt_Test_lookupKey, arginfo_MyPHPExt_Test_lookupKey, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "storeKey"), zif_MyPHPExt_Test_storeKey, arginfo_MyPHPExt_Test_storeKey, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "storeKey"), zif_MyPHPExt_Test_storeKey, arginfo_MyPHPExt_Test_storeKey, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "deleteKey"), zif_MyPHPExt_Test_deleteKey, arginfo_MyPHPExt_Test_deleteKey, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "deleteKey"), zif_MyPHPExt_Test_deleteKey, arginfo_MyPHPExt_Test_deleteKey, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateWhileMutating"), zif_MyPHPExt_Test_iterateWhileMutating, arginfo_MyPHPExt_Test_iterateWhileMutating, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateWhileMutating"), zif_MyPHPExt_Test_iterateWhileMutating, arginfo_MyPHPExt_Test_iterateWhileMutating, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "buildList"), zif_MyPHPExt_Test_buildList, arginfo_MyPHPExt_Test_buildList, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "buildList"), zif_MyPHPExt_Test_buildList, arginfo_MyPHPExt_Test_buildList, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectPropertyHandlers"), zif_MyPHPExt_Test_checkObjectPropertyHandlers, arginfo_MyPHPExt_Test_checkObjectPropertyHandlers, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectPropertyHandlers"), zif_MyPHPExt_Test_checkObjectPropertyHandlers, arginfo_MyPHPExt_Test_checkObjectPropertyHandlers, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectCreation"), zif_MyPHPExt_Test_checkObjectCreation, arginfo_MyPHPExt_Test_checkObjectCreation, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkObjectCreation"), zif_MyPHPExt_Test_checkObjectCreation, arginfo_MyPHPExt_Test_checkObjectCreation, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "separateArray"), zif_MyPHPExt_Test_separateArray, arginfo_MyPHPExt_Test_separateArray, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "separateArray"), zif_MyPHPExt_Test_separateArray, arginfo_MyPHPExt_Test_separateArray, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "compareArrays"), zif_MyPHPExt_Test_compareArrays, arginfo_MyPHPExt_Test_compareArrays, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "compareArrays"), zif_MyPHPExt_Test_compareArrays, arginfo_MyPHPExt_Test_compareArrays, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setSlicedKeys"), zif_MyPHPExt_Test_setSlicedKeys, arginfo_MyPHPExt_Test_setSlicedKeys, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setSlicedKeys"), zif_MyPHPExt_Test_setSlicedKeys, arginfo_MyPHPExt_Test_setSlicedKeys, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArraySort"), zif_MyPHPExt_Test_checkArraySort, arginfo_MyPHPExt_Test_checkArraySort, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkArraySort"), zif_MyPHPExt_Test_checkArraySort, arginfo_MyPHPExt_Test_checkArraySort, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "copyArray"), zif_MyPHPExt_Test_copyArray, arginfo_MyPHPExt_Test_copyArray, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "copyArray"), zif_MyPHPExt_Test_copyArray, arginfo_MyPHPExt_Test_copyArray, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "mergeArray"), zif_MyPHPExt_Test_mergeArray, arginfo_MyPHPExt_Test_mergeArray, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "mergeArray"), zif_MyPHPExt_Test_mergeArray, arginfo_MyPHPExt_Test_mergeArray, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "constructObject"), zif_MyPHPExt_Test_constructObject, arginfo_MyPHPExt_Test_constructObject, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "constructObject"), zif_MyPHPExt_Test_constructObject, arginfo_MyPHPExt_Test_constructObject, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "initObject"), zif_MyPHPExt_Test_initObject, arginfo_MyPHPExt_Test_initObject, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "initObject"), zif_MyPHPExt_Test_initObject, arginfo_MyPHPExt_Test_initObject, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "cloneObject"), zif_MyPHPExt_Test_cloneObject, arginfo_MyPHPExt_Test_cloneObject, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "cloneObject"), zif_MyPHPExt_Test_cloneObject, arginfo_MyPHPExt_Test_cloneObject, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectProperties"), zif_MyPHPExt_Test_objectProperties, arginfo_MyPHPExt_Test_objectProperties, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "objectProperties"), zif_MyPHPExt_Test_objectProperties, arginfo_MyPHPExt_Test_objectProperties, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "hasObjectProperty"), zif_MyPHPExt_Test_hasObjectProperty, arginfo_MyPHPExt_Test_hasObjectProperty, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "hasObjectProperty"), zif_MyPHPExt_Test_hasObjectProperty, arginfo_MyPHPExt_Test_hasObjectProperty, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "enumCase"), zif_MyPHPExt_Test_enumCase, arginfo_MyPHPExt_Test_enumCase, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "enumCase"), zif_MyPHPExt_Test_enumCase, arginfo_MyPHPExt_Test_enumCase, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "lookupClass"), zif_MyPHPExt_Test_lookupClass, arginfo_MyPHPExt_Test_lookupClass, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "lookupClass"), zif_MyPHPExt_Test_lookupClass, arginfo_MyPHPExt_Test_lookupClass, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStaticProperty"), zif_MyPHPExt_Test_readStaticProperty, arginfo_MyPHPExt_Test_readStaticProperty, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readStaticProperty"), zif_MyPHPExt_Test_readStaticProperty, arginfo_MyPHPExt_Test_readStaticProperty, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkConstantMetadata"), zif_MyPHPExt_Test_checkConstantMetadata, arginfo_MyPHPExt_Test_checkConstantMetadata, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkConstantMetadata"), zif_MyPHPExt_Test_checkConstantMetadata, arginfo_MyPHPExt_Test_checkConstantMetadata, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readConstant"), zif_MyPHPExt_Test_readConstant, arginfo_MyPHPExt_Test_readConstant, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readConstant"), zif_MyPHPExt_Test_readConstant, arginfo_MyPHPExt_Test_readConstant, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readClassConstant"), zif_MyPHPExt_Test_readClassConstant, arginfo_MyPHPExt_Test_readClassConstant, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readClassConstant"), zif_MyPHPExt_Test_readClassConstant, arginfo_MyPHPExt_Test_readClassConstant, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setMixedProperty"), zif_MyPHPExt_Test_setMixedProperty, arginfo_MyPHPExt_Test_setMixedProperty, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setMixedProperty"), zif_MyPHPExt_Test_setMixedProperty, arginfo_MyPHPExt_Test_setMixedProperty, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setMixedReferenceProperty"), zif_MyPHPExt_Test_setMixedReferenceProperty, arginfo_MyPHPExt_Test_setMixedReferenceProperty, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setMixedReferenceProperty"), zif_MyPHPExt_Test_setMixedReferenceProperty, arginfo_MyPHPExt_Test_setMixedReferenceProperty, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "newObject"), zif_MyPHPExt_Test_newObject, arginfo_MyPHPExt_Test_newObject, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "newObject"), zif_MyPHPExt_Test_newObject, arginfo_MyPHPExt_Test_newObject, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "failNextFallible"), zif_MyPHPExt_Test_failNextFallible, arginfo_MyPHPExt_Test_failNextFallible, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "failNextFallible"), zif_MyPHPExt_Test_failNextFallible, arginfo_MyPHPExt_Test_failNextFallible, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "castValue"), zif_MyPHPExt_Test_castValue, arginfo_MyPHPExt_Test_castValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "castValue"), zif_MyPHPExt_Test_castValue, arginfo_MyPHPExt_Test_castValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "castReferenceValue"), zif_MyPHPExt_Test_castReferenceValue, arginfo_MyPHPExt_Test_castReferenceValue, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "castReferenceValue"), zif_MyPHPExt_Test_castReferenceValue, arginfo_MyPHPExt_Test_castReferenceValue, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkedNamedArguments"), zif_MyPHPExt_Test_checkedNamedArguments, arginfo_MyPHPExt_Test_checkedNamedArguments, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkedNamedArguments"), zif_MyPHPExt_Test_checkedNamedArguments, arginfo_MyPHPExt_Test_checkedNamedArguments, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "collectArguments"), zif_MyPHPExt_Test_collectArguments, arginfo_MyPHPExt_Test_collectArguments, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "collectArguments"), zif_MyPHPExt_Test_collectArguments, arginfo_MyPHPExt_Test_collectArguments, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "collectReferenceArguments"), zif_MyPHPExt_Test_collectReferenceArguments, arginfo_MyPHPExt_Test_collectReferenceArguments, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "collectReferenceArguments"), zif_MyPHPExt_Test_collectReferenceArguments, arginfo_MyPHPExt_Test_collectReferenceArguments, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeArguments"), zif_MyPHPExt_Test_invokeArguments, arginfo_MyPHPExt_Test_invokeArguments, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeArguments"), zif_MyPHPExt_Test_invokeArguments, arginfo_MyPHPExt_Test_invokeArguments, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeTyped"), zif_MyPHPExt_Test_invokeTyped, arginfo_MyPHPExt_Test_invokeTyped, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeTyped"), zif_MyPHPExt_Test_invokeTyped, arginfo_MyPHPExt_Test_invokeTyped, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeImported"), zif_MyPHPExt_Test_invokeImported, arginfo_MyPHPExt_Test_invokeImported, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "invokeImported"), zif_MyPHPExt_Test_invokeImported, arginfo_MyPHPExt_Test_invokeImported, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeHandlerClosure"), zif_MyPHPExt_Test_makeHandlerClosure, arginfo_MyPHPExt_Test_makeHandlerClosure, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeHandlerClosure"), zif_MyPHPExt_Test_makeHandlerClosure, arginfo_MyPHPExt_Test_makeHandlerClosure, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeFnClosure"), zif_MyPHPExt_Test_makeFnClosure, arginfo_MyPHPExt_Test_makeFnClosure, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeFnClosure"), zif_MyPHPExt_Test_makeFnClosure, arginfo_MyPHPExt_Test_makeFnClosure, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "wrapClosure"), zif_MyPHPExt_Test_wrapClosure, arginfo_MyPHPExt_Test_wrapClosure, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "wrapClosure"), zif_MyPHPExt_Test_wrapClosure, arginfo_MyPHPExt_Test_wrapClosure, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "allocatorBailout"), zif_MyPHPExt_Test_allocatorBailout, arginfo_MyPHPExt_Test_allocatorBailout, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "allocatorBailout"), zif_MyPHPExt_Test_allocatorBailout, arginfo_MyPHPExt_Test_allocatorBailout, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "allocatorAlignment"), zif_MyPHPExt_Test_allocatorAlignment, arginfo_MyPHPExt_Test_allocatorAlignment, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "allocatorAlignment"), zif_MyPHPExt_Test_allocatorAlignment, arginfo_MyPHPExt_Test_allocatorAlignment, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "nativeOutOfMemory"), zif_MyPHPExt_Test_nativeOutOfMemory, arginfo_MyPHPExt_Test_nativeOutOfMemory, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "nativeOutOfMemory"), zif_MyPHPExt_Test_nativeOutOfMemory, arginfo_MyPHPExt_Test_nativeOutOfMemory, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "guardResources"), zif_MyPHPExt_Test_guardResources, arginfo_MyPHPExt_Test_guardResources, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "guardResources"), zif_MyPHPExt_Test_guardResources, arginfo_MyPHPExt_Test_guardResources, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "superglobalsSnapshot"), zif_MyPHPExt_Test_superglobalsSnapshot, arginfo_MyPHPExt_Test_superglobalsSnapshot, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "superglobalsSnapshot"), zif_MyPHPExt_Test_superglobalsSnapshot, arginfo_MyPHPExt_Test_superglobalsSnapshot, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "mutateSuperglobals"), zif_MyPHPExt_Test_mutateSuperglobals, arginfo_MyPHPExt_Test_mutateSuperglobals, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "mutateSuperglobals"), zif_MyPHPExt_Test_mutateSuperglobals, arginfo_MyPHPExt_Test_mutateSuperglobals, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "referenceArgument"), zif_MyPHPExt_Test_referenceArgument, arginfo_MyPHPExt_Test_referenceArgument, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "referenceArgument"), zif_MyPHPExt_Test_referenceArgument, arginfo_MyPHPExt_Test_referenceArgument, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createReference"), zif_MyPHPExt_Test_createReference, arginfo_MyPHPExt_Test_createReference, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createReference"), zif_MyPHPExt_Test_createReference, arginfo_MyPHPExt_Test_createReference, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeReference"), zif_MyPHPExt_Test_makeReference, arginfo_MyPHPExt_Test_makeReference, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "makeReference"), zif_MyPHPExt_Test_makeReference, arginfo_MyPHPExt_Test_makeReference, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkReferenceRelease"), zif_MyPHPExt_Test_checkReferenceRelease, arginfo_MyPHPExt_Test_checkReferenceRelease, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkReferenceRelease"), zif_MyPHPExt_Test_checkReferenceRelease, arginfo_MyPHPExt_Test_checkReferenceRelease, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setReference"), zif_MyPHPExt_Test_setReference, arginfo_MyPHPExt_Test_setReference, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setReference"), zif_MyPHPExt_Test_setReference, arginfo_MyPHPExt_Test_setReference, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setReferenceSelf"), zif_MyPHPExt_Test_setReferenceSelf, arginfo_MyPHPExt_Test_setReferenceSelf, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "setReferenceSelf"), zif_MyPHPExt_Test_setReferenceSelf, arginfo_MyPHPExt_Test_setReferenceSelf, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "markOptionalReference"), zif_MyPHPExt_Test_markOptionalReference, arginfo_MyPHPExt_Test_markOptionalReference, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "markOptionalReference"), zif_MyPHPExt_Test_markOptionalReference, arginfo_MyPHPExt_Test_markOptionalReference, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createReferenceCopy"), zif_MyPHPExt_Test_createReferenceCopy, arginfo_MyPHPExt_Test_createReferenceCopy, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createReferenceCopy"), zif_MyPHPExt_Test_createReferenceCopy, arginfo_MyPHPExt_Test_createReferenceCopy, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalReferenceArgument"), zif_MyPHPExt_Test_optionalReferenceArgument, arginfo_MyPHPExt_Test_optionalReferenceArgument, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "optionalReferenceArgument"), zif_MyPHPExt_Test_optionalReferenceArgument, arginfo_MyPHPExt_Test_optionalReferenceArgument, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createResource"), zif_MyPHPExt_Test_createResource, arginfo_MyPHPExt_Test_createResource, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "createResource"), zif_MyPHPExt_Test_createResource, arginfo_MyPHPExt_Test_createResource, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readResource"), zif_MyPHPExt_Test_readResource, arginfo_MyPHPExt_Test_readResource, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "readResource"), zif_MyPHPExt_Test_readResource, arginfo_MyPHPExt_Test_readResource, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "closeResource"), zif_MyPHPExt_Test_closeResource, arginfo_MyPHPExt_Test_closeResource, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "closeResource"), zif_MyPHPExt_Test_closeResource, arginfo_MyPHPExt_Test_closeResource, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "resourceTypeName"), zif_MyPHPExt_Test_resourceTypeName, arginfo_MyPHPExt_Test_resourceTypeName, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "resourceTypeName"), zif_MyPHPExt_Test_resourceTypeName, arginfo_MyPHPExt_Test_resourceTypeName, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkResourceRelease"), zif_MyPHPExt_Test_checkResourceRelease, arginfo_MyPHPExt_Test_checkResourceRelease, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "checkResourceRelease"), zif_MyPHPExt_Test_checkResourceRelease, arginfo_MyPHPExt_Test_checkResourceRelease, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "resourceDestructions"), zif_MyPHPExt_Test_resourceDestructions, arginfo_MyPHPExt_Test_resourceDestructions, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "resourceDestructions"), zif_MyPHPExt_Test_resourceDestructions, arginfo_MyPHPExt_Test_resourceDestructions, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateObject"), zif_MyPHPExt_Test_iterateObject, arginfo_MyPHPExt_Test_iterateObject, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "iterateObject"), zif_MyPHPExt_Test_iterateObject, arginfo_MyPHPExt_Test_iterateObject, 0)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "incrementObjectIterator"), zif_MyPHPExt_Test_incrementObjectIterator, arginfo_MyPHPExt_Test_incrementObjectIterator, 0, NULL, NULL)
#else
	ZEND_RAW_FENTRY(ZEND_NS_NAME("MyPHPExt\\Test", "incrementObjectIterator"), zif_MyPHPExt_Test_incrementObjectIterator, arginfo_MyPHPExt_Test_incrementObjectIterator, 0)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_ClosureCounter_methods[] = {
	ZEND_ME(MyPHPExt_ClosureCounter, __construct, arginfo_class_MyPHPExt_ClosureCounter___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(MyPHPExt_ClosureCounter, __invoke, arginfo_class_MyPHPExt_ClosureCounter___invoke, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_ClosureRef_methods[] = {
	ZEND_ME(MyPHPExt_ClosureRef, __construct, arginfo_class_MyPHPExt_ClosureRef___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(MyPHPExt_ClosureRef, __invoke, arginfo_class_MyPHPExt_ClosureRef___invoke, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Identifiable_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("getId", NULL, arginfo_class_MyPHPExt_Identifiable_getId, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("getId", NULL, arginfo_class_MyPHPExt_Identifiable_getId, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Tag_methods[] = {
	ZEND_ME(MyPHPExt_Tag, __construct, arginfo_class_MyPHPExt_Tag___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Entity_methods[] = {
	ZEND_ME(MyPHPExt_Entity, __construct, arginfo_class_MyPHPExt_Entity___construct, ZEND_ACC_PROTECTED)
	ZEND_ME(MyPHPExt_Entity, getId, arginfo_class_MyPHPExt_Entity_getId, ZEND_ACC_PUBLIC|ZEND_ACC_FINAL)
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("label", NULL, arginfo_class_MyPHPExt_Entity_label, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("label", NULL, arginfo_class_MyPHPExt_Entity_label, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_User_methods[] = {
	ZEND_ME(MyPHPExt_User, __construct, arginfo_class_MyPHPExt_User___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_User, label, arginfo_class_MyPHPExt_User_label, ZEND_ACC_PUBLIC)
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("__toString", zim_MyPHPExt_User_label, arginfo_class_MyPHPExt_User___toString, ZEND_ACC_PUBLIC, NULL, NULL)
#else
	ZEND_RAW_FENTRY("__toString", zim_MyPHPExt_User_label, arginfo_class_MyPHPExt_User___toString, ZEND_ACC_PUBLIC)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_BigInteger_methods[] = {
	ZEND_ME(MyPHPExt_BigInteger, __construct, arginfo_class_MyPHPExt_BigInteger___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_BigInteger, value, arginfo_class_MyPHPExt_BigInteger_value, ZEND_ACC_PUBLIC)
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("__toString", zim_MyPHPExt_BigInteger_value, arginfo_class_MyPHPExt_BigInteger___toString, ZEND_ACC_PUBLIC, NULL, NULL)
#else
	ZEND_RAW_FENTRY("__toString", zim_MyPHPExt_BigInteger_value, arginfo_class_MyPHPExt_BigInteger___toString, ZEND_ACC_PUBLIC)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Counter_methods[] = {
	ZEND_ME(MyPHPExt_Counter, __construct, arginfo_class_MyPHPExt_Counter___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Counter, increment, arginfo_class_MyPHPExt_Counter_increment, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Counter, decrement, arginfo_class_MyPHPExt_Counter_decrement, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Counter, value, arginfo_class_MyPHPExt_Counter_value, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Counter, reset, arginfo_class_MyPHPExt_Counter_reset, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Dumper_methods[] = {
	ZEND_ME(MyPHPExt_Dumper, dump, arginfo_class_MyPHPExt_Dumper_dump, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Collection_methods[] = {
	ZEND_ME(MyPHPExt_Collection, __construct, arginfo_class_MyPHPExt_Collection___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, toArray, arginfo_class_MyPHPExt_Collection_toArray, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, offsetExists, arginfo_class_MyPHPExt_Collection_offsetExists, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, offsetGet, arginfo_class_MyPHPExt_Collection_offsetGet, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, offsetSet, arginfo_class_MyPHPExt_Collection_offsetSet, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, offsetUnset, arginfo_class_MyPHPExt_Collection_offsetUnset, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, count, arginfo_class_MyPHPExt_Collection_count, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, current, arginfo_class_MyPHPExt_Collection_current, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, key, arginfo_class_MyPHPExt_Collection_key, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, next, arginfo_class_MyPHPExt_Collection_next, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, rewind, arginfo_class_MyPHPExt_Collection_rewind, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Collection, valid, arginfo_class_MyPHPExt_Collection_valid, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Config_methods[] = {
	ZEND_ME(MyPHPExt_Config, greeting, arginfo_class_MyPHPExt_Config_greeting, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(MyPHPExt_Config, maxUsers, arginfo_class_MyPHPExt_Config_maxUsers, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(MyPHPExt_Config, debugEnabled, arginfo_class_MyPHPExt_Config_debugEnabled, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(MyPHPExt_Config, mode, arginfo_class_MyPHPExt_Config_mode, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Metrics_methods[] = {
	ZEND_ME(MyPHPExt_Metrics, snapshot, arginfo_class_MyPHPExt_Metrics_snapshot, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(MyPHPExt_Metrics, reset, arginfo_class_MyPHPExt_Metrics_reset, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Test_NewValue_methods[] = {
	ZEND_ME(MyPHPExt_Test_NewValue, __construct, arginfo_class_MyPHPExt_Test_NewValue___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_NewValue, values, arginfo_class_MyPHPExt_Test_NewValue_values, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_NewValue, __destruct, arginfo_class_MyPHPExt_Test_NewValue___destruct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Test_FallibleValue_methods[] = {
	ZEND_ME(MyPHPExt_Test_FallibleValue, value, arginfo_class_MyPHPExt_Test_FallibleValue_value, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Test_SerializableValue_methods[] = {
	ZEND_ME(MyPHPExt_Test_SerializableValue, __construct, arginfo_class_MyPHPExt_Test_SerializableValue___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_SerializableValue, value, arginfo_class_MyPHPExt_Test_SerializableValue_value, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_SerializableValue, __serialize, arginfo_class_MyPHPExt_Test_SerializableValue___serialize, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_SerializableValue, __unserialize, arginfo_class_MyPHPExt_Test_SerializableValue___unserialize, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_MyPHPExt_Test_GcNode_methods[] = {
	ZEND_ME(MyPHPExt_Test_GcNode, __construct, arginfo_class_MyPHPExt_Test_GcNode___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(MyPHPExt_Test_GcNode, invokeCallback, arginfo_class_MyPHPExt_Test_GcNode_invokeCallback, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_my_php_extension_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("MyPHPExt\\VERSION", "0.1.0", CONST_PERSISTENT);
}

static zend_class_entry *register_class_MyPHPExt_ClosureCounter(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "ClosureCounter", class_MyPHPExt_ClosureCounter_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_ClosureRef(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "ClosureRef", class_MyPHPExt_ClosureRef_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Identifiable(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Identifiable", class_MyPHPExt_Identifiable_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Status(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("MyPHPExt\\Status", IS_LONG, NULL);

	zval enum_case_Inactive_value;
	ZVAL_LONG(&enum_case_Inactive_value, 0);
	zend_enum_add_case_cstr(class_entry, "Inactive", &enum_case_Inactive_value);

	zval enum_case_Active_value;
	ZVAL_LONG(&enum_case_Active_value, 1);
	zend_enum_add_case_cstr(class_entry, "Active", &enum_case_Active_value);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Role(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("MyPHPExt\\Role", IS_STRING, NULL);

	zval enum_case_User_value;
	zend_string *enum_case_User_value_str = zend_string_init("user", strlen("user"), 1);
	ZVAL_STR(&enum_case_User_value, enum_case_User_value_str);
	zend_enum_add_case_cstr(class_entry, "User", &enum_case_User_value);

	zval enum_case_Admin_value;
	zend_string *enum_case_Admin_value_str = zend_string_init("admin", strlen("admin"), 1);
	ZVAL_STR(&enum_case_Admin_value, enum_case_Admin_value_str);
	zend_enum_add_case_cstr(class_entry, "Admin", &enum_case_Admin_value);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Tag(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Tag", class_MyPHPExt_Tag_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_description_default_value;
	ZVAL_UNDEF(&property_description_default_value);
	zend_string *property_description_name = zend_string_init("description", sizeof("description") - 1, true);
	zend_declare_typed_property(class_entry, property_description_name, &property_description_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_description_name, true);

	zend_string *attribute_name_Attribute_class_MyPHPExt_Tag_0 = zend_string_init_interned("Attribute", sizeof("Attribute") - 1, true);
	zend_attribute *attribute_Attribute_class_MyPHPExt_Tag_0 = zend_add_class_attribute(class_entry, attribute_name_Attribute_class_MyPHPExt_Tag_0, 1);
	zend_string_release_ex(attribute_name_Attribute_class_MyPHPExt_Tag_0, true);
	ZVAL_LONG(&attribute_Attribute_class_MyPHPExt_Tag_0->args[0].value, ZEND_ATTRIBUTE_TARGET_CLASS | ZEND_ATTRIBUTE_TARGET_PARAMETER | ZEND_ATTRIBUTE_IS_REPEATABLE);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Entity(zend_class_entry *class_entry_MyPHPExt_Identifiable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Entity", class_MyPHPExt_Entity_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_ABSTRACT);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_ABSTRACT;
#endif
	zend_class_implements(class_entry, 1, class_entry_MyPHPExt_Identifiable);

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PROTECTED, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_id_name, true);

	zend_string *attribute_name_MyPHPExt_Tag_class_MyPHPExt_Entity_0 = zend_string_init_interned("MyPHPExt\\Tag", sizeof("MyPHPExt\\Tag") - 1, true);
	zend_attribute *attribute_MyPHPExt_Tag_class_MyPHPExt_Entity_0 = zend_add_class_attribute(class_entry, attribute_name_MyPHPExt_Tag_class_MyPHPExt_Entity_0, 1);
	zend_string_release_ex(attribute_name_MyPHPExt_Tag_class_MyPHPExt_Entity_0, true);
	zend_string *attribute_MyPHPExt_Tag_class_MyPHPExt_Entity_0_arg0_str = zend_string_init("entity", strlen("entity"), 1);
	ZVAL_STR(&attribute_MyPHPExt_Tag_class_MyPHPExt_Entity_0->args[0].value, attribute_MyPHPExt_Tag_class_MyPHPExt_Entity_0_arg0_str);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_User(zend_class_entry *class_entry_MyPHPExt_Entity, zend_class_entry *class_entry_Stringable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "User", class_MyPHPExt_User_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_MyPHPExt_Entity, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_MyPHPExt_Entity);
#endif
	zend_class_implements(class_entry, 1, class_entry_Stringable);

	zval const_MIN_AGE_value;
	ZVAL_LONG(&const_MIN_AGE_value, 0);
	zend_string *const_MIN_AGE_name = zend_string_init_interned("MIN_AGE", sizeof("MIN_AGE") - 1, true);
	zend_declare_class_constant_ex(class_entry, const_MIN_AGE_name, &const_MIN_AGE_value, ZEND_ACC_PUBLIC, NULL);
	zend_string_release_ex(const_MIN_AGE_name, true);

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_age_default_value;
	ZVAL_UNDEF(&property_age_default_value);
	zend_string *property_age_name = zend_string_init("age", sizeof("age") - 1, true);
	zend_declare_typed_property(class_entry, property_age_name, &property_age_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_age_name, true);

	zval property_role_default_value;
	ZVAL_UNDEF(&property_role_default_value);
	zend_string *property_role_name = zend_string_init("role", sizeof("role") - 1, true);
	zend_string *property_role_class_MyPHPExt_Role = zend_string_init("MyPHPExt\\Role", sizeof("MyPHPExt\\Role")-1, 1);
	zend_declare_typed_property(class_entry, property_role_name, &property_role_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_role_class_MyPHPExt_Role, 0, 0));
	zend_string_release_ex(property_role_name, true);

	zval property_status_default_value;
	ZVAL_UNDEF(&property_status_default_value);
	zend_string *property_status_name = zend_string_init("status", sizeof("status") - 1, true);
	zend_string *property_status_class_MyPHPExt_Status = zend_string_init("MyPHPExt\\Status", sizeof("MyPHPExt\\Status")-1, 1);
	zend_declare_typed_property(class_entry, property_status_name, &property_status_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_status_class_MyPHPExt_Status, 0, 0));
	zend_string_release_ex(property_status_name, true);

	zend_string *attribute_name_MyPHPExt_Tag_class_MyPHPExt_User_0 = zend_string_init_interned("MyPHPExt\\Tag", sizeof("MyPHPExt\\Tag") - 1, true);
	zend_attribute *attribute_MyPHPExt_Tag_class_MyPHPExt_User_0 = zend_add_class_attribute(class_entry, attribute_name_MyPHPExt_Tag_class_MyPHPExt_User_0, 2);
	zend_string_release_ex(attribute_name_MyPHPExt_Tag_class_MyPHPExt_User_0, true);
	zend_string *attribute_MyPHPExt_Tag_class_MyPHPExt_User_0_arg0_str = zend_string_init("model", strlen("model"), 1);
	ZVAL_STR(&attribute_MyPHPExt_Tag_class_MyPHPExt_User_0->args[0].value, attribute_MyPHPExt_Tag_class_MyPHPExt_User_0_arg0_str);
	zend_string *attribute_MyPHPExt_Tag_class_MyPHPExt_User_0_arg1_str = zend_string_init("Demonstrates properties, inheritance, enums, and attributes", strlen("Demonstrates properties, inheritance, enums, and attributes"), 1);
	ZVAL_STR(&attribute_MyPHPExt_Tag_class_MyPHPExt_User_0->args[1].value, attribute_MyPHPExt_Tag_class_MyPHPExt_User_0_arg1_str);


	zend_string *attribute_name_MyPHPExt_Tag_func___construct_arg0_0 = zend_string_init_interned("MyPHPExt\\Tag", sizeof("MyPHPExt\\Tag") - 1, true);
	zend_attribute *attribute_MyPHPExt_Tag_func___construct_arg0_0 = zend_add_parameter_attribute(zend_hash_str_find_ptr(&class_entry->function_table, "__construct", sizeof("__construct") - 1), 0, attribute_name_MyPHPExt_Tag_func___construct_arg0_0, 1);
	zend_string_release_ex(attribute_name_MyPHPExt_Tag_func___construct_arg0_0, true);
	zend_string *attribute_MyPHPExt_Tag_func___construct_arg0_0_arg0_str = zend_string_init("identifier", strlen("identifier"), 1);
	ZVAL_STR(&attribute_MyPHPExt_Tag_func___construct_arg0_0->args[0].value, attribute_MyPHPExt_Tag_func___construct_arg0_0_arg0_str);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_BigInteger(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "BigInteger", class_MyPHPExt_BigInteger_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Counter(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Counter", class_MyPHPExt_Counter_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Dumper(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Dumper", class_MyPHPExt_Dumper_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Collection(zend_class_entry *class_entry_ArrayAccess, zend_class_entry *class_entry_Countable, zend_class_entry *class_entry_Iterator)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Collection", class_MyPHPExt_Collection_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif
	zend_class_implements(class_entry, 3, class_entry_ArrayAccess, class_entry_Countable, class_entry_Iterator);

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Config(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Config", class_MyPHPExt_Config_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Metrics(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt", "Metrics", class_MyPHPExt_Metrics_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_NewValue(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "NewValue", class_MyPHPExt_Test_NewValue_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_NewBare(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "NewBare", NULL);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_FaultyOperand(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "FaultyOperand", NULL);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_FallibleValue(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "FallibleValue", class_MyPHPExt_Test_FallibleValue_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_SerializableValue(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "SerializableValue", class_MyPHPExt_Test_SerializableValue_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}

static zend_class_entry *register_class_MyPHPExt_Test_GcNode(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "MyPHPExt\\Test", "GcNode", class_MyPHPExt_Test_GcNode_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, 0);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
#endif

	return class_entry;
}
