/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::magMeas(CJNIWaveform* pjniWfFilt, __int32 nCount, __int32* pnBinArray);
 *
 * Parameters:
 *
 * jniWfFilt	- the filter waveform if not NULL.
 * nCount		- the # of bins to do the operation across.
 * pnBinArray	- the array of bin specifications.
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

double*
CJNIWaveform::magMeas(CJNIWaveform* pjniWfFilt, __int32 nCount, __int32* pnBinArray)
{
	double* pdblResult;

	// Create an array of doubles for the output - it consists of an array
	// of shape [2][nCount]...
	if (!(pdblResult = new double[2 * nCount])) {
		throw new CJNIException(m_pJNIEnv,FATAL,E_InsufficientMemory);
	}

	try {

		// NOTE: Entering JNI critical section! Make no JNI calls within it!

		// Access to this waveform's data...
		SetWaveformData();

		// Access to filter waveform...
		if (pjniWfFilt) {
			pjniWfFilt->SetWaveformData();
		}

		// Get the result of the 'less than' operation...
		ERRORTYPE error = mag_meas(
			m_pDSPWaveform,
			(pjniWfFilt) ? pjniWfFilt->m_pDSPWaveform : NULL,
			nCount,
			reinterpret_cast<int*>(pnBinArray),
			&pdblResult[0],
			&pdblResult[nCount]
		);

		if (pjniWfFilt) {
			pjniWfFilt->ReleaseWaveformData();
		}
		ReleaseWaveformData();

		// NOTE: Exiting JNI critical section. Now OK to make JNI calls.

        CheckDSPError(error);
    }
    catch (CJNIException* e) {
		delete [] pdblResult;
		throw e;
	}

	return (pdblResult);
}
