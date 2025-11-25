/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 *	double CJNIWaveform::srMeas( int component )
 *
 *  RETURN VALUE
 *    the slew rate.
 *
 *  ARGUMENTS
 *    comp       -- the waveform component to measure.
 *
 *  DESCRIPTION
 *
 *    This primitive calculates and stores (in the location indicated)
 *    the slew rate (maximum rate of change) of the 'comp' component of 'wave'.
 *
 *    The rate of change at a given point is defined as:
 *
 *                       comp(i+1) - comp(i)
 *            rate  =  -----------------------
 *                         wave_size(wave)
 *
 *    The slew rate is stored as a signed double.
 *
 *    In the event that the maximum rate of change is attained at several points,
 *    the sign of the slew_rate will be the sign of the first one encountered.
 */
double CJNIWaveform::srMeas( __int32 component ){
	double retVal;

	SetWaveformData();
	ERRORTYPE error = sr_meas( m_pDSPWaveform, component, &retVal );
	ReleaseWaveformData();

    CheckDSPError(error);

    return retVal;
}