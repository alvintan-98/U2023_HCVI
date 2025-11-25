/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::bestFit(
 *		CJNIWaveform* pjniWfInl, CJNIWaveform* pjniWfDnl, double* pDblArray
 * );
 *
 * Parameters:
 *
 * pjniWfInl - The output integral non-linearity waveform, may be null
 * pjniWfDnl - The output differential non-linearity waveform, may be null
 * pDblArray - The output statistics, may be null
 *
 * Description:
 *
 *		Fit this waveform to a straight line.
 *
 * Returns:
 *
 *		Output integral non-linearity waveform if caller requested it.
 *		Output differential non-linearity waveform if caller requested it.
 *		Operation statistics if caller requested it.
 */

void
CJNIWaveform::bestFit(
	CJNIWaveform* pjniWfInl, CJNIWaveform* pjniWfDnl, double* pDblArray
)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();  // access to 1st waveform's data...

    // Get access to any output non-linearity arrays...
    if (pjniWfInl)
    {
        pjniWfInl->SetWaveformData();
    }
    if (pjniWfDnl)
    {
        pjniWfDnl->SetWaveformData();
    }


    // Do the best fit operation, collecting output results as
    // requested...
    ERRORTYPE error = best_fit(
                              m_pDSPWaveform,
                              ((pjniWfInl) ? pjniWfInl->m_pDSPWaveform : NULL),
                              ((pjniWfDnl) ? pjniWfDnl->m_pDSPWaveform : NULL),
                              ((pDblArray) ? &pDblArray[0] : NULL),
                              ((pDblArray) ? &pDblArray[1] : NULL),
                              ((pDblArray) ? &pDblArray[2] : NULL),
                              ((pDblArray) ? &pDblArray[3] : NULL),
                              ((pDblArray) ? &pDblArray[4] : NULL),
                              ((pDblArray) ? &pDblArray[5] : NULL),
                              ((pDblArray) ? &pDblArray[6] : NULL)
                              );

    if (pjniWfDnl)
    {
        pjniWfDnl->ReleaseWaveformData();
    }
    if (pjniWfInl)
    {
        pjniWfInl->ReleaseWaveformData();
    }

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


/*-----------------------------------------------------------------------------
 * CJNIWaveform::segmentedRamp(
 *		CJNIWaveform& jniWfOut,
 * );
 *
 * Parameters:
 *
 * jniWfOut	 - The output single ramp waveform.
 *
 * Description:
 *
 *		Fit this ramped waveform to a single ramp.
 *
 * Returns:
 *
 *		Output single ramp waveform.
 */

void
CJNIWaveform::segmentedRamp(
	CJNIWaveform& jniWfOut, __int32 nSegs, __int32 nConst, bool bFirstConst,
	__int32 ahilo, __int32 segSize
)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();  // access to input waveform's data...
    jniWfOut.SetWaveformData(); // access to output waveform data...

    // Do segmented ramp operation...
    ERRORTYPE error = segmented_ramp(
                                    m_pDSPWaveform,nSegs,nConst,(BOOLEAN_t) bFirstConst,ahilo,segSize,
                                    jniWfOut.m_pDSPWaveform
                                    );

    jniWfOut.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}
