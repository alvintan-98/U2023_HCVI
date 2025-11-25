/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

void CJNIWaveform::inlDnlSineMeasNew( double fullScale, double actualAmp, __int32 missingCodeThreshold,
									 double* err, __int32* missingCodes, CJNIWaveform** wfOutArray ){
	//NOTE: entering JNI critical section, don't make JNI calls

	SetWaveformData();

    // Give the missing codes value a known state.
    *missingCodes = 0;

	ERRORTYPE error = inl_dnl_sine_meas( m_pDSPWaveform, fullScale, actualAmp,  missingCodeThreshold,
		&wfOutArray[0]->m_pDSPWaveform, &wfOutArray[1]->m_pDSPWaveform, &err[0],
		&err[1], (int*)missingCodes );

	ReleaseWaveformData();

    //NOTE: leaving JNI critical section

    if (WARN < error)
    {
        wfOutArray[0]->m_pDSPWaveform = NULL;
        wfOutArray[1]->m_pDSPWaveform = NULL;
    }

    CheckDSPError(error);

    wfOutArray[0]->SetJavaWaveformData();
	wfOutArray[1]->SetJavaWaveformData();
}