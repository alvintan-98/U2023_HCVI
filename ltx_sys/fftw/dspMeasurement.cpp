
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
T measureTHDTemplate (int inPoints, int fundBin, int numHarms, T *timeArray, bool inDB, int lowerInBandBin, int UpperInBandBin)
{
// This function takes in timeArray and returns the ratio of the total power in numHarms
// relative to the fundamental power contained in fundBin.  The ratio can be returned in dB or linear.  To
// express the linear ratio in %, multiply the returned value by 100.  Note, each harmonic will
// be contained in a bin k*fundBin and k*fundBin must never exceed inPoints.

	T	thd,sum;
	int		i;
	if (inPoints < numHarms*fundBin+1)
		return  (T) 9999999.0;  // error 
	else if (int errorCode = checkParameters(FFT_PWR, inPoints, fundBin, lowerInBandBin, UpperInBandBin))
		{return  (T) errorCode;}  // error 
	else
	{
		T   *freqDomainArray;
		freqDomainArray = new T[inPoints/2];

		Pwrfft (inPoints, false, timeArray ,freqDomainArray);

		for(int freqDomainArrayIndex = (2 *fundBin); freqDomainArrayIndex < inPoints/2; freqDomainArrayIndex += fundBin)
		{
			if(((lowerInBandBin > 0) && (freqDomainArrayIndex < lowerInBandBin)) || ((UpperInBandBin > 0) && (freqDomainArrayIndex > UpperInBandBin)))
			{
				freqDomainArray[freqDomainArrayIndex] = (T) 0.0;
			}
		}
		thd = (T)1.0/freqDomainArray[fundBin];
		sum = (T)0.0;
		for (i= (2*fundBin); i < inPoints/2; i=i+fundBin)
		{
			sum = sum + freqDomainArray[i];
		}
		delete [] freqDomainArray;
		thd = thd*sum;
		if (inDB)
			thd = PowerGainTodB (thd);
		return (thd);
	}
}
//===Calculate SNHR (Ratio of fundamental Signal to combine noise none harmonic)======
template<class T>
T measureSNHRTemplate (int inPoints, int fundBin, T *timeArray, int startBin, int UpperInBandBin)
{
    //This function take input number sample of point, timeArray waveform, and fundamental bin
	//StartBin will determine when spectral noise bin will be include in calculation
	//Then return Signal to Noise Ratio without harmonics

	T snhr_dB  = 0.0; 
	T   sum    = 0.0;
	T *freqDomainArray = new T[inPoints/2];
	int     bin = 1;
	
	if (int errorCode = checkParameters(FFT_PWR, inPoints, fundBin, startBin, UpperInBandBin))
		{return  (T) errorCode;}  // error 

	Pwrfft (inPoints, false, timeArray ,freqDomainArray); //timedomain to powers FFT
	if(startBin == 0){startBin = 1;}           //start sum Bin exclude DC bin if donot have startBin input
	if(UpperInBandBin == 0){UpperInBandBin = (inPoints/2) - 1;}  //If do not have UpperInBandBin input, include full bandwidth
	for(bin = startBin; bin <= UpperInBandBin; bin++)
	{
		if(bin % fundBin != 0)						//do not sum the fundamental and harmonic
		{
			if((((inPoints) - bin)% fundBin) !=0) //do not sum alias harmonic
				sum += freqDomainArray[bin];
		}
	}
	snhr_dB = (T)(10 * log10(freqDomainArray[fundBin]/sum));
	delete[] freqDomainArray;
	return (snhr_dB);
}
//===Calculate SINAD(Signal to noise and Distotion)=====================================
template<class T>
T measureSINADTemplate (int inPoints, int fundBin, T *timeArray, int lowerInBandBin, int UpperInBandBin) 
{
    //This function take input number sample of point, timeArray waveform, and fundamental bin
	//Then return Signal to Noise Ratio include harmonics in noise power

    T sinad_dB  = 0.0;
	T sum       = 0.0;
	T *freqDomainArray = new T[inPoints/2];
	int bin     = 1; 
	
	if (int errorCode = checkParameters(FFT_PWR, inPoints, fundBin, lowerInBandBin, UpperInBandBin))
		{return  (T) errorCode;}  // error 

	Pwrfft (inPoints, false, timeArray ,freqDomainArray); //timedomain to powers FFT
	if(lowerInBandBin == 0){lowerInBandBin = 1;}           // If no lowerInBandBin argument passed, start sum at Bin 1 to exclude the DC bin
	if(UpperInBandBin == 0){UpperInBandBin = (inPoints/2) - 1;}  // If no UpperInBandBin argument passed, include full bandwidth
	for(bin = lowerInBandBin; bin <= UpperInBandBin; bin++)
	{
		if(bin != fundBin)			       //do not sum the fundamental 
			sum += freqDomainArray[bin]; 	 	   //sum all power of noise and harmonics,
	}
	sinad_dB = (T)(10 * log10(freqDomainArray[fundBin]/sum));
	delete [] freqDomainArray;
    return (sinad_dB);
}

//===Calculate SFDR(spurious free dynamic range include hamonic)==========================
template<class T>
T measureSFDRTemplate (int inPoints, int fundBin, T *timeDomain, T percent)
{
    //This function take input number sample of point, timeArray waveform,fundamental bin
	//and percent around Fund Bin
	//Then search for spur with highest amplitude 
	//Then calculate and return Spur Free Dynamic Range 

    T *freqDomainArray = new T[inPoints/2];
	T sfdr_dB  = 0.0 ;
 	T max  = 0;
	T max2 = 0;

	// Powers FFT
	Pwrfft (inPoints, false, timeDomain ,freqDomainArray); 

	// Determine the range of bins to search for the highest spur
	int loPoint = (int)(((T)fundBin) *(1.0 - percent/100.0));
	// eliminate DC
	if(loPoint < 1) 
	{
		loPoint = 1;
	}

	int hiPoint = (int)(((T)fundBin) *(1.0 + percent/100.0));
	// Do not over run the array
	if(hiPoint > (int)(inPoints/2 - 1)) 
	{
		hiPoint = (int)(inPoints/2 - 1);
	}

	// Determine max spur above and below the fundamental
	max = MaxVal(loPoint, (fundBin - 1), freqDomainArray);  
	max2 = MaxVal((fundBin+1), hiPoint, freqDomainArray) ; 												   
	if (max2 > max)
	{
		max = max2;
	}

	// calculate SFDR
	if (max != 0.0)
	{
		sfdr_dB = (T) (10 * log10(freqDomainArray[fundBin] / max));
	}
	else
	{
	   sfdr_dB = 9999; // error indication
	}
	delete[] freqDomainArray;
	return (sfdr_dB);
}

//===Calculate noise Rms =========================
template<class T>
T measureNoiseRmsTemplate(int inPoints, int fundBin, T *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
	//Get input as time domainm, number of sample and fundamental bin
	//Do Real FFT of the signal
	//Remove fundBin and its harmonics related
	//Do invert FFT 
	//Calculate noise RMS
	T *fftArray   = new T[inPoints];
	T *tempArray1 = new T[inPoints];
	T *tempArray2 = new T[inPoints];
	T noiseRms    = 0.0;

	if (int errorCode = checkParameters(FFT_R, inPoints, fundBin, lowerInBandBin, UpperInBandBin))
		{return  (T) errorCode;}  // error 

	RFFT(timeDomain, fftArray, inPoints);											    
	ArrayCopy(inPoints, fftArray, tempArray1 ); // copy the frequency domain array 
	tempArray1[0] = (T)0.0; // Null the first DC bin
	tempArray1[1] = (T)0.0;  // Null the second DC bin

	if(lowerInBandBin > 0) // The user has specified lowerInBandBin
	{
		ArraySet (2,   (2*lowerInBandBin)-1, tempArray1, (T)0.0 );  // Null all the bins < lowerInBandBin
	}
	if(UpperInBandBin > 0) // The user has specified UpperInBandBin
	{
		ArraySet ((2*UpperInBandBin)+2, inPoints-1, tempArray1, (T)0.0 );  // Null all the bins >  UpperInBandBin
	}

	ArraySet (2*fundBin,   inPoints-1, tempArray1, (T)0.0 );  // Null the fundamental and harmonic cos bins
	ArraySet (2*fundBin+1, inPoints-1, tempArray1, (T)0.0 );  // Null the fundamental and harmonic sin bins
	// do an inverse FFT on what remains and then do an RMS calculation
	RIFFT(tempArray1, tempArray2, inPoints);  // go back to the time domain to calculate noise

	noiseRms = Rms(inPoints,tempArray2);     // calculate RMS noise  USING APPLIB
	delete[] fftArray;
	delete[] tempArray1;
	delete[] tempArray2;
	return(noiseRms);
}
//===Calculate noise Peal to Peak =========================
template<class T>
T measureNoisePk2PkTemplate(int inPoints, int fundBin, T *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
	//Get input as time domainm, number of sample and fundamental bin
	//Do Real FFT of the signal
	//Remove fundBin and its harmonics related
	//Do invert FFT 
	//Calculate noise Peak to Peak
	T *fftArray   = new T[inPoints];
	T *tempArray1 = new T[inPoints];
	T *tempArray2 = new T[inPoints];
	T noisePP     = 0.0;

	if (int errorCode = checkParameters(FFT_R, inPoints, fundBin, lowerInBandBin, UpperInBandBin))
		{return  (T) errorCode;}  // error 

	RFFT(timeDomain, fftArray, inPoints);											    
	ArrayCopy(inPoints, fftArray, tempArray1 ); // copy the frequency domain array 
	tempArray1[0] = (T)0.0; // Null the first DC bin
	tempArray1[1] = (T)0.0;  // Null the second DC bin

	if(lowerInBandBin > 0) // The user has specified lowerInBandBin
	{
		ArraySet (2,   (2*lowerInBandBin)-1, tempArray1, (T)0.0 );  // Null all the bins < lowerInBandBin
	}
	if(UpperInBandBin > 0) // The user has specified UpperInBandBin
	{
		ArraySet ((2*UpperInBandBin)+2, inPoints, tempArray1, (T)0.0 );  // Null all the bins >  UpperInBandBin
	}

	ArraySet (2*fundBin,   inPoints-1, tempArray1, 0.0 );  // Null the cos bins
	ArraySet (2*fundBin+1, inPoints-1, tempArray1, 0.0 );  // Null the sin bins
	// do an inverse FFT on what remains and then do a peak to peak calculation
	RIFFT(tempArray1, tempArray2, inPoints);  // go back to the time domain to calculate noise

	noisePP = Pk2PkVal(inPoints,tempArray2); //calculate peak to peak noise USING APPLIB	
	delete[] fftArray;
	delete[] tempArray1;
	delete[] tempArray2;
	return(noisePP);
}
template <class T>
T toiTemplate (int inPoints, double rfTone1Freq , double rfTone2Freq , double loFreq , double sampleFreq ,T *timeArray)
{
/*
 * This function calculates the output third order intercept of the waveform contained in
 * timeArray.  If the waveform was the output of a down conversion process, loFreq allows the
 * function to calculate the frequency where the rfTone frequencies mix to.
 */

	T	toi;
	T   	tonePowerdBm,imd3PowerdBm;
	double 	tone1Freq, tone2Freq, imd3lFreq, imd3uFreq, fourierFreq;

	int	t1bin,t2bin,imd3lbin,imd3ubin;

	T   *freqArray;
	freqArray = new T[inPoints];
	Pwrfft (inPoints, true, timeArray ,freqArray); //average power
	fourierFreq = sampleFreq/((double)inPoints);

	tone1Freq = Modulo(fabs(rfTone1Freq - loFreq),sampleFreq/(double)2.0);  // high side or low side lo mixes to same freq
	tone2Freq = Modulo(fabs(rfTone2Freq - loFreq),sampleFreq/(double)2.0);

	imd3lFreq = Modulo(fabs(fabs((double)2.0*rfTone1Freq - rfTone2Freq)-loFreq),sampleFreq/(double)2.0);
	imd3uFreq = Modulo(fabs(fabs((double)2.0*rfTone2Freq - rfTone1Freq)-loFreq),sampleFreq/(double)2.0);

	t1bin = (int)(tone1Freq/(fourierFreq));
	t2bin = (int)(tone2Freq/(fourierFreq));
	imd3lbin = (int)(imd3lFreq/(fourierFreq));
	imd3ubin = (int)(imd3uFreq/(fourierFreq));

	tonePowerdBm = (T)(WattsTodBm((freqArray[t1bin]+freqArray[t2bin])/(T)50.0,true));
	imd3PowerdBm = (T)(WattsTodBm((freqArray[imd3lbin]+freqArray[imd3ubin])/(T)50.0,true));
	toi = tonePowerdBm + (tonePowerdBm-imd3PowerdBm)/(T)2.0;

	delete [] freqArray;

	return(toi);
}
template <class T>
T phaseNoiseTemplate (int inPoints, double carrierFreq , double offsetFreq , double LoFreq, double sampleFreq ,T *timeArray)
{
/*
 * This function calculates the output third order intercept of the waveform contained in
 * timeArray.  If the waveform was the output of a down conversion process, loFreq allows the
 * function to calculate the frequency where the rfTone frequencies mix to.
 */

	T	phaseNoise;

	double 	/*tone1Freq,*/ fourierFreq, peakMag;

	int	i,/*t1bin,*/startBin,stopBin,offsetBin;

	T   *cenvArray;
	T 	*indexArray;
	T   *phaseDomainArray;
	T   *magsqArray;
	T   *scriptLArray;

	T 	mxb[2];

// First approximate where the tone will be

	fourierFreq = sampleFreq/((double)inPoints);

	offsetBin = (int)(offsetFreq/fourierFreq);

	//tone1Freq = Modulo(fabs(carrierFreq - LoFreq),sampleFreq/(double)2.0);  // high side or low side lo mixes to same freq
	//t1bin = (int)(tone1Freq/(fourierFreq));

	cenvArray = new T[inPoints];
	indexArray = new T[inPoints];
	magsqArray = new T[inPoints];
	phaseDomainArray = new T[inPoints];
	scriptLArray = new T[inPoints];

	ComplexEnvelope (inPoints, timeArray ,cenvArray); //average power

	peakMag = (cenvArray[1]*cenvArray[1]+cenvArray[0]*cenvArray[0]);  // initialize to first magnitude
	startBin =0;
	stopBin = 0;
	for (i=0; i<inPoints/2; i++)
	{
		indexArray[i] = (T)i;
		magsqArray[i] = (cenvArray[2*i+1]*cenvArray[2*i+1]+cenvArray[2*i]*cenvArray[2*i]);
		if (magsqArray[i] >= peakMag)
		{
			peakMag = magsqArray[i];
			startBin = i-1;
			stopBin = i+1;
		}
		phaseDomainArray[i] = atan2(cenvArray[2*i+1],cenvArray[2*i]);
	}
	PhaseUnwrap(inPoints/2, phaseDomainArray ,phaseDomainArray);

	if (startBin != stopBin)  // if same, carrier is already at 0Hz
	// Slope of phase domain array is actual carrier frequency
	{
		LinearFit(startBin, stopBin, indexArray, phaseDomainArray, mxb);
		complexFrequencyTranslation(inPoints, (double)mxb[0]/(2.0*MLIB_PI), (double)mxb[1]*-1.0 , cenvArray, cenvArray);
		for (i=0; i<inPoints/2; i++)
		{
			phaseDomainArray[i] = atan2(cenvArray[2*i+1],cenvArray[2*i]);
		}
		PhaseUnwrap(inPoints/2, phaseDomainArray ,phaseDomainArray);
	}
	// Convert phase fluctuations vs time to scriptL(f) from
	// Infrared and Millimeter waves Vol 11, pp. 239-289 c 1984

	Pwrfft(inPoints,true,phaseDomainArray,scriptLArray);
	// scriptL is in (radians^2/Hz)*FourierFreq

	phaseNoise = (T)10.0*log10(scriptLArray[offsetBin]+(T)MLIB_EPS) - (T)10.0*log10(fourierFreq) - (T)3.0;

	delete [] cenvArray;
	delete [] indexArray;
	delete [] magsqArray;
	delete [] phaseDomainArray;
	delete [] scriptLArray;

	return(phaseNoise);
}


//===Now define header definitions here using templates===============================================

float calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double loFreq , double sampleFreq ,float *timeArray)
{
	return(toiTemplate(inPoints, rfToneFreq1 , rfToneFreq2 , loFreq , sampleFreq , timeArray));
}

double calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double loFreq , double sampleFreq ,double *timeArray)
{
	return(toiTemplate(inPoints, rfToneFreq1 , rfToneFreq2 , loFreq , sampleFreq , timeArray));
}

float calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double sampleFreq ,float *timeArray)
{
	return(toiTemplate(inPoints, rfToneFreq1 , rfToneFreq2 , double(0.0), sampleFreq , timeArray));
}

double calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double sampleFreq ,double *timeArray)
{
	return(toiTemplate(inPoints, rfToneFreq1 , rfToneFreq2 , double(0.0) , sampleFreq , timeArray));
}
float calculatePhaseNoise (int inPoints, double carrierFreq , double offsetFreq , double LoFreq, double sampleFreq ,float *timeArray)
{
	return(phaseNoiseTemplate (inPoints, carrierFreq , offsetFreq , LoFreq, sampleFreq , timeArray));

}
double calculatePhaseNoise (int inPoints, double carrierFreq , double offsetFreq , double LoFreq, double sampleFreq ,double *timeArray)
{
	return(phaseNoiseTemplate (inPoints, carrierFreq , offsetFreq , LoFreq, sampleFreq , timeArray));

}

double measureTHD (int inPoints, int fundBin, int numHarms, double *timeArray, bool inDB, int lowerInBandBin, int UpperInBandBin)
{
	return(measureTHDTemplate (inPoints, fundBin, numHarms, timeArray, inDB, lowerInBandBin, UpperInBandBin));
}
float measureTHD (int inPoints, int fundBin, int numHarms, float *timeArray, bool inDB, int lowerInBandBin, int UpperInBandBin)
{
	return(measureTHDTemplate (inPoints, fundBin, numHarms, timeArray, inDB, lowerInBandBin, UpperInBandBin));
}
//-------------------------------------------------------------------
double measureSNHR (int inPoints, int fundBin, double *timeArray, int startBin, int UpperInBandBin)
{
	return(measureSNHRTemplate (inPoints, fundBin, timeArray, startBin, UpperInBandBin));
}
float measureSNHR (int inPoints, int fundBin, float *timeArray, int startBin, int UpperInBandBin)
{
	return(measureSNHRTemplate (inPoints, fundBin, timeArray, startBin, UpperInBandBin));
}
//------------------------------------------------------------------
double measureSINAD (int inPoints, int fundBin, double *timeArray, int lowerInBandBin, int UpperInBandBin)
{
	return(measureSINADTemplate (inPoints, fundBin, timeArray, lowerInBandBin, UpperInBandBin));
}
float measureSINAD (int inPoints, int fundBin, float *timeArray, int lowerInBandBin, int UpperInBandBin)
{
	return(measureSINADTemplate (inPoints, fundBin, timeArray, lowerInBandBin, UpperInBandBin));
}
//---------------------------------------------------------------------
double measureSFDR (int inPoints, int fundBin, double *timeDomain, double percent)
{
	return(measureSFDRTemplate (inPoints, fundBin, timeDomain, percent));
}
float measureSFDR (int inPoints, int fundBin, float *timeDomain, float percent)
{
	return(measureSFDRTemplate (inPoints, fundBin, timeDomain, percent));
}
//--------------------------------------------------------------------
double  measureNoiseRms(int inPoints, int fundBin, double *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
    return (measureNoiseRmsTemplate(inPoints, fundBin, timeDomain, lowerInBandBin, UpperInBandBin));
}
float  measureNoiseRms(int inPoints, int fundBin, float *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
    return(measureNoiseRmsTemplate(inPoints, fundBin, timeDomain, lowerInBandBin, UpperInBandBin));
}
//----------------------------------------------------------------------
double  measureNoisePk2Pk(int inPoints, int fundBin, double *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
    return(measureNoisePk2PkTemplate (inPoints, fundBin, timeDomain, lowerInBandBin, UpperInBandBin));
}
float  measureNoisePk2Pk(int inPoints, int fundBin, float *timeDomain, int lowerInBandBin, int UpperInBandBin)
{
    return(measureNoisePk2PkTemplate (inPoints,  fundBin, timeDomain, lowerInBandBin, UpperInBandBin));
}

int checkParameters(fftType FftType, int inPoints, int fundBin, int lowerInBandBin, int UpperInBandBin)
{
	if(lowerInBandBin < 0)
	{
		return 9999998;
	}

	if(lowerInBandBin >= ((FftType == FFT_PWR) ? (inPoints / 2) - 1 : inPoints - 2))
	{
		return 9999997;
	}

	if(UpperInBandBin < 0)
	{
		return 9999996;
	}

	if(UpperInBandBin >= ((FftType == FFT_PWR) ? (inPoints / 2) - 1 : inPoints - 2))
	{
		return 9999995;
	}

	return 0;

}

