// ---------------------------------------------------------------------------
// This file contains utility functions / methods used by xs_digital driver.
// ---------------------------------------------------------------------------

#include <UTLProgramSection.h>
#include <UTLProgramSectionSupport.h>

#include "XS_WFCompiler.h"

static std::vector<int> ProgSecIdToDigSetupIdLU (128, -1);

// ---------------------------------------------------------------------------

static void SetDigSetupIdForProgSecId (int id, int digitalSetupId)
{
     if (id >= 0)
        if (id >= ProgSecIdToDigSetupIdLU.size ())
            ProgSecIdToDigSetupIdLU.resize (id + 1, -1);
    ProgSecIdToDigSetupIdLU[id] = digitalSetupId;
}

// ---------------------------------------------------------------------------

static int GetDigSetupIdForProgSecId (int id)
{
    int digitalSetupId = -1;
    if (id < ProgSecIdToDigSetupIdLU.size ())
        digitalSetupId = ProgSecIdToDigSetupIdLU[id];
    return (digitalSetupId);
}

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

static void PrintCTestPinConflictInfo(int slot, const UTLDigitalSetupSupport& setup1, const UTLDigitalSetupSupport& setup2)
{
    UTL::SitesContext site_cxt;
    UTL::PinML pins1 = setup1.GetPins();
    utl_IPinML ipins1 = UTL_GetInternalPinML(pins1);
    ipins1.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    UTL::PinML pins2 = setup2.GetPins();
    utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
    ipins2.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
    
    string errorMessage("Pin(s) \""); 
    int pinCount = 0;             
    utl_IPinMLIter pi;
    std::set<int> pin_done;
    for (pi = ipins1.Begin(); !pi.End(); ++pi) {
        int base_slot = ((*pi).GetInstance() / PINS_PER_PE) & 0x1F;
        if (base_slot == slot) {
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
        int base_slot = ((*pi).GetInstance() / PINS_PER_PE) & 0x1F;
        if (base_slot == slot) {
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
    sprintf(buff, "slot %d, channels %d to %d.", slot, slot * PINS_PER_PE, (slot * PINS_PER_PE) + (PINS_PER_PE - 1));
    errorMessage = errorMessage + "\" from Digital Setup \"" + (const char*)setup2.GetName() + "\" " + buff;
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,  errorMessage.c_str());           
}

static bool CTestCheckForPinConflict (int ctestProgSecId)
{
    UTL::SitesContext site_cxt;
    bool isPinConflictFound = false;
    UTLProgramSection CTestProgSec (ctestProgSecId);
    if (CTestProgSec.Valid()) {
        std::string CTestName = CTestProgSec.GetSParam("CTestName");  
        unsigned num_secs = CTestProgSec.GetNumSubSections();
        int PinConflictCount = 0;
        std::set<int> slots;						// list of all slots used by the CC test
        std::vector<std::map<int, int> > seg_config(num_secs);		// indexed by sec, contains a map from slot to digital_id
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
                                    UTL::PinML pins = dig_support.GetPins();
                                    if (pins.GetNumPins() > 0) {
                                        utl_IPinML ipins = UTL_GetInternalPinML(pins);
                                        ipins.SetFilter(XS::WFCompilerManager::GetHardwareTypes());
                                        for (utl_IPinMLIter pi = ipins.Begin(); !pi.End(); ++pi) {
                                            int base_slot = ((*pi).GetInstance() / PINS_PER_PE) & 0x1F;
                                            slots.insert(base_slot);
                                            if (seg_config[sec].find(base_slot) == seg_config[sec].end())	// only identify the first instance
                                                seg_config[sec][base_slot] = digital_id;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        for (std::set<int>::iterator it1 = slots.begin(); it1 != slots.end(); ++it1) {
            int slot = *it1;
            int ref = -1;
            for (sec = 0; sec < num_secs; sec++) {
                std::map<int, int>::iterator it2 = seg_config[sec].find(slot);
                if (it2 != seg_config[sec].end()) {
                    if (ref < 0)
                        ref = it2 -> second;
                    else {		// got a conflict on this section
                       isPinConflictFound = true; 
                       UTLDigitalSetupSupport setup1(ref);
                       UTLDigitalSetupSupport setup2(it2 -> second);
                       PrintCTestPinConflictInfo(slot, setup1, setup2);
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

extern bool LtxUnitTestProgram;

// ---------------------------------------------------------------------------

static void XsDigitalProgSecConfigHandler (int id)
{
    UTLProgramSection ProgSec (id);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = -1;
        int digitalPSId = FindDigitalSetupProgramSectionId(ProgSec);
        if (digitalPSId != -1) {
            UTLProgramSection DigitalProgSec(digitalPSId);
            digitalSetupId = DigitalProgSec.GetIParam("DigitalDomainId");
        }
        SetDigSetupIdForProgSecId(id, digitalSetupId);
// fprintf(stdout, "XsDigitalProgSecConfigHandler - TestGroup: Configuring setup %d\n", digitalSetupId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:{
        SetDigSetupIdForProgSecId(id, -1);
        CTestCheckForPinConflict(id);
// fprintf(stdout, "XsDigitalProgSecConfigHandler - CTestGroup: \n");
        break;
    }
    case UTLProgramSection::PST_DigitalSetup:{
        int digitalSetupId = ProgSec.GetIParam ("DigitalDomainId");
        SetDigSetupIdForProgSecId (id, digitalSetupId);
// fprintf(stdout, "XsDigitalProgSecConfigHandler - Configuring setup %d\n", digitalSetupId);
        break;
    }
    default:
        SetDigSetupIdForProgSecId (id, -1);
        break;
    }
}

// ---------------------------------------------------------------------------

static void XsDigitalProgSecSetCxtHandler (int id)
{
    UTLProgramSection ProgSec(id);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalSetupId = GetDigSetupIdForProgSecId(id); 
								// I had to put the following in to insure the pattern descrepancy did not go off. This code
								// may be in conflict with ConcurrentTest. If so, please consult with me before changing it. Mark.
        XS::ResAllocatorManager::ResetSegments(15);		// put all boards out to segment 15
        XS::ResAllocatorManager::instance() -> SetPatSetup(digitalSetupId, true);
// fprintf(stdout, "XsDigitalProgSecSetCxtHandler - Enabling setup %d\n", digitalSetupId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
        XS::ResAllocatorManager::ResetSegments(15);		// put all boards out to segment 15
        break;
// fprintf(stdout, "XsDigitalProgSecSetCxtHandler - Reseting SEGID\n");
        break;
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }
}

// ---------------------------------------------------------------------------

static void XsDigitalProgSecReleaseCxtHandler (int id)
{
    UTLProgramSection ProgSec (id);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        // Release all the installed/used boards
        int digitalSetupId = GetDigSetupIdForProgSecId(id); 
        XS::ResAllocatorManager::instance() -> SetPatSetup(digitalSetupId, false);
// fprintf(stdout, "XsDigitalProgSecReleaseCxtHandler - Disabling setup %d\n", digitalSetupId);
        break;
    }
    case UTLProgramSection::PST_CTestGroup:
    default:
        break;
    }
}

// ---------------------------------------------------------------------------

static void XsDigitalProgSecEnableCxtHandler (int id)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter XsDigitalProgSecEnableCxtHandler (id = %d)", id);
    UTLProgramSection ProgSec (id);
    switch (ProgSec.GetType ()) {
    case UTLProgramSection::PST_TestGroup: {
        int digitalPSId = FindDigitalSetupProgramSectionId (ProgSec);
        XS::ResAllocatorManager::instance() -> EnablePatSetup();
// fprintf(stdout, "XsDigitalProgSecEnableCxtHandler - Enabling setup\n");
        break;
    }
    case UTLProgramSection::PST_CTestGroup: {
        break;
    }
    default:
        // No action for other and invalid ProgramSectionType
        break;
    }
}

// ---------------------------------------------------------------------------

void XsDigitalProgSecHandler (const UTL_GENERIC_STRUCT &value)
{
    UTLProgramSectionEventStruct &pse_struct = (UTLProgramSectionEventStruct &)value;
    UTL_PROGRAM_SECTION_EVENTS event = (UTL_PROGRAM_SECTION_EVENTS)(pse_struct.Event);
    int param1 = pse_struct.Param1;
    switch (event) {
    case UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT:
        XsDigitalProgSecConfigHandler (param1);
        break;
    case UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT:
        XsDigitalProgSecSetCxtHandler (param1);
        break;
    case UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT:
        XsDigitalProgSecReleaseCxtHandler (param1);
        break;
    case UTL_PROGRAM_SECTION_ENABLE_CONTEXT_EVENT:
        XsDigitalProgSecEnableCxtHandler (param1);
        break;
    default:
        break;
    }
}

// ---------------------------------------------------------------------------
