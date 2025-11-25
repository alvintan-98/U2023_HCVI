/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::split( CJNIWaveform & wfOut1, CJNIWaveform & wfOut2 )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    out1  -- pointer to first output RRECT waveform.
 *    out2  -- pointer to second output RRECT waveform.
 *
 *  DESCRIPTION
 *
 *    The two components of a CRECT or POLAR waveform are 'split' apart by storing
 *        them in the corresponding VALUE components of 'out1' and 'out2'.
 *
 *    The waveforms 'out1' and 'out2' must be the same length, and at least as int  as 'in'.
 *    If 'out1' and 'out2' are int er, their subsequent data values remain unchanged.
 *    The same waveform may not be used for more than one of the arguments.
 *
 *    Horizontal units, scale and offset are copied from 'in' to 'out1' and 'out2'
 *    In the CRECT to RRECT case,
 *        vertical units are copied from 'in' to 'out1' and 'out2'
 *    In the CRECT to POLAR case,
 *        vertical units are copied from 'in' to 'out1' and
 *        phase units of 'in' are copied to vertical units of 'out2'.
 */
void CJNIWaveform::split( CJNIWaveform & wfOut1, CJNIWaveform & wfOut2 ){
	SetWaveformData();
	wfOut1.SetWaveformData();
	wfOut2.SetWaveformData();

	ERRORTYPE error = wf_split( m_pDSPWaveform, wfOut1.m_pDSPWaveform, wfOut2.m_pDSPWaveform );

	ReleaseWaveformData();
	wfOut1.ReleaseWaveformData();
	wfOut2.ReleaseWaveformData();

    CheckDSPError(error);
}