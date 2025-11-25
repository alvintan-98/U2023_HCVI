// ***************************************************************************** 
// xs_digital_burst.cpp
// This is the physical driver for the burst syntax of the XS digital. 
// ***************************************************************************** 


#define TPA 1   // required to pick up definition of evReg
#include <reg_arrays.h>
#undef TPA

#include <FX1_tester_specific.hxx>

#include <RunTimeData.hxx>

#include "xs_digital.h"
#include <dev/UTLDigitalSupport.h>

#include <XS_ExecSupport.h>

#include <string.h>
#include "XS_ResourceAllocator.h"
#include "vector"
#include "set"
#include "map"
#include "Vx6_Attr.hxx"
#include "XS_Utilities.h"

static UTL_PROPERTY_MANAGER *pMan_xs_burst = NULL;

class SiteBool
{
private:
    bool m_hwms;
    bool m_bool;
    LTXC::Cosmos::BitMask m_bitmask;
public:
    SiteBool() : m_hwms(false), m_bool(false) {}

    inline void SetHWMS(bool hwms) { m_hwms = hwms; }

    operator bool() const
    {
        if(!m_hwms)
            return m_bool;

        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        return m_bitmask.fullyContains(hwc.getSites());
    }

    SiteBool& operator= (const bool& b)
    {
        m_bool = b;
        if(m_hwms) {
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            if(b) {
                m_bitmask += hwc.getSites();
            }
            else
                m_bitmask -= hwc.getSites();
        }
        return *this;
    }
};

inline bool operator==(const SiteBool& lhs, const bool& rhs)
{ 
    return static_cast<bool>(lhs) == rhs;
}

static std::vector<TMResultM> g_BurstResult;
static std::vector<SiteBool> g_ResultValid;
static std::vector<SiteBool> g_BurstCompleted;

// **********************  utility functions  ****************************

static int xs_GetSection()
{
    int section = UTLRuntimeSupport::GetActiveSection();
    if (section < 0) section = 0;
    if (section >= g_BurstResult.size()) {
        g_BurstResult.resize(section + 1, TM_NOTEST);
        g_ResultValid.resize(section + 1, SiteBool());
        g_BurstCompleted.resize(section + 1, SiteBool());
    }
    return section;
}

static double xs_GetTimeout()
{
    // get timeout value
    FloatS timeout;
    pMan_xs_burst -> GetProperty(DIGITAL_PR_TIMEOUT, timeout);
    return (timeout == 0) ? TR_NO_FLOAT : (double)timeout;
}

static bool InPatSetupScope()
{
    PatternSetup PSetup = RunTime.GetActivePatternSetup(); 
    return (PSetup != UTL_VOID);
}


static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO) {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    return UTL_PROPERTY_DESCRIPTION(ret);
}


// ***************************************************************************** 
// Properties classes

// ***************************************************************************** 
// XS_BURST_TASK (DIGITAL_PR_BURST_TASK) Property
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class XS_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    XS_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_BURST_TASK, GetUsageFlags(false, true, false, true, false, true))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void XS_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    switch (st.Task) {
        case UTL_PAT_BURST_EVALUATE:
            //st.Result = patExec->Evaluate();
            break;
        case UTL_PAT_BURST_ALLOCATE:
            //st.Result = patExec->Allocate();
            break;
        case UTL_PAT_BURST_EXECPREP:
            //st.Result = patExec->ExecPrep();
            break;
        case UTL_PAT_BURST_EXECUTE: {
            XS_FX_PatternExec* patExec = XS_PatternExecMgr::Instance()->GetPatternExec(st.BurstId);
            UTLBurstExecSupport ActBurstSupport(st.BurstId);
            bool hwms(ActBurstSupport.HasHardwareMultisite());
            int section = xs_GetSection();
            g_BurstCompleted[section].SetHWMS(hwms);
            g_ResultValid[section].SetHWMS(hwms);
            g_BurstCompleted[section] = false;
            g_ResultValid[section] = false;

            double dbl_timeout = xs_GetTimeout();
            TMResultM dummy;
            switch(ActBurstSupport.GetActiveTask()) {
                case UTL_BURST_START:
                    g_ResultValid[section] = true;
                    g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, g_BurstResult[section], XS_EXEC_PHASE_1);
                    break;
                case UTL_BURST_EXEC:
                    patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, dummy, XS_EXEC_ALL_PHASES, true);
                    break;
                case UTL_BURST_TEST:
                    g_ResultValid[section] = true;
                    g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, g_BurstResult[section], XS_EXEC_ALL_PHASES);
                    break;
                case UTL_BURST_CAP_FAIL:
                case UTL_BURST_CAP_ALL:
                default:
                    g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, dummy, XS_EXEC_ALL_PHASES, true);
                    break;
            }
            if (g_BurstResult[section] != TM_NOTEST)
                g_BurstCompleted[section] = true;
        }
        break;
        case UTL_PAT_BURST_DEBUG: {
            XS_FX_PatternExec* patExec = XS_PatternExecMgr::Instance()->GetPatternExec(st.BurstId);
            patExec -> DebugDump(st.File, st.Indent);
        }
        break;
        default: break;
    }
}

// ***************************************************************************** 
// XS_PB_PAT_RES Property

class XS_PB_PAT_RES: public UTL_PROPERTY_ENUM_M<TM_RESULT> {
public:

    XS_PB_PAT_RES() : UTL_PROPERTY_ENUM_M<TM_RESULT> (DIGITAL_PR_PB_PAT_RES, GetUsageFlags(true, false, false, true, false, false), TM_PASS)
    {
    }
    void Read(TMResultM& value);
};

void XS_PB_PAT_RES::Read(TMResultM& value)
{
    int section = xs_GetSection();

    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    if(ActBurstSupport.HasHardwareMultisite())
        value.LoadedSitesAssign(TM_NOTEST);
    else
        value = TM_NOTEST;

    if (g_ResultValid[section]) {
        for (SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            value[*iter] = g_BurstResult[section][*iter];
    }
}

// ***************************************************************************** 
// XS_PB_PAT_PIN_FAILS Property

class XS_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    XS_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, true, true, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void XS_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);
    int section = xs_GetSection();
    pValue->Result = 0;
    if (g_BurstCompleted[section]) {
        utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
        evRead(PFCNT, iPins, pValue->Result);
    }
    else
        pValue->Result = UTL_VOID;
}

bool XS_PB_PAT_PIN_FAILS::Validate(const UTL_GENERIC_STRUCT & value) const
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

class XS_PB_PAT_TASK: public UTL_PROPERTY_INT_S {
public:

    XS_PB_PAT_TASK() :
        UTL_PROPERTY_INT_S(DIGITAL_PR_PB_PAT_TASK, GetUsageFlags(false, true, false, true, false, false), -1)
    {
    }
    void Write(const IntS& value);
};

void XS_AbortPattern(int section)
{
    evReg.Write (TSSMODE, 0, EVr_AC_PATT_ABORT);
    double start_time = ev_GetTime();
    bool not_done = true;
    // escape while loop if the busy bit is low or loop time is bigger than 1.0sec
    int tssmode;
    while (not_done) {
        tssmode = evReg.Read(TSSMODE, 0);
        double end_time = ev_GetTime();
        if (((tssmode & EVr_AC_BUSY_BIT) == 0) || (end_time - start_time > 1.0))
            not_done = false;
    }
    evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // reset CONT ON Flag.
    g_BurstCompleted[section] = true;
}

void XS_PB_PAT_TASK::Write(const IntS& value)
{
    unsigned int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport ActBurstSupport(burstId);
    if (ActBurstSupport.Valid() == false)
        return; // system error

    XS_FX_PatternExec* patExec = XS_PatternExecMgr::Instance()->GetPatternExec(burstId);
    if (patExec == NULL)
        return;
    int section = xs_GetSection();
    switch (value) {

        // WaitForPattern()
        case TASK_PAT_WAIT:
            if (InPatSetupScope()) {
                if ((burstId >= 0) && (g_BurstCompleted[section] == false)) {
                    TMResultM dummy;
                    if(ActBurstSupport.HasHardwareMultisite()) {
                        XS::SiteSegContext scxt(UTL::ACTIVE_SITES);
                        g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, xs_GetTimeout(), dummy, XS_EXEC_PHASE_3);
                        if (g_ResultValid[section])
                            g_BurstCompleted[section] = true;
                    }
                    else {
                        g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, xs_GetTimeout(), dummy, XS_EXEC_PHASE_3);
                        if (g_ResultValid[section])
                            g_BurstCompleted[section] = true;
                    }
                }
            }
            else {
                g_ResultValid[section] = false;
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Attempt made to perform \"WaitForPattern\" out of PatternSetup scope.");
            }
            break;

        // WaitForPatternResult()
        case TASK_PAT_WAIT_RES:
            if (InPatSetupScope()) {
                if(ActBurstSupport.HasHardwareMultisite()) {
                    XS::SiteSegContext scxt(UTL::ACTIVE_SITES);
                    if ((burstId >= 0) && (g_BurstCompleted[section] == false)) {
                        g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, xs_GetTimeout(), g_BurstResult[section], XS_EXEC_PHASE_3);
                        if (g_ResultValid[section])
                            g_BurstCompleted[section] = true;
                    }
                }
                else {
                    if ((burstId >= 0) && (g_BurstCompleted[section] == false)) {
                        g_ResultValid[section] = patExec -> Execute(XS_TS_ExecFullCONT, xs_GetTimeout(), g_BurstResult[section], XS_EXEC_PHASE_3);
                        if (g_ResultValid[section])
                            g_BurstCompleted[section] = true;
                    }
                }
            }
            else {
                g_ResultValid[section] = false;
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Attempt made to perform \"WaitForPatternResult\" out of PatternSetup scope.");
            }
            break;

        // SetJSRIAddress()
        case TASK_PAT_SET_JSRI:
        {
            // if burst is running then set JSRI
            int tssmode;
            evRead(TSSMODE, tssmode);
            bool inKeepAlive = ((tssmode & 0x02000000) != 0 && (tssmode & 0x400) == 0);
            bool busy = ((tssmode & 0x1) != 0 && !inKeepAlive);
            if (busy) {      // sequencer running, but not in keep-alive mode
                patExec->SetJSRI();
            }
            break;
        }

        // AbortPattern()
        case TASK_PAT_ABORT:
            {
                int tssmode = evReg.Read(TSSMODE, 0);
                if (tssmode & EVr_AC_BUSY_BIT) { // pattern system is still running
                    if(ActBurstSupport.HasHardwareMultisite()) {
                        XS::SiteSegContext scxt(UTL::ACTIVE_SITES);
                        XS_AbortPattern(section);
                    }
                    else {
                        XS_AbortPattern(section);
                    }
                }
            }
            break;

        // ExecuteLastPattern()
        case TASK_PAT_EXEC_LAST:
        {
            // Re-execute the last executed burst, without reloading the user setup.  Supports Search() APIs.
            int tssmode = 0;
            evRead(TSSMODE, tssmode);
            if (tssmode & 0x02000000)
                evWrite(TSSMODE, 0xC00);
            else
            evWrite(TSSMODE, 0x3);

            // Wait for burst completion with a user-specified timeout (or the default).
            // Note: This correctly handles bursts that terminate in a keep-alive pattern, but does not handle
            // bursts that loop on a flag.  If the burst loops on a flag, this function will simply stop the
            // sequencer after the allowed timeout.
            time_t startTime = time(NULL);
            FloatS timeoutLimit;
            pMan_xs_burst->GetProperty(DIGITAL_PR_TIMEOUT, timeoutLimit);

            g_BurstCompleted[section] = true;

            bool busy = false;
            do {
                // this loop is added to address pipeline issue SPR165011
                for (int ii=0; ii<2; ++ii) {
                    evRead(TSSMODE, tssmode);
                }
                bool inKeepAlive = ((tssmode & 0x02000000) != 0 && (tssmode & 0x400) == 0);
                busy = ((tssmode & 0x1) != 0 && !inKeepAlive);
                if (busy) {     // sequencer running, but not in keep-alive mode
                    double elapsedTime = time(NULL) - startTime;
                    if (timeoutLimit != 0 && elapsedTime >= timeoutLimit) {
                        evWrite(TSSMODE, 0x2);  // stop the sequencer
                        g_BurstCompleted[section] = false;
                        printf(" **** Search burst timed out ****.  TSSMODE = 0x%x\n", (unsigned) tssmode);
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Search burst timed out");
                    }
                    else {
                        UTL_DRIVER::CheckForReset();
                    }
                }
            } while (busy);
            g_BurstCompleted[section] = true;
        }
        break;
    }
}

// ***************************************************************************** 
// XS_PB_PAT_STAT Property

class XS_PB_PAT_STAT: public UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS> {
public:

    XS_PB_PAT_STAT() :
        UTL_PROPERTY_ENUM_M<DIGITAL_PATTERN_STATUS> (DIGITAL_PR_PB_PAT_STAT, GetUsageFlags(true, false, false, true, false, false), DIGITAL_PATTERN_IDLE)
    {
    }
    void Read(DigitalPatternStatusM& value);
};

// ReadPatternStatus()
void XS_PB_PAT_STAT::Read(DigitalPatternStatusM& value)
{
    // modeled after code in /vobs/src/etic/EVe_VXControl.cxx
    int section = xs_GetSection();
    value = DIGITAL_PATTERN_IDLE;
    UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    PinML pins = setup.GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.DisableInvalidPins();
    bool anySiteRunning = false;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        utl_IPinMLIter piter = iPins.Begin(*siteItr);   // only check running status on first pin of each site
        if (!piter.End()) {
            int tpin = (*piter).GetInstance();
            int tssmode = evReg.Read(_TSSMODE16, tpin);
            if (tssmode & EVr_AC_KAP_BUSY)
                value[*siteItr] = DIGITAL_PATTERN_KAP;
            else if (tssmode & EVr_AC_BUSY_BIT) {  
                anySiteRunning |= true;
                value[*siteItr] = DIGITAL_PATTERN_RUNNING;
            }
            else {
                value[*siteItr] = DIGITAL_PATTERN_IDLE;
            }
        }
    }
    g_BurstCompleted[section] = !anySiteRunning;
}

// ***************************************************************************** 

void XS_DIGITAL_DRIVER::InitializeBurst()
{
    pMan_xs_burst = GetPropertyManager();

    RegisterProperty (new XS_PB_PAT_RES()); // GD-only
    RegisterProperty (new XS_PB_PAT_TASK()); // GD-only
    RegisterProperty (new XS_PB_PAT_STAT()); // GD-only
    RegisterProperty (new XS_PB_PAT_PIN_FAILS ());
    RegisterProperty (new XS_BURST_TASK ());
}

// *****************************************************************************


