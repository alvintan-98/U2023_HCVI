/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

/*-----------------------------------------------------------------------------
 * CJNIWaveform::paralleltoSerial( __int32 wfCount, CJNIWaveform** parallel, __int32 frame,
 *	bool lsbFirst, __int32 position, __int32 waveformType, char* name )
 *
 *	RETURNS
 *    The serial waveform generated from the parallel ones
 *
 *  ARGUMENTS
 *    wfCount    -- the number of waveforms to convert
 *    parallel     -- this specifies the array of input waveforms to use.
 *    frame       -- the number of parallel bits per word in the input data
 *                   stream.
 *    lsbFirst   -- if TRUE, the LSB of the parallel input data is the first
 *                   bit of the serial output data, if FALSE, the MSB is first.
 *    position    -- which bit position to use in the output waveform.
 *    waveformType     -- the type of waveforms to create, RLONG or RRECT.
 *    name     -- the base name for the output waveforms.
 *
 *  DESCRIPTION
 *
 *    This primitive converts data in the specified RLONG waveform into a
 *    series of single bit words in the output waveform.
 *
 *    Wf_count specifies the number of waveforms in the array parallel
 *    waveforms (parallel).
 *
 *    Par_wfs is the array of pointers to the waveforms containing the
 *    parallel data.  All waveforms must be of type RLONG and must be the
 *    same size.
 *
 *    For a discussion of the remaining parameters and a description of the
 *    algorithm used, see the description of par_cp_to_ser_wf above.
 *
 *  DIAGNOSTICS
 *
 *    an exception is generated if:
 *      - wf_count is less than one
 *      - any input waveform is not of type RLONG
 *      - the sizes of all the input waveforms are not the same
 *      - frame is less than one or greater than 32
 *      - position is less than or equal to zero or greater than 0xFFFFF
 *      - the number of bits set in position is not equal to wf_count
 *		- wf_type is not RLONG or RRECT
 *      - the output waveform can not be created
 */

void CJNIWaveform::paralleltoSerial( __int32 wfCount, CJNIWaveform** parallel, __int32 frame,
	bool lsbFirst, __int32 position, __int32 wfType, char* name )
{
	WAVEFORM** par = new WAVEFORM*[ wfCount ];
	for( int i = 0; i < wfCount; i++ ) {
		parallel[i]->SetWaveformData();

		par[i] = parallel[i]->m_pDSPWaveform;
	}

	ERRORTYPE error = par_wf_to_ser_wf( wfCount, par, frame, (BOOLEAN_t)(lsbFirst != 0),
		position, wfType, name, &m_pDSPWaveform );

	//	Free up our resources
	delete[] par;

	for( int j = wfCount - 1; j >= 0; j-- ) {
		parallel[j]->ReleaseWaveformData();
	}

    if (WARN < error)
    {
        m_pDSPWaveform = NULL;
    }

    //	Check if we need to throw an exception
    CheckDSPError(error);

    //	Set the java waveform object to be returned
	SetJavaWaveformData();
}

/*-----------------------------------------------------------------------------
 *	void CJNIWaveform::serialToParallelNew( __int32 numSamples, __int32 frame, bool lsbFirst,
 *		__int32 position, __int32 wfCount, __int32 wfType, char* name, CJNIWaveform* parallel )
 *
 *  RETURN VALUE
 *    None.
 *
 *  ARGUMENTS
 *    numSamples -- the number of elements in the serial data input stream
 *                   to convert.
 *    frame       -- the number of parallel bits in the output waveform.
 *    lsbFirst   -- if TRUE, the first bit of serial data is the lsb of
 *                   parallel data, if FALSE first bit is msb.
 *    position    -- which bit position or positions in ser_data to convert.
 *    wfCount    -- The number of waveforms to be created, must match
 *                   number of bits set in position.
 *    wfType     -- the type of waveforms to create, RLONG or RRECT.
 *    name     -- the base name for the output waveforms.
 *    parallel      -- pointer to an array of waveform pointers for the results.
 *
 *  DESCRIPTION
 *
 *    This routine converts serial data from the serial data input stream
 *    into one or more parallel waveforms.
 *
 *    For a discussion of the remaining parameters and a description of the
 *    algorithm used, see the description of ser_cp_to_par_wf below.
 */
void CJNIWaveform::serialToParallelNew( __int32 numSamples, __int32 frame, bool lsbFirst,
	__int32 position, __int32 wfCount, __int32 wfType, char* name, CJNIWaveform** parallel )
{
	//	Used for return from the dsp function
	WAVEFORM** parallelOut = new WAVEFORM*[ wfCount ];

	//	Do the DSP function
	SetWaveformData();
	ERRORTYPE error = ser_wf_to_par_wf( m_pDSPWaveform, numSamples, frame, (BOOLEAN_t)lsbFirst, position,
		wfCount, wfType, name, parallelOut );
	ReleaseWaveformData();

	//	Set the Java Waveforms ready to be used
	for( int j = 0; j < wfCount; j++ ) {
        parallel[j]->m_pDSPWaveform = parallelOut[j];
		parallel[j]->SetJavaWaveformData();
	}

    //	Free up resources
	delete[] parallelOut;

    CheckDSPError(error);
}