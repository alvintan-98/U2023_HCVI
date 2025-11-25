/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * void CJNIWaveform::sincInterp( __int32 interpFactor, __int32 filterLen, CJNIWaveform & wfOut ){
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    interpFactor     -- the interpolation factor; must be an integer >= 2.
 *
 *    filterLen -- length of the interpolation filter; must be an odd integer >=3.
 *
 *    wfOut   -- pointer to the user-created output RRECT, CRECT or POLAR
 *                waveform.  Wave_size(outWf) must be greater than or equal
 *                to 'fact' * wave_size(inWf).
 *
 *  DESCRIPTION
 *    Interpolates the component(s) of 'in_wf', using a windowed sin(x)/x
 *    type of filter kernal, so that 'out_wf' has (fact-1) additional
 *    elements between the elements of 'in_wf'.  The filter length must
 *    be odd in order to avoid half sample delays.
 *
 *    Units and offset are copied from 'in_wf' to 'out_wf'.
 *
 *    Horizontal scale factor is divided by 'fact':
 *       wave_scale(out)  =  wave_scale(in) / fact
 */
void CJNIWaveform::sincInterp( __int32 interpFactor, __int32 filterLen, CJNIWaveform & wfOut ){
	//NOTE: entering JNI critical section, don't make JNI calls

	SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = sinc_interp( m_pDSPWaveform, interpFactor, filterLen, wfOut.m_pDSPWaveform );

	wfOut.ReleaseWaveformData();
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section

    CheckDSPError(error);
}