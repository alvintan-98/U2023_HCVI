
#ifndef RFPhaseNoise_H
#define RFPhaseNoise_H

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

class RFPhaseNoise;
class RFPhaseNoiseData;

/*======================================================================*
    Smart pointer to an RFPhaseNoise
 *======================================================================*/
typedef CSRefPtr<RFPhaseNoise> RFPhaseNoisePtr;

/*======================================================================*
    The phase noise measurement measures how pure a sine wave coming out 
    of a device under test (DUT) is. If the sine wave coming out of the 
    DUT has no noise on it, there will be very little power at 
    frequencies near the desired output frequency. If the sine wave 
    coming out of the DUT has noise on it, there will be noticeable 
    power at frequencies near the desired output frequency.

    The phase noise measurement is made up of two power measurements: 
    one power measurement right at the desired output frequency and one 
    power measurement at a slight offset from the desired output 
    frequency. The difference in power levels at these two frequencies 
    is the basis for the result of this measurement (the resolution 
    bandwidth or rbw is also taken into account).
 *======================================================================*/
class RFAPI_LINKSPEC RFPhaseNoise : public RFMeasurement
{

public:

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function returns the amount of power that was 
    measured at the main output frequency of the DUT. The units are 
    watts.
 *======================================================================*/
    CSFloat32 GetCenterValue_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the offset frequency. The offset frequency is how far from the
    measurement frequency the measurement will look for the other power
    level.
 *======================================================================*/
    CSFloat64 GetFrequencyOffset() const;

/*======================================================================*
    Get the max expected power at the offset frequency.
 *======================================================================*/
    CSFloat32 GetMaxExpectedOffsetPower_dBm() const;

/*======================================================================*
    Get the measurement frequency. The measurement frequency is where the
    measurement will look for the center power level.
 *======================================================================*/
    CSFloat64 GetMeasurementFrequency() const;

/*======================================================================*
    Get the Offset Averging count.
    > 1 uses offset averaging
 *======================================================================*/
    CSUInt32 GetOffsetAverageCount() const;
END_INTERNAL_USE

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function returns the amount of power that was 
    measured at the offset frequency. The units are watts.
 *======================================================================*/
    CSFloat32 GetOffsetValue_Watts
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

/*======================================================================*
    This function returns the result of the phase noise measurement. It 
    is the difference between the power at the main output frequency of 
    the DUT and the power at some offset from the main frequency. The 
    resolution bandwidth is also factored into the computation of this 
    result. The units are dBc per Hz.
 *======================================================================*/
    CSFloat32 GetPhaseNoise_dBcPerHz
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Checks if acquisition mode is wideband.
 *======================================================================*/
    CSBoolean IsWideband() const;

/*======================================================================*
   Loads from a datatree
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

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function allows the user to specify how far away 
    from the main output frequency the second power measurement should 
    be made.
 *======================================================================*/
    void SetFrequencyOffset
    (
        CSFloat64 offset                // [in] frequency offset (Hz)
    );

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function allows the user to specity the expected 
    power level when measuring at the offset frequency. If the offset 
    measurement is made using narrowband mode, the main frequency will 
    be supressed which will reduce the amount of power being measured.
 *======================================================================*/
    void SetMaxExpectedOffsetPower_dBm
    (
        CSFloat32 offsetPower           // [in] offset power
    );

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function allows the user to specify the main output 
    frequency of the DUT.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 measFreq_hz           // [in] measurement frequency (Hz)
    );

/*======================================================================*
    This function sets the number of averages that will be used to 
    measure the power at the offset frequency.  If this function is not 
    called, the number of averages set by the common function 
    SetAverageCount() will be used.  Typically, the power at the offset 
    frequency is much harder to measure than the power at the 
    measurement frequency, so it is desireable to use more averages for 
    the offset frequency.  This allows you to have a good offset reading 
    without taking the time penalty for averaging the measurement 
    frequency.
 *======================================================================*/
    void SetOffsetAverageCount
    (
        CSUInt32 offsetAverageCount     // [in] number of averages for offset measurement
    );

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function allows the user to specify that the offset 
    measurement should be made using the narrowband mode. Specifying 
    that the offset measurement should be made in narrowband mode will 
    cause the power at the main frequency to be diminished due to 
    hardware filtering. This will in turn improve the repeatability of 
    the measurement.
 *======================================================================*/
    void SetOffsetMeasurementNarrowband();

/*======================================================================*
    As described in the measurement description above, this measurement 
    is comprised of two power measurements: one at the main output 
    frequency of the DUT and one at a small offset from the main output 
    frequency. This function allows the user to specify that the offset 
    measurement should be made using the wideband mode.
 *======================================================================*/
    void SetOffsetMeasurementWideband();

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFPhaseNoise
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFPhaseNoise();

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
        const CSString& indent,     // [in] the indent string (by value on purpose)
        CSString& fileScopeBuffer,  // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for setup code
        CSString& resultsBuffer     // [in, out] buffer for results code
    ) const;

/*======================================================================*
    Convert the measurement to a string
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );

private:

    friend CSMeasurement* CreateClientRFPhaseNoise
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFPhaseNoiseData*  m_pData;
};



/*======================================================================*
    Create a RFPhaseNoise measurement

    RFPhaseNoisePtr pPhase = CreateRFPhaseNoise("phaseNoise", pMG);
    pPhase->AnyRFPhaseNoiseFunction();
 *======================================================================*/
RFPhaseNoisePtr RFAPI_LINKSPEC CreateRFPhaseNoise
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

