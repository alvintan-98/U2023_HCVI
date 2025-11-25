//-----------------------------------------------------------------------------
// This unit tests all the functionality of the at1x tmu driver.
//-----------------------------------------------------------------------------
#include <UTLDigitalSupport.h>

#include <ExternalVarSupport.h>

#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;

#define  NegativeTests          1

#define  GenericTest            1
#define  ExtendedValidationTest 1
#define  InitializeTest         1
#define  DefaultsTest           1
#define  ConstraintsTest        1
#define  UnsupportedApiTest     (1 && NegativeTests)
#define  InvalidParametersTest  (1 && NegativeTests)
#define  NoOpTest               1
#define  PositiveTest           1
#define  MiscellaneousTest      1
#define  PosTestBusSequenceTest 1
#define  NegTestBusSequenceTest (1 && NegativeTests)

namespace
{
////////////////////////////////////////////////////////////////////////////////
//
int poly2(double x, double a0, double a1)
{
    return (int) round(a0 + x / a1);
}
}

////////////////////////////////////////////////////////////////////////////////
// Test the generic driver TMULevelStruct class
#if GenericTest
TEST( Generic )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";
    PinML pins = pin1 + pin2 + pin3 + pin4;

    int numPins = pins.GetNumPins();
    CHECK(pins.Valid());

    ////////////////////////////////////////////////////////////////////////////
    // TmuLevelStruct
    {
        TMULevelStruct levels;  // Default constructor
        CHECK_EQUAL(FloatM1D(), levels.Voh);
        CHECK_EQUAL(FloatM1D(), levels.Vmid);
        CHECK_EQUAL(FloatM1D(), levels.Vol);
    }

    {
        TMULevelStruct levels(numPins, 1.0, 2.0, 3.0);
        CHECK_EQUAL(FloatM1D(numPins, 1), levels.Voh);
        CHECK_EQUAL(FloatM1D(numPins, 2), levels.Vmid);
        CHECK_EQUAL(FloatM1D(numPins, 3), levels.Vol);
    }

    {
        TMULevelStruct levels(FloatM1D(numPins, 1), FloatM1D(numPins, 2), FloatM1D(numPins, 3));
        CHECK_EQUAL(FloatM1D(numPins, 1), levels.Voh);
        CHECK_EQUAL(FloatM1D(numPins, 2), levels.Vmid);
        CHECK_EQUAL(FloatM1D(numPins, 3), levels.Vol);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test with extended validation enabled
#if ExtendedValidationTest
TEST(ExtendedValidation)
{
    PrintTestName();
    PinML pins("P00");

    UTL_DRIVER_MANAGER::SetExtendedValidation(true);

    ////////////////////////////////////////////////////////////////////////////
    // Extended validation check: Differential measurement mode requested, but only single channel is passed
    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_DIFF, TMULevelStruct(1, 0, 0, 0), TMULevelStruct(1, 0, 0, 0), 20e-9 * 20, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

    TMU.Start(pins);
    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test the default status values
#if DefaultsTest
TEST( Defaults )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";
    PinML pins = pin1 + pin2 + pin3 + pin4;

    CHECK(pins.Valid());

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL.Vch  in adapter board GX is present
    VERBOSE_CHECK_CLOSE(pins, 7.0, DIGITAL.GetVch(pins), 1e-12);
    CHECK_REGISTER(pins, DBG_CALSW_STATE, DBG_CALSW_STATE_CLAMP_6_8V, 0, DBG_CALSW_STATE_CLAMP_6_8V);

    ////////////////////////////////////////////////////////////////////////////
    // Trigger
    CHECK_EQUAL(TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pins));
    CHECK_EQUAL("", TMU.GetTriggerSyncRef(pins));
    VERBOSE_CHECK(checkClose(pins, 0.0, TMU.GetTriggerTimeDelay(pins), 1e-16));

    ////////////////////////////////////////////////////////////////////////////
    // Measure Setup
    CHECK_CLOSE(UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins), 1e-10);
    CHECK_EQUAL(1, TMU.GetMeasureSamples(pins));

    VERBOSE_CHECK(checkEqual(pins, TMU_FILTER_BYPASS, TMU.GetFilterType(pins)));
    VERBOSE_CHECK(checkClose(pins, 0.0, TMU.GetFilterFrequency(pins), 1e-9));

    VERBOSE_CHECK(checkEqual(pins,TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins)));
    VERBOSE_CHECK(checkEqual(pins,TMU_CMP_HIGH, TMU.GetStartComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins,TMU_CMP_HIGH, TMU.GetStopComparator(pins)));
    VERBOSE_CHECK(checkEqual(pins,TMU_RISING_EDGE, TMU.GetStartEdge(pins)));
    VERBOSE_CHECK(checkEqual(pins,TMU_RISING_EDGE, TMU.GetStopEdge(pins)));

    ////////////////////////////////////////////////////////////////////////////
    // Miscellaneous
    CHECK_CLOSE(1.0, TMU.GetTimeout(), 1e-10);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Test the default status values
#if InitializeTest
TEST( Initialize )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";

    PinML allPins = pin1 + pin2 + pin3 + pin4;
    PinML pins1 = pin1 + pin3;
    PinML pins2 = allPins - pins1;

    CHECK(pins1.Valid());
    CHECK(pins2.Valid());

    int numPins = allPins.GetNumPins();

    VERBOSE(TMU.Connect(allPins, TMU_DIRECT_TO_DUT));
    VERBOSE(TMU.SetInvalidMeasureValue(allPins, NAN));
    VERBOSE(TMU.SetTimeout(2.22));
    VERBOSE(TMU.SetFilter(allPins, TMU_FILTER_NOISE_REJECT, 1e6));

    FloatM1D results;
    VERBOSE(TMU.SetupWaveformMeasure(allPins, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.0, 0.0, 0.0), TMULevelStruct(numPins, 0.0, 0.0, 0.0), 1000e-9, 20e-9, TMU_WAVEFORM_REPETITIVE));
    VERBOSE(TMU.ReadMeasureDelayAverage(allPins, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, results, UTL_VOID));

    VERBOSE(TMU.Initialize(pins1));

    // Check that defaults are restored on pins that are initialized
    CHECK_CLOSE(UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue(pins1), 1e-10);
    VERBOSE_CHECK(checkEqual(pins1,TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pins1)));
    VERBOSE_CHECK(checkEqual(pins1,TMU_CMP_HIGH, TMU.GetStartComparator(pins1)));
    VERBOSE_CHECK(checkEqual(pins1,TMU_CMP_HIGH, TMU.GetStopComparator(pins1)));
    VERBOSE_CHECK(checkEqual(pins1,TMU_RISING_EDGE, TMU.GetStartEdge(pins1)));
    VERBOSE_CHECK(checkEqual(pins1,TMU_RISING_EDGE, TMU.GetStopEdge(pins1)));
    VERBOSE_CHECK(checkEqual(pins1, TMU_FILTER_BYPASS, TMU.GetFilterType(pins1)));
    VERBOSE_CHECK(checkClose(pins1, 0.0, TMU.GetFilterFrequency(pins1), 1e-9));
    VERBOSE_CHECK(checkClose(pins1, 0.0, TMU.GetTriggerTimeDelay(pins1), 1e-16));
    CHECK_CLOSE(1.0, TMU.GetTimeout(), 1e-10);

    // Check that settings remains  on pins that are not initialized
    VERBOSE_CHECK(checkClose(pins2, NAN, TMU.GetInvalidMeasureValue(pins2), 0));
    CHECK_EQUAL(TMU_MEASURE_DELAY, TMU.GetMeasurementType(pins2));
    CHECK_EQUAL(TMU_CMP_MID, TMU.GetStartComparator(pins2));
    CHECK_EQUAL(TMU_CMP_MID, TMU.GetStopComparator(pins2));
    CHECK_EQUAL(TMU_FALLING_EDGE, TMU.GetStartEdge(pins2));
    CHECK_EQUAL(TMU_FALLING_EDGE, TMU.GetStopEdge(pins2));
    VERBOSE_CHECK(checkEqual(pins2, TMU_FILTER_NOISE_REJECT, TMU.GetFilterType(pins2)));
    VERBOSE_CHECK(checkClose(pins2, 1e6, TMU.GetFilterFrequency(pins2), 1.0));

    TMU.Disconnect(allPins);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if ConstraintsTest
TEST( Constraints )
{
    PrintTestName();

    PinML pin1 = "P00";
    PinML pin2 = "P01";
    PinML pin3 = "P02";
    PinML pin4 = "P03";
    PinML pins = pin1 + pin2 + pin3 + pin4;

    ////////////////////////////////////////////////////////////////////////////
    // TMU_CONSTR_MEASURE_SAMPLES
    {
        UnsignedS1D min, max;
        VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_MEASURE_SAMPLES, max, min));
        CHECK(max == 15);
        CHECK(min == 1);
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU_CONSTR_VOH
    {
        FloatS1D min, max;
        VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOH, max, min));
        CHECK_CLOSE(28.0, max, 1e-16);
        CHECK_CLOSE(-28.0, min, 1e-16);
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU_CONSTR_VOL
    {
        FloatS1D min, max;
        VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VOL, max, min));
        CHECK_CLOSE(28.0, max, 1e-16);
        CHECK_CLOSE(-28.0, min, 1e-16);
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU_CONSTR_VMID
    {
        FloatS1D min, max;
        VERBOSE(TMU.GetConstraints(pins, TMU_CONSTR_VMID, max, min));
        CHECK_CLOSE(28.0, max, 1e-16);
        CHECK_CLOSE(-28.0, min, 1e-16);
    }

}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if UnsupportedApiTest
TEST(UnsupportedApi)
{
    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    FloatS floatS;
    FloatM floatM;
    FloatM1D floatM1D;
    TMUCMPStateM tmuCMPStateM;
    TMUCMPStateM1D tmuCMPStateM1D;
    TMResultM tmResultM;
    StringS stringS;
    UnsignedM unsignedM;
    UnsignedM1D unsignedM1D;
    FloatM2D floatM2D;
    TMUEdgeTypeS tmuEdgeTypeS;
    TMUMeasureModeS tmuMeasureModeS;
    TMUComparatorS tmuComparatorS;
    TMUDelayDirectionS tmuDelayDirectionS;
    TMUDigitizeModeS tmuDigitizeModeS;
    TMUStatStruct tmuStatStruct;
    TMUStatusM tmuStatusM;
    TMUTriggerModeS tmuTriggerModeS;
    TMUStatusM1D tmuStatusM1D;
    TMUCMPTypeS tmuCMPTypeS;
    FloatS1D floatS1D;
    IntS intS;
    IntS1D intS1D;
    UnsignedS unsignedS;
    UnsignedS1D unsignedS1D;
    TMUConnectPathS tmuConnectPathS;
    TMUFilterTypeS tmuFilterTypeS;
    TMUCMPStateS tmuCMPStateS;
    TMUTriggerTypeS tmuTriggerTypeS;

    PrintTestName();

    UTL_PROPERTY_MANAGER* tmuPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("tmu")->GetPropertyManager();
    VERBOSE(TMU.Initialize(pinML));
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    //TMU Connections
    if (1)
    {
        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.GetRangeMax(pinM, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.GetRangeMax(pinM, TMU_MEASURE_CURRENT));
        NEGATIVE(TMU.GetRangeMax(pinML, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.GetRangeMax(pinML, TMU_MEASURE_CURRENT));

        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.GetRangeMin(pinM, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.GetRangeMin(pinM, TMU_MEASURE_CURRENT));
        NEGATIVE(TMU.GetRangeMin(pinML, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.GetRangeMin(pinML, TMU_MEASURE_CURRENT));

        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetRange(pinML, floatM, floatM));
        NEGATIVE(TMU.SetRange(pinML, floatM, floatM, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.SetRange(pinML, floatM, floatM, TMU_MEASURE_CURRENT));
        NEGATIVE(TMU.SetRange(pinML, floatM1D, floatM1D));
        NEGATIVE(TMU.SetRange(pinML, floatM1D, floatM1D, TMU_MEASURE_VOLTAGE));
        NEGATIVE(TMU.SetRange(pinML, floatM1D, floatM1D, TMU_MEASURE_CURRENT));
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Levels
    if (1)
    {
        {
            FloatM1D floatM1D(pinML.GetNumPins(), 0);
            tmuPropertyManager->GetProperty(TMU_PR_VMID, pinML, floatM1D);  // There is no API
        }

        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.GetIoh(pinM));
        NEGATIVE(TMU.GetIoh(pinML));
        NEGATIVE(TMU.GetIol(pinM));
        NEGATIVE(TMU.GetIol(pinML));
        NEGATIVE(TMU.GetVoh(pinM));
        NEGATIVE(TMU.GetVoh(pinML));
        NEGATIVE(TMU.GetVohHysteresis(pinM));
        NEGATIVE(TMU.GetVohHysteresis(pinML));
        NEGATIVE(TMU.GetVol(pinM));
        NEGATIVE(TMU.GetVol(pinML));
        NEGATIVE(TMU.GetVolHysteresis(pinM));
        NEGATIVE(TMU.GetVolHysteresis(pinML));
        NEGATIVE(TMU.GetVtrig(pinM));
        NEGATIVE(TMU.GetVtrig(pinML));
        NEGATIVE(TMU.GetVtrigHysteresis(pinM));
        NEGATIVE(TMU.GetVtrigHysteresis(pinML));

        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.ReadCompareState(pinM, TMU_CMP_VOLTAGE, tmuCMPStateM, UTL_VOID));
        NEGATIVE(TMU.ReadCompareState(pinM, TMU_CMP_CURRENT, tmuCMPStateM, UTL_VOID));

        NEGATIVE(TMU.ReadCompareState(pinML, TMU_CMP_VOLTAGE, tmuCMPStateM1D, (TMUCMPStateM ) UTL_VOID));
        NEGATIVE(TMU.ReadCompareState(pinML, TMU_CMP_CURRENT, tmuCMPStateM1D, (TMUCMPStateM ) UTL_VOID));

        NEGATIVE(TMU.ReadCompareState(pinML, TMU_CMP_VOLTAGE, tmuCMPStateM1D, (TMUCMPStateM1D ) UTL_VOID));
        NEGATIVE(TMU.ReadCompareState(pinML, TMU_CMP_CURRENT, tmuCMPStateM1D, (TMUCMPStateM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetIoh(pinML, floatM));
        NEGATIVE(TMU.SetIoh(pinML, floatM1D));
        NEGATIVE(TMU.SetIohIol(pinML, floatM, floatM));
        NEGATIVE(TMU.SetIohIol(pinML, floatM1D, floatM1D));
        NEGATIVE(TMU.SetIol(pinML, floatM));
        NEGATIVE(TMU.SetIol(pinML, floatM1D));
        NEGATIVE(TMU.SetVoh(pinML, floatM));
        NEGATIVE(TMU.SetVoh(pinML, floatM1D));
        NEGATIVE(TMU.SetVoh(pinML, floatM, floatM));
        NEGATIVE(TMU.SetVoh(pinML, floatM1D, floatM1D));
        NEGATIVE(TMU.SetVohVol(pinML, floatM, floatM));
        NEGATIVE(TMU.SetVohVol(pinML, floatM1D, floatM1D));
        NEGATIVE(TMU.SetVol(pinML, floatM));
        NEGATIVE(TMU.SetVol(pinML, floatM1D));
        NEGATIVE(TMU.SetVol(pinML, floatM, floatM));
        NEGATIVE(TMU.SetVol(pinML, floatM1D, floatM1D));
        NEGATIVE(TMU.SetVtrig(pinML, floatM));
        NEGATIVE(TMU.SetVtrig(pinML, floatM1D));
        NEGATIVE(TMU.SetVtrig(pinML, floatM, floatM));
        NEGATIVE(TMU.SetVtrig(pinML, floatM1D, floatM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinM, TMU_CMP_STATE_FLOAT, TMU_CMP_CURRENT, tmResultM));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_HIGH, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_FLOAT, TMU_CMP_VOLTAGE, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_LOW, TMU_CMP_CURRENT, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_HIGH, TMU_CMP_CURRENT, tmResultM));
        NEGATIVE(TMU.TestCompareState(pinML, TMU_CMP_STATE_FLOAT, TMU_CMP_CURRENT, tmResultM));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Trigger Management
    if (1)
    {
        NEGATIVE(TMU.GetTriggerEdge(pinM));
        NEGATIVE(TMU.GetTriggerEdge(pinML));
        NEGATIVE(TMU.GetTriggerEventDelay(pinM));
        NEGATIVE(TMU.GetTriggerEventDelay(pinML));
        NEGATIVE(TMU.GetTriggerMode(pinM));
        NEGATIVE(TMU.GetTriggerMode(pinML));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetTriggerEventDelay(pinML, unsignedM));
        NEGATIVE(TMU.SetTriggerEventDelay(pinML, unsignedM1D));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Measure Setup
    if (1)
    {
        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.GetDigitizeMode(pinM));
        NEGATIVE(TMU.GetDigitizeMode(pinML));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.GetMuxMode(pinM));
        NEGATIVE(TMU.GetMuxMode(pinML));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS));
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS));
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM));
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM1D));
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM));
        NEGATIVE(TMU.SetDelayMeasure(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM, tmuDigitizeModeS));
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM1D, tmuDigitizeModeS));
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM, unsignedM, tmuDigitizeModeS));
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM1D, unsignedM1D, tmuDigitizeModeS));
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM, unsignedM, tmuEdgeTypeS, tmuDigitizeModeS));
        NEGATIVE(TMU.SetDigitizeMeasure(pinML, floatM1D, unsignedM1D, tmuEdgeTypeS, tmuDigitizeModeS));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM));
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM1D));
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM, tmuEdgeTypeS));
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM1D, tmuEdgeTypeS));
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM, tmuEdgeTypeS, unsignedM));
        NEGATIVE(TMU.SetDutyCycleMeasure(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetFallTimeMeasure(pinML));
        NEGATIVE(TMU.SetFallTimeMeasure(pinML, unsignedM));
        NEGATIVE(TMU.SetFallTimeMeasure(pinML, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM));
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM1D));
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM, tmuEdgeTypeS));
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM1D, tmuEdgeTypeS));
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM, tmuEdgeTypeS, unsignedM));
        NEGATIVE(TMU.SetFrequencyMeasure(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetMeasureMode(pinML));
        NEGATIVE(TMU.SetMeasureMode(pinML, tmuMeasureModeS));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM));
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM1D));
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM, tmuEdgeTypeS));
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM1D, tmuEdgeTypeS));
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM, tmuEdgeTypeS, unsignedM));
        NEGATIVE(TMU.SetPeriodMeasure(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetPulseWidthMeasure(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS));
        NEGATIVE(TMU.SetPulseWidthMeasure(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM));
        NEGATIVE(TMU.SetPulseWidthMeasure(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM1D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetRiseTimeMeasure(pinML));
        NEGATIVE(TMU.SetRiseTimeMeasure(pinML, unsignedM));
        NEGATIVE(TMU.SetRiseTimeMeasure(pinML, unsignedM1D));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Measure Statements
    if (1)
    {
        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureDelay(pinM, pinM, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureDelay(pinM, pinM, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM1D, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, unsignedM1D, floatM2D, (FloatM2D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureDelay(pinM, pinM, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM1D, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDelay(pinML, pinML, tmuEdgeTypeS, tmuComparatorS, tmuEdgeTypeS, tmuComparatorS, tmuDelayDirectionS, unsignedM1D, floatM2D, (FloatM2D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        //     NEGATIVE(TMU.MeasureDelay(PinML, TMUEdgeTypeS, TMUComparatorS, TMUEdgeTypeS, TMUComparatorS, TMUDelayDirectionS, UnsignedM1D, FloatM2D, FloatM2D));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureDigitize(pinM, floatM, unsignedM, tmuEdgeTypeS, tmuDigitizeModeS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDigitize(pinML, floatM, unsignedM, tmuEdgeTypeS, tmuDigitizeModeS, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDigitize(pinML, floatM, unsignedM, tmuEdgeTypeS, tmuDigitizeModeS, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasureDigitize(pinML, floatM1D, unsignedM1D, tmuEdgeTypeS, tmuDigitizeModeS, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDigitize(pinML, floatM1D, unsignedM1D, tmuEdgeTypeS, tmuDigitizeModeS, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasureDutyCycle(pinM, floatM, tmuEdgeTypeS, unsignedM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDutyCycle(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDutyCycle(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureDutyCycle(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureDutyCycle(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureFallTime(pinM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinML, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinML, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinML, unsignedM1D, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinM, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinML, unsignedM, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFallTime(pinML, unsignedM1D, floatM2D, (FloatM ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureFrequency(pinM, floatM, tmuEdgeTypeS, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM, tmuEdgeTypeS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM, tmuEdgeTypeS, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM1D, tmuEdgeTypeS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM1D, tmuEdgeTypeS, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinM, floatM, tmuEdgeTypeS, unsignedM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequency(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasurePeriod(pinM, floatM, tmuEdgeTypeS, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM, tmuEdgeTypeS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM, tmuEdgeTypeS, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM1D, tmuEdgeTypeS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM1D, tmuEdgeTypeS, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinM, floatM, tmuEdgeTypeS, unsignedM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM, tmuEdgeTypeS, unsignedM, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePeriod(pinML, floatM1D, tmuEdgeTypeS, unsignedM1D, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasurePulseWidth(pinM, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinM, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM1D, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasurePulseWidth(pinML, tmuEdgeTypeS, tmuComparatorS, tmuComparatorS, unsignedM1D, floatM2D, (FloatM2D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.MeasureRiseTime(pinM, floatM, (FloatM ) UTL_VOID));

        {
            FloatM1D floatM1D;  // reset size of variable to 0;
            NEGATIVE(TMU.MeasureRiseTime(pinML, floatM1D, (FloatM ) UTL_VOID));
            NEGATIVE(TMU.MeasureRiseTime(pinML, floatM1D, (FloatM1D ) UTL_VOID));
        }

        NEGATIVE(TMU.MeasureRiseTime(pinM, unsignedM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureRiseTime(pinML, unsignedM, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureRiseTime(pinML, unsignedM1D, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureRiseTime(pinML, unsignedM1D, floatM2D, (FloatM2D ) UTL_VOID));

        NEGATIVE(TMU.ReadMeasureAverage(pinM, floatM, (FloatM ) UTL_VOID));

        {
            FloatM1D floatM1D;  // reset size of variable to 0;
            NEGATIVE(TMU.ReadMeasureAverage(pinML, floatM1D, (FloatM ) UTL_VOID));
            NEGATIVE(TMU.ReadMeasureAverage(pinML, floatM1D, (FloatM1D ) UTL_VOID));
        }

        NEGATIVE(TMU.ReadMeasureSamples(pinM, floatM, (FloatM ) UTL_VOID));

// QQQ How to presize floatM1D for these calls?
//        {
//            FloatM1D floatM1D(2);
//            NEGATIVE(TMU.ReadMeasureSamples(pinML, floatM1D, (FloatM) UTL_VOID ));
//            NEGATIVE(TMU.ReadMeasureSamples(pinML, floatM1D, (FloatM1D) UTL_VOID ));
//        }

        NEGATIVE(TMU.ReadMeasureSamples(pinML, floatM2D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.ReadMeasureSamples(pinML, floatM2D, (FloatM2D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.ReadMeasureStats(pinML, tmuStatStruct, tmuStatStruct));
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Frequency Counter
    if (1)
    {

        FloatM1D floatM1D;  // reset size of variable to 0;

        NEGATIVE(TMU.GetPrescaler(pinM));
        NEGATIVE(TMU.GetPrescaler(pinML));

        NEGATIVE(TMU.MeasureFrequencyByCount(pinM, unsignedM, floatM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, unsignedM, floatM, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, unsignedM, floatM, floatM1D, (FloatM1D ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, unsignedM1D, floatM1D, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, unsignedM1D, floatM1D, floatM1D, (FloatM1D ) UTL_VOID));

#if 0
        // These calls won't fail on simulator without  proper pattern setup. Intentionally left in code as a reminder

        NEGATIVE(TMU.MeasureFrequencyByCount(pinM, stringS, unsignedM, floatM, TMU_TRIGGER_NOW, floatM, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM, floatM, TMU_TRIGGER_NOW, floatM1D, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM1D, floatM1D, TMU_TRIGGER_NOW, floatM1D, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM, floatM, TMU_TRIGGER_NOW, floatM1D, (FloatM1D) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM1D, floatM1D, TMU_TRIGGER_NOW, floatM1D, (FloatM1D) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinM, stringS, unsignedM, floatM, stringS, floatM, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM, floatM, stringS, floatM1D, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM1D, floatM1D, stringS, floatM1D, (FloatM) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM, floatM, stringS, floatM1D, (FloatM1D) UTL_VOID ));
        NEGATIVE(TMU.MeasureFrequencyByCount(pinML, stringS, unsignedM1D, floatM1D, stringS, floatM1D, (FloatM1D) UTL_VOID ));
#endif

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.ReadGateTime(pinM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.ReadGateTime(pinML, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.ReadGateTime(pinML, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.ReadPulseCount(pinM, unsignedM, (UnsignedM ) UTL_VOID));
        NEGATIVE(TMU.ReadPulseCount(pinML, unsignedM1D, (UnsignedM ) UTL_VOID));
        NEGATIVE(TMU.ReadPulseCount(pinML, unsignedM1D, (UnsignedM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.ReadResolution(pinM, floatM, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.ReadResolution(pinML, floatM1D, (FloatM ) UTL_VOID));
        NEGATIVE(TMU.ReadResolution(pinML, floatM1D, (FloatM1D ) UTL_VOID));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetPrescaler(pinML, UnsignedM(1)));
        NEGATIVE(TMU.SetPrescaler(pinML, UnsignedM1D(2, 1)));
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Negative test
#if InvalidParametersTest

TEST(InvalidParameters)
{
    PrintTestName();

    UTL_PROPERTY_MANAGER* tmuPropertyManager = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("tmu")->GetPropertyManager();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    StringS stringS;

    VERBOSE(TMU.Initialize(pinML));
    Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

    ////////////////////////////////////////////////////////////////////////////
    //TMU Connections
    if (1)
    {
        NEGATIVE(tmuPropertyManager->WriteProperty(TMU_PR_CONNECT_SETUP, pinM, UTL_TMU_CONNECT_STRUCT(UTL_TMU_CONNECT_TASK, (TMU_CONNECT_PATH) 99, true)));
        NEGATIVE(tmuPropertyManager->WriteProperty(TMU_PR_CONNECT_SETUP, pinM, UTL_TMU_CONNECT_STRUCT((UTL_TMU_CONNECT_PATH_TASK) 99, TMU_DIRECT_TO_DUT, true)));
        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.Connect(pinM, TMU_BUFFERED_TO_DUT));
        NEGATIVE(TMU.Connect(pinM, TMU_DIGITAL_TO_DUT));

        ////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.Connect(pinML, TMU_BUFFERED_TO_DUT));
        NEGATIVE(TMU.Connect(pinML, TMU_DIGITAL_TO_DUT));

        NEGATIVE(TMU.SetFilter(pinM, TMU_FILTER_LOW_PASS, 1e8));
        NEGATIVE(TMU.SetFilter(pinML, TMU_FILTER_LOW_PASS, 1e8));

    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Levels
    if (1)
    {
        /* Intentionally left blank */
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Trigger Management
    if (1)
    {
        NEGATIVE(tmuPropertyManager->WriteProperty(TMU_PR_TRIGGER_SETUP, pinML, UTL_TMU_TRIGGER_STRUCT((UTL_TMU_TRIG_TASK ) 99, TMU_TRIGGER_ON_PIN, pinML, TMU_RISING_EDGE)));
        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_ON_PIN));
        NEGATIVE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
        NEGATIVE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE));
        NEGATIVE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE));
        NEGATIVE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE));

        ////////////////////////////////////////////////////////////////////////////
        NEGATIVE(TMU.SetTrigger(pinML, TMU_TRIGGER_IMMEDIATE, stringS));
        NEGATIVE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_PIN, stringS));
        NEGATIVE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, stringS));

        ////////////////////////////////////////////////////////////////////////////
        // Out of range trigger time delay
        NEGATIVE(TMU.SetTriggerTimeDelay(pinML, -10e-9));
        NEGATIVE(TMU.SetTriggerTimeDelay(pinML, 21e-3));
        VERBOSE(TMU.SetTriggerTimeDelay(pinML, 0.0));  // reset
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Measure Setup
    if (1)
    {
        int numPins = pinML.GetNumPins();

        // not supported parameters TMU_MEASURE_VOLTAGE, TMU_MEASURE_CURRENT
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_VOLTAGE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_CURRENT, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_MODE(999), TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

        // number of samples is out of range [1..15]
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 32));

        // levels out of range
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, +30.0, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, +30.0, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, +30.0), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, +30.0, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, +30.0, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, +30.0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, -30.0, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, -30.0, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, -30.0), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, -30.0, 0.000, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, -30.0, 0.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, -30.0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        // levels Vol>Vmid or Vol>Voh or Vom > Voh
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 5.000, 5.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 7.000, 6.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 7.000, 5.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 5.000, 4.000), TMULevelStruct(numPins, 3.000, 2.000, 2.500), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 5.000, 4.000), TMULevelStruct(numPins, 3.000, 4.000, 3.500), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 6.000, 5.000, 4.000), TMULevelStruct(numPins, 3.000, 4.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

        // period is not multiple of 20ns
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100 + 2e-10, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        // resolution is less than 1ns
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 0.99e-9, TMU_WAVEFORM_REPETITIVE, 1));
        // resolution is less than 20ns and waveform is not repetitive
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 18e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
        // resolution is greaters than 2.56 us
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * 100, 20e-9 * 129, TMU_WAVEFORM_SINGLE_SHOT, 1));

        // exceeds the max amount of memory: 8192 samples
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * (8192 + 1), 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * (8192 * 2 + 1), 20e-9 * 2, TMU_WAVEFORM_SINGLE_SHOT, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 20e-9 * (trunc(8192 / 20) + 1), 1e-9, TMU_WAVEFORM_REPETITIVE, 1));
        NEGATIVE(tmuPropertyManager->WriteProperty(TMU_PR_SETUP_WAVEFORM_MEASURE, pinML, UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT((UTL_TMU_SETUP_WAVEFORM_MEASURE_TASK) 99 , TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 1e-9*100, 1e-9, TMU_WAVEFORM_REPETITIVE, 1)));

        // invalid combination of duration and resolution
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), UTL_VOID, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0.000, 0.000, 0.000), TMULevelStruct(numPins, 0.000, 0.000, 0.000), 30e-9, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));

        VERBOSE(LTXC::Core::TesterBusIf().setMasterClockFreq(5e7 * 0.99, static_cast<int64_t>(0)));
        NEGATIVE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 15e-9, TMU_WAVEFORM_REPETITIVE, 1));
        VERBOSE(LTXC::Core::TesterBusIf().setMasterClockFreq(5e7, static_cast<int64_t>(0)));

        ////////////////////////////////////////////////////////////////////////
        // Start
        {
            PinM pin1 = "P00";
            PinM pin2 = "P01";
            PinML pinML = pin1 + pin2;

            UnitTestSetupObjects setupObjects("SyncTable1");
            CHECK(setupObjects.Valid());

            // Trigger settings are not the same for started pins
            VERBOSE(TMU.SetupWaveformMeasure(pin1, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 15e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetupWaveformMeasure(pin2, TMU_MEASURE_SE, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 400, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

            VERBOSE(TMU.SetTrigger(pin1, pin1, TMU_TRIGGER_IMMEDIATE));
            VERBOSE(TMU.SetTrigger(pin2, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
            NEGATIVE(TMU.Start(pinML));

            VERBOSE(TMU.SetTrigger(pin1, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
            VERBOSE(TMU.SetTrigger(pin2, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));
            NEGATIVE(TMU.Start(pinML));

            // Waveform Resolution is not the same for started pins
            VERBOSE(TMU.SetupWaveformMeasure(pin1, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 15e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetupWaveformMeasure(pin2, TMU_MEASURE_SE, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 400, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

            VERBOSE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_IMMEDIATE));
            NEGATIVE(TMU.Start(pinML));

            // Waveform Type is not the same for started pins
            VERBOSE(TMU.SetupWaveformMeasure(pin1, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 40e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetupWaveformMeasure(pin2, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 40e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));

            VERBOSE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_IMMEDIATE));
            NEGATIVE(TMU.Start(pinML));

            // Waveform Period is not the same for started pins
            VERBOSE(TMU.SetupWaveformMeasure(pin1, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetupWaveformMeasure(pin2, TMU_MEASURE_SE, TMULevelStruct(numPins, -1.000, -2.000, -3.000), TMULevelStruct(numPins, -4.000, -5.000, -6.000), 20e-9 * 401, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));

            VERBOSE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_IMMEDIATE));
            NEGATIVE(TMU.Start(pinML));

            // invalid TriggerTimeDelay
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
            FloatM1D value(pinML.GetNumPins(), 20e-9);
            value[SITE_1][1] = 40.0e-9;
            VERBOSE(TMU.SetTriggerTimeDelay(pinML, value)); // must be same value for all participating pins
            NEGATIVE(TMU.Start(pinML));
            // put back to normal state
            VERBOSE(TMU.SetTriggerTimeDelay(pinML, 0.0));  // reset
            TMU.Start(pinML);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Measure Statements
    if (1)
    {
        int numPins = pinML.GetNumPins();
        FloatM2D floatM2D;
        FloatM1D floatM1D;

        // Wrong combination of start/stop comparators

        // Read Average
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_DELAY_REF_TO_INPUT, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN_MASK, TMU_DELAY_REF_TO_INPUT, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_INPUT, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_OUTPUT, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_OUTPUT, floatM1D, FloatM1D(numPins, 0.0)));

        NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN_MASK, floatM1D, FloatM1D(numPins, 0.0)));

        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_REF_PIN_MASK, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_REF_PIN, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_REF_PIN_MASK, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_HIGH, TMU_CMP_HIGH, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_HIGH, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));

        NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN_MASK, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_REF_PIN, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_REF_PIN_MASK, floatM1D, FloatM1D(numPins, 0.0)));

        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_REF_PIN_MASK, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_REF_PIN, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_REF_PIN_MASK, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_LOW, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_LOW, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_MID, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_HIGH, TMU_CMP_MID, floatM1D, FloatM1D(numPins, 0.0)));

        // Read Samples
        NEGATIVE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_DELAY_REF_TO_INPUT, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN_MASK, TMU_DELAY_REF_TO_INPUT, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_INPUT, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_DELAY_OUTPUT_TO_OUTPUT, floatM2D, FloatM2D(numPins, 1, 0.0)));

        NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_FALLING_EDGE, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN_MASK, TMU_FALLING_EDGE, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_REF_PIN_MASK, floatM2D, FloatM2D(numPins, 1, 0.0)));

        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_REF_PIN_MASK, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_REF_PIN, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_REF_PIN_MASK, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_HIGH, TMU_CMP_HIGH, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_HIGH, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));

        NEGATIVE(TMU.ReadMeasurePulseWidthSamples(pinML, TMU_RISING_EDGE, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasurePulseWidthSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_REF_PIN, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasurePulseWidthSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_REF_PIN_MASK, floatM2D, FloatM2D(numPins, 1, 0.0)));

        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_REF_PIN, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_REF_PIN_MASK, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_REF_PIN, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_REF_PIN_MASK, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_LOW, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_LOW, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_HIGH, TMU_CMP_MID, floatM2D, FloatM2D(numPins, 1, 0.0)));

        {
            FloatM1D floatM1D(numPins - 1, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_HIGH, floatM1D, (FloatM1D ) UTL_VOID));
        }

        {
            FloatS floatS;
            FloatM2D floatM2D(numPins - 1, 200, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_HIGH, floatM2D, (FloatM2D ) UTL_VOID));
        }

        {
            FloatS floatS;
            FloatM2D floatM2D(numPins - 1, 200, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        }

        {
            FloatS floatS;
            FloatM2D floatM2D(numPins, 20, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        }

        {   // different resolution on pins
            FloatS floatS;
            FloatM2D floatM2D(numPins, 1000, 0);
            VERBOSE(TMU.SetupWaveformMeasure(pinML[0], TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 30, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.SetupWaveformMeasure(pinML[1], TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 1e-9 * 40, 1e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        }

        if (0)
        {  //qqq 1297
            FloatS floatS;
            FloatM2D floatM2D(numPins, 1000, 0);
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 30, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT paramsStruct((UTL_TMU_WAVEFORM_MEASURE_TASK) 99, floatS, floatM2D);
            NEGATIVE(tmuPropertyManager->ReadProperty(TMU_PR_READ_MEASURE_WAVEFORM, pinML, paramsStruct));
        }

        {
            FloatS floatS;
            FloatM2D floatM2D(numPins - 1, 200, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        }

        {
            FloatS floatS;
            FloatM2D floatM2D(numPins, 20, 0);  // Results variable is not large enough to store waveform
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
            NEGATIVE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Frequency Counter
    if (1)
    {
        /* Intentionally left blank */
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////
//
#if NoOpTest

TEST(NoOp)
{
    PrintTestName();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    ////////////////////////////////////////////////////////////////////////////////
    if (1)
    {
        /* Intentionally left blank */
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if PositiveTest

TEST(Positive)
{
    PrintTestName();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    PinM pin1 = "P00";
    PinM pin2 = "P01";

    int numPins = pinML.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    //TMU Connections
    if (1)
    {
        TMU.Initialize(pinML);
        TMU.SetInvalidMeasureValue(pinML, NAN);

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.Connect(pinM, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pinM, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pinM)));
        CHECK_REGISTER(pinM, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Connect(pinM, TMU_DISCONNECTED));
        VERBOSE_CHECK(checkEqual(pinM, TMU_DISCONNECTED, TMU.GetConnectPath(pinM)));
        CHECK_REGISTER(pinM, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

        VERBOSE(TMU.Connect(pinM, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pinM, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pinM)));
        CHECK_REGISTER(pinM, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pinM));
        VERBOSE_CHECK(checkEqual(pinM, TMU_DISCONNECTED, TMU.GetConnectPath(pinM)));
        CHECK_REGISTER(pinM, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.Connect(pinML, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pinML, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pinML)));
        CHECK_REGISTER(pinML, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Connect(pinML, TMU_DISCONNECTED));
        VERBOSE_CHECK(checkEqual(pinML, TMU_DISCONNECTED, TMU.GetConnectPath(pinML)));
        CHECK_REGISTER(pinML, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

        VERBOSE(TMU.Connect(pinML, TMU_DIRECT_TO_DUT));
        VERBOSE_CHECK(checkEqual(pinML, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pinML)));
        CHECK_REGISTER(pinML, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

        VERBOSE(TMU.Disconnect(pinML));
        VERBOSE_CHECK(checkEqual(pinML, TMU_DISCONNECTED, TMU.GetConnectPath(pinML)));
        CHECK_REGISTER(pinML, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

        VERBOSE(TMU.SetFilter(pinML, TMU_FILTER_BYPASS, 1e6));
        VERBOSE_CHECK(checkEqual(pinML, TMU_FILTER_BYPASS, TMU.GetFilterType(pinML)));
        VERBOSE_CHECK(checkClose(pinML, 1e6, TMU.GetFilterFrequency(pinML), 1.0));
        VERBOSE(TMU.SetFilter(pinML, TMU_FILTER_NOISE_REJECT, 1e6));
        VERBOSE_CHECK(checkEqual(pinML, TMU_FILTER_NOISE_REJECT, TMU.GetFilterType(pinML)));
        VERBOSE_CHECK(checkClose(pinML, 1e6, TMU.GetFilterFrequency(pinML), 1.0));

        VERBOSE(TMU.GetPathDelay(pinM, "AT1:TIME_REF"));
        VERBOSE(TMU.GetPathDelay(pinM, "AT1:SIGNAL"));
        VERBOSE(TMU.GetPathDelay(pinM, "AT1:PASS_THROUGH"));
        VERBOSE_CHECK(checkClose(pinM, FloatM(UTL_VOID_VALUE), TMU.GetPathDelay(pinM, ""), 0));

        VERBOSE(TMU.GetPathDelay(pinML, "AT1:TIME_REF"));
        VERBOSE(TMU.GetPathDelay(pinML, "AT1:SIGNAL"));
        VERBOSE(TMU.GetPathDelay(pinML, "AT1:PASS_THROUGH"));
        VERBOSE_CHECK(checkClose(pinML, FloatM1D(pinML.GetNumPins(), UTL_VOID_VALUE), TMU.GetPathDelay(pinML, ""), 0));
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Levels
    if (1)
    {
        /* Intentionally left blank */
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Trigger Management
    if (1)
    {
        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_IMMEDIATE));
        VERBOSE_CHECK(checkEqual(pinML, TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pinML)));

        VERBOSE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE_CHECK(checkEqual(pinML, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pinML)));
        VERBOSE_CHECK(StringS1D(numPins, "SyncRef1") == TMU.GetTriggerSyncRef(pinML));

        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.SetTrigger(pin1, pin1, TMU_TRIGGER_IMMEDIATE));
        VERBOSE_CHECK(checkEqual(pin1, TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pin1)));

        VERBOSE_CHECK(checkEqual(pin2, TMU_TRIGGER_ON_SYNCREF, TMU.GetTriggerType(pin2)));
        VERBOSE_CHECK(StringS1D(1, "SyncRef1") == TMU.GetTriggerSyncRef(pin2));

        VERBOSE(TMU.SetTrigger(pin2, pin2, TMU_TRIGGER_IMMEDIATE));
        VERBOSE_CHECK(checkEqual(pinML, TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType(pinML)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.SetTriggerTimeDelay(pinML, FloatM(20e-9)));
        VERBOSE(TMU.SetTriggerTimeDelay(pinML, FloatM1D(pinML.GetNumPins(), 20e-9)));
        VERBOSE_CHECK(checkClose(pinML, 20e-9, TMU.GetTriggerTimeDelay(pinML), 1e-16));

        VERBOSE(TMU.SetTriggerTimeDelay(pinML, FloatM1D(pinML.GetNumPins(), 35e-9)));
        VERBOSE_CHECK(checkClose(pinML, 40e-9, TMU.GetTriggerTimeDelay(pinML), 1e-16));

        /////////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        VERBOSE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE(TMU.Start(pinML));

        VERBOSE(TMU.SetTriggerTimeDelay(pinML, 0.0)); // reset
        VERBOSE_CHECK(checkClose(pinML, 0.0, TMU.GetTriggerTimeDelay(pinML), 1e-16));
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Measure Setup
    if (1)
    {
        ////////////////////////////////////////////////////////////////////////
        // Set/Get Timeout
        if (1)
        {
            VERBOSE(TMU.SetTimeout(0.5));
            VERBOSE(checkClose(pinML, 0.5, TMU.GetTimeout(), 1e-16));

            VERBOSE(TMU.SetTimeout(0.331));
            VERBOSE(checkClose(pinML, 0.331, TMU.GetTimeout(), 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // Set/Get InvalidMeasureValue
        if (1)
        {

            VERBOSE(TMU.SetInvalidMeasureValue(pinML, 999.9));
            VERBOSE(checkClose(pinML, 999.9, TMU.GetInvalidMeasureValue(pinML), 1e-16));

            VERBOSE(TMU.SetInvalidMeasureValue(pinML, 199.9));
            VERBOSE(checkClose(pinML, 199.9, TMU.GetInvalidMeasureValue(pinML), 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadStatus
        if (1)
        {
            TMUStatusM tmuStatusM;
            TMUStatusM1D tmuStatusM1D;

            VERBOSE(TMU.ReadStatus(pinM, tmuStatusM, (TMUStatusM ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinM, TMU_STATUS_IDLE, tmuStatusM));
            VERBOSE(TMU.ReadStatus(pinML, tmuStatusM1D, (TMUStatusM ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_STATUS_IDLE, tmuStatusM1D));
            VERBOSE(TMU.ReadStatus(pinML, tmuStatusM1D, (TMUStatusM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_STATUS_IDLE, tmuStatusM1D));
        }

        ////////////////////////////////////////////////////////////////////////
        // Wait
        if (1)
        {
            VERBOSE_CHECK(checkEqual(pinM, false, TMU.Wait(pinM)));
            VERBOSE_CHECK(checkEqual(pinML, false, TMU.Wait(pinML)));
        }

        ////////////////////////////////////////////////////////////////////////
        // SetupWaveformMeasure: verifying number of samples to be captured.
        // SetFilter:            verifying WF_LEVEL_DETECT_SAMP_SZ and  WF_POST_PROC_SAMP_SZ registers
        {
            UnsignedM1D samplesM1D;
            int numSamples = 4;
            // Scalar levels
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 15e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.ReadMeasureWaveformCount(pinML, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, (unsigned int ) 400 * 20, samplesM1D));

            CHECK_REGISTER(pinML, WF_RISE_LEVEL_LOW, WF_RISE_LEVEL_LOW_VAL, WF_RISE_LEVEL_LOW_VAL_OFFSET, poly2(1.000, 0, WF_RISE_LEVEL_LOW_VAL_LSB) & WF_RISE_LEVEL_LOW_VAL);
            CHECK_REGISTER(pinML, WF_RISE_LEVEL_MID, WF_RISE_LEVEL_MID_VAL, WF_RISE_LEVEL_MID_VAL_OFFSET, poly2(2.000, 0, WF_RISE_LEVEL_MID_VAL_LSB) & WF_RISE_LEVEL_MID_VAL);
            CHECK_REGISTER(pinML, WF_RISE_LEVEL_HIGH, WF_RISE_LEVEL_HIGH_VAL, WF_RISE_LEVEL_HIGH_VAL_OFFSET, poly2(3.000, 0, WF_RISE_LEVEL_HIGH_VAL_LSB) & WF_RISE_LEVEL_HIGH_VAL);

            CHECK_REGISTER(pinML, WF_FALL_LEVEL_LOW, WF_FALL_LEVEL_LOW_VAL, WF_FALL_LEVEL_LOW_VAL_OFFSET, poly2(4.000, 0, WF_FALL_LEVEL_LOW_VAL_LSB) & WF_RISE_LEVEL_LOW_VAL);
            CHECK_REGISTER(pinML, WF_FALL_LEVEL_MID, WF_FALL_LEVEL_MID_VAL, WF_FALL_LEVEL_MID_VAL_OFFSET, poly2(5.000, 0, WF_FALL_LEVEL_MID_VAL_LSB) & WF_RISE_LEVEL_MID_VAL);
            CHECK_REGISTER(pinML, WF_FALL_LEVEL_HIGH, WF_FALL_LEVEL_HIGH_VAL, WF_FALL_LEVEL_HIGH_VAL_OFFSET, poly2(6.000, 0, WF_FALL_LEVEL_HIGH_VAL_LSB) & WF_RISE_LEVEL_HIGH_VAL);

            VERBOSE(TMU.SetFilter(pinML, TMU_FILTER_BYPASS, 0));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pinML, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 10);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 8011);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 2.5e6));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 400);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 10);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 8401);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 0));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, WF_LEVEL_DETECT_SAMP_SZ_VAL);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 10);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 8000 + WF_LEVEL_DETECT_SAMP_SZ_VAL + 1);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 1e9));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 1);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 10);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 8011);

            // Non scalar levels
            TMULevelStruct riseLevels(numPins, -1.000, -2.000, -3.000);
            TMULevelStruct fallLevels(numPins, -4.000, -5.000, -6.000);
            UTL_SV_Helpers::ClearScalarValue(riseLevels.Vol);
            UTL_SV_Helpers::ClearScalarValue(fallLevels.Vmid);

            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, riseLevels, fallLevels, 20e-9 * 1234, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, numSamples));
            CHECK_EQUAL(numSamples, TMU.GetMeasureSamples(pinML));
            VERBOSE(TMU.ReadMeasureWaveformCount(pinML, samplesM1D, (UnsignedM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, (unsigned int ) 1234, samplesM1D));

            CHECK_REGISTER(pinML, WF_RISE_LEVEL_LOW, WF_RISE_LEVEL_LOW_VAL, WF_RISE_LEVEL_LOW_VAL_OFFSET, poly2(-3.000, 0, WF_RISE_LEVEL_LOW_VAL_LSB) & WF_RISE_LEVEL_LOW_VAL);
            CHECK_REGISTER(pinML, WF_RISE_LEVEL_MID, WF_RISE_LEVEL_MID_VAL, WF_RISE_LEVEL_MID_VAL_OFFSET, poly2(-2.000, 0, WF_RISE_LEVEL_MID_VAL_LSB) & WF_RISE_LEVEL_MID_VAL);
            CHECK_REGISTER(pinML, WF_RISE_LEVEL_HIGH, WF_RISE_LEVEL_HIGH_VAL, WF_RISE_LEVEL_HIGH_VAL_OFFSET, poly2(-1.000, 0, WF_RISE_LEVEL_HIGH_VAL_LSB) & WF_RISE_LEVEL_HIGH_VAL);

            CHECK_REGISTER(pinML, WF_FALL_LEVEL_LOW, WF_FALL_LEVEL_LOW_VAL, WF_FALL_LEVEL_LOW_VAL_OFFSET, poly2(-6.000, 0, WF_FALL_LEVEL_LOW_VAL_LSB) & WF_RISE_LEVEL_LOW_VAL);
            CHECK_REGISTER(pinML, WF_FALL_LEVEL_MID, WF_FALL_LEVEL_MID_VAL, WF_FALL_LEVEL_MID_VAL_OFFSET, poly2(-5.000, 0, WF_FALL_LEVEL_MID_VAL_LSB) & WF_RISE_LEVEL_MID_VAL);
            CHECK_REGISTER(pinML, WF_FALL_LEVEL_HIGH, WF_FALL_LEVEL_HIGH_VAL, WF_FALL_LEVEL_HIGH_VAL_OFFSET, poly2(-4.000, 0, WF_FALL_LEVEL_HIGH_VAL_LSB) & WF_RISE_LEVEL_HIGH_VAL);

            VERBOSE(TMU.SetFilter(pinML, TMU_FILTER_BYPASS, 0));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pinML,WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 3);
            CHECK_REGISTER(pinML,WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, 1234);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 2.5e6));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 20);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 3);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 1234);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 0));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, WF_LEVEL_DETECT_SAMP_SZ_VAL);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 3);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 1234);

            VERBOSE(TMU.SetFilter(pin1, TMU_FILTER_NOISE_REJECT, 1e9));
            VERBOSE(TMU.Start(pinML));
            CHECK_REGISTER(pin1, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 1);
            CHECK_REGISTER(pin2, WF_LEVEL_DETECT_SAMP_SZ, WF_LEVEL_DETECT_SAMP_SZ_VAL, WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET, 3);
            CHECK_REGISTER(pinML, WF_POST_PROC_SAMP_SZ, WF_POST_PROC_SAMP_SZ_VAL, WF_POST_PROC_SAMP_SZ_VAL_OFFSET, 1234);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(pinML);
        VERBOSE(TMU.SetInvalidMeasureValue(pinML, NAN));
        VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 12, 20e-9, TMU_WAVEFORM_SINGLE_SHOT, 1));

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureDelayAverage
        if (1)
        {
            FloatM floatM;
            FloatM1D floatM1D;

            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, FloatM(3.12)));
            VERBOSE_CHECK(checkClose(pinM, 3.12, floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, (FloatM ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinM)));
            VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, floatM1D, FloatM1D(pinML.GetNumPins(), 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureDelayAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM1D, 1e-16));

            // Smoke checks. Calls must pass without generating error messages
            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, (FloatM ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, (FloatM ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, floatM, (FloatM ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, (FloatM ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelayAverage(pinM, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, floatM, (FloatM ) UTL_VOID));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureDelaySamples
        if (1)
        {
            FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
            FloatM2D floatM2D;

            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, FloatM1D(1, 3.12)));
            VERBOSE_CHECK(checkClose(pinM, 3.12, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, (FloatM1D ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinM)));
            //VERBOSE(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM1D, 1e-16));
            //DUMP(pinM, floatM1D);

            VERBOSE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, floatM2D, FloatM2D(pinML.GetNumPins(), 1, 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM2D, 1e-16));

            VERBOSE(TMU.ReadMeasureDelaySamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_DELAY_REF_TO_INPUT, floatM2D, (FloatM2D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DELAY, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-16));

            // Smoke checks. Calls must pass without generating error messages
            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, TMU_FALLING_EDGE, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, UTL_VOID, TMU_CMP_REF_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE(TMU.ReadMeasureDelaySamples(pinM, UTL_VOID, TMU_CMP_REF_PIN_MASK, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_OUTPUT, floatM1D, (FloatM1D ) UTL_VOID));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureDutyCycleAverage
        if (1)
        {
            FloatM floatM;
            FloatM1D floatM1D;

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, floatM, FloatM(3.12)));
            VERBOSE_CHECK(checkClose(pinM, 3.12, floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, floatM, (FloatM ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pinM)));
            VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, floatM1D, FloatM1D(pinML.GetNumPins(), 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM1D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureDutyCycleSamples
        if (1)
        {
            FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
            FloatM2D floatM2D;

            VERBOSE(TMU.ReadMeasureDutyCycleSamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, floatM1D, FloatM1D(1, 3.12)));
            VERBOSE_CHECK(checkClose(pinM, 3.12, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleSamples(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_RISING_EDGE, TMU_CMP_LOW, floatM1D, (FloatM1D ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pinM)));
            //VERBOSE(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM),floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, floatM2D, FloatM2D(pinML.GetNumPins(), 1, 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM2D, 1e-16));

            VERBOSE(TMU.ReadMeasureDutyCycleSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_FALLING_EDGE, TMU_CMP_MID, floatM2D, (FloatM2D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DUTY_CYCLE, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureFallTimeAverage
        if (1)
        {
            FloatM floatM;
            FloatM1D floatM1D;

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pinM, TMU_CMP_HIGH, TMU_CMP_LOW, floatM, FloatM(1.12)));
            VERBOSE_CHECK(checkClose(pinM, 1.12, floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pinM, TMU_CMP_MID, TMU_CMP_LOW, floatM, (FloatM ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pinM)));
            VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_HIGH, TMU_CMP_MID, floatM1D, FloatM1D(pinML.GetNumPins(), 1.22)));
            VERBOSE_CHECK(checkClose(pinML, 1.22, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureFallTimeAverage(pinML, TMU_CMP_HIGH, TMU_CMP_MID, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_HIGH, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM1D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureFallTimeSamples
        if (1)
        {
            FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
            FloatM2D floatM2D;

            VERBOSE(TMU.ReadMeasureFallTimeSamples(pinM, TMU_CMP_HIGH, TMU_CMP_MID, floatM1D, FloatM1D(1, 0.12)));
            VERBOSE_CHECK(checkClose(pinM, 0.12, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureFallTimeSamples(pinM, TMU_CMP_MID, TMU_CMP_LOW, floatM1D, (FloatM1D ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pinM)));
            //VERBOSE(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM),floatM, 1e-16));
            //DUMP(pinM, floatM1D);

            VERBOSE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_HIGH, TMU_CMP_MID, floatM2D, FloatM2D(pinML.GetNumPins(), 1, 0.22)));
            VERBOSE_CHECK(checkClose(pinML, 0.22, floatM2D, 1e-16));

            VERBOSE(TMU.ReadMeasureFallTimeSamples(pinML, TMU_CMP_MID, TMU_CMP_LOW, floatM2D, (FloatM2D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_LOW, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-16));

        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasurePulseWidthAverage
        if (1)
        {
            FloatM floatM;
            FloatM1D floatM1D;

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, floatM, FloatM(2.12)));
            VERBOSE_CHECK(checkClose(pinM, 2.12, floatM, 1e-16));

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, floatM, (FloatM ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinM)));
            VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM, 1e-16));

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_MID, floatM1D, FloatM1D(pinML.GetNumPins(), 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasurePulseWidthAverage(pinML, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_MID, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM1D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasurePulseWidthSamples
        if (1)
        {
            FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
            FloatM2D floatM2D;

            VERBOSE(TMU.ReadMeasurePulseWidthSamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, floatM1D, FloatM1D(1, 2.12)));
            VERBOSE_CHECK(checkClose(pinM, 2.12, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasurePulseWidthSamples(pinM, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_LOW, floatM1D, (FloatM1D ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_LOW, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_FALLING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinM)));
            //VERBOSE(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM),floatM, 1e-16));
            //DUMP(pinM, floatM1D);

            VERBOSE(TMU.ReadMeasurePulseWidthSamples(pinML, TMU_RISING_EDGE, TMU_CMP_MID, TMU_CMP_MID, floatM2D, FloatM2D(pinML.GetNumPins(), 1, 2.13)));
            VERBOSE_CHECK(checkClose(pinML, 2.13, floatM2D, 1e-16));

            VERBOSE(TMU.ReadMeasurePulseWidthSamples(pinML, TMU_FALLING_EDGE, TMU_CMP_MID, TMU_CMP_MID, floatM2D, (FloatM2D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_FALLING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureRiseTimeAverage
        if (1)
        {
            FloatM floatM;
            FloatM1D floatM1D;

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pinM, TMU_CMP_LOW, TMU_CMP_HIGH, floatM, FloatM(0.12)));
            VERBOSE(checkClose(pinM, 0.12, floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pinM, TMU_CMP_MID, TMU_CMP_HIGH, floatM, (FloatM ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_HIGH, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pinM)));
            VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM, 1e-16));

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM1D, FloatM1D(pinML.GetNumPins(), 0.22)));
            VERBOSE_CHECK(checkClose(pinML, 0.22, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureRiseTimeAverage(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM1D, (FloatM1D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_LOW, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM1D, 1e-16));
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureRiseTimeSamples
        if (1)
        {
            FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
            FloatM2D floatM2D;

            VERBOSE(TMU.ReadMeasureRiseTimeSamples(pinM, TMU_CMP_LOW, TMU_CMP_HIGH, floatM1D, FloatM1D(1, 0.12)));
            VERBOSE_CHECK(checkClose(pinM, 0.12, floatM1D, 1e-16));

            VERBOSE(TMU.ReadMeasureRiseTimeSamples(pinM, TMU_CMP_MID, TMU_CMP_HIGH, floatM1D, (FloatM1D ) UTL_VOID));

            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_MID, TMU.GetStartComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_CMP_HIGH, TMU.GetStopComparator(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStartEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_RISING_EDGE, TMU.GetStopEdge(pinM)));
            VERBOSE_CHECK(checkEqual(pinM, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pinM)));

            VERBOSE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM2D, FloatM2D(pinML.GetNumPins(), 1, 0.22)));
            VERBOSE_CHECK(checkClose(pinML, 0.22, floatM2D, 1e-16));

            VERBOSE(TMU.ReadMeasureRiseTimeSamples(pinML, TMU_CMP_LOW, TMU_CMP_MID, floatM2D, (FloatM2D ) UTL_VOID));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_LOW, TMU.GetStartComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_CMP_MID, TMU.GetStopComparator(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStartEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_RISING_EDGE, TMU.GetStopEdge(pinML)));
            VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType(pinML)));
            VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-16));

        }

        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureWaveform
        if (1)
        {
            PinM pinM = "P00";
            PinML pinML = "P00+P01";
            int numPins = pinML.GetNumPins();

            //void UTL_TMU::ReadMeasureWaveform(const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue)
            if (1)
            {
                FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
                FloatS floatS;

                VERBOSE(TMU.ReadMeasureWaveform(pinM, floatS, floatM1D, FloatM1D(12, 10.22)));
                VERBOSE_CHECK(checkClose(pinM, 10.22, floatM1D, 1e-6));

                VERBOSE(TMU.ReadMeasureWaveform(pinM, floatS, floatM1D, (FloatM1D ) UTL_VOID));
                //VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM1D, 1e-6));
            }

            //void UTL_TMU::ReadMeasureWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue)
            if (1)
            {
                FloatM2D floatM2D;
                FloatS floatS;
                TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, FloatM2D(pinML.GetNumPins(), 8, 11.13));
                VERBOSE_CHECK(checkClose(pinML, 11.13, floatM2D, 1e-6));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_DIFF, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 20, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DIFF, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 10, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_SE, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
                VERBOSE_CHECK(checkClose(20e-9, floatS, 1e-16));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // ReadReferenceWaveform
        if (1)
        {
            PinM pinM = "P00";
            PinML pinML = "P00+P01";
            int numPins = pinML.GetNumPins();

            if (1)
            {
                FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
                FloatS floatS;

                VERBOSE(TMU.ReadReferenceWaveform(pinM, floatS, floatM1D, FloatM1D(140, 10.22)));
                VERBOSE_CHECK(checkClose(pinM, 10.22, floatM1D, 1e-6));

                VERBOSE(TMU.ReadReferenceWaveform(pinM, floatS, floatM1D, (FloatM1D ) UTL_VOID));
                //VERBOSE_CHECK(checkClose(pinM, TMU.GetInvalidMeasureValue(pinM), floatM1D, 1e-6));
            }

            if (1)
            {
                FloatM2D floatM2D;
                FloatS floatS;
                TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, FloatM2D(pinML.GetNumPins(), 8, 11.13));
                VERBOSE_CHECK(checkClose(pinML, 11.13, floatM2D, 1e-6));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_DIFF, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 20, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_DIFF, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 10, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_SE, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
                VERBOSE_CHECK(checkClose(20e-9 / 14, floatS, 1e-16));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 10, 1e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_SE, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
                VERBOSE_CHECK(checkClose(1e-9 / 7, floatS, 1e-16));
            }

            if (1)
            {
                FloatS floatS;
                FloatM2D floatM2D;
                VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 40e-9 * 10, 40e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(pinML, TMU_MEASURE_SE, TMU.GetMeasureMode(pinML)));
                VERBOSE(TMU.Start(pinML));
                VERBOSE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
                VERBOSE_CHECK(checkClose(pinML, TMU.GetInvalidMeasureValue(pinML), floatM2D, 1e-6));
                VERBOSE_CHECK(checkClose(40e-9, floatS, 1e-16));
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Measure Statements
    if (1)
    {
        /* Intentionally left blank */
    }

    ////////////////////////////////////////////////////////////////////////////
    //TMU Frequency Counter
    if (1)
    {
        /* Intentionally left blank */
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if MiscellaneousTest
TEST(Miscellaneous)
{
    PrintTestName();

    PinML allPins = "AllPins";
    PinML pins1 = "P05+P06+P07+P08+P10+P11+P12+P13+P14+P15+P19+P20+P21+P22+P23+P24+P25";

    TMU.Initialize(allPins);
    TMU.SetInvalidMeasureValue(allPins, NAN);

    Sites savedSites = ActiveSites;

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        RunTime.SetActiveSites(siteNo);

        ////////////////////////////////////////////////////////////////////////////////
        //TMU Connect/Disconnect
        if (1)
        {
            ////////////////////////////////////////////////////////////////////////
            VERBOSE(TMU.Connect(pins1, TMU_DIRECT_TO_DUT));
            VERBOSE_CHECK(checkEqual(pins1, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(pins1)));
            CHECK_REGISTER(pins1, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

            VERBOSE_CHECK(checkEqual(allPins - pins1, TMU_DISCONNECTED, TMU.GetConnectPath(allPins - pins1)));
            CHECK_REGISTER(allPins - pins1, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

            VERBOSE(TMU.Connect(allPins, TMU_DIRECT_TO_DUT));
            VERBOSE_CHECK(checkEqual(allPins, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(allPins)));
            CHECK_REGISTER(allPins, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

            VERBOSE(TMU.Disconnect(pins1));
            VERBOSE_CHECK(checkEqual(pins1, TMU_DISCONNECTED, TMU.GetConnectPath(pins1)));
            CHECK_REGISTER(pins1, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);

            VERBOSE_CHECK(checkEqual(allPins - pins1, TMU_DIRECT_TO_DUT, TMU.GetConnectPath(allPins - pins1)));
            CHECK_REGISTER(allPins - pins1, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, SW_DUT_CONNECT_TMU_WFMS);

            VERBOSE_CHECK(checkEqual(pins1, TMU_DISCONNECTED, TMU.GetConnectPath(pins1)));
            CHECK_REGISTER(pins1, SW_DUT_CONNECT, SW_DUT_CONNECT_TMU_WFMS, 0, 0);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //TMU SetupWaveformMeasure and Start
        if (1)
        {
            // TMU_MEASURE_SE, LORES

            {
                VERBOSE(TMU.SetFilter(allPins, TMU_FILTER_BYPASS, 0.0 ));;
                VERBOSE(TMU.SetupWaveformMeasure(allPins, TMU_MEASURE_SE, TMULevelStruct(allPins.GetNumPins(), 0, 0, 0), TMULevelStruct(allPins.GetNumPins(), 0, 0, 0), 20e-9 * 20, 41e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(allPins, TMU_MEASURE_SE, TMU.GetMeasureMode(allPins)));

                regWrite(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, WF_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, WF_SAMP_SKIP_SZ_VAL_WE);
                regWrite(allPins, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, WF_POST_PROC_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, WF_LEVEL_DETECT_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_PINS, 0xFFFFFFFF, 0, WF_PINS_DIFFERENTIAL_WE | WF_PINS_ENABLE_WE);
                regWrite(allPins, WF_CSR, 0xFFFFFFFF, 0, WF_CSR_EQ_TIME_SAMPLING_WE | WF_CSR_POST_PROC_WE | WF_CSR_ARM_WE);

                CHECK_REGISTER(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_PINS, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_CSR, 0xFFFFFFFF, 0, 0);

                VERBOSE(TMU.Start(pins1));

                CHECK_REGISTER(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, 10);
                CHECK_REGISTER(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, 1);
                CHECK_REGISTER(allPins, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, 14);

                CHECK_REGISTER(pins1, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, 3);
                CHECK_REGISTER(allPins, WF_CSR, 0xFFFFFFFF, 0, 0x408);
                CHECK_REGISTER(pins1, WF_PINS, 0xFFFFFFFF, 0, 1);
                CHECK_REGISTER(allPins - pins1, WF_PINS, 0xFFFFFFFF, 0, 0);
            }

            // TMU_MEASURE_DIFF, HIRES
            {
                VERBOSE(TMU.SetFilter(allPins, TMU_FILTER_BYPASS, 0.0 ));
                regWrite(allPins, WF_PINS, 0xFFFFFFFF, 0, WF_PINS_DIFFERENTIAL_WE | WF_PINS_ENABLE_WE);

                VERBOSE(TMU.SetupWaveformMeasure(allPins, TMU_MEASURE_DIFF, TMULevelStruct(allPins.GetNumPins(), 0, 0, 0), TMULevelStruct(allPins.GetNumPins(), 0, 0, 0), 20e-9 * 20, 4e-9, TMU_WAVEFORM_REPETITIVE, 1));
                VERBOSE_CHECK(checkEqual(allPins, TMU_MEASURE_DIFF, TMU.GetMeasureMode(allPins)));

                regWrite(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, WF_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, WF_SAMP_SKIP_SZ_VAL_WE);
                regWrite(allPins, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, WF_POST_PROC_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, WF_LEVEL_DETECT_SAMP_SZ_VAL_WE);
                regWrite(allPins, WF_CSR, 0xFFFFFFFF, 0, WF_CSR_EQ_TIME_SAMPLING_WE | WF_CSR_POST_PROC_WE | WF_CSR_ARM_WE);

                CHECK_REGISTER(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(allPins, WF_PINS, WF_PINS_DIFFERENTIAL, 0, WF_PINS_DIFFERENTIAL);
                CHECK_REGISTER(allPins, WF_CSR, 0xFFFFFFFF, 0, 0);

                VERBOSE(TMU.Start(pins1));

                CHECK_REGISTER(allPins, WF_SAMP_SZ, 0xFFFFFFFF, 0, 20);
                CHECK_REGISTER(allPins, WF_SAMP_SKIP_SZ, 0xFFFFFFFF, 0, 0);
                CHECK_REGISTER(pins1, WF_POST_PROC_SAMP_SZ, 0xFFFFFFFF, 0, 411);
                CHECK_REGISTER(pins1, WF_LEVEL_DETECT_SAMP_SZ, 0xFFFFFFFF, 0, 10);
                CHECK_REGISTER(allPins, WF_CSR, 0xFFFFFFFF, 0, 0x2408);
                CHECK_REGISTER(pins1, WF_PINS, 0xFFFFFFFF, 0, 5);
                CHECK_REGISTER(allPins - pins1, WF_PINS, 0xFFFFFFFF, 0, 4);
            }
        }
    }
    RunTime.SetActiveSites(savedSites);
    TMU.Initialize(allPins);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if PosTestBusSequenceTest
TEST(PosTestBusSequence)
{
    PrintTestName();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    PinM pin1 = "P00";
    PinM pin2 = "P01";

    int numPins = pinML.GetNumPins();
    SEQ.BeginRecording("PosTest");
    ////////////////////////////////////////////////////////////////////////////////
    //TMU Connections
    {
        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.Connect(pinM, TMU_DIRECT_TO_DUT));
        VERBOSE(TMU.GetConnectPath(pinM));
        VERBOSE(TMU.Disconnect(pinM));

        VERBOSE(TMU.GetPathDelay(pinM, "AT1:TIME_REF"));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Levels
    {
        /* Intentionally left blank */
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Trigger Management
    {
        ////////////////////////////////////////////////////////////////////////
        VERBOSE(TMU.SetTrigger(pinML, pinML, TMU_TRIGGER_IMMEDIATE));
        VERBOSE(TMU.GetTriggerType(pinML));

        VERBOSE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
        VERBOSE(TMU.GetTriggerSyncRef(pinML));
    }

    ////////////////////////////////////////////////////////////////////////////////
    //TMU Measure Setup
    {
        ////////////////////////////////////////////////////////////////////////
        // Set/Get Timeout
        {
            VERBOSE(TMU.SetTimeout(0.5));
            VERBOSE(TMU.GetTimeout());
            VERBOSE(TMU.SetTimeout(0.5));
            VERBOSE(TMU.Wait(pinML));
        }
        ////////////////////////////////////////////////////////////////////////
        // Set/Get InvalidMeasureValue
        {
            VERBOSE(TMU.SetInvalidMeasureValue(pinML, 999.9));
            VERBOSE(TMU.GetInvalidMeasureValue(pinML));
        }
        ////////////////////////////////////////////////////////////////////////
        // SetupWaveformMeasure, Start.
        {
            VERBOSE(TMU.SetTrigger(pinML, TMU_TRIGGER_ON_SYNCREF, "SyncRef1"));
            VERBOSE(TMU.SetTriggerTimeDelay(pinML, FloatM(20e-9)));
            VERBOSE(TMU.GetTriggerTimeDelay(pinML));
            VERBOSE(TMU.SetTriggerTimeDelay(pinML, FloatM1D(pinML.GetNumPins(), 20e-9)));
            VERBOSE(TMU.GetTriggerTimeDelay(pinM));
            VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.000, 2.000, 1.000), TMULevelStruct(numPins, 6.000, 5.000, 4.000), 20e-9 * 400, 15e-9, TMU_WAVEFORM_REPETITIVE, 1));
            VERBOSE(TMU.Start(pinML));
        }
        ////////////////////////////////////////////////////////////////////////
        // ReadMeasureDelayAverage
        {
            VERBOSE(TMU.GetStartComparator(pinM));
            VERBOSE(TMU.GetStopComparator(pinM));
            VERBOSE(TMU.GetStartEdge(pinM));
            VERBOSE(TMU.GetStopEdge(pinM));
            VERBOSE(TMU.GetMeasurementType(pinM));
            VERBOSE(TMU.GetMeasureMode(pinML));
            VERBOSE(TMU.GetMeasureSamples(pinML));
        }
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if NegTestBusSequenceTest
TEST(NegTestBusSequence)
{
    PrintTestName();

    PinM pinM = "P00";
    PinML pinML = "P00+P01";
    PinM pin1 = "P00";
    PinM pin2 = "P01";
    int numPins = pinML.GetNumPins();

    TMU.SetTimeout(1);  // intentionally set timeout larger than data sequencer allowed to cause error later in TMU.Wait()

    SEQ.BeginRecording("NegTest");
    {
        NEGATIVE(TMU.Initialize(pinML));
        VERBOSE(TMU.Connect(pinML, TMU_DIRECT_TO_DUT));

        ////////////////////////////////////////////////////////////////////////////////
        //TMU Measure Setup
        VERBOSE(TMU.SetupWaveformMeasure(pinML, TMU_MEASURE_SE, TMULevelStruct(numPins, 0, 0, 0), TMULevelStruct(numPins, 0, 0, 0), 20e-9 * 10, 20e-9, TMU_WAVEFORM_REPETITIVE, 1));
        VERBOSE(TMU.Start(pinML));

        FloatM floatM;
        FloatS floatS;
        FloatM1D floatM1D = FloatM2D(FloatM1D(1))[0];
        FloatM2D floatM2D;
        UnsignedM1D samplesM1D;
        TMUStatusM1D tmuStatusM1D;
        NEGATIVE(TMU.ReadStatus(pinML, tmuStatusM1D, (TMUStatusM1D ) UTL_VOID));

        NEGATIVE(TMU.ReadMeasureDelayAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM, FloatM(3.12)));
        NEGATIVE(TMU.ReadMeasureDelaySamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_DELAY_REF_TO_INPUT, floatM1D, FloatM1D(1, 3.12)));
        NEGATIVE(TMU.ReadMeasureDutyCycleAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, floatM, FloatM(3.12)));
        NEGATIVE(TMU.ReadMeasureDutyCycleSamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, floatM1D, FloatM1D(1, 3.12)));
        NEGATIVE(TMU.ReadMeasureFallTimeAverage(pinM, TMU_CMP_HIGH, TMU_CMP_LOW, floatM, FloatM(1.12)));
        NEGATIVE(TMU.ReadMeasureFallTimeSamples(pinM, TMU_CMP_HIGH, TMU_CMP_MID, floatM1D, FloatM1D(1, 0.12)));
        NEGATIVE(TMU.ReadMeasurePulseWidthAverage(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, floatM, FloatM(2.12)));
        NEGATIVE(TMU.ReadMeasurePulseWidthSamples(pinM, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, floatM1D, FloatM1D(1, 2.12)));
        NEGATIVE(TMU.ReadMeasureRiseTimeAverage(pinM, TMU_CMP_LOW, TMU_CMP_HIGH, floatM, FloatM(0.12)));
        NEGATIVE(TMU.ReadMeasureRiseTimeSamples(pinM, TMU_CMP_LOW, TMU_CMP_HIGH, floatM1D, FloatM1D(1, 0.12)));
        NEGATIVE(TMU.ReadMeasureWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.ReadMeasureWaveformCount(pinML, samplesM1D, (UnsignedM1D ) UTL_VOID));
        NEGATIVE(TMU.ReadReferenceWaveform(pinML, floatS, floatM2D, (FloatM2D ) UTL_VOID));
        NEGATIVE(TMU.Wait(pinML));
    }
    SEQ.EndRecording();
    SEQ.DeleteAll();
}

#endif
