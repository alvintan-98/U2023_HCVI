
#ifndef BBFrequencyDomain_H
#define BBFrequencyDomain_H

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

class BBFrequencyDomain;
class BBFrequencyDomainData;

/*======================================================================*
    Smart pointer to an BBFrequencyDomain
 *======================================================================*/
typedef CSRefPtr<BBFrequencyDomain> BBFrequencyDomainPtr;

/*======================================================================*
    The frequency domain measurement acquires time domain data, 
    transforms it to the frequency domain, and returns it to the 
    user--typically for further processing.  This measurement gives the 
    user the option to develop measurements using different algorithms 
    than those supplied by the RF software.  It also provides frequency 
    data similar to a spectrum analyzer.
 *======================================================================*/
class RFAPI_LINKSPEC BBFrequencyDomain : public BBMeasurement
{

public:

/*======================================================================*
    This function returns the exact frequency of the first value 
    returned by the GetFrequencyDomain_Watts() function.  This frequency 
    will probably be slightly lower than the first frequency requested 
    due to effects from signal processing.
 *======================================================================*/
    CSFloat64 GetBaseFrequency
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns frequency spacing between the results returned 
    by the GetFrequencyDomain_Watts() function.  The first value 
    returned by GetFrequencyDomain_Watts() is at the base frequency, the 
    next is at base frequency plus delta frequency, the next is at base 
    frequency plus two times the delta frequency, etc.
 *======================================================================*/
    CSFloat64 GetDeltaFrequency
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the highest requested frequency.
 *======================================================================*/
    CSFloat64 GetHighestRequestedFrequency() const;

/*======================================================================*
    Returns the lowest requested frequency. 
 *======================================================================*/
    CSFloat64 GetLowestRequestedFrequency() const;

/*======================================================================*
    Returns the width of the band to measure. 
    This is typically used in conjunction with GetMeasurementFrequency(). 
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth() const;

/*======================================================================*
    Returns the center of the band to measure. 
    This is typically used in conjunction with GetMeasurementBandwidth(). 
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of frequency domain results 
    available from the GetFrequencyDomain_VoltsSquared() function.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Superseded version
    This function does not specify the units of the return value and is
    therefore deprecated.  Please use GetFrequencyDomain_VoltsSquared instead.

    Returns a pointer to the frequency results. 
    This returns a pointer to an array of CSFloat32s. 
    You must declare your pointer to be "const". 
    The units are Volts (this is corrected if correction was turned on
    when the measurement was made) - Note that you must multiply 
    by impedence to get true volts
 *======================================================================*/
    const CSFloat32* GetFrequencyDomain
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const
    {
        return GetFrequencyDomain_VoltsSquared(site);
    }
END_INTERNAL_USE

/*======================================================================*
    This function returns the frequency domain data from the measurement 
    in Volts squared.
 *======================================================================*/
    const CSFloat32* GetFrequencyDomain_VoltsSquared
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*============================================================================*
   Returns the frequency results in power.
 *============================================================================*/
    CSFloat32 GetFrequencyDomain_VoltsSquared
    (
        CSUInt32 index,
        CSUInt32 site     // [in] site number for multi-site
    ) const;


/*======================================================================*
    Returns the power.
 *======================================================================*/
    CSFloat32 GetFrequencyDomain_dBV
    (
        CSUInt32 index,
        CSUInt32 site = 0    // [in] site number for multi-site
    ) const;


/*======================================================================*
    Returns the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site = 0           // [in] site number for multi-site
    ) const;

/*======================================================================*
   load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree           // [in] pointer to tree to load from
    );
    
/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,     // [in] indent level
        CSString& fileScopeBuffer,  // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& resultsBuffer     // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp                    // [out] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    Calling this function will determine the width of the band of data 
    returned by the measurement.  This must not be set to a value 
    greater than the measurement capability of the receiver.  If this 
    function is used, SetMeasurementFrequency() should also be called to 
    set the center of the band of data to be returned.  Instead of 
    calling these two functions, SetResultBand() can be called to set 
    the band based on a lower and upper frequency.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
        CSFloat64 bandwidth         // [in] Measurement bandwidth
    );

/*======================================================================*
    Calling this function will determine the center of the band of data 
    returned by the measurement.  If this function is used, 
    SetMeasurementBandwidth() should also be called to set the width of 
    the band of data to be returned.  Instead of calling these two 
    functions, SetResultBand() can be called to set the band based on a 
    lower and upper frequency.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency         // [in] Measurement frequency
    );

/*======================================================================*
    Calling this function will determine the lowest and highest 
    frequencies of the band of data returned by the measurement.  The 
    actual band will probably start a little lower than the specified 
    frequency and end a little higher, depending on the signal 
    processing algorithm used.  The actual frequencies returned can be 
    determined by calling GetBaseFrequency() and GetDeltaFrequency() 
    after the measurement group is executed.  Instead of calling this 
    function, the band can be set based on center and bandwidth by 
    calling SetMeasurementBandwith() and SetMeasurementFrequency().
 *======================================================================*/
    void SetResultBand
    (
        CSFloat64 lowestFrequency, // [in] low end of the band
        CSFloat64 highestFrequency // [in] upper end of the band
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Send the state as a string
 *======================================================================*/
    void ToString
    (
        CSString& string,
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    BBFrequencyDomain
    (
        const CSChar* name,         // [in] name of measurement (should be unique)
        MGPtr& mgPtr                // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBFrequencyDomain();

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
        const CSString& token,      // [in] the current token
        CSTokenizer& tkz            // [in,out] tokenizer
    );

/*======================================================================*
    Process a result message
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,           // [modify] tokenizer
        CSUInt32 siteNumber         // [in] site that these results apply to
    );

private:

    friend CSMeasurement* CreateClientBBFrequencyDomain
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    BBFrequencyDomainData*  m_pData;
};



/*======================================================================*
    Create a BBFrequencyDomain measurement

    BBFrequencyDomainPtr CorrectedFD = CreateBBFrequencyDomain("myBBFD", pMG);
    CorrectedFD->AnyBBFrequencyDomainFunction();
 *======================================================================*/
BBFrequencyDomainPtr RFAPI_LINKSPEC CreateBBFrequencyDomain
(
    const CSChar* name,         // [in] name specified by user
    MGPtr& mgPtr                // [in] parent MG  
);

#endif

