
#ifndef RFEVM80211b_H
#define RFEVM80211b_H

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
class RFEVM80211b;
class RFEVM80211bData;

/*======================================================================*
    Smart pointer to an RFEVM80211b
 *======================================================================*/
typedef CSRefPtr<RFEVM80211b> RFEVM80211bPtr;

/*======================================================================*
    Error Vector Magnitude (or EVM) is a measurement made on a modulated 
    signal. Modulated signals contain I and Q data on a carrier. EVM 
    measures how well the modulated signal can be converted back to the 
    original I and Q data that was put onto the carrier.
    
    This particular EVM measurement is for an 802.11b modulated signal.
    
    The device under test (DUT) generates a modulated signal on it's 
    output. EVM makes a time domain acquisition of the output of the 
    DUT. It then separates the I and Q portions of the modulated signal 
    and computes how close they were to the original values that were 
    modulated onto the carrier. The result of this measurement is 
    expressed as a percent. For example, a result of 0.03 indicates 
    that I and Q on the modulated signal coming out of the DUT were 
    within 3% of their correct values.
    
    In addition to giving a single value that represents the modulation 
    quality, this measurement can also give arrays of all the symbols 
    and arrays of the transitions from symbol to symbol. This 
    information is probably not useful during production test, but may 
    be very useful for device characterization or when developing a 
    production test.
 *======================================================================*/
class RFAPI_LINKSPEC RFEVM80211b : public RFMeasurement
{

public:

/*======================================================================*
   Returns the best time delay found when using the time delay search
   method.
 *======================================================================*/
    CSFloat32 GetBestTimeDelay
    (
        CSUInt32 site = 0 // [in] site number for multisite
    ) const;



BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the compute EVM flag
 *======================================================================*/
    CSBoolean GetComputeEVM() const;
END_INTERNAL_USE



/*======================================================================*
    This function returns a pointer to the first element of an array of 
    I symbols. The I symbols are the first dimension of the 
    two-dimensional I and Q system. Typically I represents the left-right 
    axis and Q represents the up-down axis. When one I symbol is paired 
    with one Q symbol it specifies one point on a two-dimensional 
    coordinate system.
    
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
    This function returns the I and Q symbol rate. It is expressed in 
    symbols per second. This rate will change based on which modulation 
    standard is being used. The 802.11b symbol rate is about 270 k 
    symbols per second. This value will not change from measurement to 
    measurement.
 *======================================================================*/
    CSFloat64 GetIQSymbolRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns the I and Q wave sample rate. It is expressed 
    in samples per second. This is the analog to digital sample rate. 
    Currently this sample rate is 65 Mega Samples per Second. This rate 
    will not change based on which modulation standard is being used. It 
    will not change from measurement to measurement.
 *======================================================================*/
    CSFloat64 GetIQWaveSampleRate
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    I symbols. The I symbols are the first dimension of the 
    two-dimensional I and Q system. Typically I represents the left-right 
    axis and Q represents the up-down axis. When one I symbol is paired 
    with one Q symbol it specifies one point on a two-dimensional 
    coordinate system.
    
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
    rotated and corrected to the 802.11b symbol locations use the 
    GetCorrISymbolsPtr() function.
 *======================================================================*/
    CSFloat32* GetISymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    I waves. The I waves are the first dimension of the two-dimensional 
    I and Q system. Typically I represents the left-right axis and Q 
    represents the up-down axis. When one I wave is paired with one Q 
    wave it specifies one point on a two-dimensional coordinate system.
    
    Because the number of I waves can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.
    
    Waves are different than symbols (see above). Symbols happen when 
    I and Q are at specific locations within the constellation. I and Q, 
    however, spend considerable time moving from one symbol location 
    to another. All these intermediate points are included in the array 
    of wave locations. The array of symbol locations do not contain 
    intermediate points. The arrays of symbol locations only contain 
    I and Q values when they are at symbol locations (without the 
    intermediate transitions between different symbol locations).
    
    Note: The I waves returned by this function have not been rotated or 
    corrected.
 *======================================================================*/
    CSFloat32* GetIWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns the number of symbols that are being returned 
    by the GetISymbolsPtr(), GetCorrISymbolsPtr(), GetQSymbolsPtr(), and 
    GetCorrQSymbolsPtr() functions. Often this is the same as the number 
    of symbols requested (see the SetNumSymbolsRequested() function). If 
    I and Q symbols were not requested, then this function will return 
    zero.
 *======================================================================*/
    CSUInt32 GetNumIQSymbols
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns the number of wave points that are being 
    returned by the GetIWavePtr() and GetQWavePtr() functions. If wave 
    points were not requested then this function will return zero.
 *======================================================================*/
    CSUInt32 GetNumIQWavePoints
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns the number of symbols processed. Often this is 
    the same as the number of symbols requested (see the 
    SetNumSymbolsRequested() function). This is the number of 802.11b 
    symbols that were used in computing the single EVM value.
 *======================================================================*/
    CSUInt32 GetNumSymbolsProcessed
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Returns the number of requested symbols
 *======================================================================*/
    CSUInt32 GetNumSymbolsRequested() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    Q symbols. The Q symbols are the second dimension of the 
    two-dimensional I and Q system. Typically q represents the up-down 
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
    rotated and corrected to the 802.11b symbol locations use the 
    GetCorrQSymbolsPtr() function.
 *======================================================================*/
    CSFloat32* GetQSymbolsPtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

/*======================================================================*
    This function returns a pointer to the first element of an array of 
    Q waves. The Q waves are the second dimension of the two-dimensional 
    I and Q system. Typically Q represents the up-down axis and I 
    represents the left-right axis. When one Q wave is paired with one I 
    wave it specifies one point on a two-dimensional coordinate system.
    
    Because the number of Q waves can be large, the system creates an 
    array to hold all the values and then fills the array in. This 
    function returns the memory address of the first element of this 
    array (after it has been created and filled in). The user should 
    create a variable that is a pointer to a CSFloat32. Next, this 
    variable can be assigned the value returned by this function 
    (technically this function returns a pointer to a CSFloat32). 
    Finally, the user's variable can be used as if it were an array 
    (using the "[ ]" notation) to access elements throughout the array.
    
    Waves are different than symbols (see above). Symbols happen when 
    I and Q are at specific locations within the constellation. I and Q, 
    however, spend considerable time moving from one symbol location to 
    another. All these intermediate points are included in the array 
    of wave locations. The array of symbol locations do not contain 
    intermediate points. The arrays of symbol locations only contain 
    I and Q values when they are at symbol locations (without the 
    intermediate transitions between different symbol locations).
    
    Note: The Q waves returned by this function have not been rotated 
    or corrected.
 *======================================================================*/
    CSFloat32* GetQWavePtr
    (
        CSUInt32 site = 0           // [in] site number for multisite
    ) const;

BEGIN_INTERNAL_USE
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
    This function gets the symbol rate for the EVM computation.  The
    default rate is 11e6.
 *======================================================================*/
    CSFloat64 GetSymbolRate() const;

/*======================================================================*
    Returns the time delay (in units of symbols)
 *======================================================================*/
    CSFloat32 GetTimeDelay() const;



/*============================================================================*
   Returns the starting time delay search (in units of symbols). This is used
   to search for the minimum evm. The default is 0.
 *============================================================================*/
    CSFloat32 GetTimeDelaySearchStart() const;



/*============================================================================*
   Returns the ending time delay search (in units of symbols). This is used
   to search for the minimum evm. The default is 1.
 *============================================================================*/
    CSFloat32 GetTimeDelaySearchEnd() const;



/*============================================================================*
   Returns the time delay search increments (in units of symbols). This is
   used to search for the minimum evm. The default is 0.1.
 *============================================================================*/
    CSFloat32 GetTimeDelaySearchStep() const;



/*============================================================================*
   Returns the exit under evm value. If, while searching for the best
   possible evm, a value lower than this is found, searching will stop and
   the lowest evm found will be returned. A lower evm may still exist, but
   search for that evm is stopped before the lowest evm is found.
 *============================================================================*/
    CSFloat32 GetExitUnderEvmValue() const;



/*============================================================================*
   Returns whether or not to use the time delay search algorithm to find the
   minimum evm.
 *============================================================================*/
    CSBoolean GetUseTimeDelaySearch() const;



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
    possible to return the demodulated I and Q signals from the modulated 
    waveform.
    
    Setting this to false (do NOT compute EVM) may be useful during the 
    debugging phase of test development. It may also be useful during 
    device characterization when the user is interested primarily in the 
    demodulated waveforms that the DUT is producing.
    
    During production test this should be set to true (DO compute EVM): 
    the EVM result is a single value that must be within specifications.
 *======================================================================*/
    void SetComputeEVM
    (
        CSBoolean computeEVM
    );

/*======================================================================*
    Internal processing by the 802.11b EVM measurement includes some 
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
    Internal processing by the 802.11b EVM measurement includes some 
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
    This function allows the user to specify how many symbols to use for 
    this EVM measurement. Processing more symbols will give a more 
    accurate and more repeatable EVM values, but will take more time. 
    Processing fewer symbols will take less time, but will be less 
    accurate and less repeatable.
 *======================================================================*/
    void SetNumSymbolsRequested
    (
        CSUInt32 numSymbolsRequested
    );

/*======================================================================*
    When computing EVM, a modulated signal is first demodulated into it's 
    I and Q components and then filtered and decimated. The result is a 
    number of I and Q symbols. These I and Q symbols are then used to 
    compute a single EVM value.
    
    This function allows the user to specify whether or not the 
    measurement should also return the demodulated, decimated I and Q 
    symbols as part of the measurement results. If this is set to false 
    (do NOT return I and Q symbols) EVM can still be computed - the 
    actual I and Q symbols that were used to compute the one EVM value 
    will not be returned or available to the user. By not returning the 
    I and Q symbols, the measurement will take slightly less time to run. 
    If this is set to true (DO return I and Q symbols) the actual I and 
    Q symbols that were used to compute the one EVM value will be 
    returned and available to the user.
    
    Note: The SetRequestIQSymbols() function returns demodulated I and Q 
    data after it has been decimated by the symbol rate. The 
    SetRequestIQWaves() function returns demodulated I and Q data before 
    it has been decimated.
 *======================================================================*/
    void SetRequestIQSymbols
    (
        CSBoolean requestIQSymbols
    );

/*======================================================================*
    When computing EVM, a modulated signal is first demodulated into 
    it's I and Q components and then filtered and decimated. The result 
    is a number of I and Q symbols. These I and Q symbols are then used 
    to compute a single EVM value.
    
    This function allows the user to specify whether or not the 
    measurement should also return the demodulated I and Q waves as part 
    of the measurement results. If this is set to false (do NOT return I 
    and Q waves) EVM can still be computed - the actual I and Q waves 
    that were used to compute the one EVM value will not be returned or 
    available to the user. By not returning the I and Q waves, the 
    measurement will take slightly less time to run. If this is set to 
    true (DO return I and Q waves) the actual I and Q waves that were 
    used to compute the one EVM value will be returned and available to 
    the user.
    
    Note: The SetRequestIQSymbols() function returns demodulated I and Q 
    data after it has been decimated by the symbol rate. The 
    SetRequestIQWaves() function returns demodulated I and Q data before 
    it has been decimated.
 *======================================================================*/
    void SetRequestIQWaves
    (
        CSBoolean requestIQWaves
    );

/*======================================================================*
    This function sets the symbol rate for the EVM computation.  The
    default rate is 11e6, so this function is only required if you want
    to use a different rate, like 1e6 or 2e6.
 *======================================================================*/
    void SetSymbolRate
    (
        CSFloat64 newSymbolRate
    );

/*======================================================================*
    EVM is computed by processing a modulated time domain signal. This 
    signal is demodulated into it's I and Q components, filtered, and 
    decimated.
    
    When the system acquires time domain samples it is probable that the 
    acquisition does not begin at an EVM symbol. That is, the 
    acquisition likely begins somewhere between two symbols.
    
    This function allows the user to specify how long to delay the 
    acquisition before starting the EVM computations. The units is 
    symbols. The valid arguments are in the range of 0 and 1. For 
    example, if acquisitions are occurring when the modulated signal is 
    65% of the way between two symbols, the user could specify a value 
    of 0.35 (35%) to cause the acquisition to delay the additional 35% 
    until the modulated signal is right at the next symbol.
    
    There is no way of knowing where acquisitions are happening between 
    symbols. It is recommended to "play around with" this setting. 
    Start by trying 10% increments (0.0, 0.1, 0.2, 0.3, etc.). Record 
    the EVM values for each of these. Then focus in on the percentage 
    that gives the lowest EVM by trying 1% increments both lower and 
    higher than the 10% increment. For example, if 60% gave the lowest 
    EVM then try values between 55% and 65% by 1% increments.
    
    Note: The system sample rate compared to the 802.11b symbol rate is 
    240 : 1. That is, for every 240 samples that the system makes, only 
    one sample corresponds to a 802.11b symbol. The other 239 samples 
    are transition from one symbol to another.
    
    Note: This function is only meaningful if the time domain 
    acquisition is set up to occur at the same point in the modulated 
    waveform every time. This is accomplished with triggering in either 
    the Baseband Stimulus or the RF Stimulus. If the Baseband Stimulus 
    is used then an additional RouteTrigger() command must also be used. 
    Furthermore, it the time domain acquisition is not set up to occur 
    at the same point in the modulated waveform every time then any EVM 
    measurement made will be meaningless.
 *======================================================================*/
    void SetTimeDelay
    (
        CSFloat32 timeDelay_Symbols
    );



/*============================================================================*
   Sets the starting time delay search (in units of symbols). This is used to
   search for the minimum evm. The default is 0.
 *============================================================================*/
    void SetTimeDelaySearchStart
    (
        CSFloat32 startSearchLocation_symbols // default is 0.0
    );



/*============================================================================*
   Sets the ending time delay search (in units of symbols). This is used to
   search for the minimum evm. The default is 1.
 *============================================================================*/
    void SetTimeDelaySearchEnd
    (
        CSFloat32 endSearchLocation_symbols // default = 1.0
    );



/*============================================================================*
   Sets the time delay search increments (in units of symbols). This is used
   to search for the minimum evm. The default is 0.1.
 *============================================================================*/
    void SetTimeDelaySearchStep
    (
        CSFloat32 searchStep_symbols // default is 0.1
    );



/*============================================================================*
   Sets the exit under evm value. If, while searching for the best possible
   evm, a value lower than this is found, searching will stop and the lowest
   evm found will be returned. A lower evm may still exist, but search for
   that evm is stopped before the lowest evm is found.
 *============================================================================*/
    void SetExitUnderEvmValue
    (
        CSFloat32 acceptableEvmValue
    );



/*============================================================================*
   Sets whether or not to use the time delay search algorithm to find the
   minimum evm.
 *============================================================================*/
    void SetUseTimeDelaySearch
    (
        CSBoolean useTimeDelaySearch
    );



BEGIN_INTERNAL_USE
/*======================================================================*
    Save the data to a string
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
    RFEVM80211b
    (
        const CSChar* name,         // [in] name of measurement (should be unique)
        MGPtr& mgPtr                // [in] parent MG
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~RFEVM80211b();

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

    friend CSMeasurement* CreateClientRFEVM80211b
    (
        const CSChar* keyword,          // [in] keyword used - some measurement might need this
        const CSChar* instanceName,     // [in] name of the instance
        MGPtr& mgPtr                    // [in] parent MG
    );
    
    RFEVM80211bData*  m_pData;
};



/*======================================================================*
    Create a RFEVM80211b measurement

    RFEVM80211bPtr pEVM80211b = CreateRFEVM80211b("EVM80211b", pMG);
    pEVM80211b->AnyRFEVM80211bFunction();
 *======================================================================*/
RFEVM80211bPtr RFAPI_LINKSPEC CreateRFEVM80211b
(
    const CSChar* name,             // [in] name specified by user
    MGPtr& mgPtr                    // [in] parent MG  
);

#endif 

