#include "DiagCommonSupport.h"

void gfskQuadData(IntS inPoints, FloatS1D &dataArray, IntS osf, FloatS btProd, FloatS modIndex, IntS numSymbols, bool xsinx, FloatS1D &outArrayI ,FloatS1D &outArrayQ)
{
	int numPoints = inPoints, o_sf = osf, symbols = numSymbols;
	double bt = btProd, mod_index = modIndex;
	double lArray[numPoints];
	double lArray2[numPoints*o_sf];
	double lArray3[numPoints*o_sf];
	svFloatS1D2dArray (dataArray, lArray);
	gfskQuadData(numPoints,lArray,o_sf,bt,mod_index,symbols,xsinx,lArray2,lArray3);
	dArray2svFloatS1D (lArray2,outArrayI);
	dArray2svFloatS1D (lArray3,outArrayQ);
}
void iqData (IntS inPoints, FloatS1D &inArrayI, FloatS1D &inArrayQ, IntS osf, FloatS filterParameter, enum filterType filter, IntS numSymbols, bool xsinx, FloatS1D &outArrayI ,FloatS1D &outArrayQ)
{
	int numPoints = inPoints, o_sf = osf, symbols = numSymbols;
	double filterParam = filterParameter;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[numPoints*o_sf];
	double lArray4[numPoints*o_sf];
	svFloatS1D2dArray (inArrayI, lArray);
	svFloatS1D2dArray (inArrayQ, lArray2);
	iqData(numPoints,lArray,lArray2,o_sf,filterParam,filter,symbols,xsinx,lArray3,lArray4);
	dArray2svFloatS1D (lArray3,outArrayI);
	dArray2svFloatS1D (lArray4,outArrayQ);
}
void filteredData (IntS inPoints, FloatS1D &inArray, IntS osf, FloatS filterParameter, enum filterType filter, IntS numSymbols, bool xsinx, FloatS1D &outArray)
{
	int numPoints = inPoints, o_sf = osf, symbols = numSymbols;
	double filterParam = filterParameter;
	double lArray[numPoints];
	double lArray2[numPoints*o_sf];
	svFloatS1D2dArray (inArray, lArray);
	filteredData(numPoints,lArray,o_sf,filterParam,filter,symbols,xsinx,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}
void QuadratureDemodulator (IntS inPoints, IntS carOsf, IntS symbolOsf, FloatS1D &refArray, FloatS1D &inArray , FloatS1D &outArrayI , FloatS1D &outArrayQ)
{
	int osf = carOsf, sym_osf = symbolOsf;
	int numPoints = inPoints, outPoints = 2*numPoints/osf;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[outPoints];
	double lArray4[outPoints];
	svFloatS1D2dArray (inArray, lArray);
	svFloatS1D2dArray (refArray, lArray2);
	QuadratureDemodulator(numPoints,osf,sym_osf,lArray2,lArray,lArray3,lArray4);
	dArray2svFloatS1D (lArray3,outArrayI);
	dArray2svFloatS1D (lArray4,outArrayQ);
}
void QuadratureModulator (IntS inPoints, IntS carOsf, FloatS carPhaseDeg, FloatS1D &inArrayI, FloatS1D &inArrayQ , FloatS1D &outArray)
{
	int osf = carOsf;
	int numPoints = inPoints, outPoints = osf*numPoints/2;
	double carPhase = carPhaseDeg;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[outPoints];
	svFloatS1D2dArray (inArrayI, lArray);
	svFloatS1D2dArray (inArrayQ, lArray2);
	QuadratureModulator(numPoints,osf,carPhase,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void QuadratureModulatorImpaired (IntS inPoints, IntS carOsf, FloatS carPhaseDeg, FloatS percentAmpError, FloatS percentCarrierLeakage, FloatS phaseErrorDeg,  FloatS1D &inArrayI, FloatS1D &inArrayQ, FloatS1D &outArray)
{
	int osf = carOsf;
	int numPoints = inPoints, outPoints = osf*numPoints/2;
	double carPhase = carPhaseDeg, ampError = percentAmpError, carLeakage = percentCarrierLeakage, phaseImbalance = phaseErrorDeg;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[outPoints];
	svFloatS1D2dArray (inArrayI, lArray);
	svFloatS1D2dArray (inArrayQ, lArray2);
	QuadratureModulatorImpaired(numPoints,osf,carPhase,ampError,carLeakage,phaseImbalance,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}
void FmDemodulator (IntS inPoints, IntS carOsf, IntS symbolOsf, FloatS1D &refArray, FloatS1D &inArray ,FloatS1D &outArray)
{
	int osf = carOsf, sym_osf = symbolOsf;
	int numPoints = inPoints, outPoints = 2*numPoints/osf;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[outPoints];
	svFloatS1D2dArray (inArray, lArray);
	svFloatS1D2dArray (refArray, lArray2);
	FmDemodulator(numPoints,osf,sym_osf,lArray2,lArray,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}

void complexModulation (IntS inPoints, IntS carOsf ,FloatS1D &inArrayI, FloatS1D &inArrayQ, FloatS1D &outArray)
{
	int osf = carOsf;
	int numPoints = inPoints, outPoints = osf*numPoints/2;
	double lArray[numPoints];
	double lArray2[numPoints];
	double lArray3[outPoints];
	svFloatS1D2dArray (inArrayI, lArray);
	svFloatS1D2dArray (inArrayQ, lArray2);
	complexModulation(numPoints,osf,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray3,outArray);
}

void complexDemodulation (IntS inPoints, IntS carOsf ,FloatS1D &inArray, FloatS1D &outArrayI, FloatS1D &outArrayQ)
{
	int osf = carOsf;
	int numPoints = inPoints, outPoints = 2*numPoints/osf;
	double lArray[numPoints];
	double lArray2[outPoints];
	double lArray3[outPoints];
	svFloatS1D2dArray (inArray, lArray);
	complexDemodulation(numPoints,osf,lArray,lArray2,lArray3);
	dArray2svFloatS1D (lArray2,outArrayI);
	dArray2svFloatS1D (lArray3,outArrayQ);
}

void complexFrequencyTranslation(IntS inPoints, FloatS pcntFreqShift, FloatS phaseOffsetRad, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints;
	double pFS = pcntFreqShift, phase = phaseOffsetRad;
	double lArray[numPoints];
	double lArray2[numPoints];
	svFloatS1D2dArray (inArray, lArray);
	complexFrequencyTranslation(numPoints,pFS,phase,lArray,lArray2);
	dArray2svFloatS1D (lArray2,outArray);
}

void ddcComplexEnvelopeMag(IntS inPoints, IntS ptsPerCapture, BoolS isCW, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints,capSize = ptsPerCapture ,outPoints , j = 0;
	int startDex,stopDex,stepDex;
	FloatS i,q,mag;

	if (isCW)
	    outPoints = numPoints/capSize;
	else
	    outPoints = numPoints;

	double lArray[numPoints];
	double lArray2[outPoints];
	svFloatS1D2dArray (inArray, lArray);

	for (int k = 0; k < outPoints; k++)
	{
	     if (isCW)
	     {
	     	startDex = startDex + j;
		stopDex = startDex + capSize - 1;
	     	i = Mean(startDex,stopDex,stepDex,lArray);
		q = Mean(startDex,stopDex,stepDex,lArray);
		lArray2[k] = sqrt(i*i+q*q);
		j = j  + capSize;
	     }
	     else
	     {
	     	startDex = startDex + j;
		stopDex = startDex + 1;
	     	i = lArray[startDex];
		q = lArray[stopDex];
		lArray2[k] = sqrt(i*i+q*q);
		j = j  + 2;
	     }
	}
	dArray2svFloatS1D (lArray2,outArray);
}

void ddcComplexEnvelopePhase(IntS inPoints, IntS ptsPerCapture, BoolS isCW, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints,capSize = ptsPerCapture ,outPoints , j = 0;
	int startDex,stopDex,stepDex;
	FloatS i,q,mag;

	if (isCW)
	    outPoints = numPoints/capSize;
	else
	    outPoints = numPoints;

	double lArray[numPoints];
	double lArray2[outPoints];
	svFloatS1D2dArray (inArray, lArray);

	for (int k = 0; k < outPoints; k++)
	{
	     if (isCW)
	     {
	     	startDex = startDex + j;
		stopDex = startDex + capSize - 1;
	     	i = Mean(startDex,stopDex,stepDex,lArray);
		q = Mean(startDex,stopDex,stepDex,lArray);
		lArray2[k] = atan2(q,i);
		j = j  + capSize;
	     }
	     else
	     {
	     	startDex = startDex + j;
		stopDex = startDex + 1;
	     	i = lArray[startDex];
		q = lArray[stopDex];
		lArray2[k] = atan2(q,i);
		j = j  + 2;
	     }
	}
	dArray2svFloatS1D (lArray2,outArray);
}
void ddcComplexEnvelope(IntS inPoints, IntS ptsPerCapture, BoolS isCW, FloatS1D &inArray, FloatS1D &outArray)
{
	int numPoints = inPoints,capSize = ptsPerCapture ,outPoints , j = 0;
	int startDex,stopDex,stepDex;
	FloatS i,q,mag;

	if (isCW)
	    outPoints = 2*numPoints/capSize;
	else
	    outPoints = numPoints;

	double lArray[numPoints];
	double lArray2[outPoints];
	svFloatS1D2dArray (inArray, lArray);

	if (isCW)
	{
	    for (int k = 0; k < outPoints; k=k+2)
	    {
	     	startDex = startDex + j;
		stopDex = startDex + capSize - 1;
	     	i = Mean(startDex,stopDex,stepDex,lArray);
		q = Mean(startDex,stopDex,stepDex,lArray);
		lArray2[k] = i;
		lArray2[k+1] = q;
		j = j  + capSize;
	    }
	    dArray2svFloatS1D (lArray2,outArray);
	}
	else
	    dArray2svFloatS1D (lArray,outArray);

}
