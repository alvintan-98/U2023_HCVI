#include "DiagCommonSupport.h"

IntS checkParameters(fftType FftType, IntS inPoints, IntS fundBin, IntS lowerInBandBin, IntS UpperInBandBin)
{
	int numPoints = inPoints, fund = fundBin, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
	return(checkParameters(FftType,numPoints,fund,inBandL,inBandU));
}

FloatS  measureTHD  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D &timeArray, bool inDB, IntS lowerInBandBin, IntS UpperInBandBin)
{
	int sz;
	int numPoints = inPoints, fund = fundBin, nHarms = numHarms, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
	double lValue;
	double *lArray;
	sz = timeArray.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeArray, lArray);
	lValue = measureTHD (numPoints, fund, nHarms, lArray, inDB, inBandL, inBandU);
	delete [] lArray;
	return(lValue);
}

FloatS  measureSNHR (IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS startBin, IntS UpperInBandBin)
{
	int sz;
	int numPoints = inPoints, fund = fundBin, start = startBin, inBandU = UpperInBandBin;
	double lValue;
	double *lArray;
	sz = timeArray.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeArray, lArray);
	lValue = measureSNHR (numPoints, fund, lArray, start, inBandU);
	delete [] lArray;
	return(lValue);
}

FloatS  measureSINAD(IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS lowerInBandBin, IntS UpperInBandBin)
{
	int sz;
	int numPoints = inPoints, fund = fundBin, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
	double lValue;
	double *lArray;
	sz = timeArray.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeArray, lArray);
	lValue = measureSINAD (numPoints, fund, lArray, inBandL, inBandU);
	delete [] lArray;
	return(lValue);
}

FloatS  measureSFDR (IntS inPoints, IntS fundBin, FloatS1D &timeDomain, FloatS percent)
{
	int sz;
	int numPoints = inPoints, fund = fundBin;
	double lValue,lValue2 = percent;
	double *lArray;
	sz = timeDomain.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeDomain, lArray);
	lValue = measureSFDR (numPoints, fund, lArray, lValue2);
	delete [] lArray;
	return(lValue);
}

FloatS  measureNoiseRms(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin, IntS UpperInBandBin)
{
	int sz;
	int numPoints = inPoints, fund = fundBin, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
	double lValue;
	double *lArray;
	sz = timeDomain.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeDomain, lArray);
	lValue = measureNoiseRms (numPoints, fund, lArray, inBandL, inBandU);
	delete [] lArray;
	return(lValue);
}

FloatS  measureNoisePk2Pk(IntS inPoints, IntS fundBin, FloatS1D &timeDomain, IntS lowerInBandBin, IntS UpperInBandBin)
{
	int sz;
	int numPoints = inPoints, fund = fundBin, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
	double lValue;
	double *lArray;
	sz = timeDomain.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeDomain, lArray);
	lValue = measureNoisePk2Pk (numPoints, fund, lArray, inBandL, inBandU);
	delete [] lArray;
	return(lValue);
}

FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS loFreq , FloatS sampleFreq ,FloatS1D &timeArray)
{
	int sz;
	int numPoints = inPoints;
	double lValue, rfTF1 = rfToneFreq1, rfTF2 = rfToneFreq2, lo = loFreq, Fs = sampleFreq;
	double *lArray;
	sz = timeArray.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeArray, lArray);
	lValue = calculateTOI (numPoints, rfTF1, rfTF2, lo, Fs, lArray);
	delete [] lArray;
	return(lValue);
}

FloatS calculateTOI (IntS inPoints, FloatS rfToneFreq1 , FloatS rfToneFreq2 , FloatS sampleFreq ,FloatS1D &timeArray)
{
	int sz;
	int numPoints = inPoints;
	double lValue, rfTF1 = rfToneFreq1, rfTF2 = rfToneFreq2, lo = 0.0, Fs = sampleFreq;
	double *lArray;
	sz = timeArray.GetSize();
	lArray = new double[sz];
	svFloatS1D2dArray (timeArray, lArray);
	lValue = calculateTOI (numPoints, rfTF1, rfTF2, lo, Fs, lArray);
	delete [] lArray;
	return(lValue);
}