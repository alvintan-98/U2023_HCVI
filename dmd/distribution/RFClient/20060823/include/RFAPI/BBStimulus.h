
#ifndef BBStimulus_H
#define BBStimulus_H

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
#include "MeasDefs.h"
#include "RFTools/CSList.h"
#include "RFTools/CSTypes.h"

class BBStimulusData;
class CSDataTree;
class CSString;
class CSTokenizer;
class RFMeasurementHost;

/*======================================================================*
    A BB stimulus is a signal created by the baseband arbitrary waveform 
    generator board (BBAWG) and routed through the baseband transition 
    board (BTB) to the DUT site. As many as MAX_BB_SOURCES (defined in 
    RFAPI/MeasDefs.h, currently 4) may be associated with a single 
    measurement.

    A stimulus may be used in two ways. Typically, a stimulus will be 
    associated with a measurement. A stimulus may also be used 
    independently of measurements via the Go and Stop functions. When 
    used in this manner, the user will directly control the BBAWG.

    The settings for standalone stimuli are not applied until either Go 
    or Stop is called.  The settings for measurement-based stimuli are 
    not applied until either Arm or Execute is called on the measurement 
    group.
 *======================================================================*/
class RFAPI_LINKSPEC BBStimulus : public CSLinkT<BBStimulus>
{

public:

/*======================================================================*
    Constructor
    To create a new BBStimulus, use the BBStimulus constructor. The 
    constructor takes one optional argument-a pointer to the 
    RFMeasurementHost. This pointer is only necessary if the stimulus 
    will not be associated with a measurement (i.e., stand alone using Go and Stop 
    instead of CopyStimulus).
 *======================================================================*/
    BBStimulus
    (
        RFMeasurementHost* pHost = 0    // [in] RFMeasurementHost to which we are connected
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Fat Constructor
    This constructor ensures you have specified everything needed for modulated BBStimulus
    RFMeasurementHost must be specified if you want to do Stop/Go (ie: stand alone)
 *======================================================================*/
    BBStimulus
    (
        SourceIndex sourceIndex,        // [in] index of the source (SOURCE_BBIQ1, etc)
        const CSChar* waveformName,     // [in] name of the waveform file
        CSUInt32 triggerAddress,        // [in] address of the trigger (zero based)
        CSUInt32 waveformStartAddress,  // [in] address of the waveform where playing starts
        CSUInt32 waveformStopAddress,   // [in] address of the waveform where playing stops
        RFMeasurementHost* pHost=0      // [in][optional] RFMeasurementHost to which we are connected
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    BBStimulus
    (
        const BBStimulus& source        // [in] object to copy
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~BBStimulus();

/*======================================================================*
    Assignment operator
    Returns: ref to BBStimulus (can be chained)
 *======================================================================*/
    BBStimulus& operator=
    (
        const BBStimulus& source        // [in] object to copy
    );

/*======================================================================*
    Comparison operator
    Returns: true if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator==
    (
        const BBStimulus& source        // [in] object to copy
    ) const;

/*======================================================================*
    Comparison operator
    Returns: false if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator!=
    (
        const BBStimulus& source        // [in] object to copy
    ) const;

/*======================================================================*
    Disable the stimulus
 *======================================================================*/
    void Disable();

/*======================================================================*
    Is DC offset optimized?
    This returns false in the default state.  
    Applies only when using -12 BTB.
 *======================================================================*/
    CSBoolean DCOffsetIsOptimized() const;

/*======================================================================*
    Is dynamic range optimized?
    This returns true in the default state.
 *======================================================================*/
    CSBoolean DynamicRangeIsOptimized() const;

/*======================================================================*
    Enable the stimulus
 *======================================================================*/
    void Enable();

/*======================================================================*
    Get the I channel DC Offset (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetIDCOffset() const;

/*======================================================================*
    Get the I channel frequency (in manually specified waveform)
 *======================================================================*/
    CSFloat64 GetIFrequency() const;

/*======================================================================*
    Get the I channel magnitude (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetIMagnitude() const;

/*======================================================================*
    Get the I channel phase (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetIPhase_deg() const;

/*======================================================================*
    Get the I scale factor
 *======================================================================*/
    CSFloat32 GetIScaleFactor() const;

/*======================================================================*
    get the minimum settling time for this stimulus (in seconds)
 *======================================================================*/
    CSFloat64 GetMinimumSettlingTime_s() const;

/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the Q channel DC Offset (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetQDCOffset() const;

/*======================================================================*
    Get the Q channel frequency (in manually specified waveform)
 *======================================================================*/
    CSFloat64 GetQFrequency() const;

/*======================================================================*
    Get the Q channel magnitude (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetQMagnitude() const;

/*======================================================================*
    Get the Q channel phase (in manually specified waveform)
 *======================================================================*/
    CSFloat32 GetQPhase_deg() const;

/*======================================================================*
    Get the Q scale factor
 *======================================================================*/
    CSFloat32 GetQScaleFactor() const;

/*======================================================================*
    Get the RFMeasurementHost pointer
 *======================================================================*/
    RFMeasurementHost* GetRFMeasurementHost() const;

/*======================================================================*
    Get the scale factors
 *======================================================================*/
    void GetScaleFactors
    (
        CSFloat32 &iScaleFactor,        // [out] I channel scale factor
        CSFloat32 &qScaleFactor         // [out] Q channel scale factor
    ) const;

/*======================================================================*
    Get the source index
    This is the BBIQ Board number (index)
    Returns: SourceIndex
 *======================================================================*/
    SourceIndex GetSourceIndex() const;

/*======================================================================*
    Get the Start Address on the BBStimulus
 *======================================================================*/
    CSUInt32 GetStartAddress() const;

/*======================================================================*
    Get the Stop Address on the stimulus
 *======================================================================*/
    CSUInt32 GetStopAddress() const;

/*======================================================================*
    Get the Trigger Address on the stimulus
 *======================================================================*/
    CSUInt32 GetTriggerAddress() const;

/*======================================================================*
    Get the Trigger Source on the stimulus
 *======================================================================*/
    TriggerSource GetTriggerSource() const;

/*======================================================================*
    Get the Waveform on the stimulus (for modulated signals)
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
    with a measurement (i.e., a standalone stimulus). The function will 
    make all of the stimulus settings effective on the BBAWG and close 
    the relays on the BTB to route the signal to the DUT site.  The 
    function does not wait for sources to settle.  The measurement group 
    Arm and Execute functions will wait for all sources 
    (measurement-based and standalone) to settle before arming or 
    acquiring data, respectively. For standalone stimuli, Go and Stop 
    function calls are the only time that stimulus settings are sent to 
    the MVNA-they are not sent with the individual function calls.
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
    applies to stimuli that are associated with measurements (via the 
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
        CSDataTree* pTree               // [in] data tree to load from
    );

/*======================================================================*
    load from a tokenizer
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

/*======================================================================*
    This function determines whether to use Dc offset.
    This method is applicable only when using the -12 BTB.
    By default, will use dynamic range.
 *======================================================================*/
    void OptimizeDcOffset();

/*======================================================================*
    This function determines whether to use dynamic range.
    This is the only state for non (-12) BTBs and is the default state
    for -12 BTBs.
 *======================================================================*/
    void OptimizeDynamicRange();


BEGIN_INTERNAL_USE
/*======================================================================*
    save to a datatree
 *======================================================================*/
    void Save
    (
        CSDataTree* pTree           // [in] pointer to data tree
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
    This function causes each I value in the waveform file to be 
    multiplied by the given scale factor.  The scale factor for baseband 
    waveforms defaults to 1.0, so this function only needs to be called 
    if the waveform needs to be scaled.  This function allows the user 
    to try waveforms with different amplitudes without having to create 
    a new file for each experiment.
 *======================================================================*/
    void SetIScaleFactor
    (
        CSFloat32 iScaleFactor          // [in] I channel scale factor
    );

/*======================================================================*
    This function sets a minimum settling time which may extend the 
    amount of time the RF software will wait for a source to settle.  
    This function is used to ensure that a settling time requirement is 
    satisfied that is not provided to the RF software through another 
    means.  For example, this can force the system to wait for a DUT to 
    respond to a stimulus and reach steady state.  This system will wait 
    the greater of this time and the settling time identified in the 
    driver file for the given signal generator.  If this function is not 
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
        const CSChar* name              // [in] new name
    );

/*======================================================================*
    This function causes each Q value in the waveform file to be 
    multiplied by the given scale factor.  The scale factor for baseband 
    waveforms defaults to 1.0, so this function only needs to be called 
    if the waveform needs to be scaled.  This function allows the user 
    to try waveforms with different amplitudes without having to create 
    a new file for each experiment.
 *======================================================================*/
    void SetQScaleFactor
    (
        CSFloat32 qScaleFactor          // [in] Q channel scale factor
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
    This is a convenience function which has the same effect as calling 
    SetIScaleFactor and then SetQScaleFactor.
 *======================================================================*/
    void SetScaleFactors
    (
        CSFloat32 iScaleFactor,         // [in] I channel scale factor
        CSFloat32 qScaleFactor          // [in] Q channel scale factor
    );

/*======================================================================*
    This function allows the user to stimulate a DUT with a baseband 
    sine wave without first creating a file.  The user specifies the 
    sine wave parameters for the I and Q data.  This method is an 
    alternative to calling SetWaveformName-one or the other must be 
    used for each BB stimulus.
 *======================================================================*/
    void SetSineWave
    (
        CSFloat32 IMagnitude,           // [in] magnitude of the wave in peak differential volts [0 .. 1]
        CSFloat32 IPhase_deg,           // [in] phase of I (deg)
        CSFloat64 IFrequency_Hz,        // [in] freq of I (Hz)
        CSFloat32 IDCOffset,            // [in] DC offset of I [-1 .. +1]

        CSFloat32 QMagnitude,           // [in] magnitude of the wave in peak differential volts [0 .. 1]
        CSFloat32 QPhase_deg,           // [in] phase of Q (deg)
        CSFloat64 QFrequency_Hz,        // [in] freq of Q (Hz)
        CSFloat32 QDCOffset             // [in] DC offset of Q [-1 .. +1]
    );

/*======================================================================*
    This is a convenience function with the same functionality as the 
    other SetSineWave function except that it has a single parameter to 
    specify the frequency of both I and Q.  Note that the parameters are 
    in a different order than the other function.
 *======================================================================*/
    void SetSineWave
    (
        CSFloat64   Frequency_Hz,       // [in] frequency of I and Q
        CSFloat32   IMagnitude,         // [in] magnitude of I
        CSFloat32   IPhase_deg,         // [in] phase of I
        CSFloat32   IDCOffset,          // [in] DC offset of I
        CSFloat32   QMagnitude,         // [in] magnitude of Q
        CSFloat32   QPhase_deg,         // [in] phase of Q
        CSFloat32   QDCOffset           // [in] DC offset of Q
    );

/*======================================================================*
    The source index specifies which BBAWG will be used for the 
    stimulus.  This function must be called for each BB stimulus.  Since 
    the system currently only supports one BBAWG, the only valid value 
    is SOURCE_BB_IQ1.
 *======================================================================*/
    void SetSourceIndex
    (
        SourceIndex index               // [in] new source index
    );

/*======================================================================*
    This function sets the beginning of the waveform data that the BBAWG 
    will send to the DUT. The address is simply the order of the data in 
    the waveform file. The address is a zero-based number, so the first 
    possible address is 0, which corresponds to the first data value in 
    the waveform file.  If this function is not called, the start 
    address will default to 0. The start address specified must be 
    between 0 and the stop address.
 *======================================================================*/
    void SetStartAddress
    (
        CSUInt32 address                // [in] Start address
    );

/*======================================================================*
    This function sets the end of the waveform data that the BBAWG will 
    send to the DUT. The address is simply the order of the data in the 
    waveform file. The address is a zero-based number, so the first 
    possible address is 0, which corresponds to the first data value in 
    the waveform file.  If this function is not called, the stop address 
    will default to the last data value in the file.  The stop address 
    specified must be between the start address and the end of the file.
 *======================================================================*/
    void SetStopAddress
    (
        CSUInt32 address                // [in] Stop address
    );

/*======================================================================*
    This function sets the address at which the BBAWG will generate a 
    trigger signal when playing a waveform.  This signal will be routed 
    based on the settings set using the RouteTrigger function from the 
    Common Measurement Functions section.  BBAWG triggers are always 
    routed to the BB receivers, so the RouteTrigger function only needs 
    to be called if additional routing is desired.  The address is 
    simply the order of the data in the waveform file. The address is a 
    zero-based number, so the first possible address is 0, which 
    corresponds to the first data value in the waveform file.  If this 
    function is not called, the stop address will default to 20% through 
    the file.
 *======================================================================*/
    void SetTriggerAddress
    (
        CSUInt32 address                // [in] Trigger address
    );

/*======================================================================*
    This function specifies the trigger routing in the BBAWG itself.  
    The default setting is TS_TRIGGER_IN, which means that any trigger 
    signals routed to the BBAWG will be passed through the board and out 
    to the BB receivers.  These signals will also be routed to other 
    destinations specified by calling the RouteTrigger function.  The 
    trigger source can also be set to TS_WAVEFORM, which causes triggers 
    generated by the waveform trigger address to be output to the BB 
    receivers and other destinations.  Waveform triggering will not work 
    if the trigger source is not set to TS_WAVEFORM.
 *======================================================================*/
    void SetTriggerSource
    (
        TriggerSource triggerSource
    );

/*======================================================================*
    This function sets the name of the waveform file that will be used 
    to stimulate the DUT. The specified file must be present in the 
    appropriate directory visible to the RF server.  To place a local 
    waveform file on the MVNA, call the RFMeasurementHost function 
    LoadWaveformFile.  This method is an alternative to calling 
    SetSineWave-one or the other must be used for each BB stimulus.
 *======================================================================*/
    void SetWaveformName
    (
        const CSChar* name              // [in] name of file on host (no path)
    );

/*======================================================================*
    This function sets the start mode for playing the waveform for a 
    baseband stimulus.  This function has no effect for any other 
    stimulus type.  The start mode defaults to WSM_UNTRIGGERED, which 
    means that the system will start playing the waveform as soon as 
    that part of the stimulus is processed.  This function only needs to 
    be called if the waveform should be started based on a specific 
    trigger signal, which is the WSM_TRIGGER_IN mode.  In order for this 
    "play on trigger" functionality to work correctly, a trigger must be 
    generated by the DUT or another instrument and then routed to the 
    BBAWG using the RouteTrigger function.
 *======================================================================*/
    void SetWaveformStartMode
    (
        WaveformStartMode waveformStartMode
    );

/*======================================================================*
    The Stop function is only used for a stimulus that is not associated 
    with a measurement (i.e., a standalone stimulus). This function turn 
    off all associated BBAWGs.  It will also apply other settings 
    changes, such as lock/unlock and leave on after MG/turn off after 
    MG.  For standalone stimuli, Go and Stop function calls are the only 
    time that stimulus settings are sent to the MVNA-they are not sent 
    with the individual function calls.
 *======================================================================*/
    void Stop() const;

BEGIN_INTERNAL_USE
/*======================================================================*
    Write this as a formatted string
 *======================================================================*/
    void ToString
    (
        CSString&           string,     // [out] Output string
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

    BBStimulusData*     m_pData;
    
    void AssertIfNoHost() const;
};

#endif

