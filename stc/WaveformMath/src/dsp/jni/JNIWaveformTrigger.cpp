/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

//================================================================================================================================
// Function name	: CJNIWaveform::tdMeas
// Description	    :
// Return type		: void
// Argument         :  __int32 comp1
// Argument         : double trigger1
// Argument         : bool rising1
// Argument         : CJNIWaveform & wfMeas
// Argument         : __int32 comp2
// Argument         : double  trigger2
// Argument         : bool rising2
// Argument         : double* delay <RETURN>
void CJNIWaveform::tdMeas( __int32 comp1, double trigger1, bool rising1, CJNIWaveform & wfMeas,
						   __int32 comp2, double trigger2, bool rising2, double* delay )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	wfMeas.SetWaveformData();

	ERRORTYPE error = td_meas( m_pDSPWaveform, comp1, trigger1, (BOOLEAN_t)rising1, wfMeas.m_pDSPWaveform,
		comp2, trigger2, (BOOLEAN_t)rising2, delay );

	wfMeas.ReleaseWaveformData();
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section
    CheckDSPError(error);
}

//================================================================================================================================
// Function name	: CJNIWaveform::tiMeas
// Description	    :
// Return type		: void
// Argument         :  __int32 comp
// Argument         : double offset
// Argument         : double trigger
// Argument         : bool rising
// Argument         : double* index <RETURN>
void CJNIWaveform::tiMeas( __int32 comp, double offset, double trigger, bool rising, double* index )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	ERRORTYPE error = ti_meas( m_pDSPWaveform, comp, offset, trigger, (BOOLEAN_t)rising, index );
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section
    CheckDSPError(error);
}

//================================================================================================================================
// Function name	: CJNIWaveform::trtfMeas
// Description	    :
// Return type		: void
// Argument         :  __int32 comp
// Argument         : double highTrigger
// Argument         : double lowTrigger
// Argument         : bool rising
// Argument         : double* rfTime <RETURN>
void CJNIWaveform::trtfMeas( __int32 comp, double highTrigger, double lowTrigger, bool rising, double* rfTime )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	ERRORTYPE error = tr_tf_meas( m_pDSPWaveform, comp, highTrigger, lowTrigger, (BOOLEAN_t)rising, rfTime );
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section
    CheckDSPError(error);
}

//================================================================================================================================
// Function name	: CJNIWaveform::tsMeas
// Description	    :
// Return type		: void
// Argument         :  __int32 comp
// Argument         : double trigger
// Argument         : double offset
// Argument         : bool rising
// Argument         : double settleTime
// Argument         : double deltaT
// Argument         : double zone
// Argument         : double delta
// Argument         : double* result <RETURN>
void CJNIWaveform::tsMeas( __int32 comp, double trigger, double offset, bool rising, double settleTime,
						   double deltaT, double zone, double delta, double* result )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	ERRORTYPE error = ts_meas( m_pDSPWaveform, comp, trigger, offset, (BOOLEAN_t)rising, settleTime,
		deltaT, zone, delta, result );
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section
    CheckDSPError(error);
}

//================================================================================================================================
// Function name	: CJNIWaveform::twMeas
// Description	    :
// Return type		: void
// Argument         :  __int32 comp
// Argument         : double trigger1
// Argument         : bool rising1
// Argument         : double trigger2
// Argument         : bool rising2
// Argument         : double* width <RETURN>
void CJNIWaveform::twMeas( __int32 comp, double trigger1, bool rising1, double trigger2, bool rising2,
						   double* width )
{
	//NOTE: entering JNI critical section

	SetWaveformData();
	ERRORTYPE error = tw_meas( m_pDSPWaveform, comp, trigger1, (BOOLEAN_t)rising1, trigger2,
		(BOOLEAN_t)rising2, width );
	ReleaseWaveformData();

	//NOTE: leaving JNI critical section

    CheckDSPError(error);
}
