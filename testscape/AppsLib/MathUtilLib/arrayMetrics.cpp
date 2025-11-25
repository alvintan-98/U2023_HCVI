
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"

template <class T>
T SumTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the sum of the points from startIndex to endIndex

	T	sum;
	int		i;
	if (stopDex < startDex+1)
		return  (T) inArray[startDex];
	else
	{
		sum = (T)0.0;
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			sum = sum + inArray[i];
		}
		return (sum);
	}
}
template <class T>
T RmsTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the rms of the points from startIndex to endIndex

	T	sumSquares, meanSquare, rmsVal;
	int		i,numPoints=0;
	if (stopDex < startDex+1)
		return (T) inArray[startDex];
	else
	{
		sumSquares = (T)0.0;
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			sumSquares = sumSquares + inArray[i]*inArray[i];
			numPoints = numPoints + 1;
		}
			meanSquare = sumSquares/(T)(numPoints);
			rmsVal = (T)sqrt((T)meanSquare);
			return (rmsVal);
	}
}

template <class T>
T MeanSqTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the mean of the squares of the points from startIndex to endIndex

	T	sumSquares, meanSquare;
	int		i,numPoints=0;
	if (stopDex < startDex+1)
		return (T)  inArray[startDex];
	else
	{
		sumSquares = (T)0.0;
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			sumSquares = sumSquares + inArray[i]*inArray[i];
			numPoints = numPoints + 1;
		}
			meanSquare = sumSquares/(T)(numPoints);
			return (meanSquare);
	}
}

template <class T>
T RssTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the root sum square of the points from startIndex to endIndex

	T	sumSquares, rssVal;
	int		i;
	if (stopDex < startDex+1)
		return (T)  inArray[startDex];
	else
	{
		sumSquares = (T)0.0;
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			sumSquares = sumSquares + inArray[i]*inArray[i];
		}
		rssVal = (T)sqrt((T)sumSquares);
		return (rssVal);
	}
}
template <class T>
T MeanTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the mean of the points from startIndex to endIndex

	T	sum;
	int		i,numPoints = 0;
	if (stopDex < startDex+1)
		return (T)  inArray[startDex];
	else
	{
		sum = (T)0.0;
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			sum = sum + inArray[i];
			numPoints = numPoints + 1;
		}
		return (sum/(T)numPoints);
	}
}

template <class T>
T VarianceTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in a time domain array and returns the total variance of the 
// sample set.  Which is calculated as RMS of the (sample set - mean of the sample set);
// The variance function is equal to the RMS function for arrays with a zero mean.

	T	mean, variance;
	T *tempArray;
	int		i,numPoints,index;
	numPoints = stopDex - startDex + 1;
	tempArray = new T[numPoints];

	if (stopDex < startDex+1)
	{
		delete [] tempArray;
		return (T)  inArray[startDex];
	}
	else
	{
		index = 0;
		mean = Mean(startDex,stopDex,stepDex,inArray);
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			tempArray[index] = inArray[i]-mean;
			index = index + 1;
		}
		variance = Rms(index,tempArray);
		delete [] tempArray;
		return (variance);
	}
}

template <class T>
T MaxValTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the sum of the points from startIndex to endIndex

	T	maxVal;
	int		i;
	maxVal = inArray[startDex];
	if (stopDex < startDex+1)
		return (T)  inArray[startDex];
	else
	{
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			if (inArray[i] > maxVal)
				maxVal = inArray[i];
		}
		return (maxVal);
	}
}

template <class T>
T MinValTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the sum of the points from startIndex to endIndex

	T	minVal;
	int		i;
	minVal = inArray[startDex];
	if (stopDex < startDex+1)
		return (T)  inArray[startDex];
	else
	{
		for (i=startDex; i<=stopDex; i=i+stepDex)
		{
			if (inArray[i] < minVal)
				minVal = inArray[i];
		}
		return (minVal);
	}
}

template <class T>
T Pk2PkValTemplate (int startDex, int stopDex, int stepDex, T *inArray)
{
// This function takes in an array and returns the sum of the points from startIndex to endIndex

	T	extrema[4];
	double pk2pk;

	ArrayExtrema(startDex, stopDex, stepDex, inArray, extrema);
	pk2pk = fabs((double)(extrema[0]-extrema[2]));
	return((T)pk2pk);
}

template <class T>
T DotProductTemplate (int startDex, int stopDex, int stepDex, T *inArray1, T *inArray2)
{
// This function calculates the dot product two input arrays.

	T   dotProduct;
	int		i;
	dotProduct = (T)0.0;
	for (i=startDex; i<=stopDex; i=i+stepDex)
	{
		dotProduct = dotProduct + inArray1[i]*inArray2[i];
	}

	return(dotProduct);
}
template <class T>
void EyeDiagramXdataTemplate (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, T *outArray)
{
// This function calculates the x-axis array to be used for an x-y scatter plot that would
// simulate an eye diagram from an oscilloscope. samplesPerSymbol and numSymbols tells the function 
// how many indices the x axis wants to span before circling back on itself.

	int		i,numPoints;
	numPoints = stopDex - startDex + 1;
	for (i=0; i<numPoints; i++)
	{
		outArray[i] = ((T)(i%(samplesPerSymbol*numSymbols)) - (T)((samplesPerSymbol*numSymbols)/2))/(T)(samplesPerSymbol*numSymbols);
	}

}

template <class T>
T ErrorVectorMagnitudeIQTemplate (int startDex, int stopDex, int osf, T *inArrayI, T *inArrayQ, T *refArrayI, T *refArrayQ)
{
// This function calculates the error vector magnitude of the quadrature data Arrays.

	T   *tempArray1;
	T   *tempArray2;
	T   *tempArray3;
	T   *tempArray4;
	T   *iError,*qError;
	T   evm=0.0,refMag,pkRefMag;
	int		i,count,numPoints;
	numPoints = (stopDex - startDex) + 1;
	tempArray1 = new T[numPoints];
	tempArray2 = new T[numPoints];
	tempArray3 = new T[numPoints];
	tempArray4 = new T[numPoints];
	for (i=0; i<numPoints; i++)
	{
		tempArray1[i] = inArrayI[startDex+i];
		tempArray2[i] = inArrayQ[startDex+i];
		tempArray3[i] = refArrayI[startDex+i];
		tempArray4[i] = refArrayI[startDex+i];
	}

	iError = new T[numPoints/osf];
	qError = new T[numPoints/osf];
	// For IQ and FSK Type demodulation, EVM measurements are actually perfomed on the 
	// baseband I and Q samples
	count=0;
	evm = 0.0;
	pkRefMag = -9999.0;

	for (i=osf/2-1;i<numPoints;i=i+osf)
	{
		refMag = (tempArray3[i]*tempArray3[i]+tempArray4[i]*tempArray4[i]);
		if (refMag>pkRefMag)
			pkRefMag = refMag;
		iError[count] = tempArray1[i]-tempArray3[i];
		qError[count] = tempArray2[i]-tempArray4[i];
		evm = evm + iError[count]*iError[count]+qError[count]*qError[count];
		count++;
	}
	evm = (evm/(T)count);

	delete [] tempArray1;
	delete [] tempArray2;
	delete [] tempArray3;
	delete [] tempArray4;
	delete [] iError;
	delete [] qError;
	return(sqrt(evm/pkRefMag)*100.0);
}


template <class T>
void LinearFitTemplate(int startDex, int stopDex, int stepDex, T *inArrayX, T *inArrayY, T *bestFitMB)
{
// This function calculates the least squares best linear fit to the x y data arrays.

	T   *tempArray1;
	T   *tempArray2;

	T   ATA_11,ATA_12,ATA_21,ATA_22,ATY_1,ATY_2,detATA;
	int i, numPoints, index = 0;
	numPoints = (stopDex - startDex) + 1;

	tempArray1 = new T[numPoints];
	tempArray2 = new T[numPoints];

	for (i=startDex; i<=stopDex; i=i+stepDex)
	{
		tempArray1[index] = inArrayX[startDex+i];
		tempArray2[index] = inArrayY[startDex+i];
		index = index + 1;
	}

	ATA_11 = T (index);
	ATA_12 = Sum (index, tempArray1);
	ATA_21 = ATA_12;
	ATA_22 = DotProduct (index, tempArray1, tempArray1);

	ATY_1 = Sum (index, tempArray2);	
	ATY_2 = DotProduct (index, tempArray1, tempArray2);	

	detATA = (ATA_11*ATA_22-ATA_12*ATA_21);

	bestFitMB[0] = (ATA_11*ATY_2-ATY_1*ATA_21)/detATA;
	bestFitMB[1] = (ATY_1*ATA_22-ATA_12*ATY_2)/detATA;

	delete [] tempArray1;
	delete [] tempArray2;
}

template <class T>
T thdTemplate (int inPoints, int fundBin, int numHarms, T *timeArray, bool inDB)
{
// This function takes in timeArray and returns the ratio of the total power in numHarms
// relative to the fundamental power contained in fundBin.  The ratio can be returned in dB or linear.  To
// express the linear ratio in %, multiply the returned value by 100.  Note, each harmonic will
// be contained in a bin k*fundBin and k*fundBin must never exceed inPoints.

	T	thd,sum;
	int		i;
	if (inPoints < numHarms*fundBin+1)
		return  (T) 9999999.0;  // error
	else
	{
		T   *freqArray;
		freqArray = new T[inPoints];

		Pwrfft (inPoints, false, timeArray ,freqArray);
		thd = (T)1.0/freqArray[fundBin+1];
		sum = (T)0.0;
		for (i=2*fundBin+1; i<=inPoints; i=i+fundBin)
		{
			sum = sum + freqArray[i];
		}
		delete [] freqArray;
		thd = thd*sum;
		if (inDB)
			thd = PowerGainTodB (thd);
		return (thd);
	}
}

// Now define header definitions here using templates

double THD (int inPoints, int fundBin, int numHarms, double *timeArray, bool inDB)
{
	return(thdTemplate (inPoints, fundBin, numHarms, timeArray, inDB));
}
float THD (int inPoints, int fundBin, int numHarms, float *timeArray, bool inDB)
{
	return(thdTemplate (inPoints, fundBin, numHarms, timeArray, inDB));
}

double Sum (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(SumTemplate (startDex, stopDex, stepDex, inArray));
}
double Sum (int startDex, int stopDex, double *inArray )
{
	return(SumTemplate (startDex, stopDex, 1, inArray));
}
double Sum (int inPoints, double *inArray )
{
	return(SumTemplate (0, inPoints-1, 1, inArray));
}
float Sum (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(SumTemplate (startDex, stopDex, stepDex, inArray));
}
float Sum (int startDex, int stopDex, float *inArray )
{
	return(SumTemplate (startDex, stopDex, 1, inArray));
}
float Sum (int inPoints, float *inArray )
{
	return(SumTemplate (0, inPoints-1, 1, inArray));
}
int Sum (int startDex, int stopDex, int stepDex, int *inArray )
{
	return(SumTemplate (startDex, stopDex, stepDex, inArray));
}
int Sum (int startDex, int stopDex, int *inArray )
{
	return(SumTemplate (startDex, stopDex, 1, inArray));
}
int Sum (int inPoints, int *inArray )
{
	return(SumTemplate (0, inPoints-1, 1, inArray));
}

double Rms (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(RmsTemplate (startDex, stopDex, stepDex, inArray));
}
double Rms (int startDex, int stopDex, double *inArray )
{
	return(RmsTemplate (startDex, stopDex, 1, inArray));
}
double Rms (int inPoints, double *inArray )
{
	return(RmsTemplate (0, inPoints-1, 1, inArray));
}
float Rms (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(RmsTemplate (startDex, stopDex, stepDex, inArray));
}
float Rms (int startDex, int stopDex, float *inArray )
{
	return(RmsTemplate (startDex, stopDex, 1, inArray));
}
float Rms (int inPoints, float *inArray )
{
	return(RmsTemplate (0, inPoints-1, 1, inArray));
}

double MeanSq (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(MeanSqTemplate (startDex, stopDex, stepDex, inArray));
}
double MeanSq (int startDex, int stopDex, double *inArray )
{
	return(MeanSqTemplate (startDex, stopDex, 1, inArray));
}
double MeanSq (int inPoints, double *inArray )
{
	return(MeanSqTemplate (0, inPoints-1, 1, inArray));
}
float MeanSq (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(MeanSqTemplate (startDex, stopDex, stepDex, inArray));
}
float MeanSq (int startDex, int stopDex, float *inArray )
{
	return(MeanSqTemplate (startDex, stopDex, 1, inArray));
}
float MeanSq (int inPoints, float *inArray )
{
	return(MeanSqTemplate (0, inPoints-1, 1, inArray));
}

double Rss (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(RssTemplate (startDex, stopDex, stepDex, inArray));
}
double Rss (int startDex, int stopDex, double *inArray )
{
	return(RssTemplate (startDex, stopDex, 1, inArray));
}
double Rss (int inPoints, double *inArray )
{
	return(RssTemplate (0, inPoints-1, 1, inArray));
}
float Rss (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(RssTemplate (startDex, stopDex, stepDex, inArray));
}
float Rss (int startDex, int stopDex, float *inArray )
{
	return(RssTemplate (startDex, stopDex, 1, inArray));
}
float Rss (int inPoints, float *inArray )
{
	return(RssTemplate (0, inPoints-1, 1, inArray));
}

double Mean (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(MeanTemplate (startDex, stopDex, stepDex, inArray));
}
double Mean (int startDex, int stopDex, double *inArray )
{
	return(MeanTemplate (startDex, stopDex, 1, inArray));
}
double Mean (int inPoints, double *inArray )
{
	return(MeanTemplate (0, inPoints-1, 1, inArray));
}
float Mean (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(MeanTemplate (startDex, stopDex, stepDex, inArray));
}
float Mean (int startDex, int stopDex, float *inArray )
{
	return(MeanTemplate (startDex, stopDex, 1, inArray));
}
float Mean (int inPoints, float *inArray )
{
	return(MeanTemplate (0, inPoints-1, 1, inArray));
}

double Variance (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(VarianceTemplate (startDex, stopDex, stepDex, inArray));
}
double Variance (int startDex, int stopDex, double *inArray )
{
	return(VarianceTemplate (startDex, stopDex, 1, inArray));
}
double Variance (int inPoints, double *inArray )
{
	return(VarianceTemplate (0, inPoints-1, 1, inArray));
}
float Variance (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(VarianceTemplate (startDex, stopDex, stepDex, inArray));
}
float Variance (int startDex, int stopDex, float *inArray )
{
	return(VarianceTemplate (startDex, stopDex, 1, inArray));
}
float Variance (int inPoints, float *inArray )
{
	return(VarianceTemplate (0, inPoints-1, 1, inArray));
}

double Pk2PkVal (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, stepDex, inArray));
}
double Pk2PkVal (int startDex, int stopDex, double *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, 1, inArray));
}
double Pk2PkVal (int inPoints, double *inArray )
{
	return(Pk2PkValTemplate (0, inPoints-1, 1, inArray));
}
float Pk2PkVal (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, stepDex, inArray));
}
float Pk2PkVal (int startDex, int stopDex, float *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, 1, inArray));
}
float Pk2PkVal (int inPoints, float *inArray )
{
	return(Pk2PkValTemplate (0, inPoints-1, 1, inArray));
}
int Pk2PkVal (int startDex, int stopDex, int stepDex, int *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, stepDex, inArray));
}
int Pk2PkVal (int startDex, int stopDex, int *inArray )
{
	return(Pk2PkValTemplate (startDex, stopDex, 1, inArray));
}
int Pk2PkVal (int inPoints, int *inArray )
{
	return(Pk2PkValTemplate (0, inPoints-1, 1, inArray));
}

double MaxVal (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(MaxValTemplate (startDex, stopDex, stepDex, inArray));
}
double MaxVal (int startDex, int stopDex, double *inArray )
{
	return(MaxValTemplate (startDex, stopDex, 1, inArray));
}
double MaxVal (int inPoints, double *inArray )
{
	return(MaxValTemplate (0, inPoints-1, 1, inArray));
}
float MaxVal (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(MaxValTemplate (startDex, stopDex, stepDex, inArray));
}
float MaxVal (int startDex, int stopDex, float *inArray )
{
	return(MaxValTemplate (startDex, stopDex, 1, inArray));
}
float MaxVal (int inPoints, float *inArray )
{
	return(MaxValTemplate (0, inPoints-1, 1, inArray));
}
int MaxVal (int startDex, int stopDex, int stepDex, int *inArray )
{
	return(MaxValTemplate (startDex, stopDex, stepDex, inArray));
}
int MaxVal (int startDex, int stopDex, int *inArray )
{
	return(MaxValTemplate (startDex, stopDex, 1, inArray));
}
int MaxVal (int inPoints, int *inArray )
{
	return(MaxValTemplate (0, inPoints-1, 1, inArray));
}


double MinVal (int startDex, int stopDex, int stepDex, double *inArray )
{
	return(MinValTemplate (startDex, stopDex, stepDex, inArray));
}
double MinVal (int startDex, int stopDex, double *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
double MinVal (int inPoints, double *inArray )
{
	return(MinValTemplate (0, inPoints-1, 1, inArray));
}
float MinVal (int startDex, int stopDex, int stepDex, float *inArray )
{
	return(MinValTemplate (startDex, stopDex, stepDex, inArray));
}
float MinVal (int startDex, int stopDex, float *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
float MinVal (int inPoints, float *inArray )
{
	return(MinValTemplate (0, inPoints-1, 1, inArray));
}
int MinVal (int startDex, int stopDex, int stepDex, int *inArray )
{
	return(MinValTemplate (startDex, stopDex, stepDex, inArray));
}
int MinVal (int startDex, int stopDex, int *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
int MinVal (int inPoints, int *inArray )
{
	return(MinValTemplate (0, inPoints-1, 1, inArray));
}

unsigned int MaxVal (int startDex, int stopDex, int stepDex, unsigned int *inArray )
{
	return(MaxValTemplate (startDex, stopDex, stepDex, inArray));
}
unsigned int MaxVal (int startDex, int stopDex, unsigned int *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
unsigned int MaxVal (int inPoints, unsigned int *inArray )
{
	return(MaxValTemplate (0, inPoints-1, 1, inArray));
}
unsigned short MaxVal (int startDex, int stopDex, int stepDex, unsigned short *inArray )
{
	return(MaxValTemplate (startDex, stopDex, stepDex, inArray));
}
unsigned short MaxVal (int startDex, int stopDex, unsigned short *inArray )
{
	return(MaxValTemplate (startDex, stopDex, 1, inArray));
}
unsigned short MaxVal (int inPoints, unsigned short *inArray )
{
	return(MaxValTemplate (0, inPoints-1, 1, inArray));
}

unsigned int MinVal (int startDex, int stopDex, int stepDex, unsigned int *inArray )
{
	return(MinValTemplate (startDex, stopDex, stepDex, inArray));
}
unsigned int MinVal (int startDex, int stopDex, unsigned int *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
unsigned int MinVal (int inPoints, unsigned int *inArray )
{
	return(MinValTemplate (0, inPoints-1, 1, inArray));
}
unsigned short MinVal (int startDex, int stopDex, int stepDex, unsigned short *inArray )
{
	return(MinValTemplate (startDex, stopDex, stepDex, inArray));
}
unsigned short MinVal (int startDex, int stopDex, unsigned short *inArray )
{
	return(MinValTemplate (startDex, stopDex, 1, inArray));
}
unsigned short MinVal (int inPoints, unsigned short *inArray )
{
	return(MinValTemplate (0, inPoints-1, 1, inArray));
}


//==============================================================================
double DotProduct (int startDex, int stopDex, int stepDex, double *inArray1, double *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, stepDex, inArray1, inArray2));
}
double DotProduct (int startDex, int stopDex, double *inArray1, double *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, 1, inArray1, inArray2));
}
double DotProduct (int inPoints, double *inArray1, double *inArray2)
{
	return(DotProductTemplate (0, inPoints-1, 1, inArray1, inArray2));
}
float DotProduct (int startDex, int stopDex, int stepDex, float *inArray1, float *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, stepDex, inArray1, inArray2));
}
float DotProduct(int startDex, int stopDex, float *inArray1, float *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, 1, inArray1, inArray2));
}
float DotProduct (int inPoints, float *inArray1, float *inArray2)
{
	return(DotProductTemplate (0, inPoints-1, 1, inArray1, inArray2));
}
int DotProduct (int startDex, int stopDex, int stepDex, int *inArray1, int *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, stepDex, inArray1, inArray2));
}
int DotProduct(int startDex, int stopDex, int *inArray1, int *inArray2)
{
	return(DotProductTemplate (startDex, stopDex, 1, inArray1, inArray2));
}
int DotProduct (int inPoints, int *inArray1, int *inArray2)
{
	return(DotProductTemplate (0, inPoints-1, 1, inArray1, inArray2));
}

double ErrorVectorMagnitudeIQ (int startDex, int stopDex, int osf, double *inArrayI, double *inArrayQ, double *refArrayI, double *refArrayQ)
{
	return(ErrorVectorMagnitudeIQTemplate (startDex, stopDex, osf, inArrayI, inArrayQ, refArrayI, refArrayQ));
}
double ErrorVectorMagnitudeIQ (int inPoints, int osf, double *inArrayI, double *inArrayQ, double *refArrayI, double *refArrayQ)
{
	return(ErrorVectorMagnitudeIQTemplate (0, inPoints-1, osf, inArrayI, inArrayQ, refArrayI, refArrayQ));
}
float ErrorVectorMagnitudeIQ (int startDex, int stopDex, int osf, float *inArrayI, float *inArrayQ, float *refArrayI, float *refArrayQ)
{
	return(ErrorVectorMagnitudeIQTemplate (startDex, stopDex, osf, inArrayI, inArrayQ, refArrayI, refArrayQ));
}
float ErrorVectorMagnitudeIQ (int inPoints, int osf, float *inArrayI, float *inArrayQ, float *refArrayI, float *refArrayQ)
{
	return(ErrorVectorMagnitudeIQTemplate (0, inPoints-1, osf, inArrayI, inArrayQ, refArrayI, refArrayQ));
}

void LinearFit(int startDex, int stopDex, int stepDex, double *inArrayX, double *inArrayY, double *bestFitMB)
{
	LinearFitTemplate (startDex, stopDex, stepDex, inArrayX, inArrayY,bestFitMB);
}
void LinearFit(int startDex, int stopDex, double *inArrayX, double *inArrayY, double *bestFitMB)
{
	LinearFitTemplate (startDex, stopDex, 1, inArrayX, inArrayY,bestFitMB);
}
void LinearFit(int inPoints, double *inArrayX, double *inArrayY, double *bestFitMB)
{
	LinearFitTemplate (0, inPoints-1, 1, inArrayX, inArrayY,bestFitMB);
}
void LinearFit(int startDex, int stopDex, int stepDex, float *inArrayX, float *inArrayY, float *bestFitMB)
{
	LinearFitTemplate (startDex, stopDex, stepDex, inArrayX, inArrayY,bestFitMB);
}
void LinearFit(int startDex, int stopDex, float *inArrayX, float *inArrayY, float *bestFitMB)
{
	LinearFitTemplate (startDex, stopDex, 1, inArrayX, inArrayY,bestFitMB);
}
void LinearFit(int inPoints, float *inArrayX, float *inArrayY, float *bestFitMB)
{
	LinearFitTemplate (0, inPoints-1, 1, inArrayX, inArrayY,bestFitMB);
}

void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, double *outArray)
{
	EyeDiagramXdataTemplate (0, numPoints-1, samplesPerSymbol, numSymbols, outArray);
}
void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, double *outArray)
{
	EyeDiagramXdataTemplate (startDex, stopDex, samplesPerSymbol, numSymbols, outArray);
}
void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, float *outArray)
{
	EyeDiagramXdataTemplate (0, numPoints-1, samplesPerSymbol, numSymbols, outArray);
}
void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, float *outArray)
{
	EyeDiagramXdataTemplate (startDex, stopDex, samplesPerSymbol, numSymbols, outArray);
}
void EyeDiagramXdata (int numPoints, int samplesPerSymbol, int numSymbols, int *outArray)
{
	EyeDiagramXdataTemplate (0, numPoints-1, samplesPerSymbol, numSymbols, outArray);
}
void EyeDiagramXdata (int startDex, int stopDex, int samplesPerSymbol, int numSymbols, int *outArray)
{
	EyeDiagramXdataTemplate (startDex, stopDex, samplesPerSymbol, numSymbols, outArray);
}
