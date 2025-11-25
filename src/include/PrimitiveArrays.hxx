#ifndef PRIMITIVE_ARRAYS_HXX
#define PRIMITIVE_ARRAYS_HXX

#include <PrimitiveTemplates.hxx>
#include <stdint.h>

typedef PrimitiveArray<int8> ByteArray;
typedef Primitive2dArray<int8> Byte2dArray;

typedef PrimitiveArray<int16> WordArray;
typedef Primitive2dArray<int16> Word2dArray;

typedef PrimitiveArray<int> IntArray;
typedef Primitive2dArray<int> Int2dArray;

typedef PrimitiveArray<double> FloatArray;

typedef PrimitiveArray<unsigned32> Unsigned32Array;

typedef PrimitiveArray<int64> Int64Array;

typedef PrimitiveArray<intptr_t> IntPtrArray;
typedef Primitive2dArray<intptr_t> IntPtr2dArray;
#endif

