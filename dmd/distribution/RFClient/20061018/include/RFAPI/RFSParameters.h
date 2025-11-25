
#ifndef RFSParameters_H
#define RFSParameters_H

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

class RFSParameters;
class RFSParametersData;

/*======================================================================*
    Smart pointer to an RFSParameters
 *======================================================================*/
typedef CSRefPtr<RFSParameters> RFSParametersPtr;

/*======================================================================*
    S Parameters (or Scattering Parameters) are a set of four 
    coefficients (two transmission and two reflection coefficients) that 
    describe how a wave at a given frequency interacts with a device 
    under test (DUT). Each of the four S Parameters describe how the DUT 
    changes the wave presented to it in both magnitude and phase.

    S11, the input reflection coefficient, describes how the DUT reflects 
    a wave presented to its input. The DUT will reflect a portion of the 
    wave presented to it. S11 describes the magnitude of the reflection 
    relative to the magnitude of the original wave. S11 also describes 
    the change in phase of the reflected wave compared to the original wave.

    S21, the forward transmission coefficient, describs how the DUT 
    transmits a wave presented to its input. The DUT will produce an 
    output wave from of the wave presented to it. If the DUT is an 
    amplifier, the output will be of much higher magnitude than the input. 
    S21 describes the magnitude of the output wave relative to the 
    magnitude of the original wave. S21 also describes the change in 
    phase of the output wave compared to the original wave.

    S22, the output reflection coefficient, describes how the DUT 
    reflects a wave presented to its output (trying to send a wave 
    through the DUT in the wrong direction). The DUT will reflect a 
    portion of the wave presented to it. S22 describes the magnitude of 
    the reflection relative to the magnitude of the original wave. S22 
    also describes the change in phase of the reflected wave compared to 
    the original wave.

    S12, the reverse transmission coefficient, describes how the DUT 
    transmits a wave presented to its output (trying to send a wave 
    through the DUT in the wrong direction). The wave presented to the 
    output port of the DUT will be transmitted throught the DUT and come 
    out of the input port. S12 describes the magnitude of the output 
    wave relative to the magnitude of the original wave. S12 also 
    describes the change in phase of the output wave compared to the 
    original wave.
 *======================================================================*/
class RFAPI_LINKSPEC RFSParameters : public RFMeasurement
{

public:

/*======================================================================*
    Specify which stimulus will be used in the forward direction. The
    stimulus should be completely filled in before calling this. The stimulus
    specified here will only be turned on during the forward measurements. It
    will be off during the reverse measurements. Stimuli added with the
    CopyStimulus( ) function will be turned on for both forward and reverse
    measurements.
 *======================================================================*/
    void CopyForwardStimulus
    (
        const RFStimulus& forwardStimulus,      // [in] The stimulus to apply in the forward direction.
        CSBoolean         forcedCommit=CS_FALSE // [in] True to force a commit
    );

/*======================================================================*
    Specify which stimulus will be used in the reverse direction. The
    stimulus should be completely filled in before calling this. The stimulus
    specified here will only be turned on during the reverse measurements. It
    will be off during the forward measurements. Stimuli added with the
    CopyStimulus( ) function will be turned on for both forward and reverse
    measurements.
 *======================================================================*/
    void CopyReverseStimulus
    (
        const RFStimulus& reverseStimulus,      // [in] The stimulus to apply in the reverse direction.
        CSBoolean         forcedCommit=CS_FALSE // [in] True to force a commit
    );

/*======================================================================*
    Returns the average of all S11s in the S11 vector (array). This is useful
    for getting a single answer for S11 - maybe even "the" answer. This
    returns a complex, so you'll have to call functions such as Magnitude()
    and PhaseD() to get meaningful answers.
 *======================================================================*/
    const CSComplex32& GetAverageS11
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the average of all S12s in the S12 vector (array). This is useful
    for getting a single answer for S12 - maybe even "the" answer. This
    returns a complex, so you'll have to call functions such as Magnitude()
    and PhaseD() to get meaningful answers.
 *======================================================================*/
    const CSComplex32& GetAverageS12
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the average of all S21s in the S21 vector (array). This is useful
    for getting a single answer for S21 - maybe even "the" answer. This
    returns a complex, so you'll have to call functions such as Magnitude()
    and PhaseD() to get meaningful answers.
 *======================================================================*/
    const CSComplex32& GetAverageS21
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the average of all S22s in the S22 vector (array). This is useful
    for getting a single answer for S22 - maybe even "the" answer. This
    returns a complex, so you'll have to call functions such as Magnitude()
    and PhaseD() to get meaningful answers.
 *======================================================================*/
    const CSComplex32& GetAverageS22
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the base frequency (lowest frequency) of the result. This might
    be different than the lowest frequency asked for, but it will be close.
 *======================================================================*/
    CSFloat64 GetBaseFrequency
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the delta frequency of the result. That is, the frequency
    difference between two adjacent elements in the result arrays.
 *======================================================================*/
    CSFloat64 GetDeltaFrequency
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the stimulus that will be turned on in the forward direction. You
    are not allowed to modify the object returned.
 *======================================================================*/
    const RFStimulus& GetForwardStimulus() const;

/*======================================================================*
    Returns the highest requested frequency. This may differ from the highest
    frequency measured due to resolution bandwidth settings (RBW), but the
    two should be very close.
 *======================================================================*/
    CSFloat64 GetHighestRequestedFrequency() const;

/*======================================================================*
    Returns the lowest requested frequency. This may differ from the lowest
    frequency measured due to resolution bandwidth settings (RBW), but the
    two should be very close.
 *======================================================================*/
    CSFloat64 GetLowestRequestedFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    Returns the number of data elements in each of the four S-Parameters.
 *======================================================================*/
    CSUInt32 GetNResults
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the requested bandwidth. This is the same as the highest
    requested frequency minus the lowest requested frequency.
 *======================================================================*/
    CSFloat64 GetRequestedBandwidth() const;

/*======================================================================*
    Returns the maximum expected power on the "B1" port in the forward
    direction. This is the amount of power that you expect the DUT to
    reflect when making forward measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    CSFloat32 GetMaxExpectedFwdB1Power_dBm() const;

/*======================================================================*
    Returns the maximum expected power on the "B2" port in the forward
    direction. This is the amount of power that you expect the DUT to
    transmit when making forward measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    CSFloat32 GetMaxExpectedFwdB2Power_dBm() const;

/*======================================================================*
    Returns the maximum expected power on the "B1" port in the reverse
    direction. This is the amount of power that you expect the DUT to
    transmit when making reverse measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    CSFloat32 GetMaxExpectedRevB1Power_dBm() const;

/*======================================================================*
    Returns the maximum expected power on the "B2" port in the reverse
    direction. This is the amount of power that you expect the DUT to
    reflect when making reverse measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    CSFloat32 GetMaxExpectedRevB2Power_dBm() const;

/*======================================================================*
    Returns the requested measurement frequency. This is the same as the
    average of the lowest requested frequency and the highest requested
    frequency.
 *======================================================================*/
    CSFloat64 GetRequestedMeasurementFrequency() const;

/*======================================================================*
    Returns the stimulus that will be turned on in the reverse direction. You
    are not allowed to modify the object returned.
 *======================================================================*/
    const RFStimulus& GetReverseStimulus() const;
END_INTERNAL_USE

/*======================================================================*
    Sets the maximum expected power on the "B1" port in the forward
    direction. This is the amount of power that you expect the DUT to
    reflect when making forward measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    void SetMaxExpectedFwdB1Power_dBm
    (
        CSFloat32 power_dBm             // [in] max expected power
    );

/*======================================================================*
    Sets the maximum expected power on the "B2" port in the forward
    direction. This is the amount of power that you expect the DUT to
    transmit when making forward measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    void SetMaxExpectedFwdB2Power_dBm
    (
        CSFloat32 power_dBm             // [in] max expected power
    );

/*======================================================================*
    Sets the maximum expected power on the "B1" port in the reverse
    direction. This is the amount of power that you expect the DUT to
    transmit when making reverse measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    void SetMaxExpectedRevB1Power_dBm
    (
        CSFloat32 power_dBm             // [in] max expected power
    );

/*======================================================================*
    Sets the maximum expected power on the "B2" port in the reverse
    direction. This is the amount of power that you expect the DUT to
    reflect when making reverse measurements. This is used to set proper
    attenuation.
 *======================================================================*/
    void SetMaxExpectedRevB2Power_dBm
    (
        CSFloat32 power_dBm             // [in] max expected power
    );

/*======================================================================*
    Returns the S11 portion of the S-Parameters (Forward Reflection). This is
    the ratio of the amount of signal being reflected by the DUT input
    compared to (divided by) the amount of signal being sent to the DUT
    input. Smaller numbers are better. In theory, zero means that there is no
    signal being reflected by the DUT input, although this never occurs in
    practice.
 *======================================================================*/
    const CSComplex32* GetS11
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the S12 portion of the S-Parameters (Reverse Transmission). This
    is a ratio of the amount of signal going through the DUT in the reverse
    direction (coming out of the DUT input) compared to (divided by) the
    amount of signal being sent to the DUT output. Smaller numbers are better
    (because we don't want any of the signal to go through the DUT the wrong
    way). In theory, zero means that none of the signal is going through the
    DUT, although this never occurs in practice.
 *======================================================================*/
    const CSComplex32* GetS12
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the S21 portion of the S-Parameters (Forward Transmission). This
    is the ratio of the amount of signal going through the DUT in the forward
    direction (coming out of the DUT output) compared to (divided by) the
    amount of signal being sent to the DUT input. Larger numbers are better.
    It is a measure of the "gain" of the DUT.
 *======================================================================*/
    const CSComplex32* GetS21
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the S22 portion of the S-Parameters (Reverse Reflection). This is
    the ratio of the amount of signal being reflected by the DUT output
    compared to (divided by) the amount of signal being sent to the DUT
    output. Larger numbers are better (because we don't want any of the
    signal to go through the DUT the wrong way). In theory, one means that
    all the signal is being reflected by the DUT output, although this never
    occurs in practice.
 *======================================================================*/
    const CSComplex32* GetS22
    (
        CSUInt32 site=0                 // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the one-port S Parameters flag. If one-port is set (true), only S11
    will be performed. If one-port is not set (false), S11, S12, S21, and S22
    will be performed.
 *======================================================================*/
    CSBoolean IsOnePortSParametersEnabled() const;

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
        FILE* fp                        // [in] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    Set the width of the band to measure. This is typically used in
    conjunction with "SetMeasurementFrequency()". These two functions
    specify the center and width of the frequency spectrum to return.
 *======================================================================*/
    void SetMeasurementBandwidth
    (
        CSFloat64 bandwidth             // [in] Measurement bandwidth
    );

/*======================================================================*
    Set the center of the band to measure. This is typically used in
    conjunction with "SetMeasurementBandwidth( )". These two functions
    specify the center and width of the frequency spectrum to return.
 *======================================================================*/
    void SetMeasurementFrequency
    (
        CSFloat64 frequency             // [in] Measurement frequency
    );

/*======================================================================*
    This sets the range of frequencies that SParameters will be generated
    for. The center frequency (SetMeasurementFrequency) should be somewhere
    between the low and the high specified here.
 *======================================================================*/
    void SetMeasurementFrequencyRange
    (
        CSFloat64 lowestFrequency,      // [in] The lowest frequency to measure
        CSFloat64 highestFrequency      // [in] The hightest frequency to measure
    );

/*======================================================================*
    By default, one-port S Parameters are turned off - S11, S12, S21, and S22
    are all performed. To turn one-port S Parameters on, pass "true" into
    this function. This will cause only S11 to be performed.
 *======================================================================*/
    void SetOnePortSParameters
    (
        CSBoolean onePortFlag           // [in] "true"  = perform only S11
    );                                  //      "false" = perform full S Parameters

/*======================================================================*
    Set the band of interest. Specify the beginning and ending frequencies to
    measure.
 *======================================================================*/
    void SetResultBand
    (
        CSFloat64 lowestFrequency,      // [in] low end of the band
        CSFloat64 highestFrequency      // [in] upper end of the frequency
    );

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFSParameters
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr                    // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFSParameters();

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
        const CSString& indent,         // [in] indent level
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope code
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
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

    friend CSMeasurement* CreateClientRFSParameters
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );

    RFSParametersData*  m_pData;
};



/*======================================================================*
    Create a RFSParameters measurement

    RFSParametersPtr pSP = CreateRFSParameters("SPar", pMG);
    pSP->AnyRFSParametersFunction();
 *======================================================================*/
RFSParametersPtr RFAPI_LINKSPEC CreateRFSParameters
(
    const CSChar* name,                 // [in] name specified by user
    MGPtr& mgPtr                        // [in] parent MG
);


#endif

