#include "DiagCommonSupport.h"

void ComplexConjugate (IntS inPoints, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	unsigned int sz;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	ComplexConjugate(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void ComplexMultiply (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2 ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);
	svFloatS1D2dArray (inArray2, lArray2);
	ComplexMultiply (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);

}

void ComplexAdd (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2 ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);
	svFloatS1D2dArray (inArray2, lArray2);
	ComplexAdd (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);

}

void ComplexSubtract (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2 ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);
	svFloatS1D2dArray (inArray2, lArray2);
	ComplexSubtract (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);

}

void ComplexDivide (IntS inPoints, FloatS1D &inArray1, FloatS1D &inArray2 ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints], lArray2[numPoints], lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);
	svFloatS1D2dArray (inArray2, lArray2);
	ComplexDivide (numPoints,lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);

}

void CartesianToPolar (IntS inPoints, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	unsigned int sz;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	CartesianToPolar(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void PolarToCartesian (IntS inPoints, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	unsigned int sz;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	PolarToCartesian(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
