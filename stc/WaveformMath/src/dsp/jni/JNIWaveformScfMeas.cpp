/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*---------------------------------------------------------------------------
 *	void CJNIWaveform::scfMeas( double eps_w, double eps_ph, double startFreq, double* outArray )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    eps_w     -- How close the frequency must come for a valid fit (Hertz).
 *                 If 'eps_w' is equal to zero, a default value will be used.
 *    eps_ph    -- How close the phase must come for a valid fit (radians).
 *                 If 'eps_ph' is equal to zero, a default value will be used.
 *    startFreq -- Starting guess for frequency (in Hz) or 0.0.
 *		   fft used to get starting frequency if value is 0.0 .
 *	  outArray -- pointer to a 4-element array to return the following:
 *		retAmp    - the amplitude to be generated.
 *		retOffset - the offset to be generated.
 *		retFreq   - the frequency to be generated (Hertz).
 *		retPhase  - the phase to be generated (radians).
 *
 *  DESCRIPTION
 *
 *    This primitive finds the sine curve that best fits 'wave', within
 *    'eps_w' of the actual frequency and 'eps_ph' of the actual phase,
 *    and stores its amplitude, offset, frequency and phase
 *    in the indicated locations.
 *
 *    Iteration continues until the frequency and phase change less
 *    than 'eps_w' and 'eps_ph' respectively on successive iterations.
 *
 *    If convergence is alternating, this guarantees that, in fact,
 *        the frequency returned is within 'eps_w' of its actual value
 *        and the phase returned is within 'eps-ph' of its actual value.
 *
 *    If, however, convergence is monotonic and slow,
 *        frequency may change less than 'eps_w' between iterations
 *        and phase may change less than 'eps_ph' between iterations,
 *        but both could still be MILES away from actual convergence.
 */
void CJNIWaveform::scfMeas( double eps_w, double eps_ph, double startFreq, double* outArray ) {
	//	Set, get data and release
	SetWaveformData();
	ERRORTYPE error = scf_meas( m_pDSPWaveform, eps_w, eps_ph, startFreq, &(outArray[0]),
		&(outArray[1]), &(outArray[2]), &(outArray[3]) );
	ReleaseWaveformData();

	//	Throw exception on error
    CheckDSPError(error);
}