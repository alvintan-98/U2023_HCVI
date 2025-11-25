
#ifndef ExtMeasurement_H
#define ExtMeasurement_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2006, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 104                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSReferenced.h"
#include "RFTools/CSRefPtr.h"

// basic typedefs

class ExtMeasurement;
typedef CSRefPtr<ExtMeasurement> ExtMeasPtr;


class RFAPI_LINKSPEC ExtMeasurement : public CSReferenced
{

public:

/*======================================================================*
    This just returns the number of samples the user gave us.
 *======================================================================*/
    CSUInt32 GetAcquisitionLength() const;

/*======================================================================*
    This just returns the sample rate the user gave us.
 *======================================================================*/
    CSFloat64 GetSampleRate();

/*======================================================================*
    Should we copy the data to a different buffer?
    Should we perform in-place FFTs?
 *======================================================================*/
    void SetTimeDomain
    (
        CSUInt32 nSamples,    // [in] number of samples
        CSFloat64 sampleRate,
        const CSFloat32* realTimeDomainData
    );

/*======================================================================*
    Should we copy the data to a different buffer?
    Should we perform in-place FFTs?
 *======================================================================*/
    void SetTimeDomain
    (
        CSUInt32 nSamples,    // [in] number of samples
        CSFloat64 sampleRate,
        const CSFloat32* iTtimeDomainData,
        const CSFloat32* qTimeDomainQData
    );


protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    ExtMeasurement();

/*======================================================================*
    Destructor
 *======================================================================*/
    ~ExtMeasurement();

// measurement info

    CSBoolean           m_enabled;

    CSFloat32* m_realData;
    CSFloat32* m_iData;
    CSFloat32* m_qData;
    CSBoolean m_isDataReal;
    CSUInt32 m_nSamples;
    CSUInt32 m_realAllocatedLength;
    CSUInt32 m_complexAllocatedLength;
    CSFloat64 m_sampleRate;

};




#endif // ifndef ExtMeasurement_H
