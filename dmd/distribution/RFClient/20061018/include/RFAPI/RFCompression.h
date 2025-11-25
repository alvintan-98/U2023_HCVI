
#ifndef RFCompression_H
#define RFCompression_H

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
class RFCompression;
class RFCompressionData;

/*======================================================================*
    Smart pointer to an RFCompression
 *======================================================================*/
typedef CSRefPtr<RFCompression> RFCompressionPtr;

/*======================================================================*
    The RFCompression measurement calculates the amount of compression 
    an amplifier is exhibiting at a given input power level.  This 
    measurement can be used to calculate P1dB by calling it multiple 
    times to search for the 1 dB compression point.
 *======================================================================*/
class RFAPI_LINKSPEC RFCompression : public RFMeasurement
{

public:

/*======================================================================*
    This function is used to specify which stimulus to apply to the DUT 
    during the high-power phase of the measurement. Do not use the 
    CopyStimulus function for this.  The CopyStimulus may be used to 
    identify another stimulus that needs to be present during the 
    measurements, such as a reference signal.  When specifying the 
    high-power stimulus, you must also specify the maximum amount of 
    power that you expect the DUT to output when this stimulus is 
    applied. This allows the hardware to set appropriate attenuation 
    levels.
 *======================================================================*/
    void CopyHighPowerStimulus
    (
        const RFStimulus& stimulus,     // [in] stimulus to copy
        CSFloat32 maxExpectedPower_dBm  // [in] max expected power (dBm)
    );

/*======================================================================*
    This is used to specify which stimulus to apply to the Device Under Test
    (DUT) during the low-power phase of the measurement. Do not use the
    "CopyStimulus" function. When specifying the low-power stimulus, you must
    also specify the maximum amount of power that you expect the DUT to
    output. This allows the hardware to "brace for impact" (set appropriate
    attenuation levels). One possible error is that the source being
    specified in for the stimulus is already being used.
 *======================================================================*/
    void CopyLowPowerStimulus
    (
        const RFStimulus& stimulus,     // [in] stimulus to copy
        CSFloat32 maxExpectedPower_dBm  // [in] max expected power (dBm)
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the maximum expected DUT power output when the high-power
    stimulus is applied to it. This is the value specified in the
    "CopyHighPowerStimulus" function call.
 *======================================================================*/
    CSFloat32 GetHighPowerMaxExpectedPower_dBm() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power measurement made while the high 
    power stimulus was turned on.  If averaging is used, this will be 
    the average value.  This is an intermediate result used to calculate 
    compression.
 *======================================================================*/
    CSFloat32 GetHighPowerOutput_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the power measurement made while the high 
    power stimulus was turned on.  If averaging is used, this will be 
    the average value.  This is an intermediate result used to calculate 
    compression.
 *======================================================================*/
    CSFloat32 GetHighPowerOutput_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns a copy of the stimulus to be applied in the high-power mode. This
    is specified in the "CopyHighPowerStimulus" function call.
 *======================================================================*/
    const RFStimulus& GetHighPowerStimulus() const;

/*======================================================================*
    Returns the maximum expected DUT power output when the low-power stimulus
    is applied to it. This is the value specified in the
    "CopyLowPowerStimulus" function call.
 *======================================================================*/
    CSFloat32 GetLowPowerMaxExpectedPower_dBm() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the power measurement made while the low 
    power stimulus was turned on.  If averaging is used, this will be 
    the average value.  This is an intermediate result used to calculate 
    compression.
 *======================================================================*/
    CSFloat32 GetLowPowerOutput_dBm
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the power measurement made while the low 
    power stimulus was turned on.  If averaging is used, this will be 
    the average value.  This is an intermediate result used to calculate 
    compression.
 *======================================================================*/
    CSFloat32 GetLowPowerOutput_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns a copy of the stimulus to be applied in the low-power mode. This
    is specified in the "CopyLowPowerStimulus" function call.
 *======================================================================*/
    const RFStimulus& GetLowPowerStimulus() const;

/*======================================================================*
    Returns the frequency to measure compression at. This might be different
    than the center frequency, but must be within 10 MHz (+/-) of the center
    frequency.
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the compression observed between the low and 
    high power measurements.  This is "the answer" for this measurement.  
    Based on the low and high power stimulus, we know the increase in 
    power input to the DUT (in dB). We expect the DUT to have a linear 
    increase in power output (also in dB). That is, if we increase the 
    power input to the DUT by 10 dB, we expect the power output from the 
    DUT to also increase by 10 dB. We measure the two power outputs and 
    compute the dB increase. The compression is computed as the 
    difference between the actual power increase and the expected power 
    increase (in dB).
 *======================================================================*/
    CSFloat32 GetPowerLoss_dB
    (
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
        FILE* fp
    );
END_INTERNAL_USE

/*======================================================================*
    Sets the maximum expected output power from the DUT when the high input
    power is applied. This allows attenuation to be set properly during this
    stage of the measurement.
 *======================================================================*/
    void SetMaxExpectedHighPowerOut_dBm
    (
        CSFloat32 maxExpectedPower_dBm  // [in] max expected power (dBm)
    );

/*======================================================================*
    Sets the maximum expected output power from the DUT when the low input
    power is applied. This allows attenuation to be set properly during this
    stage of the measurement.
 *======================================================================*/
    void SetMaxExpectedLowPowerOut_dBm
    (
        CSFloat32 maxExpectedPower_dBm  // [in] max expected power (dBm)
    );

/*======================================================================*
    Sets the frequency to measure compression at. This might be different
    than the center frequency, but must be within 10 MHz (+/-) of the center
    frequency.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency             // [in] frequency at which to measure
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFCompression
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFCompression();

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

    friend CSMeasurement* CreateClientRFCompression
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFCompressionData*  m_pData;
};


/*======================================================================*
    Create a RFCompression measurement

    RFCompressionPtr pRFC = CreateRFCompression("RFComp", pMG);
    pRFC->AnyRFCompressionFunction();
 *======================================================================*/
RFCompressionPtr RFAPI_LINKSPEC CreateRFCompression
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG  
);

#endif

