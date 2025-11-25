
#ifndef BBTDStats_H
#define BBTDStats_H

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
#include "BBMeasurement.h"

class BBTDStats;
class BBTDStatsData;

/*======================================================================*
    Smart pointer to an BBTDStats
 *======================================================================*/
typedef CSRefPtr<BBTDStats> BBTDStatsPtr;

/*======================================================================*
    This measurement returns statistics on the time domain data acquired 
    by the receiver.
 *======================================================================*/
class RFAPI_LINKSPEC BBTDStats : public BBMeasurement
{

public:

/*======================================================================*
    This function returns the average voltage of the time domain 
    acquisition.  This is equivalent to DC offset.
 *======================================================================*/
    CSFloat32 GetAverageVoltage
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the highest voltage in the time domain 
    acquisition.
 *======================================================================*/
    CSFloat32 GetMaxVoltage
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the lowest voltage in the time domain 
    acquisition.
 *======================================================================*/
    CSFloat32 GetMinVoltage
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the ratio between the peak voltage and the 
    average voltage in the time domain acquisition.
 *======================================================================*/
    CSFloat32 GetPeakToAverage_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns difference between the highest voltage in the 
    acquired data and the lowest value in the acquired data.
 *======================================================================*/
    CSFloat32 GetPeakToPeak_Volts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    load from a datatree
    throws CSStatus*
    These are not virtual on purpose, since they will not
    be accessed, except from inherting routines
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] datatree to load from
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
    BBTDStats
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBTDStats();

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
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientBBTDStats
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    BBTDStatsData* m_pData;
};



/*======================================================================*
    Create a BBTDStats measurement

    BBTDStatsPtr pTDStats = CreateBBTDStats("BBTDStats", pMG);
    pTDStats->AnyBBTDStatsFunction();
 *======================================================================*/
BBTDStatsPtr RFAPI_LINKSPEC CreateBBTDStats
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

