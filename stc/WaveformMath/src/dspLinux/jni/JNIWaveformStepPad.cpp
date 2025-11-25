/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::stepPad( double start, double window, double step, CJNIWaveform & wfOut )
 *
 */
void CJNIWaveform::stepPad( double start, double window, double step, CJNIWaveform & wfOut )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = step_pad_wf( m_pDSPWaveform, start, window, step, wfOut.m_pDSPWaveform );

	wfOut.ReleaseWaveformData();
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section

    CheckDSPError(error);
}