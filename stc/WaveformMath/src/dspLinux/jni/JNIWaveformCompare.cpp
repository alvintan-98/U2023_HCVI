/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::lt(CJNIWaveform& jniWfTwo);
 *
 * Parameters:
 *
 * jniWfTwo	 - the second waveform to compare against this waveform.
 *
 *
 * Description:
 *
 *		Determine if this waveform is everywhere less than the second
 *		waveform.
 *
 * Returns:
 *
 *		true if everywhere less, else false.
 */

bool
CJNIWaveform::lt(CJNIWaveform& jniWfTwo)
{
	BOOLEAN_t bResult = FALSE;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!


    SetWaveformData();  // access to 1st waveform's data...
    jniWfTwo.SetWaveformData();  // access to 2nd waveform's data...

    // Get the result of the 'less than' operation...
    ERRORTYPE error = wf_lt(m_pDSPWaveform,jniWfTwo.m_pDSPWaveform,&bResult);

    jniWfTwo.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return ((bResult == FALSE) ? false : true);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::gt(CJNIWaveform& jniWfTwo);
 *
 * Parameters:
 *
 * jniWfTwo	 - the second waveform to compare against this waveform.
 *
 *
 * Description:
 *
 *		Determine if this waveform is everywhere greater than the second
 *		waveform.
 *
 * Returns:
 *
 *		true if everywhere greater, else false.
 */

bool
CJNIWaveform::gt(CJNIWaveform& jniWfTwo)
{
	BOOLEAN_t bResult = FALSE;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();  // access to 1st waveform's data...

    jniWfTwo.SetWaveformData(); // access to 2nd waveform's data...

    // Get the result of the 'greater than' operation...
    ERRORTYPE error = wf_gt(m_pDSPWaveform,jniWfTwo.m_pDSPWaveform,&bResult);

    jniWfTwo.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return ((bResult == FALSE) ? false : true);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::eq(CJNIWaveform& jniWfTwo, double delta);
 *
 * Parameters:
 *
 * jniWfTwo	 - the second waveform to compare against this waveform.
 * delta	 - tolerance within which points must be to be deemed 'equal'.
 *
 * Description:
 *
 *		Determine if this waveform is everywhere equal to the second
 *		waveform.
 *
 * Returns:
 *
 *		true if everywhere equal, else false.
 */

bool
CJNIWaveform::eq(CJNIWaveform& jniWfTwo, double delta)
{
	BOOLEAN_t bResult = FALSE;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();  // access to 1st waveform's data...

    jniWfTwo.SetWaveformData(); // access to 2nd waveform's data...

    // Get the result of the 'equals' operation...
    ERRORTYPE error = wf_eq(m_pDSPWaveform,jniWfTwo.m_pDSPWaveform,delta,&bResult);

    jniWfTwo.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return ((bResult == FALSE) ? false : true);
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::inEnvelope(CJNIWaveform& jniWfLower, CJNIWaveform& jniWfUpper);
 *
 * Parameters:
 *
 * jniWfLower	- the waveform that indicates the lower bound of the envelope.
 * jniWfUpper	- the waveform that indicates the upper bound of the envelope.
 *
 * Description:
 *
 *		Determine if this waveform is everywhere between a lower and upper
 *		bound waveform in magnitude.
 *
 * Returns:
 *
 *		true if everywhere between lower and upper, else false.
 */

bool
CJNIWaveform::inEnvelope(CJNIWaveform& jniWfLower, CJNIWaveform& jniWfUpper)
{
	BOOLEAN_t bResult = FALSE;

    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();				// access to 1st waveform's data...
    jniWfLower.SetWaveformData();	// access to lower bound waveform's data...
	jniWfUpper.SetWaveformData();	// access to upper bound waveform's data...

    // Get the result of the 'in_envelope' operation...
    ERRORTYPE error = in_envelope(
		jniWfUpper.m_pDSPWaveform,jniWfLower.m_pDSPWaveform,m_pDSPWaveform,&bResult
	);

    jniWfUpper.ReleaseWaveformData();
	jniWfLower.ReleaseWaveformData();
    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    return ((bResult == FALSE) ? false : true);
}

