
#ifndef RFPower_H
#define RFPower_H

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

class RFPower;
class RFPowerData;

/*======================================================================*
    Smart pointer to an RFPower
 *======================================================================*/
typedef CSRefPtr<RFPower> RFPowerPtr;

/*======================================================================*
    The RFPower measurement measures power at a specific frequency or in 
    a given band. Multiple frequencies and bands can be measured in the 
    same measurement, but all measurements must occur within the 
    system's 20 MHz IF band.
 *======================================================================*/
class RFAPI_LINKSPEC RFPower : public RFMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: returns the i'th bandwidth (zero based)
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth
    (
        CSUInt32 index=0                // [in] index of BW to retrieve
    ) const;

/*======================================================================*
    Returns: returns the i'th frequency (zero based)
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency
    (
        CSUInt32 index=0                // [in] index of BW to retrieve
    ) const;

/*======================================================================*
    Returns: The maximum number of bands that can be set.  This is in
    the string API only, so it is set to internal use until we converge
    to one API.
 *======================================================================*/
    CSUInt32 GetMaxBands();

/*======================================================================*
    Returns: the the number of bands requested
    This is the number of elements in GetMeasurementBandwidth()
    or GetMeasurementFrequency()
 *======================================================================*/
    CSUInt32 GetNBandsRequested() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of power results available from 
    performing the measurement.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns one of the powers measured by the RFPower 
    measurement in dBm. When you set up the measurement, you specify one 
    or more measurement frequencies. The index argument to this function 
    specifies which of those frequencies you want the answer for. If you 
    don't specify an index, it defaults to 0, which indicates the power 
    for the first frequency specified.
 *======================================================================*/
    CSFloat32 GetPower_dBm
    (
        CSUInt32 index=0,               // [in] index of the power result to return
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns one of the powers measured by the RFPower 
    measurement in Watts. When you set up the measurement, you specify 
    one or more measurement frequencies. The index argument to this 
    function specifies which of those frequencies you want the answer 
    for. If you don't specify an index, it defaults to 0, which 
    indicates the power for the first frequency specified.
 *======================================================================*/
    CSFloat32 GetPower_Watts
    (
        CSUInt32 index=0,               // [in] index of the power result to return
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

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

/*======================================================================*
    This function sets the measurement frequencies and bandwidths to the 
    given values. The number of results available after the measurement 
    runs will be equal to the number of bands specified by this function. 
    If any bandwidth is set to zero, then the power at the exact 
    frequency will be calculated, otherwise the power in the specifed 
    band will be calculated. The band will be centered about the 
    specified frequency. If no bandwidth array is specified, all 
    bandwidths will default to zero.
 *======================================================================*/
    void SetMeasurementBands
    (
        CSUInt32 nBands,                // [in] number of bands specified
        const CSFloat64* pFrequency_Hz, // [in] measurement frequency (Hz)
        const CSFloat64* pBandwidth_Hz=0 // [in] bandwidth (Hz)
    );

/*======================================================================*
    This function sets the measurement frequency and bandwidth to the 
    given values and sets the number of bands to 1. Therefore, there 
    will only be one result available if this function is used. If the 
    bandwidth is set to zero, then the power at the exact frequency will 
    be calculated, otherwise the power in the specifed band will be 
    calculated. The band will be centered about the specified frequency. 
    If no bandwidth is specified, it will default to zero.
 *======================================================================*/
    void SetMeasurementBand
    (
        CSFloat64 frequency,            // [in] the center of the frequency band
        CSFloat64 bandwidth=0.0         // [in] the width of the band of interest
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFPower
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFPower();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    virtual void CommitChanges();

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,          // [in] current token
        CSTokenizer& tkz                // [in] tokenizer for input
    );

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [in] tokenizer for input
        CSUInt32 siteNumber             // [in] site that these results apply to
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
    Convert to string representation of the measurement
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFPower
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFPowerData*  m_pData;
};



/*======================================================================*
    Create a RFPower measurement

    RFPowerPtr pPower = CreateRFPower("Power", pMG);
    pPower->AnyRFPowerFunction();
 *======================================================================*/
RFPowerPtr RFAPI_LINKSPEC CreateRFPower
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

