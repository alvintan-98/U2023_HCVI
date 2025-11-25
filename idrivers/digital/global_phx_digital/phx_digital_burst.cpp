// ***************************************************************************** 
// phx_digital_burst.cpp
// This is the physical driver for the burst syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "phx_digital.h"
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLBurstSupport.h>
#include <Profiler/Region_Timer.hxx>

static UTL_PROPERTY_MANAGER *pMan = NULL;

using namespace LTXC;

extern void PhxStartBurst();
extern bool PhxWaitForBurstDone(UTL_PROPERTY_MANAGER *PMan);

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
    int ret = 0;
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
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "The Round property method is no longer supported.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// PHX_PB_PAT_START Property
// ***************************************************************************** 

class PHX_PB_PAT_START : public UTL_PROPERTY_INT_S
{
public:
    PHX_PB_PAT_START () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_PB_PAT_START,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}
    
    void Write(const IntS& burstId);
};

void PHX_PB_PAT_START::Write(const IntS& burstId)
{
    Region_Timer rt("PHX_PB_PAT_START::Write", __FILE__, __LINE__, 0);

    // digital type drivers perform various setup for PHX burst trigger
    pMan->WriteProperty(DIGITAL_PR_DT_PB_STARTED, burstId);
    PhxStartBurst();           // Start PHX burst trigger

    switch (UTLBurstExecSupport::GetActiveTask()) {

        case UTL_BURST_TEST:            // Test burst
            if (PhxWaitForBurstDone(pMan)) {
                pMan->WriteProperty(DIGITAL_PR_DT_PB_CACHE_FC, IntS(-1));     // passed value is unused
            }
            break;

        case UTL_BURST_EXEC:            // Execute burst
            PhxWaitForBurstDone(pMan);
            break;

        case UTL_BURST_START:           // Start burst
            // deliberately empty
            break;

        case UTL_BURST_CAP_FAIL:        // Capture failed cycles
        case UTL_BURST_CAP_ALL:         // Capture all cycles
            PhxWaitForBurstDone(pMan);
            break;

        default:
            break;
    }
}


// ***************************************************************************** 
// PHX_PB_PAT_RES Property
// ***************************************************************************** 

class PHX_PB_PAT_RES : public UTL_PROPERTY_ENUM_M<TM_RESULT>
{
public:
    PHX_PB_PAT_RES () : UTL_PROPERTY_ENUM_M<TM_RESULT>(
                        DIGITAL_PR_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false),
                        TM_PASS)
    {}
    
    void Read(TMResultM& value);
};

void PHX_PB_PAT_RES::Read(TMResultM& value)
{
    Region_Timer rt( "PHX_PB_PAT_RES::Read", __FILE__, __LINE__, 0 );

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
// PHX_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class PHX_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    PHX_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, true, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void PHX_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);
    pValue->Result = 0;
    pMan->WriteProperty(DIGITAL_PR_DT_PB_PAT_PIN_FAILS, value);
}

bool PHX_PB_PAT_PIN_FAILS::Validate(const UTL_GENERIC_STRUCT & value) const
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);

    if (!pValue->Pins.Valid()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt made to perform \"ReadPatternPinFailCounts\" with invalid Pin Group.");
        return false;
    }
    return true;
}

// ***************************************************************************** 
// PHX_PB_PAT_TASK Property
// ***************************************************************************** 

class PHX_PB_PAT_TASK : public UTL_PROPERTY_INT_S
{
public:
    PHX_PB_PAT_TASK () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_PB_PAT_TASK,
                        GetUsageFlags(false, true, false, true, false, false, false),
                        -1)
    {}

    void Write(const IntS & value);
};

void PHX_PB_PAT_TASK::Write(const IntS & value)
{
  switch (value) {

    // WaitForPattern()
    case TASK_PAT_WAIT:
            if (InPatSetupScope()) {
                PhxWaitForBurstDone(pMan);
            }
            else {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Attempt made to perform unsupported \"Pattern Burst\".");
      }
      break;

    // WaitForPatternResult(): In the API, this is followed by a PB_PAT_RES property read to obtain the result
    case TASK_PAT_WAIT_RES:
            if (InPatSetupScope()) {
                if (PhxWaitForBurstDone(pMan)) {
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
            PhxWaitForBurstDone(pMan);
      break;

    // ExecuteLastPattern()
    case TASK_PAT_EXEC_LAST:
            pMan->WriteProperty(DIGITAL_PR_DT_PB_SET_EXEC_LAST, IntS(-1));    // passed value is unused
            pMan->WriteProperty(DIGITAL_PR_DT_PB_STARTED, IntS(-1));  // retain burstId from original burst execution
            PhxStartBurst();
            PhxWaitForBurstDone(pMan);
            break;

        default:
      break;
  }
}

// ***************************************************************************** 
// PHX_PB_PAT_STAT Property
// ***************************************************************************** 

class PHX_PB_PAT_STAT : public UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS>
{
public:
    PHX_PB_PAT_STAT () : UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS>(
                        DIGITAL_PR_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false),
                        DIGITAL_PATTERN_IDLE)
    {}

    void Read(DigitalPatternStatusM& value);
};

// ReadPatternStatus(SimulatedValue)
void PHX_PB_PAT_STAT::Read(DigitalPatternStatusM& value)
{
    // Step 1: Create template based struct for digital type driver
    UTL_RD_PAT_STATUS_STRUCT st;
    pMan->ReadPropertyPerDriver(DIGITAL_PR_DT_PB_PAT_STAT, st);
    // Step 2: Merge the per digital type driver values
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>& resmap = st.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>::iterator miter = resmap.begin();
    if (resmap.size() == 0) {
        // None of the DT contributed, mark the status as IDLE.
        value = DIGITAL_PATTERN_IDLE;
    }
    else { // (resmap.size() > 0)
        // Multiple DT contributed, merge the status per DT driver for active site
        // Take the return value from first DT driver as starting value
        bool val_needed = true;
        // For DT >=2 merge the status, update return status per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            int nslice = miter->second.Status.GetSize();
            for (int sl = 0; sl < nslice; sl++) {
                if (miter->second.Status[sl] != UTL_VOID) {  // will be UTL_VOID if Slice isn't used on this driver
                    DigitalPatternStatusM& dt_value = miter->second.Status[sl];
                    if (val_needed) {
                        value = dt_value;
                        val_needed = false;
                        continue; 
                    }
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
                }
            }
        } // for (; miter != resmap.end(); ...)
    } // (resmap.size() > 1)
}

// ***************************************************************************** 
// PHX_TIMEOUT Property
// ***************************************************************************** 
const double MAX_TIMEOUT(600.0);
const double DEF_TIMEOUT(600.0);

class PHX_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
public:
    PHX_TIMEOUT () : UTL_PROPERTY_FLOAT_S(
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

void DIGITAL_PHX_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PHX_PB_PAT_START ());
    RegisterProperty (new PHX_PB_PAT_RES ());
    RegisterProperty (new PHX_PB_PAT_TASK ());
    RegisterProperty (new PHX_PB_PAT_STAT ());
    RegisterProperty (new PHX_TIMEOUT ());
    RegisterProperty (new PHX_PB_PAT_PIN_FAILS ());
}
