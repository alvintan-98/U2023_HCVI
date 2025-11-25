/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"

void
CJNIWaveform::Decode(__int32 nConv, __int32 nOptArgs, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
	JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_decode(m_pDSPWaveform, nConv, JNIWaveformOut.m_pDSPWaveform,
                                nOptArgs);

    ReleaseWaveformData();
	JNIWaveformOut.ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}


void
CJNIWaveform::Encode(__int32 nConv, __int32 nOptArg, CJNIWaveform& JNIWaveformOut)
{
    // NOTE: Entering JNI critical section! Make no JNI calls within it!

    SetWaveformData();
	JNIWaveformOut.SetWaveformData();

    ERRORTYPE error = wf_encode(m_pDSPWaveform, nConv, JNIWaveformOut.m_pDSPWaveform,
                                nOptArg);

    ReleaseWaveformData();
	JNIWaveformOut.ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);
}

