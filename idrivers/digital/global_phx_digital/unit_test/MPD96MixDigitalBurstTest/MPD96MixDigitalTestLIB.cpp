////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPD96MixDigitalTestLIB.cpp
//
// Description:
//      Hardware unit test for testing mixed digital MP1 and D96 operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <API/DPS16.h>
#include <CInstrumentManager.h>

#include <unit_test/LtxUtso.h>
#include "MP1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"

// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; MixDigitalTestHUT.ut)
// BIT_16 = 0x00010000 - To enable DUMP_DATALOG_STRUCTS
// BIT_17 = 0x00020000 - To enable DUMP_CAPTURE_STRUCTS
// BIT_18 = 0x00040000 - To enable DUMP_UNISON_STRUCTS

// ---------------------------------------------------------------------------

namespace {
    unsigned int DUMP_DATALOG_STRUCTS = 0x00010000;
    unsigned int DUMP_CAPTURE_STRUCTS = 0x00020000;
    unsigned int DUMP_UNISON_STRUCTS  = 0x00040000;
    unsigned int RUN_DP_TESTS         = 0x00000001;
    unsigned int RUN_MP_TESTS         = 0x00000002;
    unsigned int RUN_Mix_TESTS        = 0x00000004;
    unsigned int RUN_Skip_TESTS       = 0x00000008;

    unsigned int hut_debug_code = 0;

    const int32 Burst_DPPatBurst1_CycleCount = 32;

    const int32 Burst_MPPatBurst1_CycleCount = 42*8;

    const int32 Burst_PatBurstCmpDrv1_DPCycleCount = (6+101+6+31*101+4); // 3248;
    const int32 Burst_PatBurstCmpDrv1_MPCycleCount = Burst_PatBurstCmpDrv1_DPCycleCount*8; // 25984
    const int32 Burst_PatBurstCmpDrv1_StopCount_80_DPCycleCount = 80/8;
    const int32 Burst_PatBurstCmpDrv1_StopCount_80_MPCycleCount = 80;
    const int32 Burst_PatBurstCmpDrv1_Modified_DPCycleCount = Burst_PatBurstCmpDrv1_DPCycleCount+200+31*100; // 6548
    const int32 Burst_PatBurstCmpDrv1_Modified_MPCycleCount = Burst_PatBurstCmpDrv1_Modified_DPCycleCount*8; // 52384
    const int32 Burst_PatBurstCmpDrv2_DPCycleCount = 70;
    const int32 Burst_PatBurstCmpDrv2_MPCycleCount = 70*8;

    const int32 Burst_PatBurstDrvCmp1_DPCycleCount = 87;
    const int32 Burst_PatBurstDrvCmp1_MPCycleCount = 87*8;
    const int32 Burst_PatBurstDrvCmp1_StopCount_160_DPCycleCount = 160/8;
    const int32 Burst_PatBurstDrvCmp1_StopCount_160_MPCycleCount = 160;
    const int32 Burst_PatBurstDrvCmp2_DPCycleCount = 152;
    const int32 Burst_PatBurstDrvCmp2_MPCycleCount = 152*8;

    const IntS  MaxFails = 50;
}

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------

static bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------

static int GetMP1HwType()
{
    static int mpHwType = -1;
    if (mpHwType < 0)
        mpHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1);
    return mpHwType;
}


//----------------------------------------------------------------------------

static int32 GetMP1CycleCount(const PinML& pins)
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

static int32 GetD96CycleCount()
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    int32 cycleCount = instrMgr->getTotalCycleCount();
    return cycleCount;
}

//----------------------------------------------------------------------------

static void DumpArrayOfIntS(const std::string prefix, const ArrayOfIntS& ArrayIntS)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int arrayints_size = ArrayIntS.GetSize();
    std::cout << prefix << "ArrayIntS.GetSize () = " << arrayints_size << ", Data = [ ";
    for (RArrayOfIntSIter iter = ArrayIntS.Begin(); !iter.End(); ++iter) {
        std::cout << *iter << ", ";
    }
    std::cout << "]" << std::endl;
}

//----------------------------------------------------------------------------

static void DumpStringM1D(const std::string prefix, const StringM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        StringS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (StringS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [" << std::endl;
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << prefix << "    [" << ii << "] = >>>>" << SiteData1D[ii] << "<<<<" << std::endl;
        } // for (int ii = 0; ...)
        std::cout << prefix << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpUnsignedM1D(const std::string prefix, const UnsignedM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        UnsignedS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (UnsignedS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [ ";
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << SiteData1D[ii] << ", ";
        } // for (int ii = 0; ...)
        std::cout << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpArrayOfUnsignedM1D(const std::string prefix, const ArrayOfUnsignedM1D& M1DArray)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int m1darray_size = M1DArray.GetSize();
    std::cout << prefix << "M1DArray.GetSize () = " << m1darray_size << std::endl;
    int index = 0;
    char index_buffer[32];
    for (RArrayOfUnsignedM1DIter iter = M1DArray.Begin(); !iter.End(); ++iter) {
        sprintf(index_buffer, "%d", index++);
        DumpUnsignedM1D(prefix + index_buffer, *iter);
    }
}

//----------------------------------------------------------------------------

static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternInfo:" << std::endl;
    std::cout << "        BurstName = "     << patternInfo.BurstName       << std::endl;
    std::cout << "        PatternBurst = "  << patternInfo.Burst.GetName() << std::endl;
    std::cout << "        PatternSetup = "  << patternInfo.Setup.GetName() << std::endl;
    std::cout << "        Result = "        << patternInfo.Result          << std::endl;
    std::cout << "        CollectMode = "   << patternInfo.Mode            << std::endl;
    std::cout << "        NumRecords = "    << patternInfo.NumRecords      << std::endl;
    std::cout << "        Count = "         << patternInfo.Count           << std::endl;
    DumpUnsignedM1D("            ", patternInfo.Count);
    std::cout << "        PatternObject = " << patternInfo.PatternObject   << std::endl;
    std::cout << "        VecOffset = "     << patternInfo.VecOffset       << std::endl;
    DumpUnsignedM1D("            ", patternInfo.VecOffset);
    std::cout << "        SourceFile = "    << patternInfo.SourceFile      << std::endl;
    std::cout << "        SourceLine = "    << patternInfo.SourceLine      << std::endl;
    DumpUnsignedM1D("            ", patternInfo.SourceLine);
    std::cout << "        ScanRegister = "  << patternInfo.ScanRegister    << std::endl;
    std::cout << "        ScanBit = "       << patternInfo.ScanBit         << std::endl;

    std::cout << "        DomainName = "    << patternInfo.DomainName      << std::endl;
    std::cout << "        DataRatio = "     << patternInfo.DataRatio       << std::endl;
    DumpArrayOfIntS("            ", patternInfo.DataRatio);
    std::cout << "        MTDCount = "      << patternInfo.MTDCount        << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDCount);
    std::cout << "        MTDVecOffset = "  << patternInfo.MTDVecOffset    << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDVecOffset);
    std::cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine   << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDSourceLine);
}

//----------------------------------------------------------------------------

static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternPinInfo:" << std::endl;
    std::cout << "        Pins = "             << pinInfo.Pins             << std::endl;
    std::cout << "        NumRecords = "       << pinInfo.NumRecords       << std::endl;
    std::cout << "        FailingPinsCount = " << pinInfo.FailingPinsCount << std::endl;
    DumpUnsignedM1D("            ", pinInfo.FailingPinsCount);
    std::cout << "        PinStatus = "        << pinInfo.PinStatus        << std::endl;
    std::cout << "        DatalogChar = "      << pinInfo.DatalogChar      << std::endl;
    DumpStringM1D("            ", pinInfo.DatalogChar);
}

//----------------------------------------------------------------------------

void DumpCaptureByPinNames(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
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
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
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

// ---------------------------------------------------------------------------

static StringS BurstName("");

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(BurstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHXTestBurstInit)
{
    // This must be the second test (to configure various debug bits/controls)
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "DUMP_DATALOG_STRUCTS", DUMP_DATALOG_STRUCTS },
            { "DUMP_CAPTURE_STRUCTS", DUMP_CAPTURE_STRUCTS },
            { "DUMP_UNISON_STRUCTS",  DUMP_UNISON_STRUCTS  },
            { "RUN_DP_TESTS",         RUN_DP_TESTS  },
            { "RUN_MP_TESTS",         RUN_MP_TESTS  },
            { "RUN_Mix_TESTS",        RUN_Mix_TESTS },
            { "RUN_Skip_TESTS",       RUN_Skip_TESTS }

        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // else part of if (HUT_DEBUG_STRING != NULL)
} // TEST(PHXTestBurstInit)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_DPTestGroup_Test)
{
    if ((hut_debug_code & RUN_DP_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 1) PHX - D96 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of (Test 1) PHX - D96 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML d96_pins("DP_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("DPTestGroup__0", "MaskTiming", "MaskLevels", "Levels0", "DPPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        std::cout << std::endl;
        std::cout << "    -----------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(DPPatBurst1)" << std::endl;
        std::cout << "    -----------------------------------" << std::endl;

        BurstName = "DPPatBurst1";
        resultM = DIGITAL.TestPattern(StringS("DPPatBurst1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_DPPatBurst1_CycleCount);
            if (D96cycleCount != Burst_DPPatBurst1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_DPPatBurst1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(DPPatBurst1)\n"));
        }

    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
    std::cout << std::endl << "End of PHX - D96 Burst Tests" << std::endl;
} // TEST(PHX_DPTestGroup_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

const size_t dp_num_words = 15;

const size_t dp_num_captures = 2;

const uint32_t dp_capture_expect_data[dp_num_captures][dp_num_words] =
{
   // Capture cname_DP_PinsB
   {
             //    PPPP PPPP
             //    BBBB BBBB
             //    0000 0000
             //    0123 4567
             //   
       0x80, //0  *1000 0000*  
       0x40, //1  *0100 0000*  
       0x20, //2  *0010 0000*  
       0x10, //3  *0001 0000*  
       0x08, //4  *0000 1000*  
       0x04, //5  *0000 0100* 
       0x02, //6  *0000 0010*  
       0x01, //7  *0000 0001*  
       0x02, //8  *0000 0010*  
       0x04, //9  *0000 0100*  
       0x08, //10 *0000 1000*  
       0x10, //11 *0001 0000*  
       0x20, //12 *0010 0000*  
       0x40, //13 *0100 0000*  
       0x80, //14 *1000 0000*  
   },
   // Capture cname_DP_PinsD
   {
             //    PPPP PPPP
             //    DDDD DDDD
             //    0000 0000
             //    0123 4567
             //   
       0x7f, //0  *0111 1111*  
       0xbf, //1  *1011 1111*  
       0xdf, //2  *1101 1111*  
       0xef, //3  *1110 1111*  
       0xf7, //4  *1111 0111*  
       0xfb, //5  *1111 1011* 
       0xfd, //6  *1111 1101*  
       0xfe, //7  *1111 1110*  
       0xfd, //8  *1111 1101*  
       0xfb, //9  *1111 1011*  
       0xf7, //10 *1111 0111*  
       0xef, //11 *1110 1111*  
       0xdf, //12 *1101 1111*  
       0xbf, //13 *1011 1111*  
       0x7f, //14 *0111 1111*  
   },
};

TEST(PHX_DPTestGroupDsp_Test)
{
    if ((hut_debug_code & RUN_DP_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 2) PHX - D96 Dsp Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Dsp Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML d96_pins("DP_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("DPTestGroupDsp__0", "MaskTiming", "MaskLevels", "Levels0", "DPPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        DIGITAL.ClearAllCaptures();
     
        const char* capturePins[dp_num_captures]  = { "DP_PinsB", "DP_PinsD" };
        const char* captureNames[dp_num_captures] = { "cname_DP_PinsB", "cname_DP_PinsD" };
        const char* captureRefs[dp_num_captures] =  { "cref_DP_PinsB", "cref_DP_PinsD"  };
        int captureWordCount[dp_num_captures] = {15, 15};

        for (size_t cap_idx = 0; cap_idx < dp_num_captures; cap_idx++)
        {
            DIGITAL.DefineParallelCapture(capturePins[cap_idx], captureNames[cap_idx], captureRefs[cap_idx], captureWordCount[cap_idx]);
        }

        DIGITAL.StartCapture(captureNames);

        std::cout << std::endl;
        std::cout << "    -------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(DPPatBurstDsp)" << std::endl;
        std::cout << "    -------------------------------------" << std::endl;

        BurstName = "DPPatBurstDsp";
        resultM = DIGITAL.TestPattern(StringS("DPPatBurstDsp"), false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_DPPatBurst1_CycleCount);
            if (D96cycleCount != Burst_DPPatBurst1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_DPPatBurst1_CycleCount << "." << std::endl;
            }
        }

        for (size_t cap_idx = 0; cap_idx < dp_num_captures; cap_idx++)
        {
            BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[cap_idx]);

            CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

            UnsignedM wordCount;
            UnsignedM simWordCount(captureWordCount[cap_idx]);
            DIGITAL.ReadCaptureWordCount(captureNames[cap_idx], wordCount, simWordCount);
            CHECK_EQUAL(captureWordCount[cap_idx], wordCount);

            UTL::UnsignedM1D resultData;
            UnsignedM1D simResultData(captureWordCount[cap_idx]);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
                {
                    simResultData[site_no][result_idx] =  dp_capture_expect_data[cap_idx][result_idx];;
                }
            }

            DIGITAL.ReadCapture(captureNames[cap_idx], resultData, simResultData);
            //resultData.Print();

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
                {
                    CHECK_EQUAL(dp_capture_expect_data[cap_idx][result_idx], resultData[site_no][result_idx]);

                    if (dp_capture_expect_data[cap_idx][result_idx] != resultData[site_no][result_idx])
                        std::cout << "    Capture_" << cap_idx << ", ResultData[SITE_" << site_no << "][" << result_idx << "] = 0x" 
                                  << std::hex << resultData[site_no][result_idx] << std::dec << ", Expected = 0x"
                                  << std::hex << dp_capture_expect_data[cap_idx][result_idx] << std::dec << std::endl;
                }
            }

        } // for cap_idx
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(DPPatBurstDsp)\n"));
        }
    }   // SetupEntryObject

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
    std::cout << std::endl << "End of PHX - D96 Dsp Tests" << std::endl;
} // TEST(PHX_DPTestGroupDsp_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_MPTestGroup_Test)
{
    if ((hut_debug_code & RUN_MP_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 3) PHX - MP1 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of (Test 3) PHX - MP1 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML mp1_pins("MPPort0+MPPort1+MPPort2+MPPort3");

    DIGITAL.Connect(mp1_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("MPTestGroup__0", "MaskTiming", "MaskLevels", "Levels0", "MPPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        std::cout << std::endl;
        std::cout << "    -----------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(MPPatBurst1)" << std::endl;
        std::cout << "    -----------------------------------" << std::endl;

        BurstName = "MPPatBurst1";
        resultM = DIGITAL.TestPattern(StringS("MPPatBurst1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_MPPatBurst1_CycleCount);
            if (MP1cycleCount != Burst_MPPatBurst1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_MPPatBurst1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MPPatBurst1)\n"));
        }

    }

    DIGITAL.Disconnect(mp1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
    std::cout << std::endl << "End of PHX - MP1 Burst Tests" << std::endl;
} // TEST(PHX_MPTestGroup_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

const size_t mp_num_words = 48;

const size_t mp_num_captures = 2;

const uint32_t mp_capture_expect_data[mp_num_captures][mp_num_words] =
{
   // Capture cname_MPPort1
   {
             //    PPPP PPPP
             //    1111 1111
             //    DDDD DDDD
             //    0123 4567
             //   
       0xFF, //0  *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //1    
       0xFF, //2    
       0xFF, //3    
       0xFF, //4    
       0xFF, //5   
       0xFF, //6    
       0xFF, //7    
       0x00, //8  *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //9    
       0x00, //10   
       0x00, //11   
       0x00, //12   
       0x00, //13  
       0x00, //14   
       0x00, //15   
       0x00, //16 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //17   
       0x00, //18   
       0x00, //19   
       0x00, //20  
       0x00, //21  
       0x00, //22   
       0x00, //23   
       0xFF, //24 *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //25   
       0xFF, //26   
       0xFF, //27   
       0xFF, //28   
       0xFF, //29  
       0xFF, //30   
       0xFF, //31   
       0x00, //32 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //33   
       0x00, //34   
       0x00, //35   
       0x00, //36  
       0x00, //37  
       0x00, //38   
       0x00, //39  
       0x55, //40 *01010100 10101011 01010100 10101011 01010100 10101011 01010100 10101011*  
       0xAA, //41   
       0x55, //42   
       0xAA, //43   
       0x55, //44  
       0xAA, //45  
       0x55, //46   
       0x55, //47   
   },
   // Capture cname_MPPort3
   {
             //    PPPP PPPP
             //    1111 1111
             //    DDDD DDDD
             //    0123 4567
             //   
       0xFF, //0  *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //1    
       0xFF, //2    
       0xFF, //3    
       0xFF, //4    
       0xFF, //5   
       0xFF, //6    
       0xFF, //7    
       0x00, //8  *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //9    
       0x00, //10   
       0x00, //11   
       0x00, //12   
       0x00, //13  
       0x00, //14   
       0x00, //15   
       0x00, //16 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //17   
       0x00, //18   
       0x00, //19   
       0x00, //20  
       0x00, //21  
       0x00, //22   
       0x00, //23   
       0xFF, //24 *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //25   
       0xFF, //26   
       0xFF, //27   
       0xFF, //28   
       0xFF, //29  
       0xFF, //30   
       0xFF, //31   
       0x00, //32 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //33   
       0x00, //34   
       0x00, //35   
       0x00, //36  
       0x00, //37  
       0x00, //38   
       0x00, //39  
       0x55, //40 *01010100 10101011 01010100 10101011 01010100 10101011 01010100 10101011*  
       0xAA, //41   
       0x55, //42   
       0xAA, //43   
       0x55, //44  
       0xAA, //45  
       0x55, //46   
       0x55, //47   
   },
};

TEST(PHX_MPTestGroupDsp_Test)
{
    if ((hut_debug_code & RUN_MP_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 4) PHX - MP1 Dsp Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of (Test 4) PHX - MP1 Dsp Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML mp1_pins("MPPort0+MPPort1+MPPort2+MPPort3");

    DIGITAL.Connect(mp1_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("MPTestGroupDsp__0", "MaskTiming", "MaskLevels", "Levels0", "MPPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        DIGITAL.ClearAllCaptures();
     
        const char* capturePins[mp_num_captures]  = { "MPPort1", "MPPort3" };
        const char* captureNames[mp_num_captures] = { "cname_MPPort1", "cname_MPPort3" };
        const char* captureRefs[mp_num_captures] =  { "cref_MPPort1", "cref_MPPort3"  };
        int captureWordCount[mp_num_captures] = {48, 48};

        for (size_t cap_idx = 0; cap_idx < mp_num_captures; cap_idx++)
        {
            DIGITAL.DefineParallelCapture(capturePins[cap_idx], captureNames[cap_idx], captureRefs[cap_idx], captureWordCount[cap_idx]);
        }

        DIGITAL.StartCapture(captureNames);


        std::cout << std::endl;
        std::cout << "    -----------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(MPPatBurstDsp)" << std::endl;
        std::cout << "    -----------------------------------" << std::endl;

        BurstName = "MPPatBurstDsp";
        resultM = DIGITAL.TestPattern(StringS("MPPatBurstDsp"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_MPPatBurst1_CycleCount);
            if (MP1cycleCount != Burst_MPPatBurst1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_MPPatBurst1_CycleCount << "." << std::endl;
            }
        }

        for (size_t cap_idx = 0; cap_idx < mp_num_captures; cap_idx++)
        {
            BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[cap_idx]);

            CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

            UnsignedM wordCount;
            UnsignedM simWordCount(captureWordCount[cap_idx]);
            DIGITAL.ReadCaptureWordCount(captureNames[cap_idx], wordCount, simWordCount);
            CHECK_EQUAL(captureWordCount[cap_idx], wordCount);

            UTL::UnsignedM1D resultData;
            UnsignedM1D simResultData(captureWordCount[cap_idx]);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
                {
                    simResultData[site_no][result_idx] =  mp_capture_expect_data[cap_idx][result_idx];;
                }
            }

            DIGITAL.ReadCapture(captureNames[cap_idx], resultData, simResultData);
            //resultData.Print();

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
                {
                    CHECK_EQUAL(mp_capture_expect_data[cap_idx][result_idx], resultData[site_no][result_idx]);

                    if (mp_capture_expect_data[cap_idx][result_idx] != resultData[site_no][result_idx])
                        std::cout << "    Capture_" << cap_idx << ", ResultData[SITE_" << site_no << "][" << result_idx << "] = 0x" 
                                  << std::hex << resultData[site_no][result_idx] << std::dec << ", Expected = 0x"
                                  << std::hex << mp_capture_expect_data[cap_idx][result_idx] << std::dec << std::endl;
                }
            }

        } // for cap_idx
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(MPPatBurstDsp)\n"));
        }
    } // if SetupEntryObject

    DIGITAL.Disconnect(mp1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();
    std::cout << std::endl << "End of PHX - MP1 Dsp Tests" << std::endl;
} // TEST(PHX_MPTestGroupDsp_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_MixDigital_TestGroupCmp_Test)
{
    if ((hut_debug_code & RUN_Mix_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 5) PHX D96/MP1 Mix Digital TestGroupCmp Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of (Test 5) PHX D96/MP1 Mix Digital TestGroupCmp Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML d96_pins("DP_AllPins");
    PinML mp1_pins("MPPort0+MPPort1+MPPort2+MPPort3");
    PinML logPins("DP_AllPins+MPPort0+MPPort2");
    const int D96DomainIdx = 0;
    const int MP1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "DP_AllPins";
    logPinsByDomain[MP1DomainIdx] = "MPPort0+MPPort2";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(mp1_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("TestGroupCmp__0", "MaskTiming", "MaskLevels", "Levels0", "MixPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStructArray cycleData;
        DigitalPatternStatusM status;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        std::cout << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstCmpDrv1)" << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv1";
        resultM = DIGITAL.TestPattern(StringS("PatBurstCmpDrv1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, Burst_PatBurstCmpDrv1_MPCycleCount);
        CHECK(cycleCount_from_API == Burst_PatBurstCmpDrv1_MPCycleCount);
        if (cycleCount_from_API != Burst_PatBurstCmpDrv1_MPCycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << Burst_PatBurstCmpDrv1_MPCycleCount << "." << std::endl;
        }

        UnsignedM cyclecount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cyclecount_inhibit, 0);
        CHECK_EQUAL(cyclecount_inhibit, 0);
        if (cyclecount_inhibit != 0) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cyclecount_inhibit 
                          << ".  Expected = " << 0 << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv1_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv1_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv1_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv1_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstCmpDrv1)\n"));
        }

        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstCmpDrv1_StopCount_80)" << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv1_StopCount_80";
        resultM = DIGITAL.TestPattern(StringS("PatBurstCmpDrv1_StopCount_80"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv1_StopCount_80_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv1_StopCount_80_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_StopCount_80_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv1_StopCount_80_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv1_StopCount_80_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_StopCount_80_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstCmpDrv1_StopCount_80)\n"));
        }

        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstCmpDrv2) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv2";
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(StringS("PatBurstCmpDrv2"), burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv2_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv2_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv2_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv2_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_DPCycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == "PatBurstCmpDrv2");
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 7);
            if (numPatInfoRecs != 7) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs << ".  Expected = 7." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 7);
                if (patternInfo.NumRecords[*siteItr] != 7) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 7." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == 7) {
                    int expPatternInfoCountArray[7]      = { 377, 378, 379, 380, 513, 536, 537 };
                    int expPatternInfoVecOffsetArray[7]  = {  47,  47,  47,  47,  64,  66,  67 };
                    int expPatternInfoSourceLineArray[7] = {  83,  83,  83,  83, 100, 102, 103 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == "Mix_PatCmpDrv2");
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
            CHECK(patternInfo.DataRatio.GetSize() == 2);
            if (patternInfo.DataRatio.GetSize() == 2) {
                CHECK(patternInfo.DataRatio[0] == 1);
                CHECK(patternInfo.DataRatio[1] == 8);
            }
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 7);
                if (patternInfo.NumRecords[*siteItr] != 7) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 7." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == 7) {
                    int expPatternPinInfoFailingPinsCount[7] = { 4, 5, 4, 3, 8, 1, 1 };
                    bool expPatternPinInfoPinStatus[7][64] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true, false, false, false, false, false, false, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 64; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstCmpDrv2) with datalog\n"));
        }

        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing StartPattern(PatBurstCmpDrv1), ReadPatternStatus(), WaitForPatternResult()" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv1";
        DIGITAL.StartPattern(StringS("PatBurstCmpDrv1"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv1_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv1_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv1_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv1_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(PatBurstCmpDrv1), ReadPatternStatus(), WaitForPatternResult()\n"));
        }

        std::cout << std::endl;
        std::cout << "    ------------------------------------------" << std::endl;
        std::cout << "    Performing ExecutePattern(PatBurstCmpDrv2)" << std::endl;
        std::cout << "    ------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv2";
        DIGITAL.ExecutePattern(StringS("PatBurstCmpDrv2"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv2_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv2_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv2_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv2_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(PatBurstCmpDrv2)\n"));
        }

        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing ModifyLoopCounter(), ModifyRepeatCounter(), WaitForPattern()" << std::endl;
        std::cout << "    -----------------------------------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv1";
        DIGITAL.ModifyRepeatCounter("Mix_PatCmpDrv1.RPT_LABEL", 301); 
        DIGITAL.ModifyLoopCounter("Mix_PatCmpDrv1.LOOP_LABEL", 201);
        DIGITAL.StartPattern(StringS("PatBurstCmpDrv1"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv1_Modified_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv1_Modified_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_Modified_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv1_Modified_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv1_Modified_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_Modified_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After ModifyLoopCounter(201), ModifyRepeatCounter(301), WaitForPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()" << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

        DIGITAL.ModifyRepeatCounter("Mix_PatCmpDrv1.RPT_LABEL", 101); 
        DIGITAL.ModifyLoopCounter("Mix_PatCmpDrv1.LOOP_LABEL", 101);
        DIGITAL.StartPattern(StringS("PatBurstCmpDrv1"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv1_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv1_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv1_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv1_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv1_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    -------------------------" << std::endl;
        std::cout << "    Performing AbortPattern()" << std::endl;
        std::cout << "    -------------------------" << std::endl;

        DIGITAL.StartPattern(StringS("PatBurstCmpDrv3_CpuLoop"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("Before AbortPattern() - In CPU Loop\n"));
        }
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After AbortPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstCmpDrv2) with datalog, ignore count" << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;

        BurstName = "PatBurstCmpDrv2";
        DigitalBurstModes burst_modes_wic(480 /* DR8=480, DR1=480/8=60 */, DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(StringS("PatBurstCmpDrv2"), burst_modes_wic, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstCmpDrv2_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstCmpDrv2_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstCmpDrv2_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstCmpDrv2_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstCmpDrv2_DPCycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == "PatBurstCmpDrv2");
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 3);
            if (numPatInfoRecs != 3) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs << ".  Expected = 3." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 3);
                if (patternInfo.NumRecords[*siteItr] != 3) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 7." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == 3) {
                    int expPatternInfoCountArray[3]      = { 513, 536, 537 };
                    int expPatternInfoVecOffsetArray[3]  = {  64,  66,  67 };
                    int expPatternInfoSourceLineArray[3] = { 100, 102, 103 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == "Mix_PatCmpDrv2");
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
            CHECK(patternInfo.DataRatio.GetSize() == 2);
            if (patternInfo.DataRatio.GetSize() == 2) {
                CHECK(patternInfo.DataRatio[0] == 1);
                CHECK(patternInfo.DataRatio[1] == 8);
            }
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 3);
                if (patternInfo.NumRecords[*siteItr] != 3) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 3." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == 3) {
                    int expPatternPinInfoFailingPinsCount[3] = { 8, 1, 1 };
                    bool expPatternPinInfoPinStatus[3][64] = {
                        { true,  true,  true,  true,  true,  true,  true,  true, false, false, false, false, false, false, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 64; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstCmpDrv2) with datalog, ignore count\n"));
        }

        if (IsOnTester()) {

            {
                std::cout << std::endl;
                std::cout << "    -------------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureDomainFailCycles(PatBurstCmpDrv2) by Cycles" << std::endl;
                std::cout << "    -------------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { 2, 6 };
                int expCycCnt[/* numSlices */ 2][6] = {{ 48, 65 }, { 377, 378, 379, 380, 536, 537 }};
                cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "PatBurstCmpDrv2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                        if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                            for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                                CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                            }
                        }
                    }
                }
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(PatBurstCmpDrv2) by Cycles");
            }

            {
                std::cout << std::endl;
                std::cout << "    -----------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureDomainFailCycles(PatBurstCmpDrv2) by Pins" << std::endl;
                std::cout << "    -----------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { 2, 6 };
                int expCycCnt[/* numSlices */ 2][6] = {{ 48, 65 }, { 377, 378, 379, 380, 536, 537 }};
                cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "PatBurstCmpDrv2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                        if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                            for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                                CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                            }
                        }
                    }
                }
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(PatBurstCmpDrv2) by Pins");
            }

            {
                std::cout << std::endl;
                std::cout << "    ------------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureAllDomainCycles(PatBurstCmpDrv2) by Cycles" << std::endl;
                std::cout << "    ------------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { Burst_PatBurstCmpDrv2_DPCycleCount, Burst_PatBurstCmpDrv2_MPCycleCount };
                cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "PatBurstCmpDrv2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    }
                }
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(PatBurstCmpDrv2) by Cycles");
            }

            {
                std::cout << std::endl;
                std::cout << "    ----------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureAllDomainCycles(PatBurstCmpDrv2) by Pins" << std::endl;
                std::cout << "    ----------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { Burst_PatBurstCmpDrv2_DPCycleCount, Burst_PatBurstCmpDrv2_MPCycleCount };
                int expNumWords[2] = { ((Burst_PatBurstCmpDrv2_DPCycleCount + 31) / 32), ((Burst_PatBurstCmpDrv2_MPCycleCount + 31) / 32) };
                cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "PatBurstCmpDrv2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
                CHECK(cycleData.Data.GetSize() == numSlices);
                CHECK(cycleData.DataWordSize.GetSize() == numSlices);
                CHECK(cycleData.CycleCount.GetSize() == numSlices);
                CHECK(cycleData.FailCycles.GetSize() == numSlices);
                CHECK(cycleData.DomainNames.GetSize() == numSlices);
                CHECK(cycleData.DataRatio.GetSize() == numSlices);
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    }
                }
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(PatBurstCmpDrv2) by Pins");
            }
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(mp1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/MP1 Mix Digital TestGroupCmp Burst Tests" << std::endl;
} // TEST(PHX_MixDigital_TestGroupCmp_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_MixDigital_TestGroupDrv_Test)
{
    if ((hut_debug_code & RUN_Mix_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 6) PHX D96/MP1 Mix Digital TestGroupDrv Burst Tests" << std::endl;
        return;
    }    

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML d96_pins("DP_AllPins");
    PinML mp1_pins("MPPort0+MPPort1+MPPort2+MPPort3");
    PinML logPins("MPPort1+MPPort3+DP_AllPins");
    const int D96DomainIdx = 0;
    const int MP1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "DP_AllPins";
    logPinsByDomain[MP1DomainIdx] = "MPPort1+MPPort3";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(mp1_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("TestGroupDrv__0", "MaskTiming", "MaskLevels", "Levels0", "MixPatSetup2");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStructArray cycleData;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        std::cout << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstDrvCmp1)" << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;

        BurstName = "PatBurstDrvCmp1";
        resultM = DIGITAL.TestPattern(StringS("PatBurstDrvCmp1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstDrvCmp1_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstDrvCmp1_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp1_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstDrvCmp1_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstDrvCmp1_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp1_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstDrvCmp1)\n"));
        }

        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstDrvCmp1_StopCount_160)" << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;

        BurstName = "PatBurstDrvCmp1_StopCount_160";
        resultM = DIGITAL.TestPattern(StringS("PatBurstDrvCmp1_StopCount_160"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstDrvCmp1_StopCount_160_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstDrvCmp1_StopCount_160_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp1_StopCount_160_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstDrvCmp1_StopCount_160_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstDrvCmp1_StopCount_160_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp1_StopCount_160_DPCycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstDrvCmp1_StopCount_160)\n"));
        }

        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstDrvCmp2) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;

        BurstName = "PatBurstDrvCmp2";
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(StringS("PatBurstDrvCmp2"), burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstDrvCmp2_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstDrvCmp2_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp2_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstDrvCmp2_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstDrvCmp2_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp2_DPCycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == "PatBurstDrvCmp2");
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 20);
            if (numPatInfoRecs != 20) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs << ".  Expected = 20." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 20);
                if (patternInfo.NumRecords[*siteItr] != 20) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 20." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == 20) {
                    int expPatternInfoCountArray[20]      = { 17, 25, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 1145, 1152 };
                    int expPatternInfoVecOffsetArray[20]  = {  2,  2,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,  141,  141 };
                    int expPatternInfoSourceLineArray[20] = { 38, 38,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  49,  177,  177 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == "Mix_PatDrvCmp2");
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
            CHECK(patternInfo.DataRatio.GetSize() == 2);
            if (patternInfo.DataRatio.GetSize() == 2) {
                CHECK(patternInfo.DataRatio[0] == 1);
                CHECK(patternInfo.DataRatio[1] == 8);
            }
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 20);
                if (patternInfo.NumRecords[*siteItr] != 20) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 20." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == 20) {
                    int expPatternPinInfoFailingPinsCount[20] = { 4, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3 };
                    bool expPatternPinInfoPinStatus[20][64] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 64; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstDrvCmp2) with datalog\n"));
        }

        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstDrvCmp2) with datalog, ignore count" << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;

        BurstName = "PatBurstDrvCmp2";
        DigitalBurstModes burst_modes_wic(480 /* DR8=480, DR1=480/8=60 */, DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(StringS("PatBurstDrvCmp2"), burst_modes_wic, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 MP1cycleCount = GetMP1CycleCount(mp1_pins);
            CHECK(MP1cycleCount == Burst_PatBurstDrvCmp2_MPCycleCount);
            if (MP1cycleCount != Burst_PatBurstDrvCmp2_MPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 cycle count = " << MP1cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp2_MPCycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == Burst_PatBurstDrvCmp2_DPCycleCount);
            if (D96cycleCount != Burst_PatBurstDrvCmp2_DPCycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << Burst_PatBurstDrvCmp2_DPCycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == "PatBurstDrvCmp2");
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs << ".  Expected = 2." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 2." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == 2) {
                    int expPatternInfoCountArray[2]      = { 1145, 1152 };
                    int expPatternInfoVecOffsetArray[2]  = {  141,  141 };
                    int expPatternInfoSourceLineArray[2] = {  177,  177 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == "Mix_PatDrvCmp2");
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
            CHECK(patternInfo.DataRatio.GetSize() == 2);
            if (patternInfo.DataRatio.GetSize() == 2) {
                CHECK(patternInfo.DataRatio[0] == 1);
                CHECK(patternInfo.DataRatio[1] == 8);
            }
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = 2." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == 2) {
                    int expPatternPinInfoFailingPinsCount[2] = { 3, 3 };
                    bool expPatternPinInfoPinStatus[2][64] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true },
                        { true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false, false,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true,  true, false,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < 64; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) {
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(PatBurstDrvCmp2) with datalog, ignore count\n"));
        }

        if (IsOnTester()) {

            {
                std::cout << std::endl;
                std::cout << "    -------------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureDomainFailCycles(PatBurstDrvCmp2) by Cycles" << std::endl;
                std::cout << "    -------------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { 3, 18 };
                int expCycCnt[/* numSlices */ 2][18] = {{ 3, 4, 144 }, { 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 1145, 1152 }};
                cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "PatBurstDrvCmp2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                        if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                            for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                                CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                            }
                        }
                    }
                }
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(PatBurstDrvCmp2) by Cycles");
            }

            {
                std::cout << std::endl;
                std::cout << "    -----------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureDomainFailCycles(PatBurstDrvCmp2) by Pins" << std::endl;
                std::cout << "    -----------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { 3, 18 };
                int expCycCnt[/* numSlices */ 2][18] = {{ 3, 4, 144 }, { 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 1145, 1152 }};
                cycleData = DIGITAL.CaptureDomainFailCycles(logPins, "PatBurstDrvCmp2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                        if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                            for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                                CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                            }
                        }
                    }
                }
                DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureFailCycles(PatBurstDrvCmp2) by Pins");
            }

            {
                std::cout << std::endl;
                std::cout << "    ------------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureAllDomainCycles(PatBurstDrvCmp2) by Cycles" << std::endl;
                std::cout << "    ------------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { maxCycles/8, maxCycles };
                cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "PatBurstDrvCmp2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
                CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
                CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
                CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
                CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]);
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    }
                }
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(PatBurstDrvCmp2) by Cycles");
            }

            {
                std::cout << std::endl;
                std::cout << "    ----------------------------------------------------------" << std::endl;
                std::cout << "    Performing CaptureAllDomainCycles(PatBurstDrvCmp2) by Pins" << std::endl;
                std::cout << "    ----------------------------------------------------------" << std::endl;

                int startCycle = 1;
                int maxCycles = 1000;
                int numSlices = 2;
                int expNumCycCnt[/* numSlices */ 2] = { maxCycles/8, maxCycles };
                int expNumWords[2] = { ((maxCycles/8 + 31) / 32), ((maxCycles + 31) / 32) };
                cycleData = DIGITAL.CaptureAllDomainCycles(logPins, "PatBurstDrvCmp2", 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
                CHECK(cycleData.Data.GetSize() == numSlices);
                CHECK(cycleData.DataWordSize.GetSize() == numSlices);
                CHECK(cycleData.CycleCount.GetSize() == numSlices);
                CHECK(cycleData.FailCycles.GetSize() == numSlices);
                CHECK(cycleData.DomainNames.GetSize() == numSlices);
                CHECK(cycleData.DataRatio.GetSize() == numSlices);
                if (cycleData.DataRatio.GetSize() == numSlices) {
                    CHECK(cycleData.DataRatio[0] == 1);
                    CHECK(cycleData.DataRatio[1] == 8);
                }
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                        CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                        CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    }
                }
                DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
                if (RunTime.BreakpointActive("AfterCapture"))
                    RunTime.Breakpoint("AfterCapture", "After CaptureAllCycles(PatBurstDrvCmp2) by Pins");
            }
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(mp1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX MP1/D96 Mix Digital TestGroupDrv Burst Tests" << std::endl;
} // TEST(PHX_MixDigital_TestGroupDrv_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

const size_t num_words = 64;

const size_t num_captures = 2;

const uint32_t capture_expect_data[num_captures][num_words*8] =
{
   // Capture cname_DP_PinsB
   {
             //    PPPP PPPP
             //    AAAA AAAA
             //    0000 0000
             //    0123 4567
             //   
       0x0A, //0  *0000 1010*  
       0xFF, //1  *1111 1111*  
       0x00, //2  *0000 0000*  
       0xFF, //3  *1111 1111*  
       0x57, //4  *0101 0111*  
       0x03, //5  *0000 0011* 
       0xFF, //6  *1111 1111*  
       0x08, //7  *0000 1000*  
          0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
   },

   // Capture cname_MPPort1
   {
             //    PPPP PPPP
             //    1111 1111
             //    DDDD DDDD
             //    0123 4567
             //   
       0xAB, //0  *11111111 00000000 11111111 00000000 11111111 00000000 11111111 11111111*  
       0xAB, //1    
       0xAB, //2    
       0xAB, //3    
       0xAB, //4    
       0xAB, //5   
       0xAB, //6    
       0xAB, //7    
       0x10, //8  *00000000 00000000 00000000 11110000 00000000 00000000 00000000 00000000*  
       0x10, //9    
       0x10, //10   
       0x10, //11   
       0x00, //12   
       0x00, //13  
       0x00, //14   
       0x00, //15  
       0x80, //16 *10000001 00100000 00011001 00000000 00000000 01111110 00000000 00000000*
       0x04, //17   
       0x44, //18   
       0x24, //19   
       0x24, //20  
       0x04, //21  
       0x04, //22  
       0xA0, //23   
       0xFF, //24 *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //25   
       0xFF, //26   
       0xFF, //27   
       0xFF, //28   
       0xFF, //29  
       0xFF, //30   
       0xFF, //31   
       0x55, //32 *01010100 10101011 01010101 10101011 01010100 10101011 01010100 10101011*
       0xAA, //33   
       0x55, //34   
       0xAA, //35   
       0x55, //36  
       0xAA, //37  
       0x55, //38   
       0x75, //39  
       0x00, //40 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //41   
       0x00, //42   
       0x00, //43   
       0x00, //44  
       0x00, //45  
       0x00, //46   
       0x00, //47
       0xFF, //48 *11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*  
       0xFF, //49   
       0xFF, //50   
       0xFF, //51   
       0xFF, //52   
       0xFF, //53  
       0xFF, //54   
       0xFF, //55
       0x00, //56 *00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*  
       0x00, //57   
       0x00, //58   
       0x00, //59   
       0x00, //60  
       0x00, //61  
       0x00, //62   
       0x00  //63   
   }
};

TEST(PHX_MixDigital_TestGroupDsp_Test)
{
    if ((hut_debug_code & RUN_Mix_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 7) PHX D96/MP1 Mix Digital Dsp Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of (Test 7) PHX D96/MP1 Mix Digital Dsp Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    PinML d96_pins("DP_AllPins");
    PinML mp1_pins("MPPort0+MPPort1+MPPort2+MPPort3");
    PinML logPins("DP_AllPins+MPPort0+MPPort2");
    const int D96DomainIdx = 0;
    const int MP1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "DP_AllPins";
    logPinsByDomain[MP1DomainIdx] = "MPPort0+MPPort2";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(mp1_pins, DIGITAL_DCL_TO_DUT);

    UnitTestSetupObjects setupObjects("TestGroupDsp__0", "MaskTiming", "MaskLevels", "Levels0", "MixPatSetup1");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        TMResultM resultM;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStructArray cycleData;
        DigitalPatternStatusM status;

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        DIGITAL.ClearAllCaptures();
        
        const char* capturePins[num_captures]  = { "DP_PinsB", "MPPort0" };
        const char* captureNames[num_captures] = { "cname_DP", "cname_MP" };
        const char* captureRefs[num_captures] =  { "cref_DP", "cref_MP"  };
        int captureWordCount[num_captures] = {8, 64};

        for (size_t cap_idx = 0; cap_idx < num_captures; cap_idx++)
        {
            DIGITAL.DefineParallelCapture(capturePins[cap_idx], captureNames[cap_idx], captureRefs[cap_idx], captureWordCount[cap_idx]);
        }

        DIGITAL.StartCapture(captureNames);

        std::cout << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;
        std::cout << "    Performing TestPattern(PatBurstDsp)" << std::endl;
        std::cout << "    ---------------------------------------" << std::endl;

        resultM = DIGITAL.TestPattern(StringS("PatBurstDsp"), false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        for (size_t cap_idx = 0; cap_idx < num_captures; cap_idx++)
        {
            BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[cap_idx]);

            CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

            UnsignedM wordCount;
            UnsignedM simWordCount(captureWordCount[cap_idx]);
            DIGITAL.ReadCaptureWordCount(captureNames[cap_idx], wordCount, simWordCount);
            CHECK_EQUAL(captureWordCount[cap_idx], wordCount);

            UTL::UnsignedM1D resultData;
            UnsignedM1D simResultData(captureWordCount[cap_idx]);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
                {
                    simResultData[site_no][result_idx] =  capture_expect_data[cap_idx][result_idx];;
                }
            }

            DIGITAL.ReadCapture(captureNames[cap_idx], resultData, simResultData);
            //resultData.Print();

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                UTL::SITE site_no = *siteItr;

                for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
                {
                    CHECK_EQUAL(capture_expect_data[cap_idx][result_idx], resultData[site_no][result_idx]);

                    if (capture_expect_data[cap_idx][result_idx] != resultData[site_no][result_idx]) {
                        std::cout << "    Capture_" << cap_idx << ", ResultData[SITE_" << site_no << "][" << result_idx << "] = 0x" 
                                  << std::hex << resultData[site_no][result_idx] << std::dec << ", Expected = 0x"
                                  << std::hex << capture_expect_data[cap_idx][result_idx] << std::dec << std::endl;
                    }
                }
            }

        } // for cap_idx

        if (RunTime.BreakpointActive("AfterDsp")) {
            RunTime.Breakpoint("AfterDsp", StringS("After TestPattern(PatBurstDsp)\n"));
        }

    }
} // TEST(PHX_MixDigital_TestGroupDsp_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

