/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::osMeas( int comp, double deltat, double zone, bool rising, int  *location )
 *
 *  RETURN VALUE
 *    NOERROR if successfully completed; otherwise FATAL.
 *
 *  ARGUMENTS
 *    inputs:
 *    wave       -- pointer to the waveform to measure.
 *    comp       -- the waveform component to measure.
 *    deltat     -- the time after the start of the waveform at which
 *                  the steady state averaging stops.
 *    zone       -- the time before deltat to start averaging.
 *    rising     -- whether a rising or falling edge is to be searched for.
 *
 *    outputs:
 *    overshoot  -- the calculated overshoot.
 *    location   -- the index of the waveform where the peak before the
 *                  steady state value occurred.
 *
 *  DESCRIPTION
 *
 *    This primitive calculates and stores (in the locations indicated)
 *    the location and amount of overshoot in the 'comp' component of 'wave'.
 *
 *    Overshoot is the difference between
 *        the first  positive or negative peak after an output change
 *        and the corresponding steady state value.
 *    As a result, overshoot can be computed on either a rising edge
 *    (a maximum value) or a falling edge (a minimum value).
 *
 *    To calculate the overshoot on a rising edge (rising==TRUE):
 *       1. Search for the first occurance of the maximum value of the waveform.
 *       2. Calculate the steady-state average of the waveform over the range
 *               between deltat-zone (which must occur after the maximum)
 *               and deltat (which must be before the end of the waveform),
 *               where both are times measured from the beginning of the waveform.
 *       3. Calculate the difference between the maximum value and the steady-state average.
 *       4. Store the location of the maximum and the value of the difference.
 *
 *    To calculate the overshoot on a falling edge (rising==FALSE):
 *       Follow the same procedure, substituting 'minimum' for 'maximum'.
 */

double CJNIWaveform::osMeas( __int32 comp, double deltat, double zone, bool rising, __int32* location ){
	double retval = 0.f;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

	SetWaveformData();
	ERRORTYPE error = os_meas( m_pDSPWaveform, comp, deltat, zone, (BOOLEAN_t)rising, &retval, (int*)location );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

	return retval;
}

double CJNIWaveform::usMeas( __int32 comp, double deltat, double zone, bool rising, __int32* location ){
	double retval = 0.f;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

	SetWaveformData();
	ERRORTYPE error = us_meas( m_pDSPWaveform, comp, deltat, zone, (BOOLEAN_t)rising, &retval, (int*)location );
	ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

	return retval;
}