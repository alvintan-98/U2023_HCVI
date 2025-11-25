////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Frank Nguyen/Jeff Hanson
// Module:      WFCompilerSupportEutLib.cpp
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <time.h>
#include <BaseObjSupport.h>
#include "DMD_WFCompiler.h"
#include "UTLDMDHelpers.h"

#include <unit_test/LtxUtso.h>

using namespace std;
// *****************************************************************************

namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

#define ENABLE_COMPILER_TESTS        1  // Enable/Disable the generic compiler tests
#define ENABLE_PIN_MODE_TESTS        1  // Enable/Disable the Pin mode tests
#define ENABLE_COMPILER_FORMAT_TESTS 1  // Enable/Disable the Compiled formats test

#define EXP_PIN_INFO_SIZE 9     // Number of expect values
#define EXP_PIN_INFO_DRV 1      // Drive
#define EXP_PIN_INFO_CMP 2      // Compare
#define EXP_PIN_INFO_LD  4      // Load
#define EXP_PIN_INFO_CLK 5      // Clock
#define EXP_PIN_INFO_MUX 6      // Mux
#define EXP_PIN_INFO_DIF 7      // Diff
#define EXP_PIN_INFO_IO  8      // IO Type

  // <add local helpers here>
  // *****************************************************************************
  void checkPinModeInfo (UnitTest::TestResults& testResults_,
                         const UnitTest::TestDetails& m_details,
                         int wfcId,
                         PinML pins,
                         int expectValues[])
  {

      UTLWFCompilerSupport wfcNew (wfcId);
//      cout << "  Checking PinModeInfo for Pattern Setup '" << wfcNew.GetParentName () << "'" << endl;
      utl_IPinML iPins = UTL_GetInternalPinML(pins);
      StringS errorStr;
      StringS expectStr;
      for (utl_IPinMLIter it1 = iPins.Begin(NO_SITES); !it1.End(); ++it1) {
          int pinIndex = (*it1).GetPgid();
          UTLPinModeInfoSupport pinInfo = wfcNew.GetPinModeInfo (pinIndex);
//          printPinModeInfo (pinIndex, pinInfo);
          CHECK(pinInfo.GetDriveMode()   == expectValues[EXP_PIN_INFO_DRV]);
          if (pinInfo.GetDriveMode() != expectValues[EXP_PIN_INFO_DRV]) {
              errorStr = pinInfo.GetPinModeDriveName(pinInfo.GetDriveMode());
              expectStr = pinInfo.GetPinModeDriveName(UTL::PINMODE_DRIVE(expectValues[EXP_PIN_INFO_DRV]));
              cout << "*** Pin " << pinIndex << " failed.  Drive value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
          CHECK(pinInfo.GetCompareMode() == expectValues[EXP_PIN_INFO_CMP]);
          if (pinInfo.GetCompareMode() != expectValues[EXP_PIN_INFO_CMP]) {
              errorStr = pinInfo.GetPinModeCompareName(pinInfo.GetCompareMode());
              expectStr = pinInfo.GetPinModeCompareName(UTL::PINMODE_COMPARE(expectValues[EXP_PIN_INFO_CMP]));
              cout << "*** Pin " << pinIndex << " failed.  Compare value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
          CHECK(pinInfo.GetLoadMode()    == expectValues[EXP_PIN_INFO_LD]);
          if (pinInfo.GetLoadMode() != expectValues[EXP_PIN_INFO_LD]) {
              errorStr = pinInfo.GetPinModeLoadName(pinInfo.GetLoadMode());
              expectStr = pinInfo.GetPinModeLoadName(UTL::PINMODE_LOAD(expectValues[EXP_PIN_INFO_LD]));
              cout << "*** Pin " << pinIndex << " failed.  Load value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
          CHECK(pinInfo.GetMuxMode()    == expectValues[EXP_PIN_INFO_MUX]);
          if (pinInfo.GetMuxMode() != expectValues[EXP_PIN_INFO_MUX]) {
              errorStr = pinInfo.GetPinModeMuxName(pinInfo.GetMuxMode());
              expectStr = pinInfo.GetPinModeMuxName(UTL::PINMODE_MUX(expectValues[EXP_PIN_INFO_MUX]));
              cout << "*** Pin " << pinIndex << " failed.  Mux value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
          CHECK(pinInfo.GetClockMode()    == expectValues[EXP_PIN_INFO_CLK]);
          if (pinInfo.GetClockMode() != expectValues[EXP_PIN_INFO_CLK]) {
              errorStr = pinInfo.GetPinModeClockName(pinInfo.GetClockMode());
              expectStr = pinInfo.GetPinModeClockName(UTL::PINMODE_CLOCK(expectValues[EXP_PIN_INFO_CLK]));
              cout << "*** Pin " << pinIndex << " failed.  Clock value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
          CHECK(pinInfo.GetDiffMode()    == expectValues[EXP_PIN_INFO_DIF]);
          if (pinInfo.GetDiffMode() != expectValues[EXP_PIN_INFO_DIF]) {
              errorStr = pinInfo.GetPinModeDiffName(pinInfo.GetDiffMode());
              expectStr = pinInfo.GetPinModeDiffName(UTL::PINMODE_DIFF(expectValues[EXP_PIN_INFO_DIF]));
              cout << "*** Pin " << pinIndex << " failed.  Diff value '" << errorStr << "'.  Expected: '" << expectStr << "'. ***" << endl;
          }
      }
  }
#if 1
#endif
}

void CallBreakpoint (const StringS BreakName, const StringS Message, TMResultM Results)
{
    if (RunTime.BreakpointActive (BreakName)) {
        StringS BreakString = BreakName;
        BreakString += ", ";
        BreakString += Message;
        BreakString += ", Results: \n";
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            char buff2[8192];
            sprintf (buff2, "Site[%d]: = %s\n", *s1, (Results[*s1] == TM_PASS) ? "TM_PASS" : (Results[*s1] == TM_FAIL) ? "TM_FAIL" : "Unknown ??");
            BreakString += buff2;
        }
        RunTime.Breakpoint (BreakName, BreakString);
    }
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

void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    printf("Dumping All Cycle Data Packed by Pins:\n");
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n",
            (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n",
            (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}


// *****************************************************************************
#if ENABLE_COMPILER_TESTS
TEST(D96WFCompilerTests)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerTests ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigVLSI");

	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
	    PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        // Test some DMD WFCompiler components
        UTLWFCompilerSupport wfc(1);
        const PinML dmdPins = wfc.GetPins();
        CHECK(dmdPins.Valid());
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_HwTypes hwTypes = dmdManager->GetHwTypes();
        CHECK(hwTypes.size() != 0);
	// Todo:  Jeff, the hwTypes changed values...
	//        cout << "  Check the available hwTypes..." << endl;
	//        CHECK(hwTypes.size() <= 3);  // 3 Type - 16M, 32M, 64M
	//        int dpin96Type = 12;  // Start with the 16M type
	//        for (DMD_HwTypes::iterator hwTypeItr = hwTypes.begin(); hwTypeItr != hwTypes.end(); ++hwTypeItr) {
	//            CHECK((*hwTypeItr) == dpin96Type);
	//            dpin96Type++;  // Next type
	//        }
        CHECK(dmdManager->IsTranslationTableCreated());

        // get active wfcompiler (last used)
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);

        // verify various components
        CHECK(currentWFC->GetId() == wfc.GetID());
        CHECK(currentWFC->GetFirstHwType() >= 0);

        PinML allPins = "AllPins";
        int numPins = allPins.GetNumPins();
	// Todo:  Jeff, the hwTypes changed values...
	//        cout << "  Check the pins and their hwTypes..." << endl;
	//        for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
	//            DMD_HwTypes pinHwTypes = currentWFC->GetPinHwTypes(pinIdx);
	//            CHECK(pinHwTypes.size() == 1);  // 32M
	//            for (DMD_HwTypes::iterator pinTypeItr = pinHwTypes.begin(); pinTypeItr != pinHwTypes.end(); ++pinTypeItr) {
	//                CHECK((*pinTypeItr) == 13);
	//            }
	//        }

        // test external APIS
        const utl_IPinML iPins = UTL_GetInternalPinML(dmdPins);
        const IntM1D &W0_S = currentWFC->GetTimesets(iPins, "W0", 'S');
        const IntM1D &W0_s = currentWFC->GetTimesets(iPins, "W0", 's');
        CHECK(W0_S == W0_s);
        const IntM1D &W1_O = currentWFC->GetTimesets(iPins, "W1", 'O');
        const IntM1D &W1_o = currentWFC->GetTimesets(iPins, "W1", 'o');
        CHECK(W1_O == W1_o);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerTests." << endl;
}
#endif

#if ENABLE_PIN_MODE_TESTS
TEST(D96WFCompilerPinModeNone)
{

    if (!isSim()) {
        return;  // On hardware
    }
    
    cout << "Start of D96WFCompilerPinModeNone ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeNone");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid() ) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD]  = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO]  = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeNone." << endl;
    // eot
}

TEST(D96WFCompilerPinModeDrvLowOffPattern)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeDrvLowOffPattern ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeDrvLow");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_LOW;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeDrvLowOffPattern." << endl;
    // eot
    ev_RunTime.Zap();
}

TEST(D96WFCompilerPinModeDrvHighOffOn)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeDrvHighOffOn ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeDrvHigh");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_HIGH;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_ON;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeDrvHighOffOn." << endl;
    // eot
}

TEST(D96WFCompilerPinModeCmpMaskPattern)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeCmpMaskPattern ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeCmpMask");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pinsC = "ChanC";
        PinML bid_pinsD = "ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do Chan C BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pinsC, pinInfoExpect);
        // Do Chan D BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pinsD, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeCmpMaskPattern." << endl;
    // eot
}

TEST(D96WFCompilerPinModeLoadOff)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeLoadOff ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeLoadOff");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeLoadOff." << endl;
    // eot
}


TEST(D96WFCompilerPinModeLoadVtt)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeLoadVtt ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeLoadVtt");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_VTT;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_VTT;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_VTT;
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeLoadVtt." << endl;
    // eot
}

TEST(D96WFCompilerPinModeAlias0LX)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeAlias0LX ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeAlias0LX");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeAlias0LX." << endl;
    // eot
}

TEST(D96WFCompilerPinModeAlias1xH)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerPinModeAlias1xH ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "PinModeAlias1xH");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML out_pins = "ChanA";
        PinML in_pins  = "ChanB";
        PinML bid_pins = "ChanC+ChanD";

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;

        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        // Do input pins.
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_MASK;
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), in_pins, pinInfoExpect);
        // Do output pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_OFF;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), out_pins, pinInfoExpect);
        // Do BiDirection pins.
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerPinModeAlias1xH." << endl;
    // eot
}


TEST(D96WFCompilerUdigVLSIPinMode)
{

    if (!isSim()) {
        return;  // On hardware
    }

    cout << "Start of D96WFCompilerUdigVLSIPinMode ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigVLSI");
	CHECK(setupObjects.Valid());
	if ( setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML bid_pins ("AllPins");

        int pinInfoExpect[EXP_PIN_INFO_SIZE];
        pinInfoExpect[EXP_PIN_INFO_DRV] = UTL::PMDRV_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_CMP] = UTL::PMCMP_PATTERN;
        pinInfoExpect[EXP_PIN_INFO_LD] = UTL::PMLD_OFF;
        pinInfoExpect[EXP_PIN_INFO_CLK] = UTL::PMCLK_T0;
        pinInfoExpect[EXP_PIN_INFO_MUX] = UTL::PMMUX_NONE;
        pinInfoExpect[EXP_PIN_INFO_DIF] = UTL::PMDIF_NONE;
        pinInfoExpect[EXP_PIN_INFO_IO] = UTL::PMIO_UNIDIRECT;
        checkPinModeInfo (testResults_, m_details, currentWFC->GetId (), bid_pins, pinInfoExpect);
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerUdigVLSIPinMode." << endl;
    // eot
}
#endif // ENABLE_PIN_MODE_TESTS

#if ENABLE_COMPILER_FORMAT_TESTS
TEST(D96WFCompilerFormats)
{

    if (!isSim()) {
        return;  // On hardware
    }
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    cout << "Start of D96WFCompilerFormats ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigFmts");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
		setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML bid_pins ("AllPins");

    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerFormats." << endl;
    // eot
}
#endif

TEST(D96WFCompilerValidateIOTest)
{
    // This test provides unit test coverage for SPR181200.
    // The test is used in conjunction with next test (D96WFCompilerValidateInputTest).
    // Pin P16 is set up as an IO Pin in PatSetupA using aliases 0, 1, L, H, X, R in the pattern PatA.

    if (!isSim()) {
        return;  // On hardware
    }
    cout << "Start of D96WFCompilerValidateIOTest ..." << endl;
    string patternSetupName1 = "PatSetupA";
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects1("Test1_Misc1__0", "Mask1", "pwt_levels", "PatSetupA");
    CHECK(setupObjects1.Valid());
    if (setupObjects1.Valid()) {
        PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
        setup1.SetActivePins("AllPins");
        EVO_PatSetup* pat_setup1 = (EVO_PatSetup*)TR_FindSymbol("PatSetupA", EV_PAT_SETUP);
        DMD_WFCManager *dmdManager1 = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC1 = dmdManager1->GetActiveWFCompiler();
        currentWFC1 = dmdManager1->GetActiveWFCompiler();
        CHECK(currentWFC1 != NULL);
        UTLWFCompilerSupport wfc1(currentWFC1->GetId());
        CHECK(wfc1.Valid());
        if (wfc1.Valid()) {
            dmdManager1->ProcessEvent (UTL_WFC_RESOLVE_EVENT, wfc1, 1);
            dmdManager1->ProcessEvent (UTL_WFC_COMPILE_EVENT, wfc1, 1);
            dmdManager1->ProcessEvent (UTL_WFC_EXECUTE_EVENT, wfc1, 1);
        }

        PinML allPins = PinML ("AllPins");
        utl_IPinML iPinML = UTL_GetInternalPinML(allPins);

        // Get the timing validate report and compare it to a gold file.
        if (pat_setup1) {
            string testHeadType = (const char *)SYS.GetTestHeadType();
            FILE *save_stdout = stdout;
            string buff = patternSetupName1 + ".validate_report." + testHeadType;
            FILE *fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                // Get the validate report
                pat_setup1->TimingValidate ();
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '6,8d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                cout << "Comparing Validate Report with gold file ..." << endl;
                buff1 = string("diff -q ") + patternSetupName1 + "_" + testHeadType + "ValidateReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
            buff = patternSetupName1 + ".resource_report." + testHeadType;
            fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                int pgid = iPinML.GetPgid();
                // Get the resource report
                pat_setup1->GetCompileInfo (pgid);
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '5,6d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                cout << "Comparing Resource Report with gold file ..." << endl;
                buff1 = string("diff -q ") + patternSetupName1 + "_" + testHeadType + "ResourceReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
        }
    }
    else {
        cout << "Unable to find FlowNode Test1_Misc1__0" << endl;
    }
    cout << "End of D96WFCompilerValidateIOTest." << endl;
}



TEST(D96WFCompilerValidateInputTest)
{
    // This test provides unit test coverage for SPR181200.
    // The test is used in conjunction with previous test (D96WFCompilerValidateIOTest).
    // Pin P16 is set up as an Input Pin in PatSetupA using aliases 0, 1 in the pattern PatB.

    if (!isSim()) {
        return;  // On hardware
    }
    cout << "Start of D96WFCompilerValidateInputTest ..." << endl;
    string patternSetupName2 = "PatSetupB";
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects2("Test1_Misc2__0", "Mask1", "pwt_levels", "PatSetupB");
    CHECK(setupObjects2.Valid());
    if (setupObjects2.Valid()) {
        PatternSetup setup2 = RunTimeCache::GetActivePatternSetup();
        setup2.SetActivePins("AllPins");
        EVO_PatSetup* pat_setup2 = (EVO_PatSetup*)TR_FindSymbol("PatSetupB", EV_PAT_SETUP);
        DMD_WFCManager *dmdManager2 = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC2 = dmdManager2->GetActiveWFCompiler();
        currentWFC2 = dmdManager2->GetActiveWFCompiler();
        CHECK(currentWFC2 != NULL);
        UTLWFCompilerSupport wfc2(currentWFC2->GetId());
        CHECK(wfc2.Valid());
        if (wfc2.Valid()) {
            dmdManager2->ProcessEvent (UTL_WFC_RESOLVE_EVENT, wfc2, 1);
            dmdManager2->ProcessEvent (UTL_WFC_COMPILE_EVENT, wfc2, 1);
            dmdManager2->ProcessEvent (UTL_WFC_EXECUTE_EVENT, wfc2, 1);
        }

        PinML allPins = PinML ("AllPins");
        utl_IPinML iPinML = UTL_GetInternalPinML(allPins);

        // Get the timing validate report and compare it to a gold file.
        if (pat_setup2) {
            string testHeadType = (const char *)SYS.GetTestHeadType();
            FILE *save_stdout = stdout;
            string buff = patternSetupName2 + ".validate_report." + testHeadType;
            FILE *fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                // Get the validate report
                pat_setup2->TimingValidate ();
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '6,8d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                cout << "Comparing Validate Report with gold file ..." << endl;
                buff1 = string("diff -q ") + patternSetupName2 + "_" + testHeadType + "ValidateReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
            buff = patternSetupName2 + ".resource_report." + testHeadType;
            fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                int pgid = iPinML.GetPgid();
                // Get the resource report
                pat_setup2->GetCompileInfo (pgid);
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '5,6d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                cout << "Comparing Resource Report with gold file ..." << endl;
                buff1 = string("diff -q ") + patternSetupName2 + "_" + testHeadType + "ResourceReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
        }
    }
    else {
        cout << "Unable to find FlowNode Test1_Misc2__0" << endl;
    }
    cout << "End of D96WFCompilerValidateInputTest." << endl;
}

TEST(D96WFCompilerValidateNegativeTests1)
{

    //
    // Error messages tested:
    //   Resolve Validation
    //     Maximum number of data bits used is > 3 - Alias 4
    //     Maximum number of data bits used for Bidirectional Waveform is > 1 - Alias 2
    //     Maximum number of data bits used for Output Waveform is > 2 - Alias 3
    //     Invalid data value - Alias 5
    //     Waveform that contains DataOn/DataOff with expressions not the same - Alias 6
    //     Waveform that contains DriveData/DriveOff with expressions not the same - Alias 7
    //     Invalid Drive Waveform Input - Alias 8
    //     Invalid Compare Waveform Output - Alias 9
    //     Invalid Drive Waveform Expression Input - Alias a
    //     Invalid Compare Waveform Expression Output - Alias b

    if (!isSim()) {
        return;  // On hardware
    }
    {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        cout << "Start of D96WFCompilerValidateNegativeTests1 ..." << endl;
        UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigResolveNegTests1");  
	CHECK(!setupObjects.Valid());
        PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
        setup1.SetActivePins("AllPins");
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);
        PinML bid_pins ("AllPins");
    }
    // This negative test creates an error in the validation of the DMD WFCompiler. In normal
    // use, this error is a critical error which causes the waveform compile to abort and all is well.
    // In the unit test infrastructure, however, the critical error is downgraded to a warning. This allows the
    // waveform compile to continue, where it produces errors beyond the error that I am inducing. That is why
    // the error output includes additional errors.
    // Restructuring the DMD waveform compiler to behave gracefully in the unit test infrastructure is beyond the
    // scope of this SPR, so I am just allowing the extra errors.
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol ("UdigVLSI", EV_PAT_SETUP));
    CHECK(setup != NULL);
    if (!setup) return;
    setup->SetHardwareMultisiteFlag(0, true);
    {
	UnitTestSetupObjects setupObjects("UdigVLSI");
	CHECK(!setupObjects.Valid());
        CHECK(setup->TimingResolverHasErrors());
    }
    setup->SetHardwareMultisiteFlag(0, false);
    cout << "End of D96WFCompilerValidateNegativeTests1." << endl;
    // eot
}

TEST(D96WFCompilerReduceNegativeTests2)
{

    //
    // Error messages tested:
    //   Reduce High Speed
    //     Too many edge combinations for Compare waveform, Drive allocated first - Alias c
    //     Too many edge combinations for Drive waveform, Compare allocated first - Alias c and f

    if (!isSim()) {
        return;  // On hardware
    }
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    cout << "Start of D96WFCompilerReduceNegativeTests2 ..." << endl;
    UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigReduceNegTests1"); 
    CHECK(!setupObjects.Valid());
    PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
    setup1.SetActivePins("AllPins");
    DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
    DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
    currentWFC = dmdManager->GetActiveWFCompiler();
    CHECK(currentWFC != NULL);
    PinML bid_pins ("AllPins");

    cout << "End of D96WFCompilerReduceNegativeTests2." << endl;
    // eot
}

TEST(D96WFCompilerTimingViolationsTest)
{

    //
    // Error messages tested:
    //    Test out the Timing Validate and error messages.
    //
    if (!isSim()) {
        return;  // On hardware
    }
    string patternSetupName = "UdigTimingViolations";
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    cout << "Start of D96WFCompilerTimingViolationsTest ..." << endl;
	UnitTestSetupObjects setupObjects("Test1_high__0", "Mask1", "pwt_levels", "UdigTimingViolations");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
		PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
        setup1.SetActivePins("AllPins");
        EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol("UdigTimingViolations", EV_PAT_SETUP);

        // Call to re-resolve and re-compile the waveform...
        DMD_WFCManager *dmdManager = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC = dmdManager->GetActiveWFCompiler();
        currentWFC = dmdManager->GetActiveWFCompiler();
        CHECK(currentWFC != NULL);

        PinML allPins = PinML ("AllPins");
        utl_IPinML iPinML = UTL_GetInternalPinML(allPins);

        // Get the timing validate report and compare it to a gold file.
        if (pat_setup) {
            string testHeadType = (const char *)SYS.GetTestHeadType();
            FILE *save_stdout = stdout;
            string buff = patternSetupName + ".validate_report." + testHeadType;
            FILE *fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                // Get the validate report
                pat_setup->TimingValidate ();
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '6,8d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                buff1 = string("diff -q ") + patternSetupName + "_" + testHeadType + "ValidateReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
            buff = patternSetupName + ".resource_report." + testHeadType;
            fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                int pgid = iPinML.GetPgid();
                // Get the resource report
                pat_setup->GetCompileInfo (pgid);
                // restore output stdout
                stdout = save_stdout;
				fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '5,6d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                buff1 = string("diff -q ") + patternSetupName + "_" + testHeadType + "ResourceReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
        }

        UTLWFCompilerSupport wfc(currentWFC->GetId());
        CHECK(wfc.Valid());
        if (wfc.Valid()) {
            // Do this stuff to get more coverage ...

            // Redirect the std::cout to a file
            streambuf *psbuf, *backup;
            ofstream filestr;
            string buff = patternSetupName + ".debug_dump";
            filestr.open(buff.c_str());
            backup = cout.rdbuf();     // back up cout's streambuf
            psbuf = filestr.rdbuf();   // get file's streambuf
            cout.rdbuf(psbuf);         // assign streambuf to cout
            dmdManager->ProcessEvent (UTL_WFC_DEBUG_DUMP, wfc,1);
            cout.rdbuf(backup);        // restore cout's original streambuf
            filestr.close();

            cout << "Call to resolve the timing ..." << endl;
            dmdManager->ProcessEvent (UTL_WFC_RESOLVE_EVENT, wfc, 1);

            cout << "Call to compile the timing ..." << endl;
            dmdManager->ProcessEvent (UTL_WFC_COMPILE_EVENT, wfc, 1);

            cout << "Call to execute the timing ..." << endl;
            dmdManager->ProcessEvent (UTL_WFC_EXECUTE_EVENT, wfc, 1);

            cout << "Call to carry the timing ..." << endl;
            dmdManager->ProcessEvent (UTL_WFC_CARRY_EVENT, wfc, 1);

            cout << "Call to testpin the timing ..." << endl;
            dmdManager->ProcessEvent (UTL_WFC_TESTPIN_EVENT, wfc, 1);
        }
    }
    else {
        cout << "Unable to find FlowNode Test1_high__0" << endl;
    }
    cout << "End of D96WFCompilerTimingViolationsTest." << endl;
    // eot
}


TEST(D96WFCompilerValidateCrashFix)
{
    // This test provides unit test coverage for SPR181200.
    // The test is used in conjunction with next test (D96WFCompilerValidateInputTest).
    // Pin P16 is set up as an IO Pin in PatSetupA using aliases 0, 1, L, H, X, R in the pattern PatA.

    string testHeadType = (const char *)SYS.GetTestHeadType();

    if (!isSim() || (testHeadType == "DMD")) {
        return;  // On hardware
    }
    cout << "Start of D96WFCompilerValidateCrashFix ..." << endl;
    string patternSetupName1 = "PatSetupTVCrash";
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects1("Test1_Misc3__0", "Mask1", "pwt_levels", "PatSetupTVCrash");
    CHECK(setupObjects1.Valid());
    if (setupObjects1.Valid()) {
        PatternSetup setup1 = RunTimeCache::GetActivePatternSetup();
        setup1.SetActivePins("AllPins");
        EVO_PatSetup* pat_setup1 = (EVO_PatSetup*)TR_FindSymbol("PatSetupTVCrash", EV_PAT_SETUP);
        DMD_WFCManager *dmdManager1 = DMD_WFCManager::Instance();
        DMD_WFCompiler *currentWFC1 = dmdManager1->GetActiveWFCompiler();
        currentWFC1 = dmdManager1->GetActiveWFCompiler();
        CHECK(currentWFC1 != NULL);
        UTLWFCompilerSupport wfc1(currentWFC1->GetId());
        CHECK(wfc1.Valid());
        if (wfc1.Valid()) {
            dmdManager1->ProcessEvent (UTL_WFC_RESOLVE_EVENT, wfc1, 1);
            dmdManager1->ProcessEvent (UTL_WFC_COMPILE_EVENT, wfc1, 1);
            dmdManager1->ProcessEvent (UTL_WFC_EXECUTE_EVENT, wfc1, 1);
        }

        PinML allPins = PinML ("AllPins");
        utl_IPinML iPinML = UTL_GetInternalPinML(allPins);
        
        // Get the timing validate report and compare it to a gold file.
        if (pat_setup1) {
            // this will crash without the fix from SPR190858
            pat_setup1->TimingValidate ();

            string testHeadType = (const char *)SYS.GetTestHeadType();
            FILE *save_stdout = stdout;
            string buff = patternSetupName1 + ".validate_report." + testHeadType;
            FILE *fp = fopen(buff.c_str(), "w");
            if (fp != NULL) {
                // setup to redirect stdout to the file
                stdout = fp;
                // Get the validate report
                pat_setup1->TimingValidate ();
                // restore output stdout
                stdout = save_stdout;
                fclose(fp);
                // Strip off the line with the date/time
                string buff1 = string("sed -i\".bak\" '6,8d' ") + buff;
                system(buff1.c_str());
                // Compare the output to the gold file
                cout << "Comparing Validate Report with gold file ..." << endl;
                buff1 = string("diff -q ") + patternSetupName1 + "_" + testHeadType + "ValidateReport.gold " + buff;
                CHECK(system(buff1.c_str()) == 0);
                // Remove the bak file
                buff1 = buff + ".bak";
                CHECK(unlink(buff1.c_str()) == 0);
            }
        }
    }
    else {
        cout << "Unable to find FlowNode Test1_Misc1__0" << endl;
    }
    cout << "End of D96WFCompilerValidateCrashFix." << endl;
}

// *****************************************************************************



