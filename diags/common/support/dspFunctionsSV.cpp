#include "DiagCommonSupport.h"

void cMagfft (IntS inPoints, bool vrms, FloatS1D &timeArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	cMagfft(numPoints,vrms,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void cLogdBm (IntS inPoints, FloatS impedance, FloatS1D &timeArray ,FloatS1D &dBmArray)
{
	int numPoints = inPoints;
	double lValue = impedance;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	cLogdBm(numPoints,lValue,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBmArray);
}
void Magfft (IntS inPoints, bool vrms, FloatS1D &timeArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	Magfft(numPoints,vrms,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void Pwrfft (IntS inPoints, bool avgPwr, FloatS1D &timeArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	Pwrfft(numPoints,avgPwr,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void LogdBc (IntS inPoints, IntS refBin, FloatS1D &timeArray ,FloatS1D &dBcArray)
{
	int numPoints = inPoints, ref = refBin;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	LogdBc(numPoints,ref,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBcArray);
}

void LogdBm (IntS inPoints, FloatS impedance, FloatS1D &timeArray ,FloatS1D &dBmArray)
{
	int numPoints = inPoints;
	double lValue = impedance;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	LogdBm(numPoints,lValue,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBmArray);
}

void LogdBV (IntS inPoints, FloatS1D &timeArray,FloatS1D &dBVArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	LogdBV(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBVArray);
}
void LogdBmV (IntS inPoints, FloatS1D &timeArray, FloatS1D &dBmVArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	LogdBmV(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBmVArray);
}
void LogdBu (IntS inPoints, FloatS1D &timeArray , FloatS1D &dBuArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	LogdBu(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,dBuArray);
}
void HilbertXfrm (IntS inPoints, FloatS1D &timeArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (timeArray, lArray);
	HilbertXfrm(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void CrossSpectrum (IntS inPoints, FloatS1D &refArray ,FloatS1D &dataArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (refArray, lArray);
	svFloatS1D2dArray (dataArray, lArray2);
	CrossSpectrum(numPoints,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void CrossCorrelation (IntS inPoints, FloatS1D &refArray ,FloatS1D &dataArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (refArray, lArray);
	svFloatS1D2dArray (dataArray, lArray2);
	CrossCorrelation(numPoints,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void ZeroPad (IntS inPoints, IntS  numZeros, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, numZ = numZeros;
	double lArray[numPoints];
	double lArray2[numPoints+numZ];
	svFloatS1D2dArray (inArray, lArray);
	ZeroPad(numPoints,numZ,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void ZeroRemove (IntS inPoints, IntS  numZeros, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, numZ = numZeros;
	double lArray[numPoints];
	double lArray2[numPoints-numZ];
	svFloatS1D2dArray (inArray, lArray);
	ZeroRemove(numPoints,numZ,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void ZeroPack (IntS inPoints, IntS  numZeros, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, numZ = numZeros;
	double lArray[numPoints];
	double lArray2[numPoints*(numZ+1)];
	svFloatS1D2dArray (inArray, lArray);
	ZeroPack(numPoints,numZ,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void Xsinx (IntS inPoints, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	HilbertXfrm(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void TimeDelay (IntS inPoints, FloatS percentDelay, FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lValue = percentDelay;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	TimeDelay(numPoints,lValue,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void upSampleData (IntS inPoints, IntS  outPoints ,FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, numPoints2 = outPoints;
	double lArray[numPoints];
	double lArray2[numPoints2];
	svFloatS1D2dArray (inArray, lArray);
	upSampleData(numPoints, numPoints2, lArray, lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void downSampleData (IntS inPoints, IntS  outPoints ,FloatS1D &inArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, numPoints2 = outPoints;
	double lArray[numPoints];
	double lArray2[numPoints2];
	svFloatS1D2dArray (inArray, lArray);
	downSampleData(numPoints, numPoints2, lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void Derivative (IntS inPoints, FloatS1D &timeArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (timeArray, lArray);
	Derivative(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void Integral (IntS inPoints, FloatS1D &timeArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (timeArray, lArray);
	Integral(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void Window(IntS winType, IntS inPoints, FloatS windowParameter,bool powerNormalize, FloatS1D &windowArray)
{
	int wType = winType;
	int numPoints = inPoints;
	double lValue = windowParameter;
	double lArray[numPoints];
	Window(wType, numPoints, lValue, powerNormalize, lArray);
	dArray2svFloatS1D (lArray,windowArray);
}
void Convolution (IntS inPoints, FloatS1D &inArray1 ,FloatS1D &inArray2 ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (inArray1, lArray);
	svFloatS1D2dArray (inArray2, lArray2);
	Convolution(numPoints,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void PhaseResponse (IntS inPoints, FloatS1D &timeArray ,FloatS1D &outArray, bool unWrap)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints/2];
	svFloatS1D2dArray (timeArray, lArray);
	PhaseResponse(numPoints,lArray,lArray2, unWrap);
	dArray2svFloatS1D (lArray2,outArray);
}
void ComplexEnvelope (IntS inPoints, FloatS1D &timeArray ,FloatS1D &outArray)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (timeArray, lArray);
	ComplexEnvelope(numPoints,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void CFFT(FloatS1D &inArray, FloatS1D &outArray, IntS inPoints)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	CFFT(lArray,lArray2,numPoints);
	dArray2svFloatS1D (lArray2,outArray);
}
void CIFFT(FloatS1D &inArray, FloatS1D &outArray, IntS inPoints)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	CIFFT(lArray,lArray2,numPoints);
	dArray2svFloatS1D (lArray2,outArray);
}
void RFFT(FloatS1D &inArray, FloatS1D &outArray, IntS inPoints)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	RFFT(lArray,lArray2,numPoints);
	dArray2svFloatS1D (lArray2,outArray);
}
void RIFFT(FloatS1D &inArray, FloatS1D &outArray, IntS inPoints)
{
	int numPoints = inPoints;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	RIFFT(lArray,lArray2,numPoints);
	dArray2svFloatS1D (lArray2,outArray);
}

void FirResponse (IntS inPoints, IntS  numTaps, FloatS1D &firCoef, FloatS1D &timeArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, nTaps = numTaps;
	double lArray[nTaps];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (firCoef, lArray);
	svFloatS1D2dArray (timeArray, lArray2);
	FirResponse(numPoints, nTaps, lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}

void decimateBy2 (IntS inPoints, IntS numTaps, FloatS1D &inArray, FloatS1D &firCoef, FloatS1D &outArray)
{
	int numPoints = inPoints, nTaps = numTaps;
	double lArray[nTaps];
	double lArray2[numPoints];
	double lArray3[numPoints/2];
	svFloatS1D2dArray (firCoef, lArray);
	svFloatS1D2dArray (inArray, lArray2);
	decimateBy2(numPoints, nTaps, lArray2, lArray, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void decimateBy2N (IntS inPoints, IntS  decimationFactor, IntS numTaps, FloatS1D &inArray, FloatS1D &firCoef, FloatS1D &outArray)
{
	int numPoints = inPoints, nTaps = numTaps, dFactor = decimationFactor;
	double lArray[nTaps];
	double lArray2[numPoints];
	double lArray3[numPoints/dFactor];
	svFloatS1D2dArray (firCoef, lArray);
	svFloatS1D2dArray (inArray, lArray2);
	decimateBy2N(numPoints, dFactor, nTaps, lArray2, lArray, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void interpolateBy2 (IntS inPoints, IntS numTaps, FloatS1D &inArray, FloatS1D &firCoef, FloatS1D &outArray)
{
	int numPoints = inPoints, nTaps = numTaps;
	double lArray[nTaps];
	double lArray2[numPoints];
	double lArray3[numPoints*2];
	svFloatS1D2dArray (firCoef, lArray);
	svFloatS1D2dArray (inArray, lArray2);
	interpolateBy2(numPoints, nTaps, lArray2, lArray, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void interpolateBy2N (IntS inPoints, IntS interpolationFactor, IntS numTaps, FloatS1D &inArray, FloatS1D &firCoef, FloatS1D &outArray)
{
	int numPoints = inPoints, nTaps = numTaps, iFactor = interpolationFactor;
	double lArray[nTaps];
	double lArray2[numPoints];
	double lArray3[numPoints*iFactor];
	svFloatS1D2dArray (firCoef, lArray);
	svFloatS1D2dArray (inArray, lArray2);
	interpolateBy2N(numPoints, iFactor, nTaps, lArray2, lArray, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}

void PowerSeriesResponse (IntS inPoints, IntS  numCoef, FloatS1D &pwrCoef, FloatS1D &timeArray ,FloatS1D &outArray)
{
	int numPoints = inPoints, nCoef = numCoef;
	double lArray[nCoef];
	double lArray2[numPoints];
	double lArray3[numPoints];
	svFloatS1D2dArray (pwrCoef, lArray);
	svFloatS1D2dArray (timeArray, lArray2);
	PowerSeriesResponse(numPoints, nCoef, lArray, lArray2, lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void PowerSeriesResponse (IntS inPoints, IntS  numCoef, IntS1D &pwrCoef, IntS1D &timeArray ,IntS1D &outArray)
{
	int numPoints = inPoints, nCoef = numCoef;
	int lArray[nCoef];
	int lArray2[numPoints];
	int lArray3[numPoints];
	svIntS1D2iArray (pwrCoef, lArray);
	svIntS1D2iArray (timeArray, lArray2);
	PowerSeriesResponse(numPoints, nCoef, lArray, lArray2, lArray3);
	iArray2svIntS1D (lArray3,outArray);
}
