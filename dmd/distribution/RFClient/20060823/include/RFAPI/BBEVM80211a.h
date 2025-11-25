
#ifndef BBEVM80211a_H
#define BBEVM80211a_H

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

class CSDataTree;
class BBEVM80211a;
class BBEVM80211aData;

/*======================================================================*
    Smart pointer to an BBEVM80211a
 *======================================================================*/
typedef CSRefPtr<BBEVM80211a> BBEVM80211aPtr;

/*======================================================================*
    Baseband Error Vector Magnitude (or EVM) is a measurement made on 
    the I and Q outputs of a Device Under Test (DUT). EVM measures how 
    close the I and Q output signals match the modulation constellation.
    
    This particular EVM measurement is for an 802.11a modulated signal. 
    The 802.11a EVM measurement can be used to measure 802.11g EVM as 
    well. 802.11g modulation is the same as 802.11a, except that it is 
    at a different frequency.
    
    The device under test (DUT) generates I and Q signals on it's 
    outputs. EVM makes a time domain acquisition of these signals. It 
    then computes how closely they can be converted back to the 802.11a 
    constellation. The result of this measurement is expressed as a 
    percent. For example, a result of 0.03 indicates that the I and Q 
    output signals from the DUT were within 3% of their correct 
    constellation values.
    
    In addition to giving a single value that represents the modulation 
    quality, this measurement can also give arrays of all the symbols. 
    I and Q symbols are probably not useful during production test, but 
    may be very useful for device characterization or when developing a 
    production test.
 *======================================================================*/
class RFAPI_LINKSPEC BBEVM80211a : public BBMeasurement
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the compute EVM flag
 *======================================================================*/
    CSBoolean GetComputeEVM() const;

/*======================================================================*
    Returns the compute EVM by frequency flag
 *======================================================================*/
    CSBoolean GetComputeEvmByFrequency() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    I symbols. The I symbols are the first dimension of the 
    two-dimensional I and Q system. Typically I represents the 
    left-right axis and Q represents the up-down axis. When one I symbol 
    is paired with one Q symbol it specifies one point on a 
    two-dimensional coordinate system.
    
    Because the number of I symbols can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.
 *======================================================================*/
    CSFloat32* GetCorrISymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    Q symbols. The Q symbols are the second dimension of the 
    two-dimensional I and Q system. Typically Q represents the up-down 
    axis and I represents the left-right axis. When one Q symbol is 
    paired with one I symbol it specifies one point on a two-dimensional 
    coordinate system.
    
    Because the number of Q symbols can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.
 *======================================================================*/
    CSFloat32* GetCorrQSymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the head dsp guard band (in units of seconds)
 *======================================================================*/
    CSFloat32 GetDspGuardBandHead() const;

/*======================================================================*
    Get the tail dsp guard band (in units of seconds)
 *======================================================================*/
    CSFloat32 GetDspGuardBandTail() const;

/*======================================================================*
    Returns elapsed time
 *======================================================================*/
    CSFloat64 GetElapsedTime
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function returns a single value for EVM. It is returned as an 
    error percentage. For example, the value 0.03 represents 3% error. 
    An error percentage of zero indicates that all of the symbols were 
    in exactly the right location. The 3% error example indicates that 
    on average the symbols were within 3% of their correct locations.
 *======================================================================*/
    CSFloat32 GetEVM
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;


/*======================================================================*
    Returns a pointer to the EVM by frequency result bins
 *======================================================================*/
    CSFloat32* GetEvmByFrequencyPtr
    (
        CSUInt32 site = 0           // [in] optional site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the time window for frame start (for 802.11a)
 *======================================================================*/
    CSFloat64 GetFrameStartWindow() const;

/*======================================================================*
    This function returns the I and Q symbol rate. It is expressed in 
    symbols per second. This rate will change based on which modulation 
    standard is being used. If the modulation standard is kept the same 
    this value will not change from measurement to measurement.
 *======================================================================*/
    CSFloat64 GetIQSymbolRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the sample rate of the IQ waves
 *======================================================================*/
    CSFloat64 GetIQWaveSampleRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;
END_INTERNAL_USE

/*======================================================================*
    Get which receiver will be used to capture the I data for the
    measurement.  This defaults to the first baseband receiver if the set
    function is not called.  The receiver must be a baseband receiver.
    Different receivers must be used for I and Q, but this cannot be
    checked until we setup the measurement.
 *======================================================================*/
    PhysicalReceiver GetIReceiver() const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    I symbols. The I symbols are the first dimension of the 
    two-dimensional I and Q system. Typically I represents the 
    left-right axis and Q represents the up-down axis. When one I symbol 
    is paired with one Q symbol it specifies one point on a 
    two-dimensional coordinate system.
    
    Because the number of I symbols can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.

    Note: The I symbols returned by this function have not been rotated 
    or corrected. In order to get I symbols that have been properly 
    rotated and corrected to the 802.11a symbol locations use the 
    GetCorrISymbolsPtr() function.
 *======================================================================*/
    CSFloat32* GetISymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns a pointer to the I wave array
 *======================================================================*/
    CSFloat32* GetIWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of frames
 *======================================================================*/
    CSUInt32 GetNumFrames() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of symbols that are being returned 
    by the GetISymbolsPtr(), GetCorrISymbolsPtr(), GetQSymbolsPtr(), and 
    GetCorrQSymbolsPtr() functions. This is proportional to the number 
    of frames requested times the number of symbols per frame. If I and 
    Q symbols were not requested, then this function will return zero.
 *======================================================================*/
    CSUInt32 GetNumIQSymbols
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the number of IQ Wave points
 *======================================================================*/
    CSUInt32 GetNumIQWavePoints
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the number of symbols per frame (for 802.11a)
 *======================================================================*/
    CSUInt32 GetNumSymbolsPerFrame() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of symbols processed. This is 
    proportional to the number of frames requested times the number of 
    symbols per frame. This is the number of 802.11a symbols that were 
    used in computing the single EVM value.
 *======================================================================*/
    CSUInt32 GetNumSymbolsProcessed
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Get which receiver will be used to capture the Q data for the
    measurement.  This defaults to the second baseband receiver if the set
    function is not called.  The receiver must be a baseband receiver.
    Different receivers must be used for I and Q, but this cannot be
    checked until we setup the measurement.
 *======================================================================*/
    PhysicalReceiver GetQReceiver() const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    Q symbols. The Q symbols are the second dimension of the 
    two-dimensional I and Q system. Typically Q represents the up-down 
    axis and I represents the left-right axis. When one Q symbol is 
    paired with one I symbol it specifies one point on a two-dimensional 
    coordinate system.
    
    Because the number of Q symbols can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.
    
    Note: The Q symbols returned by this function have not been rotated 
    or corrected. In order to get Q symbols that have been properly 
    rotated and corrected to the 802.11a symbol locations use the 
    GetCorrQSymbolsPtr() function.
 *======================================================================*/
    CSFloat32* GetQSymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns a pointer to the Q wave array
 *======================================================================*/
    CSFloat32* GetQWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the receiver that the acquisition was made on.
 *======================================================================*/
    PhysicalReceiver GetReceiver
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    Returns the request IQ Symbols flag
 *======================================================================*/
    CSBoolean GetRequestIQSymbols() const;

/*======================================================================*
    Returns the request IQ Waves flag
 *======================================================================*/
    CSBoolean GetRequestIQWaves() const;

/*======================================================================*
    load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree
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
        FILE* fp
    );
END_INTERNAL_USE

/*======================================================================*
    This function specifies whether or not the single EVM result is 
    computed or not. If set to false, an EVM result will not be computed. 
    If set to true, an EVM result will be computed and available after 
    execute. If the measurement is set to not compute EVM, it is still 
    possible to return the demodulated I and Q symbols from the modulated 
    waveform.
    
    Setting this to false (do NOT compute EVM) may be useful during the 
    debugging phase of test development. It may also be useful during 
    device characterization when the user is interested primarily in 
    the demodulated symbols that the DUT is producing.
    
    During production test this should be set to true (DO compute EVM): 
    the EVM result is a single value that must be within specifications.
 *======================================================================*/
    void SetComputeEVM
    (
        CSBoolean computeEVM
    );

/*======================================================================*
 *======================================================================*/
    void SetComputeEvmByFrequency
    (
        CSBoolean computeEvmByFrequency
    );

/*======================================================================*
    Internal processing by the 802.11a EVM measurement includes some 
    digital filtering. One problem with digital filters is that they can 
    "ring" when used on discontinuous signals such as the beginning of a 
    time domain acquisition. This function allows the user to increase 
    the sample time at the beginning of the acquisition and then discard 
    the "ringing" portion of the filtered data after it's been digitally 
    filtered.

    Increasing the DSP Guardband Head reduces or eliminates "ringing" at 
    the beginning of the demodulated signal. Decreasing or eliminating 
    the DSP Guardband Head increases the "ringing" at the beginning of 
    the demodulated signal.
 *======================================================================*/
    void SetDspGuardBandHead
    (
        CSFloat32 dspGuardBandHead_s
    );

/*======================================================================*
    Internal processing by the 802.11a EVM measurement includes some 
    digital filtering. One problem with digital filters is that they can 
    "ring" when used on discontinuous signals such as the ending of a 
    time domain acquisition. This function allows the user to increase 
    the sample time at the end of the acquisition and then discard the 
    "ringing" portion of the filtered data after it's been digitally 
    filtered.
    
    Increasing the DSP Guardband Tail reduces or eliminates "ringing" at 
    the end of the demodulated signal. Decreasing or eliminating the DSP 
    Guardband Tail increases the "ringing" at the end of the demodulated 
    signal.
 *======================================================================*/
    void SetDspGuardBandTail
    (
        CSFloat32 dspGuardBandTail_s
    );

/*======================================================================*
    802.11a (and 802.11g) modulated signals are divided into frames. 
    Each frame begins with one short training sequence and two long 
    training sequences. These three training sequences are used to 
    calibrate frequencies, power levels, and phases.
    
    This function allows the user to specify how much acquisition time 
    the EVM measurement should use to search for the training sequences.
    
    During development it is probable that this parameter will start at 
    a relatively large value. By also adjusting the trigger address of 
    the modulated stimulus so that the acquisition begins just before 
    the training sequences, the SetFrameStartWindow() parameter can be 
    greatly reduced.
    
    Larger values of SetFrameStartWindow() will increase the probability 
    of finding the three training sequences, but will cause the 
    measurement to take more time to execute. Smaller values of 
    SetFrameStartWindow() will decrease the probability of finding the 
    three training sequences, but will cause the measurement to take 
    less time to execute. In order to find the training sequences with 
    a small value of SetFrameStartWindow(), adjust the trigger address 
    of the modulates stimulus such that the acquisition begins just 
    before the training sequence.
 *======================================================================*/
    void SetFrameStartWindow
    (
        CSFloat64 frameStartWindow_s
    );

/*======================================================================*
    Set which receiver will be used to capture the I data for the
    measurement.  This defaults to the first baseband receiver if this
    function is not called.  The receiver must be a baseband receiver.
    Different receivers must be used for I and Q, but this cannot be
    checked until we setup the measurement.
 *======================================================================*/
    void SetIReceiver
    (
        PhysicalReceiver receiver
    );

/*======================================================================*
    802.11a (and 802.11g) modulated signals are divided into frames. 
    Each frame begins with one short training sequence and two long 
    training sequences. These three training sequences are used to 
    calibrate frequencies, power levels, and phases. The training 
    sequences are followed by a number of symbols. The three training 
    sequences and the symbols make up an entire frame.
    
    This function allows the user to specify how many frames are to be 
    used when computing EVM. Using more frames to compute EVM will 
    cause the EVM result to be more accurate and stable, but will take 
    more time to execute. Using fewer frames to compute EVM will take 
    less time to execute, but will cause the EVM result to be less 
    accurate and stable.
 *======================================================================*/
    void SetNumFrames
    (
        CSUInt32 numFrames
    );

/*======================================================================*
    802.11a (and 802.11g) modulated signals are divided into frames. 
    Each frame begins with one short training sequence and two long 
    training sequences. These three training sequences are used to 
    calibrate frequencies, power levels, and phases. The training 
    sequences are followed by a number of symbols. The three training 
    sequences and the symbols make up an entire frame.
    
    The number of symbols per frame is not fixed. It can vary. For 
    testing purposes, however, it is strongly recommended to use a 
    modulation file where all the frames have the same number of symbols.
    
    This function allows the user to specify how many symbols are in each 
    frame. The value specified should match the modulation file that is 
    being sent to the DUT input.
 *======================================================================*/
    void SetNumSymbolsPerFrame
    (
        CSUInt32 numSymbolsPerFrame
    );

/*======================================================================*
    Set which receiver will be used to capture the Q data for the
    measurement.  This defaults to the second baseband receiver if this
    function is not called.  The receiver must be a baseband receiver.
    Different receivers must be used for I and Q, but this cannot be
    checked until we setup the measurement.
 *======================================================================*/
    void SetQReceiver
    (
        PhysicalReceiver receiver
    );

/*======================================================================*
    An intermediate result of 802.11a (and 802.11g) EVM are the I and Q 
    symbols that the DUT produces. These I and Q symbols are then used 
    to compute a single EVM value.
    
    This function allows the user to specify whether or not the 
    measurement should also return the (intermediate) I and Q symbols as 
    part of the measurement results. If this is set to false (do NOT 
    return I and Q symbols) EVM can still be computed - the actual I and 
    Q symbols that were used to compute the one EVM value will not be 
    returned or available to the user. By not returning the I and Q 
    symbols, the measurement will take slightly less time to run. If 
    this is set to true (DO return I and Q symbols) the actual I and Q 
    symbols that were used to compute the one EVM value will be 
    returned and available to the user.
    
    Note: EVM measurements of other modulation standards (802.11b, GSM) 
    allow the user to retrieve the I and Q "waves" which include the 
    transitions between different symbol locations. Because of the 
    nature of 802.11a (and 802.11g) these transitions do not exist and 
    therefore are not available. The SetRequestIQSymbols() function 
    requests the I and Q values only when they are at symbol locations.
 *======================================================================*/
    void SetRequestIQSymbols
    (
        CSBoolean requestIQSymbols
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Sets the request IQ Waves flag
 *======================================================================*/
    void SetRequestIQWaves
    (
        CSBoolean requestIQWaves
    );

/*======================================================================*
    Write the state to a string
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,       // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    );
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    BBEVM80211a
    (
        const CSChar* name,         // [in] name of measurement (should be unique)
        MGPtr& mgPtr                // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~BBEVM80211a();

/*======================================================================*
    Update the settings (previous = current)
    You must call the base class version of this inside your implementation
 *======================================================================*/
    void CommitChanges();

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    CSBoolean HandleToken
    (
        const CSString& token,      // [in] current token
        CSTokenizer& tkz            // [in] tokenizer to load from
    );

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    void ProcessResult
    (
        CSTokenizer& tkz,           // [in] tokenizer for input
        CSUInt32 siteNumber         // [in] site that these results apply to
    );

private:

    friend CSMeasurement* CreateClientBBEVM80211a
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    BBEVM80211aData*  m_pData;
};



/*======================================================================*
    Create a BBEVM80211a measurement

    BBEVM80211aPtr pEVM80211a = CreateBBEVM80211a("EVM80211a", pMG);
    pEVM80211a->AnyBBEVM80211aFunction();
 *======================================================================*/
BBEVM80211aPtr RFAPI_LINKSPEC CreateBBEVM80211a
(
    const CSChar* name,             // [in] name specified by user
    MGPtr& mgPtr                    // [in] parent MG  
);

#endif 

