// ***************************************************************************** 
// dmd_digital_burst.cpp
// This is the physical driver for the burst syntax of the Diamond digital. 
// ***************************************************************************** 

#include "dmd_digital.h"
#include <dev/UTLBurstSupport.h>
#include <CInstrumentManager.h>
#include "DMD_PatternLV.h"
#include "vector"
#include "map"
#include <time.h>
#include <Profiler/Region_Timer.hxx>


static UTL_PROPERTY_MANAGER *pMan = NULL;

// **********************  utility functions  ****************************

static bool InPatSetupScope()
{
    PatternSetup PSetup = RunTime.GetActivePatternSetup(); 
    return (PSetup != UTL_VOID);
}
 
// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                         "The Round property method is no longer supported.",
                         NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

bool DMD_WaitForBurstDone(UTL_PROPERTY_MANAGER *pMan)
{
    if (pMan == NULL) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in DMD_WaitForBurstDone: Empty Property Manager.");
        return (false);
    }
    // Get reference start time and send it to each type driver to perform a wait, where each
    // type driver uses the reference start time to determine if a timeout has occurred.
    // Each type driver is expected to check locally for a timeout and abort the instruments
    // it controls.
    //
    // Returns false if the burst is left running due to a CPU loop on any instrument.
    // Returns true if the burst completed naturally on all instruments, or was forced to
    // stop due to a timeout on any instrument driver.
    bool burstDone = true;     // any type driver that finds instruments in a CPU loop will set false
    // Step 1: Identify the digital type driver which will return the result
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return false;
    UTL_PIN2DRIVER_LIST drivers;
    pMan->GetDrivers(DIGITAL_PR_DT_CF_EXEC, burstPins, drivers);
    if (drivers.size() == 0) {
        // No digital type drivers to call. Simply return true.
        return burstDone;
    }
    // Step 2: Create simple struct for passing to digital type driver
    UTL_WAIT_FOR_BURST_DONE_STRUCT g_st;
    // Step 3: Call the digital type driver(s) for getting the done status
    pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_PB_WAIT_DONE, g_st, drivers);
    // Step 4: Get the composed result
    burstDone = g_st.BurstDone();

    return burstDone;
    
}

// ***************************************************************************** 
// DMD_PB_PAT_START Property
// ***************************************************************************** 

class DMD_PB_PAT_START : public UTL_PROPERTY_INT_S
{
public:
    DMD_PB_PAT_START () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_PB_PAT_START,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}
    
    void Write(const IntS& burstId);
};

void DMD_PB_PAT_START::Write(const IntS& burstId)
{
    Region_Timer rt("DMD_PB_PAT_START::Write", __FILE__, __LINE__, 0);

    pMan->WriteProperty(DIGITAL_PR_DT_PB_STARTED, burstId);

    switch (UTLBurstExecSupport::GetActiveTask()) {

        case UTL_BURST_TEST:            // Test burst
            if (DMD_WaitForBurstDone(pMan)) {
                pMan->WriteProperty(DIGITAL_PR_DT_PB_CACHE_FC, IntS(-1));     // passed value is unused
            }
            break;

        case UTL_BURST_EXEC:            // Execute burst
            DMD_WaitForBurstDone(pMan);
            break;

        case UTL_BURST_START:           // Start burst
            // deliberately empty
            break;

        case UTL_BURST_CAP_FAIL:        // Capture failed cycles
        case UTL_BURST_CAP_ALL:         // Capture all cycles
            DMD_WaitForBurstDone(pMan);
            break;

        default:
            break;
    }
}

// ***************************************************************************** 
// DMD_PB_PAT_RES Property
// ***************************************************************************** 

class DMD_PB_PAT_RES : public UTL_PROPERTY_ENUM_M<TM_RESULT>
{
public:
    DMD_PB_PAT_RES () : UTL_PROPERTY_ENUM_M<TM_RESULT>(
                        DIGITAL_PR_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false),
                        TM_PASS)
    {}
    
    void Read(TMResultM& value);
};

void DMD_PB_PAT_RES::Read(TMResultM& value)
{
    Region_Timer rt( "DMD_PB_PAT_RES::Read", __FILE__, __LINE__, 0 );

    // Step 1: Create template based struct for digital type driver
    UTL_RD_PAT_RESULT_STRUCT dt_st;
    pMan->ReadPropertyPerDriver (DIGITAL_PR_DT_PB_PAT_RES, dt_st);

    // Step 2: Merge the per digital type driver values
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_RESULT_STRUCT>& resmap = dt_st.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_RESULT_STRUCT>::iterator miter = resmap.begin();
    if (resmap.size() == 0) {
        // None of the DT contributed, mark the result as NOTEST
    value = TM_NOTEST;
    }
    else if (resmap.size() == 1) {
        // If only one DT contributed, it dictates the return result
        value = miter->second.Result;
    }
    else { // (resmap.size() > 1)
        // Multiple DT contributed, merge the result per DT driver for active site
        // Take the return value from first DT driver as starting value
        value = miter->second.Result;
        ++miter; // Skip the first DT result
        // For DT >=2 merge the result, update return result per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            TMResultM& dt_value = miter->second.Result;
            // Enum precedence (lowest to highest): TM_PASS, TM_FAIL, TM_NOTEST, TM_TIMEOUT
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                TMResultS currentResult = value[*siteItr];
                TMResultS newDtResult = dt_value[*siteItr];
                switch (currentResult) {
                    case TM_PASS:
                        // Can be overwritten by FAIL, TIMEOUT and NOTEST only
                        if (newDtResult != TM_PASS)
                            value[*siteItr] = newDtResult;
                        break;
                    case TM_FAIL:
                        // Can be overwritten by TIMEOUT and NOTEST only
                        if ((newDtResult != TM_PASS) && (newDtResult != TM_FAIL))
                            value[*siteItr] = newDtResult;
                        break;
                    case TM_NOTEST:
                        // Can be overwritten by TIMEOUT only
                        if (newDtResult == TM_TIMEOUT)
                            value[*siteItr] = newDtResult;
                        break;
                    case TM_TIMEOUT:
                        // Can NOT be overwritten
                        break;
                } // switch (currentResult)
            } // for (SiteIter siteItr = ActiveSites.Begin(); ...)
        } // for (; miter != resmap.end(); ...)
    } // (resmap.size() > 1)

}

// ***************************************************************************** 
// DMD_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class DMD_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    DMD_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, true, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void DMD_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);
    pValue->Result = 0;
    pMan->WriteProperty(DIGITAL_PR_DT_PB_PAT_PIN_FAILS, value);
}

bool DMD_PB_PAT_PIN_FAILS::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);

    if (!pValue->Pins.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt made to perform \"ReadPatternPinFailCounts\" with invalid Pin Group.");
        return false;
    }
    return true;
}

// ******************************************************************TM***********
// DMD_PB_PAT_TASK Property
// ***************************************************************************** 

class DMD_PB_PAT_TASK : public UTL_PROPERTY_INT_S
{
public:
    DMD_PB_PAT_TASK () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_PB_PAT_TASK,
                        GetUsageFlags(false, true, false, true, false, false, false),
                        -1)
    {}

    void Write(const IntS& value);
};

void DMD_PB_PAT_TASK::Write(const IntS& value)
{
  switch (value) {

    // WaitForPattern()
    case TASK_PAT_WAIT:
            if (InPatSetupScope()) {
                DMD_WaitForBurstDone(pMan);
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Attempt made to perform unsupported \"Pattern Burst\".");
      }
      break;

    // WaitForPatternResult(): In the API, this is followed by a PB_PAT_RES property read to obtain the result
    case TASK_PAT_WAIT_RES:
            if (InPatSetupScope()) {
                if (DMD_WaitForBurstDone(pMan)) {
                    pMan->WriteProperty(DIGITAL_PR_DT_PB_CACHE_FC, IntS(-1)); // passed value is unused
                }
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Attempt made to perform unsupported \"Pattern Burst\".");
      }
      break;

    // SetJSRIAddress()
    case TASK_PAT_SET_JSRI:
        pMan->WriteProperty(DIGITAL_PR_DT_PB_SET_JSRI, IntM(-1)); // passed value is unused
    break;

    // AbortPattern()
    case TASK_PAT_ABORT:
            pMan->WriteProperty(DIGITAL_PR_DT_PB_ABORT, IntS(-1));            // passed value is unused
            DMD_WaitForBurstDone(pMan);
      break;

    // ExecuteLastPattern()
    case TASK_PAT_EXEC_LAST:
            pMan->WriteProperty(DIGITAL_PR_DT_PB_SET_EXEC_LAST, IntS(-1));    // passed value is unused
            pMan->WriteProperty(DIGITAL_PR_DT_PB_STARTED, IntS(-1));  // retain burstId from original burst execution
            DMD_WaitForBurstDone(pMan);
            break;

        default:
      break;
  }
}

// ***************************************************************************** 
// DMD_PB_PAT_STAT Property
// ***************************************************************************** 

class DMD_PB_PAT_STAT : public UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS>
{
public:
    DMD_PB_PAT_STAT () : UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS>(
                        DIGITAL_PR_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false),
                        DIGITAL_PATTERN_IDLE)
    {}

    void Read(DigitalPatternStatusM& value);
};

// ReadPatternStatus(SimulatedValue)
void DMD_PB_PAT_STAT::Read(DigitalPatternStatusM& value)
{
    // Step 1: Create template based struct for digital type driver
    UTL_RD_PAT_STATUS_STRUCT st;
    pMan->GetProperty(DIGITAL_PR_DT_PB_PAT_STAT, st);
    // Step 2: Merge the per digital type driver values
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>& resmap = st.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>::iterator miter = resmap.begin();
    if (resmap.size() == 0) {
        // None of the DT contributed, mark the status as IDLE.
        value = DIGITAL_PATTERN_IDLE;
    }
    else if (resmap.size() == 1) {
        // If only one DT contributed, copy the status directly
        value = miter->second.Status[0];
    }
    else { // (resmap.size() > 1)
        // Multiple DT contributed, merge the status per DT driver for active site
        // Take the return value from first DT driver as starting value
        value = miter->second.Status[0];
        ++miter; // Skip the first DT status
        // For DT >=2 merge the status, update return status per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            DigitalPatternStatusM& dt_value = miter->second.Status[0];
            // Enum precedence (lowest to highest): IDLE, KAP, RUNNING
            // For each active sites, update the ‘value’ with ‘dt_value’
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                DigitalPatternStatusS currentState = value[*siteItr];
                DigitalPatternStatusS newDtState = dt_value[*siteItr];
                switch (currentState) {
                    case DIGITAL_PATTERN_IDLE:
                        // Allow IDLE to be overwrite only by (RUNNING)
                        if (newDtState == DIGITAL_PATTERN_RUNNING)
                            value[*siteItr] = newDtState;
                        break;
                    case DIGITAL_PATTERN_KAP:
                        // Only allow RUNNING to overwrite by the (KAP, IDLE) state
                        if ((newDtState == DIGITAL_PATTERN_RUNNING) || (newDtState == DIGITAL_PATTERN_IDLE))
                            value[*siteItr] = newDtState;
                        break;
                    case DIGITAL_PATTERN_RUNNING:
                        // Do not update the RUNNING state by any other state
                        break;
                } // switch (currentState)
            } // for (SiteIter siteItr = ActiveSites.Begin(); ...)
        } // for (; miter != resmap.end(); ...)
    } // (resmap.size() > 1)
}

// ***************************************************************************** 
// DMD_TIMEOUT Property
// ***************************************************************************** 
const double MAX_TIMEOUT(600.0);
const double DEF_TIMEOUT(600.0);

class DMD_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    DMD_TIMEOUT () : UTL_PROPERTY_FLOAT_S(
                        DIGITAL_PR_TIMEOUT,
                        (UTL_PROPERTY_DESCRIPTION) (GetUsageFlags(false, false, true, false, true, false, false) |
                         UTL_PROPERTY_WITH_CONCURRENT_CACHE),
                        DEF_TIMEOUT)    // default value is 600 seconds
    {
    }

    bool Validate(FloatS TimeoutValue)
    {
        if( TimeoutValue < 0 || TimeoutValue > MAX_TIMEOUT )     {
            std::stringstream ss;
            ss << "Digital timeout value " << TimeoutValue << " is out of range. Valid timeout ranges from 0s to 600s.";
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, ss.str().c_str());
            return false;
         }

        return true;
    }

    void GetConstraints(double& mini, double& maxi) const
    {
        mini = 0.0;   // sec
        maxi = MAX_TIMEOUT;  // sec
    }
};

// ***************************************************************************** 

void DIGITAL_DMD_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new DMD_PB_PAT_START ());
    RegisterProperty (new DMD_PB_PAT_RES ());
    RegisterProperty (new DMD_PB_PAT_TASK ());
    RegisterProperty (new DMD_PB_PAT_STAT ());
    RegisterProperty (new DMD_TIMEOUT ());
    RegisterProperty (new DMD_PB_PAT_PIN_FAILS ());
}
