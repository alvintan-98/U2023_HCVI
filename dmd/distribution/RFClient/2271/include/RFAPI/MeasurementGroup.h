
#ifndef MeasurementGroup_H
#define MeasurementGroup_H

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
#include "RFTools/CSReferenced.h"

#include <stdio.h>

class CSDataTree;
class CSMeasurement;
class RFMeasurementHost;
class MeasurementGroupData;
class CSString;

#ifdef CS_OS_WIN32
#pragma warning(disable : 4275)
#endif

/*======================================================================*
    A measurement group is used to indicate to the RF software that the 
    execution of multiple measurements may be optimized by sharing 
    acquired data or by acquiring data simultaneously with multiple 
    receivers. When more than one measurement is placed in a 
    MeasurementGroup, the order of execution of the measurements will be 
    optimized to minimize the execution time of the entire 
    MeasurementGroup. If the user wishes to strictly control the order 
    of execution, measurements should be placed in separate 
    MeasurementGroups.

    Combining of measurements in a measurement group will never cause 
    incompatible measurements to be run simultaneously. Therefore, if 
    order of execution is not important, measurements should be combined 
    into measurement groups to allow the ASL 3000RF Subsystem software to 
    minimize the total execution time.

    MeasurementGroups are created by the CreateMeasurementGroup function 
    call using an RFMeasurementHost pointer. This function is documented 
    in the section on the RFMeasurementHost.
 *======================================================================*/
class RFAPI_LINKSPEC MeasurementGroup 
  : public CSReferenced,
    public CSLinkT<MeasurementGroup>
{

public:

/*======================================================================*
    The arm function causes all sources to be setup and the receivers 
    to be armed for acquiisition.  The receivers will actually acquire 
    data once a trigger signal has been received.  The trigger signal 
    must be received within 400 ms of the arm command; otherwise a 
    timeout error will be generated.  After the receivers are triggered, 
    the execute command must be called to perform measurement 
    post-processing and make the data available to the individual 
    measurements.
    The typical use would be:
        pMG->Arm();
    // this is something you wrote to tell your DUT or another instrument
    // to generate a trigger
        DoYourCustomExternalTrigger();
        pMG->Execute();
 *======================================================================*/
    void Arm();

/*======================================================================*
    The execute function is called to cause all of the measurements in 
    the measurement group to be executed. As a result of calling the 
    execute function, the constituent measurements will be performed 
    and the results will be available via the result function calls 
    provided by each measurement.  This function may be called by itself 
    or after the Arm function.  It must be called before calling any 
    measurement result function calls.
 *======================================================================*/
    void Execute();

BEGIN_INTERNAL_USE
/*======================================================================*
    Find an MG by name, and optional throw if not found
 *======================================================================*/
    CSMeasurement* FindMeasurement
    (
        const CSChar* MeasName,         // [in] name of measurement to find
        CSBoolean throwIfNotFound = false  // [in] throw an exception if not found
    );

/*======================================================================*
    Get time of the average execution in seconds
    This is valid only if CPUMHZ is correctly set
 *======================================================================*/
    CSFloat64 GetAverageExecutionTime() const;

/*======================================================================*
    Get the first measurement in the list of measurements
 *======================================================================*/
    CSMeasurement* GetFirstMeasurement();

/*======================================================================*
    Get time of the last execution in seconds
    This is valid only if CPUMHZ is correctly set
 *======================================================================*/
    CSFloat64 GetLastExecutionTime() const;

/*======================================================================*
    Get the name as a string
 *======================================================================*/
    const CSChar* GetName() const;

/*======================================================================*
    Get the unique ID of this MG
 *======================================================================*/
    const CSChar* GetID() const;

/*======================================================================*
    Get the load ID of this MG
 *======================================================================*/
    const CSChar* GetLoadID() const;

/*======================================================================*
    Get the number of times this MG was executed
 *======================================================================*/
    CSUInt32 GetNExecutions() const;

/*======================================================================*
    Get total time of all executions in seconds
    This is valid only if CPUMHZ is correctly set
 *======================================================================*/
    CSFloat64 GetTotalExecutionTime() const;

/*======================================================================*
    Load from a datatree
 *======================================================================*/
    void Load
    (
        CSDataTree* pTree,              // [in] tree to load from
        CSString*   pLogText=0,         // [out] ptr to log text string of host
        CSString*   pHelpText=0         // [out] ptr to help text string of host
    );

/*======================================================================*
    save to a file
 *======================================================================*/
    void Save
    (
        FILE* fp
    );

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
    Save the results to a file
 *======================================================================*/
    virtual void SaveResults
    (
        FILE* fp
    );

/*======================================================================*
    Set the debug level
 *======================================================================*/
    void SetDebug
    (
        CSUInt32 debugLevel             // [in] 0=off, 3=verbose
    );
END_INTERNAL_USE

/*======================================================================*
    Sets the load ID of group (used upon loading by clients).
 *======================================================================*/
    void SetLoadID
    (
        const CSChar*   id              // [in] Load ID of group
    );

/*======================================================================*
    This function sets the name of the measurement group.  This name is 
    set in the CreateMeasurementGroup function, so this function only 
    needs to be called if you want to change the name from what was 
    originally specified.
 *======================================================================*/
    void SetName
    (
        const CSChar* name              // [in] name of the measurement group
    );

BEGIN_INTERNAL_USE
/*======================================================================*
    This function tells the measurement group to send all of the data for
    all of its measurements the next time we send setup data to the server.
    Typically, we only send the items that changed since the last setup
    command was sent.  This function is called when significant systemic
    changes have occured (such as loading a new site map) that require 
    the server to reevaluate everything.
 *======================================================================*/
    void SendCompleteSetupOnNextTransmit();
END_INTERNAL_USE

private:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    MeasurementGroup
    (
        const CSChar* name,             // [in] name of the group
        RFMeasurementHost* pHost        // [in] ref to RFMeasurementHost
    );

/*======================================================================*
    Destructor
 *======================================================================*/
    ~MeasurementGroup();

/*======================================================================*
    Add a measurement
 *======================================================================*/
    virtual void AddMeasurement
    (
        CSMeasurement* pMeasurement     // [in] measurement to add
    );

/*======================================================================*
    Connect to a new host
 *======================================================================*/
    void Connect
    (
        RFMeasurementHost* pHost
    );

/*======================================================================*
    Initializes newly created group
 *======================================================================*/
    void Initialize
    (
        const CSChar* name,             // [in] name of the group
        RFMeasurementHost* pHost        // [in] ref to RFMeasurementHost
    );

/*======================================================================*
    disconnect from the current host
 *======================================================================*/
    void Disconnect();

/*======================================================================*
    Remove a measurement
 *======================================================================*/
    virtual void RemoveMeasurement
    (
        CSMeasurement* pMeasurement     // [in] measurement to add
    );

/*======================================================================*
    Setup all the measurements
 *======================================================================*/
    void SetupMeasurements();

    MeasurementGroupData*   m_pData;

    friend class CSMeasurement;
    friend class RFMeasurementHost;

};


#endif   // ifndef MeasurementGroup_H

