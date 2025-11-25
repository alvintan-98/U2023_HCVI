
/*======================================================================*
 |                                                                      |
 | Copyright (C) 2002, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

/*======================================================================*
 | Revision history
 |
 | $Log: CSCorrectionInl.h $
 | Revision 1.4  2005/05/04 20:49:36Z  dmarshal
 | added some checks to handle lookups in uninitialized structures.
 | Didn't change any of the speed critical code.
 | Revision 1.3  2004/05/19 17:55:29Z  dhewett
 | Renamed xxxIndeces to xxxIndices
 | (Reviewed by MDR)
 | Revision 1.2  2003/11/14 18:37:47Z  dmarshal
 | 1) for performance, I broke out each of the permutations of corrections
 |    there can be (gain only with real data, gain only with complex data, etc)
 |    so that there are no IFs in the tight loops.  Changed CorrectFD to check
 |    the flags and call the appropriate one of these functions.
 | 2) added functions to get the phase in radians (hope to go to radians as
 |    an internal representation at a later date).
 | 3) fixed two memory leaks in load and load from tokenizer.
 | Revision 1.1  2003/06/19 14:06:06Z  dmarshal
 | Initial revision
 |
 *======================================================================*/



/*======================================================================*
    This gets array Indices for use in interpolation and extrapolation.
    This returns index and upperIndex guaranteed to be within the bounds
    of the array.
    Offset returned is the proportion of distance from index to upperindex
    and is bounded 0..1
    This is an inline function for speed.
 *======================================================================*/
void GetIndices
(
    CSFloat64  freq_Hz,    // [in] frequency for which the Indices are desired
    CSUInt32&  index,      // [out] array index of element below or equal to the freq
    CSUInt32&  upperIndex, // [out] array index of element above or equal to the freq
    CSFloat32& offset      // [out] proportion of distance from index to upperIndex
) const
{

// find the index into the correction array
    if (m_deltaCorrectionFreq == 0)
    {
        index = 0;
        upperIndex = 0;
        offset = 0;
        return;
    }

    CSFloat64 fIndex = (freq_Hz - m_firstCorrectionFreq) / m_deltaCorrectionFreq;

// this extrapolates the first and last correction points
    if (fIndex < 0)
    {
    // freq is below our correction arrays.
    // use the first correction array element
        index = 0;
        upperIndex = 0;
        offset = 0;
        return;
    }
    else if (fIndex >= m_numCorrectionFreqsMinusOne)
    {
    // freq is above or at correction array max freq.
    // use last correction array element.
        index = m_numCorrectionFreqsMinusOne;
        upperIndex = index;
        offset = 0;
        return;
    }
    else
    {
        index = (CSUInt32) fIndex; // truncates
        offset = (CSFloat32) (fIndex-index);
        upperIndex = index + 1;
    }

// upperIndex may be equal to m_numCorrectionFreqs now.
// That's okay;
// We intentionally duplicate the last element in the array and the array actually
// holds m_numCorrectionFreqs + 1 elements
// so that upperIndex can be m_numCorrectionFreqs and we don't have to waste time
// bounds-checking it.

} // GetIndices



/*======================================================================*
    This gets array Indices for use in interpolation (NOT extrapolation).
    This returns index and upperIndex NOT guaranteed to be within the bounds
    of the array.
    Offset returned is the proportion of distance from index to upperindex
    and is NOT bounded 0..1
    This is an inline function for speed.
 *======================================================================*/
void GetIndicesNoChecks
(
    CSFloat64  freq_Hz,    // [in] frequency for which the Indices are desired
    CSUInt32&  index,      // [out] array index of element below or equal to the freq
    CSUInt32&  upperIndex, // [out] array index of element above or equal to the freq
    CSFloat32& offset      // [out] proportion of distance from index to upperIndex
) const
{

// find the index into the correction array

    CSFloat64 fIndex = (freq_Hz - m_firstCorrectionFreq) / m_deltaCorrectionFreq;

    index = (CSUInt32) fIndex; // truncates
    offset = (CSFloat32) (fIndex-index);
    upperIndex = index + 1;
} // GetIndicesNoChecks



/*======================================================================*
    This gets a gain value interpolated and extrapolated.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetGain
(
    CSFloat64  freq_Hz // [in] frequency for which the gain value is desired
) const
{
    CSUInt32  index;
    CSUInt32  upperIndex;
    CSFloat32 offset;

    if (!m_numCorrectionFreqs)
    {
        return 1;
    }
    GetIndices(freq_Hz, index, upperIndex, offset);
    return GetGainNoChecks(index, upperIndex, offset);
} // GetGain



/*======================================================================*
    This gets a gain value interpolated (NOT extrapolated).
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetGainNoChecks
(
    CSFloat64  freq_Hz // [in] frequency for which the gain value is desired
) const
{
    CSUInt32  index;
    CSUInt32  upperIndex;
    CSFloat32 offset;

    GetIndicesNoChecks(freq_Hz, index, upperIndex, offset);
    return GetGainNoChecks(index, upperIndex, offset);
} // GetGainNoChecks



/*======================================================================*
    This gets a gain value interpolated (NOT extrapolated).
    It is your responsibility to bounds check the index, upperIndex, and offset.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetGainNoChecks
(
    CSUInt32  index,
    CSUInt32  upperIndex,
    CSFloat32 offset
) const
{
    return (m_pGainCorrection[index]*(1.0f-offset)
          + m_pGainCorrection[upperIndex]*offset);
} // GetGainNoChecks



/*======================================================================*
    This gets a phase degrees value interpolated and extrapolated.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseD
(
    CSFloat64  freq_Hz // [in] frequency for which the phase degrees value is desired
) const
{
    CSUInt32  index;
    CSUInt32  upperIndex;
    CSFloat32 offset;

    if (!m_numCorrectionFreqs)
    {
        return 0;
    }
    GetIndices(freq_Hz, index, upperIndex, offset);
    return GetPhaseDExtrapolated(freq_Hz, index, upperIndex, offset);
} // GetPhaseD



/*======================================================================*
    This gets a phase radians value interpolated and extrapolated.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseRad
(
    CSFloat64  freq_Hz // [in] frequency for which the phase degrees value is desired
) const
{
    return (CSFloat32)(GetPhaseD(freq_Hz) * CSDefs::DEG_TO_RAD);
} // GetPhaseRad



/*======================================================================*
    This gets a phase degrees value interpolated (NOT extrapolated).
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseDNoChecks
(
    CSFloat64  freq_Hz // [in] frequency for which the phase degrees value is desired
) const
{
    CSUInt32  index;
    CSUInt32  upperIndex;
    CSFloat32 offset;

    GetIndicesNoChecks(freq_Hz, index, upperIndex, offset);
    return GetPhaseDNoChecks(index, upperIndex, offset);
} // GetPhaseDNoChecks



/*======================================================================*
    This gets a phase radians value interpolated (NOT extrapolated).
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseRadNoChecks
(
    CSFloat64  freq_Hz // [in] frequency for which the phase degrees value is desired
) const
{
    return (CSFloat32)(GetPhaseDNoChecks(freq_Hz) * CSDefs::DEG_TO_RAD);
} // GetPhaseRadNoChecks



/*======================================================================*
    This gets a phase degrees value interpolated (NOT extrapolated).
    It is your responsibility to bounds check the index, upperIndex, and offset.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseDNoChecks
(
    CSUInt32  index,
    CSUInt32  upperIndex,
    CSFloat32 offset
) const
{
    return m_pPhaseCorrection[index]*(1.0f-offset)
         + m_pPhaseCorrection[upperIndex]*offset;
} // GetPhaseDNoChecks



/*======================================================================*
    This gets a phase radians value interpolated (NOT extrapolated).
    It is your responsibility to bounds check the index, upperIndex, and offset.
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseRadNoChecks
(
    CSUInt32  index,
    CSUInt32  upperIndex,
    CSFloat32 offset
) const
{
    return (CSFloat32)(GetPhaseDNoChecks(index, upperIndex, offset) * CSDefs::DEG_TO_RAD);
} // GetPhaseRadNoChecks



/*======================================================================*
    This gets a phase degrees value by extrapolation.
    It checks to see if index == upperIndex, and if so then extrapolation
    is required.  It then extrapolates and returns a phase in degrees.
    It is your responsibility to bounds check the index, upperIndex, and offset
    to ensure they lie within the array bounds
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseDExtrapolated
(
    CSFloat64  freq_Hz, // [in] frequency for which the phase degrees value is desired
    CSUInt32   index,
    CSUInt32   upperIndex,
    CSFloat32  offset
) const
{
// WARNING:
// WARNING:
// WARNING:
// WARNING:
// WARNING:  if the phase wraps in between correction array points,
//           linear interpolation will fail miserably!!!!

    if (!m_numCorrectionFreqs)
    {
        return 0;
    }
    CSFloat32 correctionAngle = GetPhaseDNoChecks
                                (
                                    index,
                                    upperIndex,
                                    offset
                                );

// extrapolating phase means continuing the previous SLOPE per
// unit frequency change.  This ensures constant group delay.

    if (index == upperIndex)
    {
    // we're extrapolating
        if (index == 0)
        {
        // we're on the low end of frequencies
            correctionAngle += (CSFloat32)((freq_Hz - m_firstCorrectionFreq)
                               * m_lowEndPhaseSlopeDegPerHz);
        }
        else
        {
        // we're on the high end of frequencies
            correctionAngle += (CSFloat32)((freq_Hz - m_lastCorrectionFreq)
                               * m_highEndPhaseSlopeDegPerHz);
        }
    }
    return correctionAngle;
} // GetPhaseDExtrapolated



/*======================================================================*
    This gets a phase radians value by extrapolation.
    It checks to see if index == upperIndex, and if so then extrapolation
    is required.  It then extrapolates and returns a phase in degrees.
    It is your responsibility to bounds check the index, upperIndex, and offset
    to ensure they lie within the array bounds
    This is an inline function for speed.
 *======================================================================*/
CSFloat32 GetPhaseRadExtrapolated
(
    CSFloat64  freq_Hz, // [in] frequency for which the phase degrees value is desired
    CSUInt32   index,
    CSUInt32   upperIndex,
    CSFloat32  offset
) const
{
    return (CSFloat32)(GetPhaseDExtrapolated(freq_Hz, index, upperIndex, offset)
                     * CSDefs::DEG_TO_RAD);
} // GetPhaseRadExtrapolated




