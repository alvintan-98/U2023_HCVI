
#ifndef RFFrequencyCounter_H
#define RFFrequencyCounter_H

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
class RFFrequencyCounter;
class RFFrequencyCounterData;

/*======================================================================*
    Smart pointer to an RFFrequencyCounter
 *======================================================================*/
typedef CSRefPtr<RFFrequencyCounter> RFFrequencyCounterPtr;

/*======================================================================*
    The RFFrequencyCounter measurement determines the frequency of the 
    strongest signal in a given frequency band.  The measurement is 
    based on frequency domain data, so it performs well in the presence 
    of interfering signals at other frequencies.  It assumes that the 
    frequency of interest is present for the duration of the 
    acquisition.  To measure signals where the frequency is changing as 
    a function of time, use RFTimeToFreq.
 *======================================================================*/
class RFAPI_LINKSPEC RFFrequencyCounter : public RFMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Gets the frequency resolution (in hertz). The frequency resolution
    specifies the distance between each frequency that is checked.
 *======================================================================*/
    CSFloat64 GetFrequencyResolution() const;

/*======================================================================*
    Returns the size of the window to search for the highest power frequency.
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth() const;

/*======================================================================*
    Returns the center of the window to search for the highest power
    frequency.
 *======================================================================*/
	CSFloat64 GetMeasurementFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power in dBm of the peak frequency in the 
    search band.
 *======================================================================*/
    CSFloat32 GetPower_dBm
    (
        CSUInt32 site = 0               // [in] optional site number for multi-site
    ) const;

/*======================================================================*
    This function returns the power in Watts of the peak frequency in the 
    search band.
 *======================================================================*/
    CSFloat32 GetPower_watts
    (
        CSUInt32 site = 0               // [in] optional site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site = 0               // [in] optional site number for multi-site
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the rounded frequency in Hz of the peak signal 
    in the search band.  The amount of rounding is based on the value 
    set with the SetFrequencyResolution() function.
 *======================================================================*/
    CSFloat64 GetRoundedFrequency
    (
        CSUInt32 site = 0               // [in] optional site number for multi-site
    ) const;

/*======================================================================*
    This function returns the frequency in Hz of the peak signal in the 
    search band.
 *======================================================================*/
    CSFloat64 GetUnroundedFrequency
    (
        CSUInt32 site = 0               // [in] optional site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    save as code to buffers
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,     // [in] the indent string (by value on purpose)
        CSString& fileScopeBuffer,  // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for setup code
        CSString& resultsBuffer     // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp
    );
END_INTERNAL_USE

/*======================================================================*
    This function controls the rounding of rounded results.  Rounded 
    results will be rounded to the interval specified by this function.  
    Unrounded results are not affected by this setting.
 *======================================================================*/
    void SetFrequencyResolution
    (
        CSFloat64 resolution_Hz         // [in] New frequency resolution
    );

/*======================================================================*
    This function sets the size of the window to search for the highest 
    power frequency.  The center of the window is set with 
    SetMeasurementFrequency. The size of the window is set with this 
    function - half below the center frequency and half above the 
    center frequency.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
		CSFloat64 bandwidth             // [in] measurement bandwidth (Hz)
    );

/*======================================================================*
    This function sets the center of the window to search for the 
    highest power frequency. The size of the window is set with 
    SetMeasurementBandwidth.
 *======================================================================*/
    void SetMeasurementFrequency
    (
		CSFloat64 freq_Hz               // [in] measurement frequency (Hz)
    );

BEGIN_INTERNAL_USE
/*============================================================*
    This version is overwritten by the derived class
    Each derived class must call the parent classes version
    Derived::ToString()
    {
        BaseClass::ToString();
        DoMyStuff();
    }
 *============================================================*/
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFFrequencyCounter
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFFrequencyCounter();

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
        CSTokenizer& tkz                // [in] tokenizer to load from
    );

/*======================================================================*
   Saves the object to a datatree.
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] Datatree to load object from
    );

/*============================================================*
    Process the result arriving from the server
 *============================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [in] tokenizer for input
        CSUInt32 siteNumber             // [in] site that these results apply to
    );

private:

    friend CSMeasurement* CreateClientRFFrequencyCounter
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFFrequencyCounterData*  m_pData;
};



/*======================================================================*
    Create a RFFrequencyCounter measurement

    RFFrequencyCounterPtr pRFFC = CreateRFFrequencyCounter("RFFC", pMG);
    pRFFC->AnyRFFrequencyCounterFunction();
 *======================================================================*/
RFFrequencyCounterPtr RFAPI_LINKSPEC CreateRFFrequencyCounter
(
    const CSChar* name,         // [in] name specified by user
    MGPtr& mgPtr                // [in] parent MG  
);


#endif

