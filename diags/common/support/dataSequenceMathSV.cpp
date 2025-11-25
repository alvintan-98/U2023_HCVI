#include "DiagCommonSupport.h"

void prbsGen(IntS degree,bool complete,IntS1D &prbsSequence)
{
	int deg = degree;
	int numPoints = (int)pow(2.0f,(float)deg); // max length of output sequence
	if (!complete)
		numPoints = numPoints - 1;

	int lArray[numPoints];
	prbsGen(deg,complete,lArray);
	iArray2svIntS1D (lArray,prbsSequence);
}
void prbsGen(IntS degree,bool complete,FloatS1D &prbsSequence)
{
	int deg = degree;
	int numPoints = (int)pow(2.0f,(float)deg); // max length of output sequence
	if (!complete)
		numPoints = numPoints - 1;

	double lArray[numPoints];
	prbsGen(deg,complete,lArray);
	dArray2svFloatS1D (lArray,prbsSequence);
}

void bipolarData(IntS inPoints, IntS1D &inArray, IntS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	bipolarData(numPoints,lArray,lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void bipolarData(IntS inPoints, IntS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	int lArray[numPoints];
	double lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	bipolarData(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void bipolarData(IntS inPoints, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	bipolarData(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void clockGen(IntS numPoints,IntS1D &outArray)
{
	int inPoints = numPoints;
	int lArray[inPoints];
	clockGen(inPoints,lArray);
	iArray2svIntS1D (lArray,outArray);
}
void clockGen(IntS numPoints,FloatS1D &outArray)
{
	int inPoints = numPoints;
	double lArray[inPoints];
	clockGen(inPoints,lArray);
	dArray2svFloatS1D (lArray,outArray);
}

void overSampledDataGen(IntS inPoints, IntS osf, IntS1D &inArray,IntS1D &outArray)
{
	int numPoints = inPoints, o_sf = osf;
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	overSampledDataGen(numPoints, o_sf, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void overSampledDataGen(IntS inPoints, IntS osf, IntS1D &inArray,FloatS1D &outArray)
{
	int numPoints = inPoints, o_sf = osf;
	int lArray[numPoints];
	double lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	overSampledDataGen(numPoints, o_sf, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void overSampledDataGen(IntS inPoints, IntS osf, FloatS1D &inArray,FloatS1D &outArray)
{
	int numPoints = inPoints, o_sf = osf;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	overSampledDataGen(numPoints, o_sf, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void quadratureDataGen(IntS inPoints, IntS1D &inArray,IntS1D &outArrayI, IntS1D &outArrayQ)
{
	int numPoints = inPoints;
	int lArray[numPoints];
	int lArray2[numPoints];
	int lArray3[numPoints];
	svIntS1D2iArray (inArray, lArray);
	quadratureDataGen(numPoints,lArray,lArray2, lArray3);
	iArray2svIntS1D (lArray2,outArrayI);
	iArray2svIntS1D (lArray3,outArrayQ);
}
void quadratureDataGen(IntS inPoints, IntS1D &inArray,FloatS1D &outArrayI, FloatS1D &outArrayQ)
{
	int numPoints = inPoints;
	int lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svIntS1D2iArray (inArray, lArray);
	quadratureDataGen(numPoints,lArray,lArray2, lArray3);
	dArray2svFloatS1D (lArray2,outArrayI);
	dArray2svFloatS1D (lArray3,outArrayQ);

}
void quadratureDataGen(IntS inPoints, FloatS1D &inArray,FloatS1D &outArrayI, FloatS1D &outArrayQ)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	quadratureDataGen(numPoints,lArray,lArray2, lArray3);
	dArray2svFloatS1D (lArray2,outArrayI);
	dArray2svFloatS1D (lArray3,outArrayQ);

}

void differentialEncoder(IntS inPoints, IntS modulus, IntS1D &inArray,IntS1D &outArray)
{
	int numPoints = inPoints, mod = modulus;
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	differentialEncoder(numPoints, mod, lArray, lArray2);
	iArray2svIntS1D (lArray2,outArray);
}
void lfsrSequenceGen(IntS degree, IntS numTaps, IntS numPoints, IntS1D &feedBackTaps, IntS1D &lsfrSequence)
{
	int deg = degree, taps = numTaps;
	int outPoints = numPoints;
	int lArray[taps];
	int lArray2[outPoints];
	svIntS1D2iArray (feedBackTaps, lArray);
	lfsrSequenceGen(deg,taps,outPoints,lArray,lArray2);
	iArray2svIntS1D (lArray2,lsfrSequence);
}
void bitValue(IntS inVal, IntS modulus, bool lsbFirst, IntS1D &outArray)
{
	int value = inVal, mod = modulus;
	int lArray[mod];
	bitValue(value, mod, lsbFirst, lArray);
	iArray2svIntS1D (lArray,outArray);
}
void dataCoder(IntS inPoints, IntS1D &inArray, IntS1D &outArray, enum coderType codingFormat)
{
	int numPoints = inPoints;
	int lArray[numPoints];
	int lArray2[numPoints];
	svIntS1D2iArray (inArray, lArray);
	dataCoder(numPoints, lArray, lArray2, codingFormat);
	iArray2svIntS1D (lArray2,outArray);
}