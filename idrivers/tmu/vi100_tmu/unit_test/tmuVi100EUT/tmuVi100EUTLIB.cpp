/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//-----------------------------------------------------------------------------
// tmuVi100EUTLIB.cpp
//-----------------------------------------------------------------------------

#include "../tmuVi100UT.h" // code shared by EUT and HUT

using namespace LTXC;
using namespace VI100_TMU_UT;


// Test blocks that can be disabled
#define TEST_DEFAULTS                       1
#define TEST_NEGATIVE                       1
#define TEST_NOOP                           1
#define TEST_CONSTRAINTS                    1
#define TEST_CONNECTION                     1
#define TEST_LEVELS                         1
#define TEST_MEASURE_SETUP                  1
#define TEST_TRIGGER_SETUP                  1
#define TEST_FREQUENCY_BY_COUNT             1
#define TEST_INITIALIZE                     1

namespace
{
    //----------------------------------------------------------------------------
    // Pins

    //----------------------------------------------------------------------------
    // Helper functions and classes
    //----------------------------------------------------------------------------

} // namespace

#if TEST_DEFAULTS
//------------------------------------------------------------------------------
// Test default values after test program load and again after start-of-test and end-of-test.
// Note: This test is available in EUT and HUT. If one changes, make sure both of them in EUT and HUT are considered and have corresponding modification.
//------------------------------------------------------------------------------
TEST(Defaults)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    for (int cnt(0); cnt < 3; ++cnt) {
        switch (cnt) {
        case 0:
            subTestHeader("UTL_DRIVER_EVENT_PROGRAM_POST_LOAD");
            processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
            break;
        case 1:
            subTestHeader("UTL_DRIVER_EVENT_PROGRAM_START");
            processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
            break;
        case 2:
            subTestHeader("UTL_DRIVER_EVENT_END_OF_TEST");
            processEvent(UTL_DRIVER_EVENT_END_OF_TEST);
            break;
        default: break;
        }

        // ---------------------------------------------- Connect ----------------------------------------------
        VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

        // ---------------------------------------------- Levels -----------------------------------------------
        VERBOSE_CHECK(checkClose(pins, VI100_VOH_DFLT, TMU.GetVoh(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_VOH_HYST_DFLT, TMU.GetVohHysteresis(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_VOL_DFLT, TMU.GetVol(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_VOL_HYST_DFLT, TMU.GetVolHysteresis(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_IOH_DFLT, TMU.GetIoh(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, VI100_IOL_DFLT, TMU.GetIol(pins), PRECISION));

        // ---------------------------------------------- Trigger ----------------------------------------------
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_NOW, TMU.GetTriggerMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE, TMU.GetTriggerEdge(pins)));
        VERBOSE_CHECK(checkClose(pins, 0.0, TMU.GetTriggerTimeDelay(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, 0, TMU.GetTriggerEventDelay(pins)));
        VERBOSE_CHECK(checkEqual(pins, "", TMU.GetTriggerSyncRef(pins)));

        // ---------------------------------------------- Measure ----------------------------------------------
        VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins), PRECISION));
        VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_CMP_LOW, TMU.GetStartComparator(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH, TMU.GetStopComparator(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE, TMU.GetStartEdge(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE, TMU.GetStopEdge(pins)));
        VERBOSE_CHECK(checkEqual(pins, VI100_MEASURE_SAMPLES_DFLT, TMU.GetMeasureSamples(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_NON_MUXED, TMU.GetMuxMode(pins)));
        VERBOSE_CHECK(checkEqual(pins, TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode(pins)));

        // ---------------------------------------------- Misc -------------------------------------------------
        VERBOSE_CHECK(checkClose(pins, VI100_TIMEOUT_DFLT, TMU.GetTimeout(), PRECISION));
    }
    // perform all tests in sot state
    processEvent(UTL_DRIVER_EVENT_PROGRAM_START);
}
#endif

#if TEST_NEGATIVE
//------------------------------------------------------------------------------
// Negative test of routines
//------------------------------------------------------------------------------
TEST(Negative)
{
    PrintTestName();

    FloatM1D const floatM1Dvoid(UTL_VOID);
    FloatM2D const floatM2Dvoid(UTL_VOID);

    PinML pins("AllVi100");
    PinML testPins("Bank1_A");
    PinML refPins("Bank4_A");
    CHECK(pins.Valid());
    CHECK(testPins.Valid());
    CHECK(refPins.Valid());

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // exceed higher/lower bound
    FloatM1D dummyResultM1D;
    FloatM2D dummyResultM2D;
    NEGATIVE(TMU.SetTimeout(Higher(VI100_TIMEOUT_MAX)));
    NEGATIVE(TMU.SetTimeout(Lower(VI100_TIMEOUT_MIN)));
    NEGATIVE(TMU.SetMeasureMode(pins, static_cast<TMU_MEASURE_MODE>(-1)));
    NEGATIVE(TMU.SetMeasureMode(pins, static_cast<TMU_MEASURE_MODE>(TMU_MEASURE_CURRENT + 1)));
    NEGATIVE(TMU.SetDelayMeasure(testPins, refPins, static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_COMPARATOR>(-1), static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN_MASK + 1), VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetDelayMeasure(testPins, refPins, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_MID), static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN), VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetRiseTimeMeasure(pins, VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetRiseTimeMeasure(pins, VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetFallTimeMeasure(pins, VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetFallTimeMeasure(pins, VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetFrequencyMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(-1), VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetFrequencyMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetPeriodMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(-1), VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetPeriodMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetPulseWidthMeasure(pins, static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_COMPARATOR>(-1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN_MASK), VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetPulseWidthMeasure(pins, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN_MASK + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_MID), VI100_MEASURE_SAMPLES_MAX + 1));
    NEGATIVE(TMU.SetDigitizeMeasure(pins, 20.0e6, VI100_MEASURE_SAMPLES_MIN - 1, static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_DIGITIZE_MODE>(-1)));
    NEGATIVE(TMU.SetDigitizeMeasure(pins, 20.0e6, VI100_MEASURE_SAMPLES_MAX + 1, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_DIGITIZE_MODE>(TMU_DIGITIZE_RELATIVE + 1)));
    NEGATIVE(TMU.SetDutyCycleMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(-1), VI100_MEASURE_SAMPLES_MIN - 1));
    NEGATIVE(TMU.SetDutyCycleMeasure(pins, 20.0e6, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), VI100_MEASURE_SAMPLES_MAX + 1));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureDelay(testPins, refPins, static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_COMPARATOR>(-1), static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN_MASK + 1), VI100_MEASURE_SAMPLES_MIN - 1, dummyResultM2D, 0));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureDelay(testPins, refPins, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1), static_cast<TMU_COMPARATOR>(TMU_CMP_MID), static_cast<TMU_EDGE_TYPE>(-1), static_cast<TMU_COMPARATOR>(TMU_CMP_REF_PIN), VI100_MEASURE_SAMPLES_MAX + 1, dummyResultM2D, 0));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureRiseTime(pins, (VI100_MEASURE_SAMPLES_MAX >> 1) + 1, dummyResultM2D, 0));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureFallTime(pins, (VI100_MEASURE_SAMPLES_MAX >> 1) + 1, dummyResultM2D, 0));
    NEGATIVE(TMU.MeasureFrequency(pins, 20.0e6, TMU_RISING_EDGE, VI100_MEASURE_SAMPLES_MAX, dummyResultM1D, 0));
    NEGATIVE(TMU.MeasurePeriod(pins, 20.0e6, TMU_FALLING_EDGE, VI100_MEASURE_SAMPLES_MAX, dummyResultM1D, 0));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, (VI100_MEASURE_SAMPLES_MAX >> 1) + 1, dummyResultM2D, 0));
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureDigitize(pins, 20.0e6, VI100_MEASURE_SAMPLES_MAX + 1, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, dummyResultM2D, 0));
    NEGATIVE(TMU.MeasureDutyCycle(pins, 20.0e6, TMU_FALLING_EDGE, VI100_MEASURE_SAMPLES_MAX >> 1, dummyResultM1D, 0));
    NEGATIVE(TMU.SetVoh(pins, Higher(VI100_VOH_MAX)));
    NEGATIVE(TMU.SetVoh(pins, Lower(VI100_VOH_MIN)));
    NEGATIVE(TMU.SetVol(pins, Higher(VI100_VOL_MAX)));
    NEGATIVE(TMU.SetVol(pins, Lower(VI100_VOL_MIN)));
    NEGATIVE(TMU.SetIoh(pins, Higher(VI100_IOH_MAX)));
    NEGATIVE(TMU.SetIoh(pins, Lower(VI100_IOH_MIN)));
    NEGATIVE(TMU.SetIol(pins, Higher(VI100_IOL_MAX)));
    NEGATIVE(TMU.SetIol(pins, Lower(VI100_IOL_MIN)));

    TMUCMPStateM1D cmpState;
    TMResultM stateRes;
    VERBOSE(VI.SetMeasureVRange(pins, 1.25));
    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE(TMU.SetVohVol(pins, Higher(1.25), Lower(-1.25)));
    VERBOSE(TMU.SetFallTimeMeasure(pins));
    NEGATIVE(TMU.Start(pins));
    NEGATIVE(TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, static_cast<TMUCMPStateS>(UTL_VOID)));
    NEGATIVE(TMU.TestCompareState (pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes));

    VERBOSE(VI.SetMeasureIRange(pins, 0.005));
    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));
    VERBOSE(TMU.SetIohIol(pins, Higher(0.005), Lower(-0.005)));
    VERBOSE(TMU.SetFallTimeMeasure(pins));
    NEGATIVE(TMU.Start(pins));
    NEGATIVE(TMU.ReadCompareState(pins, TMU_CMP_CURRENT, cmpState, static_cast<TMUCMPStateS>(UTL_VOID)));
    NEGATIVE(TMU.TestCompareState (pins, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, stateRes));

    // hysteresis is fixed
    NEGATIVE(TMU.SetVoh(pins, VI100_VOH_DFLT, 0.0));
    NEGATIVE(TMU.SetVol(pins, VI100_VOL_DFLT, 0.0));

    // not supported
    // ---------------------------------------------- Connections ------------------------------------------
    NEGATIVE(TMU.Connect(pins, TMU_DIRECT_TO_DUT));
    NEGATIVE(TMU.Connect(pins, TMU_BUFFERED_TO_DUT));
    NEGATIVE(TMU.Connect(pins, TMU_DIGITAL_TO_DUT));
    NEGATIVE(TMU.GetFilterFrequency(pins));
    NEGATIVE(TMU.GetFilterType(pins));
    NEGATIVE(TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1.0e6));
    NEGATIVE(TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1.0e3));
    NEGATIVE(TMU.SetFilter(pins, TMU_FILTER_NOISE_REJECT, 1.0e9));
    NEGATIVE(TMU.SetRange(pins, 2.5, -2.5));
    // ---------------------------------------------- Levels ----------------------------------------------=
    NEGATIVE(TMU.SetVtrig(pins, 1.0));
    NEGATIVE(TMU.SetVtrig(pins, 1.0, 0.0));
    VERBOSE_CHECK(TMU.GetVtrig(pins) == UTL_VOID_VALUE);
    VERBOSE_CHECK(TMU.GetVtrigHysteresis(pins) == UTL_VOID_VALUE);

    // ---------------------------------------------- Measure Statements ------------------------------------
    PinM pin1 = "pin1_A";
    PinML pinBank2A = "Bank2_A";
    PinML pinBank5A = "Bank5_A";
    PinML pinBank7A = "Bank7_A";
    PinML pinOtherInstrument = "Gx1PinGroup";
    TMUStatStruct stats;
    FloatM1D results_pins(pins.GetNumPins());
    FloatM1D results_pin1(1);
    FloatS rate;
    FloatM2D samples;
    FloatM2D waveformM2D(pins.GetNumPins());

    VERBOSE(TMU.SetVohVol(pins, Higher(VI100_VOH_DFLT), Lower(VI100_VOL_DFLT)));
    VERBOSE(TMU.SetIohIol(pins, Higher(VI100_IOH_DFLT), Lower(VI100_IOL_DFLT)));

    NEGATIVE(TMU.ReadMeasureStats(pins, stats, stats));
    NEGATIVE(TMU.ReadMeasureDelayAverage(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_REF_TO_INPUT, results_pins, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureDelaySamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, UTL_VOID, results_pin1, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results_pins, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, results_pin1, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureFallTimeAverage(pins, TMU_CMP_HIGH, TMU_CMP_MID, results_pins, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureFallTimeSamples(pin1, TMU_CMP_HIGH, TMU_CMP_MID, results_pin1, UTL_VOID));
    NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results_pins, UTL_VOID));
    NEGATIVE(TMU.ReadMeasurePulseWidthSamples(pin1, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, results_pin1, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pins, TMU_CMP_LOW, TMU_CMP_MID, results_pins, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pin1, TMU_CMP_LOW, TMU_CMP_MID, results_pin1, UTL_VOID));
    NEGATIVE(TMU.ReadMeasureWaveform(pins, rate, samples, floatM1Dvoid));
    NEGATIVE(TMU.ReadReferenceWaveform(pins, rate, waveformM2D, floatM2Dvoid));

    NEGATIVE(TMU.SetDelayMeasure(pinBank7A+pinOtherInstrument, pinBank2A+pinBank5A, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW));
    NEGATIVE(TMU.SetDelayMeasure(pinBank7A, pinOtherInstrument, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW));
    dummyResultM1D.Resize(0, SV_CONTENT_LOSE);
    dummyResultM2D.Resize(0, 0, SV_CONTENT_LOSE);
    NEGATIVE(TMU.MeasureDelay(pinBank7A+pinOtherInstrument, pinBank2A+pinBank5A, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    NEGATIVE(TMU.MeasureDelay(pinBank7A, pinOtherInstrument, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 5, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));
    NEGATIVE(TMU.MeasureDelay(pinBank7A, pin1, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 5, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));

    // ---------------------------------------------- Trigger -----------------------------------------------
    NEGATIVE(TMU.SetTriggerTimeDelay(pins, Lower(0)));
    NEGATIVE(TMU.SetTriggerTimeDelay(pins, Higher(1.275e-4)));
    NEGATIVE(TMU.SetTriggerEventDelay(pins, Higher(511)));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, static_cast<TMU_TRIGGER_TYPE>(-1)));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, static_cast<TMU_TRIGGER_TYPE>(-1), TMU_RISING_EDGE));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, TMU_TRIGGER_IMMEDIATE, static_cast<TMU_EDGE_TYPE>(-1)));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, static_cast<TMU_TRIGGER_TYPE>(TMU_TRIGGER_ON_SYNCREF + 1)));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, static_cast<TMU_TRIGGER_TYPE>(TMU_TRIGGER_ON_SYNCREF + 1), TMU_RISING_EDGE));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, TMU_TRIGGER_IMMEDIATE, static_cast<TMU_EDGE_TYPE>(TMU_FALLING_EDGE + 1)));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, TMU_TRIGGER_ON_PIN));
    NEGATIVE(TMU.SetTrigger(testPins, refPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

    const StringS syncRefName("syncRefTMUTrigger");
    const StringS syncRef2Name("syncRef2TMUTrigger");
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
    VERBOSE(TMU.SetTrigger(testPins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, 10000, 1.0, results_pins, floatM1Dvoid));
    VERBOSE(TMU.SetFallTimeMeasure(pins));
    NEGATIVE(TMU.Start(pins));
    VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
    NEGATIVE(TMU.MeasureFrequencyByCount(pins, 10000, 1.0, results_pins, floatM1Dvoid));
    VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
    VERBOSE(TMU.SetTrigger(testPins, TMU_TRIGGER_ON_SYNCREF, syncRef2Name));
    VERBOSE(TMU.SetRiseTimeMeasure(pins));
    NEGATIVE(TMU.Start(pins));
    // restore trigger type
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
}
#endif

#if TEST_NOOP
//------------------------------------------------------------------------------
// Test the API's which are no operation in certain specific conditions. Calling these API's in those conditions will not change values and will not report error.
// Assuming all property values are default.
//------------------------------------------------------------------------------
TEST(NoOp)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    VERBOSE(TMU.Disconnect(pins));
    VERBOSE_CHECK(checkEqual(pins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins)));

    StringS pathDelay("");
    VERBOSE(TMU.GetPathDelay(pins, pathDelay));
    CHECK("" == pathDelay);

    UnsignedM1D samplesM1D;
    UnsignedM1D const unsignedM1Dvoid(UTL_VOID);
    VERBOSE(TMU.ReadMeasureWaveformCount(pins, samplesM1D, unsignedM1Dvoid));
    CHECK(samplesM1D == static_cast<unsigned int>(UTL_VOID_VALUE));
    VERBOSE(TMU.ReadReferenceWaveformCount(pins, samplesM1D, unsignedM1Dvoid));
    CHECK(samplesM1D == static_cast<unsigned int>(UTL_VOID_VALUE));

    FloatS1D minFloat, maxFloat;
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VTRIG, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VTRIG_HYST, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_FILTER_FREQUENCY, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_PRESCALER_DIVIDER, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VMID, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_MEASURE_WAVEFORM_COUNT, maxFloat, minFloat));
    CHECK( maxFloat == UTL_VOID_VALUE );
    CHECK( minFloat == UTL_VOID_VALUE );
}
#endif

#if TEST_CONSTRAINTS
//------------------------------------------------------------------------------
// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
//------------------------------------------------------------------------------
TEST(Constraints)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    FloatS1D minFloat, maxFloat;

    // ---------------------------------------------- Connection --------------------------------------------
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat));
    CHECK( maxFloat == VI100_RANGE_VMAX_MAX );
    CHECK( minFloat == VI100_RANGE_VMAX_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat));
    CHECK( maxFloat == VI100_RANGE_VMIN_MAX );
    CHECK( minFloat == VI100_RANGE_VMIN_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_RANGE_IMAX, maxFloat, minFloat));
    CHECK( maxFloat == VI100_RANGE_IMAX_MAX );
    CHECK( minFloat == VI100_RANGE_IMAX_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_RANGE_IMIN, maxFloat, minFloat));
    CHECK( maxFloat == VI100_RANGE_IMIN_MAX );
    CHECK( minFloat == VI100_RANGE_IMIN_MIN );

    // ---------------------------------------------- Levels ----------------------------------------------
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOH, maxFloat, minFloat));
    CHECK( maxFloat == VI100_VOH_MAX );
    CHECK( minFloat == VI100_VOH_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOH_HYST, maxFloat, minFloat));
    CHECK( maxFloat == VI100_VOH_HYST_MAX );
    CHECK( minFloat == VI100_VOL_HYST_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOL, maxFloat, minFloat));
    CHECK( maxFloat == VI100_VOL_MAX );
    CHECK( minFloat == VI100_VOL_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOL_HYST, maxFloat, minFloat));
    CHECK( maxFloat == VI100_VOL_HYST_MAX );
    CHECK( minFloat == VI100_VOL_HYST_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_IOH, maxFloat, minFloat));
    CHECK( maxFloat == VI100_IOH_MAX );
    CHECK( minFloat == VI100_IOH_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_IOH_HYST, maxFloat, minFloat));
    CHECK( maxFloat == VI100_IOH_HYST_MAX );
    CHECK( minFloat == VI100_IOH_HYST_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_IOL, maxFloat, minFloat));
    CHECK( maxFloat == VI100_IOL_MAX );
    CHECK( minFloat == VI100_IOL_MIN );

    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_IOL_HYST, maxFloat, minFloat));
    CHECK( maxFloat == VI100_IOL_HYST_MAX );
    CHECK( minFloat == VI100_IOL_HYST_MIN );

    // ---------------------------------------------- Levels ----------------------------------------------
    UnsignedS min, max;
    VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_MEASURE_SAMPLES, max, min));
    CHECK( max == VI100_MEASURE_SAMPLES_MAX );
    CHECK( min == VI100_MEASURE_SAMPLES_MIN );
}
#endif

#if TEST_CONNECTION
//------------------------------------------------------------------------------
// TEST TMU Level APIs
//------------------------------------------------------------------------------
TEST(Connection)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    VERBOSE_CHECK(checkClose(pins, VI100_VOH_MAX, TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE), PRECISION));
    VERBOSE_CHECK(checkClose(pins, VI100_VOH_MIN, TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE), PRECISION));
    VERBOSE_CHECK(checkClose(pins, VI100_IOH_MAX, TMU.GetRangeMax(pins, TMU_MEASURE_CURRENT), PRECISION));
    VERBOSE_CHECK(checkClose(pins, VI100_IOH_MIN, TMU.GetRangeMin(pins, TMU_MEASURE_CURRENT), PRECISION));
}
#endif

#if TEST_LEVELS
//------------------------------------------------------------------------------
// TEST TMU Level APIs
//------------------------------------------------------------------------------
TEST(Levels)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    subTestHeader("Scalar Test for TMU.SetVoh, SetVol, SetVohVol");
    const int TMUVLevels = 4;
    double voh[TMUVLevels] = {-1.0,  30.5, -1.5, 99.9};
    double vol[TMUVLevels] = {-1.5, -39.9,  1.5, 10.9};
    VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);
    for( int i = 0, j = TMUVLevels - 1; i < TMUVLevels; ++i, j-- )
    {
        TMU.SetVoh(pins, voh[i]);
        VERBOSE_CHECK(checkClose(pins, voh[i], TMU.GetVoh(pins), PRECISION));

        TMU.SetVol(pins, vol[i]);
        VERBOSE_CHECK(checkClose(pins, vol[i], TMU.GetVol(pins), PRECISION));

        TMU.SetVohVol(pins, voh[j], vol[j]);
        VERBOSE_CHECK(checkClose(pins, voh[j], TMU.GetVoh(pins), PRECISION));
        VERBOSE_CHECK(checkClose(pins, vol[j], TMU.GetVol(pins), PRECISION));
    }

    subTestHeader("Scalar Test for TMU.SetIoh, SetIol, SetIohIol");
    const int num_ranges = 7;
    double arr_irange[num_ranges] = {500e-9, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 500e-3};
    VI.SetClampsI(pins, 500e-9);
    for(int range_index = 0; range_index < num_ranges; ++range_index)
    {
        double irange = arr_irange[range_index];
        int num_steps = 9;
        double step_size = (2 * irange) / (num_steps-1);

        VI.SetMeasureIRange(pins, irange);
        VI.SetClampsI(pins, irange);
        for( int i = 0; i < num_steps; ++i)
        {
            double iol = (i * step_size) - irange;
            double ioh = -iol;

            TMU.SetIoh(pins, ioh);
            VERBOSE_CHECK(checkClose(pins, ioh, TMU.GetIoh(pins), PRECISION));

            TMU.SetIol(pins, iol);
            VERBOSE_CHECK(checkClose(pins, iol, TMU.GetIol(pins), PRECISION));

            TMU.SetIohIol(pins, ioh, iol);
            VERBOSE_CHECK(checkClose(pins, ioh, TMU.GetIoh(pins), PRECISION));
            VERBOSE_CHECK(checkClose(pins, iol, TMU.GetIol(pins), PRECISION));
        }
    }

    subTestHeader("Scalar Test for TMU.ReadCompareState, TMU.TestCompareState");
    TMUCMPStateM1D cmpState(pins.GetNumPins());
    TMUCMPStateM1D cmpStateUtlVoidM1D(pins.GetNumPins(), UTL_VOID);
    TMUCMPStateS testState(TMU_CMP_STATE_LOW);
    //OnSim with SimValue
    TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, testState);
    VERBOSE_CHECK(checkEqual(pins, testState, cmpState));
    //OnSim with SimValue = UTL_VOID will always read FLOAT in simulation
    TMU.ReadCompareState( pins, TMU_CMP_VOLTAGE, cmpState, cmpStateUtlVoidM1D);
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_STATE_FLOAT, cmpState));
    TMResultM stateRes;
    TMU.TestCompareState (pins, testState, TMU_CMP_VOLTAGE, stateRes);
    VERBOSE_CHECK(checkEqual(pins, TM_PASS, stateRes));

    //OnSim with SimValue
    TMU.ReadCompareState(pins, TMU_CMP_CURRENT, cmpState, testState);
    VERBOSE_CHECK(checkEqual(pins, testState, cmpState));
    //OnSim with SimValue = UTL_VOID will always read FLOAT in simulation
    TMU.ReadCompareState( pins, TMU_CMP_CURRENT, cmpState, cmpStateUtlVoidM1D);
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_STATE_FLOAT, cmpState));
    TMU.TestCompareState (pins, testState, TMU_CMP_CURRENT, stateRes);
    VERBOSE_CHECK(checkEqual(pins, TM_PASS, stateRes));
}
#endif

#if TEST_MEASURE_SETUP
//------------------------------------------------------------------------------
// TEST TMU Measure Setup API's
//------------------------------------------------------------------------------
TEST(MeasureSetup)
{
    PrintTestName();

    using namespace LTXC::PHX_VI100::SEG1::VIC;

    // constant values for check
    constexpr unsigned TM_TSU_MODE_REC_CHR = 1; // 1: Start recording on DUT rising through VOH, DUT above VOH
    constexpr unsigned TM_TSU_MODE_REC_CHF = 2; // 2: Start recording on DUT falling through VOH, DUT below VOH
    constexpr unsigned TM_TSU_MODE_REC_CLF = 3; // 3: Start recording on DUT falling through VOL, DUT below VOL
    constexpr unsigned TM_TSU_MODE_REC_CLR = 4; // 4: Start recording on DUT rising through VOL, DUT above VOL

    PinML pins("AllVi100");
    PinML testPins("Bank1_A");
    PinML refPins("Bank4_A");
    CHECK(pins.Valid());
    CHECK(testPins.Valid());
    CHECK(refPins.Valid());

    FloatM1D dummyResultM1D;
    FloatM2D dummyResultM2D;

    VERBOSE(VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE));

    VERBOSE(TMU.SetInvalidMeasureValue(pins, 888777));
    VERBOSE_CHECK(checkClose(pins, 888777, TMU.GetInvalidMeasureValue(pins), PRECISION));
    TMU.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE); // restore

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_CURRENT, TMU.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_CMPH", TM_CMPH, TM_CMPH_MVMI, TM_CMPH_MVMI_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_CMPL", TM_CMPL, TM_CMPL_MVMI, TM_CMPL_MVMI_OFFSET, 1));

    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_VOLTAGE));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_VOLTAGE, TMU.GetMeasureMode(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_CMPH", TM_CMPH, TM_CMPH_MVMI, TM_CMPH_MVMI_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_CMPL", TM_CMPL, TM_CMPL_MVMI, TM_CMPL_MVMI_OFFSET, 0));

    VERBOSE(TMU.SetRiseTimeMeasure(pins));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE      , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_LOW          , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE      , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                    , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLR));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample * 2

    VERBOSE(TMU.SetFallTimeMeasure(pins));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE     , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE     , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_LOW          , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                    , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHF));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample * 2

    VERBOSE(TMU.MeasureRiseTime(pins, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 1, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLR));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample * 2

    VERBOSE(TMU.MeasureFallTime(pins, 10, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 10, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHF));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 20)); // sample * 2

    VERBOSE(TMU.SetFrequencyMeasure(pins, 20.0e6));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE      , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                    , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CHF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.SetFrequencyMeasure(pins, 20.0e6, TMU_FALLING_EDGE));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE     , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                    , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.MeasureFrequency(pins, 20.0e6, TMU_RISING_EDGE, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 1, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.MeasureFrequency(pins, 20.0e6, TMU_FALLING_EDGE, 10, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 10, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 11)); // sample + 1


    VERBOSE(TMU.SetPeriodMeasure(pins, 20.0e6));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE   , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH      , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                 , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.SetPeriodMeasure(pins, 20.0e6, TMU_FALLING_EDGE));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_PERIOD, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE  , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH      , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                 , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.MeasurePeriod(pins, 20.0e6, TMU_RISING_EDGE, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 1, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample + 1

    VERBOSE(TMU.MeasurePeriod(pins, 20.0e6, TMU_FALLING_EDGE, 11, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, 11, TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 12)); // sample + 1

    VERBOSE(TMU.SetDelayMeasure(testPins, refPins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW));
    VERBOSE_CHECK(checkEqual(testPins + refPins, TMU_MEASURE_DELAY, TMU.GetMeasurementType(testPins + refPins)));
    VERBOSE_CHECK(checkEqual(refPins , TMU_FALLING_EDGE , TMU.GetStartEdge(refPins)));
    VERBOSE_CHECK(checkEqual(refPins , TMU_CMP_HIGH     , TMU.GetStartComparator(refPins)));
    VERBOSE_CHECK(checkEqual(testPins, 1                , TMU.GetMeasureSamples(testPins)));
    VERBOSE_CHECK(checkEqual(testPins, TMU_RISING_EDGE  , TMU.GetStopEdge(testPins)));
    VERBOSE_CHECK(checkEqual(testPins, TMU_CMP_LOW      , TMU.GetStopComparator(testPins)));
    VERBOSE(TMU.Start(testPins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLR));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHF));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 1));

    VERBOSE(TMU.MeasureDelay(testPins, refPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(testPins, 1, TMU.GetMeasureSamples(testPins)));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHF));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLR));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 1));

    VERBOSE(TMU.MeasureDelay(testPins, refPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 5, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(testPins, 5, TMU.GetMeasureSamples(testPins)));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHR));
    VERBOSE_CHECK(checkRegister(testPins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 5));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLF));
    VERBOSE_CHECK(checkRegister(refPins , "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 5));

    VERBOSE(TMU.SetDutyCycleMeasure(pins, 20.0e6));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE       , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH          , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE       , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH          , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                     , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHR));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 3)); // sample * 2 + 1

    VERBOSE(TMU.MeasureDutyCycle(pins, 20.0e6, TMU_FALLING_EDGE, 7, dummyResultM1D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE      , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE      , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, 7                     , TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLF));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 15)); // sample * 2 + 1

    VERBOSE(TMU.SetPulseWidthMeasure(pins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE       , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_LOW            , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE        , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH           , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 1                      , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CLF));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 2)); // sample * 2

    VERBOSE(TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE        , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH           , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE       , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_LOW            , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 7                      , TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHR));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 14)); // sample * 2

    VERBOSE(TMU.SetDigitizeMeasure(pins, 20.0e6, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE     , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE      , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 10                   , TMU.GetMeasureSamples(pins)));
    VERBOSE(TMU.Start(pins)); // Start to write relevant registers
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHR, TM_TSU_MODE_CHR_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CHF, TM_TSU_MODE_CHF_OFFSET, 1));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLR, TM_TSU_MODE_CLR_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_CLF, TM_TSU_MODE_CLF_OFFSET, 0));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHF));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 10)); // sample

    VERBOSE(TMU.MeasureDigitize(pins, 20.0e6, 7, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, dummyResultM2D, static_cast<FloatM>(UTL_VOID)));
    VERBOSE_CHECK(checkEqual(pins, TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_RISING_EDGE      , TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_FALLING_EDGE     , TMU.GetStopEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins, TMU_CMP_HIGH         , TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins, 7                    , TMU.GetMeasureSamples(pins)));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REC, TM_TSU_MODE_REC_OFFSET, TM_TSU_MODE_REC_CHR));
    VERBOSE_CHECK(checkRegister(pins, "TM_TSU_MODE", TM_TSU_MODE, TM_TSU_MODE_REQS, TM_TSU_MODE_REQS_OFFSET, 7)); // sample

}
#endif

#if TEST_TRIGGER_SETUP
//------------------------------------------------------------------------------
// TEST TMU Trigger Setup API's
//------------------------------------------------------------------------------
TEST(TriggerSetup)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    const StringS syncRefName("syncRefTMUTrigger");

    const PinML pins("AllVi100");
    PinML pinGroup1("Bank1_A");
    PinML pinGroup2("Bank4_A");
    CHECK(pins.Valid());
    CHECK(pinGroup1.Valid());
    CHECK(pinGroup2.Valid());

    VERBOSE(TMU.SetTimeout(VI100_TIMEOUT_MAX));
    VERBOSE_CHECK(checkClose(pins, VI100_TIMEOUT_MAX, TMU.GetTimeout(), PRECISION));
    TMU.SetTimeout(VI100_TIMEOUT_DFLT); // restore

    VERBOSE(TMU.SetTriggerTimeDelay(pins, VI100_TRIGGER_TIME_DELAY_MAX));
    VERBOSE_CHECK(checkClose(pins, VI100_TRIGGER_TIME_DELAY_MAX, TMU.GetTriggerTimeDelay(pins), PRECISION));
    TMU.SetTriggerTimeDelay(pins, VI100_TRIGGER_TIME_DELAY_DFLT); // restore

    VERBOSE(TMU.SetTriggerEventDelay(pins, VI100_TRIGGER_EVENT_DELAY_MAX));
    VERBOSE_CHECK(checkEqual(pins, VI100_TRIGGER_EVENT_DELAY_MAX, TMU.GetTriggerEventDelay(pins)));
    TMU.SetTriggerEventDelay(pins, VI100_TRIGGER_EVENT_DELAY_DFLT); // restore

    // pins include pinGroup1 and pinGroup2
    VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName);
    VERBOSE_CHECK(checkEqual(pins, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pins))));
    VERBOSE_CHECK(checkEqual(pins, syncRefName, TMU.GetTriggerSyncRef(pins)));

    // pinGroup2 as trigger pins are ignored
    VERBOSE(TMU.SetTrigger(pinGroup1, pinGroup2, TMU_TRIGGER_IMMEDIATE));
    VERBOSE_CHECK(checkEqual(pinGroup1, TMU_TRIGGER_IMMEDIATE , TMU.GetTriggerType(pinGroup1)));
    VERBOSE_CHECK(checkEqual(pinGroup2, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pinGroup2)));

    // pinGroup2 as trigger pins are ignored
    VERBOSE(TMU.SetTrigger(pinGroup1, pinGroup2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE));
    VERBOSE_CHECK(checkEqual(pinGroup1, TMU_TRIGGER_IMMEDIATE , TMU.GetTriggerType(pinGroup1)));
    VERBOSE_CHECK(checkEqual(pinGroup2, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pinGroup2)));
    VERBOSE_CHECK(checkEqual(pinGroup1, TMU_FALLING_EDGE, TMU.GetTriggerEdge(pinGroup1)));
    VERBOSE_CHECK(checkEqual(pinGroup2, TMU_RISING_EDGE , TMU.GetTriggerEdge(pinGroup2)));

    // restore
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE));
}
#endif

#ifdef TEST_FREQUENCY_BY_COUNT
//------------------------------------------------------------------------------
// TEST TMU MeasureFrequencyByCount, ReadPulseCount, ReadGateTime, ReadResolution API's
//------------------------------------------------------------------------------
TEST(Frequency_By_Count)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());

    FloatM1D const floatM1Dvoid(UTL_VOID);
    UnsignedM1D const unsignedM1Dvoid(UTL_VOID);

    FloatM1D results_freq;
    UnsignedM1D result_pulseCount;
    FloatM1D result_GateTime;
    FloatM1D result_Resolution;

    const unsigned numPins  = pins.GetNumPins();
    const int numSites = ActiveSites.GetNumSites();
    const uint32_t maxCount = VI100_DIGITAL_FREQ_COUNT_MAX;
    const double maxGateTime = VI100_READ_GATE_TIME_MAX;
    const double gatetolerance(SEG1::VIC::TM_FREQ_GATE_GATE_LSB);
    const double restolerance(1./gatetolerance);

    subTestHeader("Scalar Test for TMU.MeasureFrequencyByCount, ReadPulseCount, ReadGateTime, ReadResolution");
    for (uint32_t count = 100; count <= 1000000; count *= 10)
    {
        for (double frequency = 1000; frequency < 500e6; frequency += 50e6)
        {
            double gatetime(min(min(maxCount, count) / frequency, maxGateTime));
            if (gatetime < SEG1::VIC::TM_FREQ_GATE_GATE_LSB) gatetime = 0;

            UnsignedM1D expCount(numPins, count);
            FloatM1D expFrequency(numPins, frequency);
            FloatM1D expResolution(numPins, (gatetime == 0) ? NAN : 1./gatetime);
            FloatM1D expGateTime(numPins, gatetime);

            VERBOSE(TMU.MeasureFrequencyByCount(pins, expCount, expFrequency, results_freq, expFrequency));
            VERBOSE_CHECK(checkClose(pins, expFrequency, results_freq, std::numeric_limits<double>::epsilon()));

            VERBOSE(TMU.ReadPulseCount(pins, result_pulseCount, expCount));
            VERBOSE_CHECK(checkClose(pins, expCount, result_pulseCount, PRECISION));
            //pulse count reads back from firmware register TM_FREQ_CTR when SimValue = UTL_VOID, so the result is 0
            VERBOSE(TMU.ReadPulseCount(pins, result_pulseCount, unsignedM1Dvoid));
            VERBOSE_CHECK(checkClose(pins, 0, result_pulseCount, PRECISION));

            VERBOSE(TMU.ReadGateTime(pins, result_GateTime, floatM1Dvoid));
            VERBOSE_CHECK(checkClose(pins, expGateTime, result_GateTime, gatetolerance));

            VERBOSE(TMU.ReadResolution(pins, result_Resolution, floatM1Dvoid));
            VERBOSE_CHECK(checkClose(pins, expResolution, result_Resolution, restolerance));
        }
    }

    subTestHeader("Non-scalar Test for TMU.MeasureFrequencyByCount, ReadPulseCount, ReadGateTime, ReadResolution");
    UnsignedM1D expCount(numPins, 0);
    FloatM1D expFrequency(numPins, 0.0);
    FloatM1D expResolution(numPins, 0.0);
    FloatM1D expGateTime(numPins, 0.0);
    double gateTime(0.0);
    double maxFrequency(0.0);

    for (int i = 0; i < numSites; i++)
    {
        SITE site = (SITE) (i + 1);

        for (int pin = 0; pin < numPins; pin++)
        {
            expCount[site][pin] = 1000 * site;
            expFrequency[site][pin] = 10e6 * (pin + 1);
            gateTime = std::max(expCount[site][pin] / expFrequency[site][pin], gateTime);
            maxFrequency = std::max(maxFrequency, expFrequency[site][pin]);
        }
    }
    gateTime = std::min(gateTime, std::min(maxGateTime, maxCount / maxFrequency));

    expGateTime = FloatM1D(numPins, gateTime);
    expResolution = FloatM1D(numPins, (1. / gateTime));

    VERBOSE(TMU.MeasureFrequencyByCount(pins, expCount, expFrequency, results_freq, expFrequency));
    VERBOSE_CHECK(checkClose(pins, expFrequency, results_freq, std::numeric_limits<double>::epsilon()));

    VERBOSE(TMU.ReadPulseCount(pins, result_pulseCount, expCount));
    VERBOSE_CHECK(checkEqual(pins, expCount, result_pulseCount));

    VERBOSE(TMU.ReadGateTime(pins, result_GateTime, floatM1Dvoid));
    VERBOSE_CHECK(checkClose(pins, expGateTime, result_GateTime, gatetolerance));

    VERBOSE(TMU.ReadResolution(pins, result_Resolution, floatM1Dvoid));
    VERBOSE_CHECK(checkClose(pins, expResolution, result_Resolution, restolerance));
}
#endif

#ifdef TEST_INITIALIZE
//------------------------------------------------------------------------------
// TEST TMU Initialize API
//------------------------------------------------------------------------------
TEST(Initialize)
{
    PrintTestName();

    PinML pins("AllVi100");
    CHECK(pins.Valid());
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    std::stringstream ss;

    // Misc, call SetTimeout with small value before MeasureFrequencyByCount
    VERBOSE(TMU.SetTimeout(1e-9));
    // Levels
    VERBOSE(TMU.SetVohVol(pins, 1, -1));
    VERBOSE(TMU.SetIohIol(pins, 1e-6, -1e-6));
    // Triggers
    VERBOSE(TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE));
    VERBOSE(TMU.SetTriggerTimeDelay(pins, 1e-6));
    // TMU Measure
    FloatM1D results_freq;
    VERBOSE(TMU.SetInvalidMeasureValue(pins, 88877));
    VERBOSE(TMU.MeasureFrequencyByCount(pins, 10, 1000, results_freq, 1000));
    // TSU Measure
    const StringS syncRefName("syncRef2TMUTrigger");
    VERBOSE(TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, syncRefName));
    VERBOSE(TMU.SetTriggerEventDelay(pins, 1));
    VERBOSE(TMU.SetDigitizeMeasure(pins, 20.0e6, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE));
    VERBOSE(TMU.SetDelayMeasure(pins, pins, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 256));
    VERBOSE(TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT));
    VERBOSE(TMU.Start(pins));

   subTestHeader("Site loop test. Initialize sites one by one and check only the properties of initialized sites were restored to defaults");
    int numSites;
    const SITE *curSites = utl_Sites::GetActiveSites(numSites);
    std::cout << "numSites: " << numSites << std::endl;
    Sites uninitializedSites(NO_SITES);
    for(int i = 0; i < numSites; ++i) {
        uninitializedSites += curSites[i];
    }
    Sites initializedSites(NO_SITES);
    const Sites savedSites(ActiveSites);
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        SiteSetRestore siteSetRestore(site);

        // Initialize this site
        VERBOSE(TMU.Initialize(pins));
        initializedSites += site;
        uninitializedSites -= site;

        // Check all initialized sites
        RunTime.SetActiveSites(initializedSites);
        ss.str(""); ss.clear();
        ss << "Site(s) " << initializedSites << " were initialized. Verify the properties were restored to defaults.";
        subTestHeader(ss.str());
        CheckDefaultRegisters(pins);
        CheckDefaultsByAPIs(pins);

        // Check all uninitialized sites
        if (uninitializedSites == NO_SITES) {
            // All sites were initialized. No need to test the uninitialized properties.
            break;
        }
        RunTime.SetActiveSites(uninitializedSites);
        ss.str(""); ss.clear();
        ss << "Site(s) " << uninitializedSites << " are not initialized yet. Verify the properties remain non-default.";
        subTestHeader(ss.str());
        CheckNonDefaultsByAPIs(pins);
        CheckNonDefaultRegisters(pins);
    }
    VERBOSE_CHECK(checkClose(pins, VI100_TIMEOUT_DFLT, TMU.GetTimeout(), PRECISION));
}
#endif