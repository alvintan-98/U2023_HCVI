// ---------------------------------------------------------------------------
// This file contains utility functions / methods used by phx_digital driver.
// ---------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "phx_digital.h"
#include <UTLProgramSection.h>
#include <UTLProgramSectionSupport.h>
#include <UTLDigitalSupport.h>
// lc-comp/core/testerbus
// lc-comp/cosmos/cosmlib
// idrivers/include/dev
#include "vector"
#include "stack"
#include "phx_event_folder_manager.h"
#include "phx_global_digital.h"
#include <Profiler/Region_Timer.hxx>
#include "primitives.h"

using namespace std;
using namespace LTXC;

// ---------------------------------------------------------------------------

// Static lookup between Program Section Id to Digital Setup Id.
static std::vector<int> ProgSecIdToDigSetupIdLU (128, -1);

static const char* defaultFolderName = "UTLDigitalDefault";

static bool syncDebug = (getenv("SyncDebug") != NULL);

namespace {
    LTXC::Cosmos::PooledString psUser("User");
    LTXC::Cosmos::PooledString psTStrt("TestStart");
    LTXC::Cosmos::PooledString psTResm("TestResume");
    LTXC::Cosmos::PooledString psTKill("TestKill");
    LTXC::Cosmos::PooledString psTDone("TestDone");
    LTXC::Cosmos::PooledString psPFail("PFailGroup");
    LTXC::Cosmos::PooledString psSFail("SFailGroup");
    LTXC::Cosmos::PooledString psPat ("Pattern");
    LTXC::Cosmos::PooledString psFGrp("FailGroup");
    LTXC::Cosmos::PooledString psTFrame("Frame");

    UTL_PROPERTY_MANAGER *GetPropMgr()
    {
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (PMan == NULL)
            PMan = DIGITAL_PHX_DRIVER::GetPropManager();
        return PMan;
    }
}

// ---------------------------------------------------------------------------

static void SetDigSetupIdForProgSecId (int progSecId, int digitalSetupId)
{
    TR_DEBUG2 (EV_SID_SPARE8, BIT_17, 0, "Enter SetDigSetupIdForProgSecId (progSecId = %d, digitalSetupId = %d)", progSecId, digitalSetupId);
    if (progSecId >= 0) {
        if (progSecId >= ProgSecIdToDigSetupIdLU.size ()) {
            ProgSecIdToDigSetupIdLU.resize (progSecId + 1, -1);
        }
    }
    ProgSecIdToDigSetupIdLU[progSecId] = digitalSetupId;
} // SetDigSetupIdForProgSecId ()

// ---------------------------------------------------------------------------

static int GetDigSetupIdForProgSecId (int progSecId)
{
    int digitalSetupId = -1;
    if (progSecId < ProgSecIdToDigSetupIdLU.size ()) {
        digitalSetupId = ProgSecIdToDigSetupIdLU[progSecId];
    }
    TR_DEBUG2 (EV_SID_SPARE8, BIT_17, 0, "Exit  GetDigSetupIdForProgSecId (progSecId = %d) = %d", progSecId, digitalSetupId);
    return (digitalSetupId);
} // GetDigSetupIdForProgSecId ()

// ---------------------------------------------------------------------------

static int FindDigitalSetupProgramSectionId (const UTLProgramSection &ProgSec)
{
    int digitalPSId = -1;
    int numSubSections = ProgSec.GetNumSubSections ();
    for (int ii = 0; ii < numSubSections; ++ii) {
        UTLProgramSection ProgSubSecII (ProgSec.GetSubSectionId (ii));
        if (ProgSubSecII.GetType () == UTLProgramSection::PST_DigitalSetup) {
            digitalPSId = ProgSubSecII.GetId ();
            break; // out of for (int ii = 0; ...) loop
        }
    }
    return (digitalPSId);
}

// ---------------------------------------------------------------------------

static bool PhxDigitalProgSecConfigHandler (int progSecId)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter PhxDigitalProgSecConfigHandler (progSecId = %d)", progSecId);
    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = -1;
        int digitalPSId = FindDigitalSetupProgramSectionId (ProgSec);
        if (digitalPSId != -1) {
            UTLProgramSection DigitalProgSec (digitalPSId);
            digitalSetupId = DigitalProgSec.GetIParam ("DigitalDomainId");
        }
        SetDigSetupIdForProgSecId (progSecId, digitalSetupId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:{
        SetDigSetupIdForProgSecId (progSecId, -1);
        break;
    }
    case UTLProgramSection::PST_DigitalSetup:{
        int digitalSetupId = ProgSec.GetIParam ("DigitalDomainId");
        SetDigSetupIdForProgSecId (progSecId, digitalSetupId);
        PhxEventFolderMgr *evtFolderMgr = PhxEventFolderMgr::Instance();
        evtFolderMgr->CreateSysEvtFolder(digitalSetupId);
        GlobalPhxDigital::instance() -> ReportSetupPins(digitalSetupId);
        break;
    }
    default:
        SetDigSetupIdForProgSecId (progSecId, -1);
        break;
    }

    // now call the type drivers and let them handle the rest
    UTL_DT_PROG_SECTION_STRUCT st(UTL_DT_PROG_SECTION_CONFIG, progSecId);
    GetPropMgr()->WriteProperty(UTL::DIGITAL_PR_DT_PROGRAM_SECTION, st);

    return st.Result;
} // PhxDigitalProgSecConfigHandler ()

// ---------------------------------------------------------------------------

static void PhxDigitalProgSecSetCxtHandler (int progSecId, int runTimeExecute)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter PhxDigitalProgSecSetCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        if (digitalSetupId >= 0 && runTimeExecute != 0) {
            // Register start/resume Event Folder for digital setup
            SitesContext site_cxt(LOADED_SITES_TYPE); // LoadedSites to be enforced for the duration of this scope
            PhxEventFolderMgr::Instance()->RegisterSysEvtFolder(digitalSetupId);
            GlobalPhxDigital::instance() -> SetActiveSetup(digitalSetupId);
        }
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }

    // now call the type drivers and let them handle the rest
    UTL_DT_PROG_SECTION_STRUCT st(UTL_DT_PROG_SECTION_SET, progSecId, runTimeExecute);
    GetPropMgr()->WriteProperty(UTL::DIGITAL_PR_DT_PROGRAM_SECTION, st);

} // PhxDigitalProgSecSetCxtHandler ()

// ---------------------------------------------------------------------------

static void PhxDigitalProgSecReleaseCxtHandler (int progSecId, int runTimeExecute)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter PhxDigitalProgSecReleaseCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        if (runTimeExecute != 0) {
            if (digitalSetupId >= 0) {
                // Unregister start/resume Event Folder for digital setup
                PhxEventFolderMgr::Instance()->UnregisterSysEvtFolder(digitalSetupId);
            }
            GlobalPhxDigital::instance() -> ResetActiveSetup();

            // Unregister current SyncTable Event Folder for the active Section.
            // Note: a TestGroup may have a SyncTable without a DigitalSetup.
            if (UTLRuntimeSupport::GetActiveSection() >= 0) {   // if in concurrent test section
                PhxEventFolderMgr::Instance()->UnregisterCurrentSyncTableFolder();
            }
        }
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }

    // now call the type drivers and let them handle the rest
    UTL_DT_PROG_SECTION_STRUCT st(UTL_DT_PROG_SECTION_RELEASE, progSecId, runTimeExecute);
    GetPropMgr()->WriteProperty(UTL::DIGITAL_PR_DT_PROGRAM_SECTION, st);

} // PhxDigitalProgSecReleaseCxtHandler ()

// ---------------------------------------------------------------------------

static void PhxDigitalProgSecEnableCxtHandler (int progSecId)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter PhxDigitalProgSecEnableCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        if (digitalSetupId >= 0) {
            // set active system event folder in Diamond service layer
            PhxEventFolderMgr::Instance()->EnableSysEvtFolder(digitalSetupId);
            GlobalPhxDigital::instance() -> SetActiveSetup(digitalSetupId);
        }
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
    case UTLProgramSection::PST_DigitalSetup: 
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }

    // now call the type drivers and let them handle the rest
    UTL_DT_PROG_SECTION_STRUCT st(UTL_DT_PROG_SECTION_ENABLE, progSecId);
    GetPropMgr()->WriteProperty(UTL::DIGITAL_PR_DT_PROGRAM_SECTION, st);

} // PhxDigitalProgSecEnableCxtHandler ()

// ---------------------------------------------------------------------------

void PhxDigitalProgSecHandler (const UTL_GENERIC_STRUCT &value)
{
    UTLProgramSectionEventStruct &pse_struct = (UTLProgramSectionEventStruct &)value;
    UTL_PROGRAM_SECTION_EVENTS event = (UTL_PROGRAM_SECTION_EVENTS)(pse_struct.Event);
    int param1 = pse_struct.Param1;
    int param2 = pse_struct.Param2;
    switch (event) {
    case UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT:
        if (PhxDigitalProgSecConfigHandler (param1) == false) {
            pse_struct.Status = false;
        }
        break;
    case UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT:
        PhxDigitalProgSecSetCxtHandler (param1, param2);
        break;
    case UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT:
        PhxDigitalProgSecReleaseCxtHandler (param1, param2);
        break;
    case UTL_PROGRAM_SECTION_ENABLE_CONTEXT_EVENT:
        PhxDigitalProgSecEnableCxtHandler (param1);
        break;
    default:
        break;
    } // switch (event)
} // PhxDigitalProgSecHandler ()


static bool IsExecutingKAP()
{
    // Step 1: Create template based struct for digital type driver
    UTL_RD_KAP_RESULT_STRUCT dt_st;
    GetPropMgr()->ReadPropertyPerDriver (DIGITAL_PR_DT_PB_KAP_RES, dt_st);

    // Step 2: Merge the per digital type driver values
    bool result = false;
    std::map<UTL_DRIVER*, UTL_DT_RD_KAP_RESULT_STRUCT>& resmap = dt_st.GetResultStructMap();
    if (resmap.size() > 0) {
        std::map<UTL_DRIVER*, UTL_DT_RD_KAP_RESULT_STRUCT>::iterator miter = resmap.begin();
        result = miter->second.Result;
        ++miter;
        for (; miter != resmap.end(); ++miter) {
            if (miter->second.Result != result) {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                    "Can't start/resume a burst because some instruments are in the Keep-Alive state, while others are not.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                result = false;
                break;
            }
        }
    }
    return result;
}

void PhxStartBurst()
{
    static std::vector<bool> KeepAliveEnabledOnLastBurst;

    Region_Timer rt( "PhxStartBurst", __FILE__, __LINE__, 0 );

    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 )
       sectionNum = 0;
    unsigned int size = KeepAliveEnabledOnLastBurst.size();
    if ( sectionNum >= size )
        KeepAliveEnabledOnLastBurst.resize(sectionNum + 1, false);
    
    // Only call the driver query function if keep-alive was enabled on the last burst executed for this section.
    // Otherwise, we can't be running keep-alive mode, so avoid unnecessary register reads.
    bool keepAliveEnabledLastBurst = KeepAliveEnabledOnLastBurst[sectionNum];
    bool executingKAP = keepAliveEnabledLastBurst ? IsExecutingKAP() : false;

    // Start the burst with either a Start or Resume trigger, depending upon whether we're in keep-alive state.
    PhxStartResumeBurst(executingKAP);

    // Record the keep-alive enabled state for the current burst
    UTL::Pattern kapPattern = UTLBurstExecSupport::GetActiveKAP();
    bool keepAliveEnabled = (kapPattern != UTL_VOID && kapPattern.Valid());
    KeepAliveEnabledOnLastBurst[sectionNum] = keepAliveEnabled;
}

static const char *phx_GetStatusName(const DigitalPatternStatusM &stat)
{
    if (stat.GetDataConfig() == SV_SCALAR_S) {
        switch(stat.GetScalarValue()) {
            case DIGITAL_PATTERN_IDLE:		return "IDLE";
            case DIGITAL_PATTERN_KAP:		return "KAP";
            default:				return "Running";
        }
    }
    else {
        int state = -1;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            if (state < 0)
                state = stat[*s1];
            else if (stat[*s1] != state)
                return "MIXED";
        }
        switch(state) {
            case DIGITAL_PATTERN_IDLE:		return "IDLE";
            case DIGITAL_PATTERN_KAP:		return "KAP";
            default:				return "Running";
        }
    }
}

bool PhxWaitForBurstDone(UTL_PROPERTY_MANAGER *PMan)
{
    if (PMan == NULL) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "PhxWaitForBurstDone: Empty Property Manager. Internal Logic Error", NO_SITES, UTL_VOID, __FILE__, __LINE__);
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
    PMan->GetDrivers(DIGITAL_PR_DT_PB_WAIT_DONE, burstPins, drivers);
    if (drivers.size() == 0) {
        // No digital type drivers to call. Simply return true.
        return burstDone;
    }
    // Step 2: Create simple struct for passing to digital type driver
    UTL_WAIT_FOR_BURST_DONE_STRUCT g_st;
    // Step 3: Call the digital type driver(s) for getting the done status
    PMan->WritePropertyPerDriverList(DIGITAL_PR_DT_PB_WAIT_DONE, g_st, drivers);
    // Step 4: Get the composed result
    burstDone = g_st.BurstDone();

    if ((ActBurstSupport.GetNumDigitalSlices() > 1) && (burstDone == true)) {
    	//  If running MTD we want to verify all drivers finished in the same condition (KAP or IDLE)
        UTL_RD_PAT_STATUS_STRUCT st;
        PMan->ReadPropertyPerDriver(DIGITAL_PR_DT_PB_PAT_STAT, st);
        std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>& resmap = st.GetResultStructMap();
        std::map<UTL_DRIVER*, UTL_DT_RD_PAT_STATUS_STRUCT>::iterator miter;
        bool has_error = false;
        int state = -1;
        for (miter = resmap.begin(); miter != resmap.end(); ++miter) {
            int state = -1;
            bool has_error = false;
            int nslice = miter->second.Status.GetSize();
            for (int sl = 0; sl < nslice; sl++) {
                if (miter->second.Status[sl] != UTL_VOID) {
                    if (miter->second.Status[sl].GetDataConfig() == SV_SCALAR_S) {
                        int this_state = miter->second.Status[sl].GetScalarValue();
                        if ((this_state == DIGITAL_PATTERN_IDLE) || (this_state == DIGITAL_PATTERN_KAP)) {
                            if (state < 0)
                                state = this_state;
                            else if (state != this_state)
                                has_error = true;
                        }
                    }
                    else {
                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                            int this_state = (int)miter->second.Status[sl][*s1];
                            if ((this_state == DIGITAL_PATTERN_IDLE) || (this_state == DIGITAL_PATTERN_KAP)) {
                                if (state < 0)
                                    state = this_state;
                                else if (state != this_state)
                                    has_error = true;
                            }
                        }
                    }
                }
            }
        }
        if (has_error) {
            char buff[4096];
            sprintf(buff, "Burst %s: Error on MTD Pattern execution, not all instruments terminated the same:\n", (const char *)ActBurstSupport.GetName());
            UTLDigitalSliceIter sl_iter = ActBurstSupport.GetDigitalSliceIter();
            int dr = 0;
            for (miter = resmap.begin(); miter != resmap.end(); ++miter) {
                int sl = 0;
                char buff1[1024];
                sprintf(buff1, "Driver %s:", (drivers[dr].Driver != NULL) ? drivers[dr].Driver -> GetDriverName() : "Unknown");
                strcat(buff, buff1);
                for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter, ++sl) {
                    if (miter->second.Status[sl] != UTL_VOID) {
                        if (sl == 0)
                            sprintf(buff1, "%s.%d = %s", (const char *)(*sl_iter).GetDomainName(), (*sl_iter).GetDataRatio(), phx_GetStatusName(miter->second.Status[sl]));
                        else
                            sprintf(buff1, ", %s.%d = %s", (const char *)(*sl_iter).GetDomainName(), (*sl_iter).GetDataRatio(), phx_GetStatusName(miter->second.Status[sl]));
                        strcat(buff, buff1);
                        sl++;
	            }
                }
                strcat(buff, "\n");
                dr++;
            }
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
    return burstDone;
}

// ---------------------------------------------------------------------------
