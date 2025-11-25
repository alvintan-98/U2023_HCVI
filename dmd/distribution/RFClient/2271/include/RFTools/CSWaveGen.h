
#ifndef CSWaveGen_H
#define CSWaveGen_H

/*======================================================*
 |                                                      |
 | Copyright (C) 2002, Credence Systems Corp.           |
 | 7899 Lexington Drive, Suite 201                      |
 | Colorado Springs, CO 80920                           |
 |                                                      |
 | All rights reserved.                                 |
 | The source code contained in this file is a          |
 | proprietary trade secret of Credence Systems Corp.   |
 | No part of this program may be copied,               |
 | transmitted, or duplicated by any means without      |
 | prior written approval of Credence Systems Corp.     |
 |                                                      |
 *======================================================*/

 /*=======================================================*
  | Purpose:
  |
  |-------------------------------------------------------
  | Revision history
  |
  | $Log: CSWaveGen.h $
  | Revision 1.14  2004/04/30 18:24:22Z  mrichard
  | Added INTERNAL_USE_FILE keyword.  Reviewed by DFH.
  | Revision 1.13  2003/07/04 22:08:45Z  gwalschl
  | Updated to allow per project linking specifications.
  | Revision 1.11  2003/06/14 01:40:45Z  gwalschl
  | Changes required for multi-platform and multiple linkage.
  | Revision 1.8  2003/05/30 19:05:01Z  dmarshal
  | changed interface to iq cal generation function so that
  | it can scale I, scale Q, and delay phase of Q.
  | Also changed the looping structure so that this function can
  | be used down on the TI processor on the IQ board.
  | Revision 1.7  2003/05/29 23:35:47Z  dmarshal
  | changed the iq cal call to static.
  | Revision 1.6  2003/05/29 23:29:35Z  dmarshal
  | added a function to generate an iq cal waveform which is a full magnitude
  | sine wave on I, a transition, a full waveform on Q, and a transition.
  | Revision 1.5  2003/03/10 21:18:01Z  dmarshal
  | this change reviewed by Girard.
  | Added a parameter to the sine wave generation and calculation
  | routines which allow us to restrict them to an even number
  | of samples.  This was done to support the 30 mhz awg board.
  | The parameters default to acting the way they always have,
  | allowing an odd number of samples.
  | Revision 1.4  2002/12/12 21:00:15Z  dmarshal
  | 1) made a new function which is identical to FindGlitchless...
  |    except it has a check for the period exceeding the max samples.
  |    It returns -1 if so.
  | 2) made FindGlitchless... call this new function and if it gets a -1
  |    then it returns 0 which is what it would have in this scenario.
  | Revision 1.3  2002/11/22 16:43:55Z  dhewett
  | Fixed include file paths
  | Revision 1.2  2002/09/16 17:11:54Z  dhewett
  |
  *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"



const CSUInt32 CSWaveGen_IqCal_Negative_DC = 0x7fffffff; // 2000 GHz
const float IQ_CAL_WAVE_LENGTH_SEC = (float)12e-3; // 12 milliseconds
const float MULTITONE_WAVE_LENGTH_SEC = (float)1e-3; // 1 millisecond

INTERNAL_USE_FILE

class RFTOOLS_LINKSPEC CSWaveGen
{

public:

/*============================================================*
    Compute the number of points to make a glitchless sine wave
    Returns: number of points you should make the sine wave
 *============================================================*/
    static int FindGlitchlessSineWavePoints
    (
        CSFloat64 sine_freq,            // [in] frequency of the sine wave
        CSFloat64 allowable_error,      // [in] tolerance of the glitch
        CSFloat64 sample_rate,          // [in] sample rate of the wave
        CSInt32 max_num_samples,        // [in] max that you want to see
        CSBoolean mustBeEvenNumPoints = false // [in] request to make even # points
    );



/*============================================================*
    Compute the number of points to make a glitchless sine wave
    Returns: number of points you should make the sine wave
    If it returns -1 then less than one period can fit in memory.
 *============================================================*/
    static int FindGlitchlessSineWavePointsWithError
    (
        CSFloat64 sine_freq,            // [in] frequency of the sine wave
        CSFloat64 allowable_error,      // [in] tolerance of the glitch
        CSFloat64 sample_rate,          // [in] sample rate of the wave
        CSInt32   max_num_samples,      // [in] max that you want to see
        CSBoolean mustBeEvenNumPoints = false // [in] request to make even # points
    );

/*============================================================*
    Generate a sinewave
 *============================================================*/
    static void GenerateSineWave
    (
        CSFloat64  frequency_Hz,         // [in] frequency
        CSFloat32  phase_deg,            // [in] phase (deg)
        CSFloat32  offset,               // [in] offset
        CSFloat32  magnitude,            // [in] magnitude
        CSFloat64  sampleRate_Hz,        // [in] sample rate (Hz)
        CSUInt32   nPoints,              // [in] number of points
        CSFloat32* pBuffer               // [out] point to buffer for wave
    );



/*============================================================*
    Generate an iq calibration waveform
    This is a 12 millisecond long waveform which
    has I at full amplitude for 4 milliseconds,
    2 milliseconds of transition,
    4 milliseconds of Q at full amplitude,
    and 2 milliseconds of transition.

    numPoints is the number of points in the array (which must be enough
    to hold 12 milliseconds worth of points at sampleRate).

    if you set multipleOfKhz to CSWaveGen_IqCal_Negative_DC then it will
    do DC with -1 rather than +1.

    This returns zero if there was an error.
    This returns the number of samples in 12 milliseconds if successful.
 *============================================================*/
    static CSUInt32 GenerateIqCalWaveform
    (
        CSUInt32 multipleOfKhz, // 0 for dc, 1 for 1khz, 2 for 2khz, etc
        CSUInt32 numPoints,
        CSUInt32 sampleRate,
        CSFloat32 iScaleFactor,
        CSFloat32 qScaleFactor,
        CSFloat32 qPhaseDegrees,
        CSFloat32* iArray,
        CSFloat32* qArray
    );

    static CSUInt32 GenerateMultitoneWaveform
    (
        int doDC, // zero if not used, negative if negative desired
        int doQ, // zero for no Q, positive for sin, negative for cos
        CSUInt32 bonusKhz, // zero if not used
        CSUInt32 startKhz,
        CSUInt32 deltaKhz,
        CSUInt32 numFreqs, // not including bonusKhz
        CSUInt32 sampleRate,
        CSUInt32 nArrayElements,
        CSFloat32* iArray,
        CSFloat32* qArray
    );

};

#endif   // ifndef CSWaveGen_H

