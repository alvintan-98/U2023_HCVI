///////////////////////////////////////////////////////////////////
//Name:          ModDemodSpectrum.h
//Purpose:       Spectral Analysis DSP
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Nov 6, 2012   Created
///////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MOD_DEMOD_SPECTRUM_
#define _MOD_DEMOD_SPECTRUM_

#include "Unison.h"
#include "ModDemodLib.h"

class ModDemodSpectrum : private ModDemodLib
{
 public:
    ModDemodSpectrum();
   ~ModDemodSpectrum();
   
    ///@brief Spectral estimation calculation for complex data arrays
    IntS SpectrumCalcComplex(FloatM1D &capCplxArray, const UnsignedS& timeSizeCplx, const UnsignedS& overlapN, const UnsignedS& videoBwBins, FloatM1D &spectrumOut);
   
    
    ///@brief Spectral estimation calculation for real data arrays
    ///
    ///This routine uses an overlap processing technique to calculate the spectrum of an arbitrary length time domain array. 
    ///
    ///@param [in] capArray Input raw time domain array
    ///@param      timeSize Number of samples used in each processing block.
    ///@param      overlapN Number of samples in the overlap interval for each processing block. The number of samples that are overlapped become timeSize-overlapN. 
    ///@param      videoBwBins Number of FFT bins to smooth over. A value of 0 or 1 disables video smoothing. 
    ///@param [out] spectrumOut Output power spectrum array in \f$\\Vpeak^2\f$. This array will be re-sized if un-initialized or incorrect length. The correct size is timeSize/2 + 1.  
	///
	///\par Overview:
	///This function estimates the power spectrum of the acquired capArray by averaging timeSize slices of the acquisition. The overlapN parameter allows control over the number of samples which are shared between time slices.
	///
	///\par
	///For example, the following diagram shows the processing for timeSize = 1024 and overlapN = 1024. In this case there is no overlap.
	///\image html SpectralEstNoOverlap.png
	///
	///However, by setting overlapN to 512 with a timeSize of 1024 the overlap percentage is 50%.
	///\image html SpectralEstOverlap.png
  
  
    IntS SpectrumCalcReal   (FloatM1D &capArray,     const UnsignedS timeSize, const UnsignedS overlapN, const UnsignedS videoBwBins, FloatM1D &spectrumOut);

};
extern ModDemodSpectrum MD_SPECTRUM;

#endif
