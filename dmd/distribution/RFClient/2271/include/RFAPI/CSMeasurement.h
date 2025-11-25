
#ifndef CSMeasurement_H
#define CSMeasurement_H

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
#include "RFTools/CSRefPtr.h"
#include "RFTools/CSWindow.h"
#include <stdio.h>

#define USING_STRING_TRANSPORT

// forward references

class BBStimulus;
class CSDataTree;
class CSMeasurement;
class CSMeasurementData;
class CSVersionInfo;
class CSTokenizer;
class MeasurementGroup;
class NoiseStimulus;
class RFStimulus;
class ResultCallback;

// basic typedefs

typedef CSRefPtr<CSMeasurement> MeasPtr;
typedef CSRefPtr<MeasurementGroup> MGPtr;
typedef CSMeasurement* (*CSMCreateFunc) (const CSChar* name, MGPtr& mgPtr);

#ifdef MSVC
#pragma warning (disable : 4275) // on dll-interface class 'CSLinkT<class CSMeasurement>' used as base for dll-interface class
#endif

/*======================================================================*
    This class contains the features common to all measurements.
    All measurements are accessed via "smart-pointers". The smart-pointers
    are part of managing the proper destruction of measurements.

    All measurements have a type-specific smart-pointer which is defined
    in the same file as the measurement. They work like this:

    <pre><code>
    RFACPRPtr acpr = CreateRFACPR("PA ACPR", mgPtr);
    acpr->SetRBW(10e3);
    </code></pre>

    Deletion of the measurement is automatically handled, the user should
    not use the delete operator to free the memory used by a measurement.
    To force deletion of a measurement, set the smart-pointer to NULL
    as follows:

    <pre><code>
    acpr = NULL;    // force deletion of RFACPR measurement
    </code></pre>
 *======================================================================*/

class RFAPI_LINKSPEC CSMeasurement
    : public CSReferenced,
      public CSLinkT<CSMeasurement>
{

public:

BEGIN_INTERNAL_USE
/*======================================================================*
    Add a callback for NewResults

    This provides an asynchronous mechanism for the handling of results.
    Normally, a user will execute a MeasurementGroup, and then query
    each measurement for its results. Using the NewResults, users can get
    information as soon as it arrives for each measurement in the
    MeasurementGroup.

    pCallback will be called when results arrive
    (see ResultCallback.h for a description of a callback signature)

    The callback is removed by destroying the callback object
 *======================================================================*/
    void AddResultCallback
    (
        ResultCallback* pCallback       // [in] pointer to callback object
    );
END_INTERNAL_USE

/*======================================================================*
    There are three CopyStimulus functions (one for each stimulus 
    type-RF, baseband, and noise), but they function the same way. The 
    CopyStimulus function is used to add stimulus settings to a 
    measurement. The stimulus settings in effect when CopyStimulus is 
    called will be applied to the measurement. The RF software will 
    ensure that the stimulus settings associated with a measurement are 
    achieved before the measurement is allowed to execute. If a stimulus 
    with the same index has already been copied into the measurement, 
    the new settings will supersede the settings of the previous stimulus. 
    Changes to the stimulus object made after the call to CopyStimulus 
    will not affect the measurement. To remove a stimulus from a 
    measurement, call RemoveStimulus and all settings associated with 
    that stimulus will be removed.

    The number of BB stimuli that can be copied into a measurement is 
    limited to MAX_BB_SOURCES (currently 4).  This value is defined in 
    the file MeasDefs.h in the RFAPI directory.
    
    If the measurement should be made in the presence of multiple 
    stimuli, CopyStimulus should be called multiple times-once with 
    each stimulus.
 *======================================================================*/
    void CopyStimulus
    (
        const BBStimulus& stimulus      // [in] Source Stimulus
    );

/*======================================================================*
    There are three CopyStimulus functions (one for each stimulus 
    type-RF, baseband, and noise), but they function the same way. The 
    CopyStimulus function is used to add stimulus settings to a 
    measurement. The stimulus settings in effect when CopyStimulus is 
    called will be applied to the measurement. The RF software will 
    ensure that the stimulus settings associated with a measurement are 
    achieved before the measurement is allowed to execute. If a stimulus 
    with the same index has already been copied into the measurement, 
    the new settings will supersede the settings of the previous stimulus. 
    Changes to the stimulus object made after the call to CopyStimulus 
    will not affect the measurement. To remove a stimulus from a 
    measurement, call RemoveStimulus and all settings associated with 
    that stimulus will be removed.
    
    The number of noise stimuli that can be copied into a measurement is 
    limited to MAX_NOISE_SOURCES (currently 8).  This value is defined in 
    the file MeasDefs.h in the RFAPI directory.
    
    If the measurement should be made in the presence of multiple 
    stimuli, CopyStimulus should be called multiple times-once with 
    each stimulus.
 *======================================================================*/
    void CopyStimulus
    (
        const NoiseStimulus& stimulus   // [in] Source Stimulus
    );

/*======================================================================*
    There are three CopyStimulus functions (one for each stimulus 
    type-RF, baseband, and noise), but they function the same way. The 
    CopyStimulus function is used to add stimulus settings to a 
    measurement. The stimulus settings in effect when CopyStimulus is 
    called will be applied to the measurement. The RF software will 
    ensure that the stimulus settings associated with a measurement are 
    achieved before the measurement is allowed to execute. If a stimulus 
    with the same index has already been copied into the measurement, 
    the new settings will supersede the settings of the previous stimulus. 
    Changes to the stimulus object made after the call to CopyStimulus 
    will not affect the measurement. To remove a stimulus from a 
    measurement, call RemoveStimulus and all settings associated with 
    that stimulus will be removed.
    
    The number of RF stimuli that can be copied into a measurement is 
    limited to MAX_RF_SOURCES (currently 7).  This value is defined in 
    the file MeasDefs.h in the RFAPI directory.
    
    If the measurement should be made in the presence of multiple 
    stimuli, CopyStimulus should be called multiple times-once with 
    each stimulus.
 *======================================================================*/
    void CopyStimulus
    (
        const RFStimulus& stimulus      // [in] Source Stimulus
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Copy a stimulus into the measurement
    This will overwrite an existing stimulus with the same index
 *======================================================================*/
    void CopyStimulus
    (
        const RFStimulus& stimulus,     // [in] Source Stimulus
        const CSChar*     sourceName    // [in] Multisite name of the source
    );

/*======================================================================*
    Creates a new measurement.
    This is typically for internal use only
 *======================================================================*/
    static CSMeasurement* CreateMeasurement
    (
        const CSChar* name,             // [in] unique instance name of measurement
        const CSChar* typeString,       // [in] type of measurement (must be a registered type)
        MGPtr* parentMG                 // [in] parent MG
    );
END_INTERNAL_USE

/*======================================================================*
    This function causes the measurement to be skipped when its 
    measurement group is executed.  It is typically used when debugging 
    test programs to temporarily exclude a measurement from execution.    
 *======================================================================*/
    void Disable();

/*======================================================================*
    This function causes the measurement to be performed when its 
    measurement group is executed.  It is typically used when debugging 
    test programs to temporarily exclude a measurement from execution.  
    Since measurements are enabled by default, this function only needs 
    to be called if the measurement was previously disabled.
 *======================================================================*/
    void Enable();

BEGIN_INTERNAL_USE
/*======================================================================*
    Generates a unique name for the specified measurement type.
    This is not normally called by user programs.
    General format of the name is pMeasType_n.
 *======================================================================*/
    static void GenerateName
    (
        const CSChar* measurementType,  // [in] name of a registered measurement
        CSString& generatedName         // [out] generated name
    );
    
/*======================================================================*
    Get the length of the acquisition (in samples)
    This is based on the current RBW and window.
    For instance 10KHz RBW and BH4 window will use a 12350 sample
    acquisition.
 *======================================================================*/
    CSUInt32 GetAcquisitionLength() const;

/*======================================================================*
    Get the Averaging count (this is what the user has requested)
    > 1 uses averaging
 *======================================================================*/
    CSUInt32 GetAverageCount() const;

/*======================================================================*
    Get the stimulus specified by the index
 *======================================================================*/
    const BBStimulus& GetBBStimulus
    (
        SourceIndex index               // [in] source index
    ) const;

/*======================================================================*
    Return a name suitable for writing code
 *======================================================================*/
    const CSChar* GetCodeName() const;

/*======================================================================*
    Get the DDC Mode
    Returns the mode the Digital Down Converter is running in
    this can be:
        DDC_DISABLED
        DDC_MODE_1
        DDC_MODE_2
        DDC_MODE_3
 *======================================================================*/
    DDCMode GetDDCMode() const;

/*======================================================================*
    Get the pointer to the MG
 *======================================================================*/
    MeasurementGroup* GetMG() const;

/*======================================================================*
    Get the maximum number of sites for multi-site
    This DOES NOT modify the server in any way, it just limits
    the number of sites that are searched in SaveResults
 *======================================================================*/
    static CSUInt32 GetMaxSaveResultsSites();

/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the ID as a string
 *======================================================================*/
    const CSChar* GetID() const;

/*======================================================================*
    Get the load ID as a string
 *======================================================================*/
    const CSChar* GetLoadID() const;

/*======================================================================*
    Get the number of registered measurement names
    This can be used with GetRegisteredName(i) to get a list of all
    measurements that have been registered
 *======================================================================*/
    CSUInt32 GetNRegisteredNames();

/*======================================================================*
    Get the stimulus specified by the index
 *======================================================================*/
    const NoiseStimulus& GetNoiseStimulus
    (
        SourceIndex index               // [in] source index
    ) const;

/*======================================================================*
    Get the nth registered measurement name
    The number of registered measurements is GetNRegisteredNames()
 *======================================================================*/
    const CSChar* GetRegisteredName
    (
        CSUInt32 classIndex             // [in] class to get [0 .. GetNRegisteredNames()-1]
    );

/*======================================================================*
    Get the Resolution bandwidth (RBW)
 *======================================================================*/
    CSFloat64 GetRBW() const;

/*======================================================================*
    Get the stimulus specified by the index
 *======================================================================*/
    const RFStimulus& GetRFStimulus
    (
        SourceIndex index               // [in] source index
    ) const;

/*======================================================================*
    Get the sample rate of the receiver in Hz.  Note that, unlike most
    frequency values, this function returns an unsigned integer to ensure
    that the sample rate is represented exactly.
 *======================================================================*/
    static CSUInt32 GetSampleRate();

/*======================================================================*
    Get the routing for the specified trigger
    Returns a mask of zero or more of:
        CONSUMER_DUT
        CONSUMER_BB_AWG
        CONSUMER_RF_AWG
        CONSUMER_ALL
 *======================================================================*/
    TriggerConsumer GetTriggerRoute
    (
        TriggerEvent event              // [in] which event
    ) const;

/*======================================================================*
    Get the measurement type as a string
 *======================================================================*/
    const CSChar* GetTypeString() const;

/*======================================================================*
    Get the version info pointer
 *======================================================================*/
    CSVersionInfo* GetVersionInfo() const;

/*======================================================================*
    Get the WindowShape
    see csmath\CSWindow.h
 *======================================================================*/
    WindowShape GetWindowShape() const;

/*======================================================================*
    Returns: true if there are new results at the specified site
 *======================================================================*/
    CSBoolean HasNewResults
    (
        CSUInt32 site=0                 // [in] site number for multi-site
    ) const;
END_INTERNAL_USE

/*======================================================================*
    Returns true if measurement is enabled (will execute).
 *======================================================================*/
    CSBoolean IsEnabled() const;

BEGIN_INTERNAL_USE
/*======================================================================*
    load from a file
 *======================================================================*/
    virtual void Load
    (
        CSDataTree* pTree               // [in] tree which represent the measurement
    );

/*======================================================================*
    Load the object from the tokenizer
 *======================================================================*/
    void Load
    (
        CSTokenizer& tkz                // [in] tokenizer for input
    );

END_INTERNAL_USE

/*======================================================================*
    This function will remove the baseband stimulus specified by the 
    index from the measurement.  The RF software will ensure that the 
    specified source is turned off before the measurement is performed.
 *======================================================================*/
    void RemoveBBStimulus
    (
        SourceIndex index               // [in] SourceIndex of stimulus
    );

/*======================================================================*
    This function will remove the noise stimulus specified by the 
    index from the measurement.  The RF software will ensure that the 
    specified source is turned off before the measurement is performed.
 *======================================================================*/
    void RemoveNoiseStimulus
    (
        SourceIndex index               // [in] SourceIndex of stimulus
    );

/*======================================================================*
    This function will remove the RF stimulus specified by the 
    index from the measurement.  The RF software will ensure that the 
    specified source is turned off before the measurement is performed.
 *======================================================================*/
    void RemoveRFStimulus
    (
        SourceIndex index               // [in] SourceIndex of stimulus
    );

/*======================================================================*
    This function sets up trigger signal routing. Trigger events (signals) 
    may be one of:
    <pre>
        TRIGGER_DUT (trigger from the DUT site)
        TRIGGER_BB (trigger from the BBAWG board)
        TRIGGER_RF (trigger from the RFIQ board)
        TRIGGER_ON_EXECUTE (software trigger generated before each acquisition)
    </pre>

    Consumers may be one or more of:
    <pre>
        CONSUMER_DUT (send the trigger to the DUT site)
        CONSUMER_BB (send the trigger to the BB receivers)
        CONSUMER_RF (send the trigger to the RF receivers)
        CONSUMER_ALL (send the trigger to the DUT and all receivers)
    </pre>
    RF triggers are always routed to RF receivers (this can't be changed).
    BB triggers are always routed to BB receivers (this can't be changed).
    This function only needs to be called if you want to add trigger routes 
    in addition to these default settings.  Only one event can be routed
    per function call, so if you want to route more than one event, you 
    will need to call this function more than once.  To route a single
    event to more than one consumer, use the "bitwise or" operator as 
    follows:

    <pre><code>
    RouteTrigger(TRIGGER_DUT, CONSUMER_BB | CONSUMER_RF);
    </code></pre>
 *======================================================================*/
    void RouteTrigger
    (
        TriggerEvent    event,          // [in] which event
        TriggerConsumer consumerMask    // [in] mask (bitwise or) of consumers
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Save the settings and results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp                        // [in] file to write to
    );

/*======================================================================*
    Save the only the setttings (no results) to a file
 *======================================================================*/
    virtual void SaveSettings
    (
        FILE* fp                        // [in] file to write to
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the length of the acquisition (in samples).  
    Changing this will cause the RBW to change according to the 
    following formula:

    <pre><code>
    RBW = WindowFactor * SampleRate / AcquisitionLength
    </code></pre>

    Users typically call the SetRBW function and allow the system to 
    calculate the appropriate acquisition length.  This function is 
    provided for those occasions when direct control of the acquisition 
    length is desired. 
 *======================================================================*/
    void SetAcquisitionLength
    (
        CSUInt32 nSamples               // [in] number of samples
    );

/*======================================================================*
    This function sets the average count, which is the number of 
    acquisitions that will be averaged together to perform the 
    measurement.  Note that acquisitions are averaged together first, 
    and then any processing is performed on the averaged acquisitions.  
    An average count of 0 or 1 implies no averaging.
 *======================================================================*/
    void SetAverageCount
    (
        CSUInt32 averageCount           // [in] number of averages for measurement
    );

/*======================================================================*
    This routine is obsolete (NOOP)
 *======================================================================*/
    void SetDebugLevel
    (
        CSUInt32 debugLevel
    );

/*======================================================================*
    This function sets the mode that the Digital Down Converter will run 
    in. This may be one of the following:
    <pre>
        DDC_DISABLED
        DDC_MODE_1    
        DDC_MODE_2    
        DDC_MODE_3
    </pre>
    The default is DDC_DISABLED, so the DDC will not be used unless this
    function is called to select a different mode.  In the current hardware,
    disabling the DDC implies a sample rate of 65 MHz, mode 1 is 650 kHz,
    mode 2 is 100 kHz, and mode 3 is 10 kHz.  Changing this will cause
    the acquisition length to change according to the following formula:

    <pre><code>
    AcquisitionLength = WindowFactor * SampleRate / RBW
    </code></pre>
 *======================================================================*/
    void SetDDCMode
    (
        DDCMode requestedDDCMode        // [in] DDC Mode (see MeasDefs.h)
    );

BEGIN_INTERNAL_USE

/*======================================================================*
    Sets the load ID of measurement (used when loading RFAPI files by clients).
 *======================================================================*/
    void SetLoadID
    (
        const CSChar*   id              // [in] Load ID of measurement
    );

/*======================================================================*
    Set the maximum number of sites for multi-site.
    This DOES NOT modify the server in any way, it just limits
    the number of sites that are searched in SaveResults.
 *======================================================================*/
    static void SetMaxSaveResultsSites
    (
        CSUInt32 nSites                 // [in] max number of sites searched 
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the name of the measurement.  The measurement 
    name will be used in error messages to identify the measurement.  
    The measurment name is specified in the measurement's "create" 
    function, so this function only needs to be called if you want to 
    change it.
 *======================================================================*/
    void SetName
    (
        const CSChar* name              // [in] the new name
    );

/*======================================================================*
    This function sets the resolution bandwidth in Hz. The resolution 
    bandwidth is a measure of how much detail can be resolved in the 
    frequency domain representation of an acquisition.  The lower the 
    RBW, the more resolution there will be in the frequency domain 
    (i.e., finer details can be observed).  The default value of 10 kHz 
    will be used if this function is not called.  Changing this will 
    cause the acquisition length to change according to the following 
    formula:

    <pre><code>
    AcquisitionLength = WindowFactor * SampleRate / RBW
    </code></pre>
 *======================================================================*/
    void SetRBW
    (
        CSFloat64 RBW                   // [in] Resolution BandWidth of the measurement
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    Set the version info pointer
 *======================================================================*/
    void SetVersionInfo
    (
        CSVersionInfo* pVersion
    );
END_INTERNAL_USE

/*======================================================================*
    This function sets the window shape that is applied to time domain 
    data before a Fourier transform is performed.  The default is 
    WINDOW_SHAPE_BH4, and this should almost always be used.  
    WINDOW_SHAPE_RECT can be used with time domain based measurements to 
    simplify acquisition length calculations for the user.  No other 
    window shapes are currently supported.  Changing the window shape 
    will cause the acquisition length to change according to the 
    following formula:

    <pre><code>
    AcquisitionLength = WindowFactor * SampleRate / RBW
    </code></pre>

    The window factor for BH4 is 1.9; for rectangular it is 1.0.
 *======================================================================*/
    void SetWindowShape
    (
        WindowShape windowShape         // [in] Window shape to set
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    This version is overwritten by the derived class
    Each derived class must call the parent classes version
    Derived::ToString()
    {
        BaseClass::ToString();
        DoMyStuff();
    }
 *======================================================================*/
    virtual void ToString
    (
        CSString& destString,           // [in] string to write to
        CSBoolean saveChangesOnly=false // [in] set to true to write only the changes since the last Commit()
    ) = 0;
END_INTERNAL_USE

protected:

/*======================================================================*
    Constructor
 *======================================================================*/
    CSMeasurement
    (
        const CSChar* name,             // [in] name of measurement (should be unique)
        MGPtr& mgPtr,                   // [in] parent MG
        const CSChar* typeString        // [in] type of measurement (as a string)
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~CSMeasurement();

/*======================================================================*
    Process the result arriving from the server
    This will call the derived version
 *======================================================================*/
    void BaseProcessResult
    (
        CSTokenizer& tkz,               // [in] tokenizer for input
        CSUInt32 site                   // [in] site that these results apply to
    );

/*======================================================================*
    Call the callbacks in the callbacks list
 *======================================================================*/
    void CallCallbacks() const;

/*======================================================================*
    Update the internal state, so that HasChanged is no longer true
    You mast call the base class version from inside your implementation
 *======================================================================*/
    virtual void CommitChanges() = 0;

/*======================================================================*
    Handle a token
    (this is used within the Load(tkz) function)
 *======================================================================*/
    virtual CSBoolean HandleToken
    (
        const CSString& token,          // [in] token to handle
        CSTokenizer& tkz                // [in] tokenizer for more tokens
    ) = 0;

/*======================================================================*
    Process the result arriving from the server
 *======================================================================*/
    virtual void ProcessResult
    (
        CSTokenizer& tkz,               // [in] tokenizer for input
        CSUInt32 site                   // [in] site that these results apply to
    ) = 0;

/*======================================================================*
    Saves a "Get" function to code
 *======================================================================*/
    void SaveGetFunctionAsCode
    (
        CSString& buffer,               // [in, out] code buffer
        const CSString& indent,         // [in] indent string
        const CSString& functionName,   // [in] name of the set function
        const CSChar*   pReturnVarType, // [in] type of return variable
        const CSChar*   pReturnVarName  // [in] name of return variable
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

/*======================================================================*
    save to buffers as code
 *======================================================================*/
    virtual void SaveAsCode
    (
        const CSString& indent,         // [in] indent level
        CSString& fileScopeBuffer,      // [in, out] buffer for file scope statements
        CSString& measurementsBuffer,   // [in, out] buffer for measurement setups
        CSString& resultsBuffer         // [in, out] buffer for results code
    ) const = 0;

/*======================================================================*
    Saves a "Set" function to code
 *======================================================================*/
    void SaveSetFunctionAsCode
    (
        CSString& buffer,               // [in, out] code buffer
        const CSString& indent,         // [in] indent string
        const CSString& functionName,   // [in] name of the set function
        const CSChar*   pFormat,        // [in] format string
        ...                             // [in] one or more function args
    ) const;

/*======================================================================*
    Setup is needed
 *======================================================================*/
    void SetupNeeded();

/*============================================================================*
 *============================================================================*/
    void ValidateSiteIndex
    (
              CSUInt32 siteIndex,
        const CSChar*  functionNameToPutOnCallStack
    ) const ;

/*======================================================================*
    Write the site number to the SaveResults fp in a standard format
 *======================================================================*/
    void WriteSite
    (
        FILE* fp,
        CSUInt32 site
    );

/*======================================================================*
    Write the site number to the SaveResults fp in a standard format
 *======================================================================*/
    void WriteSite
    (
        FILE* fp,
        CSUInt32 site,
        PhysicalReceiver receiver
    );

private:

/*======================================================================*
    Clear the has new results flag
 *======================================================================*/
    void ClearHasNewResults();

/*======================================================================*
    Get the name as a string (before it was changed)
 *======================================================================*/
    const CSChar* GetOldName() const;

/*======================================================================*
    Return true if the measurement has changed since the last commit
 *======================================================================*/
    CSBoolean HasChanged() const;

/*======================================================================*
    Clears the pointer to the MG
 *======================================================================*/
    void RemoveMG();

/*======================================================================*
    Copy the name so that it is usable in code
 *======================================================================*/
    void SetCodeName();

/*======================================================================*
    Set both the internal states to disabled
 *======================================================================*/
    void SetDisabledInternal();

/*======================================================================*
    Return true if we just transitioned to disabled
 *======================================================================*/
    CSBoolean TransitionedToDisabled();

/*======================================================================*
    Return true if we just transitioned to enabled
 *======================================================================*/
    CSBoolean TransitionedToEnabled();

// the only data there is

    CSMeasurementData*  m_pCSData;

    friend class MeasurementGroup;
    friend class RFMeasurementHost;
    friend class CSVersionInfo;
};


#endif // ifndef CSMeasurement_H

