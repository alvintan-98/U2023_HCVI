
#ifndef RFTDStats_H
#define RFTDStats_H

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

#include "RFAPILibrary.h"     // Place before all other Credence header files!
#include "RFMeasurement.h"

class RFTDStats;
class RFTDStatsData;

/*======================================================================*
    Smart pointer to an RFTDStats
 *======================================================================*/
typedef CSRefPtr<RFTDStats> RFTDStatsPtr;

/*======================================================================*
    This measurement returns statistics on the time domain data acquired 
    by the receiver. As with other time domain measurements, it is 
    recommended that the SetDitherOff() function be called.
 *======================================================================*/
class RFAPI_LINKSPEC RFTDStats : public RFMeasurement
{

public:

/*======================================================================*
    This function returns the average power of the time domain acquisition 
    in dBm.
 *======================================================================*/
    CSFloat32 GetAveragePower_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the peak power of the time domain acquisition 
    in dBm.
 *======================================================================*/
    CSFloat32 GetPeakPower_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the ratio of the peak power to the average 
    power of the time domain acquisition in dB.
 *======================================================================*/
    CSFloat32 GetPeakToAverage_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
   load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] tree to load from
    );

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp                        // [in, out] file to save to
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    RFTDStats
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFTDStats();

/*======================================================================*
	Update the settings (previous = current)
	You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges();

/*======================================================================*
    Process a token in the string interface
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,          // [in] current token
        CSTokenizer& tkz                // [in] tokenizer to load from
    );

/*======================================================================*
    Process a result message
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [modify] tokenizer
        CSUInt32 site                   // [in] site that these results apply to
    );

/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,         // [in] the indent string (by value on purpose)
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for setup code
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const;

/*======================================================================*
	Send the state as a string
 *======================================================================*/
    void ToString
    (
        CSString& string,
        CSBoolean saveChangesOnly=false	// [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFTDStats
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFTDStatsData* m_pData;
};



/*======================================================================*
    Create a RFTDStats measurement

    RFTDStatsPtr pTDStats = CreateRFTDStats("TDStats", pMG);
    pTDStats->AnyRFTDStatsFunction();
 *======================================================================*/
RFTDStatsPtr RFAPI_LINKSPEC CreateRFTDStats
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);

#endif

