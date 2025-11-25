
#ifndef CSDSP_H
#define CSDSP_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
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

#include "RFToolsLibrary.h"
#include "CSTypes.h"

INTERNAL_USE_FILE

/*======================================================================*
    Class CSDSP
    Static DSP functions
 *======================================================================*/
class RFTOOLS_LINKSPEC CSDSP
{

public:

/*============================================================*
    Modulate the waveform
    This converts from I&Q to magnitude data centered
    at the specified frequency
    This will write the results into the user provided buffer
 *============================================================*/
static void CSDSP::Modulate
(
    CSFloat64 carrierFrequency,     // [in] carrier frequency for modulation
    CSFloat64 sampleRate,           // [in] sample rate of the input and out data
    CSUInt32 nPoints,               // [in] number of points in the input/output vectors
    const CSFloat32* pI,            // [in] pointer to the I data
    const CSFloat32* pQ,            // [in] pointer to the Q data
    CSFloat32* pModulated           // [out] pointer to modulated data
);


};


#endif
