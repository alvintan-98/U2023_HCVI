#ifndef ARRAY_MANIPULATION_SV_H
#define ARRAY_MANIPULATION_SV_H

#include "BasicVars.h"

void ArraySet (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &array, UTL::FloatS value );
void ArraySet (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &array, UTL::FloatS value );
void ArraySet (UTL::IntS inPoints, UTL::FloatS1D &array, UTL::FloatS value );
void ArraySet (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &array, UTL::IntS value );
void ArraySet (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &array, UTL::IntS value );
void ArraySet (UTL::IntS inPoints, UTL::IntS1D &array, UTL::IntS value );

void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &array, UTL::FloatS scaleFactor);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &array);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &array, UTL::FloatS scaleFactor);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &array);
void ArrayOfIndices (UTL::IntS inPoints, UTL::FloatS1D &array, UTL::FloatS scaleFactor);
void ArrayOfIndices (UTL::IntS inPoints, UTL::FloatS1D &array);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &array, UTL::IntS scaleFactor);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &array);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &array, UTL::IntS scaleFactor);
void ArrayOfIndices (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &array);
void ArrayOfIndices (UTL::IntS inPoints, UTL::IntS1D &array, UTL::IntS scaleFactor);
void ArrayOfIndices (UTL::IntS inPoints, UTL::IntS1D &array);

void ArrayShift (UTL::IntS inPoints, UTL::IntS offset, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayShift (UTL::IntS inPoints, UTL::IntS offset, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayShift (UTL::IntS inPoints, UTL::IntS offset, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArrayReverse (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayReverse (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayReverse (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArrayClip (UTL::IntS inPoints, UTL::FloatS clip_val, bool bipolar , UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayClip (UTL::IntS inPoints, UTL::IntS clip_val, bool bipolar , UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayClip (UTL::IntS inPoints, UTL::IntS clip_val, bool bipolar , UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArrayExtrema (UTL::IntS startDex, UTL::IntS stopDex, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayExtrema (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayExtrema (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayExtrema (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayExtrema (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);
void ArrayExtrema (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArrayGetVals (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void ArrayGetVals (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray ,UTL::IntS1D &outArray);
void ArrayGetVals (UTL::IntS startDex, UTL::IntS stopDex, UTL::IntS stepDex, UTL::IntS1D &inArray , UTL::FloatS1D &outArray);

void ArrayMultiply (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2, UTL::FloatS1D &outArray);
void ArrayMultiply (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::IntS1D &outArray);
void ArrayMultiply (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::FloatS1D &outArray);

void ArrayAddition (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2, UTL::FloatS1D &outArray);
void ArrayAddition (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::IntS1D &outArray);
void ArrayAddition (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::FloatS1D &outArray);

void ArraySubtraction (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &inArray2, UTL::FloatS1D &outArray);
void ArraySubtraction (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::IntS1D &outArray);
void ArraySubtraction (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS1D &inArray2, UTL::FloatS1D &outArray);

void ArrayScalarMultiply (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS scalarVal ,UTL::FloatS1D &outArray);
void ArrayScalarMultiply (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS scalarVal ,UTL::IntS1D &outArray);
void ArrayScalarMultiply (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS scalarVal ,UTL::FloatS1D &outArray);

void ArrayScalarAddition (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS scalarVal ,UTL::FloatS1D &outArray);
void ArrayScalarAddition (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS scalarVal ,UTL::IntS1D &outArray);
void ArrayScalarAddition (UTL::IntS inPoints, UTL::IntS1D &inArray1, UTL::IntS scalarVal ,UTL::FloatS1D &outArray);

void ArrayCumSum (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArrayCumSum (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArrayCumSum (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArraySlope (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);
void ArraySlope (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::IntS1D &outArray);
void ArraySlope (UTL::IntS inPoints, UTL::IntS1D &inArray, UTL::FloatS1D &outArray);

void ArrayLog10 (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void ArrayLog (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void ArrayAntiLog10 (UTL::IntS inPoints, UTL::FloatS1D &inArray1, UTL::FloatS1D &outArray);

void ArrayPower (UTL::IntS inPoints, UTL::IntS exponent, UTL::FloatS1D &inArray1, UTL::FloatS1D &outArray);

void ArrayPower (UTL::IntS inPoints, UTL::IntS exponent, UTL::IntS1D &inArray1, UTL::IntS1D &outArray);

void ArrayPower (UTL::IntS inPoints, UTL::FloatS exponent, UTL::FloatS1D &inArray1, UTL::FloatS1D &outArray);

void ArrayRemoveDc (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void PhaseUnwrap (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void ArrayRadToDeg (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void ArrayDegToRad (UTL::IntS inPoints, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

void ArrayNormalize (UTL::IntS inPoints, UTL::FloatS pkVal, UTL::FloatS1D &inArray, UTL::FloatS1D &outArray);

#endif
