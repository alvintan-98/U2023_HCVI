/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef ARRAY_MANIPULATION_H
#define ARRAY_MANIPULATION_H
void ArraySet (int startDex, int stopDex, int stepDex, double *array, double value );
void ArraySet (int startDex, int stopDex, int stepDex, float *array, float value );
void ArraySet (int startDex, int stopDex, int stepDex, int *array, int value );

void ArraySet (int startDex, int stopDex, double *array, double value );
void ArraySet (int inPoints, double *array, double value );
void ArraySet (int startDex, int stopDex, float *array, float value );
void ArraySet (int inPoints, float *array, float value );
void ArraySet (int startDex, int stopDex, int *array, int value );
void ArraySet (int inPoints, int *array, int value );

void ArrayOfIndices (int startDex, int stopDex, int stepDex, double *array, double scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, int stepDex, float *array, float scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, int stepDex, int *array, int scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, double *array, double scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, float *array, float scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, int *array, int scaleFactor );
void ArrayOfIndices (int numPoints, double *array, double scaleFactor );
void ArrayOfIndices (int numPoints, float *array, float scaleFactor );
void ArrayOfIndices (int numPoints, int *array, int scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, float *array, float scaleFactor);
void ArrayOfIndices (int startDex, int stopDex, int *array, int scaleFactor );
void ArrayOfIndices (int startDex, int stopDex, int stepDex, double *array );
void ArrayOfIndices (int startDex, int stopDex, int stepDex, float *array );
void ArrayOfIndices (int startDex, int stopDex, int stepDex, int *array );
void ArrayOfIndices (int startDex, int stopDex, double *array );
void ArrayOfIndices (int startDex, int stopDex, float *array );
void ArrayOfIndices (int startDex, int stopDex, int *array );
void ArrayOfIndices (int numPoints, double *array );
void ArrayOfIndices (int numPoints, float *array );
void ArrayOfIndices (int numPoints, int *array );


void ArrayCopy (int inPoints, double *inArray, double *outArray );
void ArrayCopy (int inPoints, double *inArray, float *outArray );
void ArrayCopy (int inPoints, float *inArray, float *outArray );
void ArrayCopy (int inPoints, float *inArray, double *outArray );
void ArrayCopy (int inPoints, int *inArray, int *outArray );
void ArrayCopy (int inPoints, int *inArray, float *outArray );
void ArrayCopy (int inPoints, int *inArray, double *outArray );

void ArrayZero (int startDex, int stopDex, int stepDex, double *array);
void ArrayZero (int startDex, int stopDex, int stepDex, float *array);
void ArrayZero (int startDex, int stopDex, int stepDex, int *array);
void ArrayZero (int startDex, int stopDex, double *array);
void ArrayZero (int inPoints, double *array);
void ArrayZero (int startDex, int stopDex, float *array);
void ArrayZero (int inPoints, float *array);
void ArrayZero (int startDex, int stopDex, int *array);
void ArrayZero (int inPoints, int *array);

void ArrayShift (int inPoints, int offset, double *inArray ,double *outArray);
void ArrayShift (int inPoints, int offset, float *inArray ,float *outArray);
void ArrayShift (int inPoints, int offset, float *inArray ,double *outArray);
void ArrayShift (int inPoints, int offset, int *inArray ,int *outArray);
void ArrayShift (int inPoints, int offset, int *inArray ,float *outArray);
void ArrayShift (int inPoints, int offset, int *inArray ,double *outArray);

void ArrayReverse (int inPoints, double *inArray ,double *outArray);
void ArrayReverse (int inPoints, float *inArray ,float *outArray);
void ArrayReverse (int inPoints, float *inArray ,double *outArray);
void ArrayReverse (int inPoints, int *inArray ,int *outArray);
void ArrayReverse (int inPoints, int *inArray ,float *outArray);
void ArrayReverse (int inPoints, int *inArray ,double *outArray);

void ArrayClip (int inPoints, double clip_val, bool bipolar , double *inArray ,double *outArray);
void ArrayClip (int inPoints, float clip_val, bool bipolar , float *inArray ,float *outArray);
void ArrayClip (int inPoints, float clip_val, bool bipolar , float *inArray ,double *outArray);
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,int *outArray);
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,float *outArray);
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,double *outArray);

void ArrayExtrema (int startDex, int stopDex, int stepDex, double *inArray , double *outArray);
void ArrayExtrema (int startDex, int stopDex, double *inArray , double *outArray);
void ArrayExtrema (int inPoints, double *inArray ,double *outArray);
void ArrayExtrema (int startDex, int stopDex, int stepDex, float *inArray , float *outArray);
void ArrayExtrema (int startDex, int stopDex, float *inArray , float *outArray);
void ArrayExtrema (int inPoints, float *inArray ,float *outArray);
void ArrayExtrema (int startDex, int stopDex, int stepDex, float *inArray , double *outArray);
void ArrayExtrema (int startDex, int stopDex, float *inArray , double *outArray);
void ArrayExtrema (int inPoints, float *inArray ,double *outArray);
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray , int *outArray);
void ArrayExtrema (int startDex, int stopDex, int *inArray , int *outArray);
void ArrayExtrema (int inPoints, int *inArray ,int *outArray);
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray , float *outArray);
void ArrayExtrema (int startDex, int stopDex, int *inArray , float *outArray);
void ArrayExtrema (int inPoints, int *inArray ,float *outArray);
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray , double *outArray);
void ArrayExtrema (int startDex, int stopDex, int *inArray , double *outArray);
void ArrayExtrema (int inPoints, int *inArray ,double *outArray);

void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, double *inArray ,double *outArray);
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, float *inArray ,float *outArray);
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, float *inArray ,double *outArray);
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,int *outArray);
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,float *outArray);
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,double *outArray);

void ArrayMultiply (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ArrayMultiply (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ArrayMultiply (int inPoints, float *inArray1, float *inArray2 ,double *outArray);
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,int *outArray);
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,float *outArray);
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,double *outArray);

void ArrayScalarMultiply (int inPoints, double *inArray1, double scalarVal ,double *outArray);
void ArrayScalarMultiply (int inPoints, float *inArray1, float scalarVal ,float *outArray);
void ArrayScalarMultiply (int inPoints, float *inArray1, float scalarVal ,double *outArray);
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,int *outArray);
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,float *outArray);
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,double *outArray);

void ArrayCumSum (int inPoints, double *inArray ,double *outArray);
void ArrayCumSum (int inPoints, float *inArray ,float *outArray);
void ArrayCumSum (int inPoints, float *inArray ,double *outArray);
void ArrayCumSum (int inPoints, int *inArray ,int *outArray);
void ArrayCumSum (int inPoints, int *inArray ,float *outArray);
void ArrayCumSum (int inPoints, int *inArray ,double *outArray);

void ArrayLog10 (int inPoints, double *inArray ,double *outArray);
void ArrayLog10 (int inPoints, float *inArray ,float *outArray);
void ArrayLog10 (int inPoints, float *inArray ,double *outArray);

void ArrayAntiLog10 (int inPoints, double *inArray ,double *outArray);
void ArrayAntiLog10 (int inPoints, float *inArray ,float *outArray);
void ArrayAntiLog10 (int inPoints, float *inArray ,double *outArray);

void ArrayPower (int inPoints,  int exponent, int *inArray ,int *outArray);
void ArrayPower (int inPoints,  int exponent, float *inArray ,float *outArray);
void ArrayPower (int inPoints,  int exponent, double *inArray ,double *outArray);
void ArrayPower (int inPoints,  float exponent, float *inArray ,float *outArray);
void ArrayPower (int inPoints,  float exponent, double *inArray ,double *outArray);
void ArrayPower (int inPoints,  double exponent, double *inArray ,double *outArray);
void ArrayPower (int inPoints,  double exponent, float *inArray ,float *outArray);

void ArrayLog (int inPoints, double *inArray ,double *outArray);
void ArrayLog (int inPoints, float *inArray ,float *outArray);
void ArrayLog (int inPoints, float *inArray ,double *outArray);

void ArrayAddition (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ArrayAddition (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ArrayAddition (int inPoints, float *inArray1, float *inArray2 ,double *outArray);
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,int *outArray);
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,float *outArray);
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,double *outArray);

void ArrayScalarAddition (int inPoints, double *inArray1, double inScalar ,double *outArray);
void ArrayScalarAddition (int inPoints, float *inArray1, float inScalar ,float *outArray);
void ArrayScalarAddition (int inPoints, float *inArray1, float inScalar ,double *outArray);
void ArrayScalarAddition (int inPoints, int *inArray1, int inScalar ,int *outArray);
void ArrayScalarAddition (int inPoints, int *inArray1, int inScalar ,float *outArray);
void ArrayScalarAddition (int inPoints, int *inArray1, int inScalar ,double *outArray);

void ArraySubtraction (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
void ArraySubtraction (int inPoints, float *inArray1, float *inArray2 ,float *outArray);
void ArraySubtraction (int inPoints, float *inArray1, float *inArray2 ,double *outArray);
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,int *outArray);
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,float *outArray);
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,double *outArray);

void ArrayNormalize (int inPoints, double pkVal, double *inArray ,double *outArray);
void ArrayNormalize (int inPoints, float pkVal, float *inArray ,float *outArray);
void ArrayNormalize (int inPoints, float pkVal, float *inArray ,double *outArray);

void ArrayRemoveDc (int inPoints, double *inArray ,double *outArray);
void ArrayRemoveDc (int inPoints, float *inArray ,float *outArray);
void ArrayRemoveDc (int inPoints, float *inArray ,double *outArray);

void PhaseUnwrap (int inPoints, double *inArray ,double *outArray);
void PhaseUnwrap (int inPoints, float *inArray ,float *outArray);
void PhaseUnwrap (int inPoints, float *inArray ,double *outArray);

void ArrayRadToDeg (int inPoints, double *inArray ,double *outArray);
void ArrayRadToDeg (int inPoints, float *inArray ,float *outArray);
void ArrayRadToDeg (int inPoints, float *inArray ,double *outArray);

void ArrayDegToRad (int inPoints, double *inArray ,double *outArray);
void ArrayDegToRad (int inPoints, float *inArray ,float *outArray);
void ArrayDegToRad (int inPoints, float *inArray ,double *outArray);

void ArraySlope (int inPoints, double *inArray ,double *outArray);
void ArraySlope (int inPoints, float *inArray ,float *outArray);
void ArraySlope (int inPoints, float *inArray ,double *outArray);
void ArraySlope (int inPoints, int *inArray ,int *outArray);
void ArraySlope (int inPoints, int *inArray ,float *outArray);
void ArraySlope (int inPoints, int *inArray ,double *outArray);

//void ArrayHistogram (int inPoints, int numBins, unsigned short startVal, unsigned short stopVal, unsigned short *inArray ,unsigned short *outArray, bool Normalize);
//void ArrayHistogram (int inPoints, int numBins, unsigned int startVal, unsigned int stopVal, unsigned int *inArray ,unsigned int *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, int startVal, int stopVal, int *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, int *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, int startVal, int stopVal, int *inArray ,double *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, int *inArray ,double *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, float startVal, float stopVal, float *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, float *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, float startVal, float stopVal, float *inArray ,double *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, float *inArray ,double *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, double startVal, double stopVal, double *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, double *inArray ,float *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, double startVal, double stopVal, double *inArray ,double *outArray, bool Normalize);
void ArrayHistogram (int inPoints, int numBins, double *inArray ,double *outArray, bool Normalize);

#endif
