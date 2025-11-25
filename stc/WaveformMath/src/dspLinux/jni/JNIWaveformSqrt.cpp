/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::sqrt( CJNIWaveform & wfOut )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    out   -- Pointer to target RRECT, CRECT or POLAR waveform.
 *             Must be same type as 'in' except RLONG may be promoted to RRECT.
 *
 *  DESCRIPTION
 *
 *    The square roots of the elements of 'in' are calculated
 *        and stored in the corresponding elements of'out'.
 *                       _______
 *        out[i]   =   \/ in[i] .
 *
 *    For CRECT and POLAR types, the returned values will be
 *    in the first and second quadrants, ie,  0<=phase<=PI.
 *
 *    The shorter array determines the extent to which 'out' is filled.
 *    If 'out' is longer, its subsequent data values remain unchanged.
 *    The same waveform may be used for input and output.
 *
 *    Horizontal units, scale and offset are copied from 'in' to 'out'.
 *    Vertical units are grouped and raised to the power 1/2.
 */
void CJNIWaveform::sqrt( CJNIWaveform & wfOut ){
	SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = wf_sqrt( m_pDSPWaveform, wfOut.m_pDSPWaveform );

	ReleaseWaveformData();
	wfOut.ReleaseWaveformData();

    CheckDSPError(error);
}