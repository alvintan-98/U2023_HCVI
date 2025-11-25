/*   MMMMMMMMMMMMMMMMMMMMMMMMMMMMM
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
void ArraySetTemplate (int startDex, int stopDex, int stepDex, T *array, T value )
{
	int i;
	// This function set all the elements of array
	for (i = startDex; i <= stopDex ; i=i+stepDex)
	{
		array[i] = value;
	}
}
template <class T>
void ArrayOfIndicesTemplate (int startDex, int stopDex, int stepDex, T *array, T value )
{
	int i;
	// This function set all the elements of array
	for (i = startDex; i <= stopDex ; i=i+stepDex)
	{
		array[i] = (T)i*value;
	}
}
template <class T, class U>
void ArrayCopyTemplate (int inPoints, T *inArray ,U *outArray)
{
	// This function copys the elements of inArray to outArray and can be used
	// to cast elements to different types

	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)inArray[i];
	}
}

template <class T, class U>
void ArrayShiftTemplate (int inPoints, int offset, T *inArray ,U *outArray)
{
	// This function shifts the elements of inArray to the right if offset is positive and 
	// to the left if offset is negative

	T   *tempArray1;
	int		i;
	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);
	if (offset != 0)
	{
		if (offset < 0)  // shift elements to the left
			for (i=0; i<inPoints; i++)
			{
				if (i < (inPoints + offset))
					outArray[i] = (U)tempArray1[i-offset];
				else
					outArray[i] = (U)tempArray1[i-inPoints-offset];
			}
		else			// shift elements to the right
			for (i=0; i<inPoints; i++)
			{
				if (i < offset)
					outArray[i] = (U)tempArray1[inPoints - offset + i];
				else
					outArray[i] = (U)tempArray1[i-offset];
			}
	}		
	else
		ArrayCopy(inPoints,tempArray1,outArray);
	delete [] tempArray1;
}
template <class T, class U>
void ArrayReverseTemplate (int inPoints, T *inArray ,U *outArray)
{
	// This function reverses the elements of inArray 
	T *tempArray1;

	int		i;
	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)tempArray1[(inPoints-1) - i];
	}
	delete [] tempArray1;
}

template <class T, class U>
void ArrayClipTemplate (int inPoints, T clip_val, bool bipolar , T *inArray ,U *outArray)
{
// This function performs a limiting operation on the input array.  Clip_val 
// defines the limiting value and bipolar determines whether the clipMLIB_PIng function
// should be performed on +/- max_val.

	int		i;
	T	mag,mag_clip;
	T	*tempArray1;

	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	for (i=0; i<inPoints; i++)
	{
		if (bipolar)
		{
			mag_clip = (T)fabs((double)(clip_val));
			mag = (T)fabs((double)(tempArray1[i]));
			if (mag > mag_clip)
				outArray[i] = ((U)(tempArray1[i])/(U)(mag))*mag_clip;
			else
				outArray[i] = (U)tempArray1[i];			
		}
		else
		{
			if (clip_val > 0)
			{
				if (tempArray1[i] >= clip_val)
					outArray[i] = (U)clip_val;
				else
					outArray[i] = (U)tempArray1[i];
			}
			else
			{
				if (tempArray1[i] <= clip_val)
					outArray[i] = (U)clip_val;
				else
					outArray[i] = (U)tempArray1[i];
			}
		}	
	}
	delete [] tempArray1;
}

template <class T, class U>
void ArrayExtremaTemplate (int startDex, int stopDex, int stepDex, T *inArray ,U *outArray)
{
// This function returns a four element array which defines the extrema of the 
// input array.  Element 1 is the max value, Element 2 is the index of the max val
// Element 3 is the min value and Element 4 is the index of the min value 

	int		i;
	T	maxVal,minVal;
	T	maxDex,minDex;

	maxVal = inArray[startDex];
	minVal = inArray[startDex]; 
	minDex = startDex;
	maxDex = stopDex;

	for (i=startDex; i <=stopDex; i=i+stepDex)
	{
		if (inArray[i] > maxVal)
		{
			maxVal = inArray[i];
			maxDex = (T)i;
		}
		if (inArray[i] < minVal)
		{
			minVal = inArray[i];
			minDex = (T)i;
		}
	}
	outArray[0] = (U)maxVal;
	outArray[1] = (U)maxDex;
	outArray[2] = (U)minVal;
	outArray[3] = (U)minDex;
}

template <class T, class U>
void ArrayGetValsTemplate (int inPoints, int startDex, int stopDex, int stepDex, T *inArray ,U *outArray)
{
	// This function gets the array elements of inArray starting at index startDex 
	// through index stopDex (inclusive) stepping indices by stepDex. It then passes them
	// to out array

	int		i,count;

	count = 0;
	for (i=startDex; i<=stopDex; i=i+stepDex)
	{
		outArray[count] = (U)inArray[i];
		count++;
	}
}
template <class T, class U>
void ArrayMultiplyTemplate (int inPoints, T *inArray1, T *inArray2 ,U *outArray)
{
// This function returns the  element by element product of the two input arrays 
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(inArray1[i]*inArray2[i]);
	}
}
template <class T, class U>
void ArrayScalarMultiplyTemplate (int inPoints, T *inArray, T scalarVal ,U *outArray)
{
// This function returns the  element by element product of the input array with scalarVal 
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(scalarVal*inArray[i]);
	}
}
template <class T, class U>
void ArrayCumSumTemplate (int inPoints, T *inArray ,U *outArray)
{
// This function returns an array whose elements are the cumulative sum
	// of the previous elements.  This is a form of numerical integration.
	int		i;

	T sum;
	sum = (T) 0.0;
	for (i=0; i<inPoints; i++)
	{
		sum = sum + inArray[i];
		outArray[i] = (U)sum;
	}
}
template <class T, class U>
void ArrayLog10Template (int inPoints, T *inArray ,U *outArray)
{
// This function returns an array whose elements are the base 10 logarithm
// of the input element.
	int		i;

	for (i=0; i<inPoints; i++)
	{
		if (inArray[i] > 0.0) 
			outArray[i] = (U)log10((double)inArray[i]);
		else
			outArray[i] = (U) MLIB_EPS;  // smallest value
	}
}
template <class T, class U>
void ArrayAntiLog10Template (int inPoints, T *inArray ,U *outArray)
{
// This function returns an array whose elements are the base 10 logarithm
// of the input element.
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)pow(10.0,(double)inArray[i]);
	}
}
template <class T, class U>
void ArrayPowerTemplate (int inPoints,  T exponent, U *inArray ,U *outArray)
{
// This function returns an array whose elements are the input element ^ exponent

	int		i;

	for (i=0; i<inPoints; i++)
	{
		if (inArray[i] >= 0.0) 
			outArray[i] = (U)pow((double)inArray[i],(double)exponent);
		else
			outArray[i] = (U) pow((double)inArray[i],(int)exponent);  // negative numbers can only have integer exponents for real answers
	}
}
template <class T, class U>
void ArrayLogTemplate (int inPoints, T *inArray ,U *outArray)
{
// This function returns an array whose elements are the natural logarithm
// of the input element.
	int		i;

	for (i=0; i<inPoints; i++)
	{
		if (inArray[i] > 0.0) 
			outArray[i] = (U)log((double)inArray[i]);
		else
			outArray[i] = (U) MLIB_EPS;  // smallest value
	}
}
template <class T, class U>
void ArrayAdditionTemplate (int inPoints, T *inArray1, T *inArray2 ,U *outArray)
{
// This function returns the  element by element sum of the two input arrays 
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(inArray1[i]+inArray2[i]);
	}
}
template <class T, class U>
void ArrayScalarAdditionTemplate (int inPoints, T *inArray, T inScalar ,U *outArray)
{
// This function returns the sum of the an input array with inScalar 
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(inArray[i]+inScalar);
	}
 }
template <class T, class U>
void ArraySubtractionTemplate (int inPoints, T *inArray1, T *inArray2 ,U *outArray)
{
// This function returns the  element by element difference of the two input arrays 
	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(inArray1[i]-inArray2[i]);
	}
}
template <class T, class U>
void ArrayNormalizeTemplate (int inPoints, T pkVal, T *inArray ,U *outArray)
{
// This function normalizes the input array so that its peak Value is + or - pkVal.
	
	T	maxmin[4],pk2pk;
	int		i;

	ArrayExtrema (inPoints, inArray,maxmin);
	
	pk2pk = (T)fabs((double)maxmin[0] - (double)maxmin[2]);

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U)(pkVal)*((U)2.0)*((U)(inArray[i])/(U)(pk2pk));
	}

}

template <class T, class U>
void ArrayRemoveDcTemplate (int inPoints, T *inArray ,U *outArray)
{
// This function removes the mean value of the input array.
	
	T   *tempArray1, *tempArray2;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT (inArray, tempArray1, inPoints);
	// set dc and nyquist bins to zero then go back to time
	tempArray1[0] = 0.0;
	tempArray1[1] = 0.0;
	RIFFT (tempArray1, tempArray2, inPoints);
	ArrayCopy(inPoints,tempArray2,outArray);
	delete [] tempArray1;
	delete [] tempArray2;
}

template <class T, class U>
void PhaseUnwrapTemplate (int inPoints, T *inArray ,U *outArray)
{
// This function performs phase unwrapMLIB_PIng by using the initial phase value as
// the starting point and calculating the phase slope from the current value to 
// the last value so that modulo 2MLIB_PI transitions don't occur. The input and output
	// phase arrays are in radians.

	int		i,k,phaseSign;
	T	phaseDelta;

	outArray[0] = (U)inArray[0]; // initial value
	k=0;
	for (i=1; i<inPoints; i++)
	{
		phaseDelta = inArray[i]-inArray[i-1]; // Incremental phase deltas
		phaseSign = int(phaseDelta/fabs(phaseDelta));
		if (fabs(phaseDelta)>MLIB_PI)
		{
			k = k-phaseSign;
			outArray[i] = (U)(inArray[i]+(T)(2.0*MLIB_PI*(double)k));
		}
		else
		{
			outArray[i] = (U)(inArray[i]+(T)(2.0*MLIB_PI*(double)k));
		}
	}
}
template <class T, class U>
void ArrayRadToDegTemplate (int inPoints, T *inArray ,U *outArray)
{
// This takes in a phase domain array in radians and returns the phase domain array
	// in degrees

	int		i;
	for (i=0; i<inPoints; i++)
	{
		outArray[i] = RadToDeg((U)inArray[i]);
	}	
}
template <class T, class U>
void ArrayDegToRadTemplate (int inPoints, T *inArray ,U *outArray)
{
// This takes in a phase domain array in degrees and returns the phase domain array
	// in radians

	int		i;
	for (i=0; i<inPoints; i++)
	{
		outArray[i] = DegToRad((U)inArray[i]);
	}
}
template <class T, class U>
void ArraySlopeTemplate (int inPoints, T *inArray ,U *outArray)
{
// This function returns the difference array of inArray and inArray
// delayed by one sample. This is a form of numerical differentiation.
	T   *tempArray1;

	tempArray1 = new T[inPoints];

	ArrayShift(inPoints,1,inArray,tempArray1);
	ArraySubtraction(inPoints,inArray,tempArray1,outArray);

	delete [] tempArray1;
}
template <class T, class U>
void ArrayHistogramTemplate (int inPoints, int numBins, T minVal, T maxVal, T *inArray ,U *outArray, bool Normalize)
{
	// This function takes the input array and counts the number of values that are in each bin.  The Normalize
	// parameter forces the sum of the occurrances array (outArray) to be equal to 1.
	T	BinRes;
	T   *tempArray1;
	U	*tempArray2;
	U	Normalization;
	int		i,bin;
	tempArray1 = new T[inPoints];
	tempArray2 = new U[numBins];
	ArrayCopy(inPoints,inArray,tempArray1);
	ArrayZero(numBins,tempArray2);
	BinRes = (maxVal-minVal)/((T)numBins);
	if (BinRes == ((T) 0.0))
		BinRes = ((T) 1.0);
	for (i=0; i<inPoints; i++)
	{
		bin = (int)Ceil((double)(tempArray1[i]-minVal)/(double)BinRes)-1;
		if (bin < 0)		
			tempArray2[0] = tempArray2[0] + ((U)1.0);
		else 
		{
			if (bin > (numBins-1))
				tempArray2[numBins-1] = tempArray2[numBins-1] + ((U)1.0);
			else
				tempArray2[bin] = tempArray2[bin] + ((U)1.0);
		}
		
	}
	ArrayCopy(numBins,tempArray2,outArray);
	if (Normalize)
	{
		Normalization = ((U)1.0) / (Sum (numBins, outArray));
		ArrayScalarMultiply (numBins, outArray, Normalization ,outArray);
	}
	delete [] tempArray1;
	delete [] tempArray2;
}

// Now define the header functions using templates

void ArraySet (int startDex, int stopDex, int stepDex,double *array, double value )
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,value);
}
void ArraySet (int startDex, int stopDex, double *array, double value )
{
	ArraySetTemplate(startDex,stopDex,1,array,value);
}
void ArraySet (int inPoints, double *array, double value )
{
	ArraySetTemplate(0,inPoints-1,1,array,value);
}
void ArraySet (int startDex, int stopDex, int stepDex,float *array, float value )
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,value);
}
void ArraySet (int startDex, int stopDex, float *array, float value )
{
	ArraySetTemplate(startDex,stopDex,1,array,value);
}
void ArraySet (int inPoints, float *array, float value )
{
	ArraySetTemplate(0,inPoints-1,1,array,value);
}
void ArraySet (int startDex, int stopDex, int stepDex, int *array, int value )
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,value);
}
void ArraySet (int startDex, int stopDex, int *array, int value )
{
	ArraySetTemplate(startDex,stopDex,1,array,value);
}
void ArraySet (int inPoints, int *array, int value )
{
	ArraySetTemplate(0,inPoints-1,1,array,value);
}

void ArrayOfIndices (int startDex, int stopDex, int stepDex, double *array, double scaleFactor )
{
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, int stepDex, float *array, float scaleFactor )
{
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, int stepDex, int *array, int scaleFactor )
{
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, double *array, double scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int startDex, int stopDex, float *array, float scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int startDex, int stopDex, int *array, int scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int numPoints, double *array, double scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int numPoints, float *array, float scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int numPoints, int *array, int scaleFactor )
{
	int stepDex = 1; 
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int startDex, int stopDex, int stepDex, double *array )
{
	double scaleFactor = 1.0;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, int stepDex, float *array )
{
	float scaleFactor = 1.0;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, int stepDex, int *array )
{
	int scaleFactor = 1;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}

void ArrayOfIndices (int startDex, int stopDex, double *array )
{
	int stepDex = 1; 
	double scaleFactor = 1.0;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, float *array )
{
	int stepDex = 1; 
	float scaleFactor = 1.0;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int startDex, int stopDex, int *array )
{
	int stepDex = 1; 
	int scaleFactor = 1;
	ArrayOfIndicesTemplate (startDex, stopDex, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int numPoints, double *array )
{
	int stepDex = 1; 
	double scaleFactor = 1.0;
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int numPoints, float *array )
{
	int stepDex = 1; 
	float scaleFactor = 1.0;
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}
void ArrayOfIndices (int numPoints, int *array )
{
	int stepDex = 1; 
	int scaleFactor = 1;
	ArrayOfIndicesTemplate (0, numPoints-1, stepDex, array, scaleFactor );
}

void ArrayZero (int startDex, int stopDex, int stepDex,double *array)
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,(double)0);
}
void ArrayZero (int startDex, int stopDex, double *array)
{
	ArraySetTemplate(startDex,stopDex,1,array,(double)0);
}
void ArrayZero (int inPoints, double *array)
{
	ArraySetTemplate(0,inPoints-1,1,array,(double)0);
}
void ArrayZero (int startDex, int stopDex, int stepDex,float *array)
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,(float)0);
}
void ArrayZero (int startDex, int stopDex, float *array)
{
	ArraySetTemplate(startDex,stopDex,1,array,(float)0);
}
void ArrayZero (int inPoints, float *array)
{
	ArraySetTemplate(0,inPoints-1,1,array,(float)0);
}
void ArrayZero (int startDex, int stopDex, int *array)
{
	ArraySetTemplate(startDex,stopDex,1,array,(int)0);
}
void ArrayZero (int startDex, int stopDex, int stepDex, int *array)
{
	ArraySetTemplate(startDex,stopDex,stepDex,array,(int)0);
}
void ArrayZero (int inPoints, int *array)
{
	ArraySetTemplate(0,inPoints-1,1,array,(int)0);
}

void ArrayShift (int inPoints, int offset, double *inArray ,double *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}
void ArrayShift (int inPoints, int offset, float *inArray ,float *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}
void ArrayShift (int inPoints, int offset, float *inArray ,double *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}
void ArrayShift (int inPoints, int offset, int *inArray ,int *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}
void ArrayShift (int inPoints, int offset, int *inArray ,float *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}
void ArrayShift (int inPoints, int offset, int *inArray ,double *outArray)
{
	ArrayShiftTemplate(inPoints,offset,inArray,outArray);
}

void ArrayReverse (int inPoints, double *inArray ,double *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}
void ArrayReverse (int inPoints, float *inArray ,float *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}
void ArrayReverse (int inPoints, float *inArray ,double *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}
void ArrayReverse (int inPoints, int *inArray ,int *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}
void ArrayReverse (int inPoints, int *inArray ,float *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}
void ArrayReverse (int inPoints, int *inArray ,double *outArray)
{
	ArrayReverseTemplate(inPoints,inArray,outArray);
}

void ArrayCopy (int inPoints, double *inArray ,double *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, double *inArray ,float *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, float *inArray ,float *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, float *inArray ,double *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, int *inArray ,int *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, int *inArray ,float *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}
void ArrayCopy (int inPoints, int *inArray ,double *outArray)
{
	ArrayCopyTemplate(inPoints,inArray,outArray);
}



void ArrayClip (int inPoints, double clip_val, bool bipolar , double *inArray ,double *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}
void ArrayClip (int inPoints, float clip_val, bool bipolar , float *inArray ,float *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}
void ArrayClip (int inPoints, float clip_val, bool bipolar , float *inArray ,double *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,int *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,float *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}
void ArrayClip (int inPoints, int clip_val, bool bipolar , int *inArray ,double *outArray)
{
	ArrayClipTemplate (inPoints,clip_val, bipolar , inArray ,outArray);
}

void ArrayExtrema (int startDex, int stopDex, int stepDex, double *inArray ,double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, double *inArray ,double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,1, inArray,outArray);
}
void ArrayExtrema (int inPoints, double *inArray ,double *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int stepDex, float *inArray ,float *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, float *inArray ,float *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex, 1, inArray,outArray);
}
void ArrayExtrema (int inPoints, float *inArray ,float *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int stepDex, float *inArray ,double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, float *inArray , double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex, 1, inArray, outArray);
}
void ArrayExtrema (int inPoints, float *inArray ,double *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray ,int *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int *inArray ,int *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex, 1, inArray,outArray);
}
void ArrayExtrema (int inPoints, int *inArray ,int *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray ,float *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int *inArray ,float *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex, 1, inArray,outArray);
}
void ArrayExtrema (int inPoints, int *inArray ,float *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int stepDex, int *inArray ,double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex,stepDex, inArray,outArray);
}
void ArrayExtrema (int startDex, int stopDex, int *inArray ,double *outArray)
{
	ArrayExtremaTemplate(startDex,stopDex, 1, inArray,outArray);
}
void ArrayExtrema (int inPoints, int *inArray ,double *outArray)
{
	ArrayExtremaTemplate(0,inPoints-1, 1, inArray,outArray);
}

void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, double *inArray ,double *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, float *inArray ,float *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, float *inArray , double *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,int *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,float *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}
void ArrayGetVals (int inPoints, int startDex, int stopDex, int stepDex, int *inArray ,double *outArray)
{
	ArrayGetValsTemplate(inPoints,startDex,stopDex,stepDex,inArray,outArray);
}

void ArrayMultiply (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ArrayMultiply (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ArrayMultiply (int inPoints, float *inArray1, float *inArray2 ,double *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,int *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,double *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}
void ArrayMultiply (int inPoints, int *inArray1, int *inArray2 ,float *outArray)
{
	ArrayMultiplyTemplate (inPoints, inArray1, inArray2 ,outArray);
}

void ArrayScalarMultiply (int inPoints, double *inArray1, double scalarVal ,double *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}
void ArrayScalarMultiply (int inPoints, float *inArray1, float scalarVal ,float *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}
void ArrayScalarMultiply (int inPoints, float *inArray1, float scalarVal ,double *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,int *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,float *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}
void ArrayScalarMultiply (int inPoints, int *inArray1, int scalarVal ,double *outArray)
{
	ArrayScalarMultiplyTemplate (inPoints, inArray1, scalarVal ,outArray);
}

void ArrayCumSum (int inPoints, double *inArray ,double *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}
void ArrayCumSum (int inPoints, float *inArray ,float *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}
void ArrayCumSum (int inPoints, float *inArray ,double *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}
void ArrayCumSum (int inPoints, int *inArray ,int *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}
void ArrayCumSum (int inPoints, int *inArray ,float *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}
void ArrayCumSum (int inPoints, int *inArray ,double *outArray)
{
	ArrayCumSumTemplate (inPoints, inArray , outArray);
}


void ArrayLog10 (int inPoints, double *inArray ,double *outArray)
{
	ArrayLog10Template (inPoints, inArray ,outArray);
}
void ArrayLog10 (int inPoints, float *inArray ,float *outArray)
{
	ArrayLog10Template (inPoints, inArray ,outArray);
}
void ArrayLog10 (int inPoints, float *inArray ,double *outArray)
{
	ArrayLog10Template (inPoints, inArray ,outArray);
}

void ArrayAntiLog10 (int inPoints, double *inArray ,double *outArray)
{
	ArrayAntiLog10Template (inPoints, inArray ,outArray);
}
void ArrayAntiLog10 (int inPoints, float *inArray ,float *outArray)
{
	ArrayAntiLog10Template (inPoints, inArray ,outArray);
}
void ArrayAntiLog10 (int inPoints, float *inArray ,double *outArray)
{
	ArrayAntiLog10Template (inPoints, inArray ,outArray);
}

void ArrayPower (int inPoints,  int exponent, int *inArray ,int *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayPower (int inPoints,  int exponent, float *inArray ,float *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayPower (int inPoints,  int exponent, double *inArray ,double *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayPower (int inPoints,  float exponent, float *inArray ,float *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayPower (int inPoints,  float exponent, double *inArray ,double *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayPower (int inPoints,  double exponent, double *inArray ,double *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}
void ArrayPower (int inPoints,  double exponent, float *inArray ,float *outArray)
{
	ArrayPowerTemplate (inPoints,  exponent,  inArray , outArray);
}

void ArrayLog (int inPoints, double *inArray ,double *outArray)
{
	ArrayLogTemplate (inPoints, inArray ,outArray);
}
void ArrayLog (int inPoints, float *inArray ,float *outArray)
{
	ArrayLogTemplate (inPoints, inArray ,outArray);
}
void ArrayLog (int inPoints, float *inArray ,double *outArray)
{
	ArrayLogTemplate (inPoints, inArray ,outArray);
}

void ArrayAddition (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}
void ArrayAddition (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}
void ArrayAddition (int inPoints, float *inArray1, float *inArray2 ,double *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,int *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,float *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}
void ArrayAddition (int inPoints, int *inArray1, int *inArray2 ,double *outArray)
{
	ArrayAdditionTemplate (inPoints, inArray1, inArray2 , outArray);
}

void ArrayScalarAddition (int inPoints, double *inArray, double inScalar ,double *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}
void ArrayScalarAddition (int inPoints, float *inArray, float inScalar ,float *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}
void ArrayScalarAddition (int inPoints, float *inArray, float inScalar ,double *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}
void ArrayScalarAddition (int inPoints, int *inArray, int inScalar ,int *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}
void ArrayScalarAddition (int inPoints, int *inArray, int inScalar ,float *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}
void ArrayScalarAddition (int inPoints, int *inArray, int inScalar ,double *outArray)
{
	ArrayScalarAdditionTemplate (inPoints, inArray, inScalar , outArray);
}


void ArraySubtraction (int inPoints, double *inArray1, double *inArray2 ,double *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}
void ArraySubtraction (int inPoints, float *inArray1, float *inArray2 ,float *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}
void ArraySubtraction (int inPoints, float *inArray1, float *inArray2 ,double *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,int *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,float *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}
void ArraySubtraction (int inPoints, int *inArray1, int *inArray2 ,double *outArray)
{
	ArraySubtractionTemplate(inPoints,inArray1,inArray2,outArray);
}

void ArrayNormalize (int inPoints, double pkVal, double *inArray ,double *outArray)
{
	ArrayNormalizeTemplate (inPoints, pkVal, inArray ,outArray);
}
void ArrayNormalize (int inPoints, float pkVal, float *inArray ,float *outArray)
{
	ArrayNormalizeTemplate (inPoints, pkVal, inArray ,outArray);
}
void ArrayNormalize (int inPoints, float pkVal, float *inArray ,double *outArray)
{
	ArrayNormalizeTemplate (inPoints, pkVal, inArray ,outArray);
}

void ArrayRemoveDc (int inPoints, double *inArray ,double *outArray)
{
	ArrayRemoveDcTemplate (inPoints, inArray , outArray);
}
void ArrayRemoveDc (int inPoints, float *inArray ,float *outArray)
{
	ArrayRemoveDcTemplate (inPoints, inArray , outArray);
}
void ArrayRemoveDc (int inPoints, float *inArray ,double *outArray)
{
	ArrayRemoveDcTemplate (inPoints, inArray , outArray);
}

void PhaseUnwrap (int inPoints, double *inArray ,double *outArray)
{
	PhaseUnwrapTemplate (inPoints, inArray ,outArray);
}
void PhaseUnwrap (int inPoints, float *inArray ,float *outArray)
{
	PhaseUnwrapTemplate (inPoints, inArray ,outArray);
}
void PhaseUnwrap (int inPoints, float *inArray ,double *outArray)
{
	PhaseUnwrapTemplate (inPoints, inArray ,outArray);
}

void ArrayRadToDeg (int inPoints, double *inArray ,double *outArray)
{
	ArrayRadToDegTemplate (inPoints, inArray , outArray);
}
void ArrayRadToDeg (int inPoints, float *inArray ,float *outArray)
{
	ArrayRadToDegTemplate (inPoints, inArray , outArray);
}
void ArrayRadToDeg (int inPoints, float *inArray ,double *outArray)
{
	ArrayRadToDegTemplate (inPoints, inArray , outArray);
}

void ArrayDegToRad (int inPoints, double *inArray ,double *outArray)
{
	ArrayDegToRadTemplate (inPoints, inArray ,outArray);
}
void ArrayDegToRad (int inPoints, float *inArray ,float *outArray)
{
	ArrayDegToRadTemplate (inPoints, inArray ,outArray);
}
void ArrayDegToRad (int inPoints, float *inArray ,double *outArray)
{
	ArrayDegToRadTemplate (inPoints, inArray ,outArray);
}

void ArraySlope (int inPoints, double *inArray ,double *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArraySlope (int inPoints, float *inArray ,float *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArraySlope (int inPoints, float *inArray ,double *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArraySlope (int inPoints, int *inArray ,int *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArraySlope (int inPoints, int *inArray ,float *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArraySlope (int inPoints, int *inArray ,double *outArray)
{
	ArraySlopeTemplate (inPoints, inArray ,outArray);
}
void ArrayHistogram (int inPoints, int numBins, int startVal, int stopVal, int *inArray ,float *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, int startVal, int stopVal, int *inArray ,double *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, float startVal, float stopVal, float *inArray ,float *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, float startVal, float stopVal, float *inArray ,double *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, double startVal, double stopVal, double *inArray ,float *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, double startVal, double stopVal, double *inArray ,double *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}

void ArrayHistogram (int inPoints, int numBins, int *inArray ,float *outArray, bool Normalize)
{
	int extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, int *inArray ,double *outArray, bool Normalize)
{
	int extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, float *inArray ,float *outArray, bool Normalize)
{
	float extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, float *inArray ,double *outArray, bool Normalize)
{
	float extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, double *inArray ,float *outArray, bool Normalize)
{
	double extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, double *inArray ,double *outArray, bool Normalize)
{
	double extrema[4];
	ArrayExtrema (inPoints, inArray ,extrema);
	ArrayHistogramTemplate (inPoints, numBins, extrema[0], extrema[2], inArray ,outArray, Normalize);
}
/*
void ArrayHistogram (int inPoints, int numBins, unsigned short startVal, unsigned short stopVal, unsigned short *inArray ,unsigned short *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
void ArrayHistogram (int inPoints, int numBins, unsigned int startVal, unsigned int stopVal, unsigned int *inArray ,unsigned int *outArray, bool Normalize)
{
	ArrayHistogramTemplate (inPoints, numBins, startVal, stopVal, inArray ,outArray, Normalize);
}
*/
