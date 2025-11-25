////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPD96MultiTimeDomainLIB.cpp
//
// Description:
//      Hardware unit test for testing MP and D96 MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include <API/DPS16.h>
#include <CInstrumentManager.h>
#include "UTL_GenBurstExec.h"

#include <unit_test/LtxUtso.h>
#include "MP1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "dev/UTLPatSetupSupport.h" // for UTLWFCompilerSupport

#define DUMP_DATALOG_STRUCTS            1
#define DUMP_CAPTURE_STRUCTS            1


// *****************************************************************************

static unsigned int hut_debug_code = 1;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in PHXTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in PHXTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in PHXTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in PHXTestDataLog

namespace {
    const int32 Burst_Pat1_MP1CycleCount  = 384;
    const int32 Burst_Pat1_D96CycleCount  = 24;
    const int32 MTD_Pat1_MP1CycleCount = 384;
    const int32 MTD_Pat1_D96CycleCount = 24;
    const int32 Burst_Pat1_StopCount_MP1CycleCount  = 128;
    const int32 Burst_Pat1_StopCount_D96CycleCount  = 8;

    const int32 Burst_Pat2_MP1CycleCount  = 384;
    const int32 Burst_Pat2_D96CycleCount  = 24;
    const int32 MTD_Pat2_MP1CycleCount = 384;
    const int32 MTD_Pat2_D96CycleCount = 24;
    const int32 Burst_Pat2_IgnoreCount_MP1CycleCount  = 384;
    const int32 Burst_Pat2_IgnoreCount_D96CycleCount  = 24;
    const IntS  MaxFails = 20;

    const int32 MTD_Pat3_MP1CycleCount = 384;
    const int32 MTD_Pat3_D96CycleCount = 24;
}
// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
}

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
}

//----------------------------------------------------------------------------
void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

//----------------------------------------------------------------------------
bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

//----------------------------------------------------------------------------
void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

//----------------------------------------------------------------------------
int mpHwType = -1;
int GetMP1HwType()
{
    if (mpHwType < 0)
        mpHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1);
    return mpHwType;
}

//----------------------------------------------------------------------------
int dpHwType = -1;
int GetD96HwType()
{
    if (dpHwType < 0)
        dpHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DD1096_32");
    return dpHwType;
}

//----------------------------------------------------------------------------
int32 GetMP1CycleCount(const PinML& pins)
{
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(utl_HWAttr(GetMP1HwType()));
    const LTXC::Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    int32 cycleCount = reg.read(LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB) * 8;
    return cycleCount;
}

//----------------------------------------------------------------------------
int32 getD96CycleCount()
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    int32 cycleCount = instrMgr->getTotalCycleCount();
    return cycleCount;
}

//----------------------------------------------------------------------------
static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if (DUMP_DATALOG_STRUCTS == 0)
        return;

    cout << "    PatternInfo:" << endl;
    cout << "        BurstName = " << patternInfo.BurstName << endl;
    cout << "        PatternBurst = " << patternInfo.Burst.GetName() << endl;
    cout << "        PatternSetup = " << patternInfo.Setup.GetName() << endl;
    cout << "        CollectMode = " << patternInfo.Mode << endl;
    cout << "        Result = " << patternInfo.Result << endl;
    cout << "        NumRecords = " << patternInfo.NumRecords << endl;
    cout << "        Count = " << patternInfo.Count << endl;
    cout << "        PatternObject = " << patternInfo.PatternObject << endl;
    cout << "        VecOffset = " << patternInfo.VecOffset << endl;
    cout << "        SourceFile = " << patternInfo.SourceFile << endl;
    cout << "        SourceLine = " << patternInfo.SourceLine << endl;
    cout << "        ScanRegister = " << patternInfo.ScanRegister << endl;
    cout << "        ScanBit = " << patternInfo.ScanBit << endl;

    cout << "        DomainName = " << patternInfo.DomainName << endl;
    cout << "        DataRatio = " << patternInfo.DataRatio << endl;
    cout << "        MTDCount = " << patternInfo.MTDCount << endl;
    cout << "        MTDVecOffset = " << patternInfo.MTDVecOffset << endl;
    cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
}

//----------------------------------------------------------------------------
static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if (DUMP_DATALOG_STRUCTS == 0)
        return;

    cout << "    PatternPinInfo:" << endl;
    cout << "        Pins = " << pinInfo.Pins << endl;
    cout << "        NumRecords = " << pinInfo.NumRecords << endl;
    cout << "        FailingPinsCount = " << pinInfo.FailingPinsCount << endl;
    cout << "        PinStatus = " << pinInfo.PinStatus << endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int recNum = 0; recNum < pinInfo.NumRecords; ++recNum) {
            cout << "        DatalogChar[site=" << *siteItr << "][" << recNum << "] = " << pinInfo.DatalogChar[*siteItr][recNum] << endl;
        }
    }
}

//----------------------------------------------------------------------------
void DumpCaptureByPinNames(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if (DUMP_CAPTURE_STRUCTS == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();
            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %d, Pins:", cycle);
                int sigCnt = 0;
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    if (CycleData.Data[di][*siteItr][word] & bit) {
                        StringS signalName = Pins[di][pin].GetName();
                        printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                    }
                }
                printf("\n");
            }
        }
    }
}

//----------------------------------------------------------------------------
void DumpCaptureAsTable(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if (DUMP_CAPTURE_STRUCTS == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();

            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %-4d: ", cycle);
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    printf("%d", (CycleData.Data[di][*siteItr][word] & bit) ? 1 : 0);
                }
                printf("\n");
            }
        }
    }
}

// ***************************************************************************** *************************

static StringS BurstName("");

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(BurstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    // This must be the second test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    }
}

TEST(PHX_MP1D96_MultiTimeDomainBurstTest)
{
    cout << endl << "Start of PHX MP1/D96 Multiple Time Domain Burst Tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    const int D96DomainIdx = 0;
    const int MP1DomainIdx = 1;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        PinML logPins("D33M_OutPins+D533M_OutPins");
        ArrayOfPinML logPinsByDomain(2);
        logPinsByDomain[D96DomainIdx] = "D33M_OutPins";
        logPinsByDomain[MP1DomainIdx] = "D533M_OutPins";

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        TMResultM resultM;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStructArray cycleData;

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat1)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat1";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat1"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat1_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat1_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat1_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat1_D96CycleCount);
            if (D96cycleCount != Burst_Pat1_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat1_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat1)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "MTD_Pat1";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat1"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat1_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat1_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat1_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat1_D96CycleCount);
            if (D96cycleCount != MTD_Pat1_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat1_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat1_StopCount)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat1_StopCount";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat1_StopCount"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat1_StopCount_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat1_StopCount_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat1_StopCount_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat1_StopCount_D96CycleCount);
            if (D96cycleCount != Burst_Pat1_StopCount_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat1_StopCount_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat1_StopCount)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat2) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat2";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat2"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("Burst_Pat2", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 20);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 7, p2, 6, 1);
            DPRec1 -> SetPinFail(13, 'F');
            DPRec1 -> SetPinFail(15, 'F');
            UTLDigitalDlogSiteCache *DPRec2 = DPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(DPRec2 != NULL);
            DPRec2 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec2 -> SetPinFail(1, 'F');
            DPRec2 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 7, p2, 0, 8);
            MPRec1 -> SetPinFail(1, 'F');
            UTLDigitalDlogSiteCache *MPRec2 = MPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(MPRec2 != NULL);
            MPRec2 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec2 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat2_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat2_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat2_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat2_D96CycleCount);
            if (D96cycleCount != Burst_Pat2_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat2_D96CycleCount << endl;
            }

            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4." << endl;

            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Burst_Pat2");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternInfo.Count[*siteItr][0] == 1);
                    CHECK(patternInfo.Count[*siteItr][1] == 7);
                    CHECK(patternInfo.Count[*siteItr][2] == 10);
                    CHECK(patternInfo.Count[*siteItr][3] == 17);

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 0);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                    CHECK(patternInfo.VecOffset[*siteItr][2] == 9);
                    CHECK(patternInfo.VecOffset[*siteItr][3] == 16);

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][3] == "MTD_Pat2");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 22);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 28);
                    CHECK(patternInfo.SourceLine[*siteItr][2] == 31);
                    CHECK(patternInfo.SourceLine[*siteItr][3] == 38);

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true); // D96 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == false);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat2) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat2) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "MTD_Pat2";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat2"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("MTD_Pat2", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 20);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 7, p2, 6, 1);
            DPRec1 -> SetPinFail(13, 'F');
            DPRec1 -> SetPinFail(15, 'F');
            UTLDigitalDlogSiteCache *DPRec2 = DPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(DPRec2 != NULL);
            DPRec2 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec2 -> SetPinFail(1, 'F');
            DPRec2 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 7, p2, 6, 8);
            MPRec1 -> SetPinFail(1, 'F');
            UTLDigitalDlogSiteCache *MPRec2 = MPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(MPRec2 != NULL);
            MPRec2 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec2 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat2_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat2_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat2_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat2_D96CycleCount);
            if (D96cycleCount != MTD_Pat2_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat2_D96CycleCount << endl;
            }

            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4." << endl;

            CHECK(patternInfo.Burst == UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "MTD_Pat2");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternInfo.Count[*siteItr][0] == 1);
                    CHECK(patternInfo.Count[*siteItr][1] == 7);
                    CHECK(patternInfo.Count[*siteItr][2] == 10);
                    CHECK(patternInfo.Count[*siteItr][3] == 17);

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 0);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                    CHECK(patternInfo.VecOffset[*siteItr][2] == 9);
                    CHECK(patternInfo.VecOffset[*siteItr][3] == 16);

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][3] == "MTD_Pat2");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 22);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 28);
                    CHECK(patternInfo.SourceLine[*siteItr][2] == 31);
                    CHECK(patternInfo.SourceLine[*siteItr][3] == 38);

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true); // D96 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == false);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat2) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat2_IgnoreCount) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat2_IgnoreCount";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat2_IgnoreCount"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("Burst_Pat2_IgnoreCount", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 4);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec1 -> SetPinFail(1, 'F');
            DPRec1 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec1 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat2_IgnoreCount_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat2_IgnoreCount_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat2_IgnoreCount_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat2_IgnoreCount_D96CycleCount);
            if (D96cycleCount != Burst_Pat2_IgnoreCount_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat2_IgnoreCount_D96CycleCount << endl;
            }

            // first error in MP1 and first error in D96 should be masked by the IgnoreCount = 8
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Burst_Pat2_IgnoreCount");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 2) {

                    CHECK(patternInfo.Count[*siteItr][0] == 10);
                    CHECK(patternInfo.Count[*siteItr][1] == 17);

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 9);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 16);

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 31);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 38);

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 2) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat2_IgnoreCount) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat3), DSP Capture on D96" << endl;
        cout << "-------------------------------" << endl;

        PinML par_capt_pins ("D33M_OutPins");

        UnsignedS MaxWords = 4;
	DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

        DIGITAL.StartCapture ("ParCapt");

        BurstName = "MTD_Pat3";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat3"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");

	if (TimeoutStatus.AnyEqual(true))
	{
	    cout << "capture didn't finish." << endl;
	}

	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(MaxWords);
	MySimCapture.SetValue(0,0x2);
	MySimCapture.SetValue(1,0x1);
	MySimCapture.SetValue(2,0x80);
	MySimCapture.SetValue(3,0x40);


	DIGITAL.ReadCapture ("ParCapt", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("ParCapt", WordCount, MaxWords);
	CHECK(WordCount == MaxWords);
	for(int i = 0; i< MaxWords; i++) 
	{
	    // std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat3_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat3_MP1CycleCount) {
                cout << "DSP capture burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat3_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat3_D96CycleCount);
            if (D96cycleCount != MTD_Pat3_D96CycleCount) {
                cout << "DSP capture burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat3_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat3)\n"));

        if (IsOnTester()) {

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Burst_Pat2) by Cycles  " << endl;
            cout << "-------------------------------------" << endl;

            int startCycle = 1;
            int maxCycles = 1000;
            int expCycCnt[2] = { 2, 2 };
            int expDomCnt = 2;
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "Burst_Pat2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == expDomCnt);
            CHECK(cycleData.DataWordSize.GetSize() == expDomCnt);
            CHECK(cycleData.CycleCount.GetSize() == expDomCnt);
            CHECK(cycleData.FailCycles.GetSize() == expDomCnt);
            CHECK(cycleData.DomainNames.GetSize() == expDomCnt);
            CHECK(cycleData.DataRatio.GetSize() == expDomCnt);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureFailCycles(Burst_Pat2) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(Burst_Pat2) by Cycles");
            }

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Burst_Pat2) by Pins  " << endl;
            cout << "-------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[0] = expCycCnt[1] = 2;                // MP is in second domain
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "Burst_Pat2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == expDomCnt);
            CHECK(cycleData.DataWordSize.GetSize() == expDomCnt);
            CHECK(cycleData.CycleCount.GetSize() == expDomCnt);
            CHECK(cycleData.FailCycles.GetSize() == expDomCnt);
            CHECK(cycleData.DomainNames.GetSize() == expDomCnt);
            CHECK(cycleData.DataRatio.GetSize() == expDomCnt);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "CaptureFailCycles(Burst_Pat2) - Dumping Fail Data Packed by Pins:" << endl;
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(Burst_Pat2) by Pins");
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllDomainCycles(Burst_Pat2) by Cycles  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[D96DomainIdx] = Burst_Pat2_D96CycleCount - (startCycle - 1);
            expCycCnt[MP1DomainIdx] = Burst_Pat2_MP1CycleCount - (startCycle - 1);  // HELP - startCycle represents DPIN
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "Burst_Pat2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureAllCycles(Burst_Pat2) - Dumping All Cycle Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(Burst_Pat2) by Cycles");
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllDomainCycles(Burst_Pat2) by Pins  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[D96DomainIdx] = Burst_Pat2_D96CycleCount - (startCycle - 1);
            expCycCnt[MP1DomainIdx] = Burst_Pat2_MP1CycleCount - (startCycle - 1);  // HELP - startCycle represents DPIN
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            int expNumWords[2];
            expNumWords[D96DomainIdx] = (Burst_Pat2_D96CycleCount + 31) / 32;
            expNumWords[MP1DomainIdx] = (Burst_Pat2_MP1CycleCount + 31) / 32;
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "Burst_Pat2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                }
            }
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureAllCycles(Burst_Pat2) - Dumping All Cycle Data Packed by Pins:" << endl;
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(Burst_Pat2) by Pins");
            }
        } // if (IsOnTester())
    } // Entry Objects setup OK
    cout << endl << "End of PHX MP1/D96 Multiple Time Domain Burst Tests" << endl;
}

TEST(PHX_MP1D96_RevDomainsMultiTimeDomainBurstTest)
{
    cout << endl << "Start of PHX MP1/D96 Reversed Domains Multiple Time Domain Burst Tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    const int D96DomainIdx = 1;
    const int MP1DomainIdx = 0;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup_RevDomains");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        PinML logPins("D33M_OutPins+D533M_OutPins");
        ArrayOfPinML logPinsByDomain(2);
        logPinsByDomain[D96DomainIdx] = "D33M_OutPins";
        logPinsByDomain[MP1DomainIdx] = "D533M_OutPins";

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        TMResultM resultM;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStructArray cycleData;

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat1_RevDomains)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat1_RevDomains";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat1_RevDomains"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat1_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat1_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat1_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat1_D96CycleCount);
            if (D96cycleCount != Burst_Pat1_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat1_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat1_RevDomains)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat1_RevDomains)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "MTD_Pat1_RevDomains";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat1_RevDomains"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat1_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat1_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat1_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat1_D96CycleCount);
            if (D96cycleCount != MTD_Pat1_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat1_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat1_RevDomains)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat1_RevDomains_StopCount)" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat1_RevDomains_StopCount";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat1_RevDomains_StopCount"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat1_StopCount_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat1_StopCount_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat1_StopCount_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat1_StopCount_D96CycleCount);
            if (D96cycleCount != Burst_Pat1_StopCount_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat1_StopCount_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat1_RevDomains_StopCount)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat2_RevDomains) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat2_RevDomains";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat2_RevDomains"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup_RevDomains");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2_RevDomains");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("Burst_Pat2_RevDomains", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 20);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 7, p2, 6,1);
            DPRec1 -> SetPinFail(13, 'F');
            DPRec1 -> SetPinFail(15, 'F');
            UTLDigitalDlogSiteCache *DPRec2 = DPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(DPRec2 != NULL);
            DPRec2 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec2 -> SetPinFail(1, 'F');
            DPRec2 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 7, p2, 6, 8);
            MPRec1 -> SetPinFail(1, 'F');
            UTLDigitalDlogSiteCache *MPRec2 = MPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(MPRec2 != NULL);
            MPRec2 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec2 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat2_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat2_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat2_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat2_D96CycleCount);
            if (D96cycleCount != Burst_Pat2_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat2_D96CycleCount << endl;
            }

            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4." << endl;

            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Burst_Pat2_RevDomains");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternInfo.Count[*siteItr][0] == 7);
                    CHECK(patternInfo.Count[*siteItr][1] == 97);       // 6 * 16 + 1
                    CHECK(patternInfo.Count[*siteItr][2] == 147);
                    CHECK(patternInfo.Count[*siteItr][3] == 257);       // 16 * 16 + 1

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 0);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 12);    // relative to D533M: 6 * 16 / 8
                    CHECK(patternInfo.VecOffset[*siteItr][2] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][3] == 32);    // relative to D533M: 16 * 16 / 8

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][3] == "MTD_Pat2_RevDomains");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 60);  // D533M line
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 72);  // relative to D533M line: 60 + vecOff (12)
                    CHECK(patternInfo.SourceLine[*siteItr][2] == 78);  // D533M line
                    CHECK(patternInfo.SourceLine[*siteItr][3] == 92);  // relative to D533M line: 60 + vecOff (32)

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true); // D96 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == false);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat2_RevDomains) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat2_RevDomains) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "MTD_Pat2_RevDomains";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat2_RevDomains"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup_RevDomains");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2_RevDomains");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("MTD_Pat2_RevDomains", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 20);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 7, p2, 6, 1);
            DPRec1 -> SetPinFail(13, 'F');
            DPRec1 -> SetPinFail(15, 'F');
            UTLDigitalDlogSiteCache *DPRec2 = DPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(DPRec2 != NULL);
            DPRec2 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec2 -> SetPinFail(1, 'F');
            DPRec2 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 7, p2, 6, 8);
            MPRec1 -> SetPinFail(1, 'F');
            UTLDigitalDlogSiteCache *MPRec2 = MPCache -> GetSiteRecord(SITE_1, 1);
            CHECK(MPRec2 != NULL);
            MPRec2 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec2 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat2_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat2_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat2_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat2_D96CycleCount);
            if (D96cycleCount != MTD_Pat2_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat2_D96CycleCount << endl;
            }

            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4." << endl;

            CHECK(patternInfo.Burst == UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "MTD_Pat2_RevDomains");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternInfo.Count[*siteItr][0] == 7);
                    CHECK(patternInfo.Count[*siteItr][1] == 97);       // 6 * 16 + 1
                    CHECK(patternInfo.Count[*siteItr][2] == 147);
                    CHECK(patternInfo.Count[*siteItr][3] == 257);      // 16 * 16 + 1

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 0);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 12);    // relative to D533M: 6 * 16 / 8
                    CHECK(patternInfo.VecOffset[*siteItr][2] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][3] == 32);    // relative to D533M: 16 * 16 / 8

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][3] == "MTD_Pat2_RevDomains");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 60);  // D533M line
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 72);  // relative to D533M line: 60 + vecOff (12)
                    CHECK(patternInfo.SourceLine[*siteItr][2] == 78);  // D533M line
                    CHECK(patternInfo.SourceLine[*siteItr][3] == 92);  // relative to D533M line: 60 + vecOff (32)

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 4) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 1
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true); // D96 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == false);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 7
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][3][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat2_RevDomains) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Burst_Pat2_RevDomains_IgnoreCount) with datalog" << endl;
        cout << "-------------------------------" << endl;

        BurstName = "Burst_Pat2_RevDomains_IgnoreCount";
        resultM = DIGITAL.TestPattern(StringS("Burst_Pat2_RevDomains_IgnoreCount"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, MaxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester() == false) {
            UTL_BurstManager *bman = UTL_BurstManager::instance();
            UTL_PSBurstManager *psman = bman -> GetActivePatSetup();
            UTL::PatternSetup digsetup("DigSetup_RevDomains");
            CHECK(digsetup.Valid());
            UTL::Pattern p2("MTD_Pat2_RevDomains");
            CHECK(p2.Valid());
            UTLWFCompilerSupport wfcomp(digsetup.GetIdentifier());
            CHECK(wfcomp.Valid());
            UTLDigitalSlice dpslice(wfcomp.GetDomainId(D96DomainIdx), wfcomp.GetDataRatio(D96DomainIdx, 0));
            UTLDigitalSlice mpslice(wfcomp.GetDomainId(MP1DomainIdx), wfcomp.GetDataRatio(MP1DomainIdx, 0));
            UTLDigitalDlogCache *dlman = UTLDigitalDlogCache::instance();
            CHECK(dlman != NULL);
            psman -> Activate("Burst_Pat2_RevDomains_IgnoreCount", "DlogCache", 20, true, 0, DIGITAL_COLLECT_ALL_PINS, 4);
            UTLDigitalDlogSliceCache *DPCache = dlman -> GetDriverCache(GetD96HwType(), dpslice);
            CHECK(DPCache != NULL);
            DPCache -> Initialize();
            UTLDigitalDlogSliceCache *MPCache = dlman -> GetDriverCache(GetMP1HwType(), mpslice);
            CHECK(MPCache != NULL);
            MPCache -> Initialize();
            UTLDigitalDlogSiteCache *DPRec1 = DPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(DPRec1 != NULL);
            DPRec1 -> SetPatternInfo(false, 17, p2, 16, 1);
            DPRec1 -> SetPinFail(1, 'F');
            DPRec1 -> SetPinFail(3, 'F');
            UTLDigitalDlogSiteCache *MPRec1 = MPCache -> GetSiteRecord(SITE_1, 0);
            CHECK(MPRec1 != NULL);
            MPRec1 -> SetPatternInfo(false, 147, p2, 18, 8);
            MPRec1 -> SetPinFail(5, 'F');
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == Burst_Pat2_IgnoreCount_MP1CycleCount);
            if (MP1cycleCount != Burst_Pat2_IgnoreCount_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << Burst_Pat2_IgnoreCount_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == Burst_Pat2_IgnoreCount_D96CycleCount);
            if (D96cycleCount != Burst_Pat2_IgnoreCount_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << Burst_Pat2_IgnoreCount_D96CycleCount << endl;
            }

            // first error in MP1 and first error in D96 should be masked by the IgnoreCount = 128
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Burst_Pat2_RevDomains_IgnoreCount");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 2) {

                    CHECK(patternInfo.Count[*siteItr][0] == 147);
                    CHECK(patternInfo.Count[*siteItr][1] == 257);       // 16 * 16 + 1

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 32);    // relative to D533M: 16 * 16 / 8

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "MTD_Pat2_RevDomains");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "MTD_Pat2_RevDomains");

                    CHECK(patternInfo.SourceLine[*siteItr][0] == 78);  // D533M line
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 92);  // relative to D533M line: 60 + vecOff (32)

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                }
            }

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 2) {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                    // true is pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true); // D96 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true); // MP1 Outs : Cycle 10
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == false); // D96 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);

                    CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true); // MP1 Outs : Cycle 17
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Burst_Pat2_RevDomains_IgnoreCount) with datalog\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(MTD_Pat3_RevDomains), DSP Capture on D96" << endl;
        cout << "-------------------------------" << endl;


        PinML par_capt_pins ("D33M_OutPins");

        UnsignedS MaxWords = 4;
	DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

        DIGITAL.StartCapture ("ParCapt");

        BurstName = "MTD_Pat3_RevDomains";
        resultM = DIGITAL.TestPattern(StringS("MTD_Pat3_RevDomains"), true, UTL_VOID);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

	BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");

	if (TimeoutStatus.AnyEqual(true))
	{
	    cout << "capture didn't finish." << endl;
	}

	UnsignedM1D Capture;
	UnsignedM1D MySimCapture(MaxWords);
	MySimCapture.SetValue(0,0x2);
	MySimCapture.SetValue(1,0x1);
	MySimCapture.SetValue(2,0x80);
	MySimCapture.SetValue(3,0x40);


	DIGITAL.ReadCapture ("ParCapt", Capture, MySimCapture);

	UnsignedM WordCount;
	DIGITAL.ReadCaptureWordCount ("ParCapt", WordCount, MaxWords);
	CHECK(WordCount == MaxWords);
	for(int i = 0; i< MaxWords; i++) 
	{
	    //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
	    CHECK(Capture[i] == MySimCapture[i]);
	}

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(pins);
            CHECK(MP1cycleCount == MTD_Pat3_MP1CycleCount);
            if (MP1cycleCount != MTD_Pat3_MP1CycleCount) {
                cout << "Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount;
                cout << ".  Expected = " << MTD_Pat3_MP1CycleCount << endl;
            }
            int32 D96cycleCount = getD96CycleCount();
            CHECK(D96cycleCount == MTD_Pat3_D96CycleCount);
            if (D96cycleCount != MTD_Pat3_D96CycleCount) {
                cout << "Normal burst (TestPattern) D96 cycle count = " << D96cycleCount;
                cout << ".  Expected = " << MTD_Pat3_D96CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MTD_Pat3_RevDomains)\n"));

        if (IsOnTester()) {

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Burst_Pat2_RevDomains) by Cycles  " << endl;
            cout << "-------------------------------------" << endl;

            int startCycle = 1;
            int maxCycles = 1000;
            int expCycCnt[2] = { 2, 2 };
            int expDomCnt = 2;
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "Burst_Pat2_RevDomains", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == expDomCnt);
            CHECK(cycleData.DataWordSize.GetSize() == expDomCnt);
            CHECK(cycleData.CycleCount.GetSize() == expDomCnt);
            CHECK(cycleData.FailCycles.GetSize() == expDomCnt);
            CHECK(cycleData.DomainNames.GetSize() == expDomCnt);
            CHECK(cycleData.DataRatio.GetSize() == expDomCnt);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureFailCycles(Burst_Pat2_RevDomains) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(Burst_Pat2_RevDomains) by Cycles");
            }

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Burst_Pat2_RevDomains) by Pins  " << endl;
            cout << "-------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[0] = expCycCnt[1] = 2;                // MP is in second domain
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "Burst_Pat2_RevDomains", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == expDomCnt);
            CHECK(cycleData.DataWordSize.GetSize() == expDomCnt);
            CHECK(cycleData.CycleCount.GetSize() == expDomCnt);
            CHECK(cycleData.FailCycles.GetSize() == expDomCnt);
            CHECK(cycleData.DomainNames.GetSize() == expDomCnt);
            CHECK(cycleData.DataRatio.GetSize() == expDomCnt);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "CaptureFailCycles(Burst_Pat2_RevDomains) - Dumping Fail Data Packed by Pins:" << endl;
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(Burst_Pat2_RevDomains) by Pins");
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllDomainCycles(Burst_Pat2_RevDomains) by Cycles  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[D96DomainIdx] = Burst_Pat2_D96CycleCount - (startCycle - 1);
            expCycCnt[MP1DomainIdx] = Burst_Pat2_MP1CycleCount - (startCycle - 1);  // HELP - startCycle represents DPIN
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "Burst_Pat2_RevDomains", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
                }
            }
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureAllCycles(Burst_Pat2_RevDomains) - Dumping All Cycle Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(Burst_Pat2_RevDomains) by Cycles");
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllDomainCycles(Burst_Pat2_RevDomains) by Pins  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = 1000;
            expCycCnt[D96DomainIdx] = Burst_Pat2_D96CycleCount - (startCycle - 1);
            expCycCnt[MP1DomainIdx] = Burst_Pat2_MP1CycleCount - (startCycle - 1);  // HELP - startCycle represents DPIN
            expCycCnt[0] = maxCycles > expCycCnt[0] ? expCycCnt[0] : maxCycles;
            expCycCnt[1] = maxCycles > expCycCnt[1] ? expCycCnt[1] : maxCycles;
            int expNumWords[2];
            expNumWords[D96DomainIdx] = (Burst_Pat2_D96CycleCount + 31) / 32;
            expNumWords[MP1DomainIdx] = (Burst_Pat2_MP1CycleCount + 31) / 32;
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "Burst_Pat2_RevDomains", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                }
            }
            // DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterCapture")) {
                cout << "After CaptureAllCycles(Burst_Pat2_RevDomains) - Dumping All Cycle Data Packed by Pins:" << endl;
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(Burst_Pat2_RevDomains) by Pins");
            }
        }
    }
    cout << endl << "End of PHX MP1/D96 Reversed Domains Multiple Time Domain Burst Tests" << endl;
}

namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(PHX_MP1D96_ResourceReport1)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of PHX MP1/D96 Resource Report SOT Test 1" << endl << endl;
    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    CheckReport("DigSetup");
}

TEST(PHX_MP1D96_ResourceReport2)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of PHX MP1/D96 Resource Report SOT Test 2" << endl << endl;
    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup_RevDomains");
    CHECK(setupObjects.Valid());
    CheckReport("DigSetup_RevDomains");
}

