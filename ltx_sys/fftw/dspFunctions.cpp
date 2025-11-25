/*
 * Copyright (c) 2000 StepTech Inc.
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

using namespace FFTW_NS;


template <class T>


void cMagfftTemplate(int inPoints, bool vrms, T *inArray, T *outArray)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints/2];
	tempArray5 = new fftw_complex[inPoints/2];
	
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)inArray[2*i];
		tempArray3[i].im = (T)inArray[2*i+1];
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints/2, FFTW_FORWARD, FFTW_ESTIMATE);
    	fftw_one(p, tempArray3, tempArray5);
    	fftw_destroy_plan(p);

	for (i=0;i<inPoints/2;i++)
	{
		outArray[i] = (T)sqrt(tempArray5[i].re*tempArray5[i].re+tempArray5[i].im*tempArray5[i].im)/((T)(inPoints/2.0));
		if (vrms)
			outArray[i] = outArray[i]/(T)MLIB_SQRT2;		
	}


	delete [] tempArray3;
	delete [] tempArray5;

}
template <class T>
void cPwrfftTemplate(int inPoints, bool avgPwr, T *inArray, T *outArray)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.

	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints/2];
	tempArray5 = new fftw_complex[inPoints/2];
	
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)inArray[2*i];
		tempArray3[i].im = (T)inArray[2*i+1];
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints/2, FFTW_FORWARD, FFTW_ESTIMATE);
    	fftw_one(p, tempArray3, tempArray5);
    	fftw_destroy_plan(p);

	for (i=0;i<inPoints/2;i++)
	{
		outArray[i] = (T)(tempArray5[i].re*tempArray5[i].re+tempArray5[i].im*tempArray5[i].im)/((T)(inPoints/2.0));
		outArray[i] = outArray[i]/((T)(inPoints/2.0)); // avoid underflow
		if (avgPwr)
			outArray[i] = outArray[i]/2.0;		
	}

	delete [] tempArray3;
	delete [] tempArray5;

}

template <class T>
void cLogdBmTemplate (int inPoints,T impedance, T *timeArray ,T *dBmArray)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;
	T   wattsPerMilliwattScale = 1000.0/(impedance*2.0);  // (Vrms^2/impedance)/1mW
	T   powerVal;
	fftw_complex   *tempArray3,*tempArray5;


	tempArray3 = new fftw_complex[inPoints/2];
	tempArray5 = new fftw_complex[inPoints/2];
	
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)timeArray[2*i];
		tempArray3[i].im = (T)timeArray[2*i+1];
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints/2, FFTW_FORWARD, FFTW_ESTIMATE);
    	fftw_one(p, tempArray3, tempArray5);
    	fftw_destroy_plan(p);

	for (i=0;i<inPoints/2;i++)
	{
		powerVal = (T)(tempArray5[i].re*tempArray5[i].re+tempArray5[i].im*tempArray5[i].im)*wattsPerMilliwattScale+(T) MLIB_EPS;
		dBmArray[i] = (T)(log10((double)powerVal) - log10((double)inPoints/2)- log10((double)inPoints/2));
		dBmArray[i] = dBmArray[i]*10.0;
	}

	delete [] tempArray3;
	delete [] tempArray5;

}

template <class T>
void MagfftTemplate (int inPoints, bool vrms, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the magnitude frequency domain 
// array in volts peak. The flag vrms allows the user to return the mag in Vrms instead 
// volts peak.

	T   *tempArray1;
	int		i;
	tempArray1 = new T[inPoints];
	// perform real fft here
	RFFT(timeArray, tempArray1, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (T)sqrt(tempArray1[2*i]*tempArray1[2*i]+tempArray1[2*i+1]*tempArray1[2*i+1])/((T)(inPoints)/(T)(2));
		if (vrms)
			outArray[i] = outArray[i]/(T)MLIB_SQRT2;
	}
	delete [] tempArray1;
}

template <class T>
void LogdBcTemplate (int inPoints, int refBin, T *timeArray ,T *dBcArray)
{
// This function takes in a time domain array and returns the magnitude frequency            
// domain array in log dBc scale relative to the magnitude of the reference tone in bin 
// refBin.

	T   *tempArray1;
	T	refMag;
	int		i;
	tempArray1 = new T[inPoints];
	// perform real fft here
	RFFT (timeArray, tempArray1, inPoints);
	refMag = (tempArray1[2*refBin]*tempArray1[2*refBin]+tempArray1[2*refBin+1]*tempArray1[2*refBin+1]+(T) MLIB_EPS);
	for (i=0; i<inPoints/2; i++)
	{
		dBcArray[i] = (T)log10((double)((tempArray1[2*i]*tempArray1[2*i]+tempArray1[2*i+1]*tempArray1[2*i+1])/((double)refMag))+(T)MLIB_EPS)*10.0;
	}
	delete [] tempArray1;
}

template <class T>
void LogdBmTemplate (int inPoints,T impedance, T *timeArray ,T *dBmArray)
{
// This function takes in a time domain array and returns the magnitude frequency 
// domain array in log dBm scale relative to the reference impedance.  The impedance 
//scaling is done with the variable wattsPerMilliwattScale and takes into account the need 
//to take the real fft results and scale them for volts rms so that 1Vp = +10dBm in a 50 
//ohm system.

	T	*tempArray2;
	T	wattsPerMilliwattScale;
	T   powerVal;
	int		i;
	tempArray2 = new T[inPoints];
	
	wattsPerMilliwattScale = 1000.0/(impedance*2.0);  // (Vrms^2/impedance)/1mW
	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		powerVal = (tempArray2[2*i]*tempArray2[2*i]+tempArray2[2*i+1]*tempArray2[2*i+1])*wattsPerMilliwattScale+(T) MLIB_EPS;
		dBmArray[i] = (T)(log10((double)powerVal) - log10((double)inPoints) - log10(((double)(inPoints))/4.0));
		dBmArray[i] = dBmArray[i]*10.0;
	}
	delete [] tempArray2;
}
template <class T>
void LogdBVTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the magnitude frequency domain 
// array on a log scale relative to 1Vrms (the definition of dBV).

	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT(timeArray, tempArray2, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (T)sqrt(tempArray2[2*i]*tempArray2[2*i]+tempArray2[2*i+1]*tempArray2[2*i+1])/((T)(inPoints)/(T)(2));
		outArray[i] = outArray[i]/(T)MLIB_SQRT2;
		outArray[i] = log10(outArray[i]+(T) MLIB_EPS)*20.0;  // no need to subtract 20.0*log10(1.0) 
	}
	delete [] tempArray2;
}

template <class T>
void LogdBmVTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the magnitude frequency domain 
// array on a log scale relative to 1mVrms (the definition of dBmV).

	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT(timeArray, tempArray2, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (T)sqrt(tempArray2[2*i]*tempArray2[2*i]+tempArray2[2*i+1]*tempArray2[2*i+1])/((T)(inPoints)/(T)(2));
		outArray[i] = outArray[i]/(T)MLIB_SQRT2;
		outArray[i] = 20.0*log10(outArray[i]+(T) MLIB_EPS) - 20.0*log10(1.0e-3);  // reference is 1mV rms 
	}
	delete [] tempArray2;
}

template <class T>
void LogdBuTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the magnitude frequency domain 
// array on a log scale relative to the rms voltage that delivers 1mW into 600ohms (the definition of dBu).

	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT(timeArray, tempArray2, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (T)sqrt(tempArray2[2*i]*tempArray2[2*i]+tempArray2[2*i+1]*tempArray2[2*i+1])/((T)(inPoints)/(T)(2));
		outArray[i] = outArray[i]/(T)MLIB_SQRT2;
		outArray[i] = log10(outArray[i]+(T) MLIB_EPS) - 20.0*log10(sqrt(0.6))*20.0;  // reference is 1mV rms 
	}
	delete [] tempArray2;
}
template <class T>
void PwrfftTemplate (int inPoints, bool avgPwr, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the magnitude frequency  
// domain array in watts. The flag avgPwr allows the user to specify watts peak, or
	// average power (vrms^2).

	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];
	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (tempArray2[2*i]*tempArray2[2*i]+tempArray2[2*i+1]*tempArray2[2*i+1])/((T)(inPoints)/(T)(2));
		outArray[i] = outArray[i]/((T)(inPoints)/(T)(2)); // avoid underflow
		if (avgPwr)
			outArray[i] = outArray[i]/2.0;
	}
	delete [] tempArray2;
}

template <class T>
void HilbertXfrmTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and returns the hilbert transform
// of the data 
	T	*tempArray1, *tempArray2;
	int		i;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	// DC and Nyquist components are the same
	tempArray1[0] = tempArray2[0];
	tempArray1[1] = tempArray2[1];
	for (i=2; i<inPoints; i=i+2)
	{
		// Since each fourier component is cos(x) sin(x)
		// 90 degree phase shift gives cos(x+90) sin(x+90)
		// trig identity says cos(x+90) = sin(x) 
		// and sin(x+90) = -1.0*cos(x)
		// which means we can rearrange the original fft data
		// to achieve the hilbert transform
		tempArray1[i] = (tempArray2[i+1]); 
		tempArray1[i+1] = -1.0*(tempArray2[i]);
	}
	RIFFT(tempArray1,outArray,inPoints);
	delete [] tempArray1;
	delete [] tempArray2;
}
template <class T>
void CrossSpectrumTemplate (int inPoints, T *refArray ,T *dataArray ,T *outArray)
{
// This function takes in a data array and returns the cross spectrum of that array
// with the reference data array 

	T   *tempArray1;
	T	*tempArray2;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	// perform real fft here on ref data
	RFFT (refArray, tempArray2, inPoints);

	// perform real fft here on data
	RFFT (dataArray, tempArray1, inPoints);
	// conjugate the frequency domain data array
	ComplexConjugate(inPoints,tempArray1,tempArray1);
	// The cross spectrum is the complex product of the two arrays
	ComplexMultiply (inPoints, tempArray1, tempArray2 ,outArray);

	delete [] tempArray1;
	delete [] tempArray2;
}


template <class T>
void CrossCorrelationTemplate (int inPoints, T *refArray ,T *dataArray ,T *outArray)
{
// This function takes in a data array and returns the cross correlation of that array
// with the reference data array 

	T   *tempArray1;
	tempArray1 = new T[inPoints];
	CrossSpectrum (inPoints, refArray ,dataArray ,tempArray1);

	RIFFT (tempArray1, outArray, inPoints);
	delete [] tempArray1;
}

template <class T>
void ZeroPadTemplate (int inPoints, int numZeros, T *inArray ,T *outArray)
{
// This function appends zeros to the input array inArray and sends the result
// to out array.  The length of outArray is inPoints + numZeros.

// This function can be used to perform circular convolution of two unequal arrays
// by first zero padding each array to the least even common mutiple of the array lengths.

	ArrayZero(inPoints+numZeros,outArray);
	ArrayCopy(inPoints,inArray,outArray);
}
template <class T>
void ZeroRemoveTemplate (int inPoints, int numZeros, T *inArray ,T *outArray)
{
/*
	This function performs the inverse operation of ZeroPad.  
*/
	ArrayCopy(inPoints-numZeros,inArray,outArray);

}
template <class T>
void XsinxTemplate (int inPoints, T *inArray ,T *outArray)
{
/*
	This function performs x/sinx correction for time domain data to be loaded
	into a zero-order hold DAC.
*/
	T   *tempArray1;
	T	*tempArray2;
	int		i;
	T x,sinx,xsinx;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT (inArray, tempArray2, inPoints);
	// reuse tempArray1 for frequency domain corrected data
	tempArray1[0] = tempArray2[0];
	tempArray1[1] = tempArray2[1];
	for (i=2; i<inPoints; i=i+2)
	{
		x = MLIB_PI*(((T)(i)/(T)(2))/((T)(inPoints)));
		sinx = sin(x);
		xsinx = x/sinx;
		tempArray1[i] = xsinx*tempArray2[i]; 
		tempArray1[i+1] = xsinx*tempArray2[i+1]; 
	}
// go back to time	
	RIFFT (tempArray1, outArray, inPoints);
	delete [] tempArray1;
	delete [] tempArray2;
}
template <class T>
void TimeDelayTemplate (int inPoints, T percentDelay, T *inArray ,T *outArray)
{
/*
	This function performs a time delay operation as a percentage of the input array
	period.  If percent delay is > 1.0, the fractional part of percent delay is used
	since the input array is assumed to be periodic.

*/
	T *tempArray1;
	T	*tempArray2;
	int		i;
	double delay,phase;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	if (((double)(percentDelay)) > 1.0)
		delay = (((double)(percentDelay))-(double)((int)percentDelay))*(double)(inPoints);
	else
		delay = ((double)(percentDelay))*(double)(inPoints);

	// perform real fft here
	RFFT (inArray, tempArray2, inPoints);
	// reuse tempArray1 for frequency domain corrected data
	tempArray1[0] = tempArray2[0];
	tempArray1[1] = tempArray2[1]*((T)cos(MLIB_PI*delay));
	for (i=1; i<inPoints/2; i++)
	{
		phase = 2.0*MLIB_PI*((double)(i)*delay/((double)(inPoints)));
		tempArray1[2*i] = ((T)cos(phase))*tempArray2[2*i]-((T)sin(phase))*tempArray2[2*i+1]; 
		tempArray1[2*i+1] = ((T)cos(phase))*tempArray2[2*i+1]+((T)sin(phase))*tempArray2[2*i]; 
	}
// go back to time	
	RIFFT (tempArray1, outArray, inPoints);
	delete [] tempArray1;
	delete [] tempArray2;
}
template <class T>
void DerivativeTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and performs differentiation
	// in the frequency domain

	T   *tempArray1;
	T	*tempArray2;
	int		i;
	T	mag;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	// DC and Nyquist components are the same
	tempArray1[0] = tempArray2[0];
	tempArray1[1] = tempArray2[1];
	for (i=2; i<inPoints; i=i+2)
	{	
		mag = ((2.0*MLIB_PI)*(T)(i/2))/(T)(inPoints);
		tempArray1[i] = -1.0*mag*(tempArray2[i+1]); 
		tempArray1[i+1] = mag*(tempArray2[i]);
	}
	// back to time domain
	RIFFT(tempArray1,outArray,inPoints);
	delete [] tempArray1;
	delete [] tempArray2;
}
template <class T>
void upSampleDataTemplate (int inPoints, int outPoints ,T *inArray ,T *outArray)
{
// This function takes in a time domain array and performs interpolation  
	// in the frequency domain to the new output Array size
	int i;
	T	scale;
	fftw_complex   *tempArray3,*tempArray5;
	fftw_complex   *tempArray4,*tempArray6;
	
	scale = (T)((double)outPoints/(double)inPoints);

	// use fftw library note ArrayScalarMultiply takes into account that ffw forward followed
   // by fftw reverse multiplies input array by the number of points.

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];
	fftw_plan p;
	
	for (i=0;i<inPoints;i++)
	{
		tempArray3[i].re = inArray[i];
		tempArray3[i].im = 0;
	}

	p = fftw_create_plan(inPoints, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	tempArray4 = new fftw_complex[outPoints];
	tempArray6 = new fftw_complex[outPoints];

	// initialize structure to 0

	for (i=0;i<outPoints;i++)
	{
		tempArray4[i].re = 0.0;
		tempArray4[i].im = 0.0;
	}

	for (i=0;i<inPoints/2;i++)
	{
		tempArray4[i].re = tempArray5[i].re*scale;
		tempArray4[outPoints-1-i].re = tempArray5[inPoints-1-i].re*scale;
		tempArray4[i].im = tempArray5[i].im*scale;
		tempArray4[outPoints-1-i].im = tempArray5[inPoints-1-i].im*scale;
	}

	p = fftw_create_plan(outPoints, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray4, tempArray6);
    fftw_destroy_plan(p);

	for (i=0;i<outPoints;i++)
	{
		outArray[i] = (T)tempArray6[i].re/(T)(outPoints);
	}

	delete [] tempArray3;
	delete [] tempArray4;
	delete [] tempArray5;
	delete [] tempArray6;
}
template <class T>
void downSampleDataTemplate (int inPoints, int outPoints ,T *inArray ,T *outArray)
{
// This function takes in a time domain array and performs decimation  
// in the frequency domain to the new output Array size.  This function is the 
// inverse operation of upSampleData and assumes the removed frequency domain components
// are zero.

	int i;
	T	scale;
	fftw_complex   *tempArray3,*tempArray5;
	fftw_complex   *tempArray4,*tempArray6;
	
	scale = (T)((double)outPoints/(double)inPoints);


	// use fftw library note ArrayScalarMultiply takes into account that ffw forward followed
   // by fftw reverse multiplies input array by the number of points.

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];
	fftw_plan p;
	
	for (i=0;i<inPoints;i++)
	{
		tempArray3[i].re = inArray[i];
		tempArray3[i].im = 0;
	}

	p = fftw_create_plan(inPoints, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	tempArray4 = new fftw_complex[outPoints];
	tempArray6 = new fftw_complex[outPoints];

	for (i=0;i<outPoints/2;i++)
	{
		tempArray4[i].re = tempArray5[i].re*scale;
		tempArray4[outPoints-1-i].re = tempArray5[inPoints-1-i].re*scale;
		tempArray4[i].im = tempArray5[i].im*scale;
		tempArray4[outPoints-1-i].im = tempArray5[inPoints-1-i].im*scale;
	}

	p = fftw_create_plan(outPoints, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray4, tempArray6);
    fftw_destroy_plan(p);

	for (i=0;i<outPoints;i++)
	{
		outArray[i] = (T)tempArray6[i].re/(T)(outPoints);
	}

	delete [] tempArray3;
	delete [] tempArray4;
	delete [] tempArray5;
	delete [] tempArray6;
}

template <class T>
void IntegralTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and performs Integration
	// in the frequency domain

	T   *tempArray1;
	T	*tempArray2;
	int		i;
	T	mag;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	// DC and Nyquist components are the same
	tempArray1[0] = tempArray2[0];
	tempArray1[1] = tempArray2[1];
	for (i=2; i<inPoints; i=i+2)
	{	
		mag = (((T)(inPoints))/(((T)(i))/((T)(2)))*((T)(2.0*MLIB_PI)));
		tempArray1[i] = mag*(tempArray2[i+1]); 
		tempArray1[i+1] = -1.0*mag*(tempArray2[i]);
	}
	// back to time domain
	RIFFT(tempArray1,outArray,inPoints);
	delete [] tempArray1;
	delete [] tempArray2;
}
template <class T>
void WindowTemplate(int winType, int inPoints, T windowParameter, bool powerNormalize, T *windowArray)
{
// winType = 1 Rectangular
// winType = 2 Bartlett (Triangle)
// winType = 3 cosine^a window, a = 2 for raised cosine = Hann
// winType = 4 Raised Cosine
// winType = 5 Root Raised Cosine
// winType = 6 General Hamming a = 0.54 for Hamming Window, 0.5 for Hann
// winType = 7 Blackman
// winType = 8 Blackman-Harris

	T width,length,maxVal,normalizationFactor;
	int i;
	length = T(inPoints);
	ArrayZero(inPoints,windowArray);

	// Window the time domain data
	switch (winType)
	{
    	case 1: // Rectangular
			width = (windowParameter); // windowParameter is half the rectangular pulse width in samples
			windowArray[0] = 1.0;
			for (i=1; i<inPoints; i++)
			{	
				if ((T)i <= width)
				{
					windowArray[i] = 1.0;
					windowArray[inPoints-i] = windowArray[i];
				}
				else
					break;  // end for loop 
			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
			break;

		case 2: // Bartlett or Triangular
			width = (windowParameter); // windowParameter is the triangular pulse width in samples and should be odd
			windowArray[0] = 1.0;
			for (i=1; i<inPoints; i++)
			{	
				if ((T)i < width)
				{
					windowArray[i] = 1.0 - (T)(i)/width;
					windowArray[inPoints-i] = windowArray[i];
				}
				else
					break;
			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 3: // Cosine^a window a = window_param <=2.0 , a = 2 is same as raised cosine

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)pow(cos((MLIB_PI*(T)(i))/(double)((windowParameter-1.0)*length)),(double)windowParameter);
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 4: // Raised Cosine = Hann Window = case 3 with window_param = 2.0

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)pow(cos((MLIB_PI*(T)(i))/(T)(length)),2.0);
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 5: // Root Raised Cosine = sqrt of case 4

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)cos((MLIB_PI*(T)(i))/(T)(length));
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 6: // General Hamming Window if window parameter = 0.54, the window is 
				// known as a Hamming Window, if windowParameter = 0.5 the window is
				// a Hann or raised cosine window

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)((T)windowParameter + (T)(1.0-windowParameter)*cos(2.0*MLIB_PI*(T)(i)/(T)length));
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 7: // Blackman 

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)(0.42 + 0.5*cos(2*MLIB_PI*(T)(i)/(T)length) + 0.08*cos(4*MLIB_PI*(T)(i)/(T)length));
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;

    	case 8: // Blackman-Harris 

			for (i=0; i<inPoints/2; i++)
			{	
					windowArray[i] = (T)(0.35875 + 0.48829*cos(2*MLIB_PI*(T)(i)/(T)length) + 0.14128*cos(4*MLIB_PI*(T)(i)/(T)length)+0.01168*cos(6*MLIB_PI*(T)(i)/(T)length));
					windowArray[inPoints-i-1] = windowArray[i];

			}
			// center the window function in the array
			ArrayShift (inPoints,inPoints/2, windowArray ,windowArray);
        	break;


	}	// end of switch
	if (powerNormalize)
	{
		maxVal = MeanSq (inPoints, windowArray);  
		normalizationFactor = sqrt(1.0/maxVal);
		ArrayScalarMultiply (inPoints, windowArray, normalizationFactor ,windowArray);
	}
}
template <class T>
void ConvolutionTemplate (int inPoints, T *inArray1 ,T *inArray2 ,T *outArray)
{
// This function takes in two time domain arrays and returns the convolution of array1 
// with array2.  This is one way of applying fft based filtering.

	T   *tempArray1;
	T	*tempArray2;
	T	*tempArray3;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	tempArray3 = new T[inPoints];

	RFFT (inArray1, tempArray3, inPoints);
	RFFT (inArray2, tempArray1, inPoints);  // reuse temp arrays
	ComplexMultiply (inPoints, tempArray1, tempArray3, tempArray2);

	RIFFT (tempArray2, outArray, inPoints);

	delete [] tempArray1;
	delete [] tempArray2;
	delete [] tempArray3;
}

template <class T>
void PhaseResponseTemplate (int inPoints, T *timeArray ,T *outArray, bool unWrap)
{
// This takes in a time domain array and returns the phase response of that array
// in radians to nyquist. The flag unWrap tell the function to unwrap the phase
	// response if desired.
	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];

	// perform real fft here
	RFFT (timeArray, tempArray2, inPoints);
	outArray[0] = 0.0;  // phase of dc is zero
	for (i=1; i<inPoints/2; i++)
	{
		outArray[i] = atan2(tempArray2[2*i+1],tempArray2[2*i]);
	}
	if (unWrap)
		PhaseUnwrap(inPoints/2, outArray ,outArray);

	delete [] tempArray2;
}
template <class T>
void ComplexEnvelopeTemplate (int inPoints, T *timeArray ,T *outArray)
{
// This takes in a time domain array and returns the phase response of that array
// in radians to nyquist. The flag unWrap tell the function to unwrap the phase
	// response if desired.
	T	*tempArray2;
	int		i;
	tempArray2 = new T[inPoints];
	ArrayZero(inPoints,outArray);
	// perform real fft here
	CFFT (timeArray, tempArray2, inPoints);
	outArray[0] = tempArray2[0];
	outArray[inPoints/2] = tempArray2[inPoints/2];
	for (i=1; i<inPoints/2; i++)
	{
		outArray[i] = (T)2.0*tempArray2[i];
	}
	CIFFT(outArray,outArray,inPoints);
	delete [] tempArray2;
}

template <class T>
void FirResponseTemplate (int inPoints, int numTaps, T *firCoef, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and an array representing a shift register
// with tap weights of an FIR filter firCoef and returns the filtered data.

	T   *tempArray2;
	T	*sr,data;
	int		i;
	tempArray2 = new T[numTaps];
	sr = new T[numTaps];
	for (i = 0; i < numTaps ; i++)
	{
			tempArray2[i] = firCoef[i];
			sr[i] = timeArray[inPoints - (i%inPoints + 1)];  //modulo operator allows the input array to be smaller than the filter
	}

// initialize shift register with last period of input array	
//	ArrayGetVals (inPoints, (inPoints-numTaps),inPoints-1, 1, timeArray ,sr);
//    ArrayReverse(numTaps,sr,sr);
	for (i=0; i<inPoints; i++)
	{
		// shift shift contents of shift register and input next value
		// from timeArray;
		data = timeArray[i];
		ArrayShift (numTaps, 1, sr ,sr);
		sr[0] = data;
		outArray[i] = DotProduct (numTaps, sr, tempArray2);
		
	}

	delete [] tempArray2;
	delete [] sr;
}
template <class T>
void cFirResponseTemplate (int inPoints, int numTaps, T *firCoef, T *timeArray ,T *outArray)
{
// This function takes in a complex time domain array and an array representing a shift register
// with tap weights of an FIR filter firCoef and returns the complex filtered data.

	T   *tempArray2;
	T	*sr,data[2];
	int		i;
	tempArray2 = new T[numTaps];
	sr = new T[numTaps];
	for (i = 0; i < numTaps ; i++)
	{
// initialize shift register with last period of input array first sr position is the last element of timeArray	
			if (i%2==0)
			{
//modulo operator allows the input array to be smaller than the filter
				sr[i] = timeArray[inPoints - (i%inPoints+2)];  //real
				sr[i+1] = timeArray[inPoints - (i%inPoints+1)];//imag
			}
	}
	for (i=0; i<inPoints; i=i+2)
	{
		// shift shift contents of shift register and input next value
		// from timeArray;
		data[0] = timeArray[i];
		data[1] = timeArray[i+1];
		ArrayShift (numTaps, 2, sr ,sr);
		sr[0] = data[0];
		sr[1] = data[1];
		ComplexMultiply(numTaps,sr,firCoef,tempArray2);
		outArray[i] = 0;
		outArray[i+1] = 0;
		for (int k=0; k<numTaps; k=k+2) 
		{
			outArray[i] += tempArray2[k];		// cumulative sum of real
			outArray[i+1] += tempArray2[k+1];  // cumulative sum of imaginary
		}
//		outArray[i] = DotProduct (numTaps, sr, tempArray2);
		
	}

	delete [] tempArray2;
	delete [] sr;
}

template <class T>
void PowerSeriesResponseTemplate (int inPoints, int numCoef, T *pwrCoef, T *timeArray ,T *outArray)
{
// This function takes in a time domain array and evaluates the response to a power series transfer function
// defined by the array pwrCoef where pwrCoef[0] = a0 offset, pwrCoef[1] = a1*x^1 linear gain, pwrCoef[2] = a2*x^2 square law, etc
	T   *tempArray1;
	//T	data;
	int		i,k;
	tempArray1 = new T[inPoints];
	for (i = 0; i < inPoints ; i++)
	{
		tempArray1[i] = (T)0.0;
		for (k = 0; k < numCoef; k++)
		{
			tempArray1[i] = tempArray1[i] + (T)pow((double)timeArray[i],k)*pwrCoef[k];
		}
		outArray[i] = tempArray1[i];
	}
		
	delete [] tempArray1;
}


template <class T>
void ZeroPackTemplate (int inPoints, int numZeros, T *inArray ,T *outArray)
{
// This function inserts zeros between the elements of input array inArray and 
//	sends the result to out array. The length of outArray is inPoints*(numZeros+1).

// This function can be used to create complex time domain arrays from real waveforms
// by inserting zeros for the imaginary (odd) element values
	
	T   *tempArray1;
	int		i;
	tempArray1 = new T[inPoints];
	ArrayZero(inPoints*(numZeros+1),outArray);
	for (i=0; i<inPoints; i++)
	{
		tempArray1[i] = inArray[i];
		outArray[i*(numZeros+1)] = tempArray1[i];
	}
	delete [] tempArray1;
}

template <class T>
void decimateBy2Template (int inPoints, int numTaps, T *inArray, T *firCoef, T *outArray)
{
// This function takes in a time domain array and performs decimation by applying a low pass
// filter and then returning every other point.


	T   *tempArray3;

	tempArray3 = new T[inPoints];
	FirResponse (inPoints, numTaps, firCoef, inArray ,tempArray3);
	ArrayGetVals (inPoints, 0, inPoints-2, 2, tempArray3 ,outArray);

	delete [] tempArray3;

}

template <class T>
void interpolateBy2Template (int inPoints, int numTaps, T *inArray, T *firCoef, T *outArray)
{
// This function takes in a time domain array and performs decimation by applying a low pass
// filter and then returning every other point.


	T   *tempArray3;

	tempArray3 = new T[inPoints*2];
	// Interleave zeros with input data
	ZeroPack (inPoints, 1, inArray ,tempArray3);
	// Remove harmonic created by zero stuffing - this removes half the signal energy 
	FirResponse (inPoints*2, numTaps, firCoef, tempArray3 ,tempArray3);
	// Restore signal energy by scaling by 2.0
	ArrayScalarMultiply (inPoints, tempArray3, 2.0 ,outArray);

	delete [] tempArray3;

}

template <class T>
void decimateBy2NTemplate (int inPoints, int decimationFactor, int numTaps, T *inArray, T *firCoef, T *outArray)
{
// This function takes in a time domain array and performs decimation by applying a low pass
// filter and then returning every other point.

	int numIterations,i,outPoints;
	T   *tempArray2;
	T   *tempArray1;

	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	tempArray2 = new T[numTaps];
	ArrayCopy(numTaps,firCoef,tempArray2);
	numIterations = NextPowerOf2Exponent(decimationFactor);

	outPoints = inPoints;
	for (i=0; i<numIterations; i++)
	{
		decimateBy2 (inPoints, numTaps, tempArray1, tempArray2, tempArray1);
		outPoints = outPoints/2;
	}
	ArrayGetVals (inPoints, 0, outPoints-1, 1, tempArray1 ,outArray);
	delete [] tempArray1;
	delete [] tempArray2;

}

template <class T>
void interpolateBy2NTemplate (int inPoints, int interpolationFactor, int numTaps, T *inArray, T *firCoef, T *outArray)
{
// This function takes in a time domain array and performs decimation by applying a low pass
// filter and then returning every other point.

	int numIterations,i;
	T   *tempArray3;
	T   *tempArray2;
	T   *tempArray1;

	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	tempArray2 = new T[numTaps];
	ArrayCopy(numTaps,firCoef,tempArray2);
	numIterations = NextPowerOf2Exponent(interpolationFactor);

	tempArray3 = new T[inPoints*interpolationFactor];
	ArrayZero(inPoints*interpolationFactor,tempArray3);
	ArrayGetVals (inPoints, 0, inPoints-1, 1, tempArray1 ,tempArray3);

	for (i=0; i<numIterations; i++)
	{
		interpolateBy2 (inPoints*(i+1), numTaps, tempArray3, tempArray2, tempArray3);
	}
	ArrayGetVals (inPoints*interpolationFactor, 0, inPoints*interpolationFactor-1, 1, tempArray3, outArray);	

	delete [] tempArray1;
	delete [] tempArray2;
	delete [] tempArray3;

}

template <class T>
void CFFTTemplate(T *inArray, T *outArray, int inPoints)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints/2];
	tempArray5 = new fftw_complex[inPoints/2];
	
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)inArray[2*i];
		tempArray3[i].im = (T)inArray[2*i+1];
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints/2, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	for (i=0;i<inPoints/2;i++)
	{
		outArray[2*i] = tempArray5[i].re;
		outArray[2*i+1] = tempArray5[i].im;
	}


	delete [] tempArray3;
	delete [] tempArray5;

}

template <class T>
void CIFFTTemplate(T *inArray, T *outArray, int inPoints)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints/2];
	tempArray5 = new fftw_complex[inPoints/2];
	
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)inArray[2*i];
		tempArray3[i].im = (T)inArray[2*i+1];
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints/2, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	for (i=0;i<inPoints/2;i++)
	{
		outArray[2*i] = tempArray5[i].re/((T)(inPoints));
		outArray[2*i+1] = tempArray5[i].im/((T)(inPoints));
	}


	delete [] tempArray3;
	delete [] tempArray5;

}
template <class T>
void RFFTTemplate(T *inArray, T *outArray, int inPoints)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];
	
	for (i=0;i<inPoints;i++)
	{
		tempArray3[i].re = (T)inArray[i];
		tempArray3[i].im = 0.0;
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints, FFTW_FORWARD, FFTW_ESTIMATE);
    	fftw_one(p, tempArray3, tempArray5);
    	fftw_destroy_plan(p);

	outArray[0] = tempArray5[0].re;
	outArray[1] = tempArray5[inPoints/2].im;
	for (i=1;i<inPoints/2;i++)
	{
		outArray[2*i] = tempArray5[i].re;
		outArray[2*i+1] = tempArray5[i].im;
	}


	delete [] tempArray3;
	delete [] tempArray5;

}
template <class T>
void RIFFTTemplate(T *inArray, T *outArray, int inPoints)
{
	// This function is a wrapper for the FFTW complex fft so that it can be
	// used with non power of two as well as power of two array sizes.
	int i;

	fftw_complex   *tempArray3,*tempArray5;

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];

	tempArray3[0].re = (T)inArray[0];
	tempArray3[0].im = 0.0;
	tempArray3[inPoints/2].re = 0.0;
	tempArray3[inPoints/2].im = (T)inArray[1];
	
	for (i=1;i<inPoints/2;i++)
	{
		tempArray3[i].re = (T)inArray[2*i];
		tempArray3[i].im = (T)inArray[2*i+1];
		tempArray3[inPoints-i].re = tempArray3[i].re;
		tempArray3[inPoints-i].im = -tempArray3[i].im;
	}

	fftw_plan p;
	p = fftw_create_plan(inPoints, FFTW_BACKWARD, FFTW_ESTIMATE);
    	fftw_one(p, tempArray3, tempArray5);
    	fftw_destroy_plan(p);

	for (i=0;i<inPoints;i++)
	{
		outArray[i] = tempArray5[i].re/(T)(inPoints);
	}


	delete [] tempArray3;
	delete [] tempArray5;
}

// define header functions using templates here 
void cMagfft(int inPoints, bool vrms, double *timeArray, double *outArray)
{
	cMagfftTemplate(inPoints,vrms,timeArray,outArray);
}

void cMagfft(int inPoints, bool vrms, float *timeArray, float *outArray)
{
	cMagfftTemplate(inPoints,vrms,timeArray,outArray);
}

void cPwrfft(int inPoints, bool avgPwr, double *timeArray, double *outArray)
{
	cPwrfftTemplate(inPoints,avgPwr,timeArray,outArray);
}

void cPwrfft(int inPoints, bool avgPwr, float *timeArray, float *outArray)
{
	cPwrfftTemplate(inPoints,avgPwr,timeArray,outArray);
}

void cLogdBm(int inPoints,double impedance, double *timeArray ,double *dBmArray)
{
	cLogdBmTemplate(inPoints,impedance,timeArray,dBmArray);
}
void cLogdBm(int inPoints,float impedance, float *timeArray ,float *dBmArray)
{
	cLogdBmTemplate(inPoints,impedance,timeArray,dBmArray);
}

void Magfft (int inPoints, bool vrms, double *timeArray ,double *outArray)
{
	MagfftTemplate(inPoints,vrms,timeArray,outArray);
}
void Magfft (int inPoints, bool vrms, float *timeArray ,float *outArray)
{
	MagfftTemplate(inPoints,vrms,timeArray,outArray);
}

void Pwrfft (int inPoints, bool avgPwr, double *timeArray ,double *outArray)
{
	PwrfftTemplate(inPoints,avgPwr,timeArray,outArray);
}
void Pwrfft (int inPoints, bool avgPwr, float *timeArray ,float *outArray)
{
	PwrfftTemplate(inPoints,avgPwr,timeArray,outArray);
}

void LogdBc (int inPoints, int refBin, double *timeArray ,double *dBcArray)
{
	LogdBcTemplate(inPoints,refBin,timeArray,dBcArray);
}
void LogdBc (int inPoints, int refBin, float *timeArray ,float *dBcArray)
{
	LogdBcTemplate(inPoints,refBin,timeArray,dBcArray);
}
void LogdBm (int inPoints, double impedance, double *timeArray ,double *dBmArray)
{
	LogdBmTemplate(inPoints,impedance,timeArray,dBmArray);
}
void LogdBm (int inPoints, float impedance, float *timeArray ,float *dBmArray)
{
	LogdBmTemplate(inPoints,impedance,timeArray,dBmArray);
}
void LogdBV (int inPoints, double *timeArray ,double *dBVArray)
{
	LogdBVTemplate(inPoints,timeArray,dBVArray);
}
void LogdBV (int inPoints, float *timeArray ,float *dBVArray)
{
	LogdBVTemplate(inPoints,timeArray,dBVArray);
}
void LogdBmV (int inPoints, double *timeArray ,double *dBmVArray)
{
	LogdBmVTemplate(inPoints,timeArray,dBmVArray);
}
void LogdBmV (int inPoints, float *timeArray ,float *dBmVArray)
{
	LogdBmVTemplate(inPoints,timeArray,dBmVArray);
}
void LogdBu (int inPoints, double *timeArray ,double *dBuArray)
{
	LogdBuTemplate(inPoints,timeArray,dBuArray);
}
void LogdBu (int inPoints, float *timeArray ,float *dBuArray)
{
	LogdBuTemplate(inPoints,timeArray,dBuArray);
}
void HilbertXfrm (int inPoints, double *timeArray ,double *outArray)
{
	HilbertXfrmTemplate(inPoints,timeArray,outArray);
}
void HilbertXfrm (int inPoints, float *timeArray ,float *outArray)
{
	HilbertXfrmTemplate(inPoints,timeArray,outArray);
}
void CrossSpectrum (int inPoints, double *refArray ,double *dataArray ,double *outArray)
{
	CrossSpectrumTemplate(inPoints,refArray,dataArray,outArray);
}
void CrossSpectrum (int inPoints, float *refArray ,float *dataArray ,float *outArray)
{
	CrossSpectrumTemplate(inPoints,refArray,dataArray,outArray);
}
void CrossCorrelation (int inPoints, double *refArray ,double *dataArray ,double *outArray)
{
	CrossCorrelationTemplate(inPoints,refArray,dataArray,outArray);
}
void CrossCorrelation (int inPoints, float *refArray ,float *dataArray ,float *outArray)
{
	CrossCorrelationTemplate(inPoints,refArray,dataArray,outArray);
}

void ZeroPad (int inPoints, int numZeros, double *inArray ,double *outArray)
{
	ZeroPadTemplate(inPoints,numZeros,inArray,outArray);
}
void ZeroPad (int inPoints, int numZeros, float *inArray ,float *outArray)
{
	ZeroPadTemplate(inPoints,numZeros,inArray,outArray);
}
void ZeroRemove (int inPoints, int numZeros, double *inArray ,double *outArray)
{
	ZeroRemoveTemplate(inPoints,numZeros,inArray,outArray);
}
void ZeroRemove (int inPoints, int numZeros, float *inArray ,float *outArray)
{
	ZeroRemoveTemplate(inPoints,numZeros,inArray,outArray);
}
void ZeroPack (int inPoints, int numZeros, double *inArray ,double *outArray)
{
	ZeroPackTemplate(inPoints,numZeros,inArray,outArray);
}
void ZeroPack (int inPoints, int numZeros, float *inArray ,float *outArray)
{
	ZeroPackTemplate(inPoints,numZeros,inArray,outArray);
}
void Xsinx (int inPoints, double *inArray ,double *outArray)
{
	XsinxTemplate(inPoints,inArray,outArray);
}
void Xsinx (int inPoints, float *inArray ,float *outArray)
{
	XsinxTemplate(inPoints,inArray,outArray);
}
void TimeDelay (int inPoints, double percentDelay, double *inArray ,double *outArray)
{
	TimeDelayTemplate(inPoints,percentDelay,inArray,outArray);
}
void TimeDelay (int inPoints, float percentDelay, float *inArray ,float *outArray)
{
	TimeDelayTemplate(inPoints,percentDelay,inArray,outArray);
}
void upSampleData (int inPoints, int outPoints ,double *inArray ,double *outArray)
{
	upSampleDataTemplate(inPoints,outPoints,inArray,outArray);
}
void upSampleData (int inPoints, int outPoints ,float *inArray ,float *outArray)
{
	upSampleDataTemplate(inPoints,outPoints,inArray,outArray);
}
void downSampleData (int inPoints, int outPoints ,double *inArray ,double *outArray)
{
	downSampleDataTemplate(inPoints,outPoints,inArray,outArray);
}
void downSampleData (int inPoints, int outPoints ,float *inArray ,float *outArray)
{
	downSampleDataTemplate(inPoints,outPoints,inArray,outArray);
}
void Derivative (int inPoints, double *timeArray ,double *outArray)
{
	DerivativeTemplate(inPoints,timeArray,outArray);
}
void Derivative (int inPoints, float *timeArray ,float *outArray)
{
	DerivativeTemplate(inPoints,timeArray,outArray);
}
void Integral (int inPoints, double *timeArray ,double *outArray)
{
	IntegralTemplate(inPoints,timeArray,outArray);
}
void Integral (int inPoints, float *timeArray ,float *outArray)
{
	IntegralTemplate(inPoints,timeArray,outArray);
}
void Window(int winType, int inPoints, double windowParameter,bool powerNormalize, double *windowArray)
{
	WindowTemplate(winType,inPoints,windowParameter,powerNormalize,windowArray);
}
void Window(int winType, int inPoints, float windowParameter,bool powerNormalize, float *windowArray)
{
	WindowTemplate(winType,inPoints,windowParameter,powerNormalize,windowArray);
}
void Convolution (int inPoints, double *inArray1 ,double *inArray2 ,double *outArray)
{
	ConvolutionTemplate(inPoints,inArray1,inArray2,outArray);
}
void Convolution (int inPoints, float *inArray1 ,float *inArray2 ,float *outArray)
{
	ConvolutionTemplate(inPoints,inArray1,inArray2,outArray);
}
void PhaseResponse (int inPoints, double *timeArray ,double *outArray, bool unWrap)
{
	PhaseResponseTemplate(inPoints,timeArray,outArray,unWrap);
}
void PhaseResponse (int inPoints, float *timeArray ,float *outArray, bool unWrap)
{
	PhaseResponseTemplate(inPoints,timeArray,outArray,unWrap);
}
void ComplexEnvelope (int inPoints, double *timeArray ,double *outArray)
{
	ComplexEnvelopeTemplate(inPoints,timeArray,outArray);
}
void ComplexEnvelope (int inPoints, float *timeArray ,float *outArray)
{
	ComplexEnvelopeTemplate(inPoints,timeArray,outArray);
}
void FirResponse (int inPoints, int numTaps, double *firCoef, double *timeArray ,double *outArray)
{
	FirResponseTemplate(inPoints,numTaps,firCoef,timeArray,outArray);
}
void FirResponse (int inPoints, int numTaps, float *firCoef, float *timeArray ,float *outArray)
{
	FirResponseTemplate(inPoints,numTaps,firCoef,timeArray,outArray);
}
void cFirResponse (int inPoints, int numTaps, double *firCoef, double *timeArray ,double *outArray)
{
	cFirResponseTemplate(inPoints,numTaps,firCoef,timeArray,outArray);
}
void cFirResponse (int inPoints, int numTaps, float *firCoef, float *timeArray ,float *outArray)
{
	cFirResponseTemplate(inPoints,numTaps,firCoef,timeArray,outArray);
}
void PowerSeriesResponse (int inPoints, int numCoef, double *pwrCoef, double *timeArray ,double *outArray)
{	
	PowerSeriesResponseTemplate (inPoints, numCoef, pwrCoef, timeArray , outArray);
}
void PowerSeriesResponse (int inPoints, int numCoef, float *pwrCoef, float *timeArray ,float *outArray)
{	
	PowerSeriesResponseTemplate (inPoints, numCoef, pwrCoef, timeArray , outArray);
}
void PowerSeriesResponse (int inPoints, int numCoef, int *pwrCoef, int *timeArray ,int *outArray)
{	
	PowerSeriesResponseTemplate (inPoints, numCoef, pwrCoef, timeArray , outArray);
}

void CFFT(double *inArray, double *outArray, int inPoints)
{
	CFFTTemplate(inArray,outArray,inPoints);
}
void CFFT(float *inArray, float *outArray, int inPoints)
{
	CFFTTemplate(inArray,outArray,inPoints);
}
void CIFFT(double *inArray, double *outArray, int inPoints)
{
	CIFFTTemplate(inArray,outArray,inPoints);
}
void CIFFT(float *inArray, float *outArray, int inPoints)
{
	CIFFTTemplate(inArray,outArray,inPoints);
}
void RFFT(double *inArray, double *outArray, int inPoints)
{
	RFFTTemplate(inArray,outArray,inPoints);
}
void RFFT(float *inArray, float *outArray, int inPoints)
{
	RFFTTemplate(inArray,outArray,inPoints);
}
void RIFFT(double *inArray, double *outArray, int inPoints)
{
	RIFFTTemplate(inArray,outArray,inPoints);
}
void RIFFT(float *inArray, float *outArray, int inPoints)
{
	RIFFTTemplate(inArray,outArray,inPoints);
}
void decimateBy2 (int inPoints, int numTaps, double *inArray, double *firCoef, double *outArray)
{
	decimateBy2Template (inPoints, numTaps, inArray, firCoef, outArray);
}
void decimateBy2 (int inPoints, int numTaps, float *inArray, float *firCoef, float *outArray)
{
	decimateBy2Template (inPoints, numTaps, inArray, firCoef, outArray);
}
void decimateBy2N (int inPoints, int decimationFactor, int numTaps, double *inArray, double *firCoef, double *outArray)
{
	decimateBy2NTemplate (inPoints, decimationFactor, numTaps, inArray, firCoef, outArray);
}
void decimateBy2N (int inPoints, int decimationFactor, int numTaps, float *inArray, float *firCoef, float *outArray)
{
	decimateBy2NTemplate (inPoints, decimationFactor, numTaps, inArray, firCoef, outArray);
}
void interpolateBy2 (int inPoints, int numTaps, double *inArray, double *firCoef, double *outArray)
{
	interpolateBy2Template (inPoints, numTaps, inArray, firCoef, outArray);
}
void interpolateBy2 (int inPoints, int numTaps, float *inArray, float *firCoef, float *outArray)
{
	interpolateBy2Template (inPoints, numTaps, inArray, firCoef, outArray);
}
void interpolateBy2N (int inPoints, int interpolationFactor, int numTaps, double *inArray, double *firCoef, double *outArray)
{
	interpolateBy2NTemplate (inPoints, interpolationFactor, numTaps, inArray, firCoef, outArray);
}
void interpolateBy2N (int inPoints, int interpolationFactor, int numTaps, float *inArray, float *firCoef, float *outArray)
{
	interpolateBy2NTemplate (inPoints, interpolationFactor, numTaps, inArray, firCoef, outArray);
}
