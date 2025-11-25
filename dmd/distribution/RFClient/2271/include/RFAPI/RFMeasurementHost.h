#ifndef RFMeasurementHost_H
#define RFMeasurementHost_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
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
#include "CSMeasurement.h"
#include "MeasDefs.h"
#include "RFTools/CSString.h"
#include "RFTools/CSTypes.h"

#include <stdio.h>


class BBStimulus;
class CalBoard;
class CSComplex32;
class CSDataTree;
class CSStatus;
class CSTokenizer;
class MeasurementGroup;
class NoiseStimulus;
class RFMeasurementHost;
class RFMeasurementHostData;
class RFStimulus;
class SpecAn;




static const CSUInt16 USE_DEFAULT_PORT = 0;

/*======================================================================*
    In order to communicate with the RF subsystem, you must create an 
    RFMeasurementHost object and then call the connect function to 
    connect to an RFServer. The RFMeasurementHost is used to create 
    MeasurementGroups. It is also used to set parameters that affect all 
    measurements, such as calibration file names, attenuation modes for 
    signal generators, and correction settings.
 *======================================================================*/
class RFAPI_LINKSPEC RFMeasurementHost
{
/*======================================================================*
    --------------------------------------------------------------------
    Definitions:
    --------------------------------------------------------------------

    INJECT_FORCED is data which is inserted directly into the hardware
    buffers of the receivers. The is the farthest upstream that you
    can jam data into the system.

    "Injected Data" is inserted into the receiver at various paths
    of receiver processing.

    INJECT_TD is inserted into processing as a substitute
    for a hardware acquisition. It will then undergo whatever processing
    is done for the requested measurements.

    INJECT_UNCORRECTED_FD is inserted after what would have been
    an FFT in the processing. This data is assumed to be uncorrected, and
    correction will be applied to it

        This length should use a power of two as the length.
        The magnitude is complex volts.

        Example:
            RBW:        10000
            SampleRate: 65e6
            TD Points:  12350
            FDPoints:   16384 (next power of 2 over TD points)
        You should call with:
            nSamples:   8192
            deltaF:     65e6/16383 = 3967.5273 (note TDPoints-1 for deltaF)
            pFDData:    0Hz .. 32.5e6-3967

    INJECT_CORRECTED_FD is inserted after what would be
    an FFT and correction.

 *======================================================================*/

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Destructor
 *======================================================================*/
    ~RFMeasurementHost();

/*======================================================================*
    Add a BBStimulus to the list of standalone stimululi
    For internal use
 *======================================================================*/
    void AddBBStimulus
    (
        BBStimulus* pStimulus
    );

/*======================================================================*
    Add a NoiseStimulus to the list of standalone stimululi
    For internal use
 *======================================================================*/
    void AddNoiseStimulus
    (
        NoiseStimulus* pStimulus
    );

/*======================================================================*
    Add an RFStimulus to the list of standalone stimululi
    For internal use
 *======================================================================*/
    void AddRFStimulus
    (
        RFStimulus* pStimulus
    );

/*======================================================================*
    Clears load IDs for all MGs and measurements on host
    For internal use
 *======================================================================*/
    void ClearLoadIDs();

END_INTERNAL_USE

/*======================================================================*
    The Connect function is called to establish a connection to an MVNA. 
    Without a connection, no measurements can be performed and no other 
    RFMeasurementHost functions can be called.  If the RFMeasurementHost 
    is already connected to an MVNA, this function will disconnect from 
    that MVNA and then reconnect to the MVNA specified.

    The Connect function takes one argument, a name. The name is passed 
    as a standard C-style string and consists of either the IP address 
    or the host name of the MVNA. The host address can be specified in 
    of the following forms:

    <pre>
    nnn.nnn.nnn.nnn
    hostname.domain
    hostname
    </pre>
 *======================================================================*/
    void Connect
    (
        const CSChar* hostAddress,      // [in] host address (dotted name or number string)
        CSUInt16 portNumber=USE_DEFAULT_PORT // [in] port to connect to
    );

/*======================================================================*
    This version of Connect() is deprecated, and should not be used.  
    The preferred method is to wrap invocations of Connect within a 
    try/catch block.
 *======================================================================*/
    void Connect
    (
        const CSChar* hostAddress,      // [in] host address (dotted name or number string)
        CSStatus& status
    );

/*======================================================================*
    The CreateMeasurementGroup function is called to create a 
    MeasurementGroup on the given RFMeasurementHost. A MeasurementGroup 
    is a container for measurements. It may contain any number of 
    measurements. At least one MeasurementGroup must be created in each 
    test program.

    The CreateMeasurementGroup function takes one argument; the name of 
    the measurement group.  No two MeasurementGroups can have the same 
    name.  The name argument is passed as a standard C-style string and 
    is used for log and error messages. It is helpful to use a 
    meaningful name for the measurement group so that your setup will be 
    easy to understand when viewed with RFVT using the "Copy 
    measurements from host" function.

    The CreateMeasurementGroup function returns a pointer to the newly 
    created MeasurementGroup. This pointer is used to add measurements 
    to the MeasurementGroup and to execute them.
 *======================================================================*/
    MGPtr CreateMeasurementGroup
    (
        const CSChar* name              // [in] UNIQUE name of MG
    );

/*======================================================================*
    This function disables electronic attenuation on the given RF signal 
    generator.  This function has no effect on signal generators that do 
    not support mechanical attenuation.

    Valid parameters (as definined in MeasDefs.h in the RFAPI directory) 
    are SOURCE_RF1, SOURCE_RF2, SOURCE_RF3, SOURCE_RF4, SOURCE_RF_AUX1, 
    SOURCE_RF_AUX2, SOURCE_RF_AUX3, SOURCE_RF_AUX4.  The specified 
    signal generator must be installed in the tester.
 *======================================================================*/
    void DisableElectronicAttenuation
    (
        SourceIndex sourceIndex         // [in] the source we are switching
    );

/*============================================================*
    Disable stimulus compatibility mode.  This resumes stimulus
    compatibility constraints.
 *============================================================*/
    void DisableStimulusCompatibilityMode();

/*======================================================================*
    This function disconnects you from the MVNA that you were connected 
    to and deletes the copies of your measurements and measurement 
    groups that were stored on the server.  When the number of clients 
    connected to an MVNA drops to zero, all components are of the tester 
    are placed in safe mode (e.g., signal generators and AWGs are turned 
    off, relays are opened, port modules are terminated).
 *======================================================================*/
    void Disconnect();

/*======================================================================*
    This function places an RF signal generator in electronic 
    attenuation mode.  It takes two arguments: the signal generator to 
    be switched and the highest power you will want to source from the 
    signal generator.  Rohde and Schwartz signal generators are 
    specified to allow 90 dB of range below this maximum power.  Note 
    that the maximum power is based on what the signal generator will 
    output, not what will be observed at the DUT site.  Since most 
    systems have signficant loss between the signal generator and the 
    DUT site, the value supplied to this function call may need to be 
    15 to 20 dB above the maximum desired power level at the DUT site.  
    
    For best results, the system should be calibrated in electronic 
    attenuation mode using the same maximum power as that used in this 
    function.

    If this function is called while the signal generator already in 
    electronic attenuation mode, the effect will be to adjust the 
    maximum power to the value specified.

    Valid values for the source index (as definined in MeasDefs.h in 
    the RFAPI directory) are SOURCE_RF1, SOURCE_RF2, SOURCE_RF3, SOURCE_RF4, 
    SOURCE_RF_AUX1, SOURCE_RF_AUX2, SOURCE_RF_AUX3, SOURCE_RF_AUX4.  
    The specified signal generator must be installed in the tester.

    Valid values for the maximum desired power are dependent on the 
    specifications of the given signal generator model.
 *======================================================================*/
    void EnableElectronicAttenuation
    (
        SourceIndex sourceIndex,        // [in] the source we want to affect
        CSFloat32 maxPower_dBm          // [in] the most power we will want to source
    );

/*============================================================*
    Enable stimulus compatibility mode.  This relaxes stimulus
    compatibility constraints.  The default is disabled.
 *============================================================*/
    void EnableStimulusCompatibilityMode();

/*======================================================================*
    This function queries the RFSource for the usage count for a specific
    attenuator.  The name, as entered in the Rohde&Schwarz documentation,
    is also returned.  Currently there is no way to clear or modify the 
    number.  This is only valid for sources that 1) have mechanical
    attenuators, and 2) have a way to access the counts - eg R&S SMIQ's.

    Rohde&Schwarz recommends replacing the attenuators when count exceed
    around 5 million, but some customers are successfully using sources
    with counts exceeding 15 million.
 *======================================================================*/
    CSUInt32 GetRFSourceAttenuatorCount
    (
        SourceIndex sourceIndex,        // [in] the source
        CSUInt32 attenuatorNumber,      // [in] the attenuator number we want the count of.
        CSString& attenuatorName        // [out] A string describing the attenuator.
    );

/*======================================================================*
    This function queries the RFSource for the minimum settling times, as
    listed in the SystemConfig.datatree file.  This is the amnount of time
    that the source manufacturer recommends that a user should wait for the
    output of the source to be stable in various ways.
 *======================================================================*/
    void GetRFSourceMinimumSettlingTimes
    (
        SourceIndex sourceIndex,        // [in] the source
        CSFloat64&  mechanicalPower,
        CSFloat64&  electronicalPower,
        CSFloat64&  power,
        CSFloat64&  freq,
        CSFloat64&  rfOn,
        CSFloat64&  rfOff,
        CSFloat64&  modulationOn,
        CSFloat64&  modulationOff,
        CSFloat64&  listModeStep
    );


BEGIN_INTERNAL_USE

/*============================================================*
    Returns: is stimulus compatibility mode enabled
 *============================================================*/
    CSUInt32 GetStimulusCompatibilityMode();

/*======================================================================*
    This function tells the host to calibrate an RF Source.  The return
    value is 0 for success, or 1 for failure.  Aux sources may be 
    calibrated.  Source numbers are 1-based (eg - SOURCE_RF1 == 1), and
    using 0 for the source means calibrate the LO Source.
 *======================================================================*/
    CSUInt32 CalibrateRFSource
    (
        CSUInt32  source         // [in] RFSource to calibrate
    );

/*======================================================================*
    This function tells the host to calibrate all RF Sources.  The return
    value is 0 for success, or positive for failure, as follows:
    bit 1 set = LO SOURCE failed
    bit 2 set = SOURCE_RF1 failed
    bit 3 set = SOURCE_RF2 failed
    bit 4 set = SOURCE_RF3 failed
    bit 5 set = SOURCE_RF4 failed
    
    Only present sources are calibrated and reported, and no Aux sources
    are calibrated.
 *======================================================================*/
    CSUInt32 CalibrateAllRFSources();


/*======================================================================*
    This function tells the server to set an RF source to safe mode.
 *======================================================================*/
    void SetRFSourceSafe
    (
        CSUInt32 sourceIndex
    );

/*======================================================================*
    Set ALL the connected sources to safe mode.
 *======================================================================*/
    void SetAllRFSourcesSafe();

/*======================================================================*
    This function tells the server to read an RF Source.  The return
    value is 0 for success, 1 for failure or 999 for not present.
    Aux sources may be read.  Source numbers are 1-based
    (eg - SOURCE_RF1 == 1), and using 0 for the source means read
    the LO Source.

    Whatever is read from the source is returned in the gpibString parameter.
 *======================================================================*/
    CSUInt32 ReadRFSource
    (
        CSUInt32 source,
        CSString& gpibString,
        CSUInt32& gpibIBErr
    );

/*======================================================================*
    Find an MG by name, and optional throw if not found
 *======================================================================*/
    MGPtr FindMG
    (
        const CSChar* MGName,              // [in] name of MG to find
        CSBoolean throwIfNotFound = false  // [in] throw an exception if not found
    );

/*======================================================================*
    Find an MG by ID, and optional throw if not found
 *======================================================================*/
    MGPtr FindMGByID
    (
        const CSChar* MGName,           // [in] name of MG to find
        CSBoolean throwIfNotFound = false  // [in] throw an exception if not found
    );

/*======================================================================*
    Find an RF stimulus by name, and optional throw if not found
 *======================================================================*/
    RFStimulus* FindStandaloneRFStimulus
    (
        const CSChar* name,           		// [in] name of stimulus to find
        CSBoolean throwIfNotFound = false     // [in] throw an exception if not found
    );

/*======================================================================*
    Find a BB stimulus by name, and optional throw if not found
 *======================================================================*/
    BBStimulus* FindStandaloneBBStimulus
    (
        const CSChar* name,           		// [in] name of stimulus to find
        CSBoolean throwIfNotFound = false     // [in] throw an exception if not found
    );

/*======================================================================*
    Find a noise stimulus by name, and optional throw if not found
 *======================================================================*/
    NoiseStimulus* FindStandaloneNoiseStimulus
    (
        const CSChar* name,           		// [in] name of stimulus to find
        CSBoolean throwIfNotFound = false     // [in] throw an exception if not found
    );

/*======================================================================*
    Get the power necessary to do cal given the specified values
    SourceIndex may be:
        SOURCE_RF1
        SOURCE_RF2
        SOURCE_RF3
        SOURCE_RF4
        SOURCE_RF_AUX1
        SOURCE_RF_AUX2
        SOURCE_RF_AUX3
        SOURCE_RF_AUX4
 *======================================================================*/
    CSFloat32 GetCalSourcePower_dBm
    (
        SourceIndex rfSource,           // [in] RFSource of interest
        PhysicalPort port,              // [in] port source will be connected to
        CSFloat64 frequency,            // [in] frequency source will be at
        CSFloat32 desiredPower_dBm      // [in] how much power desired at the port
    );

/*======================================================================*
    Get the max value of the DAC
 *======================================================================*/
    CSFloat32 GetCalDACMax
    (
        CSUInt32 bbSourceNum,           // [in] bb source of interest (zero based)
        CSFloat64 frequency             // [in] frequency
    );

END_INTERNAL_USE

/*======================================================================*
    This function returns the corrections which are currently being 
    applied in the system.  The corrections are expressed as a mask of 
    values defined in the file MeasDefs.h in the RFAPI directory.
 *======================================================================*/
    CSUInt32 GetCorrectionMode();

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the default port number
    Used when connecting to host
 *======================================================================*/
    static CSUInt16 GetDefaultPort();

/*======================================================================*
    Get the first MeasurementGroup
 *======================================================================*/
    MGPtr GetFirstMG();

/*======================================================================*
    Get the first standalone BB Stimulus
 *======================================================================*/
    BBStimulus* GetFirstBBStimulus();

/*======================================================================*
    Get the first standalone Noise Stimulus
 *======================================================================*/
    NoiseStimulus* GetFirstNoiseStimulus();

/*======================================================================*
    Get the first standalone RF Stimulus
 *======================================================================*/
    RFStimulus* GetFirstRFStimulus();

/*======================================================================*
    Get the host address as a string
 *======================================================================*/
    const CSChar* GetHostAddress() const;

/*======================================================================*
    Get the host computer name as a string
 *======================================================================*/
    const CSChar* GetHostComputerName() const;

/*======================================================================*
    Get the datatree from the host
    Values are cached, so this routine is slower the first time
    Do NOT delete the returned pointer.
 *======================================================================*/
    CSDataTree* GetHostDataTree
    (
        CSBoolean retrieveFromHost = false  // [in] force retrieval from host, even if we have a local copy
    );
END_INTERNAL_USE

/*======================================================================*
    This function allows the user to interrogate the MVNA to determine 
    whether it has encountered an error.  To use this function, you must 
    create a CSStatus variable and pass it to the function.  The 
    function will overwrite any information in the status variable with 
    the status of the MVNA.  If the status of the MVNA indicates an 
    error, this function will throw an exception.
 *======================================================================*/
    void GetHostStatus
    (
        CSStatus& status                // [in, out] status
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Get a subtree from the host. This is not cached
    You are responsible to delete the memory
 *======================================================================*/
    CSDataTree* GetHostSubtree
    (
        CSChar* key                     // [in] what to retrieve ("" is all of it)
    );
END_INTERNAL_USE

/*======================================================================*
    This function returns the highest RF frequency (in Hz) at which the 
    tester can measure.
 *======================================================================*/
    CSFloat64 GetMaxRFFrequency();

BEGIN_INTERNAL_USE
/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;
END_INTERNAL_USE

/*======================================================================*
    This function returns the number of RF ports in the system.
 *======================================================================*/
    CSUInt32 GetNRFPorts();

/*======================================================================*
    This function returns the excess noise ratio (ENR) of the noise 
    source in a given port at a given frequency.  This function is 
    needed by users who are creating their own noise figure measurement.
 *======================================================================*/
    CSFloat32 GetPortENR_dB
    (
        PhysicalPort port,      // [in] noise source port (zero-based)
        CSFloat64 frequency     // [in] frequency in Hz
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Get port enr
    Returns: mask of enabled corrections (see MeasDefs.h)
 *======================================================================*/
    CSFloat32 GetPortENR_dB
    (
        const CSChar* port,
        CSUInt32 siteNumber, // zero-based
        CSFloat64 frequency
    );

/*======================================================================*
    Get the port number of the socket that the server is listening on.
    This is not an RF port, it is related to the socket communication
    between the RFServer and clients.
 *======================================================================*/
    CSUInt16 GetPortNumber() const;

/*======================================================================*
    Get information on the current settings of an RF source
 *======================================================================*/
    void GetRFSourceInfo
    (
        SourceIndex sourceIndex,        // [in] the source we want to affect
        CSString& name,                 // [out] name of the source
        CSUInt32& gpibAddress,          // [out] GPIB address
        CSFloat64& frequency,           // [out] current frequency
        CSFloat32& powerLevel_dBm,      // [out] power level (dBm)
        CSBoolean& rfOn,                // [out] true = RF is on
        CSBoolean& modulationOn,        // [out] true = modulation is on
        CSBoolean& mechanicalAttenuationOn, // [out] true = mech atten mode
        CSString& refClockState   // [out]
    );

    void GetRFSourceInfo
    (
        SourceIndex sourceIndex,        // [in] the source we want to affect
        CSString& name,                 // [out] name of the source
        CSUInt32& gpibAddress,          // [out] GPIB address
        CSFloat64& frequency,           // [out] current frequency
        CSFloat32& powerLevel_dBm,      // [out] power level (dBm)
        CSBoolean& rfOn,                // [out] true = RF is on
        CSBoolean& modulationOn,        // [out] true = modulation is on
        CSBoolean& mechanicalAttenuationOn, // [out] true = mech atten mode
        CSString& refClockState,   // [out]
        CSFloat64& minFrequency,
        CSFloat64& maxFrequency,
        CSFloat32& minPower,
        CSFloat32& maxPower,
        CSFloat32& maxPowerElectronicAtt
    );

END_INTERNAL_USE

/*======================================================================*
    This function returns version of the RFServer software running on 
    the MVNA.  It returns the version number in hexadecimal, where 
    version 1.2.3.4 would be 0x01020304.
 *======================================================================*/
    CSUInt32 GetServerVersion();

/*======================================================================*
    Get the version string from the server
    The string contains the version number, and possibly some
    comments about the release
 *======================================================================*/
    const CSChar* GetServerVersionString();

/*======================================================================*
    This function initializes the power meter.  The particular 
    functionality depends on the initialization string in the power 
    meter driver file.
 *======================================================================*/
    void InitializePowerMeter
    (
        PowerMeterIndex powerMeter=POWER_METER_1
    );

/*======================================================================*
    This function zeros the power meter.  The particular 
    functionality depends on the initialization string in the power 
    meter driver file.
 *======================================================================*/
    void ZeroPowerMeter
    (
        PowerMeterIndex powerMeter=POWER_METER_1
    );

/*======================================================================*
    This function indicates whether you are currently connected to an 
    MVNA.
 *======================================================================*/
    bool IsConnected();

BEGIN_INTERNAL_USE
/*======================================================================*
    load all MGs and measurements from a file
    The preferred file extension is: .rfapi
 *======================================================================*/
    void Load
    (
        const CSChar*   filename        // [in] name of file to load
    );

/*======================================================================*
    Gets output text for warnings, errors, etc. of a load operation
 *======================================================================*/
    void GetLogText
    (
        CSString&       logText         // [out] text for logging or display
    );

/*======================================================================*
    Gets help text for warnings, errors, etc. of a load operation
 *======================================================================*/
    void GetHelpText
    (
        CSString&       helpText        // [out] text for logging or display
    );

/*======================================================================*
    Load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree               // [in] tree to load from
    );
END_INTERNAL_USE

/*======================================================================*
    This function copies a waveform file to the MVNA in the directory 
    $CSROOT/waveforms/filename.  In order to be used in a stimulus, a 
    waveform file must be stored on the MVNA.  This will overwrite any 
    other file of the same name in that directory.  If a path is 
    supplied with the file name, it will be ignored.
 *======================================================================*/
    void LoadWaveformFile
    (
        const CSChar* filename          // [in] file to load
    );

BEGIN_INTERNAL_USE

/*======================================================================*
    Do nothing command to the server
    Does a round trip message
 *======================================================================*/
    void NoOp();

/*======================================================================*
    Removes the site map which returns the system to single site mode
 *======================================================================*/
    void RemoveSiteMap();

/*======================================================================*
    Save all MGs and measurements to a file
    The preferred file extension is: .rfapi
 *======================================================================*/
    void Save
    (
        const CSChar* filename          // [in] name of file to save
    ) const;

/*======================================================================*
    save to buffers as code
 *======================================================================*/
    void SaveAsCode
    (
        const CSString& indent,         // [in] indent level
        CSString& includesBuffer,       // [in, out] buffer for include statements
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope statements
        CSString& measgroupBuffer,      // [in, out] buffer for meas group setups
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& executeBuffer,        // [in, out] buffer for execute code
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const;
END_INTERNAL_USE

/*======================================================================*
    This function loads a BBACP correction file that was created by the 
    MultiCal program.  This file will not be used until the correction 
    mode is set to perform BBACP corrections.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetBBACPCorrection
    (
        const CSChar* filename          // [in] cal file to load (resides on local machine)
    );

/*======================================================================*
    This function loads a BBAWG correction file that was created by the 
    MultiCal program.  This file will not be used until the correction 
    mode is set to perform BBAWG corrections.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetBBAWGCorrection
    (
        const CSChar* filename          // [in] cal file to load (resides on local machine)
    );

/*======================================================================*
    This function sets the corrections which will be applied in the 
    system.  The files containing the correction data must be loaded 
    using the appropriate functions.  The corrections to be applied are 
    expressed as a mask of values defined in the file MeasDefs.h in the 
    RFAPI directory. 
 *======================================================================*/
    void SetCorrectionMode
    (
        CSUInt32 correctionMask         // [in] mask of the desired correction flags (MeasDefs.h)
    );

BEGIN_INTERNAL_USE

/*======================================================================*
    If the log file is set, all commands to the server are logged
    to this file. SetMessageLogFile(0) turns off logging.
    You are responsible for closing the file.
 *======================================================================*/
    static void SetMessageLogFile
    (
        FILE* fp                        // [in] pointer to an opened file
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the name of the RFMeasurementHost.  This name is 
    set in the CreateRFMeasurementHost function, so this function only 
    needs to be called if you want to change the name from what was 
    originally specified.
 *======================================================================*/
    void SetName
    (
        const CSChar* name              // [in] name of the RFHost
    );

/*======================================================================*
    This function loads a noise correction file that was created by the 
    MultiCal program.  The noise correction file is used by the noise 
    figure measurement and must always be loaded in order to use this 
    measurement.  The SetCorrectionMode does not apply to noise 
    correction.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetNoiseCorrection
    (
        const CSChar* filename          // [in] correction file to load (from local machine)
    );

/*======================================================================*
    This function loads a RFIQ correction file that was created by the 
    MultiCal program.  This file will not be used until the correction 
    mode is set to perform RFIQ corrections.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetRFIQCorrection
    (
        const CSChar* filename          // [in] correction file to load (from local machine)
    );

/*======================================================================*
    This function loads a scalar correction file that was created by the 
    MultiCal program.  This file will not be used until the correction 
    mode is set to perform scalar corrections.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetScalarCorrection
    (
        const CSChar* filename          // [in] correction file to load (from local machine)
    );

/*======================================================================*
    This function loads a vector correction file that was created by the 
    MultiCal program.  This file will not be used until the correction 
    mode is set to perform vector corrections.
    This loads the file locally, then sends the data to the host
 *======================================================================*/
    void SetVectorCorrection
    (
        const CSChar* filename          // [in] correction file to load (from local machine)
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Shutdown the server
 *======================================================================*/
    void Shutdown();


/*======================================================================*
  ======================================================================
  ======================================================================
    These routines are for internal use
  ======================================================================
  ======================================================================
 *======================================================================*/

/*======================================================================*
    Returns number of commands transmitted
 *======================================================================*/
    CSUInt32  GetCommandCount() const;

/*======================================================================*
    Returns total execution time of commands (wall clock)
 *======================================================================*/
    CSFloat64 GetCommandTime() const;

/*======================================================================*
    Returns total over the wire tranmsit time of commands (wall clock)
 *======================================================================*/
    CSFloat64 GetTransitTime() const;

/*======================================================================*
    Returns the host computer name
 *======================================================================*/
    CSString RequestHostComputerName();

/*======================================================================*
    Reset command statistics
    This is called automatically at each Connect()
 *======================================================================*/
    void ResetCommandStats();

/*======================================================================*
    This loads the file locally,
    then sends the data to the host

    The keytype can be:

        SDT_REPLACE_KEY     // replace the item in the existing tree whose name matches m_key
        SDT_ADD_TO_TREE     // add into the top level of the tree
        SDT_PROCESS         // do not add to tree, process as a command (based on m_key)

    Since a datatree file may contain multiple top-level trees,
    the file is always loaded under a single datatree whose name
    is specified in keyName. This is a temporary object whose sole
    purpose is to contain the contents of the file.
    The datatree will be transmitted with "keyName" as the top level object

    The estimated size gives an inital value for the buffer to convert
    the file to a string
 *======================================================================*/
    void SendDataTree
    (
        const char* keyName,            // [in] name of top level data tree elements
        const CSChar* filename,         // [in] datatree file to load (resides on local machine)
        CSUInt32 estimatedSize,         // [in] a guess on how big the tree might be (this does not have to accurate)
        CSUInt32 keyType                // [in] type of key SDT_xxx
    );

/*======================================================================*
    Set the default port number used when connecting to host.  This
    relates to socket communications and is not an RF port.
 *======================================================================*/
    static void SetDefaultPort
    (
        CSUInt16 portNumber             // [in] new default port number
    );

/*======================================================================*
    Send a file to the host
    This loads the file locally,
    then sends the data to the host

    The key is an identifier which the host uses
    to determine what action to take
 *======================================================================*/
    void SendFile
    (
        const char* keyName,            // [in] the host uses this to determine how to process
        const CSChar* filename          // [in] file to load (resides on local machine)
    );

/*======================================================================*
    Set a debug flag
 *======================================================================*/
    void SetDebugFlag
    (
        const CSChar* flagName,         // [in] name of flag (can be dotted)
        CSUInt32 value
    );

/*======================================================================*
    Get a debug flag
 *======================================================================*/
    CSUInt32 GetDebugFlag
    (
        const CSChar* flagName          // [in] name of flag (can be dotted)
    );

/*======================================================================*
    Get all debug flags
    Flags string is formatted as
    NAME1 = value
    NAME2 = value 
    ...
 *======================================================================*/
    void GetAllDebugFlags
    (
        CSString& flags
    );

/*======================================================================*
    Get the site map from the server and set the client-side singleton
    site map to equal that site map
 *======================================================================*/
    void GetSiteMap();

/*======================================================================*
    Set up the site map
 *======================================================================*/
    void SetSiteMap
    (
        const CSChar* filename          // [in] name of site map file
    );

/*======================================================================*
    Set the active sites for multisite
    This is a mask of the site bits
    Site 1 = 1
    Site 2 = 2
    Site 3 = 4
    Site 4 = 8
 *======================================================================*/
    void SetActiveSites
    (
        CSUInt32 siteMask               // [in] mask of site bits
    );

/*======================================================================*
    Write to the host (for internal use only)
 *======================================================================*/
    void WriteToHost
    (
        const CSChar* message,          // [in] pointer to message
        CSUInt32 length,                // [in] length of message
        CSBoolean waitForStatus = true  // [in] true = read until STATUS message is returned
    );

/*======================================================================*
    Write to the host (for internal use only)
    Always waits for status
 *======================================================================*/
    void WriteToHost
    (
        const CSChar* message           // [in] pointer to message
    );

/*======================================================================*
    write a generic Makefile
 *======================================================================*/
    void WriteMakefile
    (
        const CSString& filePath,       // [in] path for Makefile
        const CSString& fileTitle       // [in] name of makefile (Makefile)
    ) const;

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    Diamond version of SetSiteMap
 *======================================================================*/
    void LoadSignalMap(
        char** map, 
        int nSites, 
        int nEntries
    );

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    Diamond version of SetActiveSites
 *======================================================================*/
    void SetQualifiedSites(
        int siteCount,  // pass in the site count which is the job site count.
        unsigned long* qualifiedSiteBits
            // pass in the qualified site information which is 256 (system maximum site count) bit information
            // in other words, this array is 8 words.
            // If job site count is 10, we only need to examine the first 10 bits. The rest of bits are un-used. 
    );

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    This function will be called at the system init time, when dmd_exe
    being brought up. It requests each RFI in the system
    to do board initialization
 *======================================================================*/
    void InitInstruments();

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    This function will be called at load init which is after a job
    is being loaded. It requests each RFI in the system do initialization for the job.
 *======================================================================*/
    void LoadInit();

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    This function will be called when the job gets unloaded.
    It requests each RFI in the system do unload or some clean up
 *======================================================================*/
    void Unload();

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    The function will be called at the start of test (SOT).
    It requests each RFI in the system do sot
 *======================================================================*/
    void SOT();

/*======================================================================*
    Diamond interface function
    This should only be called by the Diamond executive software, not
    by users.
    The function will be called at the end of test (EOT).
    It requests each RFI in the system do eot
 *======================================================================*/
    void EOT();

END_INTERNAL_USE

friend class RFReservedHost;
protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    RFMeasurementHost
    (
        const CSChar* name
    );

    CSTokenizer* GetTokenizer();

    RFMeasurementHostData*  m_pData;

    friend RFAPI_LINKSPEC RFMeasurementHost* CreateRFMeasurementHost
    (
        const CSChar* name              // [in] name of the host
    );

    void ProcessUntilStatusReceived();
    void PurgeResponse();
    void ProcessStatus();

/*======================================================================*
    Skip over anything, untils STATUS is found,
    then process status
 *======================================================================*/
    void FindAndProcessStatus();

    void SendComplex32Vector
    (
        CSUInt32 nPoints,               // [in] number of points to send
        const CSComplex32* pData        // [in] pointer to data
    );

    void SendFloat32Vector
    (
        CSUInt32 nPoints,               // [in] number of points to send
        const CSFloat32* pData          // [in] pointer to data
    );

/*======================================================================*
    Get the tokenizer for processing return values
 *======================================================================*/
    CSTokenizer* GetClientTokenizer();

    friend class CalBoard;
    friend class SpecAn;
    friend class SpiCommClient;

};



/*======================================================================*
    To create an RFMeasurementHost, call the function 
    CreateRFMeasurementHost. This function takes one argument, the name 
    of the measurement host. This name is a descriptive name primarily 
    used for log messages and debugging-it does not have to match the 
    host name or IP address of the RF subsystem. The name is passed as a 
    standard C-style string.

    This function returns a pointer to the newly created 
    RFMeasurementHost. This pointer is then used to create measurement 
    groups, establish a connection to the RF subsystem, and call other 
    RFMeasurementHost functions.
 *======================================================================*/
extern RFAPI_LINKSPEC RFMeasurementHost* CreateRFMeasurementHost
(
    const CSChar* clientName="Client"   // [in] name of the client program
);

#endif   // ifndef RFMeasurementHost_H

