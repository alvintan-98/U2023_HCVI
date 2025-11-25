//-----------------------------------------------------------------------------
// tmuDpin96LIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dpin96_tmu driver.
// Requires a tester with at least Dpin96_32 board on any slot, and Dpin96_16 on the next slot
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include "DPIN96.h"

#include <unit_test/LtxUtso.h>
#include "tmuDpin96LIB.h"

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace
{
bool isVerbose = false;  // for debug verbose mode
UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

}
//----------------------------------------------------------------------------
#if 0
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
TEST(SelfTest)
{
    PrintTestName();
    selfTest("pin10");
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
    PrintTestName();
    char const pinname16[] = "pinGroup16";
    char const pinname32[] = "pinGroup32";
    char const pinname64[] = "pinGroup64";
    char const IU_NAME_16[] = "dd1096_16";
    char const IU_NAME_32[] = "dd1096_32";
    char const IU_NAME_64[] = "dd1096_64";
    char const drivername[] = "dpin96_tmu";

//	PinML pins16(pinname16);
    int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_16);
    UTL_AddValidationTypes(pinname16, &hwType, 1);

    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_32);
    UTL_AddValidationTypes(pinname32, &hwType, 1);
    
    hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(IU_NAME_64);
    UTL_AddValidationTypes(pinname64, &hwType, 1);
    dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

// Test the default status values
TEST( Defaults )
{
    PrintTestName();
    // run both on simulator amd tester

    // test using pinlist
    PinML pins("pinGroup1");
    CHECK(pins.Valid());

    TMU.Initialize(pins);

// ---------------------------------------------- Trigger ----------------------------------------------

    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

// ---------------------------------------------- Measure ----------------------------------------------

    CHECK_CLOSE(UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(UTL::TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pins));
    CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStopEdge(pins));

// ------------------------------------------- Miscellaneous -------------------------------------------

    CHECK_CLOSE(1.0, TMU.GetTimeout(), 1e-10);

}  // TEST(Defaults)

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate tmuVIS16EUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   tmuVIS16EUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
    if (!IsEUT()) return;
    PrintTestName();

    PinML pins("pinGroup1");

// Connection

    NEGATIVE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
    NEGATIVE(TMU.Connect(pins, TMU_BUFFERED_TO_DUT));
    TMU.Disconnect(pins);
    TMU.GetConnectPath(pins);

    NEGATIVE(TMU.SetRange(pins, 15.0, -5, UTL::TMU_MEASURE_VOLTAGE));
    CHECK(TMU.GetRangeMax(pins, UTL::TMU_MEASURE_VOLTAGE) == UTL_VOID_VALUE);
    CHECK(TMU.GetRangeMin(pins, UTL::TMU_MEASURE_VOLTAGE) == UTL_VOID_VALUE);

    NEGATIVE(TMU.SetRange(pins, 15.0, -5, UTL::TMU_MEASURE_CURRENT));
    CHECK(TMU.GetRangeMax(pins, UTL::TMU_MEASURE_CURRENT) == UTL_VOID_VALUE);
    CHECK(TMU.GetRangeMin(pins, UTL::TMU_MEASURE_CURRENT) == UTL_VOID_VALUE);

    NEGATIVE(TMU.SetFilter( pins, TMU_FILTER_BYPASS, 1 MHz ));
    NEGATIVE(TMU.SetFilter( pins, TMU_FILTER_LOW_PASS, 1 MHz ));

    CHECK(TMU.GetFilterType(pins) == (int )UTL_VOID_VALUE);
    CHECK(TMU.GetFilterFrequency(pins) == UTL_VOID_VALUE);

// Levels
    NEGATIVE(TMU.SetVoh( pins, 2 V, 40 mV ));
    NEGATIVE(TMU.SetVoh(pins, 2 V));
    NEGATIVE(TMU.SetVol( pins, -2 V, 40 mV ));
    NEGATIVE(TMU.SetVol(pins, -2 V));
//	TMU.SetVohVol( pins, 2 V, 40 mV, -2 V, 40 mV ); // commented in the tmu.cpp
    NEGATIVE(TMU.SetVohVol(pins, 2 V, -2 V));
    NEGATIVE(TMU.SetVtrig( pins, 2 V, 40 mV ));
    NEGATIVE(TMU.SetVtrig(pins, 2 V));
    CHECK(TMU.GetVoh(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetVohHysteresis(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetVol(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetVolHysteresis(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetVtrig(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetVtrigHysteresis(pins) == UTL_VOID_VALUE);
    NEGATIVE(TMU.SetIoh(pins, 200.0e-9));
    NEGATIVE(TMU.SetIol(pins, 200.0e-9));
    NEGATIVE(TMU.SetIohIol(pins, 200.0e-9, 200.0e-9));

    CHECK(TMU.GetIoh(pins) == UTL_VOID_VALUE);
    CHECK(TMU.GetIol(pins) == UTL_VOID_VALUE);

    TMUCMPStateM1D cmpState(pins.GetNumPins());
    TMUCMPStateS testState(TMU_CMP_STATE_LOW);
    TMResultM stateRes;
    NEGATIVE(TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW));
    NEGATIVE(TMU.TestCompareState(pins, testState, TMU_CMP_VOLTAGE, stateRes));

// Trigger
    UnitTestSetupObjects syncTableSetupObject("SyncTable1", "Mask1", "Levels1");
    CHECK(syncTableSetupObject.Valid());

    DIGITAL.ConnectSyncRefTrigger("Sync1", "mixPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    NEGATIVE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    NEGATIVE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    NEGATIVE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    NEGATIVE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "Sync1"));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    NEGATIVE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_PIN, "Sync1"));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    NEGATIVE(TMU.SetTrigger(pins, TMU_TRIGGER_IMMEDIATE, "Sync1"));
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));

    DIGITAL.DisconnectSyncRef("Sync1");

    TMUEdgeTypeM1D te = TMU.GetTriggerEdge(pins);
    CHECK(te == (int )UTL_VOID_VALUE);
    NEGATIVE(TMU.SetTriggerTimeDelay(pins, 1));
    NEGATIVE(TMU.SetTriggerEventDelay(pins, 1));
    FloatM1D del = TMU.GetTriggerTimeDelay(pins);
    CHECK(del == UTL_VOID_VALUE);
    UnsignedM1D edel = TMU.GetTriggerEventDelay(pins);
    CHECK(edel == UTL_VOID_VALUE);
    StringM1D sref = TMU.GetTriggerSyncRef(pins);
    CHECK(sref == "");

// Measure
    UnsignedM1D smp = TMU.GetMeasureSamples(pins);
    CHECK(smp == (unsigned )UTL_VOID_VALUE);
    NEGATIVE(TMU.SetRiseTimeMeasure(pins));
    NEGATIVE(TMU.SetRiseTimeMeasure(pins, 100));

    NEGATIVE(TMU.SetFallTimeMeasure(pins));
    NEGATIVE(TMU.SetFallTimeMeasure(pins, 100));

    NEGATIVE(TMU.SetPulseWidthMeasure(pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, 100));

    NEGATIVE(TMU.SetDelayMeasure(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, 100));
    NEGATIVE(TMU.SetDelayMeasure(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, TMUDelayDirectionS(UTL::TMU_DELAY_INPUT_TO_INPUT)));
    NEGATIVE(TMU.SetDelayMeasure(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, TMUDelayDirectionS(UTL::TMU_DELAY_INPUT_TO_INPUT), 100));

    NEGATIVE(TMU.SetFrequencyMeasure(pins, 1.0, UTL::TMU_RISING_EDGE, 10));
    NEGATIVE(TMU.SetPeriodMeasure(pins, 1.0, UTL::TMU_RISING_EDGE, 10));

    NEGATIVE(TMU.SetDutyCycleMeasure(pins, 1.0));
    NEGATIVE(TMU.SetDutyCycleMeasure(pins, 1.0, UTL::TMU_RISING_EDGE));
    NEGATIVE(TMU.SetDutyCycleMeasure(pins, 1.0, UTL::TMU_RISING_EDGE, 10));

    NEGATIVE(TMU.SetDigitizeMeasure(pins, 1.0, 100, UTL::TMU_DIGITIZE_ABSOLUTE));
    NEGATIVE(TMU.SetDigitizeMeasure(pins, 1.0, 100, UTL::TMU_RISING_EDGE, UTL::TMU_DIGITIZE_ABSOLUTE));

    FloatM1D ResultsM1D(pins.GetNumPins());
    FloatM2D ResultsM2D(pins.GetNumPins(), 10);
    NEGATIVE(TMU.MeasureRiseTime(pins, ResultsM1D, 1.0));
    NEGATIVE(TMU.MeasureRiseTime(pins, 10, ResultsM2D, 1.0));

    NEGATIVE(TMU.MeasureFallTime(pins, ResultsM1D, 1.0));
    NEGATIVE(TMU.MeasureFallTime(pins, 10, ResultsM2D, 1.0));

    NEGATIVE(TMU.MeasurePulseWidth(pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, 10, ResultsM2D, 1.0));
    NEGATIVE(TMU.MeasureDelay(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, TMUDelayDirectionS(UTL::TMU_DELAY_INPUT_TO_OUTPUT), 10, ResultsM2D, 1.0));
    NEGATIVE(TMU.MeasureDutyCycle(pins, 1.0, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1.0));
    NEGATIVE(TMU.MeasureDigitize(pins, 1.0, 10, UTL::TMU_RISING_EDGE, UTL::TMU_DIGITIZE_ABSOLUTE, ResultsM2D, 1.0));
    NEGATIVE(TMU.MeasureFrequency(pins, 1e+3, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1e+3));
    NEGATIVE(TMU.MeasurePeriod(pins, 1e-3, UTL::TMU_RISING_EDGE, 10, ResultsM1D, 1e-3));

    NEGATIVE(TMU.SetMeasureMode(pins, UTL::TMU_MEASURE_CURRENT));
    TMUMeasureModeM1D mmod = TMU.GetMeasureMode(pins);
    CHECK(mmod == (int )UTL_VOID_VALUE);
    TMUDigitizeModeM1D dmod = TMU.GetDigitizeMode(pins);
    CHECK(dmod == (int )UTL_VOID_VALUE);
    TMUComparatorM1D scmp = TMU.GetStartComparator(pins);
    CHECK(scmp == (int )UTL_VOID_VALUE);
    scmp = TMU.GetStopComparator(pins);
    CHECK(scmp == (int )UTL_VOID_VALUE);
    TMU.GetMeasureTriggerPins();

    TMUMuxModeM1D mxmod = TMU.GetMuxMode(pins);
    CHECK(mxmod == (int )UTL_VOID_VALUE);
    UnsignedM1D ps = TMU.GetPrescaler(pins);
    CHECK(ps == (unsigned )UTL_VOID_VALUE);

    NEGATIVE(TMU.ReadMeasureSamples(pins, ResultsM2D, 1.0));

    TMUStatStruct stats;
    TMUStatStruct statsSimulated;
    statsSimulated.Resize(pins.GetNumPins());
    NEGATIVE(TMU.ReadMeasureStats(pins, stats, statsSimulated));

    StringS strPat("PatternBurst1");
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, strPat, 100, 10e6, UTL::TMU_TRIGGER_NOW, ResultsM1D, 10e6));
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, strPat, 100, 10e6, UTL::TMU_TRIGGER_NOW, ResultsM1D, 10e6));
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, strPat, 100, 10e6, UTL::TMU_TRIGGER_START, ResultsM1D, 10e6));
    NEGATIVE(TMU.MeasureDelay("pin41", "pin5", UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, ResultsM1D, 1.0));

}	// TEST(NegativeTests)

TEST( Trigger )
{
    PrintTestName();

    PinML pins("pinGroup1");
    TMU.SetTrigger(pins, pins, UTL::TMU_TRIGGER_IMMEDIATE);
    CHECK_EQUAL(UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));
    CHECK_EQUAL(UTL::TMU_TRIGGER_NOW, TMU.GetTriggerMode(pins));
}	// TEST( Trigger )

TEST( Measure )
{
    PrintTestName();

    PinML pins("pinGroup1");

    TMU.SetInvalidMeasureValue(pins, 1e33);
    CHECK_CLOSE(1e33, TMU.GetInvalidMeasureValue(pins), 1e-10);
    double time = 1.0e-3;
    FloatM1D aResults(pins.GetNumPins(), 0);
    UnsignedM pulses = 1;
    FloatM1D meas;

    TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
    CHECK_EQUAL(TMU_DIGITAL_TO_DUT, TMU.GetConnectPath(pins));
    if (isSim()) // HW mode tested in the digitalTmsLIB.cpp
    {
        VERBOSE(TMU.SetDelayMeasure(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW));
        VERBOSE(TMU.SetFrequencyMeasure(pins, 1.0));
        VERBOSE(TMU.SetFrequencyMeasure(pins, 1.0, UTL::TMU_RISING_EDGE));
        VERBOSE(TMU.SetPeriodMeasure(pins, 1.0));
        VERBOSE(TMU.SetPeriodMeasure(pins, 1.0, UTL::TMU_RISING_EDGE));
        VERBOSE(TMU.MeasurePulseWidth(pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_CMP_HIGH, aResults, 1.0));
        CHECK_CLOSE(1.0, aResults, 0.1);
        VERBOSE(TMU.MeasureDelay(pins, pins, UTL::TMU_RISING_EDGE, UTL::TMU_CMP_HIGH, UTL::TMU_FALLING_EDGE, UTL::TMU_CMP_LOW, aResults, 1.0));
        CHECK_CLOSE(1.0, aResults, 0.1);
        CHECK_EQUAL(pins, TMU.GetMeasureRefPins());
        CHECK_EQUAL(UTL::TMU_RISING_EDGE, TMU.GetStartEdge(pins));
        CHECK_EQUAL(UTL::TMU_FALLING_EDGE, TMU.GetStopEdge(pins));
        VERBOSE(TMU.MeasureFrequency(pins, 1.0, UTL::TMU_RISING_EDGE, aResults, 1.0));
        CHECK_CLOSE(1.0, aResults, 0.1);
        VERBOSE(TMU.MeasurePeriod(pins, 1.0, UTL::TMU_RISING_EDGE, aResults, 1.0));
        CHECK_CLOSE(1.0, aResults, 0.1);
    }
    VERBOSE(TMU.MeasureFrequencyByCount(pins, pulses, 10e6, meas, FloatM1D(pins.GetNumPins(), 0.0)));
    VERBOSE(TMU.Disconnect(pins));
    CHECK_EQUAL(TMU_DISCONNECTED, TMU.GetConnectPath(pins));
}

TEST( Miscellaneous )
{
    PrintTestName();

    PinML pins("pinGroup1");

    VERBOSE(TMU.SetTimeout(2.0));
    CHECK_CLOSE(2.0, TMU.GetTimeout(), 1e-10);
    VERBOSE(TMU.SetTimeout(1.0));
    CHECK_CLOSE(1.0, TMU.GetTimeout(), 1e-10);
    CHECK_EQUAL(false, TMU.Wait(pins));

}	// TEST( Miscellaneous )

// This test is designed to test sharing of m_tmsStartMuxer
// by various TMU APIs and DIGITAL.ConnectSyncRefTrigger
TEST(MixConnectSyncRefTriggerAndTMU)
{
    PrintTestName();

    if (!IsEUT()) return;

    const PinM pinSyncSrc("mixPin");
    const StringS syncTable("SyncTable1");
    const StringS syncRow("Sync1");

    const PinML pins("pinGroup1");
    FloatM1D meas;
    FloatM1D results(pins.GetNumPins(), 0.0);

    UnitTestSetupObjects setupObjects(syncTable);
    CHECK(setupObjects.Valid());
    TMU.Initialize(pins);

    //-----------------------------------------------------------------------------------------
    // NO CONTENTION CASE #1
    //-----------------------------------------------------------------------------------------

    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.

    //  UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK
    TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE);

    //  UTL_TMU_MEASURE_FREQUENCY_TASK
    TMU.MeasureFrequency(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    //  UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK
    TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE);

    //  UTL_TMU_MEASURE_PERIOD_TASK
    TMU.MeasurePeriod(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    //  UTL_TMU_ATOMIC_MEASURE_DELAY_TASK
    TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW);

    //  UTL_TMU_MEASURE_DELAY_TASK
    TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, 1.0);

    //  UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK
    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW);

    //  UTL_TMU_MEASURE_PULSEWIDTH_TASK
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, 1.0);

    //  UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK
    TMU.MeasureFrequencyByCount(pins, 1.0, 10e6, meas, results);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU. SPR146837.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    //-----------------------------------------------------------------------------------------
    // NO CONTENTION CASE #2
    //-----------------------------------------------------------------------------------------

    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE);
    TMU.MeasureFrequency(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE);
    TMU.MeasurePeriod(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW);
    TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, 1.0);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW);
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, 1.0);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    // Acquire and immediately release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.MeasureFrequencyByCount(pins, 1.0, 10e6, meas, results);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);

    //-----------------------------------------------------------------------------------------
    // HAS CONTENTION CASE
    //-----------------------------------------------------------------------------------------

    // Acquire but do not release m_tmsStartMuxer for SyncRef.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // All should error because m_tmsStartMuxer is owned by SyncRef.

    NEGATIVE(TMU.MeasureFrequency(pins, 1.0, UTL::TMU_RISING_EDGE, results, 1.0));
    NEGATIVE(TMU.MeasurePeriod(pins, 1.0, UTL::TMU_RISING_EDGE, results, 1.0));
    NEGATIVE(TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, 1.0));
    NEGATIVE(TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, 1.0));
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, 1.0, 10e6, meas, results));
    NEGATIVE(TMU.Start(pins));

    // Release m_tmsStartMuxer for SyncRef.
    DIGITAL.DisconnectSyncRef(syncRow);

    // Should be no problem using m_tmsStartMuxer for TMU after DIGITAL.DisconnectSyncRef.
    TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE);
    TMU.MeasureFrequency(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE);
    TMU.MeasurePeriod(pins, 1.0, TMU_RISING_EDGE, results, 1.0);

    TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW);
    TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, results, 1.0);

    TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW);
    TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, 1.0);

    TMU.MeasureFrequencyByCount(pins, 1.0, 10e6, meas, results);

    // Should be no problem using m_tmsStartMuxer for SyncRef after TMU.
    DIGITAL.ConnectSyncRefTrigger(syncRow, pinSyncSrc, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.DisconnectSyncRef(syncRow);
}
