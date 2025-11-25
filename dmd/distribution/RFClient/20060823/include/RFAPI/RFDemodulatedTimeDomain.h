
#ifndef RFDemodulatedTimeDomain_H
#define RFDemodulatedTimeDomain_H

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

class CSDataTree;
class RFDemodulatedTimeDomain;
class RFDemodulatedTimeDomainData;

/*======================================================================*
    Smart pointer to an RFDemodulatedTimeDomain
 *======================================================================*/
typedef CSRefPtr<RFDemodulatedTimeDomain> RFDemodulatedTimeDomainPtr;

/*======================================================================*
    The RFDemodulatedTimeDomain measurement returns time domain data as 
    separate I and Q vectors that has been demodulated from the 
    carrier, typically for further processing by the user.  This 
    measurement gives the user the option to develop measurements using 
    different algorithms than those supplied by the RF software.  It is 
    recommended that the DitherOff function be called for this 
    measurement.
 *======================================================================*/
class RFAPI_LINKSPEC RFDemodulatedTimeDomain : public RFMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the filter selected
    Current valid values: IQDEMOD_40DB_REJECTION (default) and
        IQDEMOD_80DB_REJECTION
 *======================================================================*/
    CSUInt32 GetFilterSelection() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the I values of the demodulated time domain 
    data from the measurement.  Since the data is decimated by 2, it 
    will be sampled at 32.5 MHz.  The number of values available from 
    this function can be determined by calling GetNResults().
 *======================================================================*/
    const CSFloat32* GetIVector
    (
        CSUInt32 site=0                 // [in] optional site number for multisite
    ) const;

/*======================================================================*
    This function returns the number of time domain results available in 
    the I and Q vectors.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site=0                 // [in] optional site number for multisite
    ) const;

/*======================================================================*
    This function returns the Q values of the demodulated time domain 
    data from the measurement.  Since the data is decimated by 2, it 
    will be sampled at 32.5 MHz.  The number of values available from 
    this function can be determined by calling GetNResults().
 *======================================================================*/
    const CSFloat32* GetQVector
    (
        CSUInt32 site=0                 // [in] optional site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] optional site number for multisite
    ) const;

/*======================================================================*
   load from a datatree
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
        FILE* fp                        // [modify] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the filter used when the data is demodulated from 
    the carrier.  By default it is set to IQDEMOD_40DB_REJECTION.  The 
    only other value for this function is IQDEMOD_80DB_REJECTION.  This 
    function does not need to be called unless the 80 dB filter is 
    needed.  The 80 dB filter will add a little processing time (due to 
    a filter with more taps) and will attenuate values between 10 MHz 
    and 16 MHz more.  The 80 dB filter is a filter with a sample rate of 
    65 Msps, a passband ripple of +/-0.04 dB up to 10 MHz and a stopband 
    attenuation of 80 dB starting at 16 MHz.  The 40 dB filter is a 
    filter with a sample rate of 65 Msps,  a passband ripple of 
    +/-0.05 dB up to 10 MHz and a stopband attenuation of 40 dB starting 
    at 16 MHz. 
 *======================================================================*/
    void SetFilterSelection
    (
        CSUInt32 filter                 // [in] the desired filter
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFDemodulatedTimeDomain
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFDemodulatedTimeDomain();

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
        CSTokenizer& tkz                // [in] tokenizer for more tokens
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
    Send the state as a string
 *======================================================================*/
    void ToString
    (
        CSString& string,               // [in] string to save to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFDemodulatedTimeDomain
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFDemodulatedTimeDomainData*  m_pData;
};



/*======================================================================*
    Create a RFDemodulatedTimeDomain measurement

    RFDemodulatedTimeDomainPtr pRFD = CreateRFDemodulatedTimeDomain("RFDTD", pMG);
    pRFD->AnyRFDemodulatedTimeDomainFunction();
 *======================================================================*/
RFDemodulatedTimeDomainPtr RFAPI_LINKSPEC CreateRFDemodulatedTimeDomain
(
    const CSChar* name,         // [in] name specified by user
    MGPtr& mgPtr                // [in] parent MG  
);


#endif 

