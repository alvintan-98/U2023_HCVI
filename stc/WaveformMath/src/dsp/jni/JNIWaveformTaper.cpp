/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"


void CJNIWaveform::Taper( __int32 wd, double fract, CJNIWaveform & wfOut )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = taper( m_pDSPWaveform, wd, fract, wfOut.m_pDSPWaveform );

	wfOut.ReleaseWaveformData();
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section

    CheckDSPError(error);
}
