////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2015 ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MP1066AlignMatchTestLIB.cpp
//
// Description:
//      Hardware unit test for testing the ALIGN and SPMATCH opcodes at 
//      rates up to 1066Mb
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"

const int SPMATCH_CMP = 0;
const int SPMATCH_CMP_DRV = 1;
const int SPMATCH_NONE = 2;
const int TERM_IDLE = 0;
const int TERM_KA = 1;

using namespace LTXC::PHX_MP1;

static StringS ActiveBurst;
static IntS MinorId (100);
static int period_walk_start_step = -1;
static int period_walk_stop_step = -1;

//----------------------------------------------------------------------------

static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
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

bool TestPatternBurst (const StringS BurstName,
                       const TMResultM ExpectedBurstResult,
                       const UnsignedM ExpectedTestCount,
                       const DigitalPatternStatusM ExpectedPatternStatus = DIGITAL_PATTERN_IDLE)
{

    bool suppress_dlog = false;
    OpVar op_var = OpVar::Find("SuppressDLOG");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true))
            suppress_dlog = true;
    }

    bool ret = true;
    ActiveBurst = BurstName;
    StringS DlogMessage (BurstName);
    if (ExpectedBurstResult == TM_FAIL)
        DlogMessage += " ForcedFail";
    DlogMessage += " ";

    TMResultM ActualBurstResult = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    if ((suppress_dlog == false) || (ActualBurstResult != ExpectedBurstResult))
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), ActualBurstResult, DlogMessage, UTL_VOID, UTL_VOID, MinorId, ExpectedBurstResult == TM_PASS ? ER_PASS : ER_FAIL);

    if (IsOnTester() == true) {
        if (ActualBurstResult != ExpectedBurstResult)
            ret = false;
    }
    else {
        if (ActualBurstResult != TM_PASS)
            ret = false;
    }

    UnsignedM ActualTestCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ActualTestCount, ExpectedTestCount);
    DlogMessage = BurstName;
    DlogMessage += " CycleCount";
    if ((suppress_dlog == false) || (ActualTestCount != ExpectedTestCount)) // suppress the datalogger unless the test fails
        DLOG.Value (ActualTestCount, ExpectedTestCount, ExpectedTestCount, UTL_VOID, DlogMessage, UTL_VOID, UTL_VOID, MinorId);

    if (ActualTestCount != ExpectedTestCount)
        ret = false;

    DlogMessage = BurstName;
    if (ExpectedPatternStatus == DIGITAL_PATTERN_IDLE)
        DlogMessage += " PatternStatus IDLE";
    else if (ExpectedPatternStatus == DIGITAL_PATTERN_KAP)
        DlogMessage += " PatternStatus KAP";

    DigitalPatternStatusM ActualPatternStatus;
    DIGITAL.ReadPatternStatus(ActualPatternStatus, ExpectedPatternStatus);
    if ((suppress_dlog == false) || (ActualPatternStatus != ExpectedPatternStatus)) // suppress the datalogger unless the test fails
        TMResultM PatternStatusResult = DLOG.Value (ActualPatternStatus, ExpectedPatternStatus, ExpectedPatternStatus, UTL_VOID, DlogMessage, UTL_VOID, UTL_VOID, MinorId);

    if (ActualPatternStatus != ExpectedPatternStatus)
        ret = false;

    return ret;
}

//----------------------------------------------------------------------------

int ConvertHWOffset (int offset)
{
    switch (offset) {
        case 0:
            return 0;
        case 1:
            return 7;
        case 2:
            return 6;
        case 3:
            return 5;
        case 4:
            return 4;
        case 5:
            return 3;
        case 6:
            return 2;
        case 7:
            return 1;
        default:
            break;
    }
    return -1;
}

//----------------------------------------------------------------------------

bool CheckSPMatchResult(const PinML& pins, int expected_mode, int expected_num_entries, int read_loc, 
                        bool expected_result, int expected_min_offset, int expected_max_offset)
{
    bool result = true;

    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);

    if (expected_mode != SPMATCH_NONE) {
        int actual_mode = reg.read(SEG1::PAT::MATCH_FND_CSR);
        if ((actual_mode & SEG1::PAT::MATCH_FND_CSR_TX_COR_BYPASS) == 0) {
            if (expected_mode != SPMATCH_CMP_DRV) {
                printf ("SPMatch is setup for mode: \"SPMATCH_CMP_DRV\", expected mode: \"SPMATCH_CMP\" (reg: 0x%x)\n", actual_mode);
                result = false;
            }
        }
        else {
            if (expected_mode != SPMATCH_CMP) {
                printf ("SPMatch is setup for mode: \"SPMATCH_CMP\", expected mode: \"SPMATCH_CMP_DRV\" (reg: 0x%x)\n", actual_mode);
                result = false;
            }
        }
    }

    if (IsOnTester() == true) {
        int actual_num_entries = reg.read(SEG1::PAT::MATCH_FND_P) & SEG1::PAT::MATCH_FND_P_ADR;
        if (expected_num_entries != actual_num_entries) {
            printf ("SPMatch hardware registered %d log location, expected %d locations\n", actual_num_entries, expected_num_entries);
            result = false;
        }

        if ((result == true) && (read_loc != -1)) {
            if (read_loc < actual_num_entries) {
                reg.write(SEG1::PAT::MATCH_FND_P, (SEG1::PAT::MATCH_FND_P_ADR_WE | read_loc));
                int reg_val = reg.read(SEG1::PAT::MATCH_FND_DAT);
                if ((reg_val & SEG1::PAT::MATCH_FND_DAT_STAT) == true) {
                    // SPMatch passed
                    if (expected_result == true) {
                        // SPMatch passed and the test expected a pass
                        if (OpVar::Find("CheckMatchOffset").GetContent().GetBoolValue() == true) {
                            int hw_offset = (reg_val & SEG1::PAT::MATCH_FND_DAT_OS) >> SEG1::PAT::MATCH_FND_DAT_OS_OFFSET;
                            int actual_offset = ConvertHWOffset (hw_offset);

                            bool offset_failed = false;
                            if ((expected_min_offset != -1) && (actual_offset < expected_min_offset))
                                offset_failed = true;
                            if ((expected_max_offset != -1) && (actual_offset > expected_max_offset))
                                offset_failed = true;
                            if (offset_failed == true) {
                                printf ("SPMatch offset failed for location: %d. Expected min offset: %d, actual offset: %d, Expected max offset: %d (hw offset: %d, reg: 0x%x)\n",
                                        read_loc, expected_min_offset, actual_offset, expected_max_offset, hw_offset, reg_val);
                                result = false;
                            }
                        }
                    }
                    else {
                        // SPMatch passed, but the test expected a fail
                        printf ("SPMatch result failed. Test expected a SPMatch-Fail; however, pattern yielded a SPMatch-Pass. Location: %d, reg: 0x%x\n", read_loc, reg_val);
                        result = false;
                    }
                }
                else {
                    if (expected_result == true) {
                        // SPMatch failed, but the test expected a pass
                        printf ("SPMatch result failed. Test expected a SPMatch-Pass; however, pattern yielded a SPMatch-Fail. Location: %d, reg: 0x%x\n", read_loc, reg_val);
                        result = false;
                    }
                }
            }
            else {
                printf ("SPMatch hardware registered %d log locations, requested location of %d was not captured\n", actual_num_entries, read_loc);
                result = false;
            }
        }
        // restore the pointer
        reg.write(SEG1::PAT::MATCH_FND_P, (SEG1::PAT::MATCH_FND_P_ADR_WE | actual_num_entries));
    }
    return result;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1612, 1, 100))); // DMDx_Native_AUT
}

//----------------------------------------------------------------------------

TEST(RunFocusCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Focus Calibration                         " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MP1066AlignMatchTestHUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);

    OpVar op_var = OpVar::Find("PeriodWalkStartStep");
    if (op_var.Valid()) {
	const Expression expr = op_var.GetContent();
	period_walk_start_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("PeriodWalkStopStep");
    if (op_var.Valid()) {
	const Expression expr = op_var.GetContent();
	period_walk_stop_step = (expr.GetValue()).GetIntS();
    }
}

//----------------------------------------------------------------------------

TEST(BasicFunctionalBurstSTD)
{
    // This test is to validate that the fixture is setup properly. It uses a 
    // Single Time Domain (STD) PatternSetup with the board-2-board loopback
    // test fixture.
    OpVar op_var = OpVar::Find("En_BasicFunctionalBurstSTD");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstSTD Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing Basic Functional Burst (STD)            " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("STDTestFunc__0", "MaskTiming", "MaskLevels", "BasicLevels", "STDPSetup_Func");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BurstBasicFunc";

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int period_steps[] = { 0, 64, 128, 192 }; // corresponding step values in axis object "Axis_tper" for data rates 533Mb, 640Mb, 800Mb, and 1066Mb
    for (int ii=0; ii<sizeof(period_steps)/sizeof(int); ++ii) {
        CHECK(period_steps[ii] <= num_steps);
        SearchErrorsS execute_result = walk_periods.ExecuteStep(period_steps[ii]);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        FloatM tper_floatM = axis_tper.GetValue(period_steps[ii]);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff[4096];
        sprintf (buff, "%s Per: %2.4fns", (const char *)ActiveBurst, tper_value * 1e9);

        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, StringS(buff), UTL_VOID, UTL_VOID, MinorId, ER_PASS);
        CHECK(resultM == TM_PASS);

	PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
        bool SPMatchResult = CheckSPMatchResult(pins, SPMATCH_NONE, 0, -1, true, -1, -1);
        CHECK(SPMatchResult == true);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(BasicFunctionalBurstMTD)
{
    // Similiar to the "BasicFunctionalBurstSTD" above, this test is used to 
    // validate a functional burst using the board-2-board loopback test
    // fixture. This test uses a Multi Time Domain (MTD) PatternSetup.

    OpVar op_var = OpVar::Find("En_BasicFunctionalBurstMTD");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstMTD Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing Basic Functional Burst (MTD)            " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP0_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP0_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BurstBasicFunc";

    DigitalPatternStatusM pattern_status;
    DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
    CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int period_steps[] = { 0, 64, 128, 192 }; // corresponding step values in axis object "Axis_tper" for data rates 533Mb, 640Mb, 800Mb, and 1066Mb
    for (int ii=0; ii<sizeof(period_steps)/sizeof(int); ++ii) {
        CHECK(period_steps[ii] <= num_steps);
        SearchErrorsS execute_result = walk_periods.ExecuteStep(period_steps[ii]);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        char buff[4096];
        FloatM tper_floatM = axis_tper.GetValue(period_steps[ii]);
        double tper_value = double(tper_floatM[first_active_site]);
        sprintf (buff, "%s     Per: %2.4fns", (const char *)ActiveBurst, tper_value * 1e9);

        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, StringS(buff), UTL_VOID, UTL_VOID, MinorId, ER_PASS);
        CHECK(resultM == TM_PASS);
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
        bool SPMatchResult = CheckSPMatchResult(pins, SPMATCH_NONE, 0, -1, true, -1, -1);
        CHECK(SPMatchResult == true);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);

        // Keep alive will be used in the subsequent tests. Perform a simple validation 
        // of the KAP functionality
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatMTDKAP"));
        sprintf (buff, "%s KAP Per: %2.4fns", (const char *)ActiveBurst, tper_value * 1e9);
        resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, StringS(buff), UTL_VOID, UTL_VOID, MinorId, ER_PASS);
        CHECK(resultM == TM_PASS);
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_KAP);
        CHECK(pattern_status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);
    }
}

//----------------------------------------------------------------------------

TEST(SPMatchCmp)
{
    OpVar op_var = OpVar::Find("En_SPMatchCmp");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** SPMatchCmp Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test SPMATCH-CPM Micro Instructions               " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP0_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP0_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("SPMatchCmp");

    // Run a pattern containing a single SPMATCH opcode. Walk each of the
    // offsets 0-7 using data rates from 533Mb to 1066Mb

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);
        
        FloatM tper_floatM = axis_tper.GetValue(ii); // Obtain the current period / data rate
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // --------------------------------------------------------
        // Run patterns containing a single SPMATCH_CMP instruction
        // --------------------------------------------------------
	ActiveBurst = "BurstSPMatchCmp_Offset_0";
        bool burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_1";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 1, 1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_3";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 3, 3);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 4, 4);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

        // ---------------------------------------------------------------
        // Check out of range condition (offsets >= 8) for SPMatch. Expect
        // failing pattern condition (due to functial strobe fails)
        // ---------------------------------------------------------------
	ActiveBurst = "BurstSPMatchCmp_Offset_8";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, false, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_9";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 56);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, false, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

        // -------------------------------------------------------------------------------------
        // Run SPMATCH with Keep alive. The check (via the pattern result) is to ensure
        // that the result of the SPMATCH is carried forward in the subsequent pattern execution
        // -------------------------------------------------------------------------------------
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatMTDKAP"));
	ActiveBurst = "BurstSPMatchCmp_Offset_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DigitalPatternStatusM pattern_status;
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_1";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 1, 1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_1";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 1, 1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_3";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 3, 3);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_3";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 3, 3);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 4, 4);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 4, 4);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

        // ---------------------------------------------------------------------------------------------------
        // Make sure that the logic in these patterns are correct by running a SPMatch pattern
        // with an offset of X, terminate to KA, then run a diag pattern with a built in offset of Y.
        // The pattern with the offset of Y should fail. The code below uses a:
        //    Run a pattern with SPMATCH with an offset of 5 (X), terminate in KA
        //    Run a pattern without SPMATCH with an offset of 4 (Y), terminate to KA (this burst should fail)
        // Followed by:
        //    Run a pattern with SPMATCH with an offset of 5 (X), terminate in KA
        //    Run a pattern without SPMATCH with an offset of 6 (Y), terminate to KA (this burst should fail)
        // ---------------------------------------------------------------------------------------------------
	ActiveBurst = "BurstSPMatchCmp_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

	ActiveBurst = "BurstSPMatchCmp_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 56, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	ActiveBurst = "BurstPostSPMatchCmp_Offset_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 32, DIGITAL_PATTERN_KAP);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern(); // stop the KAP pattern
        DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        CHECK(pattern_status == DIGITAL_PATTERN_IDLE);

        // ---------------------------------------------------------
        // Run patterns containing multiple SPMATCH_CMP instructions
        // ---------------------------------------------------------
	ActiveBurst = "BurstSPMatchCmp_Offset_0_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 0, 0);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_1";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 1, 1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_3";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 3, 3);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 4, 4);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_4_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 4, 4);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_7_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 7, 7);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_3_8";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, true, 3, 3);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, false, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmp_Offset_9_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 96);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 0, false, -1, -1);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 2, 1, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(AlignCP0)
{
    OpVar op_var = OpVar::Find("En_AlignCP0");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** AlignCP0 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test ALIGN CP0 Micro Instructions                 " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP0_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP0_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("AlignCP0");
    StringS BreakPointName_OnFail ("AlignCP0_OnFail");
    RunTime.RegisterBreakpoint(BreakPointName);
    RunTime.RegisterBreakpoint(BreakPointName_OnFail);

    struct period_steps_struct {
        int begin_step;
        int end_step;
        const char *pattern1;
        const char *pattern2;
        int cycle_count;
    };
    struct period_steps_struct period_steps[] = {
        {    0,    0,  "BurstCP0Align_Offset_2_533",  "BurstCP0Align_Offset_6_533",  160136 },
        {    1,   64,  "BurstCP0Align_Offset_2_640",  "BurstCP0Align_Offset_6_640",  192136 },
        {   65,  128,  "BurstCP0Align_Offset_2_800",  "BurstCP0Align_Offset_6_800",  240136 },
        {  129,  192,  "BurstCP0Align_Offset_2_1066", "BurstCP0Align_Offset_6_1066", 320136 }
    };

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        StringS Pattern1 (UTL_VOID);
        StringS Pattern2 (UTL_VOID);
        UnsignedM ExpectedTestCount (0);
        for (int jj=0; jj<sizeof(period_steps)/sizeof(period_steps_struct); ++jj) {
            if ((ii >= period_steps[jj].begin_step) && (ii <= period_steps[jj].end_step)) {
                Pattern1 = period_steps[jj].pattern1;
                Pattern2 = period_steps[jj].pattern2;
                ExpectedTestCount = period_steps[jj].cycle_count;
                break;
            }
        }

        // Obtain the current period / data rate
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // PWT programs the strobe compare value to drive_offset + tper/2. The ALIGN opcode 
        // will remove the drive_offset, as it re-establishes a new (virtual) T0, therefore,
        // the strobe value needs to be re-programmed to the center of the eye (tper * 0.5).
        DIGITAL.AdjustTiming (pins, "WaveformTable_MTD.WTR0.Compare.Data", tper_floatM /2);

        bool burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(AlignCP1)
{
    OpVar op_var = OpVar::Find("En_AlignCP1");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** AlignCP1 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test ALIGN CP1 Micro Instructions                 " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP1_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP1_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("AlignCP1");
    StringS BreakPointName_OnFail ("AlignCP1_OnFail");
    RunTime.RegisterBreakpoint(BreakPointName);
    RunTime.RegisterBreakpoint(BreakPointName_OnFail);

    struct period_steps_struct {
        int begin_step;
        int end_step;
        const char *pattern1;
        const char *pattern2;
        int cycle_count;
    };
    struct period_steps_struct period_steps[] = {
        {    0,    0,  "BurstCP1Align_Offset_2_533",  "BurstCP1Align_Offset_6_533",  160136 },
        {    1,   64,  "BurstCP1Align_Offset_2_640",  "BurstCP1Align_Offset_6_640",  192136 },
        {   65,  128,  "BurstCP1Align_Offset_2_800",  "BurstCP1Align_Offset_6_800",  240136 },
        {  129,  192,  "BurstCP1Align_Offset_2_1066", "BurstCP1Align_Offset_6_1066", 320136 }
    };

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        StringS Pattern1 (UTL_VOID);
        StringS Pattern2 (UTL_VOID);
        UnsignedM ExpectedTestCount (0);
        for (int jj=0; jj<sizeof(period_steps)/sizeof(period_steps_struct); ++jj) {
            if ((ii >= period_steps[jj].begin_step) && (ii <= period_steps[jj].end_step)) {
                Pattern1 = period_steps[jj].pattern1;
                Pattern2 = period_steps[jj].pattern2;
                ExpectedTestCount = period_steps[jj].cycle_count;
                break;
            }
        }

        // Obtain the current period / data rate
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // PWT programs the strobe compare value to drive_offset + tper/2. The ALIGN opcode 
        // will remove the drive_offset, as it re-establishes a new (virtual) T0, therefore,
        // the strobe value needs to be re-programmed to the center of the eye (tper * 0.5).
        DIGITAL.AdjustTiming (pins, "WaveformTable_MTD.WTR0.Compare.Data", tper_floatM /2);

        bool burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(AlignCP2)
{
    OpVar op_var = OpVar::Find("En_AlignCP2");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** AlignCP2 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test ALIGN CP2 Micro Instructions                 " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP2_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP2_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("AlignCP2");
    StringS BreakPointName_OnFail ("AlignCP2_OnFail");
    RunTime.RegisterBreakpoint(BreakPointName);
    RunTime.RegisterBreakpoint(BreakPointName_OnFail);

    struct period_steps_struct {
        int begin_step;
        int end_step;
        const char *pattern1;
        const char *pattern2;
        int cycle_count;
    };
    struct period_steps_struct period_steps[] = {
        {    0,    0,  "BurstCP2Align_Offset_2_533",  "BurstCP2Align_Offset_6_533",  160136 },
        {    1,   64,  "BurstCP2Align_Offset_2_640",  "BurstCP2Align_Offset_6_640",  192136 },
        {   65,  128,  "BurstCP2Align_Offset_2_800",  "BurstCP2Align_Offset_6_800",  240136 },
        {  129,  192,  "BurstCP2Align_Offset_2_1066", "BurstCP2Align_Offset_6_1066", 320136 }
    };

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        StringS Pattern1 (UTL_VOID);
        StringS Pattern2 (UTL_VOID);
        UnsignedM ExpectedTestCount (0);
        for (int jj=0; jj<sizeof(period_steps)/sizeof(period_steps_struct); ++jj) {
            if ((ii >= period_steps[jj].begin_step) && (ii <= period_steps[jj].end_step)) {
                Pattern1 = period_steps[jj].pattern1;
                Pattern2 = period_steps[jj].pattern2;
                ExpectedTestCount = period_steps[jj].cycle_count;
                break;
            }
        }

        // Obtain the current period / data rate
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // PWT programs the strobe compare value to drive_offset + tper/2. The ALIGN opcode 
        // will remove the drive_offset, as it re-establishes a new (virtual) T0, therefore,
        // the strobe value needs to be re-programmed to the center of the eye (tper * 0.5).
        DIGITAL.AdjustTiming (pins, "WaveformTable_MTD.WTR0.Compare.Data", tper_floatM /2);

        bool burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(AlignCP3)
{
    OpVar op_var = OpVar::Find("En_AlignCP3");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** AlignCP3 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test ALIGN CP3 Micro Instructions                 " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP3_SPMCmp__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP3_SPMCmp");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("AlignCP3");
    StringS BreakPointName_OnFail ("AlignCP3_OnFail");
    RunTime.RegisterBreakpoint(BreakPointName);
    RunTime.RegisterBreakpoint(BreakPointName_OnFail);

    struct period_steps_struct {
        int begin_step;
        int end_step;
        const char *pattern1;
        const char *pattern2;
        int cycle_count;
    };
    struct period_steps_struct period_steps[] = {
        {    0,    0,  "BurstCP3Align_Offset_2_533",  "BurstCP3Align_Offset_6_533",  160136 },
        {    1,   64,  "BurstCP3Align_Offset_2_640",  "BurstCP3Align_Offset_6_640",  192136 },
        {   65,  128,  "BurstCP3Align_Offset_2_800",  "BurstCP3Align_Offset_6_800",  240136 },
        {  129,  192,  "BurstCP3Align_Offset_2_1066", "BurstCP3Align_Offset_6_1066", 320136 }
    };

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        StringS Pattern1 (UTL_VOID);
        StringS Pattern2 (UTL_VOID);
        UnsignedM ExpectedTestCount (0);
        for (int jj=0; jj<sizeof(period_steps)/sizeof(period_steps_struct); ++jj) {
            if ((ii >= period_steps[jj].begin_step) && (ii <= period_steps[jj].end_step)) {
                Pattern1 = period_steps[jj].pattern1;
                Pattern2 = period_steps[jj].pattern2;
                ExpectedTestCount = period_steps[jj].cycle_count;
                break;
            }
        }

        // Obtain the current period / data rate
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // PWT programs the strobe compare value to drive_offset + tper/2. The ALIGN opcode 
        // will remove the drive_offset, as it re-establishes a new (virtual) T0, therefore,
        // the strobe value needs to be re-programmed to the center of the eye (tper * 0.5)
        DIGITAL.AdjustTiming (pins, "WaveformTable_MTD.WTR0.Compare.Data", tper_floatM /2);

        bool burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern1, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        burst_result = TestPatternBurst (Pattern2, TM_PASS, ExpectedTestCount);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);
    }
}

//----------------------------------------------------------------------------

TEST(BasicFunctionalBurstMTD2)
{
    // Similiar to the "BasicFunctionalBurstSTD" above, this test is used to 
    // validate a functional burst using the board-2-board loopback test
    // fixture. This test uses a Multi Time Domain (MTD) PatternSetup.

    OpVar op_var = OpVar::Find("En_BasicFunctionalBurstMTD2");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstMTD2 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing Basic Functional Burst (MTD, SPMCmpDrv) " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP0_SPMCmpDrv__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP0_SPMCmpDrv");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    ActiveBurst = "BurstBasicFunc2";

    // Run a pattern containing a multiple SPMATCH opcodes, across 533Mb, 640Mb, 800Mb, and 1066Mb

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int period_steps[] = { 0, 64, 128, 192 }; // corresponding step values in axis object "Axis_tper" for data rates 533Mb, 640Mb, and 800Mb
    for (int ii=0; ii<sizeof(period_steps)/sizeof(int); ++ii) {
        CHECK(period_steps[ii] <= num_steps);
        SearchErrorsS execute_result = walk_periods.ExecuteStep(period_steps[ii]);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        char buff[4096];
        FloatM tper_floatM = axis_tper.GetValue(period_steps[ii]);
        double tper_value = double(tper_floatM[first_active_site]);
        sprintf (buff, "%s UI Per: %2.4fns", (const char *)ActiveBurst, tper_value * 1e9);

        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, StringS(buff), UTL_VOID, UTL_VOID, MinorId, ER_PASS);
        CHECK(resultM == TM_PASS);

        bool SPMatchResult = CheckSPMatchResult(pins, SPMATCH_NONE, 0, -1, true, -1, -1);
        CHECK(SPMatchResult == true);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
}

//----------------------------------------------------------------------------
TEST(SPMatchCmpDrv)
{
    OpVar op_var = OpVar::Find("En_SPMatchCmpDrv");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** SPMatchCmpDrv Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Test SPMATCH-CPM-DRV Micro Instructions           " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("MTDTest_AlignCP0_SPMCmpDrv__0", "MaskTiming", "MaskLevels", "BasicLevels", "MTDPSetup_AlignCP0_SPMCmpDrv");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.ClearActiveKeepAlivePattern();

    CallbackFunction CB(ExecBurst);
    PinML pins("BPort0 + BPort1 + BPort2 + BPort3");
    StringS BreakPointName ("SPMatchCmpDrv");
    StringS BreakPointName_OnFail ("SPMatchCmpDrv_OnFail");
    RunTime.RegisterBreakpoint(BreakPointName);
    RunTime.RegisterBreakpoint(BreakPointName_OnFail);

    // Run a pattern containing a single SPMATCH opcode. Walk each of the
    // offsets 0-7 using data rates of 533Mb to 1066Mb

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    CHECK(num_steps == 192); // just to ensure the object has not changed step sizes
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;
    DatalogFilterS dlog_enable = TestProg.GetDatalogEnable();

    int start_step = 0;
    int stop_step = num_steps;
    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        // Obtain the current period / data rate
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        char buff1[4096];
        sprintf (buff1, "Period walk, step: %d:%d, period: %fns, data rate: %fMb", ii, num_steps, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff1);
        if ((dlog_enable != DATALOG_FILTER_ON) && (ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  %s\n", buff1);

        // Test Basic Functional Pattern
	ActiveBurst = "BurstBasicFunc2";
        bool burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 208);
        CHECK(burst_result == true);
        bool match_result = CheckSPMatchResult(pins, SPMATCH_NONE, 0, -1, true, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        // Test Multiple SPMATCH-CPM-DRV Micro Instructions
	ActiveBurst = "BurstSPMatchCmpDrv_Offset_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_1";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 1, 1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_3";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 3, 3);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_4";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 4, 4);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_5";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 5, 5);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_6";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 6, 6);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

        // Check out of range condition (offsets >= 8) for SPMatch. Expect
        // failing pattern condition (due to functial strobe fails)
	ActiveBurst = "BurstSPMatchCmpDrv_Offset_8";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, false, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_9";
        burst_result = TestPatternBurst (ActiveBurst, TM_FAIL, 496);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 1, 0, false, -1, -1);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);


        // // Validate that the result of the SPMATCH operation is carried forward using KAP
        // DigitalPatternStatusM pattern_status;
        // DIGITAL.ReadPatternStatus(pattern_status, DIGITAL_PATTERN_IDLE);
        // CHECK(pattern_status == DIGITAL_PATTERN_IDLE);
        // DIGITAL.SetActiveKeepAlivePattern(Pattern("PatMTDKAP2"));

	// ActiveBurst = "BurstSPMatchCmpDrv_Offset_6";
        // burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 496);
        // CHECK(burst_result == true);

        // Test Multiple SPMATCH-CPM-DRV Micro Instructions
	ActiveBurst = "BurstSPMatchCmpDrv_Offset_0_0";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 984);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 0, true, 0, 0);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 1, true, 0, 0);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_3_2";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 984);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 0, true, 3, 3);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 1, true, 2, 2);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);

	ActiveBurst = "BurstSPMatchCmpDrv_Offset_6_7";
        burst_result = TestPatternBurst (ActiveBurst, TM_PASS, 984);
        CHECK(burst_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 0, true, 6, 6);
        CHECK(match_result == true);
        match_result = CheckSPMatchResult(pins, SPMATCH_CMP_DRV, 2, 1, true, 7, 7);
        CHECK(match_result == true);
        if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
	if (((burst_result != true) || (match_result != true)) && (RunTime.BreakpointActive(BreakPointName_OnFail))) RunTime.Breakpoint(BreakPointName_OnFail, ActiveBurst);
    }
}

TEST(BasicFunctionalBurstSTD_PreXOR)
{
    // This test is to make sure that we came out of Multi Time Domain properly. It uses a 
    // Single Time Domain (STD) PatternSetup with the board-2-board loopback test fixture.
    
    OpVar op_var = OpVar::Find("En_XORMapAFuncTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstSTD PreXOR Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing Pre XOR Basic Functional Burst (STD)    " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("STDTestFunc_PreXOR__0", "MaskTiming", "MaskLevels", "BasicLevels", "STDPSetup_Func");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BurstBasicFunc";

    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
    	RunTime.Breakpoint("AfterBurst", ActiveBurst);
    
}

TEST(STDXORMapARep1FuncTest)
{
    // This test is to validate that the XOR Map A mode works properly. It uses a 
    // Single Time Domain (STD) PatternSetup with the board-2-board loopback
    // test fixture.
    OpVar op_var = OpVar::Find("En_XORMapAFuncTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstSTD XOR Map A Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing XOR MapA Rep1 Functional Test (STD)          " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }
    StringS BreakPointName ("XORMapA");
    RunTime.RegisterBreakpoint(BreakPointName);

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("STDTestFuncRep1_XORMapA__0", "MaskTiming", "MaskLevels", "BasicXORLevels", "STDPSetup_XORMapA");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllXORPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    
    ActiveBurst = "BurstSTDXORMapA_Walk1";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstSTDXORMapA_Walk0";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

    ActiveBurst = "BurstSTDXORMapA_Scramble1";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstSTDXORMapA_Scramble2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstSTDXORMapA_Scramble3";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
     
    ActiveBurst = "BurstSTDXORMapA_Scramble4";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    DIGITAL.Disconnect("AllXORPins", DIGITAL_DCL_TO_DUT);

}

TEST(MTDXORMapARep2FuncTest)
{
    // This test is to validate that the XOR Map A mode works properly with Replication of 2.  
    // It uses a Multi Time Domain (MTD) PatternSetup with the board-2-board loopback
    // test fixture.
    OpVar op_var = OpVar::Find("En_XORMapAFuncTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstSTD XOR Map A Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing XOR MapA Rep2 Functional Test (MTD)          " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }
    StringS BreakPointName ("XORMapA");
    RunTime.RegisterBreakpoint(BreakPointName);

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("MTDTestFuncRep2_XORMapA__0", "MaskTiming", "MaskLevels", "BasicXORLevels", "MTDPSetup_XORMapA");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllXORPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    
    ActiveBurst = "BurstMTDXORMapA_Walk1_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstMTDXORMapA_Walk0_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);

    ActiveBurst = "BurstMTDXORMapA_Scramble1_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstMTDXORMapA_Scramble2_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    ActiveBurst = "BurstMTDXORMapA_Scramble3_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
     
    ActiveBurst = "BurstMTDXORMapA_Scramble4_Rep2";
    DIGITAL.SetDriveState ("AllXORDrivePins", DIGITAL_DRV_STATE_LOW);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive(BreakPointName)) RunTime.Breakpoint(BreakPointName, ActiveBurst);
    
    DIGITAL.Disconnect("AllXORPins", DIGITAL_DCL_TO_DUT);
}

TEST(BasicFunctionalBurstSTD_PostXOR)
{
    // This test is to make sure that we come back to non-xor mode properly. It uses a 
    // Single Time Domain (STD) PatternSetup with the board-2-board loopback test fixture.
    
    OpVar op_var = OpVar::Find("En_XORMapAFuncTest");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurstSTD Post XOR Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << "----------------------------------------------------" << endl;
	    cout << "  Executing Post XOR Basic Functional Burst (STD)    " << endl;
	    cout << "----------------------------------------------------" << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setupObjects("STDTestFunc_PostXOR__0", "MaskTiming", "MaskLevels", "BasicLevels", "STDPSetup_Func");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BurstBasicFunc";
    
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, MinorId, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
    	RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------
