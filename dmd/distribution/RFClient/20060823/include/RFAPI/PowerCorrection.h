
#ifndef PowerCorrection_H
#define PowerCorrection_H

/*======================================================*
 |                                                      |
 | Copyright (C) 2001, Credence Systems Corp.           |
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

/*============================================================*
    Power correction object
    Used in Source correction
            IF Correction
            RF Correction

    It is better to store as an array of objects, versus
    a set of arrays for 2 reasons:
        1. Locality and better caching
        2. If this is used on the G4, it provides a way
           to do automatic byteswapping with compiler directives
           (If we cast into some offset of a record, bytes swapping
            dows not work)
    Adding the attenuation in all object maintains
    correct 8 byte alignment
 *============================================================*/

#include "RFAPI/RFAPILibrary.h"     // This MUST be FIRST include file in headers!
#include "RFAPI/MeasDefs.h"
#include "RFTools/CSTypes.h"

INTERNAL_USE_FILE

BEGIN_OVER_THE_WIRE

class RFAPI_LINKSPEC PowerCorrection
{
public:


    PowerCorrection
    (
    ) :
        m_frequency_Hz         ( 0.0       ),
        m_attenuationOrPower_dB( 0.0f      ),
        m_correction_Linear    ( 1.0f      ),
        m_correctionError      ( 0.0f      ),
        m_padTo8               ( 0xFeedDad )
    {
    }


    PowerCorrection
    (
        CSFloat64 frequency,
        CSFloat32 attenuationOrPower
    ) :
        m_frequency_Hz         ( frequency          ),
        m_attenuationOrPower_dB( attenuationOrPower ),
        m_correction_Linear    ( 1.0f               ),
        m_correctionError      ( 0.0f               ),
        m_padTo8               ( 0xFeedDad          )
    {
    }

/*============================================================*
    operator <
 *============================================================*/
    int operator < (const PowerCorrection& rhs) const;

/*============================================================*
    operator >
 *============================================================*/
    int operator > (const PowerCorrection& rhs) const;

/*============================================================*
    operator ==
 *============================================================*/
    int operator == (const PowerCorrection& rhs) const;

/*============================================================*
    operator =
 *============================================================*/
    PowerCorrection& operator = (const PowerCorrection& rhs);

    CSFloat64   m_frequency_Hz;

	CSFloat32   m_attenuationOrPower_dB;           // RF cal = atten, source = power
    CSFloat32   m_correction_Linear;            // correction factor
    CSFloat32   m_correctionError;              // how close was calibration?
    CSUInt32    m_padTo8;
};

END_OVER_THE_WIRE

/*============================================================================*
    Comparison function for qsort. This returns negative if *this is less
    than rhs, 0 if *this is equal to rhs, and positive if *this is greater
    than rhs.
 *============================================================================*/
int ComparePowerCorrection
(
    const void* lhs, // [in] Really a PowerCorrection*
    const void* rhs  // [in] Really a PowerCorrection*
) ;

#endif
