////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MP_WFCompilerLIB.cpp
//
// Description:
//      Hardware unit test for testing MPT WFCompiler operations based using functional Pattern bursts.
//
//      1. Pin mode HUT:
//      The purpose of this test suite is to use a functional burst to verify the PatternSetup pin modes functionality of the
//      MP Waveform Compiler. The following modes are tested, using the hardware as a reference, in this part of the HUT:
//
//      Drive        Compare         Termination        Differential
//      -----        ------          -----------        ------------
//      DriveOn      Mask            Off                None
//      DriveOff     Pattern         Vtt                Input
//      Pattern                                         Output
//      DriveHigh                                       Bidirect
//      DriveLow                        
// 
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"

#include <unit_test/LtxUtso.h>
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

using namespace LTXC;
using namespace LTXC::MP;
using namespace LTXC::PHX_MP1::SEG1::PAT;

static StringS ActiveBurst;
static int period_walk_start_step = -1;
static int period_walk_stop_step = -1;

UTL_DRIVER_MANAGER *driver_manager = UTL_DRIVER_MANAGER::GetDriverManager();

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

static const char *GetDriveModeName(DigitalDrvModeS mode) {
    switch(mode) {
        case DIGITAL_DRV_MODE_PATTERN: return "DIGITAL_DRV_MODE_PATTERN";
        case DIGITAL_DRV_MODE_HIGH:    return "DIGITAL_DRV_MODE_HIGH";
        case DIGITAL_DRV_MODE_LOW:     return "DIGITAL_DRV_MODE_LOW";
        case DIGITAL_DRV_MODE_ON:      return "DIGITAL_DRV_MODE_ON";
        case DIGITAL_DRV_MODE_OFF:     return "DIGITAL_DRV_MODE_OFF";
        default:                       return "ERROR_DRV_MODE_UNKNOWN";
    }
}

//----------------------------------------------------------------------------

static const char *GetCompareModeName(DigitalCmpModeS mode) {
    switch(mode) {
        case DIGITAL_CMP_MODE_PATTERN: return "DIGITAL_CMP_MODE_PATTERN";
        case DIGITAL_CMP_MODE_MASK:    return "DIGITAL_CMP_MODE_MASK";
        case DIGITAL_CMP_MODE_ACTIVE:  return "DIGITAL_CMP_MODE_ACTIVE";
        case DIGITAL_CMP_MODE_FLOAT:   return "DIGITAL_CMP_MODE_FLOAT";
        default:                       return "ERROR_LD_MODE_UNKNOWN";
    }
}


//----------------------------------------------------------------------------

static const char *GetLoadModeName(DigitalLoadModeS mode) {
    switch(mode) {
        case DIGITAL_LD_MODE_OFF:         return "DIGITAL_LD_MODE_OFF";
        case DIGITAL_LD_MODE_ACTIVE_LOAD: return "DIGITAL_LD_MODE_ACTIVE_LOAD";
        case DIGITAL_LD_MODE_VTT:         return "DIGITAL_LD_MODE_VTT";
        case DIGITAL_LD_MODE_HVTT:        return "DIGITAL_LD_MODE_HVTT";
        case DIGITAL_LD_MODE_RLOAD:       return "DIGITAL_LD_MODE_RLOAD";
        default:                          return "ERROR_LD_MODE_UNKNOWN";
    }   
}

//----------------------------------------------------------------------------

bool CheckDriveMode (PinML pins, StringS message, DigitalDrvModeS expected_value) {
    bool ret = true;
    DigitalDrvModeM1D value = DIGITAL.GetDriveMode (pins);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s DriveMode pin:     %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetDriveModeName (expected_value),
                        GetDriveModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckCompareMode (PinML pins, StringS message, DigitalCmpModeS expected_value) {
    bool ret = true;
    DigitalCmpModeM1D value = DIGITAL.GetCompareMode (pins);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %s CompareMode pin:   %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetCompareModeName (expected_value),
                        GetCompareModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckLoadMode (PinML pins, StringS message, DigitalLoadModeS expected_value) {
    bool ret = true;
    DigitalLoadModeM1D value = DIGITAL.GetLoadMode (pins);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");
                printf ("%s %sLoadMode pin:      %10s, site: %d, expected mode: %s, actual mode: %s\n", 
                        (const char *)message,
                        buff,
                        (const char *)pins[ii].GetName(),
                        site_iter.GetValue(),
                        GetLoadModeName (expected_value),
                        GetLoadModeName (value[ii][site_iter.GetValue()]));
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckFailFlag (PinML pins, StringS message, BoolS expected_value) {
    bool ret = true;
    BoolM1D value (pins.GetNumPins(), false);
    DIGITAL.ReadFlag (pins, DIGITAL_FLAG_FAIL, value, expected_value);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailFlag pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

bool CheckFailCounter (PinML pins, StringS message, UnsignedS expected_value) {
    bool ret = true;
    UnsignedM1D value (pins.GetNumPins(), 0);
    DIGITAL.ReadCounter (pins, DIGITAL_FAIL_COUNTER, value, expected_value);
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailCounter pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

//----------------------------------------------------------------------------

TMResultM CheckCaptureData (StringS &cap_ref, UnsignedM &expected_word_count, UnsignedM1D &expected_data)
{
    TMResultM capture_result = TM_PASS;

    BoolM expected_time_out (false);
    BoolM actual_time_out = DIGITAL.WaitForCapture(cap_ref);
    if (actual_time_out != expected_time_out) {
        StringS DlogComment = "Testing timeout for: ";
        DlogComment += cap_ref;
        IntS MinorId (100);
        TMResultM local_result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    UnsignedM actual_word_count;
    DIGITAL.ReadCaptureWordCount(cap_ref, actual_word_count, expected_word_count);
    if (actual_word_count != expected_word_count) {
        StringS DlogComment = "Testing word count for: ";
        DlogComment += cap_ref;
        IntS MinorId (101);
        TMResultM local_result = DLOG.Value (actual_word_count, expected_word_count, expected_word_count, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    Sites saved_sites = ActiveSites;
    Sites active_sites = ActiveSites;
    for (SiteIter s1 = saved_sites.Begin(); !s1.End(); ++s1)
	if (actual_time_out[*s1] == true)
	    active_sites = active_sites - *s1;
    
    if (active_sites != NO_SITES) {
	RunTime.SetActiveSites(active_sites);
	unsigned int num_words = expected_word_count[*(ActiveSites.Begin())];
	UnsignedM1D actual_data(num_words);
	DIGITAL.ReadCapture(cap_ref, actual_data, expected_data);
	if (actual_data != expected_data) {
	    TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
	    StringS DlogComment = "Testing capture data for: ";
	    DlogComment += cap_ref;
	    IntS MinorId (102);
	    for (int kk=0; kk<expected_data.GetSize(); ++kk) {
		TMResultM local_result = DLOG.Value (actual_data[kk], expected_data[kk], expected_data[kk], UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
		DLOG.AccumulateResults (capture_result, local_result);
	    }
	}
	if (saved_sites.GetNumSites() > 0 )
	    RunTime.SetActiveSites(saved_sites);
    }
    return capture_result;
}

//----------------------------------------------------------------------------

TEST(RunFocusCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Focus Calibration                         " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MP_WFCompilerHUT");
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

TEST(BasicFunctionalBurst)
{
    OpVar op_var = OpVar::Find("En_BasicFunctionalBurst");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** BasicFunctionalBurst Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Executing Basic Functional Burst              " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    UnitTestSetupObjects setup_objects("TestGroup_DrvOn__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvOn");
    CHECK(setup_objects.Valid());

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "BasicFunc_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    int32 ExpectedCycleCount = 56;
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "BasicFunc_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    ExpectedCycleCount = 64;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
 
    // Note P5CP is exceptioned from the PG_Port5_SE group because the clock pins on Port5 are 
    // driving while the data pins on Port5 are comparing.
    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins (and negative diff pins)
    CHECK (CheckFailFlag    ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",                                                         "", false) == true);  // comparing pins (and negative diff pins)
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",                                                         "", false) == true);  // driving pins

    CHECK (CheckFailCounter ("PG_Port1_SE - P1CN",                       "", 2)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port2_SE - P2CN",                       "", 3)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port5_SE - P5D1 - P5CP - P5CN",         "", 5)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port6_SE - P6CN",                       "", 4)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",  "", 0)  == true);  // all the negative differential compare pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",  "", 0)  == true);  // all driving

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverOn)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverOn");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverOn Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Driver On            " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvOn__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvOn");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_DRV_MODE_ON)      == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_OFF)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvOn_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvOn_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 1) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverHigh)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverHigh");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverHigh Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Driver High          " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvHigh__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvHigh");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port4_SE + P5CP - P3CN - P0CN - P4CN", "", DIGITAL_DRV_MODE_HIGH)    == true);
    CHECK (CheckDriveMode   ("PG_Port3_SE + P0CN + P0CN + P5CN - P3CN",               "", DIGITAL_DRV_MODE_LOW)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_OFF)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvHigh_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvHigh_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 1) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverLow)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverLow");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverLow Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Driver Low           " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvLow__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvLow");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port4_SE + P5CP - P3CN - P0CN - P4CN", "", DIGITAL_DRV_MODE_LOW)     == true);
    CHECK (CheckDriveMode   ("PG_Port3_SE + P0CN + P0CN + P5CN - P3CN",               "", DIGITAL_DRV_MODE_HIGH)    == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_OFF)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvLow_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvLow_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 1) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverOff)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverOff");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverOff Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Driver Off           " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvLow__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvOff");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvOff_Burst1";
    // The pattern will strobe for a HIGH. Need to change the VOH level from 1V to 0.75V
    DIGITAL.SetVoh("AllPins", 0.75);
    // Set the differential compare pins' VTT value to create a "valid" differential waveform (pattern is strobing for HIGH 
    // on the compare pins when the driver is off on the driving pins)
    DIGITAL.SetVref ("P1CP + P2CP + P5D0 + P6CP", 2.00); // a diagram would be helpfull
    DIGITAL.SetVref ("P1CN + P2CN + P5D1 + P6CN", 1.00);

    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvOff_Burst1_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 2) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins

    ActiveBurst = "DrvOff_Burst2";
    // The pattern will strobe for a LOW. Need to change the VOH level from 0.75V to 1.25V
    DIGITAL.SetVoh("AllPins", 1.25);
    // Set the differential compare pins' VTT value to create a "valid" differential waveform (pattern is strobing for HIGH 
    // on the compare pins when the driver is off on the driving pins)
    DIGITAL.SetVref ("P1CP + P2CP + P5D0 + P6CP", 1.00);  // a diagram would be helpfull
    DIGITAL.SetVref ("P1CN + P2CN + P5D1 + P6CN", 2.00);

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvOff_Burst2_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 2) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverPattern)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverPattern");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverPattern Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Driver Pattern       " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvPattern__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvPattern");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN - PG_SE_P4_P5", "", DIGITAL_DRV_MODE_PATTERN)     == true);
    CHECK (CheckDriveMode   ("PG_SE_P4_P5", "", DIGITAL_DRV_MODE_ON)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",  "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvPattern_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvPattern_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", false) == true);  // driving pins
    CHECK (CheckFailCounter ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", 4) == true);      // comparing pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",               "", 0) == true);      // driving or masked pins

    // The pattern will turn the driver off (for the driving pins), the strobe will be set above the vtt level of 1V; hence driver 
    // off will be checked with strobe for HIGH (by the comparing pins)
    DIGITAL.SetVoh("AllPins", 0.75);
    // Set the differential compare pins' VTT value to create a "valid" differential waveform (pattern is strobing for HIGH 
    // on the compare pins when the driver is off on the driving pins)
    DIGITAL.SetVref ("P1CP + P2CP + P5D0 + P6CP", 2.00);  // a diagram would be helpfull
    DIGITAL.SetVref ("P1CN + P2CN + P5D1 + P6CN", 1.00);

    ActiveBurst = "DrvPatternVohLow_Burst";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
    DIGITAL.SetVoh("AllPins", 1.25);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst;
    DlogComment  += " ForcedFail";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // The pattern will turn the driver off (for the driving pins), the strobe will be set below the vtt level of 1V; hence driver 
    // off will be checked with strobe for LOW (by the comparing pins)
    DIGITAL.SetVoh("AllPins", 1.25);
    // Set the differential compare pins' VTT value to create a "valid" differential waveform (pattern is strobing for LOW
    // on the compare pins when the driver is off on the driving pins)
    DIGITAL.SetVref ("P1CP + P2CP + P5D0 + P6CP", 1.00);  // a diagram would be helpfull
    DIGITAL.SetVref ("P1CN + P2CN + P5D1 + P6CN", 2.00);

    ActiveBurst = "DrvPatternVohHigh_Burst";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
    DIGITAL.SetVoh("AllPins", 0.75);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " ForcedFail";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_ComparatorMask)
{
    OpVar op_var = OpVar::Find("En_PinMode_ComparatorMask");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_ComparatorMask Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Cmp Mask             " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_CmpMask__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_CmpMask");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN - PG_SE_P4_P5", "", DIGITAL_DRV_MODE_PATTERN) == true);
    CHECK (CheckDriveMode   ("PG_SE_P4_P5", "", DIGITAL_DRV_MODE_ON)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_DRV_MODE_OFF)   == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_MASK) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_LD_MODE_VTT)   == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    
    // ------------------------------------------------------------------------------------------------------------------
    // All pins are masked via the PatternSetup. Run a pattern with known fails, and validates that the pattern passes
    // ------------------------------------------------------------------------------------------------------------------
    ActiveBurst = "BasicFunc_Burst_ForcedFail";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst;
    DlogComment  += " w/ PSeq Fails Masked";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS); 

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // ------------------------------------------------------------------------------------------------------------------
    // All pins are masked via the PatternSetup. Enable the masked pins via the pin-mode driver and validate that the 
    // pattern with known fails produces the known fail signature
    // ------------------------------------------------------------------------------------------------------------------
    DIGITAL.SetCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", DIGITAL_CMP_MODE_PATTERN);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN",               "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_PATTERN) == true);

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " w/ PinMode Fails Enabled";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Note P5CP is exceptioned from the PG_Port5_SE group because the clock pins on Port5 are 
    // driving while the data pins on Port5 are comparing.
    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins (and negative diff pins)
    CHECK (CheckFailFlag    ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",                                                         "", false) == true);  // comparing pins (and negative diff pins)
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",                                                         "", false) == true);  // driving pins

    CHECK (CheckFailCounter ("PG_Port1_SE - P1CN",                       "", 2)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port2_SE - P2CN",                       "", 3)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port5_SE - P5D1 - P5CP - P5CN",         "", 5)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port6_SE - P6CN",                       "", 4)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",  "", 0)  == true);  // all the negative differential compare pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",  "", 0)  == true);  // all driving

    // ------------------------------------------------------------------------------------------------------------------
    // Restore the Enable/Mask setup from the the PatternSetup by calling SetActivePins (UTL_VOID)
    // ------------------------------------------------------------------------------------------------------------------
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins (UTL_VOID);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN",               "", DIGITAL_CMP_MODE_MASK) == true);

    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_MASK) == true); 

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " w/ SetActivePins(UTL_VOID) w/ Fails Masked";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_ComparatorPattern)
{
    OpVar op_var = OpVar::Find("En_PinMode_ComparatorPattern");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_ComparatorPattern Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Cmp Pattern          " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_CmpPattern__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_CmpPattern");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN - PG_SE_P4_P5", "", DIGITAL_DRV_MODE_PATTERN) == true);
    CHECK (CheckDriveMode   ("PG_SE_P4_P5", "", DIGITAL_DRV_MODE_ON)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    
    // ------------------------------------------------------------------------------------------------------------------
    // All pattern compare pins are enabled via the PatternSetup. Run a pattern with known fails, and validate that the 
    // pattern fails with the known fail signature
    // ------------------------------------------------------------------------------------------------------------------
    ActiveBurst = "BasicFunc_Burst_ForcedFail";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    StringS DlogComment = ActiveBurst;
    DlogComment  += " w/ PSeq Fails Enabled";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P1CN - P2CN - P5D1 - P5CP - P5CN - P6CN", "", true)  == true);  // comparing pins
    CHECK (CheckFailFlag    ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",                                                         "", false) == true);  // comparing pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",                                                         "", false) == true);  // driving pins

    CHECK (CheckFailCounter ("PG_Port1_SE - P1CN",                       "", 2)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port2_SE - P2CN",                       "", 3)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port5_SE - P5D1 - P5CP - P5CN",         "", 5)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("PG_Port6_SE - P6CN",                       "", 4)  == true);  // comparing pins minus negative diff compare pins
    CHECK (CheckFailCounter ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",  "", 0)  == true);  // all the negative differential compare pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",  "", 0)  == true);  // all driving

    // ------------------------------------------------------------------------------------------------------------------
    // All pattern compare pins are enabled via the PatternSetup. Mask the pins via the pin-mode driver and validate that
    // the pattern with known fails produces a pass
    // ------------------------------------------------------------------------------------------------------------------
    DIGITAL.SetCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", DIGITAL_CMP_MODE_MASK);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN",               "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_MASK) == true);

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " w/ PinMode Fails Enabled";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // ------------------------------------------------------------------------------------------------------------------
    // Restore the Enable/Mask setup from the the PatternSetup by calling SetActivePins (UTL_VOID)
    // ------------------------------------------------------------------------------------------------------------------
    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    setup1.SetActivePins (UTL_VOID);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN",               "", DIGITAL_CMP_MODE_MASK)    == true);

    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_PATTERN) == true); 

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " w/ SetActivePins(UTL_VOID) w/ Fails Enabled";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // ------------------------------------------------------------------------------------------------------------------
    // Down scope the Enable/Mask via SetActivePins and check for proper pass/fail signature
    // ------------------------------------------------------------------------------------------------------------------
    UTL::PinML active_pins("PG_Port1_SE");
    setup1.SetActivePins (active_pins);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE + P5CP + P5CN",               "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckCompareMode ("              PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);

    CHECK (CheckCompareMode ("PG_Port1_SE",                                                         "", DIGITAL_CMP_MODE_PATTERN) == true);

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment  += " w/ SetActivePins(PG_Port1_SE) Fails Enabled";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else
        CHECK(resultM == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    CHECK (CheckFailFlag    ("PG_Port1_SE - P1CN",                                                         "", true)  == true);  // enabled compare pins
    CHECK (CheckFailFlag    ("PG_Port2_SE + PG_Port5_SE + PG_Port6_SE - P2CN - P5D1 - P5CP - P5CN - P6CN", "", false) == true);  // masked compare pins
    CHECK (CheckFailFlag    ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN",                                    "", false) == true);  // negative differential compare pins
    CHECK (CheckFailFlag    ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE",                                    "", false) == true);  // driving pins

    CHECK (CheckFailCounter ("PG_Port1_SE - P1CN",                      "", 2)  == true);  // enabled compare pins
    CHECK (CheckFailCounter ("PG_Port2_SE - P2CN",                      "", 0)  == true);  // masked compare pins
    CHECK (CheckFailCounter ("PG_Port5_SE - P5D1 - P5CP - P5CN",        "", 0)  == true);  // masked compare pins
    CHECK (CheckFailCounter ("PG_Port6_SE - P6CN",                      "", 0)  == true);  // masked compare pins
    CHECK (CheckFailCounter ("P1CN + P2CN + P5D1 + P5CP + P5CN + P6CN", "", 0)  == true);  // negative differential compare pins
    CHECK (CheckFailCounter ("PG_Port0_SE + PG_Port3_SE + PG_Port4_SE", "", 0)  == true);  // driving pins
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverDifferential)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverDifferential");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverDifferential Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Drv Differential     " << endl;  
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvDiff__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvDiff");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvDiff_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    int32 ExpectedCycleCount = 528;
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvDiff_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    ExpectedCycleCount = 536;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
 
    CHECK (CheckFailFlag    ("P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7", "", false)  == true);  // differential driving pins
    CHECK (CheckFailFlag    ("P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7", "", true)   == true);  // single ended compare pins

    CHECK (CheckFailCounter ("P0D0 + P0D1 + P0D2 + P0D3 + P0D4 + P0D5 + P0D6 + P0D7", "",  0)  == true);
    CHECK (CheckFailCounter ("P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7", "",  4)  == true);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_ComparatorDifferential)
{
    OpVar op_var = OpVar::Find("En_PinMode_ComparatorDifferential");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_ComparatorDifferential Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Cmp Differential     " << endl;  
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_CmpDiff__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_CmpDiff");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "CmpDiff_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    int32 ExpectedCycleCount = 528;
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "CmpDiff_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    ExpectedCycleCount = 536;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
 
    CHECK (CheckFailFlag    ("P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7", "", false)  == true);  // single ended drive pins
    CHECK (CheckFailFlag    ("P0D0 + P0D2 + P0D4 + P0D6",                             "", true)   == true);  // surviving differential compare pins
    CHECK (CheckFailFlag    ("P0D1 + P0D3 + P0D5 + P0D7",                             "", false)  == true);  // adjacent differential compare pins

    CHECK (CheckFailCounter ("P1D0 + P1D1 + P1D2 + P1D3 + P1D4 + P1D5 + P1D6 + P1D7", "",  0)  == true);
    CHECK (CheckFailCounter ("P0D0 + P0D2 + P0D4 + P0D6",                             "",  8)  == true);
    CHECK (CheckFailCounter ("P0D1 + P0D3 + P0D5 + P0D7",                             "",  0)  == true);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_DriverComparatorDifferential)
{
    OpVar op_var = OpVar::Find("En_PinMode_DriverComparatorDifferential");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_DriverComparatorDifferential Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Drv/Cmp Differential " << endl;  
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_DrvCmpDiff__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_DrvCmpDiff");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "DrvCmpDiff_Burst";
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    int32 ExpectedCycleCount = 1064;
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    ActiveBurst = "DrvCmpDiff_Burst_ForcedFail";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    if (IsOnTester() == true)
        CHECK(resultM == TM_FAIL);
    else 
        CHECK(resultM == TM_PASS);

    ExpectedCycleCount = 1088;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        CHECK_EQUAL(ExpectedCycleCount, CycleCount[*siteItr]);
 
    CHECK (CheckFailFlag    ("P0D0 + P0D2 + P0D4 + P0D6 + P1D0 + P1D2 + P1D4 + P1D6", "", true)   == true);  // surviving differential pins
    CHECK (CheckFailFlag    ("P0D1 + P0D3 + P0D5 + P0D7 + P1D1 + P1D3 + P1D5 + P1D7", "", false)  == true);  // adjacent differential pins

    CHECK (CheckFailCounter ("P0D0 + P0D2 + P0D4 + P0D6 + P1D0 + P1D2 + P1D4 + P1D6", "",  8)  == true);
    CHECK (CheckFailCounter ("P0D1 + P0D3 + P0D5 + P0D7 + P1D1 + P1D3 + P1D5 + P1D7", "",  0)  == true);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_TermOff)
{
    OpVar op_var = OpVar::Find("En_PinMode_TermOff");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_TermOff Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Termination Off      " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    // The following tests verify that the termination mode of "Off" is working properly. This test is performed by
    // establishing a driver-off event on the "Test-Pins" via the pattern, and observe the affect on the "Ref-Pins"
    // using the comparator. In this test the differential pins are not tested as they are already tested for the 
    // driver off condition in the "PinMode_DriverPattern" test above.

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_TermOff__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_TermOff");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN - PG_SE_P4_P5", "", DIGITAL_DRV_MODE_PATTERN) == true);
    CHECK (CheckDriveMode   ("PG_SE_P4_P5", "", DIGITAL_DRV_MODE_ON)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_OFF)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",                                                         "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P1CP - P1CN - P3CP - P3CN - P5D0 - P5D1 - P5CP - P5CN - P6CP - P6CN", "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckCompareMode ("P1CP + P1CN + P3CP + P3CN + P5D0 + P5D1 + P6CP + P6CN",                                                                       "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",                                                         "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    // Test 1.1 Validate term "Off" - A driver off should result in a logic "low" on the ref pins
    //                              - Ref pins see a drive-low and drive-off from the test pins at the same level
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        Off    The Test Pins are the driving pins; testing driver "Off"
    // Ref Pins           0        2      0.5        0        VTT    The Ref Pins are the compare pins used to facilitate this test

    ActiveBurst = "Loads_XL";
    StringS DlogComment = ActiveBurst;
    DlogComment  += " Test 1.1 TermOff";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 0.5);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 0.0);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Test 1.2 Validate term "Off" - A driver off should result in a logic "high" on the ref pins
    //                              - Ref pins see a drive-low and drive-off from the test pins at the same level
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        Off    The Test Pins are the driving pins; testing driver "Off"
    // Ref Pins           0        2      1.5*       2*       VTT    The Ref Pins are the compare pins used to facilitate this test
    // 
    // * = a change from the previous setup

    ActiveBurst = "Loads_XH";
    DlogComment = ActiveBurst;
    DlogComment  += " Test 1.2 TermOff";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.5);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 2.0);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Test 1.3 Validate term "Off" - A driver off should result in a logic "low" on the ref pins
    //                              - Ref pins see a drive-low, drive-high, and drive-off from the test pins at different levels
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        Off    The Test Pins are the driving pins; testing driver "Off"
    // Ref Pins           0        2     1.25*       1*       VTT    The Ref Pins are the compare pins used to facilitate this test
    // 
    // * = a change from the previous setup

    ActiveBurst = "Loads_XL";
    DlogComment = ActiveBurst;
    DlogComment  += " Test 1.3 TermOff";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.25);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.00);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Test 1.4 Validate term "Off" - A driver off should result in a logic "high" on the ref pins
    //                              - Ref pins see a drive-low, drive-high, and drive-off from the test pins at different levels
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        Off    The Test Pins are the driving pins; testing driver "Off"
    // Ref Pins           0        2     0.75*       1        VTT    The Ref Pins are the compare pins used to facilitate this test
    // 
    // * = a change from the previous setup

    ActiveBurst = "Loads_XH";
    DlogComment = ActiveBurst;
    DlogComment  += " Test 1.4 TermOff";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 0.75);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.00);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PinMode_TermVTT)
{
    OpVar op_var = OpVar::Find("En_PinMode_TermVTT");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PinMode_TermVTT Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating PinMode Panel Termination VTT      " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    // The following tests verify that the termination mode of "VTT" is working properly. This test is performed by
    // establishing a driver-off event on the "Test-Pins" via the pattern, and observe the affect on the "Ref-Pins"
    // using the comparator. In this test the differential pins are not tested as they are already tested for the 
    // driver off condition in the "PinMode_DriverPattern" test above.

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_TermVTT__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_A_TermVTT");
    CHECK(setup_objects.Valid());

    CHECK (CheckDriveMode   ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN - PG_SE_P4_P5", "", DIGITAL_DRV_MODE_PATTERN) == true);
    CHECK (CheckDriveMode   ("PG_SE_P4_P5", "", DIGITAL_DRV_MODE_ON)     == true);
    CHECK (CheckCompareMode ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port0_SE + PG_Port2_SE + PG_Port4_SE + P5CP + P5CN", "", DIGITAL_LD_MODE_VTT)      == true);

    CHECK (CheckDriveMode   ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",                                                         "", DIGITAL_DRV_MODE_OFF)     == true);
    CHECK (CheckCompareMode ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P1CP - P1CN - P3CP - P3CN - P5D0 - P5D1 - P5CP - P5CN - P6CP - P6CN", "", DIGITAL_CMP_MODE_PATTERN) == true);
    CHECK (CheckCompareMode ("P1CP + P1CN + P3CP + P3CN + P5D0 + P5D1 + P6CP + P6CN",                                                                       "", DIGITAL_CMP_MODE_MASK)    == true);
    CHECK (CheckLoadMode    ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN",                                                         "", DIGITAL_LD_MODE_VTT)      == true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    // Test 2.1 Validate term "VTT" - A driver off should result in a logic "low" on the ref pins
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        VTT    The Test Pins are the driving pins; testing driver "Vtt"
    // Ref Pins           0        2     1.25        1        VTT    The Ref Pins are the compare pins used to facilitate this test

    ActiveBurst = "Loads_XL";
    StringS DlogComment = ActiveBurst;
    DlogComment  += " Test 2.1 TermVTT";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.25);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.00);
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Test 2.2 Validate term "VTT" - A driver off should result in a logic "high" on the ref pins
    // 
    //                  VIL     VIH     VOH     VTT     Term Mode    Notes
    //              -------  -------  -------  -------  ---------    -------------------------------------------------------------
    // Test Pins          0        2        1        1        VTT    The Test Pins are the driving pins; testing driver "Vtt"
    // Ref Pins           0        2     0.75*       1        VTT    The Ref Pins are the compare pins used to facilitate this test
    // 
    // * = a change from the previous setup

    ActiveBurst = "Loads_XH";
    DlogComment = ActiveBurst;
    DlogComment  += " Test 2.2 TermVTT";
    DIGITAL.SetVoh ("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 0.75);
    DIGITAL.SetVref("PG_Port1_SE + PG_Port3_SE + PG_Port5_SE + PG_Port6_SE - P5CP - P5CN", 1.00);
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);
}

//----------------------------------------------------------------------------

TEST(PeriodCheck_Ports_135)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck_Ports_135");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck_Ports_135 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating 128 Periods on Ports 135           " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    RunTime.RegisterBreakpoint("PeriodWalk_135_OnFail");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_X_Uni_Cmp_Ports_135__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_X_Uni_Cmp_Ports_135");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    ActiveBurst = "Burst_X_Uni_Cmp_Ports_135";
    StringS DlogComment = ActiveBurst;
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Setup stuff for DSP-Capture
    int num_words = 256;
    UnsignedM1D expected_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii)
            expected_data[site_no][ii] = ((ii & 0x7f) << 16) | ((ii & 0xff) << 8) | (ii & 0xff);  // Port 5 (7b) | Port 3 (8b) | Port 1 (8b) 
    }
    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_pins("PG_X_P135_DSP");
    StringS cap_ref ("CREF135");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper_533Mb_800Mb");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    int num_loops = 1;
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

    for (int jj=0; jj<num_loops; ++jj) {
        for (int ii=start_step; ii<=stop_step; ++ii) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            // Display current period/frequency setting
            FloatM tper_floatM = axis_tper.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
            snprintf (buff2, sizeof(buff2), "  Period walk on ports 135, iteration: %d:%d, step: %7s, period value: %fns, data rate: %fMb", jj, num_loops, buff1, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff2);
            if ((ii != 0) && ((ii % 16) == 0))
                fprintf (stdout, "  Period walk on ports 135, iteration: %d:%d, step: %7s\n", jj, num_loops, buff1);

            DIGITAL.StartCapture (cap_ref);
            TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
            if (burst_result != TM_PASS) {
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            // Check functional results
            CHECK(burst_result == TM_PASS);

            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);

            // Breakpoint handling
            if (RunTime.BreakpointActive("PeriodWalk"))
                RunTime.Breakpoint("PeriodWalk", ActiveBurst);

            if ((burst_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_Func")))
                RunTime.Breakpoint("PeriodWalk_OnFail_Func", ActiveBurst);

            if ((capture_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_DSP")))
                RunTime.Breakpoint("PeriodWalk_OnFail_DSP", ActiveBurst);
        }
    }
    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
}

//----------------------------------------------------------------------------

TEST(PeriodCheck_Ports_024)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck_Ports_024");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck_Ports_024 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating 128 Periods on Ports 024           " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    RunTime.RegisterBreakpoint("PeriodWalk_024_OnFail");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_Y_Uni_Cmp_Ports_024__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_Y_Uni_Cmp_Ports_024");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    ActiveBurst = "Burst_Y_Uni_Cmp_Ports_024";
    StringS DlogComment = ActiveBurst;
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Setup stuff for DSP-Capture
    int num_words = 256;
    UnsignedM1D expected_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii)
            expected_data[site_no][ii] = ((ii & 0xff) << 16) | ((ii & 0xff) << 8) | (ii & 0xff);  // Port 4 (8b) | Port 2 (8b) | Port 0 (8b) 
    }
    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_pins("PG_Y_P024_DSP");
    StringS cap_ref ("CREF024");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper_533Mb_800Mb");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    int num_loops = 1;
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

    for (int jj=0; jj<num_loops; ++jj) {
        for (int ii=start_step; ii<=stop_step; ++ii) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            // Display current period/frequency setting
            FloatM tper_floatM = axis_tper.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
            snprintf (buff2, sizeof(buff2), "  Period walk on ports 024, iteration: %d:%d, step: %7s, period value: %fns, data rate: %fMb", jj, num_loops, buff1, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff2);
            if ((ii != 0) && ((ii % 16) == 0))
                fprintf (stdout, "  Period walk on ports 024, iteration: %d:%d, step: %7s\n", jj, num_loops, buff1);

            DIGITAL.StartCapture (cap_ref);
            TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
            if (burst_result != TM_PASS) {
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            // Check functional results
            CHECK(burst_result == TM_PASS);

            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);

            // Breakpoint handling
            if (RunTime.BreakpointActive("PeriodWalk"))
                RunTime.Breakpoint("PeriodWalk", ActiveBurst);

            if ((burst_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_Func")))
                RunTime.Breakpoint("PeriodWalk_OnFail_Func", ActiveBurst);

            if ((capture_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_DSP")))
                RunTime.Breakpoint("PeriodWalk_OnFail_DSP", ActiveBurst);
        }
    }
    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
}

//----------------------------------------------------------------------------

TEST(PeriodCheck_Ports_026)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck_Ports_026");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck_Ports_026 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Validating 128 Periods on Ports 026           " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    RunTime.RegisterBreakpoint("PeriodWalk_026_OnFail");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_Z_Uni_Cmp_Ports_026__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_Z_Uni_Cmp_Ports_026");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    ActiveBurst = "Burst_Z_Uni_Cmp_Ports_026";
    StringS DlogComment = ActiveBurst;
    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", ActiveBurst);

    // Setup stuff for DSP-Capture
    int num_words = 256;
    UnsignedM1D expected_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii)
            expected_data[site_no][ii] = ((ii & 0xff) << 16) | ((ii & 0xff) << 8) | (ii & 0xff);  // Port 6 (8b) | Port 2 (8b) | Port 0 (8b) 
    }
    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_pins("PG_Z_P026_DSP");
    StringS cap_ref ("CREF026");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_tper_533Mb_800Mb");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    int num_loops = 1;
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

    for (int jj=0; jj<num_loops; ++jj) {
        for (int ii=start_step; ii<=stop_step; ++ii) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            // Display current period/frequency setting
            FloatM tper_floatM = axis_tper.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
            snprintf (buff2, sizeof(buff2), "  Period walk on ports 026, iteration: %d:%d, step: %7s, period value: %fns, data rate: %fMb", jj, num_loops, buff1, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff2);
            if ((ii != 0) && ((ii % 16) == 0))
                fprintf (stdout, "  Period walk on ports 026, iteration: %d:%d, step: %7s\n", jj, num_loops, buff1);

            DIGITAL.StartCapture (cap_ref);
            TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
            if (burst_result != TM_PASS) {
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            // Check functional results
            CHECK(burst_result == TM_PASS);

            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);

            // Breakpoint handling
            if (RunTime.BreakpointActive("PeriodWalk"))
                RunTime.Breakpoint("PeriodWalk", ActiveBurst);

            if ((burst_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_Func")))
                RunTime.Breakpoint("PeriodWalk_OnFail_Func", ActiveBurst);

            if ((capture_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_DSP")))
                RunTime.Breakpoint("PeriodWalk_OnFail_DSP", ActiveBurst);
        }
    }
    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
}

//----------------------------------------------------------------------------

TEST(CorrectUI)
{
    OpVar op_var = OpVar::Find("En_CorrectUI");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** CorrectUI Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Test CorrectUI                                " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_X_Uni_Cmp_Ports_135__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_X_Uni_Cmp_Ports_135");
    CHECK(setup_objects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);

    ActiveBurst = "Burst_X_Uni_Cmp_Ports_135";
    StringS DlogComment = ActiveBurst;
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    Search modify_drive_0;    Axis axis = Axis::Find("Axis_tdrv0");      CHECK(axis.Valid());  modify_drive_0.SetAxis(axis);    int num_steps = modify_drive_0.GetNumberOfSteps();      CHECK (num_steps = 10);
    Search modify_drive_2;         axis = Axis::Find("Axis_tdrv2");      CHECK(axis.Valid());  modify_drive_2.SetAxis(axis);        num_steps = modify_drive_2.GetNumberOfSteps();      CHECK (num_steps = 10);
    Search modify_compare_1;       axis = Axis::Find("Axis_tcmp1");      CHECK(axis.Valid());  modify_compare_1.SetAxis(axis);      num_steps = modify_compare_1.GetNumberOfSteps();    CHECK (num_steps = 10);
    Search modify_compare_3;       axis = Axis::Find("Axis_tcmp3");      CHECK(axis.Valid());  modify_compare_3.SetAxis(axis);      num_steps = modify_compare_3.GetNumberOfSteps();    CHECK (num_steps = 10);
    Search modify_drive_0_clk;     axis = Axis::Find("Axis_tdrv0_clk");  CHECK(axis.Valid());  modify_drive_0_clk.SetAxis(axis);    num_steps = modify_drive_0_clk.GetNumberOfSteps();  CHECK (num_steps = 10);
    Search modify_drive_2_clk;     axis = Axis::Find("Axis_tdrv2_clk");  CHECK(axis.Valid());  modify_drive_2_clk.SetAxis(axis);    num_steps = modify_drive_2_clk.GetNumberOfSteps();  CHECK (num_steps = 10);

    // ---------------------------------------------------------------------------
    // 1) Modify the drive timing on port0
    // 2) Verify that the data and clock pins fail on port1
    // 3) Modify the compare timing on port1 to compensate for the drive offset
    // 4) See the pattern passes
    // ---------------------------------------------------------------------------
    SearchErrorsS execute_result = modify_drive_0.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Forced Fail Port1";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data + P1CP", "", true)  == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data + P3CP", "", false) == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);          // SPR Move the drive side in relationship to compare causing ia functional fail; so far so good
    execute_result = modify_compare_1.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Expect Pass Port1";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))                 // SPR Move the compare side to compensate for the drive offsetl; so far so good
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // 1) Modify the drive timing on port2
    // 2) Verify that the data and clock pins fail on port3
    // 3) Modify the compare timing on port3 to compensate for the drive offset
    // 4) See the pattern passes
    // ---------------------------------------------------------------------------
    execute_result = modify_drive_2.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Forced Fail Port3";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data + P1CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data + P3CP", "", true)  == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);
    execute_result = modify_compare_3.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Expect Pass Port3";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // Restore all the timing exceptions
    // ---------------------------------------------------------------------------
    modify_drive_0.Restore(false);
    modify_drive_2.Restore(false);
    modify_compare_1.Restore(false);
    modify_compare_3.Restore(false);
    modify_drive_0_clk.Restore(false);
    modify_drive_2_clk.Restore(false);
    DlogComment = ActiveBurst;
    DlogComment += " Restored Timing";
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // 1) Modify the clock drive timing on port0 (only the clock pin)
    // 2) Verify that the clock pin on port1 fails (data pins on port1 will pass)
    // 3) Modify the compare timing on port1 to compensate for the drive offset
    // 4) See the clock pin passes (the data pins will still fail due to shared timing)
    // ---------------------------------------------------------------------------
    execute_result = modify_drive_0_clk.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Forced Fail CLK Port1";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data",        "", false) == true);
    CHECK (CheckFailFlag    ("P1CP",                   "", true)  == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data + P3CP", "", false) == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    execute_result = modify_compare_1.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Expect Pass CLK Port1";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false)  == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data",        "", true)  == true);
    CHECK (CheckFailFlag    ("P1CP",                   "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false)  == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data + P3CP", "", false)  == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // Restore all the timing exceptions
    // ---------------------------------------------------------------------------
    modify_drive_0.Restore(false);
    modify_drive_2.Restore(false);
    modify_compare_1.Restore(false);
    modify_compare_3.Restore(false);
    modify_drive_0_clk.Restore(false);
    modify_drive_2_clk.Restore(false);
    DlogComment = ActiveBurst;
    DlogComment += " Restored Timing";
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // 1) Modify the clock drive timing on port2 (only the clock pin)
    // 2) Verify that the clock pin on port3 fails (data pins on port3 will pass)
    // 3) Modify the compare timing on port1 to compensate for the drive offset
    // 4) See the clock pin passes (other pins will still fail due to shared timing)
    // ---------------------------------------------------------------------------
    execute_result = modify_drive_2_clk.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Forced Fail CLK Port3";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data + P1CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data",        "", false) == true);
    CHECK (CheckFailFlag    ("P3CP",                   "", true)  == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    execute_result = modify_compare_3.ExecuteStep(8);
    CHECK(execute_result == SEARCH_NO_ERRORS);
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DlogComment = ActiveBurst;
    DlogComment += " Expect Pass CLK Port3";
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (IsOnTester() == true)
        CHECK(burst_result == TM_FAIL);
    else 
        CHECK(burst_result == TM_PASS);

    CHECK (CheckFailFlag    ("PG_X_Port0_Data + P0CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port1_Data + P1CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port2_Data + P2CP", "", false) == true);
    CHECK (CheckFailFlag    ("PG_X_Port3_Data",        "", true)  == true);
    CHECK (CheckFailFlag    ("P3CP",                   "", false) == true);

    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

    // ---------------------------------------------------------------------------
    // Restore all the timing exceptions
    // ---------------------------------------------------------------------------
    modify_drive_0.Restore(false);
    modify_drive_2.Restore(false);
    modify_compare_1.Restore(false);
    modify_compare_3.Restore(false);
    modify_drive_0_clk.Restore(false);
    modify_drive_2_clk.Restore(false);
    DlogComment = ActiveBurst;
    DlogComment += " Restored Timing";
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("CorrectUI"))
        RunTime.Breakpoint("CorrectUI", ActiveBurst);

}


TEST(ValidateTraining)
{
    OpVar op_var = OpVar::Find("En_ValidateTraining");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** ValidateTraining Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
        else {
            cout << "------------------------------------------------" << endl;
            cout << "  Test ValidateTraining                         " << endl;
            cout << "------------------------------------------------" << endl;
        }
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setup_objects("TestGroup_LargeRxTiming__0", "MaskTiming", "MaskLevels", "BasicLevels", "PatternSetup_X_Uni_Cmp_Ports_135");
    CHECK(setup_objects.Valid());
    DIGITAL.SetTimeout(2);
    CallbackFunction CB(ExecBurst);

    // The code below validates various conditions that may cause timing exceptions
    //
    // Ensure that the training code protects agains burst modifiers. See SPR 169858.
    // 1) Run a burst that contains burst modifiers; such as "stop on count" and "ignore fail on count"
    // 2) Change the period value which will cause the training/alignment code to go off
    // 3) Validate that we can still run a burst at the new period value.

    ActiveBurst = "Burst_X_Uni_Cmp_Ports_135_with_IFC_and_SOC";
    StringS DlogComment = ActiveBurst;
    TMResultM burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);
    if (RunTime.BreakpointActive("ValidateTraining"))
        RunTime.Breakpoint("ValidateTraining", ActiveBurst);

    // Change the period value
    Search walk_period;
    Axis axis_tper = Axis::Find("Axis_tper_533Mb_800Mb");
    walk_period.SetAxis(axis_tper);
    SearchErrorsS execute_result = walk_period.ExecuteStep(1);
    CHECK(execute_result == SEARCH_NO_ERRORS);

    // Run the burst again
    burst_result = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(burst_result == TM_PASS);

    walk_period.Restore(false);
}

