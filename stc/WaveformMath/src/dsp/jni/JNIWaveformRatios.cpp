/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"
/*-----------------------------------------------------------------------------
 * void CJNIWaveform::weightedMax( __int32 numHarmonics, double* outArray )
 *
 * void CJNIWaveform::weightedMaxFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
 *								   __int32 fundamentalBin, double* outArray )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    filt        -- A RRECT, CRECT or POLAR wf representing a digital filter.
 *                   This waveform is muliplied by wave in the frequency domain.
 *                   If RRECT, it is a time-domain filter of arbitrary length.
 *                   If CRECT or POLAR, must be frequency-domain version of the
 *                   desired filter, and wave_size(filt) = wave_size(wave)/2+1.
 *                   If NULL, no filtering will be performed.
 *
 *    fundamentalBin
 *              -- The bin number of the fundamental frequency of the waveform
 *                 wf when the user wants to specify where the fundamental is
 *                 located. If the fundamental frequency is to be calculated
 *                 based on the largest non-DC bin (as in dsp_ratios_meas),
 *                 then NULL should be used in place of the bin number.
 *                 The fundamental bin must be a positive integer value.
 *                 The argument fundamentalBin is useful when using a notch
 *                 filter to notch out the fundamental frequency. In this case,
 *                 the fundamental could easily be less then the individual
 *                 noise bins.
 *
 *    numHarmonics    -- The number of harmonics to be included in distortion.
 *                   If numHarmonics is -1, then all unaliased harmonics will be
 *                   included in distortion. If numHarmonics is zero, then no
 *                   harmonics will be included in distortion.  Setting numHarmonics
 *                   to a int  greater than zero allows the user to specify how
 *                   many harmonics to included in distortion.  Note that it is
 *                   an error if an aliased harmonic falls in bin zero or
 *                   coincides with a bin already assigned to the fundamental or
 *                   another harmonic.
 *	  outArray	-- a pointer to a 5 element array that returns the following:
 *		max         - The value of the largest bin.
 *		dcOffset    - The DC offset of 'wf', or the magnitude in the zeroth frequency bin. May be zero.
 *		fundamental - The corresponding weighted x scale value (i.e. the fundamental frequency in hertz).
 *		noise       - The sum of all the MAG components. May be zero.
 *		distortion  - The sum of all the MAG harmonics.
 *
 *  DESCRIPTION
 *    returns the 3 bin weighted max value and the corresponding
 *    fundamental frequency.  Note that the parameter, numHarmonics, allows
 *    the user to specify how many harmonics to include in the calculation
 *    of distortion (for more information, see the description of the
 *    argument, numHarmonics, above).
 */
void CJNIWaveform::weightedMax( __int32 numHarmonics, double* outArray ) {

	SetWaveformData();
	ERRORTYPE error = weighted_max( m_pDSPWaveform, numHarmonics, &(outArray[0]), &(outArray[1]),
		&(outArray[2]), &(outArray[3]), &(outArray[4]) );
	ReleaseWaveformData();

    CheckDSPError(error);
}

void CJNIWaveform::weightedMaxFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
								   __int32 fundamentalBin, double* outArray ) {

	SetWaveformData();
	wfFilt.SetWaveformData();

	ERRORTYPE error = weighted_max_filt( m_pDSPWaveform, wfFilt.m_pDSPWaveform, fundamentalBin, numHarmonics,
		&(outArray[0]), &(outArray[1]), &(outArray[2]), &(outArray[3]), &(outArray[4]) );

	ReleaseWaveformData();
	wfFilt.ReleaseWaveformData();

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * void CJNIWaveform::ratiosMeas( __int32 numHarmonics, double* outArray )
 *
 * void CJNIWaveform::ratiosMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
 *								   __int32 fundamentalBin, double* outArray )
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    filt      -- A RRECT, CRECT or POLAR wf representing a digital filter.
 *                 This waveform is muliplied by wave in the frequency domain.
 *                 If RRECT, it is a time-domain filter of arbitrary length.
 *                 If CRECT or POLAR, must be frequency-domain version of the
 *                 desired filter, and wave_size(filt) = wave_size(wave)/2+1.
 *                 If NULL, no filtering will be performed.
 *    fundamentalBin
 *              -- The bin number of the fundamental frequency of the waveform
 *                 wave when the user wants to specify where the fundamental is
 *                 located. If the fundamental frequency is to be calculated
 *                 based on the largest non-DC bin (as in dsp_ratios_meas),
 *                 then NULL should be used in place of the bin number.
 *                 The fundamental bin must be a positive integer value.
 *                 The argument fundamentalBin is useful when using a notch
 *                 filter to notch out the fundamental frequency. In this case,
 *                 the fundamental could easily be less then the individual
 *                 noise bins.
 *
 *    numHarmonics  -- The number of harmonics to be included in distortion.
 *                 If numHarmonics is -1, then all unaliased harmonics will be
 *                 included in distortion. If numHarmonics is zero, then no
 *                 harmonics will be included in distortion.  Setting numHarmonics
 *                 to a int  greater than zero allows the user to specify how
 *                 many harmonics to included in distortion.  Note that it is
 *                 an error if an aliased harmonic falls in bin zero or
 *                 coincides with a bin already assigned to the fundamental or
 *                 another harmonic.
 *	  outArray -- a pointer to a 6 element array which returns the following values:
 *		rms_noise - the RMS noise.
 *		SNR       - the signal to noise ratio.
 *		SDR       - the signal to distortion ratio.
 *		SNDR      - the signal to noise+distortion ratio.
 *		magFund   - the magnitude of the fundamental.
 *		dcOffset  - the DC offset.
 *
 *  DESCRIPTION
 *
 *    This primitive calculates and stores (in the locations indicated)
 *    the indicated signal performance measures of 'wave'.
 *    If any of the addresses are NULL, the corresponding value won't be
 *    stored.
 *
 *    The argumet, numHarmonics, allows users to calculate how many
 *    harmonics to include in the calculation of distortion (see the
 *    description of this argument, above).
 *
 *    These performance measures, given in dB, are calculated by
 *        1. Converting 'wave' to the frequency domain using the FFT.
 *        2. Identifying the fundamental frequency and its harmonics.
 *        3. Calculating the noise-power from the remainder.
 *        4. Correcting the signal and harmonic distortion for noise.
 *        5. Calculating the desired ratios from the measures of power.
 *
 *    The FFT converts the discrete time-domain waveform 'wave' into a discrete
 *    frequency-domain representation, where each bin gives the relative
 *    strength of a frequency in the original signal.
 *
 *    The 'bins' of the frequency domain signal are classified as follows:
 *        - the DC component in bin zero,
 *        - the fundamental bin,
 *        - the harmonics of the fundamental, due to harmonic distortion products
 *        - other bins, due to noise.
 *
 *    The fundamental bin is the one with the maximum amplitude.
 *    The harmonic bins are those closest to integer multiples of the
 *    fundamental frequency, calculated by weighting the fundamental with its
 *    adjacent bins:
 *
 *                                     (          bin[i+1] - bin[i-1]       )
 *        fundamental  =  wave_scale * ( i + ------------------------------ )
 *                                     (      bin[i+1] + bin[i] + bin[i-1]  )
 *
 *    where bin[i], bin[i+1] and bin[i-1] are the amplitudes of the
 *    fundamental bin and its two nearest neighbors.
 *
 *    Squaring the amplitude of each bin gives the power associated with that
 *    bin.
 *
 *    The average noise power is calculated by summing the squares of the
 *    noise bins and dividing by the number of noise bins:
 *
 *                                       SUM  noise_bin(i)**2
 *            average_noise_power   =   ----------------------
 *                                       number of noise bins
 *
 *    The total noise power is calculated by assuming that the other bins
 *    (except the DC component) each have this same average noise power:
 *
 *            noise_power   =  average_noise_power * ( total_bins - 1 )
 *
 *    The signal power is corrected by subtracting out the average noise power:
 *
 *           signal_power = amplitude(fundamental bin)**2 - average_noise_power
 *
 *    The distortion power must be corrected similarly, by summing over the
 *    harmonic bins whose amplitude is greater than the average_noise_power:
 *
 *            distortion_power  =  SUM  (  bin(i)**2  -  average_noise_power  )
 *
 *    The desired performance measures are then calculated as follows:
 *
 *                                       ________________
 *                                      /
 *            rms_noise  =  20 log  \  /   noise_power
 *                                10 \/
 *
 *                                       ________________
 *                                      /  signal_power
 *            SNR        =  20 log  \  /  --------------
 *                                10 \/    noise_power
 *
 *                                       ____________________
 *                                      /    signal_power
 *            SDR        =  20 log  \  /  ------------------
 *                                10 \/    distortion_power
 *
 *                                       __________________________________
 *                                      /           signal_power
 *            SNDR       =  20 log  \  /  --------------------------------
 *                                10 \/    noise_power + distortion_power
 *
 *    NOTE: 'power' here is not true power, but power normalized to 1 ohm,
 *    ie, voltage squared, and so must be divided by R to get true power.
 *    Thus, the calculated rms_noise is measured in dBW normalized to 1 ohm.
 *    SNR, SDR and SNDR are ratios of like quantities and so measured in dB.
 *    Note also that noise power is proportional to the bandwidth.
 *
 *    The magnitude of the fundamental is the value of the largest POLAR bin.
 *
 *    The DC offset is the value of bin zero.
 */
void CJNIWaveform::ratiosMeas( __int32 numHarmonics, double* outArray ) {

	SetWaveformData();

	ERRORTYPE error = ratios_meas( m_pDSPWaveform, numHarmonics, &(outArray[0]), &(outArray[1]),
		&(outArray[2]), &(outArray[3]), &(outArray[4]), &(outArray[5]) );

	ReleaseWaveformData();

    CheckDSPError(error);
}

void CJNIWaveform::ratiosMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics,
								   __int32 fundamentalBin, double* outArray ) {

	SetWaveformData();
	wfFilt.SetWaveformData();

	ERRORTYPE error = ratios_filt_meas( m_pDSPWaveform, wfFilt.m_pDSPWaveform, fundamentalBin, numHarmonics,
		&(outArray[0]), &(outArray[1]), &(outArray[2]), &(outArray[3]), &(outArray[4]), &(outArray[5]) );

	ReleaseWaveformData();
	wfFilt.ReleaseWaveformData();

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 * double CJNIWaveform::imdMeas( __int32 count, double f1, double f2 )
 *
 *  RETURN VALUE
 *    the distortion (in dB)
 *
 *  ARGUMENTS
 *    count      -- the number of signals summed in wave (must be >=1).
 *    f1, f2     -- the two frequencies whose interacting distortion is
 *                  to be checked.
 *
 *  DESCRIPTION
 *
 *    This primitive calculates and stores (in the location indicated)
 *    the intermodular distortion of 'wave'.
 *
 *    The intermodular distortion is defined as the total distortion at
 *    the two first order distortion frequencies, 2(f1)-f2 and 2(f2)-f1,
 *    which are produced in a standard two-tone distortion test.
 *
 *    This is calculated by converting the discrete time-domain 'wave'
 *    into a discrete frequency-domain representation using the FFT,
 *    adding the power at the two first order distortion frequencies
 *    and returning the rms value of the distortion divided by the
 *    average of the two fundamental frequencies, in dB.
 *
 *    The power at each frequency includes not only the closest bin,
 *    but also a weighted average of the power in the neighboring bins,
 *    to account for spreading.
 */
double CJNIWaveform::imdMeas( __int32 count, double f1, double f2 ) {

	double retVal = 0.f;

	SetWaveformData();
	ERRORTYPE error = imd_meas( m_pDSPWaveform, count, f1, f2, &retVal );

	ReleaseWaveformData();

    CheckDSPError(error);

    return retVal;
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::ratiosStepMeas( __int32 numHarmonics, double start, double window,
 *								  double step, CJNIWaveform* outArray )
 *	void CJNIWaveform::ratiosStepMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics, __int32 fundamentalBin,
 *									  double start, double window, double step, CJNIWaveform* outArray )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    inWf      -- pointer to the RRECT time-domain waveform to measure.
 *    start     -- the time offset into 'inWf' at which the first window starts.
 *                 If wave_scale(inWf) is 1.0, this is an index into 'inWf'.
 *                 Otherwise, the index is start/wave_scale(inWf) (rounded).
 *                 Values range from 0 (ie, begin at the beginning of inWf)
 *                 up to wave_size(inWf)*wave_scale(inWf)-window
 *                 (ie, the first window is at the very end of inWf).
 *                 Note that wave_offset(inWf) is not taken into consideration.
 *    window    -- The time window over which to measure 'inWf'.
 *                 If wave_scale(inWf) is 1.0, this is the number of samples.
 *                 Otherwise, measure window/wave_scale(inWf) samples.
 *                 This must be greater than or equal to wave_scale(inWf)
 *                 and small enough that the first window is inside 'inWf'.
 *    step      -- The time distance between the start of one window
 *                 and the start of the next window.
 *                 If wave_scale(inWf) is 1.0, this is the number of samples.
 *                 Otherwise, distance is window/wave_scale(inWf) samples.
 *                 This must be greater than or equal to wave_scale(inWf).
 *    filt      -- A RRECT, CRECT or POLAR wf representing a digital filter.
 *                 This waveform is muliplied by wave in the frequency domain.
 *                 If RRECT, it is a time-domain filter of arbitrary length.
 *                 If CRECT or POLAR, must be frequency-domain version of the
 *                 desired filter, and wave_size(filt) must match the length
 *                 of the windows, ie, window/wave_scale(inWf)/2+1.
 *                 If NULL, no filtering will be performed.
 *    fundamentalBin
 *              -- The bin number of the fundamental frequency of the waveform
 *                 wf when the user wants to specify where the fundamental is
 *                 located. If the fundamental frequency is to be calculated
 *                 based on the largest non-DC bin (as in dsp_ratios_meas),
 *                 then 0 should be used in place of the bin number.
 *                 The fundamental bin must be a positive integer value.
 *                 The argument fundamentalBin is useful when using a notch
 *                 filter to notch out the fundamental frequency. In this case,
 *                 the fundamental could easily be less then the individual
 *                 noise bins.
 *    numHarmonics  -- The number of harmonics to be included in distortion.
 *                 If numHarmonics is -1, then all unaliased harmonics will be
 *                 included in distortion. If numHarmonics is zero, then no
 *                 harmonics will be included in distortion.  Setting numHarmonics
 *                 to a int  greater than zero allows the user to specify how
 *                 many harmonics to included in distortion.  Note that it is
 *                 an error if an aliased harmonic falls in bin zero or
 *                 coincides with a bin already assigned to the fundamental or
 *                 another harmonic.
 *	  outArray -- an array of CJNIWaveform objects, 6-elements long which returns the following:
 *		rms_noise - the RMS noise.
 *		SNR       - the signal to noise ratio.
 *		SDR       - the signal to distortion ratio.
 *		SNDR      - the signal to noise+distortion ratio.
 *		magFund   - the magnitude of the fundamental.
 *		dcOffset  - the DC offset.
 *
 *  DESCRIPTION
 *
 *    This primitive partitions 'inWf' into a series of windows and calculates
 *    the indicated signal performance measures for each window.
 *
 *        for outWf =  rms_noise, SNR, SDR, SNDR, magFund and dcOffset,
 *        outWf(i)  =  the indicated performance measurement of inWf(j),
 *                     starting from time = start + i*step
 *                     continuing to time = start + i*step + window
 *                     ie, from j = (start+i*step)/wave_scale(inWf) (rounded)
 *                         with N = window/wave_scale(inWf) (rounded) points
 *
 *    If any output wf's are NULL, those values are not calculated.
 *
 *    Measurements are only made for complete windows.
 *
 *    Notice that every partition includes the same number of values,
 *    but that if 'step' is not an exact multiple of wave_scale(inWf),
 *    there may be a slight variation in how many indices the window
 *    slides from one step to another.
 *
 *    If start, window and step are excact multiples of wave_scale(inWf),
 *    the output length needed to store all measurements is (truncated):
 *
 *                        wave_size(inWf)*wave_scale(inWf) - start - window
 *    wave_size(outWfs) = -------------------------------------------------
 *                                              step
 *
 *    In case of non-exact multiples, the number may be slightly different.
 *    If any output wf is longer than this, subsequent values are unchanged.
 *    If any output wf is shorter than this, fewer values are stored.
 *
 *    Horizontal scale is modified to represent the implicit rate change,
 *    so that if wave_scale(inWf)=0.001 to represent data sampled at 1KHz,
 *    and step=0.1 so performance measurements are taken 10 times per sec,
 *    the correct output waveform scale is equal to the step size, 0.1.
 *
 *        scale(outWfs) = step
 *
 *    Horizontal offset should be copied from input to output if the first
 *    window starts less than one step-size after the beginning of 'inWf'
 *    so the offset won't be changed by just ignoring a few anamolous data.
 *    Horizontal offset should be increased from input to output if the first
 *    window starts more than one step-size after the beginning of 'inWf'
 *    so the offset properly represents the skipping of entire steps.
 *
 *        offset(outWfs) = offset(inWf) + (int)(start/step)*step
 *
 *    Horizontal units are copied from inWf to the output wf's:
 *
 *        x_units(outWfs) = x_units(inWf)
 *
 *    Vertical units are set as follows:
 *
 *        y_units(rms_noise) = "dBW_normalized_to_1_Ohm"
 *        y_units(SNR      ) = "dB"
 *        y_units(SDR      ) = "dB"
 *        y_units(SNDR     ) = "dB"
 *        y_units(magFund  ) = y_units(inWf)
 *        y_units(dcOffset ) = y_units(inWf)
 *
 *    For calculation details, see ratios_meas().
 */
void CJNIWaveform::ratiosStepMeas( __int32 numHarmonics, double start, double window,
								  double step, CJNIWaveform** outArray ) {

	SetWaveformData();
	for( int i = 0; i < 6; i++ ) {
		outArray[i]->SetWaveformData();
	}

	ERRORTYPE error = ratios_step_meas( m_pDSPWaveform, start, window, step, numHarmonics,
		outArray[0]->m_pDSPWaveform, outArray[1]->m_pDSPWaveform, outArray[2]->m_pDSPWaveform,
		outArray[3]->m_pDSPWaveform, outArray[4]->m_pDSPWaveform, outArray[5]->m_pDSPWaveform );

	ReleaseWaveformData();
	for( int j = 0; j < 6; j++ ) {
		outArray[j]->ReleaseWaveformData();
	}

    CheckDSPError(error);
}

void CJNIWaveform::ratiosStepMeasFilt( CJNIWaveform & wfFilt, __int32 numHarmonics, __int32 fundamentalBin,
									  double start, double window, double step, CJNIWaveform** outArray ) {

	SetWaveformData();
	wfFilt.SetWaveformData();
	for( int i = 0; i < 6; i++ ) {
		outArray[i]->SetWaveformData();
	}

	ERRORTYPE error = ratios_step_filt_meas( m_pDSPWaveform, start, window, step, wfFilt.m_pDSPWaveform,
		fundamentalBin, numHarmonics,  outArray[0]->m_pDSPWaveform, outArray[1]->m_pDSPWaveform,
		outArray[2]->m_pDSPWaveform, outArray[3]->m_pDSPWaveform, outArray[4]->m_pDSPWaveform,
		outArray[5]->m_pDSPWaveform );

	ReleaseWaveformData();
	wfFilt.ReleaseWaveformData();
	for( int j = 0; j < 6; j++ ) {
		outArray[j]->ReleaseWaveformData();
	}

    CheckDSPError(error);
}