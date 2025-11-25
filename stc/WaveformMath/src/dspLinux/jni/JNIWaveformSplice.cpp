/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::splice( CJNIWaveform & wfToSpliceWith, CJNIWaveform & wfOut )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    in1  -- pointer to first input RRECT waveform.
 *    in2  -- pointer to second input RRECT waveform.
 *    out  -- pointer to target CRECT or POLAR waveform.
 *
 *  DESCRIPTION
 *
 *    Two RRECT waveforms 'in1' and 'in2' are 'spliced' together by storing
 *        the VALUEs of their elements in corresponding two components of 'out'.
 *
 *    The waveforms 'in1' and 'in2' must be the same length, and 'out' at least as int .
 *    If 'out' is int er, its subsequent data values remain unchanged.
 *    The same waveform may be used for 'in1' and 'in2', but not for 'out'.
 *
 *    Scale and offset of 'out' are copied from 'in1', which must match 'in2'.
 *    Horizontal units of 'out' are copied from 'in1', which should match 'in2'.
 *    In the RRECT to CRECT case,
 *        Vertical units of 'out' are copied from 'in1', which should match 'in2'.
 *        Phase units of 'out' are not changed.
 *    In the RRECT to POLAR case,
 *        Vertical units of 'out' are copied from 'in1'.
 *        Phase units of 'out' are copied from the vertical units of 'in2'
 *        (but see bug reported below)
 */
void CJNIWaveform::splice( CJNIWaveform & wfToSpliceWith, CJNIWaveform & wfOut ){
	SetWaveformData();
	wfToSpliceWith.SetWaveformData();
	wfOut.SetWaveformData();

	ERRORTYPE error = wf_splice( m_pDSPWaveform, wfToSpliceWith.m_pDSPWaveform, wfOut.m_pDSPWaveform );

	ReleaseWaveformData();
	wfToSpliceWith.ReleaseWaveformData();
	wfOut.ReleaseWaveformData();

    CheckDSPError(error);
}