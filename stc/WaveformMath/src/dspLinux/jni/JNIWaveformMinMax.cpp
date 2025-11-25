/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <stdlib.h>
#include <malloc.h>
#include "JNIWaveform.h"

static const int    NUM_LOCATIONS = 2;

/*-----------------------------------------------------------------------------
 * CJNIWaveform::MinMaxIdxMeas(__int32 nComponent, __int32 nStart, __int32 nStop,
 *                             double* pdaValues, __int32* piaLocations)
 *
 * Parameters:
 *
 *  nComponent - the waveform component to measure.
 *  nStart - the search start index..
 *  nStop - the search ending index.
 *  pdaValues - array to store the smallest and largest values of the Java
 *              waveform associated with this JNI waveform.
 *  piaLocations - array to store the first index where the smallest value
 *                 occurs and the first index where the largest value occurs.
 *
 * Description:
 *
 *  Call the DSP utility library to perform a min/max statistical analysis
 *  within a range of indices on the waveform in whose context this methods is
 *  called.
 */

void
CJNIWaveform::MinMaxIdxMeas(__int32 nComponent, __int32 nStart, __int32 nStop,
                            double* pdaValues, __int32* piaLocations)
{
    int     naLocations[NUM_LOCATIONS] = { 0 };

    ERRORTYPE   error = NOERROR;

    // NOTE: Entering a JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    error = min_max_idx_meas(m_pDSPWaveform, nComponent, nStart, nStop,
                             &pdaValues[0], &pdaValues[1],
                             &naLocations[0], &naLocations[1]);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    // Store the int values returned from the DSP library into an __int32 array.
    // These data types have different sizes, so this is important.
    for (int i = 0; i < NUM_LOCATIONS; i++)
    {
        piaLocations[i] = naLocations[i];
    }
}

/*-----------------------------------------------------------------------------
 * CJNIWaveform::MinMaxMeas(jint jintComponent, jdoubleArray jdaValues,
 *                          jintArray jiaLocations)
 *
 * Parameters:
 *
 *  nComponent - the waveform component to measure.
 *  pdaValues - array to store the smallest and largest values of the Java
 *              waveform associated with this JNI waveform.
 *  piaLocations - array to store the first index where the smallest value
 *                 occurs and the first index where the largest value occurs.
 *
 * Description:
 *
 *  Call the DSP utility library to perform a min/max statistical analysis
 *  on the waveform in whose context this method is called.
 *
 * Return values:
 *
 *  There are no return values from this function.
 *
 *  When this function returns there may be a pending JNI exception or a
 *  DSP exception should there be an error from the DSP utility library.
 */

void
CJNIWaveform::MinMaxMeas(__int32 nComponent, double* pdaValues, __int32* piaLocations)
{
    int     naLocations[NUM_LOCATIONS] = { 0 };

    ERRORTYPE   error = NOERROR;

    // NOTE: Entering a JNI critical section! Make no JNI calls within it!

    SetWaveformData();

    error = min_max_meas(m_pDSPWaveform, nComponent, &pdaValues[0], &pdaValues[1],
                         &naLocations[0], &naLocations[1]);

    ReleaseWaveformData();

    // NOTE: Exiting JNI critical section. Now OK to make JNI calls.

    CheckDSPError(error);

    // Store the int values returned from the DSP library into an __int32 array.
    // These data types have different sizes, so this is important.
    for (int i = 0; i < NUM_LOCATIONS; i++)
    {
        piaLocations[i] = naLocations[i];
    }
}

