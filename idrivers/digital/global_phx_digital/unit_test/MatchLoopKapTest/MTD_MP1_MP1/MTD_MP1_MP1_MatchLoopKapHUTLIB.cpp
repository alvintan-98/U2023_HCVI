////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MTD_MP1_MP1_MatchLoopKapHUTLIB.cpp
//
// Description:
//      Hardware unit test for testing Match, Loop, Kap.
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
#include "config/phx_gx1/GX1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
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
    unsigned int DUMP_DATALOG_STRUCTS  = 0x00010000;
    unsigned int DUMP_CAPTURE_STRUCTS  = 0x00020000;
    unsigned int DUMP_UNISON_STRUCTS   = 0x00040000;

// ---------------------------------------------------------------------------
    unsigned int RUN_Connect_TESTS     = 0x00000001;
// ---------------------------------------------------------------------------
    unsigned int RUN_Func_STD_TESTS    = 0x80000000;
    unsigned int RUN_Kap_STD_TESTS     = 0x40000000;
// ---------------------------------------------------------------------------
    unsigned int RUN_Func_MTD_SamePeriod_TESTS  = 0x08000000;
    unsigned int RUN_Kap_MTD_SamePeriod_TESTS   = 0x04000000;
// ---------------------------------------------------------------------------
    unsigned int RUN_Func_MTD_NoRepDec_TESTS    = 0x00800000;
    unsigned int RUN_Kap_MTD_NoRepDec_TESTS     = 0x00400000;
// ---------------------------------------------------------------------------

    // MTD tests with Domain1 in Rep/Dec 2 and Domain2 in Rep/Dec 1
    unsigned int RUN_Func_TESTS        = 0x00000002;
    unsigned int RUN_Dsp_TESTS         = 0x00000004;
    unsigned int RUN_Flag_TESTS        = 0x00000008;
    unsigned int RUN_Cpu_TESTS         = 0x00000010;
    unsigned int RUN_Match_CLoop_TESTS = 0x00000020;
    unsigned int RUN_Match_Jmp_TESTS   = 0x00000040;
    unsigned int RUN_Kap_TESTS         = 0x00000080;
    unsigned int RUN_Skip_TESTS        = 0x00000100;
    unsigned int RUN_Shmoo_TESTS       = 0x00000200;

    unsigned int hut_debug_code = 0;
    int numRuns = 3;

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

static int32 GetMP1InhibitCycleCount(const PinML& pins)
{
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(utl_HWAttr(GetMP1HwType()));
    const LTXC::Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    int32 cycleCount = (reg.read(LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCA) - reg.read(LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB)) * 8;
    return cycleCount;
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

static void DisplayCompareState (const char* DebugString, PinM Pin, DigitalCmpStateM cmpState)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << DebugString << "------- Pin: " << Pin.GetName() << " = " << cmpState << std::endl;
}

// ---------------------------------------------------------------------------

static void DisplayCompareState (const char* DebugString, PinML Pins, DigitalCmpStateM1D cmpState)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << DebugString << "------- Pins: " << Pins << std::endl;
    for (int ii = 0; ii < Pins.GetNumPins(); ++ii) {
        std::cout << "------- Pin[" << ii << "] (" << Pins[ii].GetName() << ") = " << cmpState[ii] << std::endl;
    }
}

// ---------------------------------------------------------------------------

static void DisplayDriveState (const char* DebugString, PinM Pin, DigitalDrvStateM drvState)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << DebugString << "------- Pin: " << Pin.GetName() << " = " << drvState << std::endl;
}

// ---------------------------------------------------------------------------

static void DisplayDriveState (const char* DebugString, PinML Pins, DigitalDrvStateM1D drvState)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << DebugString << "------- Pins: " << Pins << std::endl;
    for (int ii = 0; ii < Pins.GetNumPins(); ++ii) {
        std::cout << "------- Pin[" << ii << "] (" << Pins[ii].GetName() << ") = " << drvState[ii] << std::endl;
    }
}

//----------------------------------------------------------------------------

static void ConnectivityTest(StringS drivePins, StringS comparePins, StringS testNumber, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    std::cout << (const char*)testNumber << ": DrivePins = " << drivePins << ", ConnectedPins = " << comparePins << std::endl;

    int numPins;

    PinML temp1_pins(drivePins);
    numPins = temp1_pins.GetNumPins();
    PinML drv_pins;
    for (int pin = 0; pin < numPins; pin++) {
        if (temp1_pins[pin].GetSlotChannel() != -1) {
            drv_pins += temp1_pins[pin];
        }
    }

    PinML temp2_pins(comparePins);
    numPins = temp2_pins.GetNumPins();
    PinML cmp_pins;
    for (int pin = 0; pin < numPins; pin++) {
        if (temp2_pins[pin].GetSlotChannel() != -1) {
            cmp_pins += temp2_pins[pin];
        }
    }

    DigitalDrvStateM1D drv_drvState;
    DigitalDrvStateM1D cmp_drvState;
    DigitalCmpStateM1D cmp_cmpState;
    DigitalDrvStateM drv_pin_drvState;
    DigitalCmpStateM cmp_pin_cmpState;
    DigitalDrvStateM drvStateLow(DIGITAL_DRV_STATE_LOW), drvStateHigh(DIGITAL_DRV_STATE_HIGH);
    DigitalCmpStateM cmpStateLow(DIGITAL_CMP_STATE_LOW), cmpStateHigh(DIGITAL_CMP_STATE_HIGH);

    char buffer[128];
    sprintf(buffer, "%s", "\0");
    std::cout << "Step " << (const char*)testNumber << ".1: initialize " << drivePins << " to LD_MODE_VTT, DRV_MODE_OFF --" << std::endl;
    DIGITAL.SetLoadMode(drv_pins, DIGITAL_LD_MODE_VTT);
    DIGITAL.SetDriveMode(drv_pins, DIGITAL_DRV_MODE_OFF);
    std::cout << "Step " << (const char*)testNumber << ".2: check " << drivePins << " for DRV_STATE_OFF --" << std::endl;
    drv_drvState = DIGITAL.GetDriveState(drv_pins);
    DisplayDriveState(buffer, drv_pins, drv_drvState);
    if (IsOnTester()) {
        CHECK((drv_drvState.Equal(DIGITAL_DRV_STATE_OFF)) == true);
    }

    std::cout << "Step " << (const char*)testNumber << ".3: initialize " << comparePins << " to LD_MODE_VTT, DRV_MODE_OFF --" << std::endl;
    DIGITAL.SetLoadMode(cmp_pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(cmp_pins, DIGITAL_DRV_MODE_OFF);
    std::cout << "Step " << (const char*)testNumber << ".4: check " << comparePins << " for DRV_STATE_OFF --" << std::endl;
    cmp_drvState = DIGITAL.GetDriveState(cmp_pins);
    DisplayDriveState(buffer, cmp_pins, cmp_drvState);
    if (IsOnTester()) {
        CHECK((cmp_drvState.Equal(DIGITAL_DRV_STATE_OFF)) == true);
    }

    std::cout << "Step " << (const char*)testNumber << ".5: set " << drivePins << " to DRV_MODE_LOW --" << std::endl;
    DIGITAL.SetDriveMode(drv_pins, DIGITAL_DRV_MODE_LOW);
    std::cout << "Step " << (const char*)testNumber << ".6: check " << drivePins << " for DRV_STATE_LOW --" << std::endl;
    drv_drvState = DIGITAL.GetDriveState(drv_pins);
    DisplayDriveState(buffer, drv_pins, drv_drvState);
    if (IsOnTester()) {
        CHECK((drv_drvState.Equal(DIGITAL_DRV_STATE_LOW)) == true);
    }

    std::cout << "Step " << (const char*)testNumber << ".7: check " << comparePins << " for CMP_STATE_LOW --" << std::endl;
    DIGITAL.ReadCompareState(cmp_pins, cmp_cmpState, cmpStateLow);
    DisplayCompareState(buffer, cmp_pins, cmp_cmpState);
    CHECK(cmp_cmpState == DIGITAL_CMP_STATE_LOW);

    if (RunTime.BreakpointActive("AfterConnect")) {
        RunTime.Breakpoint("AfterConnect", StringS("After (initial Setup) \n"));
    }

    std::cout << "Step " << (const char*)testNumber << ".8: set " << drivePins << " to DRV_MODE_HIGH one pin at a time --" << std::endl;        
    numPins = drv_pins.GetNumPins();
    for (int i = 0; i < numPins; ++i) {
        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "Pin: " << i << std::endl;
            std::cout << "--- Step " << (const char*)testNumber << ".8.1: check Connected Pin Before setting Test Pin to HIGH --" << std::endl;
        }
        DIGITAL.ReadCompareState(cmp_pins[i], cmp_pin_cmpState, cmpStateLow);
        DisplayCompareState(buffer, cmp_pins[i], cmp_pin_cmpState);
        CHECK(cmp_pin_cmpState == DIGITAL_CMP_STATE_LOW);
        if (RunTime.BreakpointActive("AfterConnect")) {
            RunTime.Breakpoint("AfterConnect", StringS("Before (" + drv_pins[i].GetName() + ") HIGH\n"));
        }

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.2: set Test Pin to DRV_MODE_HIGH --" << std::endl;
        }
        DIGITAL.SetDriveMode(drv_pins[i], DIGITAL_DRV_MODE_HIGH);

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.3: check Test Pin for DRV_STATE_HIGH --" << std::endl;
        }
        drv_pin_drvState = DIGITAL.GetDriveState(drv_pins[i]);
        DisplayDriveState(buffer, drv_pins[i], drv_pin_drvState);

        if (IsOnTester()) {
            CHECK((drv_pin_drvState.Equal(DIGITAL_DRV_STATE_HIGH)) == true);
        }

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.4: check Connect Pin for CMP_STATE_HIGH --" << std::endl;
        }
        DIGITAL.ReadCompareState(cmp_pins[i], cmp_pin_cmpState, cmpStateHigh);
        DisplayCompareState(buffer, cmp_pins[i], cmp_pin_cmpState);
        CHECK(cmp_pin_cmpState == DIGITAL_CMP_STATE_HIGH);

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.5: check other " << comparePins << " for CMP_STATE_LOW --" << std::endl;
        }
        DIGITAL.ReadCompareState(cmp_pins - cmp_pins[i], cmp_cmpState, cmpStateLow);
        DisplayCompareState(buffer, cmp_pins - cmp_pins[i], cmp_cmpState);
        CHECK(cmp_cmpState == DIGITAL_CMP_STATE_LOW);
        if (RunTime.BreakpointActive("AfterConnect")) {
            RunTime.Breakpoint("AfterConnect", StringS("After (" + drv_pins[i].GetName() + ") HIGH\n"));
        }

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.6: reset Test Pin to DRV_MODE_LOW --" << std::endl;
        }
        DIGITAL.SetDriveMode(drv_pins[i], DIGITAL_DRV_MODE_LOW);

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.7: check Test Pin for DRV_STATE_LOW --" << std::endl;
        }
        drv_pin_drvState = DIGITAL.GetDriveState(drv_pins[i]);
        DisplayDriveState(buffer, drv_pins[i], drv_pin_drvState);

        if (IsOnTester()) {
            CHECK((drv_pin_drvState.Equal(DIGITAL_DRV_STATE_LOW)) == true);
        }

        if ((hut_debug_code & DUMP_DATALOG_STRUCTS) != 0) {
            std::cout << "--- Step " << (const char*)testNumber << ".8.8: check Connect Pin for CMP_STATE_LOW --" << std::endl;
        }
        DIGITAL.ReadCompareState(cmp_pins[i], cmp_pin_cmpState, cmpStateLow);
        DisplayCompareState(buffer, cmp_pins[i], cmp_pin_cmpState);
        CHECK(cmp_pin_cmpState == DIGITAL_CMP_STATE_LOW);

        if (RunTime.BreakpointActive("AfterConnect")) {
            RunTime.Breakpoint("AfterConnect", StringS("After (" + drv_pins[i].GetName() + ") LOW\n"));
        }
    } // for

    // restore both sides
    DIGITAL.SetDriveMode(drv_pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveMode(cmp_pins, DIGITAL_DRV_MODE_PATTERN);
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
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1612, 1, 100))); // DMDx_Native_AUT
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHXTestBurstInit)
{
    // This must be the first test (to configure various debug bits/controls)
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
            { "DUMP_DATALOG_STRUCTS",  DUMP_DATALOG_STRUCTS },
            { "DUMP_CAPTURE_STRUCTS",  DUMP_CAPTURE_STRUCTS },
            { "DUMP_UNISON_STRUCTS",   DUMP_UNISON_STRUCTS  },
            { "RUN_Connect_TESTS",     RUN_Connect_TESTS },
            { "RUN_Func_STD_TESTS",    RUN_Func_STD_TESTS  },
            { "RUN_Kap_STD_TESTS",     RUN_Kap_STD_TESTS  },
            { "RUN_Func_MTD_SamePeriod_TESTS",    RUN_Func_MTD_SamePeriod_TESTS  },
            { "RUN_Kap_MTD_SamePeriod_TESTS",    RUN_Kap_MTD_SamePeriod_TESTS  },
            { "RUN_Func_MTD_NoRepDec_TESTS",    RUN_Func_MTD_NoRepDec_TESTS  },
            { "RUN_Kap_MTD_NoRepDec_TESTS",    RUN_Kap_MTD_NoRepDec_TESTS  },
            { "RUN_Func_TESTS",        RUN_Func_TESTS  },
            { "RUN_Dsp_TESTS",         RUN_Dsp_TESTS  },
            { "RUN_Flag_TESTS",        RUN_Flag_TESTS  },
            { "RUN_Cpu_TESTS",         RUN_Cpu_TESTS  },
            { "RUN_Match_CLoop_TESTS", RUN_Match_CLoop_TESTS },
            { "RUN_Match_Jmp_TESTS",   RUN_Match_Jmp_TESTS },
            { "RUN_Kap_TESTS",         RUN_Kap_TESTS },
            { "RUN_Skip_TESTS",        RUN_Skip_TESTS },
            { "RUN_Shmoo_TESTS",       RUN_Shmoo_TESTS }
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

        OpVar OpVar = OpVar::Find("NUM_RUNS");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            numRuns = (expr.GetValue()).GetIntS();
            std::cout << "numRuns = " << numRuns << std::endl;
        }
    } // else part of if (HUT_DEBUG_STRING != NULL)
} // TEST(PHXTestBurstInit)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(RunFixtureCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Fixture Calibration                       " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MTD_MP1_MP1_MatchLoopKapHUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
            << ".  Expected = TM_PASS." << std::endl;
        }
    }

}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Connectivity_Test)
{
    if ((hut_debug_code & RUN_Connect_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test 1) Connectivity Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test 1) Connectivity Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;  

    PinML test_pins("AllPins");
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    -------------------------------------" << std::endl;
    std::cout << "    Performing (Test 1) Check Conectivity" << std::endl;
    std::cout << "    -------------------------------------" << std::endl;

    ConnectivityTest("PA_Pins", "PB_Pins", "1.a", m_details, testResults_);
    ConnectivityTest("PB_Pins", "PA_Pins", "1.b", m_details, testResults_);

    ConnectivityTest("PC_Pins", "PD_Pins", "2.a", m_details, testResults_);
    ConnectivityTest("PD_Pins", "PC_Pins", "2.b", m_details, testResults_);

    if (RunTime.BreakpointActive("AfterTest")) {
        RunTime.Breakpoint("AfterTest", StringS("After (1) Connectivity\n"));
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of Connectivity Tests" << std::endl;
} // TEST(PHX_Connectivity_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Func_STD_Test)
{
    if ((hut_debug_code & RUN_Func_STD_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test II-1) Func (STD) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test II-1) Func (STD) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1_STD__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_STD");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    ----------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test II-1) TestPattern(PatBurst_Func_STD)" << std::endl;
    std::cout << "    ----------------------------------------------------" << std::endl;

    BurstName = "PatBurst_Func_STD";
    const int32 PatBurst_Func_CycleCount_Dom1 = (1+7+ 7+1 + 8 + 8 + 8) * 8;
    const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1;

    const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
    const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1;

    Search walk_periods;
    Axis axis_per = Axis::Find("Axis_STD_per");
    walk_periods.SetAxis(axis_per);
    int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    for (int ii=0; ii<= num_steps; ++ii) {

        if (hut_debug_code & RUN_Shmoo_TESTS) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            char buff[1024];
            FloatM tper_floatM = axis_per.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff);
        }

        const Expression dom1_per_expr = Expression::Find("W0_STD_per");
        const Expression dom1_freq_expr = Expression::Find("W0_STD_freq");
        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                              << " ..." << std::endl;

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                          << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                          << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
        if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
        }

        UnsignedM cycleCount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
        if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                      << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
            if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
            if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
            }


            int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
            if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
            if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (II-1) TestPattern(PatBurst_Func_STD)\n"));
        }
    } // num_steps

    walk_periods.Restore(false);
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of Func (STD) Tests" << std::endl;
} // TEST(PHX_Func_STD_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Kap_STD_Test)
{
    if ((hut_debug_code & RUN_Kap_STD_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test II-2) Kap STD Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test II-2) Kap STD Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_STD");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test II-2) TestPattern(PatBurst_Func_STD)" << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;

        Search walk_periods;
        Axis axis_per = Axis::Find("Axis_STD_per");
        walk_periods.SetAxis(axis_per);
        int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
        SiteIter site_iter = ActiveSites.Begin();
        SITE first_active_site = *site_iter;

        for (int ii=0; ii<= num_steps; ++ii) {
            if (hut_debug_code & RUN_Shmoo_TESTS) {
                SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                CHECK(execute_result == SEARCH_NO_ERRORS);

                char buff[1024];
                FloatM tper_floatM = axis_per.GetValue(ii);
                double tper_value = double(tper_floatM[first_active_site]);
                sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                DLOG.Text (buff);
            }

            BurstName = "PatBurst_Func_STD";
            const int32 PatBurst_Func_CycleCount_Dom1 = (1+7+ 7+1 + 8 + 8 + 8) * 8;
            const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1;

            const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
            const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1;


            const Expression dom1_per_expr = Expression::Find("W0_STD_per");
            const Expression dom1_freq_expr = Expression::Find("W0_STD_freq");
            std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                  << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                  << " ..." << std::endl;

            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            DIGITAL.SetActiveKeepAlivePattern("Pat_Kap_STD");

            // 1) into KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }


                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (II-2) TestPattern - into KAP\n"));
                }
            }

            // 2) from KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }


                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (II-2) TestPattern - from KAP)\n"));
                }
            }

            // 3) clear KAP
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            // 4) verify KAP clear
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                CHECK(status == DIGITAL_PATTERN_IDLE);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }


                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
            }  // 4

            if (RunTime.BreakpointActive("AfterTest")) {
                RunTime.Breakpoint("AfterTest", StringS("After (II-2) TestPattern - End\n"));
            }
        } // num_steps
        walk_periods.Restore(false);
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test II-2) Kap STD Tests" << std::endl;
} // TEST(PHX_Kap_STD_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Func_MTD_SamePeriod_Test)
{
    if ((hut_debug_code & RUN_Func_MTD_SamePeriod_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test III-1) Func (MTD_SamePeriod) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test III-1) Func (MTD_SamePeriod) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_MTD_SamePeriod");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    -----------------------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test III-1) TestPattern(PatBurst_Func_MTD_SamePeriod)" << std::endl;
    std::cout << "    -----------------------------------------------------------------" << std::endl;

    BurstName = "PatBurst_Func_MTD_SamePeriod";
    const int32 PatBurst_Func_CycleCount_Dom1 = (1+7+ 7+1 + 8 + 8 + 8) * 8;
    const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1;

    const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
    const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1;

    Search walk_periods;
    Axis axis_per = Axis::Find("Axis_MTD_SamePeriod_per");
    walk_periods.SetAxis(axis_per);
    int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    for (int ii=0; ii<= num_steps; ++ii) {

        if (hut_debug_code & RUN_Shmoo_TESTS) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            char buff[1024];
            FloatM tper_floatM = axis_per.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff);
        }

        const Expression dom1_per_expr = Expression::Find("W0_MTD_SamePeriod_per");
        const Expression dom1_freq_expr = Expression::Find("W0_MTD_SamePeriod_freq");
        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                              << " ..." << std::endl;

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                          << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                          << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
        if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
        }

        UnsignedM cycleCount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
        if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                      << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
            CHECK_EQUAL(Dom1cycleCount, PatBurst_Func_CycleCount_Dom1);
            if (Dom1cycleCount != PatBurst_Func_CycleCount_Dom1) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
            CHECK_EQUAL(Dom2cycleCount, PatBurst_Func_CycleCount_Dom2);
            if (Dom2cycleCount != PatBurst_Func_CycleCount_Dom2) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
            }

            int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
            CHECK_EQUAL(Dom1cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
            if (Dom1cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom1) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
            CHECK_EQUAL(Dom2cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom2);
            if (Dom2cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom2) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (III-1) TestPattern(PatBurst_Func_MTD_SamePeriod)\n"));
        }

    } // num_steps

    walk_periods.Restore(false);
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of Func (MTD_SamePeriod) Tests" << std::endl;
} // TEST(PHX_Func_MTD_SamePeriod_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Kap_MTD_SamePeriod_Test)
{
    if ((hut_debug_code & RUN_Kap_MTD_SamePeriod_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test III-2) Kap (MTD_SamePeriod) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test III-2) Kap (MTD_SamePeriod) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_MTD_SamePeriod");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test III-2) TestPattern(PatBurst_Func_MTD_SamePeriod)" << std::endl;
        std::cout << "    -----------------------------------------------------------------" << std::endl;

        Search walk_periods;
        Axis axis_per = Axis::Find("Axis_MTD_SamePeriod_per");
        walk_periods.SetAxis(axis_per);
        int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
        SiteIter site_iter = ActiveSites.Begin();
        SITE first_active_site = *site_iter;

        for (int ii=0; ii<= num_steps; ++ii) {
            if (hut_debug_code & RUN_Shmoo_TESTS) {
                SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                CHECK(execute_result == SEARCH_NO_ERRORS);

                char buff[1024];
                FloatM tper_floatM = axis_per.GetValue(ii);
                double tper_value = double(tper_floatM[first_active_site]);
                sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                DLOG.Text (buff);
            }

            BurstName = "PatBurst_Func_MTD_SamePeriod";
            const int32 PatBurst_Func_CycleCount_Dom1 = (1+7+ 7+1 + 8 + 8 + 8) * 8;
            const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1;

            const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
            const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1;

            const Expression dom1_per_expr = Expression::Find("W0_MTD_SamePeriod_per");
            const Expression dom1_freq_expr = Expression::Find("W0_MTD_SamePeriod_freq");
            std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                  << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                  << " ..." << std::endl;

            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            DIGITAL.SetActiveKeepAlivePattern("Pat_Kap_MTD_SamePeriod");

            // 1) into KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount, PatBurst_Func_CycleCount_Dom1);
                    if (Dom1cycleCount != PatBurst_Func_CycleCount_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount, PatBurst_Func_CycleCount_Dom2);
                    if (Dom2cycleCount != PatBurst_Func_CycleCount_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    if (Dom1cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom2);
                    if (Dom2cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (III-2) TestPattern - into KAP\n"));
                }
            }

            // 2) from KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount, PatBurst_Func_CycleCount_Dom1);
                    if (Dom1cycleCount != PatBurst_Func_CycleCount_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount, PatBurst_Func_CycleCount_Dom2);
                    if (Dom2cycleCount != PatBurst_Func_CycleCount_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    if (Dom1cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom2);
                    if (Dom2cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (III-2) TestPattern - from KAP)\n"));
                }
            }

            // 3) clear KAP
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            // 4) verify KAP clear
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                CHECK(status == DIGITAL_PATTERN_IDLE);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount, PatBurst_Func_CycleCount_Dom1);
                    if (Dom1cycleCount != PatBurst_Func_CycleCount_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount, PatBurst_Func_CycleCount_Dom2);
                    if (Dom2cycleCount != PatBurst_Func_CycleCount_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(Dom1cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    if (Dom1cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom1) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(Dom2cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom2);
                    if (Dom2cycleCount_inhibit != PatBurst_Func_CycleCount_inhibit_Dom2) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
            }  // 4

            if (RunTime.BreakpointActive("AfterTest")) {
                RunTime.Breakpoint("AfterTest", StringS("After (III-2) TestPattern - End\n"));
            }
        } // num_steps
        walk_periods.Restore(false);
    }
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test III-2) Kap (MTD_SamePeriod) Tests" << std::endl;
} // TEST(PHX_Kap_MTD_SamePeriod_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Func_MTD_NoRepDec_Test)
{
    if ((hut_debug_code & RUN_Func_MTD_NoRepDec_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test IV-1) Func (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test IV-1) Func (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_MTD_NoRepDec");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PA_Pins+PC_Pins");
    PinML dom2_pins("PB_Pins+PD_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    --------------------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test IV-1) TestPattern(PatBurst_Func_MTD_NoRepDec)" << std::endl;
    std::cout << "    --------------------------------------------------------------" << std::endl;

    std::cout << "!!!!!!!!!!!!!!!   This test is used only for Tx/Rx alignment.  Pl. ignore Func fails.  The pattern is not time adjusted for Dom1 v Dom2 !!!!!!!!!!!!!!!" << std::endl;

    BurstName = "PatBurst_Func_MTD_NoRepDec";
    const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 = (5*5) * 8;
    const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 = (5*4) * 8;

    const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 = (5*5) * 8;
    const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 = (5*4) * 8;

/*
    Search walk_periods_Dom1;
    Axis axis_Dom1_per = Axis::Find("Axis_MTD_NoRepDec_Dom1_per");
    walk_periods_Dom1.SetAxis(axis_Dom1_per);
    int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods_Dom1.GetNumberOfSteps() : 0;

    Search walk_periods_Dom2;
    Axis axis_Dom2_per = Axis::Find("Axis_MTD_NoRepDec_Dom2_per");
    walk_periods_Dom2.SetAxis(axis_Dom2_per);
*/
    int num_steps = 0;

    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    for (int ii=0; ii<= num_steps; ++ii) {
/*
        if (hut_debug_code & RUN_Shmoo_TESTS) {
            SearchErrorsS execute_result_Dom1 = walk_periods_Dom1.ExecuteStep(ii);
            CHECK(execute_result_Dom1 == SEARCH_NO_ERRORS);

            SearchErrorsS execute_result_Dom2 = walk_periods_Dom2.ExecuteStep(ii);
            CHECK(execute_result_Dom2 == SEARCH_NO_ERRORS);

            char buff[2048];
            FloatM tper_floatM_Dom1 = axis_Dom1_per.GetValue(ii);
            double tper_value_Dom1 = double(tper_floatM_Dom1[first_active_site]);

            FloatM tper_floatM_Dom2 = axis_Dom1_per.GetValue(ii);
            double tper_value_Dom2 = double(tper_floatM_Dom2[first_active_site]);

            sprintf (buff, "  Period walk step: %3d, Domain_1 period value: %fns, frequency: %fMHz, Domain_2 period value: %fns, frequency: %fMHz", ii, tper_value_Dom1 * 1e9, 1e-6 / tper_value_Dom1, tper_value_Dom2 * 1e9, 1e-6 / tper_value_Dom2);
            DLOG.Text (buff);
        }
*/
        const Expression dom1_per_expr = Expression::Find("W0_Dom1_MTD_NoRepDec_per");
        const Expression dom1_freq_expr = Expression::Find("W0_Dom1_MTD_NoRepDec_freq");
        const Expression dom2_per_expr = Expression::Find("W0_Dom2_MTD_NoRepDec_per");
        const Expression dom2_freq_expr = Expression::Find("W0_Dom2_MTD_NoRepDec_freq");
        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                              << " ..." << std::endl;

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                          << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                          << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1);
        CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, cycleCount_API);
        if (cycleCount_API != PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                      << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
        }

        UnsignedM cycleCount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1);
        CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, cycleCount_inhibit);
        if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                      << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, Dom1cycleCount);
            if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 != Dom1cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2, Dom2cycleCount);
            if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 != Dom2cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 << "." << std::endl;
            }

            int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
            if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
            if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (IV-1) TestPattern(PatBurst_Func_MTD_NoRepDec)\n"));
        }

    } // num_steps

    //walk_periods.Restore(false);
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of Func (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;
} // TEST(PHX_Func_MTD_NoRepDec_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Kap_MTD_NoRepDec_Test)
{
    if ((hut_debug_code & RUN_Kap_MTD_NoRepDec_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test IV-2) Kap (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test IV-2) Kap (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1_MTD_NoRepDec");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PA_Pins+PC_Pins");
    PinML dom2_pins("PB_Pins+PD_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test IV-2) TestPattern(PatBurst_Func_MTD_NoRepDec)" << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "!!!!!!!!!!!!!!!   This test is used only for Tx/Rx alignment.  Pl. ignore Func fails.  The pattern is not time adjusted for Dom1 v Dom2 !!!!!!!!!!!!!!!" << std::endl;

/*
        Search walk_periods_Dom1;
        Axis axis_Dom1_per = Axis::Find("Axis_MTD_NoRepDec_Dom1_per");
        walk_periods_Dom1.SetAxis(axis_Dom1_per);
        int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods_Dom1.GetNumberOfSteps() : 0;

        Search walk_periods_Dom2;
        Axis axis_Dom2_per = Axis::Find("Axis_MTD_NoRepDec_Dom2_per");
        walk_periods_Dom2.SetAxis(axis_Dom2_per);
*/
        int num_steps = 0;

        SiteIter site_iter = ActiveSites.Begin();
        SITE first_active_site = *site_iter;

        for (int ii=0; ii<= num_steps; ++ii) {
/*
            if (hut_debug_code & RUN_Shmoo_TESTS) {
                SearchErrorsS execute_result_Dom1 = walk_periods_Dom1.ExecuteStep(ii);
                CHECK(execute_result_Dom1 == SEARCH_NO_ERRORS);

                SearchErrorsS execute_result_Dom2 = walk_periods_Dom2.ExecuteStep(ii);
                CHECK(execute_result_Dom2 == SEARCH_NO_ERRORS);

                char buff[2048];
                FloatM tper_floatM_Dom1 = axis_Dom1_per.GetValue(ii);
                double tper_value_Dom1 = double(tper_floatM_Dom1[first_active_site]);

                FloatM tper_floatM_Dom2 = axis_Dom1_per.GetValue(ii);
                double tper_value_Dom2 = double(tper_floatM_Dom2[first_active_site]);

                sprintf (buff, "  Period walk step: %3d, Domain_1 period value: %fns, frequency: %fMHz, Domain_2 period value: %fns, frequency: %fMHz", ii, tper_value_Dom1 * 1e9, 1e-6 / tper_value_Dom1, tper_value_Dom2 * 1e9, 1e-6 / tper_value_Dom2);
                DLOG.Text (buff);
            }
*/
            BurstName = "PatBurst_Func_MTD_NoRepDec";
            const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 = (5*5) * 8;
            const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 = (5*4) * 8;

            const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 = (5*5) * 8;
            const int32 PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 = (5*4) * 8;

            const Expression dom1_per_expr = Expression::Find("W0_Dom1_MTD_NoRepDec_per");
            const Expression dom1_freq_expr = Expression::Find("W0_Dom1_MTD_NoRepDec_freq");
            const Expression dom2_per_expr = Expression::Find("W0_Dom2_MTD_NoRepDec_per");
            const Expression dom2_freq_expr = Expression::Find("W0_Dom2_MTD_NoRepDec_freq");
            std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                  << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                  << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                  << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                  << " ..." << std::endl;

            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            DIGITAL.SetActiveKeepAlivePattern("Pat_Kap_MTD_NoRepDec");

            // 1) into KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, cycleCount_API);
                if (cycleCount_API != PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (IV-2) TestPattern - into KAP\n"));
                }
            }

            // 2) from KAP
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, cycleCount_API);
                if (cycleCount_API != PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (IV-2) TestPattern - from KAP)\n"));
                }
            }

            // 3) clear KAP
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            // 4) verify KAP clear
            {
                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                CHECK(status == DIGITAL_PATTERN_IDLE);

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, cycleCount_API);
                if (cycleCount_API != PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                }

                UnsignedM cycleCount_inhibit;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1);
                CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                              << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1, Dom1cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2, Dom2cycleCount);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_MTD_NoRepDec_CycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }
            }  // 4

            if (RunTime.BreakpointActive("AfterTest")) {
                RunTime.Breakpoint("AfterTest", StringS("After (IV-2) TestPattern - End\n"));
            }
        } // num_steps
        //walk_periods.Restore(false);
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test IV-2) Kap (MTD_NoRepDec)___1.4ns(714MHz)___1.75ns(571MHz) Tests" << std::endl;
} // TEST(PHX_Kap_MTD_NoRepDec_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Func_Test)
{
    if ((hut_debug_code & RUN_Func_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-1) Func Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-1) Func Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    ------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test V-1) TestPattern(PatBurst_Func)" << std::endl;
    std::cout << "    ------------------------------------------------" << std::endl;

    BurstName = "PatBurst_Func";
    const int32 PatBurst_Func_CycleCount_Dom1 = (15+7 + 7+10 + 16*8 + 6) * 2 * 8;
    const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1 / 2;

    const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
    const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1 / 2;

    Search walk_periods;
    Axis axis_per = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_per);
    int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    for (int ii=0; ii<= num_steps; ++ii) {

        if (hut_debug_code & RUN_Shmoo_TESTS) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            char buff[1024];
            FloatM tper_floatM = axis_per.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            sprintf (buff, "  Period walk step: %3d, Dom1 period: %fns, freq: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff);
        }

        const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
        const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
        const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
        const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                              << " ..." << std::endl;

        if (RunTime.BreakpointActive("BeforeTest")) {
            RunTime.Breakpoint("BeforeTest", StringS("Before (V-1) TestPattern(PatBurst_Func)\n"));
        }


        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest-1", StringS("After - 1 (V-1) TestPattern(PatBurst_Func)\n"));
        }

        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                          << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                          << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
        if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
        }

        UnsignedM cycleCount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
        if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
            std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                      << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
            if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
            if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
            }

            int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
            if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
            }
            int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
            CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
            if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (V-1) TestPattern(PatBurst_Func)\n"));
        }

    } // num_steps

    walk_periods.Restore(false);
    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of Func Tests" << std::endl;
} // TEST(PHX_Func_Test)


//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Flag_Test)
{
    if ((hut_debug_code & RUN_Flag_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-2) Flag Loop Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-2) Flag Loop Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;  

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-2.1) TestPattern(PatBurst_Flag_CLoopA_F1)" << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Flag_CLoopA_F1";

        // expected count is applicable for (k==1) Timeout condition only
        // Two flags F1 & F2 is set by Pattern and stays true.  So both loops are repeated for full LoopCount
        const int32 expectedCycleCount_Dom1 = (15+7+8 + 210+7 + 16 +  (8+ 178+7 +8)*13100  + 21*8 + 3) * 2 * 8; 
        const int32 expectedCycleCount_Dom2 = expectedCycleCount_Dom1 / 2;

        const int32 expectedCycleCount_inhibit_Dom1 = 0; 
        const int32 expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1 / 2;

        for (int k=0; k<2; k++) // k=0 Flag cleared; k=1 Timeout;
        {
            for (int j=0; j<numRuns; j++) // Repeat the same test
            {
                Search walk_periods;
                Axis axis_per = Axis::Find("Axis_per");
                walk_periods.SetAxis(axis_per);
                int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
                SiteIter site_iter = ActiveSites.Begin();
                SITE first_active_site = *site_iter;

                for (int ii=0; ii<= num_steps; ++ii) {

                    if (hut_debug_code & RUN_Shmoo_TESTS) {
                        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                        CHECK(execute_result == SEARCH_NO_ERRORS);

                        char buff[1024];
                        FloatM tper_floatM = axis_per.GetValue(ii);
                        double tper_value = double(tper_floatM[first_active_site]);
                        sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                        DLOG.Text (buff);
                    }

                    const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                    const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                    const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                    const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                    if (k==0) {
                        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }
                    else {
                        std::cout << "\n       " << BurstName << "(Timeout), Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }

                    DIGITAL.StartPattern(BurstName, true);

                    if (IsOnTester()) {
                        TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                        CHECK(TimeOutStatus == false);
                    }

                    if (k == 0) {
                        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
                        if (IsOnTester()) {
                            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
                            CHECK(TimeOutStatus == false);
                        }
                    }

                    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                    CHECK(status == DIGITAL_PATTERN_IDLE);

                    if (k == 0) {
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, false);
                        CHECK(FlagStatus == false);
                    }
                    else { // Timeout
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, true);
                        CHECK(FlagStatus == true);
                    }

                    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, true);
                    CHECK(FlagStatus == true);

                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                        if (RunTime.BreakpointActive("AfterTest2")) {
                            RunTime.Breakpoint("AfterTest2", StringS("After (3.1) F1 TestPattern(PatBurst_Flag_CLoopA_F1)\n"));
                        }
                    }

                    // (k==1) Timeout condition = expectedCount applicable.
                    // (k==0) Since SetFlag() is asynchronous, it is not possible to calculate
                    //     in which cycle instrument will come out of loop.
                    //     It is sufficient to confirm both domains come out at exact same cycle

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                    if (k == 1) {
                        CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                        if (expectedCycleCount_Dom1 != cycleCount_API) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                        }
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, expectedCycleCount_inhibit_Dom1);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        if (cycleCount_API != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) Domain1 cycle count = " << Dom1cycleCount
                                      << ".  Expected (from ReadCounter()) = " << cycleCount_API << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                        }

                        if (k == 0) {
                            CHECK_EQUAL((Dom1cycleCount/2), Dom2cycleCount);
                            if ((Dom1cycleCount/2) != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << Dom1cycleCount/2 << "." << std::endl;
                            }
                        }
                        if (k == 1) { // Timeout
                            CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                            if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                            }
                            CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                            if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                            }

                            if (RunTime.BreakpointActive("AfterTest")) {
                                RunTime.Breakpoint("AfterTest", StringS("After (V-2.1) TestPattern(PatBurst_Flag_CLoopA_F1) - Timeout\n"));
                            }
                            break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                        }
                    } // On Tester
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-2.1) TestPattern(PatBurst_Flag_CLoopA_F1)\n"));
                    }
                } // for ii
                walk_periods.Restore(false);
                if (k == 1) { // Timeout
                    break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                }
            } // for j
        } // for k
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-2.2) TestPattern(PatBurst_Flag_CLoopB_F2)" << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Flag_CLoopB_F2";

        // expected count is applicable for (k==1) Timeout condition only
        // Two flags F1 & F2 is set by Pattern and stays true.  So both loops are repeated for full LoopCount
        const int32 expectedCycleCount_Dom1 = (15+7 + (224+7) + 4*8 +   (8+ 178+7 +8)*12100 +21*8 +3) * 2 * 8;
        const int32 expectedCycleCount_Dom2 = expectedCycleCount_Dom1 /2 ;

        const int32 expectedCycleCount_inhibit_Dom1 = 0;
        const int32 expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1 /2 ;

        for (int k=0; k<2; k++) // k=0 Flag cleared; k=1 Timeout;
        {
            for (int j=0; j<numRuns; j++) // Repeat the same test
            {
                Search walk_periods;
                Axis axis_per = Axis::Find("Axis_per");
                walk_periods.SetAxis(axis_per);
                int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
                SiteIter site_iter = ActiveSites.Begin();
                SITE first_active_site = *site_iter;

                for (int ii=0; ii<= num_steps; ++ii) {
                    if (hut_debug_code & RUN_Shmoo_TESTS) {
                        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                        CHECK(execute_result == SEARCH_NO_ERRORS);

                        char buff[1024];
                        FloatM tper_floatM = axis_per.GetValue(ii);
                        double tper_value = double(tper_floatM[first_active_site]);
                        sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                        DLOG.Text (buff);
                    }

                    const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                    const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                    const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                    const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                    if (k==0) {
                        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }
                    else {
                        std::cout << "\n       " << BurstName << "(Timeout), Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }

                    DIGITAL.StartPattern(BurstName, true);

                    if (IsOnTester()) {
                        TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
                        CHECK(TimeOutStatus == false);
                    }

                    if (k == 0) {
                        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
                        if (IsOnTester()) {
                            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
                            CHECK(TimeOutStatus == false);
                        }
                    }

                    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                    CHECK(status == DIGITAL_PATTERN_IDLE);

                    if (k == 0) {
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, false);
                        CHECK(FlagStatus == false);
                    }
                    else { // Timeout
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, true);
                        CHECK(FlagStatus == true);
                    }

                    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, FlagStatus, true);
                    CHECK(FlagStatus == true);

                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                        if (RunTime.BreakpointActive("AfterTest2")) {
                            RunTime.Breakpoint("AfterTest2", StringS("After (V-2.2) F2 TestPattern(PatBurst_Flag_CLoopB_F2)\n"));
                        }
                    }

                    // (k==1) Timeout condition = expectedCount applicable.
                    // (k==0) Since SetFlag() is asynchronous, it is not possible to calculate
                    //     in which cycle instrument will come out of loop.
                    //     It is sufficient to confirm both domains come out at exact same cycle

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                    if (k == 1) {
                        CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                        if (expectedCycleCount_Dom1 != cycleCount_API) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                        }
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, expectedCycleCount_inhibit_Dom1);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        if (cycleCount_API != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount
                                      << ".  Expected (from ReadCounter()) = " << cycleCount_API << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                        }

                        if (k == 0) {
                            CHECK_EQUAL((Dom1cycleCount/2), Dom2cycleCount);
                            if ((Dom1cycleCount/2) != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << Dom1cycleCount/2 << "." << std::endl;
                            }
                        }
                        if (k == 1) { // Timeout
                            CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                            if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                            }
                            CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                            if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                            }

                            if (RunTime.BreakpointActive("AfterTest")) {
                                RunTime.Breakpoint("AfterTest", StringS("After (V-2.2) TestPattern(PatBurst_Flag_CLoopB_F2) - Timeout\n"));
                            }
                            break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                        }
                    } // On Tester
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-2.2) TestPattern(PatBurst_Flag_CLoopB_F2)\n"));
                    }
                } // for ii
                walk_periods.Restore(false);
                if (k == 1) { // Timeout
                    break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                }
            } // for j
        } // for k
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-2.3) TestPattern(PatBurst_Flag_CLoopA_F3)" << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Flag_CLoopA_F3";

        // expected count is applicable for (k==1) Timeout condition only
        // Two flags F1 & F2 is set by Pattern and stays true.  So both loops are repeated for full LoopCount
        const int32 expectedCycleCount_Dom1 = (15+7+8 + 224+7 + 24 +   (8+178+7+8)*11100   + 15*8 + 5) * 2 * 8;
        const int32 expectedCycleCount_Dom2 = expectedCycleCount_Dom1/2;

        const int32 expectedCycleCount_inhibit_Dom1 = 0;
        const int32 expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

        for (int k=0; k<2; k++) // k=0 Flag cleared; k=1 Timeout;
        {
            for (int j=0; j<numRuns; j++) // Repeat the same test
            {
                Search walk_periods;
                Axis axis_per = Axis::Find("Axis_per");
                walk_periods.SetAxis(axis_per);
                int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
                SiteIter site_iter = ActiveSites.Begin();
                SITE first_active_site = *site_iter;

                for (int ii=0; ii<= num_steps; ++ii) {

                    if (hut_debug_code & RUN_Shmoo_TESTS) {
                        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                        CHECK(execute_result == SEARCH_NO_ERRORS);

                        char buff[1024];
                        FloatM tper_floatM = axis_per.GetValue(ii);
                        double tper_value = double(tper_floatM[first_active_site]);
                        sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                        DLOG.Text (buff);
                    }

                    const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                    const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                    const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                    const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                    if (k==0) {
                        std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }
                    else {
                        std::cout << "\n       " << BurstName << "(Timeout), Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                              << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                              << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                              << ", Run " << j << "..." << std::endl;
                    }

                    DIGITAL.StartPattern(BurstName, true);

                    if (IsOnTester()) {
                        TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
                        CHECK(TimeOutStatus == false);
                    }

                    if (k == 0) {
                        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
                        if (IsOnTester()) {
                            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
                            CHECK(TimeOutStatus == false);
                        }
                    }

                    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                    CHECK(status == DIGITAL_PATTERN_IDLE);

                    if (k == 0) {
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, FlagStatus, false);
                        CHECK(FlagStatus == false);
                    }
                    else { // Timeout
                        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, FlagStatus, true);
                        CHECK(FlagStatus == true);
                    }

                    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, true);
                    CHECK(FlagStatus == true);

                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                        if (RunTime.BreakpointActive("AfterTest2")) {
                            RunTime.Breakpoint("AfterTest2", StringS("After (V-2.3) F3 TestPattern(PatBurst_Flag_CLoopA_F3)\n"));
                        }
                    }

                    // (k==1) Timeout condition = expectedCount applicable.
                    // (k==0) Since SetFlag() is asynchronous, it is not possible to calculate
                    //     in which cycle instrument will come out of loop.
                    //     It is sufficient to confirm both domains come out at exact same cycle

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                    if (k == 1) {
                        CHECK_EQUAL(cycleCount_API, expectedCycleCount_Dom1);
                        if (cycleCount_API != expectedCycleCount_Dom1) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                        }
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, expectedCycleCount_inhibit_Dom1);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        if (cycleCount_API != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount
                                      << ".  Expected (from ReadCounter()) = " << cycleCount_API << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                        }

                        if (k == 0) {
                            CHECK_EQUAL((Dom1cycleCount/2), Dom2cycleCount);
                            if ((Dom1cycleCount/2) != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << Dom1cycleCount/2 << "." << std::endl;
                            }
                        }
                        if (k == 1) { // Timeout
                            CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                            if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                            }
                            CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                            if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                                std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                            }
                            if (RunTime.BreakpointActive("AfterTest")) {
                                RunTime.Breakpoint("AfterTest", StringS("After (V-2.3) TestPattern(PatBurst_Flag_CLoopA_F3) - Timeout\n"));
                            }
                            break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                        }
                    } // On Tester
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-2.3) TestPattern(PatBurst_Flag_CLoopA_F3)\n"));
                    }
                } // for ii
                walk_periods.Restore(false);
                if (k == 1) { // Timeout
                    break; // break out of for loop, since we do not need to execute the timeout test "numRuns" times
                }
            } // for j
        } // for k
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test V-2) Flag Loop Tests" << std::endl;
} // TEST(PHX_Flag_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Cpu_Test)
{
    if ((hut_debug_code & RUN_Cpu_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-3) Cpu Loop Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-3) Cpu Loop Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-3) TestPattern(PatBurst_CpuLoop)" << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;

        BurstName = "PatBurst_CpuLoop";
        for (int j=0; j<numRuns; j++) // Repeat the same test
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {

                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                resultM = DIGITAL.TestPattern(BurstName, true, TM_NOTEST);
                CHECK(resultM == TM_NOTEST);
                if (resultM != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_NOTEST." << std::endl;
                    }
                }

                if (IsOnTester()) {
                    TimeOutStatus = true;
                    TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                    CHECK(TimeOutStatus == false);
                    // (RunTime.BreakpointActive("AfterTest")) {
                    //  RunTime.Breakpoint("AfterTest", StringS("After (5) TestPattern(PatBurst_CpuLoop) - Should be in CPU loop\n"));
                    //
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

                //                 if (IsOnTester()) {
                //                     TimeOutStatus = true;
                //                     TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                //                     CHECK(TimeOutStatus == false);
                //                 }

                //                 DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

                if (IsOnTester()) {
                    TimeOutStatus = true;
                    TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                    CHECK(TimeOutStatus == false);
                }

                DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
                CHECK(FlagStatus == false);

                resultM = DIGITAL.WaitForPatternResult(TM_PASS);
                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                CHECK(status == DIGITAL_PATTERN_IDLE);

                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                // expectedCount is just for simulation.  Since SetFlag() is asynchronous,
                // it is not possible to calculate in which cycle instrument will come out of loop
                // It is sufficient to confirm both domains come out at exact same cycle
                int expectedCount = 999;
                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCount);

                int expectedCycleCount_inhibit_Dom1 = 0;
                int expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

                UnsignedM cycleCount_inhibit_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1);

                if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(Dom2cycleCount, Dom1cycleCount/2);
                        if (Dom2cycleCount != Dom1cycleCount/2) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << Dom1cycleCount/2 << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                        }
                }
                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-3) TestPattern(PatBurst_CpuLoop)\n"));
                }
            } // for ii
            walk_periods.Restore(false);
        } // for j
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test V-3) Cpu Loop Tests" << std::endl;
} // TEST(PHX_Cpu_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Match_CLoop_Test)
{
    if ((hut_debug_code & RUN_Match_CLoop_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-4) Match Loop Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-4) Match Loop Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-4.1) TestPattern(PatBurst_Match_CLoop_Pass)" << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Match_CLoop";

        for (int j=0; j<numRuns; j++)
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {
                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);

                DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, false);
                CHECK(FlagStatus == false);
                if (FlagStatus != false) {
                    std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= true"
                              << ".  Expected = false. " << std::endl;
                }

                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                int expectedCycleCount_Dom1 = (15+7 + (124+7) + (224+7) + 5 + 19*8 + 2) * 2 * 8;
                int expectedCycleCount_Dom2 = expectedCycleCount_Dom1/2;

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                if (expectedCycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                }

                int expectedCycleCount_inhibit_Dom1 = (8+180+7+6 + 3) * 2 * 8;
                int expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

                UnsignedM cycleCount_inhibit_API;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1);
                CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit_API);
                if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                              << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                    if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                    if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-4.1) TestPattern(PatBurst_Match_CLoop) - Each Loop Iteration\n"));
                }
            }
            walk_periods.Restore(false);
        } // for j
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-4.2) TestPattern(PatBurst_Match_CLoop_FuncFail)" << std::endl;
        std::cout << "    ------------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Match_CLoop_FuncFail";

        for (int j=0; j<numRuns; j++)
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {

                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);

                DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, true);
                CHECK(FlagStatus == true);
                if (FlagStatus != true) {
                    std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= false"
                              << ".  Expected = true. " << std::endl;
                }

                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_FAIL);
                if (resultM != TM_FAIL) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_FAIL." << std::endl;
                    }
                }

                int expectedCycleCount_Dom1 = (15+7 + (124+7) + (224+7) + 5 + 19*8 + 2) * 2 * 8;
                int expectedCycleCount_Dom2 = expectedCycleCount_Dom1/2;

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                if (expectedCycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                }

                int expectedCycleCount_inhibit_Dom1 = ((8 + 180+7 + 6) + 3) * 2 * 8;
                int expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

                UnsignedM cycleCount_inhibit_API;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1);
                CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit_API);
                if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                              << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                    if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                    if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }

                PinML fail_pins("PB_Pins");

                UnsignedM1D expectedFailCount;
                expectedFailCount.Resize(fail_pins.GetNumPins(), 0);

                expectedFailCount.SetValue(0, 2); // PB_00
                expectedFailCount.SetValue(1, 4); // PB_01
                expectedFailCount.SetValue(2, 2); // PB_02
                expectedFailCount.SetValue(5, 2); // PB_05
                expectedFailCount.SetValue(6, 2); // PB_06
                expectedFailCount.SetValue(7, 2); // PB_07

                if (fail_pins.GetNumPins() > 8) {
                    expectedFailCount.SetValue(8, 2);  // PC_00
                    expectedFailCount.SetValue(10, 1); // PC_02
                    expectedFailCount.SetValue(11, 2); // PC_03
                    expectedFailCount.SetValue(12, 2); // PC_04
                    expectedFailCount.SetValue(14, 1); // PC_06
                    expectedFailCount.SetValue(15, 1); // PC_07
                }

                int pin_index = 0;
                for (PinMLIter pin_iter = fail_pins.Begin(); !pin_iter.End(); ++pin_iter, ++pin_index) {
                    UnsignedM PinFailCount = 0;                        
                    DIGITAL.ReadCounter((*pin_iter), DIGITAL_FAIL_COUNTER, PinFailCount, expectedFailCount[pin_index]);    
                    CHECK_EQUAL(PinFailCount, expectedFailCount[pin_index]);       
                    if (PinFailCount != expectedFailCount[pin_index]) {
                        std::cout << "    ERROR: Pin Fail Count mismatch! Pin = " << (*pin_iter).GetName() << ", PinFailCount = " << PinFailCount << ".  Expected = " << expectedFailCount[pin_index] << "." << std::endl;
                    }

                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-4.2) TestPattern(PatBurst_Match_CLoop_FuncFail) - Each Loop Iteration\n"));
                }
            }
            walk_periods.Restore(false);
        } // for j
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-4.3) TestPattern(PatBurst_Match_CLoop_Fail)" << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        int numBursts = 3;
        const char* burstNames[] = {"PatBurst_Match_CLoop_Fail_Dom1", "PatBurst_Match_CLoop_Fail_Dom2", "PatBurst_Match_CLoop_Fail"};

        int expectedCycleCount_Dom1[] = { (15+7 + (124+7) + (224+7) + 4) * 2 * 8,
                                          (15+7 + (124+7) + (224+7) + 4) * 2 * 8, 
                                          (15+7 + (124+7) + (224+7) + 4) * 2 * 8 };
        int expectedCycleCount_Dom2[] = {expectedCycleCount_Dom1[0]/2, expectedCycleCount_Dom1[1]/2, expectedCycleCount_Dom1[2]/2};

        int expectedCycleCount_inhibit_Dom1[] = {  ((8 + 180+7 + 6)*60 + 3) * 2 * 8,  
                                                   ((8 + 180+7 + 6)*60 + 3) * 2 * 8,  
                                                   ((8 + 180+7 + 6)*60 + 3) * 2 * 8 };
        int expectedCycleCount_inhibit_Dom2[] = {  expectedCycleCount_inhibit_Dom1[0]/2, expectedCycleCount_inhibit_Dom1[1]/2, expectedCycleCount_inhibit_Dom1[2]/2 };

        for (int k=0; k<numBursts; k++)
        {
            for (int j=0; j<numRuns; j++)  // repeat the same test
            {
                Search walk_periods;
                Axis axis_per = Axis::Find("Axis_per");
                walk_periods.SetAxis(axis_per);
                int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
                SiteIter site_iter = ActiveSites.Begin();
                SITE first_active_site = *site_iter;

                for (int ii=0; ii<= num_steps; ++ii) {
                    if (hut_debug_code & RUN_Shmoo_TESTS) {
                        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                        CHECK(execute_result == SEARCH_NO_ERRORS);

                        char buff[1024];
                        FloatM tper_floatM = axis_per.GetValue(ii);
                        double tper_value = double(tper_floatM[first_active_site]);
                        sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                        DLOG.Text (buff);
                    }

                    const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                    const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                    const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                    const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                    std::cout << "\n       " << burstNames[k] << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                          << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                          << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                          << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                          << ", Run " << j << "..." << std::endl;

                    resultM = DIGITAL.TestPattern(burstNames[k], true, TM_PASS);

                    DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, false);
                    CHECK(FlagStatus == false);
                    if (FlagStatus != false) {
                        std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= true"
                                  << ".  Expected = false. " << std::endl;
                    }

                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                    }

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1[k]);
                    CHECK_EQUAL(expectedCycleCount_Dom1[k], cycleCount_API);
                    if (expectedCycleCount_Dom1[k] != cycleCount_API) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                  << ".  Expected = " << expectedCycleCount_Dom1[k] << "." << std::endl;
                    }

                    UnsignedM cycleCount_inhibit_API;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1[k]);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1[k], cycleCount_inhibit_API);
                    if (expectedCycleCount_inhibit_Dom1[k] != cycleCount_inhibit_API) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                                  << ".  Expected = " << expectedCycleCount_inhibit_Dom1[k] << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        CHECK_EQUAL(expectedCycleCount_Dom1[k], Dom1cycleCount);
                        if (expectedCycleCount_Dom1[k] != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1[k] << "." << std::endl;
                        }
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(expectedCycleCount_Dom2[k], Dom2cycleCount);
                        if (expectedCycleCount_Dom2[k] != Dom2cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2[k] << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom1[k], Dom1cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom1[k] != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1[k] << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom2[k], Dom2cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom2[k] != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2[k] << "." << std::endl;
                        }
                    }

                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-4.3) TestPattern(PatBurst_Match_CLoop_Fail) - Each Iteration\n"));
                    }
                }
                walk_periods.Restore(false);
            } // for j
        } // for k

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (V-4.3) TestPattern(PatBurst_Match_CLoop_Fail)\n"));
        }
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test V-4) Match CLoop Tests" << std::endl;
} // TEST(PHX_Match_CLoop_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Match_Jmp_Test)
{
    if ((hut_debug_code & RUN_Match_Jmp_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-5.1) Match (Jmp) Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-5.1) Match (Jmp) Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);
    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-5.1) TestPattern(PatBurst_Match_Jmp)" << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Match_Jmp";

        for (int j=0; j<numRuns; j++)
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {

                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);

                DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, false);
                CHECK(FlagStatus == false);
                if (FlagStatus != false) {
                    std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= true"
                              << ".  Expected = false. " << std::endl;
                }

                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_PASS." << std::endl;
                    }
                }

                int expectedCycleCount_Dom1 = (15+7 + (124+7) + 8 + (224+7) + 3 + 16*8 + 2) * 2 * 8;
                int expectedCycleCount_Dom2 = expectedCycleCount_Dom1/2;

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                if (expectedCycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                }

                int expectedCycleCount_inhibit_Dom1 = (16 + 91+3 + 1) * 2 * 8;
                int expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

                UnsignedM cycleCount_inhibit_API;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1);
                CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit_API);
                if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                              << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                    if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                    if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-5.1) TestPattern(PatBurst_Match_Jmp) - Each Iteration\n"));
                }
            }
            walk_periods.Restore(false);
        } // for j
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-5.2) TestPattern(PatBurst_Match_Jmp_FuncFail)" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        BurstName = "PatBurst_Match_Jmp_FuncFail";

        for (int j=0; j<numRuns; j++)
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {

                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);

                DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, true);
                CHECK(FlagStatus == true);
                if (FlagStatus != true) {
                    std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= false"
                              << ".  Expected = true. " << std::endl;
                }

                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_FAIL);
                if (resultM != TM_FAIL) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                  << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                  << ".  Expected = TM_FAIL." << std::endl;
                    }
                }

                int expectedCycleCount_Dom1 = (15+7 + (124+7) + 8 + (224+7) + 3 + 16*8 + 2) * 2 * 8;
                int expectedCycleCount_Dom2 = expectedCycleCount_Dom1/2;

                UnsignedM cycleCount_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1);
                CHECK_EQUAL(expectedCycleCount_Dom1, cycleCount_API);
                if (expectedCycleCount_Dom1 != cycleCount_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                              << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                }

                int expectedCycleCount_inhibit_Dom1 = (16 + 91+3 + 1) * 2 * 8;
                int expectedCycleCount_inhibit_Dom2 = expectedCycleCount_inhibit_Dom1/2;

                UnsignedM cycleCount_inhibit_API;
                DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1);
                CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, cycleCount_inhibit_API);
                if (expectedCycleCount_inhibit_Dom1 != cycleCount_inhibit_API) {
                    std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                              << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                }

                if (IsOnTester()) {
                    int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom1, Dom1cycleCount);
                    if (expectedCycleCount_Dom1 != Dom1cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_Dom2, Dom2cycleCount);
                    if (expectedCycleCount_Dom2 != Dom2cycleCount) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2 << "." << std::endl;
                    }

                    int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1 << "." << std::endl;
                    }
                    int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                    if (expectedCycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                        std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2 << "." << std::endl;
                    }
                }

                PinML fail_pins("PB_Pins");

                UnsignedM1D expectedFailCount;
                expectedFailCount.Resize(fail_pins.GetNumPins(), 0);

                expectedFailCount.SetValue(0, 2); // PB_00
                expectedFailCount.SetValue(1, 4); // PB_01
                expectedFailCount.SetValue(2, 2); // PB_02
                expectedFailCount.SetValue(5, 2); // PB_05
                expectedFailCount.SetValue(6, 2); // PB_06
                expectedFailCount.SetValue(7, 2); // PB_07

                int pin_index = 0;
                for (PinMLIter pin_iter = fail_pins.Begin(); !pin_iter.End(); ++pin_iter, ++pin_index) {
                    UnsignedM PinFailCount = 0;                        
                    DIGITAL.ReadCounter((*pin_iter), DIGITAL_FAIL_COUNTER, PinFailCount, expectedFailCount[pin_index]);    
                    CHECK_EQUAL(PinFailCount, expectedFailCount[pin_index]);       
                    if (PinFailCount != expectedFailCount[pin_index]) {
                        std::cout << "    ERROR: Pin Fail Count mismatch! Pin = " << (*pin_iter).GetName() << ", PinFailCount = " << PinFailCount << ".  Expected = " << expectedFailCount[pin_index] << "." << std::endl;
                    }

                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-4.2) TestPattern(PatBurst_Match_CLoop_FuncFail) - Each Loop Iteration\n"));
                }
            }
            walk_periods.Restore(false);
        } // for j
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-5.3) TestPattern(PatBurst_Match_Jmp_Fail)" << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        int numBursts = 2;
        const char* burstNames[] = {"PatBurst_Match_Jmp_Fail_Dom1", "PatBurst_Match_Jmp_Fail_Dom2"};

        int expectedCycleCount_Dom1[] = { (15+7 + (124+7) + 8 + (224+7) + 3 + 16*8 + 2) * 2 * 8,
                                          (15+7 + (124+7) + 8 + (224+7) + 3 + 16*8 + 2) * 2 * 8 };
        int expectedCycleCount_Dom2[] = { expectedCycleCount_Dom1[0]/2, expectedCycleCount_Dom1[1]/2 };

        int expectedCycleCount_inhibit_Dom1[] = {  (16 + 192+3 + 1) * 2 * 8,  
                                                   (16 + 192+3 + 1) * 2 * 8 };
        int expectedCycleCount_inhibit_Dom2[] = {  expectedCycleCount_inhibit_Dom1[0]/2, expectedCycleCount_inhibit_Dom1[1]/2 };

        for (int k=0; k<numBursts; k++)
        {
            int j=0;
//          for (int j=0; j<numRuns; j++)  // Not repeating Timeout Conditions
//          {
                Search walk_periods;
                Axis axis_per = Axis::Find("Axis_per");
                walk_periods.SetAxis(axis_per);
                int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
                SiteIter site_iter = ActiveSites.Begin();
                SITE first_active_site = *site_iter;

                for (int ii=0; ii<= num_steps; ++ii) {

                    if (hut_debug_code & RUN_Shmoo_TESTS) {
                        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                        CHECK(execute_result == SEARCH_NO_ERRORS);

                        char buff[1024];
                        FloatM tper_floatM = axis_per.GetValue(ii);
                        double tper_value = double(tper_floatM[first_active_site]);
                        sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                        DLOG.Text (buff);
                    }

                    const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                    const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                    const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                    const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                    std::cout << "\n       " << burstNames[k] << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                             << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                             << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                             << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                             << ", Run " << j << "..." << std::endl;

                    resultM = DIGITAL.TestPattern(burstNames[k], true, TM_TIMEOUT);

                    // when TM_TIMEOUT happens, the pattern would abort.  There is no way to determine whether the pattern would
                    //    abort within MatchLoop (inhibit cyle count) or outside (cycle count).
/*
                    DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, FlagStatus, false);
                    CHECK(FlagStatus == false);
                    if (FlagStatus != false) {
                        std::cout << "    ERROR: ReadFlag(DIGITAL_FLAG_FAIL))= true"
                                  << ".  Expected = false. " << std::endl;
                    }
*/
                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_TIMEOUT);
                    if (resultM != TM_TIMEOUT) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_TIMEOUT." << std::endl;
                        }
                    }
                    // when TM_TIMEOUT happens, the pattern would abort.  There is no way to determine whether the pattern would
                    //    abort within MatchLoop (inhibit cyle count) or outside (cycle count).

/*
                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, expectedCycleCount_Dom1[k]);
                    CHECK_EQUAL(expectedCycleCount_Dom1[k], cycleCount_API);
                    if (expectedCycleCount_Dom1[k] != cycleCount_API) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                  << ".  Expected = " << expectedCycleCount_Dom2[k] << "." << std::endl;
                    }

                    UnsignedM cycleCount_inhibit_API;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit_API, expectedCycleCount_inhibit_Dom1[k]);
                    CHECK_EQUAL(expectedCycleCount_inhibit_Dom1[k], cycleCount_inhibit_API);
                    if (expectedCycleCount_inhibit_Dom1[k] != cycleCount_inhibit_API) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit_API
                                  << ".  Expected = " << expectedCycleCount_inhibit_Dom1[k] << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        CHECK_EQUAL(expectedCycleCount_Dom1[k], Dom1cycleCount);
                        if (expectedCycleCount_Dom1[k] != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << expectedCycleCount_Dom1[k] << "." << std::endl;
                        }
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(expectedCycleCount_Dom2[k], Dom2cycleCount);
                        if (expectedCycleCount_Dom2[k] != Dom2cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << expectedCycleCount_Dom2[k] << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom1[k], Dom1cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom1[k] != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom1[k] << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(expectedCycleCount_inhibit_Dom2[k], Dom2cycleCount_inhibit);
                        if (expectedCycleCount_inhibit_Dom2[k] != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << expectedCycleCount_inhibit_Dom2[k] << "." << std::endl;
                        }
                    }
*/
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-5.2) TestPattern(PatBurst_Match_Jmp) - Each Iteration\n"));
                    }
                }
                walk_periods.Restore(false);
//          } // for j
        } // for k
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test V-5.3) Match Jmp Fail Tests" << std::endl;
} // TEST(PHX_Match_Jmp_Test)


//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_Kap_Test)
{
    if ((hut_debug_code & RUN_Kap_TESTS) == 0) {
        std::cout << std::endl << "Skipping (Test V-6) Kap Tests" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of (Test V-6) Kap Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroup1__0","MaskTiming", "MaskLevels", "Levels0", "PatSetup1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   

    PinML test_pins("TPins");
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins(test_pins);   
    //////////////////////////////////////////////////////////////////////////////////////////////////////

    PinML dom1_pins("PB_Pins+PD_Pins");
    PinML dom2_pins("PA_Pins+PC_Pins");

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(1);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test V-6) TestPattern(PatBurst_Func)" << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        for (int j=0; j<numRuns; j++) // Repeat the same test
        {
            Search walk_periods;
            Axis axis_per = Axis::Find("Axis_per");
            walk_periods.SetAxis(axis_per);
            int num_steps = (hut_debug_code & RUN_Shmoo_TESTS) ? walk_periods.GetNumberOfSteps() : 0;
            SiteIter site_iter = ActiveSites.Begin();
            SITE first_active_site = *site_iter;

            for (int ii=0; ii<= num_steps; ++ii) {
                if (hut_debug_code & RUN_Shmoo_TESTS) {
                    SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
                    CHECK(execute_result == SEARCH_NO_ERRORS);

                    char buff[1024];
                    FloatM tper_floatM = axis_per.GetValue(ii);
                    double tper_value = double(tper_floatM[first_active_site]);
                    sprintf (buff, "  Period walk step: %3d, period value: %fns, frequency: %fMHz", ii, tper_value * 1e9, 1e-6 / tper_value);
                    DLOG.Text (buff);
                }

                BurstName = "PatBurst_Func";

                const Expression dom1_per_expr = Expression::Find("W0_Dom1_per");
                const Expression dom1_freq_expr = Expression::Find("W0_Dom1_freq");
                const Expression dom2_per_expr = Expression::Find("W0_Dom2_per");
                const Expression dom2_freq_expr = Expression::Find("W0_Dom2_freq");
                std::cout << "\n       " << BurstName << ", Dom1 Period:" << dom1_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom1_freq_expr.GetDisplayString() 
                                                      << ", Dom2 Period:" << dom2_per_expr.GetDisplayString() 
                                                      << ", Freq:" << dom2_freq_expr.GetDisplayString()
                                                      << ", Run " << j << "..." << std::endl;

                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                CHECK(status == DIGITAL_PATTERN_IDLE);

                DIGITAL.SetActiveKeepAlivePattern("Pat_Kap");

                BurstName = "PatBurst_Func";
                const int32 PatBurst_Func_CycleCount_Dom1 = (15+7 + 7+10 + 16*8 + 6) * 2 * 8;
                const int32 PatBurst_Func_CycleCount_Dom2 = PatBurst_Func_CycleCount_Dom1 / 2;

                const int32 PatBurst_Func_CycleCount_inhibit_Dom1 = 0;
                const int32 PatBurst_Func_CycleCount_inhibit_Dom2 = PatBurst_Func_CycleCount_inhibit_Dom1 / 2;

                // 1) into KAP
                {
                    //std::cout << "into_KAP: before Burst" << std::endl;
                    resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                    }

                    //std::cout << "into_KAP: after Burst" << std::endl;

                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                    CHECK(status == DIGITAL_PATTERN_KAP);

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                    if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                        if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                        if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                        }
                    }
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-6) TestPattern - into KAP\n"));
                    }
                }

                // 2) from KAP
                {

                    //std::cout << "from_KAP: before Burst" << std::endl;
                    resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                    }
                    //std::cout << "from_KAP: after Burst" << std::endl;

                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                    CHECK(status == DIGITAL_PATTERN_KAP);

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                    if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                        if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                        if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                        }
                    }
                    if (RunTime.BreakpointActive("AfterTest")) {
                        RunTime.Breakpoint("AfterTest", StringS("After (V-6) TestPattern - from KAP)\n"));
                    }
                }

                // 3) clear KAP
                DIGITAL.ClearActiveKeepAlivePattern();
                DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
                CHECK(status == DIGITAL_PATTERN_KAP);
                //std::cout << "clear_KAP" << std::endl;

                // 4) verify KAP clear
                {
                    //std::cout << "clear_KAP: before Burst" << std::endl;
                    resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                    CHECK(resultM == TM_PASS);
                    if (resultM != TM_PASS) {
                        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = "
                                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                      << ".  Expected = TM_PASS." << std::endl;
                        }
                    }
                    //std::cout << "clear_KAP: after Burst" << std::endl;

                    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
                    CHECK(status == DIGITAL_PATTERN_IDLE);

                    UnsignedM cycleCount_API;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_API, PatBurst_Func_CycleCount_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, cycleCount_API);
                    if (PatBurst_Func_CycleCount_Dom1 != cycleCount_API) {
                            std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_API
                                      << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                    }

                    UnsignedM cycleCount_inhibit;
                    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycleCount_inhibit, PatBurst_Func_CycleCount_inhibit_Dom1);
                    CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, cycleCount_inhibit);
                    if (PatBurst_Func_CycleCount_inhibit_Dom1 != cycleCount_inhibit) {
                        std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cycleCount_inhibit
                                  << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                    }

                    if (IsOnTester()) {
                        int32 Dom1cycleCount = GetMP1CycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom1, Dom1cycleCount);
                        if (PatBurst_Func_CycleCount_Dom1 != Dom1cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 cycle count = " << Dom1cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount = GetMP1CycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_Dom2, Dom2cycleCount);
                        if (PatBurst_Func_CycleCount_Dom2 != Dom2cycleCount) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 cycle count = " << Dom2cycleCount << ".  Expected = " << PatBurst_Func_CycleCount_Dom2 << "." << std::endl;
                        }

                        int32 Dom1cycleCount_inhibit = GetMP1InhibitCycleCount(dom1_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom1, Dom1cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom1 != Dom1cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain1 inhibit cycle count = " << Dom1cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom1 << "." << std::endl;
                        }
                        int32 Dom2cycleCount_inhibit = GetMP1InhibitCycleCount(dom2_pins);
                        CHECK_EQUAL(PatBurst_Func_CycleCount_inhibit_Dom2, Dom2cycleCount_inhibit);
                        if (PatBurst_Func_CycleCount_inhibit_Dom2 != Dom2cycleCount_inhibit) {
                            std::cout << "    ERROR: Normal burst (TestPattern) MP1 Domain2 inhibit cycle count = " << Dom2cycleCount_inhibit << ".  Expected = " << PatBurst_Func_CycleCount_inhibit_Dom2 << "." << std::endl;
                        }
                    }
                }  // 4

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (V-6) TestPattern - End\n"));
                }
            } // num_steps
            walk_periods.Restore(false);
        } // j
    }

    DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

    std::cout << std::endl << "End of (Test V-6) Kap Tests" << std::endl;
} // TEST(PHX_Kap_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------


