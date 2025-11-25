// ---------------------------------------------------------------------------
// This file contains utility functions / methods used by gx_digital driver.
// ---------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "gx_digital.h"
#include <UTLProgramSection.h>
#include <UTLProgramSectionSupport.h>
#include <UTLDigitalSupport.h>
#include <Profiler/Region_Timer.hxx>
#include "GX_WFCompiler.h"

// ---------------------------------------------------------------------------

static UTL_PROPERTY_MANAGER *pMan = NULL;

// Static lookup between Program Section Id to Digital Setup Id.
static std::vector<int> ProgSecIdToDigSetupIdLU (128, -1);

// ---------------------------------------------------------------------------

static void SetDigSetupIdForProgSecId (int progSecId, int digitalSetupId)
{
// BJHRM    TR_DEBUG2 (EV_SID_SPARE8, BIT_17, 0, "Enter SetDigSetupIdForProgSecId (progSecId = %d, digitalSetupId = %d)", progSecId, digitalSetupId);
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
// BJHRM    TR_DEBUG2 (EV_SID_SPARE8, BIT_17, 0, "Exit  GetDigSetupIdForProgSecId (progSecId = %d) = %d", progSecId, digitalSetupId);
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

static void DigitalSetupConfig (int digitalSetupId)
{
			// For Stinger, this is handled lightweight throuth the GXDigitalProgSecSetCxtHandler method below
}

// ---------------------------------------------------------------------------

static bool DigitalSetupCheckForPinConflict (int digitalSetupId)
{
    return false;	// MTD and HWMS pin usage is verified in the GX::WFCompiler ValidatePinUsage method
}

// ---------------------------------------------------------------------------

static void PrintCTestPinConflictInfo(int uid, const UTLDigitalSetupSupport& setup1, const UTLDigitalSetupSupport& setup2)
{
    PinML pins1 = setup1.GetPins();
    utl_IPinML ipins1 = UTL_GetInternalPinML(pins1);
    ipins1.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    PinML pins2 = setup2.GetPins();
    utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
    ipins2.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    
    string errorMessage("Pin(s) \""); 
    int pinCount = 0;             
    utl_IPinMLIter pi;
    int slot = -1, seg = -1;
    std::set<int> pin_done;
    for (pi = ipins1.Begin(); !pi.End(); ++pi) {
        if ((*pi).GetTesterBusResourceItem().getRegisterBus().getUid() == uid) {
            if (slot < 0) {
                slot = (*pi).GetBoardSlot();
                seg = (*pi).GetBoardChannel() / 64;
            }
            if (pin_done.find((*pi).GetPinIndex()) == pin_done.end()) {
                if (pinCount++ == 0)
                    errorMessage = errorMessage + (const char*)(*pi).GetPinName();
                else 
                    errorMessage = errorMessage + "+" + (const char*)(*pi).GetPinName();
                pin_done.insert((*pi).GetPinIndex());
            }
        }
    }
    errorMessage = errorMessage + "\" from Digital Setup \"" + (const char*)setup1.GetName() + "\" shares digital resource with pins \""; 
    pin_done.clear();
    pinCount = 0;
    for (pi = ipins2.Begin(); !pi.End(); ++pi) {
        if ((*pi).GetTesterBusResourceItem().getRegisterBus().getUid() == uid) {
            if (slot < 0) {
                slot = (*pi).GetBoardSlot();
                seg = (*pi).GetBoardChannel() / 64;
            }
            if (pin_done.find((*pi).GetPinIndex()) == pin_done.end()) {
                if (pinCount++ == 0)
                    errorMessage = errorMessage + (const char*)(*pi).GetPinName();
                else 
                    errorMessage = errorMessage + "+" + (const char*)(*pi).GetPinName();
                pin_done.insert((*pi).GetPinIndex());
            }
        }
    }
    char buff[128];
    sprintf(buff, "slot %d, channels %d to %d.", slot, seg * 64, (seg * 64) + 63);
    errorMessage = errorMessage + "\" from Digital Setup \"" + (const char*)setup2.GetName() + "\" " + buff;
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,  errorMessage.c_str());           
}

static bool CTestCheckForPinConflict (int ctestProgSecId)
{
    bool isPinConflictFound = false;
    UTLProgramSection CTestProgSec (ctestProgSecId);
    if (CTestProgSec.Valid()) {
        std::string CTestName = CTestProgSec.GetSParam("CTestName");  
        unsigned num_secs = CTestProgSec.GetNumSubSections();
        int PinConflictCount = 0;
        std::set<int> uids;						// list of all uids used by the CC test
        std::vector<std::map<int, int> > seg_config(num_secs);		// indexed by sec, contains a map from uid to digital_id
        int sec = 0;
        for (sec = 0; sec < num_secs; sec++) {
            UTLProgramSection section(CTestProgSec.GetSubSectionId(sec));
            if (section.Valid() && (section.GetType() == UTLProgramSection::PST_CSection)) {
                int num_sub_tg = section.GetNumSubSections();
                for (int sub_tg = 0; sub_tg < num_sub_tg; sub_tg++) {
                    UTLProgramSection tg(section.GetSubSectionId(sub_tg));
                    if (tg.Valid() && (tg.GetType() == UTLProgramSection::PST_TestGroup)) {
                        int num_dig = tg.GetNumSubSections();
                        for (int sub = 0; sub < num_dig; sub++) {
                            UTLProgramSection dig(tg.GetSubSectionId(sub));
                            if (dig.Valid() && (dig.GetType() == UTLProgramSection::PST_DigitalSetup)) {
                                int digital_id = GetDigSetupIdForProgSecId(dig.GetId());
                                UTLDigitalSetupSupport dig_support(digital_id);
                                if (dig_support.Valid()) {
                                    PinML pins = dig_support.GetPins();
                                    if (pins.GetNumPins() > 0) {
                                        utl_IPinML ipins = UTL_GetInternalPinML(pins);
                                        ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
                                        for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                                            int uid = (*segItr).currRegisterBus() -> getUid();
                                            uids.insert(uid);
                                            if (seg_config[sec].find(uid) == seg_config[sec].end())		// only identify the first instance
                                                seg_config[sec][uid] = digital_id;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        for (std::set<int>::iterator it1 = uids.begin(); it1 != uids.end(); ++it1) {
            int uid = *it1;
            int ref = -1;
            for (sec = 0; sec < num_secs; sec++) {
                std::map<int, int>::iterator it2 = seg_config[sec].find(uid);
                if (it2 != seg_config[sec].end()) {
                    if (ref < 0)
                        ref = it2 -> second;
                    else {		// got a conflict on this section
                       isPinConflictFound = true; 
                       UTLDigitalSetupSupport setup1(ref);
                       UTLDigitalSetupSupport setup2(it2 -> second);
                       PrintCTestPinConflictInfo(uid, setup1, setup2);
                    }
                }
            }
        }
        if (isPinConflictFound) {
            std::string errorMessage =  "Overlap of digital resource usage is detected in Concurrent Test \"" + CTestName + "\". Under ConcurrentTest context each section\'s TestGroup digital resource usage needs to be mutually exclusive.\nCheck the previous Advisory messages(s) for additional details.";
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorMessage.c_str());                 
        }
    }
    return isPinConflictFound;
}

// ---------------------------------------------------------------------------

static bool GXDigitalProgSecConfigHandler (int progSecId)
{
// BJHRM    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter GXDigitalProgSecConfigHandler (progSecId = %d)", progSecId);
    UTLProgramSection ProgSec (progSecId);
    bool status = true;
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
        status = !(CTestCheckForPinConflict (progSecId));
        break;
    }
    case UTLProgramSection::PST_DigitalSetup:{
        int digitalSetupId = ProgSec.GetIParam ("DigitalDomainId");
        SetDigSetupIdForProgSecId (progSecId, digitalSetupId);
        DigitalSetupConfig (digitalSetupId);
        status = !(DigitalSetupCheckForPinConflict (digitalSetupId));
        break;
    }
    default:
        SetDigSetupIdForProgSecId (progSecId, -1);
        break;
    }
    return status;
} // GXDigitalProgSecConfigHandler ()

// ---------------------------------------------------------------------------

static void GXDigitalProgSecSetCxtHandler (int progSecId, int runTimeExecute)
{
// BJHRM    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter GXDigitalProgSecSetCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        // This is done in the CxtHandler because the ResAllocatorManager provides service to the
        // GX objects and drivers by supplying the full board resources for the segments used by
        // the PatternSetup.
        GX::ResAllocatorManager::ReportPatSetup(UTLRuntimeSupport::GetActiveSection(), digitalSetupId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
        if (runTimeExecute != 0) {
            // Clear the ResAllocatorManager cache for all sections at start of every CTestGroup
            GX::ResAllocatorManager::ReportPatSetup(UTLRuntimeSupport::GetActiveSection(), -1);
            GX::ResAllocatorManager::ResetSpeedLicense(-1);	// clear all PatSetup content, indicate start of CTest
        }
        break;
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }
} // GXDigitalProgSecSetCxtHandler ()

// ---------------------------------------------------------------------------

static void GXDigitalProgSecReleaseCxtHandler (int progSecId, int runTimeExecute)
{
// BJHRM    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter GXDigitalProgSecReleaseCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        if (runTimeExecute != 0) {
            if (digitalSetupId >= 0) {
                GX::ResAllocatorManager::ResetSpeedLicense(digitalSetupId);
            }
        }
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
        if (runTimeExecute != 0)
            GX::ResAllocatorManager::ResetSpeedLicense(-2);	// clear all PatSetup content, indicate end of CTest
        break;
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }
} // GXDigitalProgSecReleaseCxtHandler ()

// ---------------------------------------------------------------------------

static void GXDigitalProgSecEnableCxtHandler (int progSecId)
{
// BJHRM    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter GXDigitalProgSecEnableCxtHandler (progSecId = %d)", progSecId);

    UTLProgramSection ProgSec (progSecId);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
        break;
    case UTLProgramSection::PST_DigitalSetup: {
        int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
        break;
    }
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }
} // GXDigitalProgSecEnableCxtHandler ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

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
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// *****************************************************************************
// GX_PROGRAM_SECTION Property
// *****************************************************************************
class GX_PROGRAM_SECTION : public UTL_PROPERTY_STRUCT
{
public:
        GX_PROGRAM_SECTION () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PROGRAM_SECTION,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT& value);
};

void GX_PROGRAM_SECTION::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DT_PROG_SECTION_STRUCT& st = (UTL_DT_PROG_SECTION_STRUCT&) value;
    switch (st.Task) {
        case UTL_DT_PROG_SECTION_CONFIG:
            st.Result &= GXDigitalProgSecConfigHandler (st.ProgSecId);
            break;
        case UTL_DT_PROG_SECTION_SET:
            GXDigitalProgSecSetCxtHandler (st.ProgSecId, st.RunTimeExecute);
            break;
        case UTL_DT_PROG_SECTION_RELEASE:
            GXDigitalProgSecReleaseCxtHandler (st.ProgSecId, st.RunTimeExecute);
            break;
        case UTL_DT_PROG_SECTION_ENABLE:
            GXDigitalProgSecEnableCxtHandler (st.ProgSecId);
            break;
        default:
            break;
    }
}

// -----------------------------------------------------------------------------

void GX_DIGITAL_DRIVER::InitializeUtilities()
{
    pMan = GetPropertyManager();

    RegisterProperty (new GX_PROGRAM_SECTION ());
}
