// ---------------------------------------------------------------------------
// This file contains utility functions / methods used by phx_digital driver.
// ---------------------------------------------------------------------------

#include "D96_digital.h"
#include <UTL_ModelSupport.h>
#include <UTLProgramSection.h>
#include <UTLProgramSectionSupport.h>
#include <DMD_PatternExec.h>
#include "CInstrumentManager.h"
#include <Profiler/Region_Timer.hxx>
#include "primitives.h"

// ---------------------------------------------------------------------------

static UTL_PROPERTY_MANAGER *pMan = NULL;

// Static lookup between Program Section Id to Digital Setup Id.
static std::vector<int> ProgSecIdToDigSetupIdLU (128, -1);

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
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

static void DigitalSetupConfig (int digitalSetupId)
{
    try {
        if (digitalSetupId >= 0) {
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            int myHwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType();
    
            UTLDigitalSetupSupport dsSupport(digitalSetupId);
            bool hasHardwareMultisite = /* dsSupport.HasHardwareMultisite() */ false;   // Commented out until HWMS support is put in for DPIN96
    
            // Configure for each slice (and each site, if hardware multisite)
            UTLDigitalSliceIter sliceIter = dsSupport.GetDigitalSliceIter();
            unsigned int sliceId = 0;       // DPIN supports only one slice
            for (sliceIter.Begin(GetDigitalFilter()); !sliceIter.End(); ++sliceIter, ++sliceId) {
    
                const PinML slicePins = dsSupport.GetPins(*sliceIter);
                csc::SignalID sliceSignalId = UTL_DMDGetSignalID(UTL_GetInternalPinML(slicePins), myHwType);
                if (sliceSignalId == 0 ) // no DMD pin.
                    continue;
    
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this
                for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
                    int dmdSite = UTL_DMDSites::getDMDSite(*siteIter);
                    instrMgr->configDigitalSetup(digitalSetupId, sliceId, dmdSite, sliceSignalId);
                }
                instrMgr->configDigitalSetup(digitalSetupId, sliceId, -1, sliceSignalId); // all sites, one slice
            }
    
            // Also configure for all slices and sites (the whole digital setup)
            const PinML setupPins = dsSupport.GetPins();
            csc::SignalID dsSignalId = UTL_DMDGetSignalID(UTL_GetInternalPinML(setupPins), myHwType);
            instrMgr->configDigitalSetup(digitalSetupId, 0, -1, dsSignalId);  // all slices and all sites              
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
} // DigitalSetupConfig ()

// ---------------------------------------------------------------------------
#if 0 // called from DigitalSetupCheckForPinConflict, code is currently disabled due to lack of HWMS
static void PrintHWMultiSitePinConflictInfo(const std::set<int>& conflictBoards, const std::string& digitalSetupName, const PinML& slicePins)
{
    for (set<int>::iterator iter = conflictBoards.begin(); iter != conflictBoards.end(); ++iter) {
        unsigned numPins = slicePins.GetNumPins();
        const utl_IPinML iPins = UTL_GetInternalPinML(slicePins);          
        for (SiteIter siteIter_1 = LoadedSites.Begin(); !siteIter_1.End(); ++siteIter_1) {
            std::stringstream errorStream_1;
            errorStream_1 << "Site " << siteIter_1.GetValue() << " pins \"";
            int pinCount = 0;   
            for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                const utl_PinSRec pinSRec = iPins.GetPinRec (*siteIter_1, pinIndex);
                int slot = pinSRec.GetBoardSlot();
                if (slot == *iter) {
                    if (pinCount++ == 0) {
                        errorStream_1 << pinSRec.GetPinName();
                    }
                    else {
                        errorStream_1 << "+" << pinSRec.GetPinName();
                    }
                 }
            }
            errorStream_1 << "\" of Digital Setup \"" << digitalSetupName << "\" shares digital resource with "; 

            SiteIter siteIter_2(siteIter_1);
            for (++siteIter_2; !siteIter_2.End(); ++siteIter_2) {
                std::stringstream errorStream_2;
                int pinCount = 0;
                for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                    const utl_PinSRec pinSRec = iPins.GetPinRec (*siteIter_2, pinIndex);
                    int slot = pinSRec.GetBoardSlot();
                    if (slot == *iter) {
                        if (pinCount++ == 0) {
                            errorStream_2 << " Site " << siteIter_2.GetValue() << " pins \"" << pinSRec.GetPinName();
                        }
                        else {
                            errorStream_2 << "+" << pinSRec.GetPinName();
                        }
                    }
                }
                errorStream_2 << "\".";
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,  (errorStream_1.str()+errorStream_2.str()).c_str() );    
            } // siteIter_2
        } // siteIter_1      
    } // conflictBoards
}
#endif

static void PrintSlicePinConflictInfo(const std::vector<int>& conflictBoards, const std::string& digitalSetupName, 
                                      const PinML& slicePins_1, const PinML& slicePins_2)
{
    for (int i = 0; i < conflictBoards.size(); ++i) {
        unsigned numPins = slicePins_1.GetNumPins();
        const utl_IPinML iPins_1 = UTL_GetInternalPinML(slicePins_1);
        string errorMessage("Pins \""); 
        int pinCount = 0;             
        for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                const utl_PinSRec pinSRec = iPins_1.GetPinRec (*siteIter, pinIndex);
                int slot = pinSRec.GetBoardSlot();
                if (slot == conflictBoards[i]) {
                    if (pinCount++ == 0) {
                        errorMessage = errorMessage + (const char*)pinSRec.GetPinName();
                    }
                    else {
                        errorMessage = errorMessage + "+" + (const char*)pinSRec.GetPinName();
                    }
                    break;
                }
            }
        }
        errorMessage = errorMessage + "\" from Digital Setup \"" +  digitalSetupName + "\" shares digital resource with Pins \""; 
        numPins = slicePins_2.GetNumPins();
        const utl_IPinML iPins_2 = UTL_GetInternalPinML(slicePins_2);
        pinCount = 0;
        for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                const utl_PinSRec pinSRec = iPins_2.GetPinRec (*siteIter, pinIndex);
                int slot = pinSRec.GetBoardSlot();
                if (slot == conflictBoards[i]) {
                    if (pinCount++ == 0) {
                        errorMessage = errorMessage + (const char*)pinSRec.GetPinName();
                    }
                    else {
                        errorMessage = errorMessage + "+" + (const char*)pinSRec.GetPinName();
                    }
                    break;
                }
            }
        }
        errorMessage = errorMessage + "\".";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,  errorMessage.c_str());           
    }
}

static bool DigitalSetupCheckForPinConflict (int digitalSetupId)
{
    bool isPinConflictFound = false;
    try {
        if (digitalSetupId >= 0) {
    
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            int myHwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType();
    
            UTLDigitalSetupSupport dsSupport(digitalSetupId);
            std::string dsName(dsSupport.GetName());
#if 0    
            // Check for Pin Conflict between Sites in each Slice
//            if (dsSupport.HasHardwareMultisite()) {		// commented out until HWMS support is put in
              if (false) {
    
                bool isHWMultiSitePinConflictFound = false;
                UTLDigitalSliceIter sliceIter = dsSupport.GetDigitalSliceIter();
                unsigned int sliceId = 0;           // DPIN supports only one slice
                for (sliceIter.Begin(GetDigitalFilter()); !sliceIter.End(); ++sliceIter, ++sliceId) {
    
                    set<int> setConflictBoards;
                    const PinML slicePins = dsSupport.GetPins(*sliceIter);
                    csc::SignalID sliceSignalId = UTL_DMDGetSignalID(UTL_GetInternalPinML(slicePins), myHwType);
    
					if ( sliceSignalId == 0) // not DMD pin
						continue;
					SitesContext site_cxt(LOADED_SITES_TYPE);
                    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
						int dmdSite = UTL_DMDSites::getDMDSite(*siteIter);
                        SiteIter siteIter_2(siteIter);    
                        for (++siteIter_2; !siteIter_2.End(); ++siteIter_2) {
							int dmdSite_2 = UTL_DMDSites::getDMDSite(*siteIter_2);
                            std::vector<int> conflictBoards;
                            if (instrMgr->isThereResourceConflictInDigitalSetup(digitalSetupId, 
                                                                               sliceId, 
                                                                               *siteIter, 
                                                                               sliceSignalId,
                                                                               sliceId,
                                                                               dmdSite_2,
                                                                                sliceSignalId,
                                                                                conflictBoards)) {
                                isHWMultiSitePinConflictFound = true;
                                isPinConflictFound = true;
                                setConflictBoards.insert(&conflictBoards[0], &conflictBoards[0]+conflictBoards.size());
                            }
                        } 
                    }
                    PrintHWMultiSitePinConflictInfo(setConflictBoards, dsName, slicePins);               
                } // sliceIter
    
                if (isHWMultiSitePinConflictFound) {
                    std::string errorMessage =  "Overlap of digital resource usage is detected in Digital Setup \"" + dsName + "\". Digital setup under hardware multi-site configuration requires each site\'s digital resource usage to be mutually exclusive.\nCheck the previous Advisory messages(s) for additional details.";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());
                }
            } // if (dsSupport.HasHardwareMultisite())
#endif    
            // Check for Pin Conflict between Slices
            if (dsSupport.GetNumDigitalSlices() > 1) {
    
                bool isMTDPinConflictFound = false;
                UTLDigitalSliceIter sliceIter1 = dsSupport.GetDigitalSliceIter();
                unsigned int sliceId_1 = 0;         // DPIN supports only one slice
                for (sliceIter1.Begin(GetDigitalFilter()); !sliceIter1.End(); ++sliceIter1, ++sliceId_1) {
    
                    const PinML slicePins_1 = dsSupport.GetPins(*sliceIter1);
                    csc::SignalID sliceSignalId_1 = UTL_DMDGetSignalID(UTL_GetInternalPinML(slicePins_1), myHwType);
    
                    // start inner loop from outer loop position + 1
                    UTLDigitalSliceIter sliceIter2(sliceIter1);
                    unsigned int sliceId_2 = sliceId_1;
                    for (++sliceIter2, ++sliceId_2; !sliceIter2.End(); ++sliceIter2, ++sliceId_2) {
    
                        vector<int> conflictBoards;
                        const PinML slicePins_2 = dsSupport.GetPins(*sliceIter2);
                        csc::SignalID sliceSignalId_2 = UTL_DMDGetSignalID(UTL_GetInternalPinML(slicePins_2), myHwType);
                        if (instrMgr->isThereResourceConflictInDigitalSetup(digitalSetupId,
                                                                           sliceId_1, 
                                                                           -1, 
                                                                           sliceSignalId_1,
                                                                           sliceId_2,
                                                                           -1,
                                                                            sliceSignalId_2,
                                                                            conflictBoards)) {
                            isMTDPinConflictFound = true;
                            isPinConflictFound = true;
                            PrintSlicePinConflictInfo(conflictBoards, dsName, slicePins_1, slicePins_2);  
                        }
                    } // sliceIter2
                } // sliceIter1
                if (isMTDPinConflictFound) {
                    std::string errorMessage =  "Overlap of digital resource usage is detected in Digital Setup \"" + dsName + "\". Digital setup under multi-time-domain configuration requires each time domain\'s digital resource usage to be mutually exclusive.\nCheck the previous warning messages(s) for additional details.";
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorMessage.c_str());        
                }
            } // if (dsSupport.GetNumDigitalSlices() > 1)
        } // if (digitalSetupId >= 0)
    
        return isPinConflictFound;
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
} // DigitalSetupCheckForPinConflict ()

// ---------------------------------------------------------------------------

static void PrintCTestPinConflictInfo(const std::vector<int>& conflictBoards, 
                                      const UTLDigitalSetupSupport& digitalSetup_1, const PinML& dsPins_1, 
                                      const UTLDigitalSetupSupport& digitalSetup_2, const PinML& dsPins_2)
{
    for (int i = 0; i < conflictBoards.size(); ++i) {
        unsigned numPins = dsPins_1.GetNumPins();
        const utl_IPinML iPins_1 = UTL_GetInternalPinML(dsPins_1);
        string errorMessage("Pin(s) \""); 
        int pinCount = 0;             
        for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                const utl_PinSRec pinSRec = iPins_1.GetPinRec (*siteIter, pinIndex);
                int slot = pinSRec.GetBoardSlot();
                if (slot == conflictBoards[i]) {
                    if (pinCount++ == 0) {
                        errorMessage = errorMessage + (const char*)pinSRec.GetPinName();
                    }
                    else {
                        errorMessage = errorMessage + "+" + (const char*)pinSRec.GetPinName();
                    }
                    break;
                }
            }
        }
        errorMessage = errorMessage + "\" from Digital Setup \"" + (const char*)digitalSetup_1.GetName() + "\" shares digital resource with pins \""; 
        numPins = dsPins_2.GetNumPins();
        const utl_IPinML iPins_2 = UTL_GetInternalPinML(dsPins_2);
        pinCount = 0;
        for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                const utl_PinSRec pinSRec = iPins_2.GetPinRec (*siteIter, pinIndex);
                int slot = pinSRec.GetBoardSlot();
                if (slot == conflictBoards[i]) {
                    if (pinCount++ == 0) {
                        errorMessage = errorMessage + (const char*)pinSRec.GetPinName();
                    }
                    else {
                        errorMessage = errorMessage + "+" + (const char*)pinSRec.GetPinName();
                    }
                    break;
                }
            }
        }
        errorMessage = errorMessage + "\" from Digital Setup \"" + (const char*)digitalSetup_2.GetName() + "\".";
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY,  errorMessage.c_str());           
    }
}

static bool CTestCheckForPinConflict (int ctestProgSecId)
{
    bool isPinConflictFound = false;
    try {
        UTLProgramSection CTestProgSec (ctestProgSecId);
        if (CTestProgSec.Valid()) {
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            int myHwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType();
            std::string CTestName = CTestProgSec.GetSParam("CTestName");  
            unsigned numSections = CTestProgSec.GetNumSubSections();
            int PinConflictCount = 0;
            for (int secIndex_1 = 0; secIndex_1 < numSections; ++secIndex_1) {
                UTLProgramSection Section_1 (CTestProgSec.GetSubSectionId(secIndex_1));
                if (!Section_1.Valid() || (Section_1.GetType() != UTLProgramSection::PST_CSection) || (Section_1.GetNumSubSections() <= 0)) {
                    continue;
                }
                for (int secIndex_2 = secIndex_1 + 1; secIndex_2 < numSections; ++secIndex_2) {
                    UTLProgramSection Section_2 (CTestProgSec.GetSubSectionId(secIndex_2));
                    if (!Section_2.Valid() || (Section_2.GetType() != UTLProgramSection::PST_CSection) || (Section_2.GetNumSubSections() <= 0)) {
                        continue;
                    }
    
                    // Iterate through Section 1 Digital Setups
                    unsigned numTestGroups_1 =  Section_1.GetNumSubSections();          
                    for (int tgIndex_1 = 0; tgIndex_1 < numTestGroups_1; ++tgIndex_1) {
                        UTLProgramSection TG_1 (Section_1.GetSubSectionId(tgIndex_1));
                        if (!TG_1.Valid() || (TG_1.GetType() != UTLProgramSection::PST_TestGroup) || (TG_1.GetNumSubSections() <= 0)) {
                            continue;
                        }
                        unsigned numDigitalSetups_1 = TG_1.GetNumSubSections();
                        for (int dsIndex_1 = 0; dsIndex_1 < numDigitalSetups_1; ++dsIndex_1) {
                            UTLProgramSection DS_1 (TG_1.GetSubSectionId(dsIndex_1));
                            if (!DS_1.Valid() || (DS_1.GetType() != UTLProgramSection::PST_DigitalSetup)) {
                                continue;                  
                            }
    
                            int digitalSetupId_1 = GetDigSetupIdForProgSecId (DS_1.GetId ());
                            UTLDigitalSetupSupport digitalSetup_1 (digitalSetupId_1);
    
                            const PinML dsPins_1 = digitalSetup_1.GetPins();
                            csc::SignalID dsSignalId_1 = UTL_DMDGetSignalID(UTL_GetInternalPinML(dsPins_1), myHwType);
    
                            // Compare with Section 2 Digital Setups
                            unsigned numTestGroups_2 =  Section_2.GetNumSubSections();          
                            for (int tgIndex_2 = 0; tgIndex_2 < numTestGroups_2; ++tgIndex_2) {
                                UTLProgramSection TG_2 (Section_2.GetSubSectionId(tgIndex_2));
                                if (!TG_2.Valid() || (TG_2.GetType() != UTLProgramSection::PST_TestGroup) || (TG_2.GetNumSubSections() <= 0)) {
                                    continue;
                                }
    
                                unsigned numDigitalSetups_2 = TG_2.GetNumSubSections();
                                for (int dsIndex_2 = 0 ; dsIndex_2 < numDigitalSetups_2 ; ++dsIndex_2) {
                                    UTLProgramSection DS_2 (TG_2.GetSubSectionId(dsIndex_2));
                                    if (!DS_2.Valid() || (DS_2.GetType() != UTLProgramSection::PST_DigitalSetup)) {
                                        continue;                  
                                    }
    
                                    int digitalSetupId_2 = GetDigSetupIdForProgSecId (DS_2.GetId ());
                                    UTLDigitalSetupSupport digitalSetup_2 (digitalSetupId_2);
    
                                    const PinML dsPins_2 = digitalSetup_2.GetPins();
                                    csc::SignalID dsSignalId_2 = UTL_DMDGetSignalID(UTL_GetInternalPinML(dsPins_2), myHwType);
                                    std::vector<int> conflictBoards;
                                    if (instrMgr->isThereResourceConflictBetweenDigitalSetups(digitalSetupId_1, 
                                                                                              dsSignalId_1, 
                                                                                              digitalSetupId_2,
                                                                                              dsSignalId_2,
                                                                                              conflictBoards)) {
                                        isPinConflictFound = true;
                                        PrintCTestPinConflictInfo(conflictBoards, digitalSetup_1, dsPins_1, digitalSetup_2, dsPins_2);
                                    }
                                } // dsIndex_2
                            } // tgIndex_2
                        } // dsIndex_1
                    } // tgIndex_1
                } // secIndex_2
            } // secIndex_1
    
            if (isPinConflictFound) {
                std::string errorMessage =  "Overlap of digital resource usage is detected in Concurrent Test \"" + CTestName + "\". Under ConcurrentTest context each section\'s TestGroup digital resource usage needs to be mutually exclusive.\nCheck the previous Advisory messages(s) for additional details.";
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorMessage.c_str());                 
            }
        } // Valid()
	return isPinConflictFound;
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return isPinConflictFound;
    }
} // CTestCheckForPinConflict ()

// ---------------------------------------------------------------------------

static bool D96DigitalProgSecConfigHandler (int progSecId)
{
    TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter D96DigitalProgSecConfigHandler (progSecId = %d)", progSecId);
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
} // D96DigitalProgSecConfigHandler ()

// ---------------------------------------------------------------------------

static void D96DigitalProgSecSetCxtHandler (int progSecId, int runTimeExecute)
{
    try {
        TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter D96DigitalProgSecSetCxtHandler (progSecId = %d)", progSecId);
    
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    
        UTLProgramSection ProgSec (progSecId);
        switch (ProgSec.GetType ()) {
        case UTLProgramSection::PST_TestGroup: {
            int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
            // Send the set notification unconditionally
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice 
            instrMgr->setDigitalSetup(UTLRuntimeSupport::GetActiveSection(), digitalSetupId, 0, -1); 
            break;
        }
        case UTLProgramSection::PST_CTestGroup:
            // Enable all the installed/used boards
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice            
            instrMgr->setDigitalSetup(UTLRuntimeSupport::GetActiveSection(), -1, 0, -1);
            if (runTimeExecute != 0) {
                // Clear the WFCManager cache for all sections at start of every CTestGroup
                DMD_WFCManager::Instance() -> StartOfCTestGroup ();
            }
            break;
        default:
            // No action for other and invalid ProgramSectionType
            break;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
} // D96DigitalProgSecSetCxtHandler ()

// ---------------------------------------------------------------------------

static void D96DigitalProgSecReleaseCxtHandler (int progSecId, int runTimeExecute)
{
    try {
        TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter D96DigitalProgSecReleaseCxtHandler (progSecId = %d)", progSecId);
    
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    
        UTLProgramSection ProgSec (progSecId);
        switch (ProgSec.GetType ()) {
        case UTLProgramSection::PST_TestGroup: {
            int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
            if (runTimeExecute != 0) {
                if (digitalSetupId >= 0) {
    
                    // remove all VMC modifications for the last burst executed within this digital setup
                    int burstId = DMD_PatExecMgr::Instance()->getActiveBurstId();
                    if (burstId >= 0) {
                        DMD_PatternExec* patExec = DMD_PatExecMgr::Instance()->GetPatternExec(burstId);
                        if (patExec != NULL) {
                            patExec->removeAllVMCModifications();
                        }
                    }
                }
            }
            // Send the release notification unconditionally
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice            
            instrMgr->releaseDigitalSetup(UTLRuntimeSupport::GetActiveSection(), digitalSetupId, 0, -1);
            break;
        }
        case UTLProgramSection::PST_CTestGroup:
            // Enable all the installed/used boards
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice            
            instrMgr->releaseDigitalSetup(UTLRuntimeSupport::GetActiveSection(), -1, 0, -1);
            break;
        default:
            // No action for other and invalid ProgramSectionType
            break;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
} // D96DigitalProgSecReleaseCxtHandler ()

// ---------------------------------------------------------------------------

static void D96DigitalProgSecEnableCxtHandler (int progSecId)
{
    try {
        TR_DEBUG1 (EV_SID_SPARE8, BIT_16, 0, "Enter D96DigitalProgSecEnableCxtHandler (progSecId = %d)", progSecId);
    
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    
        UTLProgramSection ProgSec (progSecId);
        switch (ProgSec.GetType ()) {
        case UTLProgramSection::PST_TestGroup: {
            int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
            // Send the enable notification unconditionally
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice             
            instrMgr->enableDigitalSetup(UTLRuntimeSupport::GetActiveSection(), digitalSetupId, 0, -1);
            break;
        }
        case UTLProgramSection::PST_CTestGroup:
            // Enable all the installed/used boards
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice             
            instrMgr->enableDigitalSetup(UTLRuntimeSupport::GetActiveSection(), -1, 0, -1);
            break;
        case UTLProgramSection::PST_DigitalSetup: {
            int digitalSetupId = GetDigSetupIdForProgSecId (progSecId);
            // Send the enable notification unconditionally
            // (sectionId, digitalSetupId, sliceId, siteNum), sliceId always 0, DPIN supports only one slice            
            instrMgr->enableDigitalSetup(UTLRuntimeSupport::GetActiveSection(), digitalSetupId, 0, -1);
            break;
        }
        default:
            // No action for other and invalid ProgramSectionType
            break;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
} // D96DigitalProgSecEnableCxtHandler ()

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
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// *****************************************************************************
// D96_PROGRAM_SECTION Property
// *****************************************************************************
class D96_PROGRAM_SECTION : public UTL_PROPERTY_STRUCT
{
public:
        D96_PROGRAM_SECTION () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PROGRAM_SECTION,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_PROGRAM_SECTION::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DT_PROG_SECTION_STRUCT& st = (UTL_DT_PROG_SECTION_STRUCT&) value;
    switch (st.Task) {
        case UTL_DT_PROG_SECTION_CONFIG:
            st.Result &= D96DigitalProgSecConfigHandler (st.ProgSecId);
            break;
        case UTL_DT_PROG_SECTION_SET:
            D96DigitalProgSecSetCxtHandler (st.ProgSecId, st.RunTimeExecute);
            break;
        case UTL_DT_PROG_SECTION_RELEASE:
            D96DigitalProgSecReleaseCxtHandler (st.ProgSecId, st.RunTimeExecute);
            break;
        case UTL_DT_PROG_SECTION_ENABLE:
            D96DigitalProgSecEnableCxtHandler (st.ProgSecId);
            break;
        default:
            break;
    }
}

// -----------------------------------------------------------------------------

void DIGITAL_D96_DRIVER::InitializeUtilities()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_PROGRAM_SECTION ());
}
