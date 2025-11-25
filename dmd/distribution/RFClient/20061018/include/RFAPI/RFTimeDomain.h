
#ifndef RFTimeDomain_H
#define RFTimeDomain_H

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

class RFTimeDomain;
class RFTimeDomainData;

/*======================================================================*
    Smart pointer to an RFTimeDomain
 *======================================================================*/
typedef CSRefPtr<RFTimeDomain> RFTimeDomainPtr;

/*======================================================================*
    The time domain measurement returns acquired time domain data to the 
    user, typically for further processing.  This measurement gives the 
    user the option to develop measurements using different algorithms 
    than those supplied by the RF software.  It is recommended that the 
    DitherOff function be called for RF time domain measurements.  
 *======================================================================*/
class RFAPI_LINKSPEC RFTimeDomain : public RFMeasurement
{

public:

/*======================================================================*
    This function returns the number of time domain results available 
    from the GetTimeDomain() function.  The number of results will equal 
    the number of floats returned from a real time domain acquisition.  
    The number of floats will be twice the number of results for a 
    complex time domain measurement since each result will consist of 
    one float for the real part and one float for the complex part.  To 
    determine whether the measurement results are complex, call the 
    IsComplex() function.  Currently, the only way to get complex time 
    domain results is to use the DDC (via the SetDDCMode() function), 
    which will always return complex time domain results.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the physical receiver the acq was made on
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the sample rate (in Hz) at which the 
    acquisition was made.  This may be useful to users who want to 
    perform further processing the results of the acquisition.
 *======================================================================*/
    CSFloat64 GetSampleRate
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the acquired time domain data from the 
    measurement.  Typically, this data will be real-valued.  It will 
    only be complex if the DDC was enabled (using the SetDDCMode() 
    function).  Use the IsComplex() function to check whether the 
    results are complex or not.  If the results are real, GetNResults() 
    will tell you how many floats will be available via the 
    GetTimeDomain() function.  If the results are complex, GetNResults() 
    will tell you how many complex results will be available.  It is 
    recommended that you cast the result of the GetTimeDomain() function 
    to CSComplex32* as in the Usage below.  If you prefer to work with 
    floats, note that there will be twice as many CSFloat32 results as 
    there are CSComplex32 results because there is one CSFloat32 for the 
    real part and one CSFloat32 for the imaginary part.  Use of the 
    CSComplex class also provides access to functions such as 
    Magnitude() and Phase().
 *======================================================================*/
    const CSFloat32* GetTimeDomain
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function indicates whether the data available from the 
    GetTimeDomain() function is complex.  It will only be complex if the 
    DDC was used, which is enabled by calling the SetDDCMode() function.
 *======================================================================*/
    CSBoolean IsComplex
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
        FILE* fp
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFTimeDomain
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFTimeDomain();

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
        const CSString& token,          // [in] token to handle
        CSTokenizer& tkz                // [in] tokenizer
    );

/*======================================================================*
    Process a result message
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [modify] tokenizer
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
    Send the state as a string
 *======================================================================*/
    void ToString
    (
        CSString& string,
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFTimeDomain
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFTimeDomainData*  m_pData;
};



/*======================================================================*
    Create a RFTimeDomain measurement

    RFTimeDomainPtr pTD = CreateRFTimeDomain("TD", pMG);
    pTD->AnyRFTimeDomainFunction();
 *======================================================================*/
RFTimeDomainPtr RFAPI_LINKSPEC CreateRFTimeDomain
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

