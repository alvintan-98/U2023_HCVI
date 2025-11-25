//-----------------------------------------------------------------------------
// digitalTmsLib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dpin96_tmu driver.
// Requires a tester with at least Dpin96_32 board on any slot, and Dpin96_16 on the next slot.
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>


#include "DPIN96.h"

#include <unit_test/LtxUtso.h>

using namespace std;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{

double patternFrequency = 1 / 10.05e-6;  // 99502.4875621890547263681592039800995024875621890547263681592...

bool OutOfTolerance(FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
{
    FloatM1D loVal(expected - tolerance);
    FloatM1D hiVal(expected + tolerance);
    return (loVal.AnyGreater(actual) || hiVal.AnyLess(actual));
}

}

//----------------------------------------------------------------------------
// This must be the first test
#if 0
TEST (LoadBoardCheck)
{
    if (!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0)));  // no load board
}
#endif

// *****************************************************************************

TEST(IntervalCounter)
{
    UnitTestSetupObjects setupObjects("TestGroup1__0", "Mask1", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    StringS BurstName("PatternBurst1");

    PinML pins("pinGroup2");              // P28+P29+P30+P31 
    PinML pinGroup1("pinGroup1");         // P00+P01+P02+P03
    PinML pinsSingle("pinGroup28");       // P28
    PinML pin03("P03");                   // P03
    PinML pinGroup4("pinGroup4");         // P20+P21+P22+P23 // sparse ones
    PinML refpins("pinGroup3");           // P08+P09+P10+P11 // sparse zeroes
    PinML pinGroup4Single("pinGroup4_20");           // P20             // sparse ones
    PinML refpinsSingle("pinGroup3_08");  // P08             // sparse zeroes

    TMU.Initialize(pins);
    TMU.Initialize(pinGroup1);
    TMU.Initialize(pinsSingle);
    TMU.Initialize(pin03);
    TMU.Initialize(pinGroup4);
    TMU.Initialize(refpins);
    TMU.Initialize(pinGroup4Single);
    TMU.Initialize(refpinsSingle);

    FloatS timeout(TMU.GetTimeout());

    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D resultsSingle(pinsSingle.GetNumPins(), 0.0);
    UnsignedM1D count;
    TMUStatusM1D resStatus;
    TMUStatusM1D resStatusSingle;
    TMU.ReadStatus(pinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);  // SPR_134625
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(0.001);

    BoolM timedout(false);
    double patternPeriod = 1 / patternFrequency;
    double waitAfterFlag(55 * patternPeriod);  // SPR167100 Wait for pattern data to get through the hardware pipeline
    FloatM1D expVal(pins.GetNumPins(), patternPeriod);
    FloatM1D expResolution(pins.GetNumPins(), patternPeriod * 0.01);

    FloatM1D expValSingle(pinsSingle.GetNumPins(), patternPeriod);
    FloatM1D expResolutionSingle(pinsSingle.GetNumPins(), patternPeriod * 0.01);

    //--------------------------------------------------------------------------    
    // SPR167100
    // For each API test call it once with one set of parameters
    // and call it again with a different set of parameters.
    //--------------------------------------------------------------------------    

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 1;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 1;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPulseWidthMeasure(refpinsSingle, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH);
    TMU.ReadStatus(refpinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(refpinsSingle);
    TMU.ReadMeasureAverage(refpinsSingle, resultsSingle, expValSingle);
    TMU.ReadStatus(refpinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(refpinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(refpinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(refpinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 8;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPulseWidthMeasure(pinsSingle, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW);
    TMU.ReadStatus(pinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    TMU.ReadStatus(pinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 8;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPulseWidthMeasure(pin03, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pin03);
    TMU.ReadMeasureAverage(pin03, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pin03));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pin03));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pin03));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 8;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPulseWidthMeasure(pinsSingle, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 1;
    expVal[SITE_1][1] = patternPeriod * 2;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 1;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 8;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pinGroup1, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinGroup1));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 8;
    expVal[SITE_1][1] = patternPeriod * 4;
    expVal[SITE_1][2] = patternPeriod * 2;
    expVal[SITE_1][3] = patternPeriod;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 1;
    expVal[SITE_1][1] = patternPeriod * 2;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 1;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 8;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pinGroup1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinGroup1));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 8;
    expVal[SITE_1][1] = patternPeriod * 4;
    expVal[SITE_1][2] = patternPeriod * 2;
    expVal[SITE_1][3] = patternPeriod;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 1;  // 1e-05
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 1;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinsSingle, pinGroup4Single, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(pinGroup4Single, TMU.GetMeasureRefPins());
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 3;  // 3e-05
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 3;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_EQUAL(refpinsSingle, TMU.GetMeasureRefPins());
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 4;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 4;  // 4e-05
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 4;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 4;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 4;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 3;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 3;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_EQUAL(refpinsSingle, TMU.GetMeasureRefPins());
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 5;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 5;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetDelayMeasure(pinGroup4Single, refpinsSingle, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinGroup4Single);
    TMU.ReadMeasureAverage(pinGroup4Single, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinGroup4Single));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4Single));
    CHECK_EQUAL(refpinsSingle, TMU.GetMeasureRefPins());
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 3;
    expVal[SITE_1][1] = patternPeriod * 5;
    expVal[SITE_1][2] = patternPeriod * 7;
    expVal[SITE_1][3] = patternPeriod * 9;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 3;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 5;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 7;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 9;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasureDelay(pinGroup4, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4));
    CHECK_EQUAL(refpins, TMU.GetMeasureRefPins());
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 4;
    expVal[SITE_1][1] = patternPeriod * 6;
    expVal[SITE_1][2] = patternPeriod * 8;
    expVal[SITE_1][3] = patternPeriod * 10;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 6;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 10;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasureDelay(pinGroup4, refpins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 4;
    expVal[SITE_1][1] = patternPeriod * 6;
    expVal[SITE_1][2] = patternPeriod * 8;
    expVal[SITE_1][3] = patternPeriod * 10;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 6;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 10;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasureDelay(pinGroup4, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 16;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPeriodMeasure(pin03, 1 / patternPeriod, TMU_RISING_EDGE);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pin03);
    TMU.ReadMeasureAverage(pin03, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pin03));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pin03));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pin03));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 16;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPeriodMeasure(pinsSingle, 1 / patternPeriod, TMU_FALLING_EDGE);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 16;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPeriodMeasure(pin03, 1 / patternPeriod, TMU_FALLING_EDGE);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pin03);
    TMU.ReadMeasureAverage(pin03, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pin03));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pin03));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pin03));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expValSingle[SITE_1][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternPeriod * 16;
    expResolutionSingle = expValSingle * 0.01;

    TMU.SetPeriodMeasure(pinsSingle, 1 / patternPeriod);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, expResolutionSingle);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expValSingle, resultsSingle, expResolutionSingle))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 2;
    expVal[SITE_1][1] = patternPeriod * 4;
    expVal[SITE_1][2] = patternPeriod * 8;
    expVal[SITE_1][3] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 16;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePeriod(pinGroup1, 1 / patternPeriod, TMU_RISING_EDGE, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pinGroup1));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup1));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup1));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 16;
    expVal[SITE_1][1] = patternPeriod * 8;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 2;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePeriod(pins, 1 / patternPeriod, TMU_FALLING_EDGE, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pins));
    CHECK_CLOSE(expVal, results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    RunTime.Breakpoint("AfterTest", "IntervalCounter");
    DIGITAL.Disconnect("DataPins", DIGITAL_DCL_TO_DUT);
}


TEST(IntervalCounterFailOneSite)
{
    std::cout << "Test IntervalCounterFailOneSite " << std::endl;


    UnitTestSetupObjects setupObjects("TestGroup1__0", "Mask1", "LevelsFailsSite3", "PatternSetup1");
    CHECK(setupObjects.Valid());
    StringS BurstName("PatternBurst1");

    PinML pins("pinGroup2");              // P28+P29+P30+P31 
    PinML pinGroup1("pinGroup1");         // P00+P01+P02+P03
    PinML pinsSingle("pinGroup28");       // P28
    PinML pin03("P03");                   // P03
    PinML pinGroup4("pinGroup4");         // P20+P21+P22+P23 // sparse ones
    PinML refpins("pinGroup3");           // P08+P09+P10+P11 // sparse zeroes
    PinML pinGroup4Single("pinGroup4_20");           // P20             // sparse ones
    PinML refpinsSingle("pinGroup3_08");  // P08             // sparse zeroes

    TMU.Initialize(pins);
    TMU.Initialize(pinGroup1);
    TMU.Initialize(pinsSingle);
    TMU.Initialize(pin03);
    TMU.Initialize(pinGroup4);
    TMU.Initialize(refpins);
    TMU.Initialize(pinGroup4Single);
    TMU.Initialize(refpinsSingle);

    FloatS timeout(TMU.GetTimeout());

    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D resultsSingle(pinsSingle.GetNumPins(), 0.0);
    UnsignedM1D count;
    TMUStatusM1D resStatus;
    TMUStatusM1D resStatusSingle;
    TMU.ReadStatus(pinsSingle, resStatusSingle, UTL::TMU_STATUS_IDLE);  // SPR_134625
    CHECK_EQUAL(UTL::TMU_STATUS_IDLE, resStatusSingle);

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(0.001);

    BoolM timedout(false);
    double patternPeriod = 1 / patternFrequency;
    double waitAfterFlag(55 * patternPeriod);  // SPR167100 Wait for pattern data to get through the hardware pipeline
    FloatM1D expVal(pins.GetNumPins(), patternPeriod);
    FloatM1D expResolution(pins.GetNumPins(), patternPeriod * 0.01);

    FloatM1D expValSingle(pinsSingle.GetNumPins(), patternPeriod);
    FloatM1D expResolutionSingle(pinsSingle.GetNumPins(), patternPeriod * 0.01);


    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 1;
    expVal[SITE_1][1] = patternPeriod * 2;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 8;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pinGroup1, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinGroup1));

    FloatS1D site1Results = results[SITE_1];
    FloatS1D site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 8;
    expVal[SITE_1][1] = patternPeriod * 4;
    expVal[SITE_1][2] = patternPeriod * 2;
    expVal[SITE_1][3] = patternPeriod;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);

    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 1;
    expVal[SITE_1][1] = patternPeriod * 2;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 1;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 8;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pinGroup1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinGroup1));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 8;
    expVal[SITE_1][1] = patternPeriod * 4;
    expVal[SITE_1][2] = patternPeriod * 2;
    expVal[SITE_1][3] = patternPeriod;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePulseWidth(pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }


    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 4;
    expVal[SITE_1][1] = patternPeriod * 6;
    expVal[SITE_1][2] = patternPeriod * 8;
    expVal[SITE_1][3] = patternPeriod * 10;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 6;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 10;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasureDelay(pinGroup4, refpins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, expVal);
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 4;
    expVal[SITE_1][1] = patternPeriod * 6;
    expVal[SITE_1][2] = patternPeriod * 8;
    expVal[SITE_1][3] = patternPeriod * 10;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 6;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 10;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasureDelay(pinGroup4, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expVal);
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinGroup4));
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinGroup4));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }


    //--------------------------------------------------------------------------    
    expVal[SITE_1][0] = patternPeriod * 16;
    expVal[SITE_1][1] = patternPeriod * 8;
    expVal[SITE_1][2] = patternPeriod * 4;
    expVal[SITE_1][3] = patternPeriod * 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternPeriod * 16;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternPeriod * 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternPeriod * 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternPeriod * 2;
    expResolution = expVal * 0.01;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.StartPattern(BurstName);
    timedout = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(timedout == false);
    TIME.Wait(waitAfterFlag);
    TMU.MeasurePeriod(pins, 1 / patternPeriod, TMU_FALLING_EDGE, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pins));
    site1Results = results[SITE_1];
    site1Expect = expVal[SITE_1];
    CHECK_CLOSE(site1Expect, site1Results, expResolution);
    DIGITAL.AbortPattern();
    if (OutOfTolerance(expVal, results, expResolution))
    {
        std::stringstream ss;
        ss << "LINE " << __LINE__;
        RunTime.Breakpoint("IntervalCounterFailed", ss.str().c_str());
    }

    RunTime.Breakpoint("AfterTest", "IntervalCounter");
    DIGITAL.Disconnect("DataPins", DIGITAL_DCL_TO_DUT);

    std::cout << "Test Complete " << std::endl;
}

TEST(FrequencyCounter)
{
    UnitTestSetupObjects setupObjects("TestGroup1__0", "Mask1", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    StringS BurstName("PatternBurst1");

    PinML pins("pinGroup2");  // pinGroup2 = "P28+P29+P30+P31"
    PinML pinsSingle("pinGroup28");

    TMU.Initialize(pins);
    TMU.Initialize(pinsSingle);

    FloatM1D results(pins.GetNumPins(), 0.0);
    FloatM1D resultsSingle(pinsSingle.GetNumPins(), 0.0);

    double patRes = 0.1 * patternFrequency;
    FloatM1D expVal(pins.GetNumPins(), patternFrequency);
    FloatM1D tolerance(pins.GetNumPins(), patRes);

    FloatM1D expValSingle(pinsSingle.GetNumPins(), patternFrequency);
    FloatM1D toleranceSingle(pinsSingle.GetNumPins(), patRes);

    expValSingle[SITE_1][0] = patternFrequency / 16;
    if (ActiveSites.GetNumSites() > 1) expValSingle[SITE_2][0] = patternFrequency / 16;
    toleranceSingle = expValSingle * 0.13;

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    DIGITAL.StartPattern(BurstName);
    // TIME.Wait(50e-6);
    TMU.SetFrequencyMeasure(pinsSingle, expValSingle, TMU_FALLING_EDGE);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, toleranceSingle);
    DIGITAL.AbortPattern();

    DIGITAL.StartPattern(BurstName);
    // TIME.Wait(50e-6);
    TMU.SetFrequencyMeasure(pinsSingle, expValSingle);
    TMU.Start(pinsSingle);
    TMU.ReadMeasureAverage(pinsSingle, resultsSingle, expValSingle);
    CHECK_EQUAL(UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pinsSingle));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pinsSingle));
    CHECK_CLOSE(expValSingle, resultsSingle, toleranceSingle);
    DIGITAL.AbortPattern();

    expVal[SITE_1][0] = patternFrequency / 16;
    expVal[SITE_1][1] = patternFrequency / 8;
    expVal[SITE_1][2] = patternFrequency / 4;
    expVal[SITE_1][3] = patternFrequency / 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternFrequency / 16;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternFrequency / 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][2] = patternFrequency / 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][3] = patternFrequency / 2;
    tolerance = expVal * 0.13;

    DIGITAL.StartPattern(BurstName);
    // TIME.Wait(50e-6);
    TMU.MeasureFrequency(pins, expVal, TMU_FALLING_EDGE, results, expVal);
    CHECK_EQUAL(UTL::TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStartEdge(pins));
    CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pins));
    CHECK_CLOSE(expVal, results, tolerance);
    DIGITAL.AbortPattern();

    RunTime.Breakpoint("AfterTest", "FrequencyCounter");
    DIGITAL.Disconnect("DataPins", DIGITAL_DCL_TO_DUT);
}

TEST(FrequencyCounterByCount)
{
   UnitTestSetupObjects setupObjects("TestGroup1__0", "Mask1", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    RunTime.Breakpoint("BeforeTest", "FrequencyCounterByCount");
    StringS BurstName("PatternBurst1");

    PinML pinsFC1("pinGroupFC1");  // pinGroupFC1 = "P30+P31"
    PinML pinsFC2("pinGroupFC2");  // pinGroupFC2 = "P28+P29"

    FloatM1D results;
    UnsignedM1D resCount;
    FloatM1D resGateTime;
    FloatM1D resResolution;

    int nCount = 100;
    UnsignedM1D count(pinsFC1.GetNumPins(), nCount);
    FloatM1D expVal(pinsFC1.GetNumPins(), 0.0);
    FloatM1D expResolution(pinsFC1.GetNumPins(), 0.0);
    FloatM1D gateTime(pinsFC1.GetNumPins(), 0.0);

    expVal[SITE_1][0] = patternFrequency / 4;
    expVal[SITE_1][1] = patternFrequency / 2;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternFrequency / 4;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternFrequency / 2;
    gateTime[SITE_1][0] = nCount / expVal[SITE_1][0];
    gateTime[SITE_1][1] = nCount / expVal[SITE_1][1];
    if (ActiveSites.GetNumSites() > 1) gateTime[SITE_2][0] = nCount / expVal[SITE_2][0];
    if (ActiveSites.GetNumSites() > 1) gateTime[SITE_2][1] = nCount / expVal[SITE_2][1];
    expResolution[SITE_1][0] = 1 / gateTime[SITE_1][0];
    expResolution[SITE_1][1] = 1 / gateTime[SITE_1][1];
    if (ActiveSites.GetNumSites() > 1) expResolution[SITE_2][0] = 1 / gateTime[SITE_2][0];
    if (ActiveSites.GetNumSites() > 1) expResolution[SITE_2][1] = 1 / gateTime[SITE_2][1];

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    DIGITAL.StartPattern(BurstName);
    TIME.Wait(50e-6);
    TMU.MeasureFrequencyByCount(pinsFC1, count, expVal, results, expVal);
    CHECK_CLOSE(expVal, results, expVal * 0.1);
    TMU.ReadPulseCount(pinsFC1, resCount, count);
    CHECK_CLOSE(count, resCount, 3);
    TMU.ReadGateTime(pinsFC1, resGateTime, gateTime);
    CHECK_CLOSE(gateTime, resGateTime, gateTime * 0.1);
    TMU.ReadResolution(pinsFC1, resResolution, expResolution);
    CHECK_CLOSE(expResolution, resResolution, expResolution * 0.1);

    DIGITAL.AbortPattern();

    expVal[SITE_1][0] = patternFrequency / 16;
    expVal[SITE_1][1] = patternFrequency / 8;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][0] = patternFrequency / 16;
    if (ActiveSites.GetNumSites() > 1) expVal[SITE_2][1] = patternFrequency / 8;
    gateTime[SITE_1][0] = nCount / expVal[SITE_1][0];
    gateTime[SITE_1][1] = nCount / expVal[SITE_1][1];
    if (ActiveSites.GetNumSites() > 1) gateTime[SITE_2][0] = nCount / expVal[SITE_2][0];
    if (ActiveSites.GetNumSites() > 1) gateTime[SITE_2][1] = nCount / expVal[SITE_2][1];
    expResolution[SITE_1][0] = 1 / gateTime[SITE_1][0];
    expResolution[SITE_1][1] = 1 / gateTime[SITE_1][1];
    if (ActiveSites.GetNumSites() > 1) expResolution[SITE_2][0] = 1 / gateTime[SITE_2][0];
    if (ActiveSites.GetNumSites() > 1) expResolution[SITE_2][1] = 1 / gateTime[SITE_2][1];

    DIGITAL.StartPattern(BurstName);
    TIME.Wait(50e-6);
    TMU.MeasureFrequencyByCount(pinsFC2, count, expVal, results, expVal);
    CHECK_CLOSE(expVal, results, expVal * 0.1);
    TMU.ReadPulseCount(pinsFC2, resCount, count);
    CHECK_CLOSE(count, resCount, 2);
    TMU.ReadGateTime(pinsFC2, resGateTime, gateTime);
    CHECK_CLOSE(gateTime, resGateTime, gateTime * 0.1);
    TMU.ReadResolution(pinsFC2, resResolution, expResolution);
    CHECK_CLOSE(expResolution, resResolution, expResolution * 0.1);

    DIGITAL.AbortPattern();
}

// set start signal and measure period.
// test frequency counter..
// set start signal, stop signal and polarity.
// test interval counter...
// test normal case
// test time out case
// test overflow case

TEST(MeasureFrequencyByCountRepeatability)
{
    UnitTestSetupObjects setupObjects("TestGroup_2__0", "Mask1", "Levels1", "PatternSetup1");
    CHECK(setupObjects.Valid());
    RunTime.Breakpoint("BeforeTest", "FrequencyCounterByCount");
    StringS BurstName("PatternBurst2");
    
    PinM pin("P15");  
    
    FloatM1D results;
    UnsignedM1D resCount;
    FloatM1D resGateTime;
    FloatM1D resResolution;
    
    FloatS MaxExpectedFrequency(100E6);
    int nCount = 1000;
    
    int num_steps = 20;
    int numExecs = 200;
    int sampleSize = 500;
    
    FloatM    meas;
    FloatM2D  measurement(num_steps + 1, numExecs);
    IntM2D    count(num_steps + 1, numExecs);  
    FloatM    gate_time = sampleSize / MaxExpectedFrequency;
    FloatM  reso = 1.0 / gate_time;
    meas.SetUnits("Hz");
    MaxExpectedFrequency.SetUnits("Hz");

    FloatS    simMeas = patternFrequency;

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
    BoolM fstatus;

  const SITE  site1 = ActiveSites.Begin().GetValue();


  DIGITAL.StartPattern(BurstName);
  TIME.Wait(1e-3);
  TMU.MeasureFrequencyByCount(pin, sampleSize, MaxExpectedFrequency,
                              meas, simMeas);
  DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
  fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
  DIGITAL.WaitForPattern();
  DLOG.Value(pin, meas, simMeas* 0.9, simMeas * 1.1, "Hz");

  TMU.ReadGateTime(pin, gate_time, gate_time); // read actual gate time
  //  TMU.ReadResolution([pin, reso, reso);         // read actual resolution

  gate_time.SetUnits("s");
  reso.SetUnits("Hz");


  cout << endl
       << "MeasurePin:           " << pin << endl
       << "SampleSize:           " << sampleSize << endl
       << "MaxExpectedFrequency: " << MaxExpectedFrequency << endl
       << "Mesured Value         " << meas << endl
       << "Gate Time:            " << gate_time[site1] << endl;
      //       << "Resolution:           " << reso[site1] << endl;


    UnsignedS ssize = sampleSize;
    for (int i = 0; i <= num_steps; ++i) {
        //        cout << "sample loop = " << i << std::endl;
        DIGITAL.StartPattern(BurstName);
        TIME.Wait(1e-3);

        for (int n = 0; n < numExecs; ++n) {
            TMU.MeasureFrequencyByCount(pin, ssize, MaxExpectedFrequency, meas, simMeas);
            
            measurement.SetValue(i, n, meas);
            UnsignedM ccount = FloatM(gate_time) * meas;
            count.SetValue(i, n, ccount);
        }
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.WaitForPattern();
        ssize = ssize +1;
    }

  for (SiteIter site_i = ActiveSites.Begin(); !site_i.End(); ++site_i)  {
      const SITE  site = *site_i;
      
      cout << "  " << site_i << endl;
      UnsignedS ssize = sampleSize;
      for (int i = 0; i <= num_steps; ++i)   {
          FloatS  min_measurement = MATH.Min(measurement[site][i]);
          FloatS  max_measurement = MATH.Max(measurement[site][i]);
          min_measurement.SetUnits("Hz");
          max_measurement.SetUnits("Hz");
          
          int  min_count = MATH.Min(count[site][i]);
          int  max_count = MATH.Max(count[site][i]);
          
          
          cout << "    " << left << fixed << setprecision(4)
               << ssize << " :  "
               << setprecision(5)
               << "measurement[" << ssize << "] = " << min_measurement << "..." << max_measurement
               << "  (count = " << min_count << "..." << max_count << ")";
          CHECK((max_count - min_count) <=4);
          if ((max_count - min_count) > 4) {
              cout << "  *** NG ***";
          }
          cout << endl;
          ssize = ssize +1;
      }
      cout << endl;
  }
}










