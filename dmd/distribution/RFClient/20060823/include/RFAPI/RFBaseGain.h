
#ifndef RFBaseGain_H
#define RFBaseGain_H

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
class RFBaseGain;
class RFBaseGainData;

/*======================================================================*
    Smart pointer to an RFBaseGain
 *======================================================================*/
typedef CSRefPtr<RFBaseGain> RFBaseGainPtr;

/*======================================================================*
    This class contains functions which are common to the RFScalarGain,
    RFConversionLoss, RFIsolation, and RFFeedthrough measurements.

    These measurements can be performed using one of two 
    different techniques.  The first technique is to assume that the 
    input to the DUT is sufficiently correct and only measure the output.  
    This technique is selected by calling the DisableSourceMeasurement() 
    function.  The other technique measures the input to the DUT as well 
    as the output from the DUT and is selected by calling the 
    EnableSourceMeasurement() function.  If neither function is called, 
    the source measurement will be disabled by default.  Enabling the 
    source measurement provides for a more accurate measurement, but 
    requires the use of two receivers.  Disabling the source measurement 
    allows the measurement to be performed using only one 
    receiver-increasing the opportunity for parallel processing.
 *======================================================================*/
class RFAPI_LINKSPEC RFBaseGain : public RFMeasurement
{

public:

/*======================================================================*
    This function disables the measurement of the input power.  This 
    makes the measurement as single receiver measurement and relies on 
    the accuracy of the input power.  This is the default behavior of 
    the measurement.
 *======================================================================*/
    void DisableSourceMeasurement();

/*======================================================================*
    This function enables the measurement of the input power, which is 
    not the default behavior of the measurement.  This makes the 
    measurement a dual receiver measurement and provides improved 
    accuracy over the single receiver method at the cost of reduced 
    opportunity for parallelism.
 *======================================================================*/
    void EnableSourceMeasurement();

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the SourceIndex of the source used in this measurement.
    The source index is set with SetSourceIndex.
 *======================================================================*/
    SourceIndex GetInputSource() const;

/*======================================================================*
    Returns: measured gain (dB).
    (loss = -gain)
 *======================================================================*/
    CSFloat32 GetMeasuredGain_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    Returns: measured loss (dB).
    (loss = -gain)
 *======================================================================*/
    CSFloat32 GetMeasuredLoss_dB
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power measured at the output of the DUT in 
    dBm. It is one of the two power levels upon which the final 
    measurement is based.
 *======================================================================*/
    CSFloat32 GetMeasuredPower_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the bandwidth of the measurement (Hz).
 *======================================================================*/
    CSFloat64 GetMeasurementBandwidth() const;

/*======================================================================*
    Get the frequency of the measurement (Hz).
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;

/*======================================================================*
    Returns: the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    Get the SourceMeasurement flag.
    It returns true if the flag is set.
 *======================================================================*/
    CSBoolean GetSourceMeasurementFlag() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power measured at the input of the DUT in 
    dBm, if source power measurements are enabled. If they are not, then 
    it is the desired input power level specified in the stimulus 
    settings. It is one of the two power levels upon which the final 
    measurement is based.
 *======================================================================*/
    CSFloat32 GetSourcePower_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
   Saves the object to a datatree.
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] Datatree to load object from
    );

/*======================================================================*
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp                        // [in] file to save to
    );
END_INTERNAL_USE

/*======================================================================*
    This function defines the source to be used as the input reference 
    for the measurement.  The source must be specified regardless of 
    whether source measurement is enabled.  If source measurement is 
    disabled, the power level of the stimulus is assumed to be the input 
    power to the DUT.  This function must be called for every 
    RFScalarGain measurement.  Valid values are defined in 
    RFAPI/MeasDefs.h and are currently:

    <pre>
    SOURCE_RF1
    SOURCE_RF2
    SOURCE_RF3
    SOURCE_RF4
    SOURCE_RF_AUX1
    SOURCE_RF_AUX2
    SOURCE_RF_AUX3
    SOURCE_RF_AUX4
    </pre>
 *======================================================================*/
    void SetInputSource
    (
        SourceIndex inputSource         // [in] Source index
    );

/*======================================================================*
    This is the multisite version of the other SetInputSource function.
    The input to this function is a name from the site map.
 *======================================================================*/
    void SetInputSource
    (
        const CSChar* inputSource        // [in] new source name
    );

/*======================================================================*
    This function defines the bandwidth for the power measurements used 
    to calculate the final result.  Specifying a bandwidth of 0 will 
    cause power at a frequency measurements to be used (i.e., based on a 
    DFT).  If not specified with this function call, the measurement 
    bandwidth will default to 0 Hz.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
        CSFloat64 bandwidth             // [in] bandwidth [Hz]
    );

/*======================================================================*
    This function defines the center of the frequency band for the power 
    measurements used to calculate the final result.  This function must 
    be called for the measurement to work.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency_Hz          // [in] frequency (Hz)
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFBaseGain
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr,                   // [in] parent MG
        const CSChar* className         // [in] class name
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFBaseGain();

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
        CSTokenizer& tkz                // [in] tokenizer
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
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    RFBaseGainData*  m_pData;
};


#endif

