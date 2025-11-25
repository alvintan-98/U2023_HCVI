//-----------------------------------------------------------------------------
// PHXScanTestLIB.cpp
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

#include "testerbus/hwaccess/HWContext.h"
#include "registers/DPIN96.h"
#include "testerbus/resource/SlotRsrcIter.h"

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

  //----------------------------------------------------------------------------
  bool isEUT()
  {
      static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
      return eut;
  }

  // <add local helpers here>
}

  bool IsEUT()
  {
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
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

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

TEST(PHXScanSetupTest)
{
    // run on tester only
/*
    if (isSim())
        return;
*/


    // turn on flow_support bit 31 to cause pattern load code to execute
    if (isSim() && EV_SID_PTR)
        EV_SID_PTR->data[(int)FLOW_SUPPORT].DebugFlags = 0x80000000;

    std::cout << "===========================================================" << std::endl ;
    std::cout << "Start of PHX Scan HUT tests - PHXScanTest (SetupVLSI) " << std::endl;
    std::cout << "===========================================================" << std::endl ;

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

    scan_resolve_good = VerifyScanResolve("ScanPat5a", 2, 1);
    CHECK(scan_resolve_good == true);

    scan_resolve_good = VerifyScanResolve("ScanPat7a", 1, 0);
    CHECK(scan_resolve_good == true);

    scan_resolve_good = VerifyScanResolve("ScanPata", 1, 0);
    CHECK(scan_resolve_good == true);

    //bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("ScanTest16__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI16");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan16)" << endl;
        cout << "-------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThScan16"), false, TM_PASS);
        
        bool scan_resolve_ok = VerifyScanResolve("ScanPat16", 9, 0);
            CHECK(scan_resolve_ok == true);
    }
    ev_RunTime.Zap();
}


TEST(PHXScanTest)
{
    // run on tester only
/*
    if (isSim())
        return;
*/
    std::cout << "===========================================================" << std::endl ;
    std::cout << "Start of PHX Scan HUT tests - PHXScanTest (SetupVLSI) " << std::endl;
    std::cout << "===========================================================" << std::endl ;


    UnitTestSetupObjects setupObjects("ScanTest5__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan)" << endl;
        cout << "-------------------------------" << endl;
     

	// force resolve of ScanPat which is contiguosly linked to ScanPat2 in ThScan. ThFunc
	// only contains ScanPat2 (non scan pattern) but it will also resolve ScanPat because
	// on the Contiguous hook up in ThScan. This was causing a problem with resolve for
	// ScanPat. This execute is to verify that this issue is fixed.
        resultsM = DIGITAL.TestPattern(StringS("ThFunc"), false, TM_PASS);
     
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " 
                        << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                        << ".  Expected = TM_PASS" << endl;
               }
           }
        }
        const char* brNameThFunc = "ThFunc";
        Breakpoint(brNameThFunc);        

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
           int ThScanCycleCount =  63296;
           int32 cycleCount = instrMgr->getTotalCycleCount();
           CHECK(cycleCount == ThScanCycleCount);
           if (cycleCount != ThScanCycleCount) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
               cout << ".  Expected = " << ThScanCycleCount << endl;
           }
        }

//------------------------------------------------------------------------------------------------------------ 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan2) " << endl;
        cout << "-------------------------------" << endl;
        
        bool enableDlog = true;
        const int maxFails = 100;
        resultsM = DIGITAL.TestPattern(StringS("ThScan2"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        const char* brName2 = "ThScan2 - failing burst";
        Breakpoint(brName2);

	bool scan_resolve_ok = VerifyScanResolve("ScanPat3", 1, 0);
	CHECK(scan_resolve_ok == true);
 
        if (!isSim()) {
           int32 ThScanCycleCount2 = 1190;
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
           CHECK_EQUAL(numPatInfoRecs,15);
           cout << numPatInfoRecs<<endl;
           
           DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
           CHECK(patternInfo.Burst != UTL_VOID);
           CHECK(patternInfo.Setup != UTL_VOID);
           CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
           CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
           CHECK(patternInfo.NumRecords[SITE_1] == 15);
           CHECK(patternInfo.FailOverflow == true);
           if (patternInfo.FailOverflow == true) {
               cout << "Fail overflow, max fails limited to 15" << endl;
           }
           
           DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();   
           for (int i=0; i < patternInfo.NumRecords[SITE_1]; ++i)
           {
               cout <<  patternPinInfo.DatalogChar[SITE_1][i] << endl;
	       CHECK(patternInfo.PatternObject[SITE_1][i] != UTL_VOID);
	       CHECK(patternInfo.SourceFile[SITE_1][i] == "ScanPat3");
           }

	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][0] == 1);
//	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][91] == 2);
//	   CHECK(patternPinInfo.FailingPinsCount[SITE_1][15] == 2);

	   // first scan chain fails
	   CHECK_EQUAL(16, patternInfo.Count[SITE_1][0]);
	   CHECK_EQUAL(17, patternInfo.Count[SITE_1][1]);
	   CHECK_EQUAL(18, patternInfo.Count[SITE_1][2]);
	   CHECK_EQUAL(19, patternInfo.Count[SITE_1][3]);
	   CHECK_EQUAL(20, patternInfo.Count[SITE_1][4]);
	   CHECK_EQUAL(21, patternInfo.Count[SITE_1][5]);
	   CHECK_EQUAL(22, patternInfo.Count[SITE_1][6]);
	   CHECK_EQUAL(23, patternInfo.Count[SITE_1][7]);
	   CHECK_EQUAL(24, patternInfo.Count[SITE_1][8]);
	   CHECK_EQUAL(25, patternInfo.Count[SITE_1][9]);

	   
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][0]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][1]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][2]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][3]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][4]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][5]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][6]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][7]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][8]);
	   CHECK_EQUAL(5, patternInfo.VecOffset[SITE_1][9]);

	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][0]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][1]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][2]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][3]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][4]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][5]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][6]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][7]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][8]);
	   CHECK_EQUAL(29, patternInfo.SourceLine[SITE_1][9]);

	   
	   // first scan chain fails
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][0]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][1]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][2]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][3]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][4]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][5]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][6]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][7]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][8]);
	   CHECK_EQUAL(1, patternInfo.ScanRegister[SITE_1][9]);



	   CHECK_EQUAL(11, patternInfo.ScanBit[SITE_1][0]);
	   CHECK_EQUAL(12, patternInfo.ScanBit[SITE_1][1]);
	   CHECK_EQUAL(13, patternInfo.ScanBit[SITE_1][2]);
	   CHECK_EQUAL(14, patternInfo.ScanBit[SITE_1][3]);
	   CHECK_EQUAL(15, patternInfo.ScanBit[SITE_1][4]);
	   CHECK_EQUAL(16, patternInfo.ScanBit[SITE_1][5]);
	   CHECK_EQUAL(17, patternInfo.ScanBit[SITE_1][6]);
	   CHECK_EQUAL(18, patternInfo.ScanBit[SITE_1][7]);
	   CHECK_EQUAL(19, patternInfo.ScanBit[SITE_1][8]);
	   CHECK_EQUAL(20, patternInfo.ScanBit[SITE_1][9]);



	   // 2nd scan chain fails
 	   CHECK_EQUAL(96, patternInfo.Count[SITE_1][10]);
	   CHECK_EQUAL(97, patternInfo.Count[SITE_1][11]);
//	   CHECK_EQUAL(101, patternInfo.Count[SITE_1][15]);
//	   CHECK_EQUAL(112, patternInfo.Count[SITE_1][26]);
//	   CHECK_EQUAL(175, patternInfo.Count[SITE_1][89]);

	   CHECK_EQUAL(16, patternInfo.VecOffset[SITE_1][10]);
	   CHECK_EQUAL(16, patternInfo.VecOffset[SITE_1][11]);
//	   CHECK_EQUAL(16, patternInfo.VecOffset[SITE_1][15]);
//	   CHECK_EQUAL(16, patternInfo.VecOffset[SITE_1][26]);
//	   CHECK_EQUAL(16, patternInfo.VecOffset[SITE_1][89]);

	   CHECK_EQUAL(44, patternInfo.SourceLine[SITE_1][10]);
	   CHECK_EQUAL(44, patternInfo.SourceLine[SITE_1][11]);
//	   CHECK_EQUAL(44, patternInfo.SourceLine[SITE_1][15]);
//	   CHECK_EQUAL(44, patternInfo.SourceLine[SITE_1][26]);
//	   CHECK_EQUAL(44, patternInfo.SourceLine[SITE_1][89]);

	   CHECK_EQUAL(2, patternInfo.ScanRegister[SITE_1][10]);
	   CHECK_EQUAL(2, patternInfo.ScanRegister[SITE_1][11]);
//	   CHECK_EQUAL(2, patternInfo.ScanRegister[SITE_1][15]);
//	   CHECK_EQUAL(2, patternInfo.ScanRegister[SITE_1][26]);
//	   CHECK_EQUAL(2, patternInfo.ScanRegister[SITE_1][89]);
    
	   CHECK_EQUAL(1, patternInfo.ScanBit[SITE_1][10]);
	   CHECK_EQUAL(2, patternInfo.ScanBit[SITE_1][11]);
//	   CHECK_EQUAL(6, patternInfo.ScanBit[SITE_1][15]);
//	   CHECK_EQUAL(17, patternInfo.ScanBit[SITE_1][26]);
//	   CHECK_EQUAL(80, patternInfo.ScanBit[SITE_1][89]);


	   // 5 th scan chain fails
// 	   CHECK_EQUAL(362, patternInfo.Count[SITE_1][93]);
//	   CHECK_EQUAL(376, patternInfo.Count[SITE_1][94]);

//	   CHECK_EQUAL(35, patternInfo.VecOffset[SITE_1][93]);
//	   CHECK_EQUAL(35, patternInfo.VecOffset[SITE_1][94]);

//	   CHECK_EQUAL(78, patternInfo.SourceLine[SITE_1][93]);
//	   CHECK_EQUAL(78, patternInfo.SourceLine[SITE_1][94]);

//	   CHECK_EQUAL(5, patternInfo.ScanRegister[SITE_1][93]);
//	   CHECK_EQUAL(5, patternInfo.ScanRegister[SITE_1][94]);

//	   CHECK_EQUAL(11, patternInfo.ScanBit[SITE_1][93]);
//	   CHECK_EQUAL(25, patternInfo.ScanBit[SITE_1][94]);


//	   // 7 th scan chain fails
//	   CHECK_EQUAL(542, patternInfo.Count[SITE_1][95]);
// 	   CHECK_EQUAL(566, patternInfo.Count[SITE_1][96]);

//	   CHECK_EQUAL(47, patternInfo.VecOffset[SITE_1][95]);
//	   CHECK_EQUAL(47, patternInfo.VecOffset[SITE_1][96]);

//	   CHECK_EQUAL(100, patternInfo.SourceLine[SITE_1][95]);
//	   CHECK_EQUAL(100, patternInfo.SourceLine[SITE_1][96]);

//	   CHECK_EQUAL(7, patternInfo.ScanRegister[SITE_1][95]);
//	   CHECK_EQUAL(7, patternInfo.ScanRegister[SITE_1][96]);

//	   CHECK_EQUAL(21, patternInfo.ScanBit[SITE_1][95]);
//	   CHECK_EQUAL(45, patternInfo.ScanBit[SITE_1][96]);

//	   // 8 th scan chain fails
// 	   CHECK_EQUAL(672, patternInfo.Count[SITE_1][97]);
//	   CHECK_EQUAL(686, patternInfo.Count[SITE_1][98]);

//	   CHECK_EQUAL(53, patternInfo.VecOffset[SITE_1][97]);
//	   CHECK_EQUAL(53, patternInfo.VecOffset[SITE_1][98]);

//	   CHECK_EQUAL(111, patternInfo.SourceLine[SITE_1][97]);
//	   CHECK_EQUAL(111, patternInfo.SourceLine[SITE_1][98]);

//	   CHECK_EQUAL(8, patternInfo.ScanRegister[SITE_1][97]);
//	   CHECK_EQUAL(8, patternInfo.ScanRegister[SITE_1][98]);

//	   CHECK_EQUAL(66, patternInfo.ScanBit[SITE_1][97]);
//	   CHECK_EQUAL(80, patternInfo.ScanBit[SITE_1][98]);


        }

//------------------------------------------------------------------------------------------------------------ 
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
           int32 ThScanCycleCount5 = 20028;
           int32 cycleCount5 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount5 == ThScanCycleCount5);
           if (cycleCount5 != ThScanCycleCount5) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount5;
               cout << ".  Expected = " << ThScanCycleCount5 << endl;
           }
        }

//------------------------------------------------------------------------------------------------------------ 



        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan12)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan12"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat12", 1, 0);
	CHECK(scan_resolve_ok == true);
        
        //EV_BreakPoint("After TestPattern(Th1)"); <-- THIS makes pattern tool to crash. :((
        //DIGITAL.ExecutePattern(StringS("Th2"));
        const char* brName12 = "ThScan12";
        Breakpoint(brName12);
        if (!isSim()) {
           CHECK(resultsM == TM_FAIL);
           if (resultsM != TM_FAIL) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount12 = 415679;
           int32 cycleCount12 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount12 == ThScanCycleCount12);
           if (cycleCount12 != ThScanCycleCount12) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount12;
               cout << ".  Expected = " << ThScanCycleCount12 << endl;
           }
        }

//------------------------------------------------------------------------------------------------------------ 


        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan14)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan14"), false, TM_PASS);

	scan_resolve_ok = VerifyScanResolve("ScanPat14", 2, 0);
	CHECK(scan_resolve_ok == true);
        
        const char* brName14 = "ThScan14";
        Breakpoint(brName14);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount14 = 116701;
           int32 cycleCount14 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount14 == ThScanCycleCount14);
           if (cycleCount14 != ThScanCycleCount14) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount14;
               cout << ".  Expected = " << ThScanCycleCount14 << endl;
           }
        }



//------------------------------------------------------------------------------------------------------------ 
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
           int ThScanCycleCount6 = 222;
           int32 cycleCount6 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount6 == ThScanCycleCount6);
           if (cycleCount6 != ThScanCycleCount6) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount6;
               cout << ".  Expected = " << ThScanCycleCount6 << endl;
           }
        }

//------------------------------------------------------------------------------------------------------------ 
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
           int ThScanCycleCount7 = 268;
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


//------------------------------------------------------------------------------------------------------------ 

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


        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan13)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan13"), false, TM_PASS);
        ActiveBurst = StringS("ThScan13");
        CallbackFunction CB (ExecBurst);

	scan_resolve_ok = VerifyScanResolve("ScanPat13", 1, 0);
	CHECK(scan_resolve_ok == true);
        
        const char* brName13 = "ThScan13";
        Breakpoint(brName13);
        if (!isSim()) {
           CHECK(resultsM == TM_PASS);
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount13 = 216157;
           int32 cycleCount13 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount13 == ThScanCycleCount13);
           if (cycleCount13 != ThScanCycleCount13) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount13;
               cout << ".  Expected = " << ThScanCycleCount13 << endl;
           }


	   PinML bkpins("P31");
	   // do a search to verify the background pins have the correct data loaded.
	   DigitalSearchStatusM status =
	       DIGITAL.ExecuteSearch(bkpins, Axis("vol_p31"), StringS("ThScan13"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_NO_TRANSITION_PASS);
	   //	   std::cout << "status1 = " << status << std::endl;
	   
	   status = DIGITAL.ExecuteSearch(bkpins, Axis("voh_p31"), StringS("ThScan13"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
	   //	   std::cout << "status2 = " << status << std::endl;
	   
	   PinML bkpins2("P29");
	   status = DIGITAL.ExecuteSearch(bkpins2, Axis("voh_p29"), StringS("ThScan13"), DIGITAL_SEARCH_LINEAR);
	   CHECK(status == DIGITAL_SEARCH_NO_TRANSITION_PASS);
	   //	   std::cout << "status3 = " << status << std::endl;
	   
	   status = DIGITAL.ExecuteSearch(bkpins2, Axis("vol_p29"), StringS("ThScan13"), DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
	   CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
	   //	   std::cout << "status4 = " << status << std::endl;
        }
    


    }
    ev_RunTime.Zap();
}

TEST(PHXScanTest7)
{
    UnitTestSetupObjects setupObjects("ScanTest5__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI7");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DIGITAL.SetTimeout(10);
        PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan9a)" << endl;
        cout << "-------------------------------" << endl;
        
        
        resultsM = DIGITAL.TestPattern(StringS("ThScan9a"), false, TM_PASS);
        
        if (!isSim()) {
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " 
                         << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) 
                         << ".  Expected = TM_PASS" << endl;
                }
            }
        }
        const char* brNameThFunc = "ThScan9a";
        Breakpoint(brNameThFunc);        
    }
}
    
TEST(PHXScanTest2)
{

  // This test is in its own PSeq because of waveform compiler sharing problems
  // when it is used in SetupVLSI. This should be moved to use SetupVLSI instead
  // of SetupVLSI2 when the WaveformCompiler issues are fixed.

    std::cout << "\n==========================================================="  << std::endl;
    std::cout << "Start of PHX Scan HUT tests - PHXScanTest2 " << std::endl;
    std::cout << "==========================================================="  << std::endl;

    //bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI2");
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
	    int ThScanCycleCount4 = 196;
	    int32 cycleCount4 = instrMgr->getTotalCycleCount();
	    CHECK(cycleCount4 == ThScanCycleCount4);
	    if (cycleCount4 != ThScanCycleCount4) {
	        cout << "Normal burst (TestPattern) cycle count = " << cycleCount4;
		cout << ".  Expected = " << ThScanCycleCount4 << endl;
	    }
	}


//----------------------------------------------------------------------------------------------------------- 
        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(ThScan11)" << endl;
        cout << "-------------------------------" << endl;
     
        resultsM = DIGITAL.TestPattern(StringS("ThScan11"), false, TM_PASS);
        
        const char* brName11 = "ThScan11";
        Breakpoint(brName11);        
        CHECK(resultsM == TM_PASS);
        if (!isSim()) {
           if (resultsM != TM_PASS) {
               for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                   cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
               }
           }
           int32 ThScanCycleCount11 = 313;
           int32 cycleCount11 = instrMgr->getTotalCycleCount();
           CHECK(cycleCount11 == ThScanCycleCount11);
           if (cycleCount11 != ThScanCycleCount11) {
               cout << "Normal burst (TestPattern) cycle count = " << cycleCount11;
               cout << ".  Expected = " << ThScanCycleCount11 << endl;
           }
        }
    }
    ev_RunTime.Zap();
}


//----------------------------------------------------------------------------------------------------------- 
//  UDIG unable to test ScanResolve for error condition of more that 16 scan buees
//  Putting  ScanTest8 in the PWTFlow causes an error that stops the execution but
//  it needs to be there to do the Translation and ScanResolve.

TEST(PHXScanTest3)
{
  // run in simulator only
  if (!isEUT())
    return;

// Error test, too many scan chains for DMD to support on one VMC.
// Keep testcase separate because many scan pins have bidir data on them.  This means
// the scan resolver will see these pins for all tests in the same PSeq as being bidir so
// there will be no sharing of scan buses for these pins.  We want to test scan bus sharing
// in other tests.

  std::cout << "==========================================================="  << std::endl ;
  std::cout << "Start of PHX Scan HUT tests - PHXscanTest3 (SetupVLSI3) " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI3");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
      // This test contains too many scan chains per VMC and is expected to fail.
      cout << "-------------------------------" << endl;
      cout << "  Performing TestPattern(ThScan8)" << endl;
      cout << "-------------------------------" << endl;
      
      resultsM = DIGITAL.TestPattern(StringS("ThScan8"), false, TM_PASS);
      
      int num_6bit_pins = GetMaxScanBus();
      bool scan_resolve_ok = VerifyScanResolve("ScanPat8", 1, num_6bit_pins);
      CHECK(scan_resolve_ok == true);
  }
  ev_RunTime.Zap();

}




TEST(PHXScanTest4)
{

  // Test 32 scan pins shared on one 32M vmc (this is the maximum number of scan
  // pins are allowed on a vmc.
  
  std::cout << "\n===========================================================" << std::endl ;
  std::cout << "Start of PHX Scan HUT tests - PHXScanTest4 " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();
  
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupVLSI4");
  CHECK(setupObjects.Valid());
  if (setupObjects.Valid()) {
      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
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
  ev_RunTime.Zap();
}

TEST(PHXScanTestPatSetupSecA)
{
    // Test with pins having default LTXC AliasMap usage with 0/1/L/H/X all together in single AliasGroup for scan pin.

    std::cout << std::endl;
    std::cout << "===========================================================" << std::endl;
    std::cout << "Start of PHX Scan HUT tests - PHXScanTestPatSetupSecA      " << std::endl;
    std::cout << "===========================================================" << std::endl;

    //bool onTester = evc_RunTime::ConnectedToTester();
  
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask", "pwt_levels1", "PatSetupSecA");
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


// The following tests are used to verify the ScanSetups are being created correctly
// and the PinDirectionMap is working correctly. These tests are to verify a bug that
// was fixed in SPR172534

TEST(DMDScanTest18)
{


  // test same scan pins using different cell directions (H is drive high, L drive low, etc.)
  // This should cause a new scanSetup to be created.
  
  std::cout << "\n===========================================================" << std::endl ;
  std::cout << "Start of DMD Scan EUT tests - DMDScanTest18 " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();
  
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI18");
  CHECK(setupObjects.Valid());
  if (setupObjects.Valid()) {

      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
      cout << "-------------------------------" << endl;
      cout << "  Performing TestPattern(ThScan18)" << endl;
      cout << "-------------------------------" << endl;
      
      resultsM = DIGITAL.TestPattern(StringS("ThScan18"), false, TM_PASS);
      Breakpoint("ThScan18");
      if (!isSim()) {
          CHECK(resultsM == TM_PASS);
          if (resultsM != TM_PASS) {
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
              }
          }
      }
      
      int num_6bit_pins = GetMaxScanBus();
      bool scan_resolve_ok = VerifyScanResolve("ScanPat18", 9, 0);
      CHECK(scan_resolve_ok == true);
  }
  ev_RunTime.Zap();
}


TEST(DMDScanTest17)
{


  
  std::cout << "\n===========================================================" << std::endl ;
  std::cout << "Start of DMD Scan EUT tests - DMDScanTest17 " << std::endl;
  std::cout << "===========================================================" << std::endl ;

  //bool onTester = evc_RunTime::ConnectedToTester();
  
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "DCMask", "pwt_levels1", "SetupVLSI17");
  CHECK(setupObjects.Valid());
  if (setupObjects.Valid()) {
      DIGITAL.SetTimeout(10);
      PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
      DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
      TMResultM resultsM;
      
      cout << "-------------------------------" << endl;
      cout << "  Performing TestPattern(ThScan17)" << endl;
      cout << "-------------------------------" << endl;
      
      resultsM = DIGITAL.TestPattern(StringS("ThScan17"), false, TM_PASS);
      Breakpoint("ThScan17");
      if (!isSim()) {
          CHECK(resultsM == TM_PASS);
          if (resultsM != TM_PASS) {
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
              }
          }
      }
      
      int num_6bit_pins = GetMaxScanBus();
      bool scan_resolve_ok = VerifyScanResolve("ScanPat17", 9, 0);
      CHECK(scan_resolve_ok == true);
      
  }
  ev_RunTime.Zap();
}


TEST(DMDScanSetupsTest)
{

    std::cout << "Start of DMDScanSetupsTest" << std::endl;

    // this test checks the number of scan setups required for the program
    // All the scan patterns, expect DMD_VScanPatA use the same scan pins, 
    // therefore only 2 scan setups are required. The scan patterns have different
    // chain lengths and would required 4 different setups before the fix.

    std::vector<std::string> patNames;
    patNames.push_back("ScanPat3");
    patNames.push_back("ScanPat");
    patNames.push_back("ScanPata");
    patNames.push_back("ScanPat4");
    patNames.push_back("ScanPat5");
    patNames.push_back("ScanPat5a");
    patNames.push_back("ScanPat6");
    patNames.push_back("ScanPat7");
    patNames.push_back("ScanPat7a");
    patNames.push_back("ScanPat9");
    patNames.push_back("ScanPat9a");
    patNames.push_back("ScanPat10");
    patNames.push_back("ScanPat12");
    patNames.push_back("ScanPat13");
    patNames.push_back("ScanPat14");
    patNames.push_back("ScanPat15");
    patNames.push_back("ScanPat16");
    patNames.push_back("ScanPat17");
    patNames.push_back("ScanPat18");
    
    std::set<int> scanids;
    std::vector<std::string>::iterator patitr;
    for (patitr = patNames.begin(); patitr != patNames.end(); patitr++) {
        std::string patname = *patitr;

        UTL::Pattern pat(patname.c_str());
        int patid = pat.GetIdentifier();

        UTLPatternSupport utlpat(patid);
        const UTLDigitalSlice digSlice(0,1);
        unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
        UTLPatternType patType(D96_PAT, digital_typeid, 1);
        UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);
        DMD_PatternLV* dmd_patlv = DMD_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
        if (dmd_patlv == NULL) {
            std::cout << "skipping " << patname << endl;
            continue;
        }
        int scanid = dmd_patlv->GetScanConfigId();
        std::cout << "test scan setup for pattern " << patname << ", scanId = " << scanid << endl;
        scanids.insert(scanid);
    }

    int num_scan_setups = scanids.size();
    CHECK_EQUAL (10, num_scan_setups);
    std::cout << "End of DMDScanSetupsTest" << std::endl;
}


// -----------------------------------------------------------------------------------
// Test the state of the IC_SCOP_TP1 register. A new options has been added to the 
// local_options.cfg/options.cfg in the user_controls section (dpin96_enable_pf_on_tp1) to 
// set the IC_SCOP_TP1 to PF (Async fails to BI) or BOC_0.  This test verifies that
// the value of IC_SCOP_TP1 is set correctly.  In this test the dpin96_enable_pf_on_tp1
// is not defined, thus we expect IC_SCOP_TP1 to be BOC_0.  (SPR164045)
// -----------------------------------------------------------------------------------
TEST(VerifyTP1State)
    
{
    if (isSim()) {
        std::cout << "Simulation: Skipping VerifyTP1State test" << std::endl;
    }
    
    using namespace LTXC;
    using namespace Cosmos;
    using namespace DMD_DPIN96;
    using namespace DMD;
    
    std::cout << "Start of VerifyTP1State HUT test" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    
    Core::Resource all_res("DD1096");
    csc::UINT32 currentValue = 0;
    csc::UINT32 tp1Value = 0xFFFFFFFF;
    
    for (Core::SlotRsrcIter rItr(all_res); !rItr.atEnd(); ++rItr) {
        const Core::Resource rsrc = rItr->getFirstResourceItem();
        reg.setResource(rsrc);
        currentValue = reg.read(DPIN96_IC::IC_SCOP_TP1);
        if (tp1Value == 0xFFFFFFFF)
            tp1Value = currentValue;
        CHECK_EQUAL(currentValue, tp1Value);
    }
    
    CHECK_EQUAL(tp1Value, dpin96::IC_SCOP_TP1_BOC_0);
    std::cout << "End of VerifyTP1State HUT test" << std::endl;
}
	
	
	
	
	





