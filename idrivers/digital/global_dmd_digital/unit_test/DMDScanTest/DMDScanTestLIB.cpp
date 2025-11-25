//-----------------------------------------------------------------------------
// DMDScanTestLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the Scan  functionality of the Dpin96  driver.
// It includes Scan HW image creation, Scan data loading and execution. 
// The test requires an Odd-Even loadboard, since it drives on  odd pins and compares on evens.
// It runs on a single Dpin96 board in slot 0, and has 2 sites: pins[0..31] for site 1 and pins[32..63] for site 2
// Requires a tester with at least 1 dibu board, in order to pass.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

//#include <DMD_DigCaptMemMgr.h>

#include <unit_test/LtxUtso.h>
#include "DMD_PatternExec.h"


using namespace std;

static StringS ActiveBurst;
TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  bool IsEUT()
  {
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
  }

  // <add local helpers here>
}



void Breakpoint (const char* BPName)
{
    //char *BPName = "AfterBurst";
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

bool is32M(SITE site)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();

    // get the Diamond signal ID of the first pin in the currently active Pattern Sequence pin group
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter piter = iPins.Begin(site);
    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);

    // get the Diamond resource ID for the signal ID
    int dmdSite = (int) site - 1;
    std::vector<CSCRM_ResChannelPair*> *resChannels = resMap->getResChannel(signalId, dmdSite);
    csc::ResID resourceId = (*resChannels)[0]->getResource();

    // get the vector memory size of the board containing the resource ID
    CSCRM_ResourceInfo* resInfo = resMap->getResourceInfoByID(resourceId);
    csc::Slot slotNum = resInfo->getSlot();
    csc::VecMemSize memSize = instrMgr->getVMemDepth(csc::keInstrumentType_DPin96, slotNum);

    return ((memSize == CSCCardImpBase::VM_32M) || (memSize == CSCCardImpBase::VM_64M));
}

bool has32M()
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (is32M(*siteItr)) {
            return true;
        }
    }
    return false;
}


int GetMaxScanBus()
{
    int maxScanBusCount = 8;
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCInstrumentType* instrType = instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96);
    if ( instrType) 
      maxScanBusCount = instrType->getMaxScanBusCount();

    return maxScanBusCount;
}



bool VerifyScanResolve (const char* PatName, int num_pairs, int num_single_pins) 
{
    bool status = false;
    UTL::Pattern pat(PatName);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,1);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType patType(D96_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);
    DMD_PatternLV* dmd_patlv = DMD_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    int num_3bit_pins = 0;
    int num_6bit_pins = 0;
    
    if (dmd_patlv != NULL) {
        int scanid = dmd_patlv->GetScanConfigId();
	 DMD_ScanSetup* scanSetup = DMD_ScanSetup::GetScanSetup(scanid);
	if (scanSetup != NULL) {
	    std::map<int, int>& scanChainMap = scanSetup->GetScanChainMap();
	    int chainCount = scanChainMap.size();
	    if (chainCount == num_single_pins + num_pairs) {
	    
	        std::map<int, int>::iterator scanChainMap_it;
		
		// get the scan chain data for each of the scan chains before loading the blocks
		for (scanChainMap_it = scanChainMap.begin(); scanChainMap_it != scanChainMap.end(); scanChainMap_it++) 	      {
		    int chain_pgid = scanChainMap_it->first;
		    PinML chain_pins = UTL_GetPinMLFromPgid(chain_pgid);
		    const utl_IPinML chain_ipins = UTL_GetInternalPinML(chain_pins);
		    int NumPins = chain_ipins.GetNumPins();
		    if (NumPins == 2)
		        num_3bit_pins++;
		    else
		        num_6bit_pins++;
		}
	    }
	}
    }
    if (num_6bit_pins == num_single_pins && num_3bit_pins == num_pairs)
      status = true;
    
  return status;
}

//------------------------------------------------------------------------------
//  Tests
//------------------------------------------------------------------------------

TEST(DMDScanTest)
{
// run on tester only
//    if (isSim())
//        return;


    std::cout << "\n===========================================================" << std::endl;
    std::cout << "Start of DMD Scan HUT tests - DMDScanTest " << std::endl;
    std::cout << "===========================================================" << std::endl;



    cout << "-------------------------------" << endl;
    std::cout << "Verify Scan I/O resolve in full flow " << std::endl;
    cout << "-------------------------------" << endl;

    BaseSymbol *symb = TR_FindSymbol("PWTFlow");
    if (symb)
      symb->ExecPrep();

    const char* brNameE = "AfterFlowExecPrep";
    Breakpoint(brNameE);
    
    bool scan_resolve_good = VerifyScanResolve("ScanPat9a", 8, 0);
    CHECK(scan_resolve_good == true);

    scan_resolve_good = VerifyScanResolve("ScanPat7a", 1, 0);
    CHECK(scan_resolve_good == true);

    scan_resolve_good = VerifyScanResolve("ScanPat5a", 2, 1);
    CHECK(scan_resolve_good == true);


   scan_resolve_good = VerifyScanResolve("ScanPata", 1, 0);
    CHECK(scan_resolve_good == true);

    //bool onTester = evc_RunTime::ConnectedToTester();
    UnitTestSetupObjects setupObjects("ScanTest5__0", "Mask1", "DCMask","pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan)" << endl;
        cout << "-------------------------------" << endl;
     
	// force resolve of ScanPat which is contiguosly linked to ScanPat2 in ThScan. ThFunc
	// only contains ScanPat2 (non scan pattern) but it will also resolve ScanPat because
	// on the Contiguous hook up in ThScan. This was causing a problem with resolve for
	// ScanPat. This execute is to verify that this issue is fixed.
        resultsM = DIGITAL.TestPattern(StringS("ThFunc"), false, TM_PASS);


        resultsM = DIGITAL.TestPattern(StringS("ThScan"), false, TM_PASS);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName = "ThScan";
        Breakpoint(brName);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
	   //           int32 ThScanCycleCount = has32M() ? 63 : 66;
	   int32 ThScanCycleCount = has32M() ? 63296 : 63299;

           int32 cycleCount = instrMgr->getTotalCycleCount();
           CHECK(cycleCount == ThScanCycleCount);
           if (cycleCount != ThScanCycleCount) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
               cout << ".  Expected = " << ThScanCycleCount << endl;
           }
        }
           
//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan2)" << endl;
        cout << "-------------------------------" << endl;

        
        bool enableDlog = true;
        const int maxFails = 100;
        resultsM = DIGITAL.TestPattern(StringS("ThScan2"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        const char* brName2 = "ThScan2 - failing burst";
        Breakpoint(brName2);

	bool scan_resolve_ok = VerifyScanResolve("ScanPat3", 1, 0);
	CHECK(scan_resolve_ok == true);
 


        if (!isSim()) {
           int32 ThScanCycleCount2 = has32M() ? 1190 : 1193;
           int32 cycleCount2 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount2 == ThScanCycleCount2);
           cout << "cyclecnt: " << cycleCount2 <<endl;
           //DIGITAL.ExecutePattern(StringS("Th2"));
           CHECK(resultsM == TM_FAIL);
           if (resultsM != TM_FAIL) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
               }
           }
           CHECK(DIGITAL.GetScanInfoAvailable() == false);
           IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
           CHECK(numPatInfoRecs == 99);
           cout << numPatInfoRecs<<endl;
           
           DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
           CHECK(patternInfo.Burst != UTL_VOID);
           CHECK(patternInfo.Setup != UTL_VOID);
           CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
           CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
           CHECK(patternInfo.NumRecords[SITE_1] == 99);
           
              DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();   
           for (int i=0; i < patternInfo.NumRecords[SITE_1]; ++i)
           {
               cout <<  patternPinInfo.DatalogChar[SITE_1][i] << endl;
	       CHECK(patternInfo.PatternObject[SITE_1][i] != UTL_VOID);
	       CHECK(patternInfo.SourceFile[SITE_1][i] == "ScanPat3");
           }

	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][0] == 1);
	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][91] == 2);
	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][15] == 2);

	   // first scan chain fails
	   CHECK(patternInfo.Count[SITE_1][0] == 16);
	   CHECK(patternInfo.Count[SITE_1][1] == 17);
	   CHECK(patternInfo.Count[SITE_1][2] == 18);
	   CHECK(patternInfo.Count[SITE_1][3] == 19);
	   CHECK(patternInfo.Count[SITE_1][4] == 20);
	   CHECK(patternInfo.Count[SITE_1][5] == 21);
	   CHECK(patternInfo.Count[SITE_1][6] == 22);
	   CHECK(patternInfo.Count[SITE_1][7] == 23);
	   CHECK(patternInfo.Count[SITE_1][8] == 24);
	   CHECK(patternInfo.Count[SITE_1][9] == 25);

	   
	   CHECK(patternInfo.VecOffset[SITE_1][0] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][1] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][2] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][3] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][4] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][5] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][6] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][7] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][8] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][9] == 5);

	   CHECK(patternInfo.SourceLine[SITE_1][0] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][1] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][2] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][3] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][4] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][5] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][6] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][7] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][8] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][9] == 29);

	   
	   // first scan chain fails
	   CHECK(patternInfo.ScanRegister[SITE_1][0] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][1] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][2] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][3] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][4] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][5] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][6] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][7] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][8] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][9] == 1);



	   CHECK(patternInfo.ScanBit[SITE_1][0] == 11);
	   CHECK(patternInfo.ScanBit[SITE_1][1] == 12);
	   CHECK(patternInfo.ScanBit[SITE_1][2] == 13);
	   CHECK(patternInfo.ScanBit[SITE_1][3] == 14);
	   CHECK(patternInfo.ScanBit[SITE_1][4] == 15);
	   CHECK(patternInfo.ScanBit[SITE_1][5] == 16);
	   CHECK(patternInfo.ScanBit[SITE_1][6] == 17);
	   CHECK(patternInfo.ScanBit[SITE_1][7] == 18);
	   CHECK(patternInfo.ScanBit[SITE_1][8] == 19);
	   CHECK(patternInfo.ScanBit[SITE_1][9] == 20);



	   // 2nd scan chain fails
 	   CHECK(patternInfo.Count[SITE_1][10] == 96);
	   CHECK(patternInfo.Count[SITE_1][11] == 97);
	   CHECK(patternInfo.Count[SITE_1][15] == 101);
	   CHECK(patternInfo.Count[SITE_1][26] == 112);
	   CHECK(patternInfo.Count[SITE_1][89] == 175);

	   CHECK(patternInfo.VecOffset[SITE_1][10] == 16);
	   CHECK(patternInfo.VecOffset[SITE_1][11] == 16);
	   CHECK(patternInfo.VecOffset[SITE_1][15] == 16);
	   CHECK(patternInfo.VecOffset[SITE_1][26] == 16);
	   CHECK(patternInfo.VecOffset[SITE_1][89] == 16);

	   CHECK(patternInfo.SourceLine[SITE_1][10] == 44);
	   CHECK(patternInfo.SourceLine[SITE_1][11] == 44);
	   CHECK(patternInfo.SourceLine[SITE_1][15] == 44);
	   CHECK(patternInfo.SourceLine[SITE_1][26] == 44);
	   CHECK(patternInfo.SourceLine[SITE_1][89] == 44);

	   CHECK(patternInfo.ScanRegister[SITE_1][10] == 2);
	   CHECK(patternInfo.ScanRegister[SITE_1][11] == 2);
	   CHECK(patternInfo.ScanRegister[SITE_1][15] == 2);
	   CHECK(patternInfo.ScanRegister[SITE_1][26] == 2);
	   CHECK(patternInfo.ScanRegister[SITE_1][89] == 2);
    
	   CHECK(patternInfo.ScanBit[SITE_1][10] == 1);
	   CHECK(patternInfo.ScanBit[SITE_1][11] == 2);
	   CHECK(patternInfo.ScanBit[SITE_1][15] == 6);
	   CHECK(patternInfo.ScanBit[SITE_1][26] == 17);
	   CHECK(patternInfo.ScanBit[SITE_1][89] == 80);


	   // 5 th scan chain fails
 	   CHECK(patternInfo.Count[SITE_1][93] == 362);
	   CHECK(patternInfo.Count[SITE_1][94] == 376);

	   CHECK(patternInfo.VecOffset[SITE_1][93] == 35);
	   CHECK(patternInfo.VecOffset[SITE_1][94] == 35);

	   CHECK(patternInfo.SourceLine[SITE_1][93] == 78);
	   CHECK(patternInfo.SourceLine[SITE_1][94] == 78);

	   CHECK(patternInfo.ScanRegister[SITE_1][93] == 5);
	   CHECK(patternInfo.ScanRegister[SITE_1][94] == 5);

	   CHECK(patternInfo.ScanBit[SITE_1][93] == 11);
	   CHECK(patternInfo.ScanBit[SITE_1][94] == 25);


	   // 7 th scan chain fails
	   CHECK(patternInfo.Count[SITE_1][95] == 542);
 	   CHECK(patternInfo.Count[SITE_1][96] == 566);

	   CHECK(patternInfo.VecOffset[SITE_1][95] == 47);
	   CHECK(patternInfo.VecOffset[SITE_1][96] == 47);

	   CHECK(patternInfo.SourceLine[SITE_1][95] == 100);
	   CHECK(patternInfo.SourceLine[SITE_1][96] == 100);

	   CHECK(patternInfo.ScanRegister[SITE_1][95] == 7);
	   CHECK(patternInfo.ScanRegister[SITE_1][96] == 7);

	   CHECK(patternInfo.ScanBit[SITE_1][95] == 21);
	   CHECK(patternInfo.ScanBit[SITE_1][96] == 45);

	   // 8 th scan chain fails
 	   CHECK(patternInfo.Count[SITE_1][97] == 672);
	   CHECK(patternInfo.Count[SITE_1][98] == 686);

	   CHECK(patternInfo.VecOffset[SITE_1][97] == 53);
	   CHECK(patternInfo.VecOffset[SITE_1][98] == 53);

	   CHECK(patternInfo.SourceLine[SITE_1][97] == 111);
	   CHECK(patternInfo.SourceLine[SITE_1][98] == 111);

	   CHECK(patternInfo.ScanRegister[SITE_1][97] == 8);
	   CHECK(patternInfo.ScanRegister[SITE_1][98] == 8);

	   CHECK(patternInfo.ScanBit[SITE_1][97] == 66);
	   CHECK(patternInfo.ScanBit[SITE_1][98] == 80);


        }

//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan2) with DIGITAL_COLLECT_SCAN " << endl;
        cout << "-------------------------------" << endl;

        
        resultsM = DIGITAL.TestPattern(StringS("ThScan2"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, 96), enableDlog);
        const char* brName2b = "ThScan2 - failing burst with Scan collection";
        Breakpoint(brName2b);

        if (!isSim()) {
           SiteIter s1;
           int32 ThScanCycleCount2 = 1190;
           int32 cycleCount2 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount2 == ThScanCycleCount2);
           //DIGITAL.ExecutePattern(StringS("Th2"));
           CHECK(resultsM == TM_FAIL);
           if (resultsM != TM_FAIL) {
               for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                   cout << "Site " << *s1 << " Pass/Fail status = " << ((resultsM[*s1] == TM_PASS) ? "TM_PASS" : ((resultsM[*s1] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
               }
           }
           CHECK(DIGITAL.GetScanInfoAvailable() == true);
           IntM numScanFails = DIGITAL.GetNumScanFails();
           DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
#if 0
           cout << "BurstName " << scanInfo.BurstName << ", Burst " << scanInfo.Burst << ", Setup " << scanInfo.Setup << endl;
           int zz;
           for (zz = 0; zz < scanInfo.Patterns.GetSize(); zz++)
               cout << "    Pattern[" << zz << "] " << scanInfo.Patterns[zz] << ", PatternCounts[" << zz << "] " << scanInfo.PatternCounts[zz] << endl;
           for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
               cout << "Site " << *s1 << ":" << endl;
               cout << "    TotalFails " << scanInfo.TotalFails[*s1] << ", NumRecords " << scanInfo.NumRecords[*s1] << endl;
               for (zz = 0; zz < scanInfo.NumRecords[*s1]; zz++) {
                   cout << "        " << zz << ": Count " << scanInfo.FailCount[*s1][zz] << ", Pin " << scanInfo.FailPin[*s1][zz] << ", Expect " << scanInfo.ExpectAlias[*s1][zz] << ", Vec " << scanInfo.PatternVec[*s1][zz] << ", ScanReg " << scanInfo.ScanRegister[*s1][zz] << ", ScanBit " << scanInfo.ScanBit[*s1][zz] << endl;
               }
           }
#endif

           CHECK(numScanFails == scanInfo.NumRecords);
           CHECK(scanInfo.Burst != UTL_VOID);
           CHECK(scanInfo.Setup != UTL_VOID);
           CHECK(scanInfo.Patterns.GetSize() >= 1);
           CHECK(scanInfo.Patterns[0] == "ScanPat3");
           CHECK(scanInfo.PatternCounts.GetSize() >= 1);
           CHECK(scanInfo.PatternCounts[0] == ThScanCycleCount2);
           CHECK(scanInfo.Pins.GetNumPins() > 0);

           for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
               CHECK(scanInfo.NumRecords[*s1] == 101);
               CHECK(scanInfo.TotalFails[*s1] == 104);

               CHECK(scanInfo.FailCount[*s1][0] == 16);
               CHECK(scanInfo.FailPin[*s1][0] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][0] == 'L');
               CHECK(scanInfo.PatternVec[*s1][0] == 5);
               CHECK(scanInfo.ScanRegister[*s1][0] == 1);
               CHECK(scanInfo.ScanBit[*s1][0] == 11);

               CHECK(scanInfo.FailCount[*s1][1] == 17);
               CHECK(scanInfo.FailPin[*s1][1] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][1] == 'H');
               CHECK(scanInfo.PatternVec[*s1][1] == 5);
               CHECK(scanInfo.ScanRegister[*s1][1] == 1);
               CHECK(scanInfo.ScanBit[*s1][1] == 12);

               CHECK(scanInfo.FailCount[*s1][2] == 18);
               CHECK(scanInfo.FailPin[*s1][2] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][2] == 'L');
               CHECK(scanInfo.PatternVec[*s1][2] == 5);
               CHECK(scanInfo.ScanRegister[*s1][2] == 1);
               CHECK(scanInfo.ScanBit[*s1][2] == 13);

               CHECK(scanInfo.FailCount[*s1][3] == 19);
               CHECK(scanInfo.FailPin[*s1][3] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][3] == 'H');
               CHECK(scanInfo.PatternVec[*s1][3] == 5);
               CHECK(scanInfo.ScanRegister[*s1][3] == 1);
               CHECK(scanInfo.ScanBit[*s1][3] == 14);

               CHECK(scanInfo.FailCount[*s1][4] == 20);
               CHECK(scanInfo.FailPin[*s1][4] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][4] == 'L');
               CHECK(scanInfo.PatternVec[*s1][4] == 5);
               CHECK(scanInfo.ScanRegister[*s1][4] == 1);
               CHECK(scanInfo.ScanBit[*s1][4] == 15);

               CHECK(scanInfo.FailCount[*s1][10] == 96);
               CHECK(scanInfo.FailPin[*s1][10] == 31);
               CHECK(scanInfo.ExpectAlias[*s1][10] == 'L');
               CHECK(scanInfo.PatternVec[*s1][10] == 16);
               CHECK(scanInfo.ScanRegister[*s1][10] == 2);
               CHECK(scanInfo.ScanBit[*s1][10] == 1);

               CHECK(scanInfo.FailCount[*s1][27] == 112);
               CHECK(scanInfo.FailPin[*s1][27] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][27] == 'L');
               CHECK(scanInfo.PatternVec[*s1][27] == 16);
               CHECK(scanInfo.ScanRegister[*s1][27] == 2);
               CHECK(scanInfo.ScanBit[*s1][27] == 17);

               CHECK(scanInfo.FailCount[*s1][28] == 112);
               CHECK(scanInfo.FailPin[*s1][28] == 31);
               CHECK(scanInfo.ExpectAlias[*s1][28] == 'L');
               CHECK(scanInfo.PatternVec[*s1][28] == 16);
               CHECK(scanInfo.ScanRegister[*s1][28] == 2);
               CHECK(scanInfo.ScanBit[*s1][28] == 17);

               CHECK(scanInfo.FailCount[*s1][98] == 362);
               CHECK(scanInfo.FailPin[*s1][98] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][98] == 'L');
               CHECK(scanInfo.PatternVec[*s1][98] == 35);
               CHECK(scanInfo.ScanRegister[*s1][98] == 5);
               CHECK(scanInfo.ScanBit[*s1][98] == 11);

               CHECK(scanInfo.FailCount[*s1][99] == 376);
               CHECK(scanInfo.FailPin[*s1][99] == 1);
               CHECK(scanInfo.ExpectAlias[*s1][99] == 'L');
               CHECK(scanInfo.PatternVec[*s1][99] == 35);
               CHECK(scanInfo.ScanRegister[*s1][99] == 5);
               CHECK(scanInfo.ScanBit[*s1][99] == 25);
           }

           IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
           CHECK(numPatInfoRecs == 5);				// crossover from ScanFails uses datalog setting for number for collectSize
           
           DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
           CHECK(patternInfo.Burst != UTL_VOID);
           CHECK(patternInfo.Setup != UTL_VOID);
           CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
           CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
           CHECK(patternInfo.NumRecords[SITE_1] == 5);
           
              DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();   
           for (int i=0; i < patternInfo.NumRecords[SITE_1]; ++i) {
//               cout <<  patternPinInfo.DatalogChar[SITE_1][i] << endl;
	       CHECK(patternInfo.PatternObject[SITE_1][i] != UTL_VOID);
	       CHECK(patternInfo.SourceFile[SITE_1][i] == "ScanPat3");
           }

	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][0] == 1);
	   CHECK(patternInfo.Count[SITE_1][0] == 16);
	   CHECK(patternInfo.Count[SITE_1][1] == 17);
	   CHECK(patternInfo.Count[SITE_1][2] == 18);
	   CHECK(patternInfo.Count[SITE_1][3] == 19);
	   CHECK(patternInfo.Count[SITE_1][4] == 20);
	   CHECK(patternInfo.VecOffset[SITE_1][0] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][1] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][2] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][3] == 5);
	   CHECK(patternInfo.VecOffset[SITE_1][4] == 5);
	   CHECK(patternInfo.SourceLine[SITE_1][0] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][1] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][2] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][3] == 29);
	   CHECK(patternInfo.SourceLine[SITE_1][4] == 29);
	   CHECK(patternInfo.ScanRegister[SITE_1][0] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][1] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][2] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][3] == 1);
	   CHECK(patternInfo.ScanRegister[SITE_1][4] == 1);
	   CHECK(patternInfo.ScanBit[SITE_1][0] == 11);
	   CHECK(patternInfo.ScanBit[SITE_1][1] == 12);
	   CHECK(patternInfo.ScanBit[SITE_1][2] == 13);
	   CHECK(patternInfo.ScanBit[SITE_1][3] == 14);
	   CHECK(patternInfo.ScanBit[SITE_1][4] == 15);
        }

//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan5)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan5"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat5", 2, 1);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName5 = "ThScan5";
        Breakpoint(brName5);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount5 = has32M() ? 20028: 20031;
           int32 cycleCount5 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount5 == ThScanCycleCount5);
           if (cycleCount5 != ThScanCycleCount5) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount5;
               cout << ".  Expected = " << ThScanCycleCount5 << endl;
           }
        }

//----------------------------------------------------------------------------------------------------------- 


        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan11)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan11"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat11", 1, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName11 = "ThScan11";
        Breakpoint(brName11);
        if (!isSim()) {
           CHECK(resultsM == TM_FAIL);
           if (resultsM != TM_FAIL) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
               }
           }
           int32 ThScanCycleCount11 = has32M() ? 415679: 415682;
           int32 cycleCount11 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount11 == ThScanCycleCount11);
           if (cycleCount11 != ThScanCycleCount11) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount11;
               cout << ".  Expected = " << ThScanCycleCount11 << endl;
           }
        }

//----------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan6)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan6"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat6", 6, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName6 = "ThScan6";
        Breakpoint(brName6);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int ThScanCycleCount6 = has32M() ? 222: 225;
           int32 cycleCount6 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount6 == ThScanCycleCount6);
           if (cycleCount6 != ThScanCycleCount6) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount6;
               cout << ".  Expected = " << ThScanCycleCount6 << endl;
           }
        }



//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan7)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan7"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat7", 1, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName7 = "ThScan7";
        Breakpoint(brName7);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int ThScanCycleCount7 = has32M() ? 268: 271;
           int32 cycleCount7 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount7 == ThScanCycleCount7);
           if (cycleCount7 != ThScanCycleCount7) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount7;
               cout << ".  Expected = " << ThScanCycleCount7 << endl;
           }
        }


//---------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan9)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan9"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat9", 8, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName9 = "ThScan9";
        Breakpoint(brName9);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int ThScanCycleCount7 = has32M() ? 190: 193;
           int32 cycleCount7 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount7 == ThScanCycleCount7);
           if (cycleCount7 != ThScanCycleCount7) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount7;
               cout << ".  Expected = " << ThScanCycleCount7 << endl;
           }
        }

//---------------------------------------------------------------------------------------------------------- 

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan15) with DIGITAL_COLLECT_SCAN" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan15"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, 96), enableDlog);

	scan_resolve_ok = VerifyScanResolve("ScanPat15", 2, 1);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName15 = "ThScan15";
        Breakpoint(brName15);
        if (!isSim()) {
           CHECK(resultsM == TM_FAIL);
           if (resultsM != TM_FAIL) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount15 = 20028;
           int32 cycleCount15 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount15 == ThScanCycleCount15);
           if (cycleCount15 != ThScanCycleCount15) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount15;
               cout << ".  Expected = " << ThScanCycleCount15 << endl;
           }

           CHECK(DIGITAL.GetScanInfoAvailable() == true);
           IntM numScanFails = DIGITAL.GetNumScanFails();
           DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();

           CHECK(numScanFails == scanInfo.NumRecords);
           CHECK(scanInfo.Burst != UTL_VOID);
           CHECK(scanInfo.Setup != UTL_VOID);
           CHECK(scanInfo.Patterns.GetSize() >= 1);
           CHECK(scanInfo.Patterns[0] == "ScanPat15");
           CHECK(scanInfo.PatternCounts.GetSize() >= 1);
           CHECK(scanInfo.PatternCounts[0] == ThScanCycleCount15);
           CHECK(scanInfo.Pins.GetNumPins() > 0);

           SiteIter s1;
           for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
               CHECK(scanInfo.NumRecords[*s1] == 5);
               CHECK(scanInfo.TotalFails[*s1] == 5);

               CHECK(scanInfo.FailCount[*s1][0] == 9);
               CHECK(scanInfo.FailPin[*s1][0] == 15);
               CHECK(scanInfo.ExpectAlias[*s1][0] == 'H');
               CHECK(scanInfo.PatternVec[*s1][0] == 6);
               CHECK(scanInfo.ScanRegister[*s1][0] == 1);
               CHECK(scanInfo.ScanBit[*s1][0] == 3);

               CHECK(scanInfo.FailCount[*s1][1] == 10);
               CHECK(scanInfo.FailPin[*s1][1] == 15);
               CHECK(scanInfo.ExpectAlias[*s1][1] == 'H');
               CHECK(scanInfo.PatternVec[*s1][1] == 6);
               CHECK(scanInfo.ScanRegister[*s1][1] == 1);
               CHECK(scanInfo.ScanBit[*s1][1] == 4);

               CHECK(scanInfo.FailCount[*s1][2] == 14);
               CHECK(scanInfo.FailPin[*s1][2] == 15);
               CHECK(scanInfo.ExpectAlias[*s1][2] == 'H');
               CHECK(scanInfo.PatternVec[*s1][2] == 6);
               CHECK(scanInfo.ScanRegister[*s1][2] == 1);
               CHECK(scanInfo.ScanBit[*s1][2] == 8);

               CHECK(scanInfo.FailCount[*s1][3] == 10017);
               CHECK(scanInfo.FailPin[*s1][3] == 15);
               CHECK(scanInfo.ExpectAlias[*s1][3] == 'H');
               CHECK(scanInfo.PatternVec[*s1][3] == 17);
               CHECK(scanInfo.ScanRegister[*s1][3] == 2);
               CHECK(scanInfo.ScanBit[*s1][3] == 1);

               CHECK(scanInfo.FailCount[*s1][4] == 10022);
               CHECK(scanInfo.FailPin[*s1][4] == 15);
               CHECK(scanInfo.ExpectAlias[*s1][4] == 'H');
               CHECK(scanInfo.PatternVec[*s1][4] == 17);
               CHECK(scanInfo.ScanRegister[*s1][4] == 2);
               CHECK(scanInfo.ScanBit[*s1][4] == 6);

           }


        }


//----------------------------------------------------------------------------------------------------------- 

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan12)" << endl;
        cout << "-------------------------------" << endl;
     

        resultsM = DIGITAL.TestPattern(StringS("ThScan12"), false, TM_PASS);
        ActiveBurst = StringS("ThScan12");
        CallbackFunction CB (ExecBurst);

	scan_resolve_ok = VerifyScanResolve("ScanPat12", 1, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName12 = "ThScan12";
        Breakpoint(brName12);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount12 = has32M() ? 216157: 216160;
           int32 cycleCount12 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount12 == ThScanCycleCount12);
           if (cycleCount12 != ThScanCycleCount12) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount12;
               cout << ".  Expected = " << ThScanCycleCount12 << endl;
           }


	   PinML bkpins("P31");
	   // do a search to verify the background pins have the correct data loaded.
	   DigitalSearchStatusM status =
	       DIGITAL.ExecuteSearch(bkpins, Axis("vol_p31"), StringS("ThScan12"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_NO_TRANSITION_PASS);
	   //	   std::cout << "status1 = " << status << std::endl;

	   status = DIGITAL.ExecuteSearch(bkpins, Axis("voh_p31"), StringS("ThScan12"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
	   //	   std::cout << "status2 = " << status << std::endl;

	   PinML bkpins2("P29");
	   status = DIGITAL.ExecuteSearch(bkpins2, Axis("voh_p29"), StringS("ThScan12"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_NO_TRANSITION_PASS);
	   //	   std::cout << "status3 = " << status << std::endl;

	   status = DIGITAL.ExecuteSearch(bkpins2, Axis("vol_p29"), StringS("ThScan12"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
	   CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
	   //	   std::cout << "status4 = " << status << std::endl;
	   
        }



//---------------------------------------------------------------------------------------------------------- 
/*
     if (is32M(SITE_1)) { 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan8)" << endl;
        cout << "-------------------------------" << endl;
     
        // This test is designed to fail so that no test is run.
        resultsM = DIGITAL.TestPattern(StringS("ThScan8"), false, TM_PASS);
        const char* brName8 = "ThScan8";
        Breakpoint(brName8);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST" << endl;
            }
        }
    }
*/


        
  /*      
        if (patternInfo.NumRecords[SITE_1] == 2) {
            CHECK(patternInfo.Count[SITE_1][0] == 19);
            CHECK(patternInfo.Count[SITE_1][1] == 20);

            CHECK(patternInfo.PatternObject[SITE_1][0] != UTL_VOID);
            CHECK(patternInfo.PatternObject[SITE_1][1] != UTL_VOID);

            CHECK(patternInfo.VecOffset[SITE_1][0] == 18);
            CHECK(patternInfo.VecOffset[SITE_1][1] == 19);

            CHECK(patternInfo.SourceFile[SITE_1][0] == "Pat3");
            CHECK(patternInfo.SourceFile[SITE_1][1] == "Pat3");

            CHECK(patternInfo.SourceLine[SITE_1][0] == 28);
            CHECK(patternInfo.SourceLine[SITE_1][1] == 29);

            CHECK(patternInfo.ScanRegister[SITE_1][0] == -1);
            CHECK(patternInfo.ScanRegister[SITE_1][1] == -1);

            CHECK(patternInfo.ScanBit[SITE_1][0] == -1);
            CHECK(patternInfo.ScanBit[SITE_1][1] == -1);
        }

    CHECK(patternInfo.Result[SITE_2] == TM_FAIL);
    CHECK(patternInfo.NumRecords[SITE_2] == 2);
    if (patternInfo.NumRecords[SITE_2] == 2) {

        CHECK(patternInfo.Count[SITE_2][0] == 19);
        CHECK(patternInfo.Count[SITE_2][1] == 20);

        CHECK(patternInfo.PatternObject[SITE_2][0] != UTL_VOID);
        CHECK(patternInfo.PatternObject[SITE_2][1] != UTL_VOID);

        CHECK(patternInfo.VecOffset[SITE_2][0] == 18);
        CHECK(patternInfo.VecOffset[SITE_2][1] == 19);

        CHECK(patternInfo.SourceFile[SITE_2][0] == "Pat3");
        CHECK(patternInfo.SourceFile[SITE_2][1] == "Pat3");

        CHECK(patternInfo.SourceLine[SITE_2][0] == 28);
        CHECK(patternInfo.SourceLine[SITE_2][1] == 29);

        CHECK(patternInfo.ScanRegister[SITE_2][0] == -1);
        CHECK(patternInfo.ScanRegister[SITE_2][1] == -1);

        CHECK(patternInfo.ScanBit[SITE_2][0] == -1);
        CHECK(patternInfo.ScanBit[SITE_2][1] == -1);
    }

    // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
    resultsM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
    CHECK(resultsM == TM_FAIL);

    numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 2);

    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

    CHECK(patternPinInfo.Pins != UTL_VOID);
    CHECK(patternPinInfo.NumRecords[SITE_1] == 2);
    if (patternPinInfo.NumRecords[SITE_1] == 2) {

        CHECK(patternPinInfo.FailingPinsCount[SITE_1][0] == 16);
        CHECK(patternPinInfo.FailingPinsCount[SITE_1][1] == 32);

        CHECK(patternPinInfo.PinStatus[SITE_1][0][0] == true);
        CHECK(patternPinInfo.PinStatus[SITE_1][0][1] == false);
        CHECK(patternPinInfo.PinStatus[SITE_1][0][2] == true);
        CHECK(patternPinInfo.PinStatus[SITE_1][0][3] == false);
        CHECK(patternPinInfo.PinStatus[SITE_1][1][0] == false);
        CHECK(patternPinInfo.PinStatus[SITE_1][1][1] == false);
        CHECK(patternPinInfo.PinStatus[SITE_1][1][2] == false);
        CHECK(patternPinInfo.PinStatus[SITE_1][1][3] == false);

        CHECK(patternPinInfo.DatalogChar[SITE_1][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
        CHECK(patternPinInfo.DatalogChar[SITE_1][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
    }
*/       
    }
    ev_RunTime.Zap();
}

TEST(DMDScanTest2)
{
// run on tester only
//    if (isSim())
//        return;

  // This test is in its own PSeq because of waveform compiler sharing problems
  // when it is used in SetupVLSI. This should be moved to use SetupVLSI instead
  // of SetupVLSI2 when the WaveformCompiler issues are fixed.

    std::cout << "\n==========================================================="  << std::endl;
    std::cout << "Start of DMD Scan HUT tests - DMDScanTest2 " << std::endl;
    std::cout << "==========================================================="  << std::endl;

    //bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask","pwt_levels1", "SetupVLSI2");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

	cout << "-------------------------------" << endl;
	cout << "  Performing TestPattern(ThScan4)" << endl;
	cout << "-------------------------------" << endl;
        
	resultsM = DIGITAL.TestPattern(StringS("ThScan4"), false, TM_PASS);
	
	bool scan_resolve_ok = VerifyScanResolve("ScanPat4", 7, 0);
	CHECK(scan_resolve_ok == true);
        
	//EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
	//DIGITAL.ExecutePattern(StringS("Th2"));
	const char* brName4 = "ThScan4";
	Breakpoint(brName4);
	if (!isSim()) { 
	    CHECK(resultsM == TM_PASS);
	    if (resultsM != TM_PASS) {
	        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		}
	    }
	    int ThScanCycleCount4 = has32M() ? 196: 199;
	    int32 cycleCount4 = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount4 == ThScanCycleCount4);
	    if (cycleCount4 != ThScanCycleCount4) {
	        cout << "Normal burst (TestPattern) cycle count = " << cycleCount4;
		cout << ".  Expected = " << ThScanCycleCount4 << endl;
	    }
	}


    }
    ev_RunTime.Zap();
}


TEST(DMDScanTest3)
{
  // run in simulator only
  if (!isSim())
    return;

// Error test, too many scan chains for DMD to support on one VMC.
// Keep testcase separate because many scan pins have bidir data on them.  This means
// the scan resolver will see these pins for all tests in the same PSeq as being bidir so
// there will be no sharing of scan buses for these pins.  We want to test scan bus sharing
// in other tests.

  std::cout << "\n===========================================================" << std::endl ;
  std::cout << "Start of DMD Scan HUT tests - DMDScanTest3 " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask","pwt_levels1", "SetupVLSI3");
  CHECK(setupObjects.Valid());
  if (setupObjects.Valid()) {
      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
      cout << "-------------------------------" << endl;
      cout << "  Performing TestPattern(ThScan8)" << endl;
      cout << "-------------------------------" << endl;
      
      // This test is designed to fail so that no test is run.
      resultsM = DIGITAL.TestPattern(StringS("ThScan8"), false, TM_PASS);
      
      int num_6bit_pins = GetMaxScanBus();
      bool scan_resolve_ok = VerifyScanResolve("ScanPat8", 1, num_6bit_pins);
      CHECK(scan_resolve_ok == true);
  }
  ev_RunTime.Zap();
}


TEST(DMDScanTest4)
{

  // Test 32 scan pins shared on one 32M vmc (this is the maximum number of scan
  // pins are allowed on a vmc.
  
  std::cout << "\n===========================================================" << std::endl ;
  std::cout << "Start of DMD Scan HUT tests - DMDScanTest4 " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();
  
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask","pwt_levels1", "SetupVLSI4");
  CHECK(setupObjects.Valid());
  if (setupObjects.Valid()) {
      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
      if (has32M()) {  // only run on 32M, can't run on 16M

	  // This test is only valid for 32M dpin boards.

	  CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
	  
	  cout << "-------------------------------" << endl;
	  cout << "  Performing TestPattern(ThScan10)" << endl;
	  cout << "-------------------------------" << endl;
	  
	  // This test is designed to fail so that no test is run.
	  resultsM = DIGITAL.TestPattern(StringS("ThScan10"), false, TM_PASS);
	  
	  int num_6bit_pins = GetMaxScanBus();
	  bool scan_resolve_ok = VerifyScanResolve("ScanPat10", 16, 0);
	  CHECK(scan_resolve_ok == true);
	  
	  const char* brName10 = "ThScan10";
	  Breakpoint(brName10);
	  if (!isSim()) {
	      CHECK(resultsM == TM_PASS);
	      if (resultsM != TM_PASS) {
		  for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		      cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		  }
	      }
	      int ThScanCycleCount7 = 190;
	      int32 cycleCount7 = instrMgr->getTotalCycleCount();
	      CHECK(cycleCount7 == ThScanCycleCount7);
	      if (cycleCount7 != ThScanCycleCount7) {
		  cout << "Normal burst (TestPattern) cycle count = " << cycleCount7;
		  cout << ".  Expected = " << ThScanCycleCount7 << endl;
	      }
	  }
      }
  }
  ev_RunTime.Zap();
}

TEST(DMDScanTestPatSetupSecA)
{
    // Test with pins having default LTXC AliasMap usage with 0/1/L/H/X all together in single AliasGroup for scan pin.

    std::cout << std::endl;
    std::cout << "===========================================================" << std::endl;
    std::cout << "Start of DMD Scan HUT tests - DMDScanTestPatSetupSecA      " << std::endl;
    std::cout << "===========================================================" << std::endl;

    //bool onTester = evc_RunTime::ConnectedToTester();
  
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask","pwt_levels1", "PatSetupSecA");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
      
        // This test is only valid for 32M dpin boards.
      
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
      
        cout << "---------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_SecA_ScanPat1)      " << endl;
        cout << "---------------------------------------------------" << endl;
        // Test ScanPat1 execution
        {
            resultsM = DIGITAL.TestPattern(StringS("Burst_SecA_ScanPat1"), false, TM_PASS);
            bool scan_resolve_ok = VerifyScanResolve("SecA_ScanPat1", 1, 0);
            CHECK(scan_resolve_ok == true);
            const char* brSecAScanPat1 = "Burst_SecA_ScanPat1";
            Breakpoint(brSecAScanPat1);
            if (!isSim()) {
                CHECK(resultsM == TM_PASS);
                if (resultsM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }
                int Burst_SecA_ScanPat1Count = 1707;
                int32 cycleCount1 = instrMgr->getTotalCycleCount();
                CHECK(cycleCount1 == Burst_SecA_ScanPat1Count);
                if (cycleCount1 != Burst_SecA_ScanPat1Count) {
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount1 << ". Expected = " << Burst_SecA_ScanPat1Count << endl;
                }
            }
        }

        cout << "---------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_SecA_ScanPat2)      " << endl;
        cout << "---------------------------------------------------" << endl;
        // Test ScanPat2 execution
        {
            resultsM = DIGITAL.TestPattern(StringS("Burst_SecA_ScanPat2"), false, TM_PASS);
            bool scan_resolve_ok = VerifyScanResolve("SecA_ScanPat2", 2, 0);
            CHECK(scan_resolve_ok == true);
            const char* brSecAScanPat2 = "Burst_SecA_ScanPat2";
            Breakpoint(brSecAScanPat2);
            if (!isSim()) {
                CHECK(resultsM == TM_PASS);
                if (resultsM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }
                int Burst_SecA_ScanPat2Count = 3397;
                int32 cycleCount1 = instrMgr->getTotalCycleCount();
                CHECK(cycleCount1 == Burst_SecA_ScanPat2Count);
                if (cycleCount1 != Burst_SecA_ScanPat2Count) {
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount1 << ". Expected = " << Burst_SecA_ScanPat2Count << endl;
                }
            }
        }
    }
    ev_RunTime.Zap();
}

// Test the default status values
TEST(Defaults)
{


}

// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if (!isSim())
    return;

}

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
TEST(Constraints)
{
  // run on simulator only
  if (!isSim())
    return;

}

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
// NegativeTests may be broken down into many TEST blocks, one per API section
TEST(NegativeTests)
{
  // run on EUT only
  if (!IsEUT())
    return;

  // only test for error generated in physical idriver
  // some generic idriver may be tested here (idriver/apps UT)
  // do not test dmd services and utl_support layers ($DMD/src/services/UT)

  UnitTestSetupObjects setupObjects("PatSetupIllegalBurst");
  CHECK(setupObjects.Valid());

  DIGITAL.TestPattern(StringS("PatternBurst2ScanPats"), false, TM_PASS); // should generate an error
}




