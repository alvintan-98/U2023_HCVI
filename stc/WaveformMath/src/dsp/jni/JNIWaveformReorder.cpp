/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::reorder(__int32 inCycles, __int32 outCycles, double phase)
 *
 * Parameters:
 *
 *  inCycles -  Number of cycles in the waveform.
 *  outCycles - Number of cycles desired in the result.
 *  phase -     Desired starting phase of the waveform in radians.
 *
 * Description:
 *
 *  Reorder the current waveform in place.
 */

void
CJNIWaveform::reorder(__int32 inCycles, __int32 outCycles, double phase)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    ERRORTYPE error = reorder_wf(m_pDSPWaveform, inCycles, outCycles, phase,
                                 m_pDSPWaveform, NULL, NULL);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::reorder( CJNIWaveform & wfOut, __int32 inCycles, __int32 outCycles, double phase )
 *
 *  RETURN VALUE
 *		None.
 *
 *  ARGUMENTS
 *    in_cycles -  Number of cycles in input waveform.  A negative number
 *                 here indicates a negative time output is requested.
 *
 *    out_cycles - Number of cycles desired in output waveform.  A negative
 *                 number here indicates a negative time output is requested
 *                 unless in_cycles is also negative.  Zero is used to
 *                 indicate that the default of one should be used.
 *
 *    phase -      Desired starting phase of input waveform in radians.
 *                 Acceptable values are from -2PI to 2PI while 0.0 indicates
 *                 no phase shift.
 *
 *    wave_out -   Output waveform pointer.  May be the same as wave_in
 *                 to reorder the waveform in place.  (Must point to
 *                 allocated memory.)
 *
 *  DESCRIPTION
 *
 *    This function is used for reordering the samples of a sampled waveform
 *    to reduce the number of repetitive cycles displayed to make the
 *    details of each cycle more visible.
 *
 *    Units are copied from wave_in to wave_out.
 *
 *        x_units(wave_out) = x_units(wave_in)
 *        y_units(wave_out) = y_units(wave_in)
 *        ph_units(wave_out) = ph_units(wave_in)
 *
 *    Horizontal scale and offset are modified by the function parameters:
 *
 *        scale   =  scale * out_cycles / in_cycles
 *
 *                            phase * size(wave_out) * scale(wave_out)
 *        offset  =  offset + ----------------------------------------
 *                                      2 * PI * out_cycles
 */
void CJNIWaveform::reorder( CJNIWaveform & wfOut, __int32 inCycles, __int32 outCycles, double phase ) {

	SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = reorder_wf( m_pDSPWaveform, inCycles, outCycles, phase, wfOut.m_pDSPWaveform,
		NULL, NULL );	//	Set these last two to NULL or we get a WARN error

	wfOut.ReleaseWaveformData();
	ReleaseWaveformData();

    CheckDSPError(error);
}
