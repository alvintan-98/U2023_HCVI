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
void gfskQuadDataTemplate(int inPoints, T *dataArray, int osf, T btProd, T modIndex, int numSymbols, bool xsinx, T *outArrayI ,T *outArrayQ)
{
/*
 This function outputs the in phase (i) and quadrature (q) analog waveforms for a 
 Gaussian filtered frequency shift keyed modulation.

	bt_product 				= the 3db bandwidth bit rate product used to define the 
								  Gaussian LPF
  m 							= the modulation index defined as the peak to peak RF frequency 
								  deviation divided by the bit rate.  
								  For GMSK m = 0.5, for GFSK 0.1<= m <= 1.
  symbols					= defines the number of symbols over which the impulse response 
                         of the Gaussian LPF has memory
  x_sinx               = flag to perform sinx/x correction for data to applied to DAC

  The input array dataArray should be the instaneous frequency waveform from a function like
symbolMapper in the symbolMappingFunctions 
*/
	T   *tempArray1,*tempArray2;
	T   *tempArray3,kF;
	
	int		i;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	tempArray3 = new T[inPoints];
	ArrayCopy(inPoints,dataArray,tempArray1);

	GaussianLPF (inPoints, numSymbols, osf, btProd, tempArray2);
	Convolution (inPoints, tempArray1 ,tempArray2 ,tempArray3);
	ArrayShift (inPoints, -inPoints/2, tempArray3 ,tempArray3);

	ArrayCumSum (inPoints, tempArray3 ,tempArray2);
	kF = (MLIB_PI*modIndex/(double)osf);
	ArrayScalarMultiply (inPoints, tempArray2, kF ,tempArray2);
	PhaseUnwrap (inPoints, tempArray2 ,tempArray2);
	
	for (i=0; i<inPoints; i++)
	{
		outArrayI[i] = cos(tempArray2[i]);
		outArrayQ[i] = sin(tempArray2[i]);
	}
	if (xsinx)
	{
		Xsinx (inPoints, outArrayI ,outArrayI);
		Xsinx (inPoints, outArrayQ ,outArrayQ);

	}
	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArray3;
}
template <class T>
void iqDataTemplate (int inPoints, T *inArrayI, T *inArrayQ, int osf, T filterParameter, filterType filter, int numSymbols, bool xsinx, T *outArrayI ,T *outArrayQ)
{
/*
	This function is the most generic procedure for the M-ary PSK and M-ary QAM modulation schemes.
	The input arrays I and Q are the over sampled data waveforms from a source like symbolMapper.  These
	waveforms are filtered according to the parameter Filtertype whose impulse response duration in symbols
	is defined by numSymbols.  Finally x/sinx correction can be applied by the flag xsinx. 
*/
	T   *tempArray1,*tempArray2;
	T   *tempArray3,*firCoef;
	int		numTaps;
	T   fp,fs,atten;
	int		passbandBin, stopbandBin;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	tempArray3 = new T[inPoints];
	ArrayCopy(inPoints,inArrayI,tempArray1);
	ArrayCopy(inPoints,inArrayQ,tempArray2);

	switch (filter)
	{
		case MLIB_GAUSSIAN: 
			GaussianLPF (inPoints, numSymbols, osf, filterParameter, tempArray3);
			Convolution (inPoints, tempArray1 ,tempArray3 ,outArrayI);
			Convolution (inPoints, tempArray2 ,tempArray3 ,outArrayQ);
			break;
		case MLIB_RAISED_COSINE: 
			RaisedCosineLPF (inPoints, numSymbols, osf, filterParameter, tempArray3);
			Convolution (inPoints, tempArray1 ,tempArray3 ,outArrayI);
			Convolution (inPoints, tempArray2 ,tempArray3 ,outArrayQ);
			break;
		case MLIB_ROOT_RAISED_COSINE: 
			RootRaisedCosineLPF (inPoints, numSymbols, osf, filterParameter, tempArray3);
			Convolution (inPoints, tempArray1 ,tempArray3 ,outArrayI);
			Convolution (inPoints, tempArray2 ,tempArray3 ,outArrayQ);
			break;
		case MLIB_IS95_FILTER:
			numTaps = 48;
			firCoef = new T[numTaps];
			defineTxFilterMask_IS95 (firCoef);
			FirResponse (inPoints, numTaps, firCoef, tempArray1 ,outArrayI);
			FirResponse (inPoints, numTaps, firCoef, tempArray2 ,outArrayQ);
			break;
		case MLIB_IS95_FILTER_PA:
			numTaps = 48;
			firCoef = new T[numTaps];
			defineTxFilterMask_IS95 (firCoef);
			FirResponse (inPoints, numTaps, firCoef, tempArray1 ,outArrayI);
			FirResponse (inPoints, numTaps, firCoef, tempArray2 ,outArrayQ);
			fp = 630e3;
			fs = 740e3;
			atten = 40.0; // db attenuation at fsbin from IS-95 specification
			passbandBin = (int)(((fp/(2.0*1.2288e6))/(T)(osf))*(T)(inPoints)+0.5);
			stopbandBin = (int)(((fs/(2.0*1.2288e6))/(T)(osf))*(T)(inPoints)+0.5);
			LowPassFilter (inPoints, passbandBin, stopbandBin, atten, tempArray3);
			Convolution (inPoints, tempArray1 ,tempArray3 ,outArrayI);
			Convolution (inPoints, tempArray2 ,tempArray3 ,outArrayQ);
			break;
		case MLIB_NOFILTER:
			break;
	}

// This realigns the filtered quadrature arrays to the quadrature data arrays
			ArrayShift (inPoints, -inPoints/2, outArrayI ,outArrayI);
			ArrayShift (inPoints, -inPoints/2, outArrayQ ,outArrayQ);
	if (xsinx)
	{
		Xsinx (inPoints, outArrayI ,outArrayI);
		Xsinx (inPoints, outArrayQ ,outArrayQ);

	}
	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArray3;
}
template <class T>
void filteredDataTemplate (int inPoints, T *inArray, int osf, T filterParameter, filterType filter, int numSymbols, bool xsinx, T *outArray)
{
/*
	This function applies a pulse shaMLIB_PIng filter for a single input data array.
*/
	T   *tempArray1,*tempArray2;
	T   *firCoef;
	int		numTaps;
	T   fp,fs,atten;
	int		passbandBin, stopbandBin;
	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	switch (filter)
	{
		case MLIB_GAUSSIAN: 
			GaussianLPF (inPoints, numSymbols, osf, filterParameter, tempArray2);
			Convolution (inPoints, tempArray1 ,tempArray2 ,outArray);
			break;
		case MLIB_RAISED_COSINE: 
			RaisedCosineLPF (inPoints, numSymbols, osf, filterParameter, tempArray2);
			Convolution (inPoints, tempArray1 ,tempArray2 ,outArray);
			break;
		case MLIB_ROOT_RAISED_COSINE: 
			RootRaisedCosineLPF (inPoints, numSymbols, osf, filterParameter, tempArray2);
			Convolution (inPoints, tempArray1 ,tempArray2 ,outArray);
			break;
		case MLIB_IS95_FILTER:
			numTaps = 48;
			firCoef = new T[numTaps];
			defineTxFilterMask_IS95 (firCoef);
			FirResponse (inPoints, numTaps, firCoef, tempArray1 ,outArray);
			break;
		case MLIB_IS95_FILTER_PA:
			numTaps = 48;
			firCoef = new T[numTaps];
			defineTxFilterMask_IS95 (firCoef);
			FirResponse (inPoints, numTaps, firCoef, tempArray1 ,tempArray2);
			fp = 630e3;
			fs = 740e3;
			atten = 40.0; // db attenuation at fsbin from IS-95 specification
			passbandBin = (int)(((fp/(2.0*1.2288e6))/(T)(osf))*(T)(inPoints)+0.5);
			stopbandBin = (int)(((fs/(2.0*1.2288e6))/(T)(osf))*(T)(inPoints)+0.5);
			LowPassFilter (inPoints, passbandBin, stopbandBin, atten, tempArray1);
			Convolution (inPoints, tempArray2 ,tempArray1 ,outArray);
			break;
		case MLIB_NOFILTER:
			break;
	}

	if (xsinx)
	{
		Xsinx (inPoints, outArray ,outArray);
	}
	delete []  tempArray1;
	delete []  tempArray2;
}

template <class T>
void QuadratureDemodulatorTemplate (int inPoints, int carOsf, int symbolOsf, T *refArray, T *inArray ,T *outArrayI ,T *outArrayQ)
{
// This function performs quadrature demodulation.  The input array time_array contains a modulated carrier whose
// frequency is Fsamplerate/carOsf.  The length of time array is always (carOsf/2)x the length of the output quadrature arrays
// i and q because these baseband waveforms require half the bandwidth of the modulated carrier.
// The reference array is the ideal modulated carrier so that the demodulator can use correlation to aquire delay and carrier
// phase rotation information.

	int i,count,numPoints,maxBin,startDex,stopDex,interval;
	T   *tempArray1;
	T	*tempArray2;
	T	*tempArray3;
	T	*alignedData;
	T	*binArray,*phaseArray,*magArray;
	T	*phaseSlopeIntercept;
	T	iVal,qVal,percentDelay,phaseRotation,maxVal;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	tempArray3 = new T[inPoints];
	alignedData = new T[inPoints];
	binArray = new T[inPoints];
	phaseArray = new T[inPoints];
	magArray = new T[inPoints];
	phaseSlopeIntercept = new T[2];

	ArrayCopy(inPoints,inArray,tempArray1);
	ArrayCopy(inPoints,refArray,tempArray2);

// First determine the delay and carrier rotation of the input array:

	CrossSpectrum (inPoints, tempArray2 ,tempArray1 , tempArray3);
	
	maxVal = -99999.0;
	interval = int ((float)inPoints/(float)(2*carOsf*symbolOsf));

// Only need to examine positive frequency bins of good SNR to evaluate phase response of 
// cross spectrum it is important to map harmonics of the fourier frequency to the unwrapped
// phase response to align the data.

	magArray[0] = 0.0;
	phaseArray[0] = 0.0;
	for(i=0;i<inPoints/2;i++)
	{
		magArray[i] = sqrt(tempArray3[2*i+1]*tempArray3[2*i+1]+tempArray3[2*i]*tempArray3[2*i]);
		phaseArray[i] = atan2( tempArray3[2*i+1], tempArray3[2*i]);
		if (magArray[i] > maxVal)
		{
			maxBin = i;
			maxVal = magArray[i];
		}
	}
	// move initial phase from DC to FF
	ArrayShift (inPoints/2, -1, phaseArray ,phaseArray);
	PhaseUnwrap (inPoints/2-1, phaseArray ,phaseArray);
	// realign unwrapped phases to bin*FF
	ArrayShift (inPoints/2, 1, phaseArray ,phaseArray);
	
	startDex = maxBin-interval;
	stopDex = maxBin+interval;
	numPoints = stopDex-startDex + 1;
	for (i = startDex; i<= stopDex; i++)
	{
		binArray[i-startDex] = T(i);   //maps 0 based c array to bin number
		tempArray3[i-startDex] = phaseArray[i];
	}
	LinearFit(numPoints, binArray, tempArray3, phaseSlopeIntercept);

	percentDelay = phaseSlopeIntercept[0]/(2.0*MLIB_PI);
	phaseRotation = phaseSlopeIntercept[1];
	TimeDelay(inPoints,percentDelay,tempArray1,alignedData);

// tempArray1 = I and tempArray2 = Q
	HilbertXfrm (inPoints, alignedData ,tempArray3);

// Down conversion is performed by multiplying the quadrature arrays by
// +/- 1.0 and decimating the results
	count = 0;
	for (i=0; i<inPoints; i=i+carOsf/2)
	{
		//calculate the i and q values by decimating and multiply by +/-1
		iVal = alignedData[i]*pow(-1.0,count);
		qVal = -1.0*tempArray3[i]*pow(-1.0,count);
		//derotate the carrier phase shift from the demodulated data
		outArrayI[count] = iVal*cos(-1.0*phaseRotation)-qVal*sin(-1.0*phaseRotation);
		outArrayQ[count] = iVal*sin(-1.0*phaseRotation)+qVal*cos(-1.0*phaseRotation);
		count++;
	}

	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArray3;
	delete []  alignedData;
	delete []  binArray;
	delete []  phaseArray;
	delete []  magArray;
	delete []  phaseSlopeIntercept;

}

template <class T>
void QuadratureModulatorTemplate (int inPoints, int carOsf, T carPhaseDeg, T *inArrayI ,T *inArrayQ ,T *outArray)
{
/*
 This function simulates an iq modulator. Since the i and q data contribute orthogonal information the output array
 must be 2x the baseband array size to maintain the information bandwidth.  The sample rate of the modulated carrier
 is thus 2x the baseband sample rate and carosf is the oversampling factor of the carrier at that rate.  Thus the baseband
 data must be upsampled in the frequency domain by 2 to perform the multiplications with the carrier.

*/
	T   *tempArray1;
	T	*tempArray2;
	T   *tempArray3;
	T	*tempArray4;
	T   *LO1, *LO2;
	int upSampledArrayLength = carOsf*inPoints/2;

	tempArray1 = new T[upSampledArrayLength];
	tempArray2 = new T[upSampledArrayLength];
	tempArray3 = new T[inPoints];
	tempArray4 = new T[inPoints];
	LO1 = new T[upSampledArrayLength];
	LO2 = new T[upSampledArrayLength];
	ArrayCopy(inPoints,inArrayI,tempArray3);
	ArrayCopy(inPoints,inArrayQ,tempArray4);

	upSampleData (inPoints, upSampledArrayLength ,tempArray3 ,tempArray1);
	upSampleData (inPoints, upSampledArrayLength ,tempArray4 ,tempArray2);

// Create quadrature LOs 
	QuadratureLoGen (upSampledArrayLength, (inPoints/2), 1.0, carPhaseDeg, LO1, LO2 );

	ArrayMultiply (upSampledArrayLength, tempArray1, LO1 ,tempArray1);
	ArrayMultiply (upSampledArrayLength, tempArray2, LO2 ,tempArray2);
	ArrayAddition (upSampledArrayLength, tempArray1, tempArray2 ,outArray);

	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArray3;
	delete []  tempArray4;
	delete []  LO1;
	delete []  LO2;
}
template <class T>
void QuadratureModulatorImpairedTemplate (int inPoints, int carOsf, T carPhaseDeg, T percentAmpError, T percentCarrierLeakage, T phaseErrorDeg,  T *inArrayI ,T *inArrayQ ,T *outArray)
{
/*
 This function simulates an iq modulator with impairments. Since the i and q data contribute orthogonal information the output array
 must be 2x the baseband array size to maintain the information bandwidth.  The sample rate of the modulated carrier
 is thus 2x the baseband sample rate and carosf is the oversampling factor of the carrier at that rate.  Thus the baseband
 data must be upsampled in the frequency domain by 2 to perform the multiplications with the carrier.

*/
	T   *tempArray1;
	T	*tempArray2;
	T   *tempArray3;
	T	*tempArray4;
	T   *LO1, *LO2;
	int i,numCycles,upSampledArrayLength = carOsf*inPoints/2;
	T dcOffset,dcAmp,ampError;
	double arg,phaseErrorRad,carPhaseRad;
	tempArray1 = new T[upSampledArrayLength];
	tempArray2 = new T[upSampledArrayLength];
	tempArray3 = new T[inPoints];
	tempArray4 = new T[inPoints];
	LO1 = new T[upSampledArrayLength];
	LO2 = new T[upSampledArrayLength];

	ArrayCopy(inPoints,inArrayI,tempArray3);
	ArrayCopy(inPoints,inArrayI,tempArray4);

	upSampleData (inPoints, upSampledArrayLength ,tempArray3 ,tempArray1);
	upSampleData (inPoints, upSampledArrayLength ,tempArray4 ,tempArray2);
	dcAmp=1.0*(percentCarrierLeakage/100.0);
	dcOffset = dcAmp/sqrt(2.0);
	ampError = (100.0 - percentAmpError)/100.0;
	phaseErrorRad = (double)(phaseErrorDeg/180.0)*MLIB_PI;
	carPhaseRad = (double)(carPhaseDeg/180.0)*MLIB_PI;

// Create quadrature LOs 
	numCycles = inPoints/2;
	for (i=0; i<upSampledArrayLength; i++)
	{
		tempArray1[i] = tempArray1[i] + dcOffset;
		tempArray2[i] = tempArray2[i] + dcOffset;
		arg = 2.0*MLIB_PI*((double)(i))/((double)(upSampledArrayLength/numCycles))+carPhaseRad;
		LO1[i] = ((T)cos(arg));
		LO2[i] = -1.0*ampError*((T)sin(arg+phaseErrorRad));  // USB suppression
	}

	ArrayMultiply (upSampledArrayLength, tempArray1, LO1 ,tempArray1);
	ArrayMultiply (upSampledArrayLength, tempArray2, LO2 ,tempArray2);
	ArrayAddition (upSampledArrayLength, tempArray1, tempArray2 ,outArray);

	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArray3;
	delete []  tempArray4;
	delete []  LO1;
	delete []  LO2;
}
template <class T>
void FmDemodulatorTemplate (int inPoints, int carOsf, int symbolOsf, T *refArray, T *inArray ,T *outArray)
{
/*
	This function FM demodulation on the quadrature instanteous phase arrays I and Q as 
	(I.*dQ - Q.*dI)/(I^2+Q^2);  the function first calls QuadratureDemodulator to get the
	time aligned I/Q sequences. 
*/
	int i;
	T   *tempArray1;
	T	*tempArray2;
	T	*pwrArray,*arrayI,*arrayQ;
	T	*dI,*dQ,*ISQ,*QSQ,*QdI,*IdQ;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	pwrArray = new T[inPoints/2];
	arrayI = new T[inPoints/2];
	arrayQ = new T[inPoints/2];
	dI = new T[inPoints/2];
	dQ = new T[inPoints/2];
	ISQ = new T[inPoints/2];
	QSQ = new T[inPoints/2];
	IdQ = new T[inPoints/2];
	QdI = new T[inPoints/2];

	ArrayCopy(inPoints,inArray,tempArray1);
	ArrayCopy(inPoints,refArray,tempArray2);

	QuadratureDemodulator (inPoints, carOsf,symbolOsf, tempArray2, tempArray1 ,arrayI ,arrayQ);

	Derivative (inPoints/2, arrayI ,dI);
	Derivative (inPoints/2, arrayQ ,dQ);

	ArrayMultiply (inPoints/2, arrayI, dQ ,IdQ);
	ArrayMultiply (inPoints/2, arrayQ, dI ,QdI);
	
	ArrayMultiply (inPoints/2, arrayI, arrayI ,ISQ);
	ArrayMultiply (inPoints/2, arrayQ, arrayQ ,QSQ);
	ArrayAddition (inPoints/2, ISQ, QSQ ,pwrArray);

	for (i=0;i<inPoints/2;i++)
	{
		outArray[i] = (IdQ[i]-QdI[i])/(pwrArray[i]);
	}

	delete []  tempArray1;
	delete []  tempArray2;
	delete []  arrayI;
	delete []  arrayQ;
	delete []  pwrArray;
	delete []  QdI;
	delete []  IdQ;
	delete []  dI;
	delete []  dQ;
	delete []  ISQ;
	delete []  QSQ;

}
template <class T>
void complexModulationTemplate (int inPoints, int carOsf ,T *inArrayI, T *inArrayQ ,T *outArray)
{
/*
This function takes in two quadrature time domain arrays, creates the complex envelope
centered at DC and then shifts the envelope up in frequency using the complex fft. The
baseband symbol rate is preserved by upSampling the input Arrays by the carrier over 
sampling factor. 
 */

	int i,outPoints,carBin;
	T	scale;
	T   *tempArray1, *tempArray2;
	fftw_complex   *tempArray3,*tempArray5;
	fftw_complex   *tempArray4,*tempArray6;
	
	outPoints = inPoints*carOsf/2;
	carBin = inPoints/2;
	scale = (T)outPoints/(T)inPoints;

	tempArray1 = new T[inPoints];
	tempArray2 = new T[inPoints];
	ArrayCopy(inPoints,inArrayI,tempArray1);
	ArrayCopy(inPoints,inArrayQ,tempArray2);

	// use fftw library note ArrayScalarMultiply takes into account that ffw forward followed
   // by fftw reverse multiplies input array by the number of points.

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];
	fftw_plan p;
	
	for (i=0;i<inPoints;i++)
	{
		tempArray3[i].re = tempArray1[i];
		tempArray3[i].im = tempArray2[i];
	}

	p = fftw_create_plan(inPoints, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	tempArray4 = new fftw_complex[outPoints];
	tempArray6 = new fftw_complex[outPoints];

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
// frequency shift complex spectrum
	for (i=0; i<outPoints; i++)
	{
		if (i < carBin)
		{
			tempArray6[i].re = tempArray4[outPoints - carBin + i].re;
			tempArray6[i].im = tempArray4[outPoints - carBin + i].im;
		}
		else
		{
			tempArray6[i].re = tempArray4[i-carBin].re;
			tempArray6[i].im = tempArray4[i-carBin].im;
		}
	}

	p = fftw_create_plan(outPoints, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray6, tempArray4);
    fftw_destroy_plan(p);

	for (i=0;i<outPoints;i++)
	{
		outArray[i] = (T)tempArray4[i].re/(T)(outPoints);
	}

	delete []  tempArray2;
	delete []  tempArray3;
	delete []  tempArray4;
	delete []  tempArray5;
	delete []  tempArray6;
	delete []  tempArray1;
}

template <class T>
void complexDemodulationTemplate (int inPoints, int carOsf ,T *inArray, T *outArrayI ,T *outArrayQ)
{
/*
This function takes in a real band pass signal time domain array and demodulates the complex
envelope using the complex fft. The real band pass wave form has even symmetry in the positive 
and negative frequency.  We zero the negative frequency contribution and multiply the positve
frequencies by 2 to conserve signal energy.  We now can shift the frequency domain information
to be centered at DC and go back to time to recover I and Q as the real and imaginary parts of
the complex time function.
*/

	int i,outPoints,carBin;
	T	scale;
	T   *tempArray1;
	fftw_complex   *tempArray3,*tempArray5;
	fftw_complex   *tempArray4,*tempArray6;
	
	outPoints = 2*inPoints/carOsf;
	carBin = outPoints/2;
	scale = (T)outPoints/(T)inPoints;

	tempArray1 = new T[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	// use fftw library note ArrayScalarMultiply takes into account that ffw forward followed
   // by fftw reverse multiplies input array by the number of points.

	tempArray3 = new fftw_complex[inPoints];
	tempArray5 = new fftw_complex[inPoints];
	fftw_plan p;
	// create a complex time function from the real band pass input array
	for (i=0;i<inPoints;i++)
	{
		tempArray3[i].re = tempArray1[i];
		tempArray3[i].im = (T) 0.0;
	}

	p = fftw_create_plan(inPoints, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_one(p, tempArray3, tempArray5);
    fftw_destroy_plan(p);

	// remove negative frequency terms and scale postive frequency term to conserve energy
	for (i=0;i<inPoints/2;i++)
	{
		tempArray3[i].re = 2.0*tempArray5[i].re;
		tempArray3[i].im = 2.0*tempArray5[i].im;
		tempArray3[inPoints/2+i].re = 0.0;
		tempArray3[inPoints/2+i].im = 0.0;
	}

// frequency shift complex spectrum
	for (i=0; i<inPoints; i++)
	{
		if (i < (inPoints - carBin))
		{
			tempArray5[i].re = tempArray3[i + carBin].re;
			tempArray5[i].im = tempArray3[i + carBin].im;
		}
		else
		{
			tempArray5[i].re = tempArray3[i - inPoints + carBin].re;
			tempArray5[i].im = tempArray3[i - inPoints + carBin].im;
		}
	}

	tempArray4 = new fftw_complex[outPoints];
	tempArray6 = new fftw_complex[outPoints];

	// decimate by carOsf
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
		outArrayI[i] = (T)tempArray6[i].re/(T)(outPoints);
		outArrayQ[i] = (T)tempArray6[i].im/(T)(outPoints);
	}

	delete []  tempArray3;
	delete []  tempArray4;
	delete []  tempArray5;
	delete []  tempArray6;
	delete []  tempArray1;
}
template <class T>
void complexFrequencyTranslationTemplate (int inPoints, double pcntFreqShift, double phaseOffsetRad ,T *inArray, T *outArray)
{
/*
	This function takes the complex time waveform and shifts it up or down
	in frequency.  This allows sampled waveforms to be corrected for frequency
	error.
*/

	int i;
	double carFreq;
	T	signScale, sinVal, cosVal;

	carFreq = (double)(2*inPoints/2)*pcntFreqShift*MLIB_PI; //angular frequency shift
	signScale = (T)(carFreq/fabs(carFreq));  // + upconversion, - downconversion
	for (i=0;i<inPoints/2;i++)
	{
		cosVal = (T)cos(carFreq*double(i)/(double)(inPoints/2)+phaseOffsetRad);
		sinVal = signScale*(T)sin(carFreq*(double)(i)/(double)(inPoints/2)+phaseOffsetRad);
		outArray[2*i] = inArray[2*i]*cosVal - inArray[2*i+1]*sinVal;
		outArray[2*i+1] = inArray[2*i]*sinVal + inArray[2*i+1]*cosVal;
	}

}


void gfskQuadData(int inPoints, double *dataArray, int osf, double btProd, double modIndex, int numSymbols, bool xsinx, double *outArrayI ,double *outArrayQ)
{
	gfskQuadDataTemplate(inPoints, dataArray, osf, btProd, modIndex, numSymbols, xsinx, outArrayI , outArrayQ);
}
void gfskQuadData(int inPoints, float *dataArray, int osf, float btProd, float modIndex, int numSymbols, bool xsinx, float *outArrayI ,float *outArrayQ)
{
	gfskQuadDataTemplate(inPoints, dataArray, osf, btProd, modIndex, numSymbols, xsinx, outArrayI , outArrayQ);
}
void iqData (int inPoints, double *inArrayI, double *inArrayQ, int osf, double filterParameter, enum filterType filter, int numSymbols, bool xsinx, double *outArrayI ,double *outArrayQ)
{
	iqDataTemplate (inPoints, inArrayI, inArrayQ, osf, filterParameter, filter, numSymbols, xsinx, outArrayI ,outArrayQ);
}
void iqData (int inPoints, float *inArrayI, float *inArrayQ, int osf, float filterParameter, enum filterType filter, int numSymbols, bool xsinx, float *outArrayI ,float *outArrayQ)
{
	iqDataTemplate (inPoints, inArrayI, inArrayQ, osf, filterParameter, filter, numSymbols, xsinx, outArrayI ,outArrayQ);
}
void filteredData (int inPoints, double *inArray, int osf, double filterParameter, enum filterType filter, int numSymbols, bool xsinx, double *outArray)
{
	filteredDataTemplate (inPoints, inArray, osf, filterParameter, filter, numSymbols, xsinx, outArray);
}
void filteredData (int inPoints, float *inArray, int osf, float filterParameter, enum filterType filter, int numSymbols, bool xsinx, float *outArray)
{
	filteredDataTemplate (inPoints, inArray, osf, filterParameter, filter, numSymbols, xsinx, outArray);
}
void QuadratureDemodulator (int inPoints, int carOsf, int symbolOsf, double *refArray, double *inArray ,double *outArrayI ,double *outArrayQ)
{
	QuadratureDemodulatorTemplate (inPoints, carOsf, symbolOsf, refArray, inArray , outArrayI , outArrayQ);
}
void QuadratureDemodulator (int inPoints, int carOsf, int symbolOsf, float *refArray, float *inArray ,float *outArrayI ,float *outArrayQ)
{
	QuadratureDemodulatorTemplate (inPoints, carOsf, symbolOsf, refArray, inArray , outArrayI , outArrayQ);
}
void QuadratureModulator (int inPoints, int carOsf, double carPhaseDeg, double *inArrayI ,double *inArrayQ ,double *outArray)
{
	QuadratureModulatorTemplate (inPoints, carOsf, carPhaseDeg, inArrayI , inArrayQ , outArray);
}
void QuadratureModulator (int inPoints, int carOsf, float carPhaseDeg, float *inArrayI ,float *inArrayQ ,float *outArray)
{
	QuadratureModulatorTemplate (inPoints, carOsf, carPhaseDeg, inArrayI , inArrayQ , outArray);
}
void QuadratureModulatorImpaired (int inPoints, int carOsf, double carPhaseDeg, double percentAmpError, double percentCarrierLeakage, double phaseErrorDeg,  double *inArrayI ,double *inArrayQ ,double *outArray)
{
	QuadratureModulatorImpairedTemplate (inPoints, carOsf, carPhaseDeg, percentAmpError, percentCarrierLeakage, phaseErrorDeg, inArrayI , inArrayQ , outArray);
}
void QuadratureModulatorImpaired (int inPoints, int carOsf, float carPhaseDeg, float percentAmpError, float percentCarrierLeakage, float phaseErrorDeg,  float *inArrayI ,float *inArrayQ ,float *outArray)
{
	QuadratureModulatorImpairedTemplate (inPoints, carOsf, carPhaseDeg, percentAmpError, percentCarrierLeakage, phaseErrorDeg, inArrayI , inArrayQ , outArray);
}
void FmDemodulator (int inPoints, int carOsf, int symbolOsf, double *refArray, double *inArray ,double *outArray)
{
	FmDemodulatorTemplate (inPoints, carOsf, symbolOsf, refArray, inArray , outArray);
}
void FmDemodulator (int inPoints, int carOsf, int symbolOsf, float *refArray, float *inArray ,float *outArray)
{
	FmDemodulatorTemplate (inPoints, carOsf, symbolOsf, refArray, inArray , outArray);
}
void complexModulation (int inPoints, int carOsf ,double *inArrayI, double *inArrayQ ,double *outArray)
{
	complexModulationTemplate (inPoints, carOsf ,inArrayI, inArrayQ ,outArray);
}
void complexModulation (int inPoints, int carOsf ,float *inArrayI, float *inArrayQ ,float *outArray)
{
	complexModulationTemplate (inPoints, carOsf ,inArrayI, inArrayQ ,outArray);
}
void complexDemodulation (int inPoints, int carOsf ,double *inArray, double *outArrayI ,double *outArrayQ)
{
	complexDemodulationTemplate (inPoints, carOsf ,inArray, outArrayI ,outArrayQ);
}
void complexDemodulation (int inPoints, int carOsf ,float *inArray, float *outArrayI ,float *outArrayQ)
{
	complexDemodulationTemplate (inPoints, carOsf ,inArray, outArrayI ,outArrayQ);
}
void complexFrequencyTranslation(int inPoints, double pcntFreqShift, double phaseOffsetRad ,double *inArray, double *outArray)
{
	complexFrequencyTranslationTemplate (inPoints, pcntFreqShift, phaseOffsetRad , inArray, outArray);
}
void complexFrequencyTranslation(int inPoints, double pcntFreqShift, double phaseOffsetRad ,float *inArray, float *outArray)
{
	complexFrequencyTranslationTemplate (inPoints, pcntFreqShift, phaseOffsetRad , inArray, outArray);
}
