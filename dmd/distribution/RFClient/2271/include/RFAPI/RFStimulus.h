
#ifndef RFStimulus_H
#define RFStimulus_H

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

#include "RFAPILibrary.h"    // Place before all other Credence header files!
#include "MeasDefs.h"
#include "RFTools/CSList.h"
#include "RFTools/CSTypes.h"
#include <stdio.h>

class CSDataTree;
class CSStatus;
class CSString;
class CSTokenizer;
class RFMeasurementHost;
class RFStimulusData;

typedef enum
{
    SOURCE_TYPE_CW = 0,
    SOURCE_TYPE_MODULATED,
    SOURCE_TYPE_TWO_TONE,
    SOURCE_MAX_TYPE
} RFSourceType;

/*======================================================================*
    An RF stimulus is a signal created by a signal generator and  routed 
    to an RF port that must be present while a measurement is being 
    performed. As many as MAX_RF_SOURCES (defined in RFAPI/MeasDefs.h, 
    currently 8) may be associated with a single measurement.

    A stimulus may be used in two ways. Typically, a stimulus will be 
    associated with a measurement. A stimulus may also be used 
    independently of measurements via the Go and Stop functions. When 
    used in this manner, the user will directly control the RF source.

    The settings for standalone stimuli are not applied until either 
    Go or Stop is called.  The settings for measurement-based stimuli 
    are not applied until either Arm or Execute is called on the 
    measurement group.
 *======================================================================*/
class RFAPI_LINKSPEC RFStimulus : public CSLinkT<RFStimulus>
{

public:

/*======================================================================*
    Constructor
    To create a new RFStimulus, use the RFStimulus constructor. The 
    constructor takes one optional argument-a pointer to the 
    RFMeasurementHost. This pointer is only necessary if the stimulus 
    will not be associated with a measurement (i.e., using Go and Stop 
    instead of CopyStimulus).
 *======================================================================*/
    RFStimulus
    (
        RFMeasurementHost* pHost = 0      // [in]RFMeasurementHost to which we are connected
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    CW Fat Constructor
    This constructor ensures you have specified everything needed for CW RFStimulus
    RFMeasurementHost must be specified if you want to do Stop/Go
 *======================================================================*/
    RFStimulus
    (
        SourceIndex sourceIndex,        // [in] index of the source (SOURCE_RF1, etc)
        PhysicalPort port,              // [in] port number where the source will go
        CSFloat64 carrierFrequency_Hz,  // [in] carrier frequency
        CSFloat32 power_dBm,            // [in] power level
        RFMeasurementHost* pHost=0      // [in] RFMeasurementHost to which we are connected
    );

/*======================================================================*
    Modulated Fat Constructor
    This constructor ensures you have specified everything needed for modulated RFStimulus
    RFMeasurementHost must be specified if you want to do Stop/Go
    All addresses are zero based.
    The waveform is looped continuously when turned on.
    The wavefrom plays from waveformStartAddress to waveformStopAddress (inclusive)
 *======================================================================*/
    RFStimulus
    (
        SourceIndex sourceIndex,        // [in] index of the source (SOURCE_RF1, etc)
        PhysicalPort port,              // [in] port number where the source will go
        CSFloat64 carrierFrequency_Hz,  // [in] carrier frequency
        CSFloat32 power_dBm,            // [in] power level
        const CSChar* waveformName,     // [in] name of the waveform file (on local machine)
        CSUInt32 triggerAddress,        // [in] address of the trigger (zero based)
        CSUInt32 waveformStartAddress,  // [in] address of the waveform where playing starts
        CSUInt32 waveformStopAddress,   // [in] address of the waveform where playing stops
        RFMeasurementHost* pRFMeasurementHost=0 // [in][optional] RFMeasurementHost to which we are connected
    );

/*======================================================================*
    Two-tone CW Fat Constructor
    This constructor ensures you have specified everything needed for two-tone CW RFStimulus
    RFMeasurementHost must be specified if you want to do Stop/Go
 *======================================================================*/
    RFStimulus
    (
        PhysicalPort port,                      // [in]
        CSFloat64 carrierFrequency_Hz,          // [in]
        CSFloat32 power_dBm,                    // [in]
        CSFloat64 secondFrequency_Hz,           // [in]
        CSFloat32 secondPower_dBm,              // [in]
        RFMeasurementHost* pRFMeasurementHost=0 // [in][optional] RFMeasurementHost to which we are connected
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    RFStimulus
    (
        const RFStimulus& source        // [in] object to copy
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~RFStimulus();

/*======================================================================*
    Assignment operator
    Returns: ref to RFStimulus (can be chained)
 *======================================================================*/
    RFStimulus& operator=
    (
        const RFStimulus& source        // [in] object to copy
    );

/*======================================================================*
    Comparison operator
    Returns: true if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator==
    (
        const RFStimulus& source        // [in] object to compare
    ) const;

/*======================================================================*
    Comparison operator
    Returns: false if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator!=
    (
        const RFStimulus& source        // [in] object to compare
    ) const;

/*======================================================================*
    Disable the use of the stimulus
 *======================================================================*/
    void Disable();

/*======================================================================*
    Enable the use of the stimulus
 *======================================================================*/
    void Enable();

/*======================================================================*
    Get the 2nd frequency for two tone
    Returns: frequency as a reference
 *======================================================================*/
    CSFloat64 Get2ndFrequency() const;

/*======================================================================*
    Get the 2nd power for two tone
 *======================================================================*/
    CSFloat32 Get2ndPower_dBm() const;

/*======================================================================*
    Get the carrier frequency on the RFStimulus
    Returns: frequency as a reference
 *======================================================================*/
    CSFloat64 GetCarrierFrequency() const;

/*======================================================================*
    get the minimum settling time for this stimulus (in seconds)
 *======================================================================*/
    CSFloat64 GetMinimumSettlingTime_s() const;

/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the port.
    Returns: PhysicalPort
 *======================================================================*/
    PhysicalPort GetPort() const;

/*======================================================================*
    Get the port name
 *======================================================================*/
    const CSChar* GetPortName() const;

/*======================================================================*
    Get the power on the RFStimulus
 *======================================================================*/
    CSFloat32 GetPower_dBm() const;

/*======================================================================*
    Get the RFMeasurementHost pointer
 *======================================================================*/
    RFMeasurementHost* GetRFMeasurementHost() const;

/*======================================================================*
    Get the desired source
    See SourceIndex in MeasDefs.h
 *======================================================================*/
    SourceIndex GetSourceIndex() const;

/*======================================================================*
    Get the name of the source
    This is only set when the stimulus is used for multi-site
 *======================================================================*/
    const CSChar* GetSourceName() const;

/*======================================================================*
    Get the Start Address on the RFStimulus
 *======================================================================*/
    CSUInt32 GetStartAddress() const;

/*======================================================================*
    Get the Stop Address on the RFStimulus
 *======================================================================*/
    CSUInt32 GetStopAddress() const;

/*======================================================================*
    Get the Trigger Address on the RFStimulus
 *======================================================================*/
    CSUInt32 GetTriggerAddress() const;

/*======================================================================*
    Get the Trigger Source on the RFStimulus
 *======================================================================*/
    TriggerSource GetTriggerSource() const;

/*======================================================================*
    Get the source type on the RFStimulus (See enum)
 *======================================================================*/
    RFSourceType GetType() const;

/*======================================================================*
    Get the source type based on a string
 *======================================================================*/
    static RFSourceType GetType
    (
        const CSChar* typestr
    );

/*======================================================================*
    Get the source type on the RFStimulus as a string(See enum)
 *======================================================================*/
    const CSChar* GetTypeString() const;

/*======================================================================*
    Get the source type as a string(See enum)
 *======================================================================*/
    static const CSChar* GetTypeString
    (
        RFSourceType type
    );

/*======================================================================*
    Get the Waveform on the RFStimulus (for modulated signals)
 *======================================================================*/
    const CSChar* GetWaveformName() const;

/*======================================================================*
    Get the waveform start mode
    Returns:
        WSM_UNTRIGGERED
        WSM_TRIGGER_IN
 *======================================================================*/
    WaveformStartMode GetWaveformStartMode() const;
END_INTERNAL_USE

/*======================================================================*
    The Go function is only used for a stimulus that is not associated 
    with a measurement. The function will make all of the stimulus 
    settings effective on the appropriate RF sources and turn on RF 
    power on all associated sources.  The function does not wait for 
    sources to settle.  The measurement group Arm and Execute functions 
    will wait for all sources (measurement-based and standalone) to 
    settle before arming or acquiring data, respectively.  For 
    standalone stimuli, Go and Stop function calls are the only time 
    that stimulus settings are sent to the MVNA-they are not sent with 
    the individual function calls.
 *======================================================================*/
    void Go();

BEGIN_INTERNAL_USE
/*======================================================================*
    Return true if enabled
 *======================================================================*/
    CSBoolean IsEnabled() const;

/*======================================================================*
    Is this stimulus locked?
 *======================================================================*/
    CSBoolean IsLocked() const;

END_INTERNAL_USE

/*======================================================================*
    By default, all sources are turned off after a measurement group is 
    executed.  This protects DUTs from unintended inputs.  To override 
    this default behavior, call this function.  This function only 
    applies to stimuli that are associated with measurments (via the 
    CopyStimulus function) or unlocked standalone stimuli.  Locked 
    standalone stimuli are not automatically turned off after 
    measurement group execution.
 *======================================================================*/
    void LeaveOnAfterMG();

BEGIN_INTERNAL_USE
/*======================================================================*
    load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] pointer to data tree
    );

/*======================================================================*
    Load values from a tokenizer
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz                // [in] tokenizer to load from
    );
END_INTERNAL_USE

/*======================================================================*
    This function is only valid with standalone stimuli.  It prevents 
    the arming or execution of a measurement group from altering the 
    stimulus settings.  This function will not take effect until either 
    Go or Stop is called.  It is an error to associate a locked stimulus 
    with a measurement using the CopyStimulus function.  By default, 
    stimuli are unlocked.
 *======================================================================*/
    void Lock();

BEGIN_INTERNAL_USE
/*======================================================================*
    save to a datatree
 *======================================================================*/
    void Save
    (
        CSDataTree* pTree // [in] pointer to data tree
    ) const;

/*======================================================================*
    save to a file
 *======================================================================*/
    void SaveAsCode
    (
        FILE* fp,                       // [in] pointer to open FILE
        CSString indent                 // [in] current indent level
    ) const;

/*======================================================================*
    save as code to buffers
 *======================================================================*/
    void SaveAsCode
    (
        CSString& setupBuffer,          // [in, out] buffer for setup code
        CSString indent
    ) const;
END_INTERNAL_USE

/*======================================================================*
    The Set2ndFrequency function sets the carrier frequency of the 
    secondary RF source when a two-tone stimulus is used. It is not used 
    for all other stimulus types.  The only signal generators that can 
    be two-toned are SOURCE_RF1 and SOURCE_RF3.  This function will set 
    the frequency for SOURCE_RF3.
 *======================================================================*/
    void Set2ndFrequency
    (
        CSFloat64 frequency             // [in] 2nd tone frequency in Hz
    );

/*======================================================================*
    The Set2ndPower_dBm function sets the power level (in dBm) of the 
    secondary RF source when a two-tone stimulus is used.. It is not 
    used for all other stimulus types.  The only signal generators that 
    can be two-toned are SOURCE_RF1 and SOURCE_RF3.  This function will 
    set the power level for SOURCE_RF3.
 *======================================================================*/
    void Set2ndPower_dBm
    (
        CSFloat32 power_dBm             // [in] 2nd tone power level in dBm
    );

/*======================================================================*
    This function sets the carrier frequency of the signal generator.  
    It applies to all types of RF stimuli (CW, modulated, and two-tone).  
    For a two-tone stimulus, it applies to SOURCE_RF1.  This function 
    must be called for each RF stimulus.  
 *======================================================================*/
    void SetCarrierFrequency
    (
        CSFloat64 carrierFrequency      // [in] carrier frequency in Hz
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the RF source up for list data
 *======================================================================*/
    void SetListData
    (
        CSUInt32 nElements,
        const CSFloat64* frequencies,
        const CSFloat32* powers,
        CSStatus& status
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets a minimum settling time which may extend the 
    amount of time the RF software will wait for a source to settle.  
    This function is used to ensure that a settling time requirement is 
    satisfied that is not provided to the RF software through another 
    means.  For example, this can force the system to wait for a DUT to 
    respond to a stimulus and reach steady state.  This system will wait 
    the greater of this time and the settling time identified in the 
    driver file for the given signal generator. If this function is not 
    called, the minimum settling time defaults to 0.
 *======================================================================*/
    void SetMinimumSettlingTime_s
    (
        CSFloat64 minimumSettlingTime_s // [in] minimum settling time (sec)
    );

/*======================================================================*
    This function assigns a name for the stimulus.  This name is used in 
    error and log messages.
 *======================================================================*/
    void SetName
    (
        const CSChar* name              // [in] name
    );

/*======================================================================*
    The SetPower_dBm function sets the power level (in dBm) of the 
    signal generator.  The user specifies the desired power level at the 
    DUT site and the system sets the signal generator appropriately 
    based on the loaded scalar correction file.  This function must be 
    called for each RF stimulus.  
 *======================================================================*/
    void SetPower_dBm
    (
        CSFloat32 power_dBm              // [in] source power level (dBm)
    );

/*======================================================================*
    This function provides a pointer to the RF measurement host to the 
    stimulus, which allows the stimulus to be used in standalone mode.  
    This pointer can also be provided when the stimulus is created (see 
    RFStimulus constructor).
 *======================================================================*/
    void SetRFMeasurementHost
    (
        RFMeasurementHost* pHost        // [in] new RFMeasurementHost pointer
    );

/*======================================================================*
    The source index specifies which RF signal generator will be used 
    for the stimulus.  This function must be called for each RF stimulus.  
    Valid values are defined in RFAPI/MeasDefs.h and are currently:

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
    void SetSourceIndex
    (
        SourceIndex index               // [in] new source index
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the source name
    This is only used to set the name of the source when used
    for multi-site. This is the name of the source that will be
    used in the site map
 *======================================================================*/
    void SetSourceName
    (
        const CSChar* sourceName        // [in] new source name
    );
END_INTERNAL_USE

/*======================================================================*
    This function specifies the RF port to which the stimulus signal is 
    routed. This function must be called for each RF stimulus.  Valid 
    values are defined in RFAPI/MeasDefs.h and are currently:

    <pre>
    PORT_RF1
    PORT_RF2
    PORT_RF3
    PORT_RF4
    PORT_RF5
    PORT_RF6
    PORT_RF7
    PORT_RF8
    </pre>
 *======================================================================*/
    void SetSourcePort
    (
        PhysicalPort portNumber         // [in] The port number
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the port to which this RFStimulus is attached
 *======================================================================*/
    void SetSourcePort
    (
        const CSChar* portName          // [in] The port name (Multisite)
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the beginning of the waveform data that the RFIQ 
    board will send to the RF signal generator (for modulation) and then 
    on to the DUT. The address is simply the order of the data in the 
    waveform file. The address is a zero-based number, so the first 
    possible address is 0, which corresponds to the first data value in 
    the waveform file.  If this function is not called, the start 
    address will default to 0. The address only has effect when the RF 
    stimulus is a modulated stimulus.  The start address specified must 
    be between 0 and the stop address.
 *======================================================================*/
    void SetStartAddress
    (
        CSUInt32 address                // [in] Start address
    );

/*======================================================================*
    This function sets the end of the waveform data that the RFIQ board 
    will send to the RF signal generator (for modulation) and then on to 
    the DUT. The address is simply the order of the data in the waveform 
    file. The address is a zero-based number, so the first possible 
    address is 0, which corresponds to the first data value in the 
    waveform file.  If this function is not called, the stop address 
    will default to the last data value in the file. The address only 
    has effect when the RF stimulus is a modulated stimulus.  The stop 
    address specified must be between the start address and the end of 
    the file.
 *======================================================================*/
    void SetStopAddress
    (
        CSUInt32 address                // [in] Stop address
    );

/*======================================================================*
    This function sets the address at which the RFIQ board will generate 
    a trigger signal when playing a waveform.  This signal will be 
    routed based on the settings set using the RouteTrigger function 
    from the Common Measurement Functions section.  RFIQ triggers are 
    always routed to the RF receivers, so the RouteTrigger function only 
    needs to be called if additional routing is desired.  The address is 
    simply the order of the data in the waveform file. The address is a 
    zero-based number, so the first possible address is 0, which 
    corresponds to the first data value in the waveform file.  If this 
    function is not called, the stop address will default to 20% through 
    the file. The address only has effect when the RF stimulus is a 
    modulated stimulus.
 *======================================================================*/
    void SetTriggerAddress
    (
        CSUInt32 address                // [in] Trigger address
    );

/*======================================================================*
    This function specifies the trigger routing in the RFIQ board 
    itself.  The default setting is TS_TRIGGER_IN, which means that any 
    trigger signals routed to the RFIQ board will be passed through the 
    board and out to the RF receivers.  These signals will also be 
    routed to other destinations specifed by calling the RouteTrigger 
    function.  The trigger source can also be set to TS_WAVEFORM, which 
    causes triggers generated by the waveform trigger address to be 
    output to the RF receivers and other destinations.  Waveform 
    triggering will not work if the trigger source is not set to 
    TS_WAVEFORM.  In addition to being the default, TS_TRIGGER_IN is 
    forced to be the setting for CW and two-tone stimuli.
 *======================================================================*/
    void SetTriggerSource
    (
        TriggerSource triggerSource     // [in] trigger source
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    The SetType function sets the type of the RF stimulus to 
    SOURCE_TYPE_CW, SOURCE_TYPE_MODULATED, or SOURCE_TYPE_TWO_TONE.  
    SOURCE_TYPE_CW is a single sinusoidal signal.  SOURCE_TYPE_MODULATED 
    is an arbitrary waveform generated by the RFIQ board and modulated 
    onto a carrier by a signal generator.  SOURCE_TYPE_TWO_TONE consists 
    of two sinusoidal signals with each one generated by a separate 
    source.  One tone will be generated by SOURCE_RF1 and the other will 
    be generated by SOURCE_RF3.  Two-tone stimuli can only be routed to 
    ports 1 through 4.  Calling this function is equivalent to calling 
    one of the following functions: SetWaveformTypeCW, 
    SetWaveformTypeModulated, or SetWaveformTypeTwoTone.  
    Either SetType or one of these functions should be called for every 
    RF stimulus.  The other functions are preferred.
 *======================================================================*/
    void SetType
    (
        RFSourceType sourceType         // [in] Source type (see enum)
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the name of the waveform file that will be 
    modulated onto the RF carrier.  It is only valid for modulated 
    stimuli. The specified file must be present in the appropriate 
    directory visible to the RF server.  To place a local waveform file 
    on the MVNA, call the RFMeasurementHost function LoadWaveformFile.
 *======================================================================*/
    void SetWaveformName
    (
        const CSChar* name              // [in] name of file on host (no path)
    );

/*======================================================================*
    This function sets the start mode for playing the waveform for a 
    modulated stimulus.  This function has no effect for any other 
    stimulus type.  The start mode defaults to WSM_UNTRIGGERED, which 
    means that the system will start playing the waveform as soon as 
    that part of the stimulus is processed.  This function only needs to 
    be called if the waveform should be started based on a specific 
    trigger signal, which is the WSM_TRIGGER_IN mode.  In order for this 
    "play on trigger" functionality to work correctly, a trigger must be 
    generated by the DUT or another instrument and then routed to the 
    RFIQ board using the RouteTrigger function.
 *======================================================================*/
    void SetWaveformStartMode
    (
        WaveformStartMode waveformStartMode // [in] start mode
    );

/*======================================================================*
    This function sets the type of the RF stimulus to SOURCE_TYPE_CW, 
    which is a single sinusoidal signal.  Either this function or 
    SetWaveformTypeModulated or SetWaveformTypeTwoTone should be called 
    for every RF stimulus.
 *======================================================================*/
    void SetWaveformTypeCW();

/*======================================================================*
    This function sets the type of the RF stimulus to 
    SOURCE_TYPE_MODULATED, which is an arbitrary waveform generated by 
    the RFIQ board and modulated onto a carrier by a signal generator.  
    Either this function or SetWaveformTypeCW or SetWaveformTypeTwoTone 
    should be called for every RF stimulus.  At a minimum, the 
    SetWaveformName function must also be called for this stimulus type 
    to specify the waveform file name.
 *======================================================================*/
    void SetWaveformTypeModulated();

/*======================================================================*
    This function sets the type of the RF stimulus to 
    SOURCE_TYPE_TWO_TONE, which consists of two sinusoidal signals with 
    each one generated by a separate source.  One tone will be generated 
    by SOURCE_RF1 and the other will be generated by SOURCE_RF3.  
    Two-tone stimuli can only be routed to ports 1 through 4.  Either 
    this function or SetWaveformTypeCW or SetWaveformTypeModulated 
    should be called for every RF stimulus.  Set2ndFrequency and 
    Set2ndPower_dBm must be called to set the frequency and level of the 
    second tone.
 *======================================================================*/
    void SetWaveformTypeTwoTone();

/*======================================================================*
    The Stop function is only used for a stimulus that is not associated 
    with a measurement (i.e., a standalone stimulus). This function turn 
    off RF power on all associated RF signal generators.  It will also 
    apply other settings changes, such as lock/unlock and leave on after 
    MG/turn off after MG.  For standalone stimuli, Go and Stop function 
    calls are the only time that stimulus settings are sent to the 
    MVNA-they are not sent with the individual function calls.
 *======================================================================*/
    void Stop() const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Write this as a string
 *======================================================================*/
    void ToString
    (
        CSString&           string,         // [out] Output string
        CSBoolean           forFile,        // [in] True for file, false for copy from host
        const CSString&     indent="    "   // [in] Number of spaces to indent root of stimulus 
    ) const;
END_INTERNAL_USE

/*======================================================================*
    By default, all sources are turned off after a measurement group is 
    executed.  This protects DUTs from unintended inputs.  This function 
    sets the stimulus to follow this default behavior, so it only needs 
    to be called if LeaveOnAfterMG had been called on the stimulus 
    previously.  This function only applies to stimuli that are 
    associated with measurements (via the CopyStimulus function) or 
    unlocked standalone stimuli.  Locked standalone stimuli are not 
    automatically turned off after measurement group execution.
 *======================================================================*/
    void TurnOffAfterMG();

/*======================================================================*
    This function is only valid with standalone stimuli.  It allows the 
    arming or execution of a measurement group to alter the stimulus 
    settings.  This function will not take effect until either Go or 
    Stop is called.  It is an error to associate a locked stimulus with 
    a measurement using the CopyStimulus function.  By default, stimuli 
    are unlocked, so this function only needs to be called if Lock was 
    previously called on the stimulus.
 *======================================================================*/
    void Unlock();

BEGIN_INTERNAL_USE
/*======================================================================*
    Will the stimulus stay on after the MG executes?
 *======================================================================*/
    CSBoolean WillStayOnAfterMG() const;
END_INTERNAL_USE

private:

    RFStimulusData*     m_pData;
    
    void AssertIfNoHost() const;
};

#endif

