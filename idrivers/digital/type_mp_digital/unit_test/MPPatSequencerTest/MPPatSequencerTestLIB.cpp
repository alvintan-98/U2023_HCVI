////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MPPatSequencerTestLIB.cpp
//
// Description:
//      Hardware unit test for testing MPT Pattern Sequencer operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <unit_test/LtxUtso.h>

#include "burst_support/MP_PatHwAccess.h"

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
// #include "core/testerbus/resource/ResourceManager.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

using namespace LTXC;

static const bool checkPassFail = true;

// *****************************************************************************

static unsigned int hut_debug_code = 1;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; MPTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in MPTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in MPTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in MPTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in MPTestDataLog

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
bool onTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !onTester();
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

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

unsigned int getInstructionCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);           // read first segment only
    unsigned int cnt = MP_PatSeqHwAccess().getTotalCycleCount(reg) / 8;
    return cnt;
}

bool inKeepAlive(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);           // read first segment only
    bool inKAP = MP_PatSeqHwAccess().isSeqInKeepAlive(reg);
    return inKAP;
}

// ***************************************************************************** *************************
// Use an MP1 FPGA feature to measure the approximate MP1 Sequencer clock period.
// 'iPin' should represent a single pin (only the first pin will be used).
static double getMP1Period(utl_IPinML iPins, double simValue)
{
        char dlogMsg[128];
        int  readData, writeData;
        double seqPeriod;
        bool verbose = false;

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());
        const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        using namespace LTXC::PHX_MP1::SEG1::PAT;

        // Defines a window of time in which to allow the FPGA counter to count in
        // # of 100MHz clocks (10 nsec per tick).
        int count_window = 0x1FFF;  // count=8191 decimal (82us)

        // Get test mode
        // bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();
        bool simMode = !evc_RunTime::ConnectedToTester();

        for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
                int slot = sItr.getSlotId();
                Core::HWContext::ResourcePusher pushit(hwc, *sItr);
                reg.setResource(hwc.getResource());
                // Program the window open time
                const int regAddr = SEQ_CLK_CSR;
                writeData = SEQ_CLK_CSR_WINDOW_WE | (count_window<<1);
                reg.write(regAddr, writeData);
                if (verbose) {
                                snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
                                                                "0x%08X", slot, regAddr, writeData);
                                cout << dlogMsg << endl;
                }

                // Start to count the number of Sequencer CLK cycles
                writeData = SEQ_CLK_CSR_CNT_EN;
                reg.write(regAddr, writeData);
                if (verbose) {
                                snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
                                                                "0x%08X", slot, regAddr, writeData);
                                cout << dlogMsg << endl;
                }

                // Delay to allow counter to finish
                TIME.Wait(1000e-6);

                // Read the number of cycles counted in the open window
                readData = reg.read(regAddr);
                if (verbose) {
                                snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, read  = "
                                                                "0x%08X", slot, regAddr, readData);
                                cout << dlogMsg << endl;
                }

                // Measure the sequencer clk frequency
                if (simMode) {
                                seqPeriod = simValue;
                } else {
                                int count_readback = ((readData & SEQ_CLK_CSR_CNT_RB) >> 15) & 0x7FFF;
                                double windowTime = static_cast<double>(count_window) / 100.0;  // usec
                                seqPeriod = (windowTime * 1000.0) / static_cast<double>(count_readback);    //nsec
                                seqPeriod = seqPeriod / 1.0e+9;    // seconds

                                if (verbose) {
                                                snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: count_readback=0x%08X, "
                                                                                "windowTime=%fus, seqPeriod=%fns", slot,
                                                                                count_readback, windowTime, seqPeriod);
                                                cout << dlogMsg << endl;
                                }
                }
                cout << "Measured sequencer period for slot " << slot << " = "
                     << seqPeriod << " seconds." << endl;
        }  // for sItr

        // return the period for the last slot visited.
        return seqPeriod;
}

// ***************************************************************************** *************************

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
TEST(MPPatSequencerTestInit)
{
    // This must be the second test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    } // if (HUT_DEBUG_STRING != NULL)
}

// This should be the 3rd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    DisplayEvents("Dump PHX Hardware Events");
} // TEST (SetGlobalDebugEnvironment)

TEST(MPPatSequencerTest)
{
    cout << endl << endl << "Start of MP Pattern Sequencer tests" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        PinML testPins("PG_Port0Data+PG_Port1Data");
        PinML logPins("AllPortData");
        DIGITAL.SetTimeout(2);

        TMResultM resultM;

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	DIGITAL.SetCompareMode("AllPins", DIGITAL_CMP_MODE_MASK);			// TODO: remove
	DIGITAL.SetCompareMode("P1D4+P1D5+P1D6+P1D7+P1D8", DIGITAL_CMP_MODE_PATTERN);	// TODO: remove

        // PatternSetup pattern_setup = RunTime.GetActivePatternSetup();
        // if (pattern_setup.Valid())
            // pattern_setup.SetActivePins(testPins);

        // measure and report DDS period
        utl_IPinML iPins = UTL_GetInternalPinML(testPins);
        double actPeriod = getMP1Period(iPins, 0.0);
        printf("Actual Period: %g\n", actPeriod);

        if (RunTime.BreakpointActive("SkipToJmpKA")) goto JmpKA;
        if (RunTime.BreakpointActive("SkipToMultiPat")) goto MultiPat;
        if (RunTime.BreakpointActive("SkipToMultiPat3")) goto MultiPat3;

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst0 (whole pattern)" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst0"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst0\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst1 from Pat0_0 to Pat0_3" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 4;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst1\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst2 from Pat0_0 to Pat0_127" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 128;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst2\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst3 from Pat0_0 to Pat0_128" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 129;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst3\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst4 from Pat0_0 to Pat0_255" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst4"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst4\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst5 from Pat0_0 to Pat0_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst5"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 257;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst5\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst6 from Pat0_0 to Pat0_383" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst6"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst6\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst7 from Pat0_125 to Pat0_128" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst7"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 4;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst7\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst8 from Pat0_127 to Pat0_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst8"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 130;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst8\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst8_StopCount from Pat0_127 to Pat0_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst8_StopCount"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 5;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst8_StopCount\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst9 (whole pattern)" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("INC_Burst9"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 17;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst9\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst0 (whole pattern)" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst0"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384+6;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst0\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst1 from Pat0_RPT_0 to Pat0_RPT_3" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 4+1;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst1\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst2 from Pat0_RPT_0 to Pat0_RPT_127" << endl;
        cout << "--------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 128+2;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst2\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst3 from Pat0_RPT_0 to Pat0_RPT_128" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 129+3;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst3\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst4 from Pat0_RPT_0 to Pat0_RPT_255" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst4"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256+4;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst4\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst5 from Pat0_RPT_0 to Pat0_RPT_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst5"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 257+5;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst5\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst6 from Pat0_RPT_0 to Pat0_RPT_383" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst6"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384+6;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst6\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst7 from Pat0_RPT_125 to Pat0_RPT_128" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst7"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 2+2+2;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst7\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst8 from Pat0_RPT_127 to Pat0_RPT_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst8"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 130+4;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst8\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern RPT_Burst8_StopCount from Pat0_RPT_127 to Pat0_RPT_256" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("RPT_Burst8_StopCount"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 3;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After RPT_Burst8_StopCount\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern JMP_Burst1 from Pat0_JMP_0 to Pat0_JMP_383" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("JMP_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 9;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After JMP_Burst1\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern LOOP_Burst1 from Pat0_LOOP_0 to Pat0_LOOP_127" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("LOOP_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 128 + (3 * 3);
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After LOOP_Burst1\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern LOOP_Burst2 from Pat0_LOOP_128 to Pat0_LOOP_383" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("LOOP_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256 + (5 * 3);
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After LOOP_Burst2\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern Stop_Burst1 from Pat0_Misc_0 to Pat0_Misc_0" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Stop_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 1;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Stop_Burst1\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern Stop_Burst2 from Pat0_Misc_1 to Pat0_Misc_2" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Stop_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 2;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Stop_Burst2\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern Stop_Burst3 from Pat0_Misc_3 to Pat0_Misc_3" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Stop_Burst3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 1;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Stop_Burst3\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern Stop_Burst4 from Pat0_Misc_4 to Pat0_Misc_5" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Stop_Burst4"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 2;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After Stop_Burst4\n");

JmpKA:

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern JmpKA_Burst1 from Pat0_Misc_7 to Pat0_Misc_8" << endl;
        cout << "----------------------------------------------------"  << endl;

        DIGITAL.SetActiveKeepAlivePattern("PatKap");
        resultM = DIGITAL.TestPattern(StringS("JmpKA_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 2;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }

            bool inKAP = inKeepAlive(pins);
            CHECK(inKAP == true);
            if (!inKAP) {
                cout << "Expected burst to end in KeepAlive Pattern, but it did not!" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After JmpKA_Burst1\n");
        if (RunTime.BreakpointActive("AfterKap")) RunTime.Breakpoint("AfterKap", "After JmpKA_Burst1\n");

        cout << "----------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern JmpKA_Burst2 from Pat0_Misc_9 to Pat0_Misc_11" << endl;
        cout << "----------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("JmpKA_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 3;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }

            bool inKAP = inKeepAlive(pins);
            CHECK(inKAP == true);
            if (!inKAP) {
                cout << "Expected burst to end in KeepAlive Pattern, but it did not!" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After JmpKA_Burst2\n");
        if (RunTime.BreakpointActive("AfterKap")) RunTime.Breakpoint("AfterKap", "After JmpKA_Burst2\n");

        cout << "--------------------------------------------------"  << endl;
        cout << "  Executing Single Pattern INC_Burst2 from Pat0_0 to Pat0_127" << endl;
        cout << "--------------------------------------------------"  << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(StringS("INC_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 128;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }

            bool inKAP = inKeepAlive(pins);
            CHECK(inKAP == false);
            if (inKAP) {
                cout << "Expected burst to end in Idle State, but it did not!" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After INC_Burst2\n");
        if (RunTime.BreakpointActive("AfterKap")) RunTime.Breakpoint("AfterKap", "After INC_Burst2\n");

MultiPat:

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_FuncFail_Burst1" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_FuncFail_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_FAIL);
        // DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            // resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256 + 256;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_FuncFail_Burst1\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_FuncFail_Burst1\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_FuncFail_Burst2" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_FuncFail_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_FAIL);
        // DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            // resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256 + 256;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_FuncFail_Burst2\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_FuncFail_Burst2\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_FuncFail_Burst3" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_FuncFail_Burst3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_FAIL);
        // DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            // resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + 384;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_FuncFail_Burst3\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_FuncFail_Burst3\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst0a" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst0a"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256 + 256;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst0a\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst0a\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst0b" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst0b"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 256 + 256;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst0b\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst0b\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst1" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst1"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 10000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + 384;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst1\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst1\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst2" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst2"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 20000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + 384 + 384 + 384;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst2\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst2\n");

MultiPat3:

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst3a" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst3a"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 20000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + 384 + 6;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst3a\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst3\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst3b" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst3b"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 20000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + 384 + 6 + 384 + 384 + 6;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst3b\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst3\n");

        cout << "----------------------------------------"  << endl;
        cout << "  Executing Multi-Pattern MultiPat_Burst4" << endl;
        cout << "----------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MultiPat_Burst4"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 20000), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS, true);

        if (checkPassFail) {
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
        }

        if (onTester()) {
            int32 expectedInstrs = 384 + (384 + 6) + 9;
            int32 instrCount = getInstructionCount(pins);
            CHECK(instrCount == expectedInstrs);
            if (instrCount != expectedInstrs) {
                cout << "Instruction count = " << instrCount << ".  Expected = " << expectedInstrs << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", "After MultiPat_Burst4\n");
        if (RunTime.BreakpointActive("AfterMultiPat")) RunTime.Breakpoint("AfterMultiPat", "After MultiPat_Burst4\n");
    }
    cout << "End of MP Pattern Sequencer tests" << endl;
}
