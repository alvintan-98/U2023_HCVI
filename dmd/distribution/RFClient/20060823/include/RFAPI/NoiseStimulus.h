
#ifndef NoiseStimulus_H
#define NoiseStimulus_H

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

#include "RFAPILibrary.h" // Place before all other Credence header files!
#include "MeasDefs.h"
#include "RFTools/CSList.h"
#include "RFTools/CSTypes.h"
#include <stdio.h>

class CSDataTree;
class CSString;
class CSTokenizer;
class NoiseStimulusData;
class RFMeasurementHost;

/*======================================================================*
    A noise stimulus is a signal created by a noise diode in a port 
    module and  routed to an RF port. As many as MAX_NOISE_SOURCES 
    (defined in RFAPI/MeasDefs.h, currently 8) may be associated with a 
    single measurement.  A noise stimulus may be either on or off.  It 
    is important to use a noise stimulus in the off state for "cold" 
    noise measurements to ensure that the DUT sees a consistent 
    connection.  If no stimuli are used, the DUT may see a different path 
    with different characteristics that will add errors into the 
    measurement.

    A stimulus may be used in two ways. Typically, a stimulus will be 
    associated with a measurement. A stimulus may also be used 
    independently of measurements via the Go and Stop functions. When 
    used in this manner, the user will directly control the RF source.

    The settings for standalone stimuli are not applied until either Go 
    or Stop is called.  The settings for measurement-based stimuli are 
    not applied until either Arm or Execute is called on the measurement 
    group.
 *======================================================================*/
class RFAPI_LINKSPEC NoiseStimulus : public CSLinkT<NoiseStimulus>
{

public:

/*======================================================================*
    Constructor
    To create a new NoiseStimulus, use the NoiseStimulus constructor. 
    The constructor takes one optional argument-a pointer to the 
    RFMeasurementHost. This pointer is only necessary if the stimulus 
    will not be associated with a measurement (i.e., using Go and Stop 
    instead of CopyStimulus).
 *======================================================================*/
    NoiseStimulus
    (
        RFMeasurementHost* pHost=0      // [in]RFMeasurementHost to which we are connected
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Noise Fat Constructor
    This constructor ensures you have specified everything needed for noise NoiseStimulus
    RFMeasurementHost must be specified if you want to do Stop/Go
 *======================================================================*/
    NoiseStimulus
    (
        PhysicalPort port,
        CSUInt32 noiseOn,
        RFMeasurementHost* pRFHost=0    // [in] RFMeasurementHost to which we are connected
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    NoiseStimulus
    (
        const NoiseStimulus& source     // [in] object to copy
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~NoiseStimulus();

/*======================================================================*
    Assignment operator
    Returns: ref to NoiseStimulus (can be chained)
 *======================================================================*/
    NoiseStimulus& operator=
    (
        const NoiseStimulus& source     // [in] object to compare
    );

/*======================================================================*
    Comparison operator
    Returns: true if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator==
    (
        const NoiseStimulus& source     // [in] object to compare
    ) const;

/*======================================================================*
    Comparison operator
    Returns: false if stimuli are equivalent
 *======================================================================*/
    CSBoolean operator!=
    (
        const NoiseStimulus& source     // [in] object to compare
    ) const;

/*======================================================================*
    for internal use only
 *======================================================================*/
    void Disable();

/*======================================================================*
    for internal use only
 *======================================================================*/
    void Enable();

/*======================================================================*
    Get the minimum settling time for this stimulus (in seconds)
 *======================================================================*/
    CSFloat64 GetMinimumSettlingTime_s() const;

/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    discern the state in which the noise source is
 *======================================================================*/
    CSUInt32 GetNoiseState() const;

/*======================================================================*
    Get the port number
 *======================================================================*/
    PhysicalPort GetPort() const;

/*======================================================================*
    Get the port name
 *======================================================================*/
    const CSChar* GetPortName() const;

/*======================================================================*
    Get the RFMeasurementHost pointer
 *======================================================================*/
    RFMeasurementHost* GetRFMeasurementHost() const;

/*======================================================================*
    Get the desired source
    See SourceIndex in MeasDefs.h
 *======================================================================*/
    SourceIndex GetSourceIndex() const;
END_INTERNAL_USE

/*======================================================================*
    The Go function is only used for a stimulus that is not associated 
    with a measurement (i.e., a standalone stimulus). The function will 
    make all of the stimulus settings effective on the appropriate noise 
    source.  The function does not wait for sources to settle.  The 
    measurement group Arm and Execute functions will wait for all 
    sources (measurement-based and standalone) to settle before arming 
    or acquiring data, respectively. For standalone stimuli, Go and Stop 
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

/*======================================================================*
    Is this stimulus on?
 *======================================================================*/
    CSBoolean IsOn() const;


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
        CSDataTree* pTree               // [in] pointer to data tree
    );

/*======================================================================*
    load from a tokenizer
    throws CSStatus*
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
        CSDataTree* pTree               // [in] pointer to data tree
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
        CSFloat64 minimumSettlingTime_s
    );

/*======================================================================*
    This function assigns a name for the stimulus.  This name is used in 
    error and log messages.
 *======================================================================*/
    void SetName
    (
        const CSChar* name
    );

/*======================================================================*
    Calling this function will cause the noise source to be turned off 
    when the stimulus is applied.
 *======================================================================*/
    void SetNoiseOff();

/*======================================================================*
    Calling this function will cause the noise source to be turned on 
    when the stimulus is applied.
 *======================================================================*/
    void SetNoiseOn();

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
    The source index specifies which noise source will be used for the 
    stimulus.  Due to the current system architecture, this will be the 
    same as the port number.  This function must be called for each 
    noise stimulus.  Valid values are defined in RFAPI/MeasDefs.h and 
    are currently:

    <pre>
    SOURCE_NOISE1
    SOURCE_NOISE2
    SOURCE_NOISE3
    SOURCE_NOISE4
    SOURCE_NOISE5
    SOURCE_NOISE6
    SOURCE_NOISE7
    SOURCE_NOISE8
    </pre>
 *======================================================================*/
    void SetSourceIndex
    (
        SourceIndex index               // [in] new source index
    );

/*======================================================================*
    This function specifies the RF port to which the stimulus signal is 
    routed. This function must be called for each RF stimulus. Valid 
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
        PhysicalPort portNumber
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the port by name
 *======================================================================*/
    void SetSourcePortName
    (
        const CSChar* portName          // [in] The port name (Multisite)
    );
END_INTERNAL_USE

/*======================================================================*
    The Stop function is only used for a stimulus that is not associated 
    with a measurement (i.e., a standalone stimulus). This function 
    turns off the noise source.  It will also apply other settings 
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

    NoiseStimulusData*     m_pData;
    
    void AssertIfNoHost() const;
};

#endif

