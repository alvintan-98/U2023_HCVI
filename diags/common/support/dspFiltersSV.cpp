#include "DiagCommonSupport.h"

void GaussianLPF (IntS inPoints, IntS numSymbols, IntS osf, FloatS btProduct, FloatS1D &outArray)
{
	int numPoints = inPoints, symbols = numSymbols, o_sf = osf;
	double lValue = btProduct;
	double lArray[numPoints];
	GaussianLPF (numPoints, symbols, o_sf, lValue, lArray);
	dArray2svFloatS1D (lArray,outArray);
}
void RaisedCosineLPF (IntS inPoints, IntS numSymbols, IntS osf, FloatS alpha, FloatS1D &outArray)
{
	int numPoints = inPoints, symbols = numSymbols, o_sf = osf;
	double lValue = alpha;
	double lArray[numPoints];
	RaisedCosineLPF (numPoints, symbols, o_sf, lValue, lArray);
	dArray2svFloatS1D (lArray,outArray);
}
void RootRaisedCosineLPF (IntS inPoints, IntS numSymbols, IntS osf, FloatS alpha, FloatS1D &outArray)
{
	int numPoints = inPoints, symbols = numSymbols, o_sf = osf;
	double lValue = alpha;
	double lArray[numPoints];
	RootRaisedCosineLPF (numPoints, symbols, o_sf, lValue, lArray);
	dArray2svFloatS1D (lArray,outArray);
}
void LowPassFilter (IntS inPoints, IntS passbandBin, IntS stopbandBin, FloatS minAtten, FloatS1D &outArray)
{
	int numPoints = inPoints, passBand = passbandBin, stopBand = stopbandBin;
	double lValue = minAtten;
	double lArray[numPoints];
	LowPassFilter (numPoints, passBand, stopBand, lValue, lArray);
	dArray2svFloatS1D (lArray,outArray);
}
