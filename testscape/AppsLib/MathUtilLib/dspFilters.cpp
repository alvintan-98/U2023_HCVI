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
void GaussianLPFTemplate (int inPoints, int numSymbols, int osf, T btProduct, T *outArray)
{
//This function generates a gausian low pass filter of length inPoints.
// numSymbols defines the number of symbols the impulse response will have memory.
// osf defines the over sampling factor of the data to be applied to the filter.
// bt product is a parameter which defines the 3dB point of the filter given the symbol rate

	int i,bin3dB;
	T   *tempArray1;
	T	*tempArray2;

	bin3dB = int(btProduct*(double)(inPoints/osf)+0.5);
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	ArrayZero(inPoints,tempArray1);
	ArrayZero(inPoints,tempArray2);
	tempArray1[0] = 1.0;
	for (i=1; i<inPoints/2; i++)
	{
//		tempArray1[2*i] = exp((-1.0*log(2.0)*(double)(i*i))/((double)(2*bin3dB*bin3dB)));
		tempArray1[2*i] = (T) exp((-1.0*log(2.0)/2.0)*((double)i/(double)bin3dB)*((double)i/(double)bin3dB));
	}
	// Take frequency data and create impulse response
	RIFFT (tempArray1, tempArray2, inPoints);
	// shift data to make causal

	if (numSymbols > 0)
	{
		ArrayShift (inPoints, inPoints/2, tempArray2 ,tempArray1);
	// A rectangular window of width +/- numSymbols limits the filters
	// memory.  The first argument to Window selects the window type.
		Window(1, inPoints, numSymbols*osf, false, tempArray2);
	// Apply the window function to create the output data
		ArrayMultiply (inPoints, tempArray1, tempArray2 ,outArray);
	}
	else
		ArrayShift (inPoints, inPoints/2, tempArray2 ,outArray);

	delete [] tempArray1;
	delete [] tempArray2;

}

template <class T>
void RaisedCosineLPFTemplate (int inPoints, int numSymbols, int osf, T alpha, T *outArray)
{
// This function implements a raised cosine filter of length array_sz and excess
// bandwidth parameter alpha.  The parameter osf is the over sampling
// factor of the nrz data to be applied to the filter.  The parameter symbols determines
// the memory of the response

	T   *tempArray1;
	T	*tempArray2;
	T   x,sinx;
	int		i,fn,fx;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	fn = int((double)(inPoints)/(double)(2*osf) + 0.5);   // minimum bandwidth of nrz data
	fx = int(alpha*(double)(fn)+0.5);					// excess bandwidth 	 

	ArrayZero(inPoints,tempArray1);
	ArrayZero(inPoints,tempArray2);

	tempArray1[0] = 1.0;
	for (i=1; i<inPoints/2; i++)
	{
		x = (T)MLIB_PI*(((double)(i))/((double)(inPoints)));
		sinx = (T)sin(x);

		if (i < (fn-fx))
			tempArray1[2*i] = 1.0*x/sinx;
		else
		{
			if (i < (fn+fx))
				tempArray1[2*i] = (x/sinx)*(T)(1.0-sin((MLIB_PI/(2.0*(double)alpha))*((double)(i)/(double)(fn) - 1.0)))/2.0;
		}
	}
	// Take frequency data and create impulse response
	RIFFT (tempArray1, tempArray2, inPoints);
	// shift data to make causal

	if (numSymbols > 0)
	{
		ArrayShift (inPoints, inPoints/2, tempArray2 ,tempArray1);
	// A rectangular window of width +/- numSymbols limits the filters
	// memory.  The first argument to Window selects the window type.
		Window(1, inPoints, numSymbols*osf,false, tempArray2);
	// Apply the window function to create the output data
		ArrayMultiply (inPoints, tempArray1, tempArray2 ,outArray);
	}
	else
		ArrayShift (inPoints, inPoints/2, tempArray2 ,outArray);

	delete [] tempArray1;
	delete [] tempArray2;
}

template <class T>
void RootRaisedCosineLPFTemplate (int inPoints, int numSymbols, int osf, T alpha, T *outArray)
{
// This function implements a raised cosine filter of length array_sz and excess
// bandwidth parameter alpha.  The parameter osf is the over sampling
// factor of the nrz data to be applied to the filter.  The parameter symbols determines
// the memory of the response

	T   *tempArray1;
	T	*tempArray2;
	int		i,fn,fx;
	T   x,sinx;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	fn = int((double)(inPoints)/(double)(2*osf) + 0.5);   // minimum bandwidth of nrz data
	fx = int(alpha*(double)(fn)+0.5);					// excess bandwidth 	 

	ArrayZero(inPoints,tempArray1);
	ArrayZero(inPoints,tempArray2);

	tempArray1[0] = 1.0;
	for (i=1; i<inPoints/2; i++)
	{
		x = (T)MLIB_PI*(((double)(i))/((double)(inPoints)));
		sinx = (T)sin(x);
		if (i < (fn-fx))
			tempArray1[2*i] = (T)1.0*x/sinx;
		else
		{
			if (i < (fn+fx))
				tempArray1[2*i] = (T)(x/sinx)*(T)sqrt((1.0-sin((MLIB_PI/(2.0*(double)alpha))*((double)(i)/(double)(fn) - 1.0)))/2.0);
		}
	}
	// Take frequency data and create impulse response
	RIFFT (tempArray1, tempArray2, inPoints);
	// shift data to make causal

	if (numSymbols > 0)
	{
		ArrayShift (inPoints, inPoints/2, tempArray2 ,tempArray1);
	// A rectangular window of width +/- numSymbols limits the filters
	// memory.  The first argument to Window selects the window type.
		Window(1, inPoints, numSymbols*osf,false, tempArray2);
	// Apply the window function to create the output data
		ArrayMultiply (inPoints, tempArray1, tempArray2 ,outArray);
	}
	else
		ArrayShift (inPoints, inPoints/2, tempArray2 ,outArray);

	delete [] tempArray1;
	delete [] tempArray2;
}

template <class T>
void LowPassFilterTemplate (int inPoints, int passbandBin, int stopbandBin, T minAtten, T *outArray)
{
//  This function creates a lpf by defining the frequency domain response in an fft array and using the IFFT to obtain its
// impulse response.  The fft based filter will be linear phase by definition and its delay will be array_size/2
// the impulse response will also have memory over the whole input data array.

	T   *tempArray1;
	T	*tempArray2;
	int		i;
	T   fsbin_level,slope;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

// tempArray1 and tempArray2 will be quadrature data arrays
	ArrayZero(inPoints,tempArray1);
	ArrayZero(inPoints,tempArray2);

	fsbin_level = 1.0/(T)pow(10.0,((double)minAtten/20.0));
	slope = (1.0-fsbin_level)/(T)(passbandBin - stopbandBin);

	for (i=0; i<inPoints/2; i++)
	{
		if (i <= (passbandBin))
			tempArray1[2*i] = (T)1.0;
		else
		{
			if (i <= (stopbandBin))
				tempArray1[2*i] = (1.0-(T)(passbandBin - i)*slope);
		}
	}
	// Take frequency data and create impulse response
	RIFFT (tempArray1, tempArray2, inPoints);
	// shift data to make causal
	ArrayShift (inPoints, inPoints/2, tempArray2 ,tempArray1);

	// A raised cosine window of width limits the filters ripple in its
	// impulse response.  The first argument to Window selects the window type.
	Window(4, inPoints, 0, false, tempArray2);
	// Apply the window function to create the output data
	ArrayMultiply (inPoints, tempArray1, tempArray2 ,outArray);

	delete [] tempArray2;
	delete [] tempArray1;
}

// define header file function list using templates here

void GaussianLPF (int inPoints, int numSymbols, int osf, double btProduct, double *outArray)
{
	GaussianLPFTemplate(inPoints,numSymbols,osf,btProduct,outArray);
}
void GaussianLPF (int inPoints, int numSymbols, int osf, float btProduct, float *outArray)
{
	GaussianLPFTemplate(inPoints,numSymbols,osf,btProduct,outArray);
}
void RaisedCosineLPF (int inPoints, int numSymbols, int osf, double alpha, double *outArray)
{
	RaisedCosineLPFTemplate(inPoints,numSymbols,osf,alpha,outArray);
}
void RaisedCosineLPF (int inPoints, int numSymbols, int osf, float alpha, float *outArray)
{
	RaisedCosineLPFTemplate(inPoints,numSymbols,osf,alpha,outArray);
}
void RootRaisedCosineLPF (int inPoints, int numSymbols, int osf, double alpha, double *outArray)
{
	RootRaisedCosineLPFTemplate(inPoints,numSymbols,osf,alpha,outArray);
}
void RootRaisedCosineLPF (int inPoints, int numSymbols, int osf, float alpha, float *outArray)
{
	RootRaisedCosineLPFTemplate(inPoints,numSymbols,osf,alpha,outArray);
}
void LowPassFilter (int inPoints, int passbandBin, int stopbandBin, double minAtten, double *outArray)
{
	LowPassFilterTemplate (inPoints, passbandBin, stopbandBin, minAtten, outArray);
}
void LowPassFilter (int inPoints, int passbandBin, int stopbandBin, float minAtten, float *outArray)
{
	LowPassFilterTemplate (inPoints, passbandBin, stopbandBin, minAtten, outArray);
}
