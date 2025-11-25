#include <unit_test/LtxUtso.h>
#include "support_lib/include/system/CbitCtrl.h"

#include <cstdint>
#include <cstdarg>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

#define isSim() UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator()

#define TEST_MaxSamples  1
#define TEST_ExpectedCounts 1
#define TEST_DefaultValues 1
#define TEST_Constraints 1
#define TEST_Connection 1
#define TEST_Levels 1
#define TEST_Negative 1
#define TEST_Triggers 1

// Various Measurements
#define TEST_MeasureDigitize 1
#define TEST_MeasureDutyCycle 1
#define TEST_MeasureFrequency 1
#define TEST_MeasurePeriod 1
#define TEST_MeasureDelay 1
#define TEST_Miscellaneous 1

#define TEST_GDT 0

#define COMPILE_DEBUG_CODE 1

#if COMPILE_DEBUG_CODE
////////////////////////////////////////////////////////////////////////////////
static std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__).c_str()

////////////////////////////////////////////////////////////////////////////////
void dprintf(const char* format, ...)
{
    if (getenv("LTX_UT_ERROR_HANDLER"))
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}
////////////////////////////////////////////////////////////////////////////////
static void verbose(int line, const char* func, const char* msg)
{
    if (getenv("LTX_UT_ERROR_HANDLER"))
        cout << "\n    " << line << " : \"" << msg << "\"" << endl;
}


#define VERBOSE(text) ( verbose(__LINE__,__CLASS_NAME__, #text), text)
#else
#define VERBOSE(text) text
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MaxSamples

TEST (MaxSamples)
{
    ////////////////////////////////////////////////////////////////////////////
    //   MUST BE FIRST TEST IN HUT.  IT IS TESTING A CONDITION THAT ONLY
    //   OCCURS WHEN NO 'TMU.Initialize' AND NO 'Expected Frequency'
    //   HAVE BEEN EXECUTED
    ////////////////////////////////////////////////////////////////////////////

    printf("===============================================================\n");
    printf("begin MaxSamples\n");

    PinML pins("MeasurePins");
    PinML tpins("TriggerPins");

    int numpins = pins.GetNumPins();
    FloatM1D fres(numpins, 0.0), fchk(numpins, 1e-3);

    ////////////////////////////////////////////////////////////////////////////
    // SPR 137434. Max number of samples for TMU.MeasureDelay is 4194304 by HW manual.
    // QQQ review these numbers

    dprintf("\n==== SPR 137434. Max number of samples for TMU.MeasureDelay is 4194304 by HW manual. ====\n");

    TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 1280000);
    TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 2097152);
    TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 2097153);
    TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 4194303);

    // Negative part. It will print the calls if environment variable LTX_UT_ERROR_HANDLER is set to Learn
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 4194304) );
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 4194305) );
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 8388606) );
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 8388607) );
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 8388608) );
    VERBOSE( TMU.SetDelayMeasure(pins, tpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_DELAY_INPUT_TO_INPUT, 8388609) );

    ////////////////////////////////////////////////////////////////////////////
    // SPR 137437. According to HW Spec, max sample number of both frequency and period is 8388608 but real limit is 4194304.
    // QQQ review these numbers
    dprintf("\n==== SPR 137437. According to HW Spec, max sample number of both frequency and period is 8388608 but real limit is 4194304. ====\n");

    TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 1280000);
    TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 2097152);
    TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 2097153);
    TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194303);


    // Negative part. It will print the calls if environment variable LTX_UT_ERROR_HANDLER is set to Learn
    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194304) );
    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194305) );
    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388606) );

    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388607) );
    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388608) );
    VERBOSE( TMU.SetFrequencyMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388609) );

    ////////////////////////////////////////////////////////////////////////////
    // SPR 137436. Max sample number is 2097152
    // QQQ review these numbers
    dprintf("\n==== SPR 137437. Max sample number is 2097152. ====\n");

    TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 1280000);
    TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 2097152);

    // Negative part. It will print the calls if environment variable LTX_UT_ERROR_HANDLER is set to Learn
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 2097153));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194303));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194304));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 4194305));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388606));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388607));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388608));
    VERBOSE( TMU.SetDutyCycleMeasure(pins, 20e+6, TMU_RISING_EDGE, 8388609));

    printf("end   MaxSamples\n");
}
#endif



////////////////////////////////////////////////////////////////////////////////
//
#if TEST_ExpectedCounts

TEST(ExpectedCounts)
{
    printf("===============================================================\n");
    printf("begin ExpectedCounts\n");

    ////////////////////////////////////////////////////////////////////////////
    // the valid range for expected counts is dependent on the hardware type
    // the lower limit is set to 10Hz for all x-series boards and the upper limit for each board type
    // is as follows:
    // FXHS -- 800MHz
    // FX2  -- 400MHz
    // FX1  -- 300MHz
    // FXHV -- 70MHz
    // we test lower limit -  0.0001 Hz and upper limit + 0.1MHz
    // we also test that the limit values are accepted  in isometric type and heteromeric type pin groups.
#if 0
    PinML HSPins("HSPins");
    PinML HVPins("HVPins");
    PinML FX1Pins("FX1Pins");
    PinML FX2Pins("FX2Pins");
    PinML pinGroup32("pinGroup32");
    PinML AllPins("AllPins");
#else
    PinML HSPins = PinML("HSPins")[0];
    PinML HVPins = PinML("HVPins")[0];
    PinML FX1Pins = PinML("FX1Pins")[0];
    PinML FX2Pins = PinML("FX2Pins")[0];
    PinML pinGroup32("pinGroup32");
    PinML AllPins("AllPins");
#endif

    FloatM1D HSHigh(AllPins.GetNumPins(), 800.1e6);
    FloatM1D HVHigh(AllPins.GetNumPins(), 70.1e6);
    FloatM1D FX1High(AllPins.GetNumPins(), 300.1e6);
    FloatM1D FX2High(AllPins.GetNumPins(), 400.1e6);
    FloatM1D HSok(AllPins.GetNumPins(), 800.0e6);
    FloatM1D HVok(AllPins.GetNumPins(), 70.0e6);
    FloatM1D FX1ok(AllPins.GetNumPins(), 300.0e6);
    FloatM1D FX2ok(AllPins.GetNumPins(), 400.0e6);
    FloatM1D Low(AllPins.GetNumPins(), 9.9999);
    FloatM1D Allok(AllPins.GetNumPins(), 1.0e9);

    ////////////////////////////////////////////////////////////////////////////
    // these counts are matched to the pin types and should all pass

    Allok[SITE_1][0] = FloatS(800.0e6);
    Allok[SITE_2][0] = FloatS(800.0e6);
    Allok[SITE_1][1] = FloatS(800.0e6);
    Allok[SITE_2][1] = FloatS(800.0e6);
    Allok[SITE_1][2] = FloatS(800.0e6);
    Allok[SITE_2][2] = FloatS(800.0e6);
    Allok[SITE_1][3] = FloatS(800.0e6);
    Allok[SITE_2][3] = FloatS(800.0e6);
    Allok[SITE_1][4] = FloatS(800.0e6);
    Allok[SITE_2][4] = FloatS(800.0e6);
    Allok[SITE_1][5] = FloatS(800.0e6);
    Allok[SITE_2][5] = FloatS(800.0e6);
    Allok[SITE_1][6] = FloatS(800.0e6);
    Allok[SITE_2][6] = FloatS(800.0e6);
    Allok[SITE_1][7] = FloatS(800.0e6);
    Allok[SITE_2][7] = FloatS(800.0e6);

    Allok[SITE_1][8] = FloatS(400.0e6);
    Allok[SITE_2][8] = FloatS(400.0e6);
    Allok[SITE_1][9] = FloatS(400.0e6);
    Allok[SITE_2][9] = FloatS(400.0e6);
    Allok[SITE_1][10] = FloatS(400.0e6);
    Allok[SITE_2][10] = FloatS(400.0e6);
    Allok[SITE_1][11] = FloatS(400.0e6);
    Allok[SITE_2][11] = FloatS(400.0e6);
    Allok[SITE_1][12] = FloatS(400.0e6);
    Allok[SITE_2][12] = FloatS(400.0e6);
    Allok[SITE_1][13] = FloatS(400.0e6);
    Allok[SITE_2][13] = FloatS(400.0e6);
    Allok[SITE_1][14] = FloatS(400.0e6);
    Allok[SITE_2][14] = FloatS(400.0e6);
    Allok[SITE_1][15] = FloatS(400.0e6);
    Allok[SITE_2][15] = FloatS(400.0e6);

    Allok[SITE_1][16] = FloatS(300.0e6);
    Allok[SITE_2][16] = FloatS(300.0e6);
    Allok[SITE_1][17] = FloatS(300.0e6);
    Allok[SITE_2][17] = FloatS(300.0e6);
    Allok[SITE_1][18] = FloatS(300.0e6);
    Allok[SITE_2][18] = FloatS(300.0e6);
    Allok[SITE_1][19] = FloatS(300.0e6);
    Allok[SITE_2][19] = FloatS(300.0e6);
    Allok[SITE_1][20] = FloatS(300.0e6);
    Allok[SITE_2][20] = FloatS(300.0e6);
    Allok[SITE_1][21] = FloatS(300.0e6);
    Allok[SITE_2][21] = FloatS(300.0e6);
    Allok[SITE_1][22] = FloatS(300.0e6);
    Allok[SITE_2][22] = FloatS(300.0e6);
    Allok[SITE_1][23] = FloatS(300.0e6);
    Allok[SITE_2][23] = FloatS(300.0e6);

    Allok[SITE_1][24] = FloatS(70.0e6);
    Allok[SITE_2][24] = FloatS(70.0e6);
    Allok[SITE_1][25] = FloatS(70.0e6);
    Allok[SITE_2][25] = FloatS(70.0e6);
    Allok[SITE_1][26] = FloatS(70.0e6);
    Allok[SITE_2][26] = FloatS(70.0e6);
    Allok[SITE_1][27] = FloatS(70.0e6);
    Allok[SITE_2][27] = FloatS(70.0e6);
    Allok[SITE_1][28] = FloatS(70.0e6);
    Allok[SITE_2][28] = FloatS(70.0e6);
    Allok[SITE_1][29] = FloatS(70.0e6);
    Allok[SITE_2][29] = FloatS(70.0e6);
    Allok[SITE_1][30] = FloatS(70.0e6);
    Allok[SITE_2][30] = FloatS(70.0e6);
    Allok[SITE_1][31] = FloatS(70.0e6);
    Allok[SITE_2][31] = FloatS(70.0e6);

    ////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D results;
    UnsignedM1D expCount(AllPins.GetNumPins(), 0);
    FloatM1D expVal(AllPins.GetNumPins(), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    //
    dprintf("  ==== Low limit ====\n");
    VERBOSE( TMU.MeasureFrequencyByCount(HSPins, expCount, Low, results, Low) );

    ////////////////////////////////////////////////////////////////////////////
    // Exception testing of expected frequency
    dprintf("  ==== Exception testing of expected frequency. High limit ====\n");

    VERBOSE( TMU.MeasureFrequencyByCount(HSPins, expCount, HSHigh, results, HSHigh));
    VERBOSE( TMU.MeasureFrequencyByCount(HVPins, expCount, HVHigh, results, HVHigh));
    VERBOSE( TMU.MeasureFrequencyByCount(FX1Pins, expCount, FX1High, results, FX1High));
    VERBOSE( TMU.MeasureFrequencyByCount(FX2Pins, expCount, FX2High, results, FX2High));

    ////////////////////////////////////////////////////////////////////////////
    // Should selectively fail boards HSHigh -- all, FX2High -- all but FXHS, etc.
    dprintf("  ==== Selectively fail boards: HSHigh -- all, FX2High -- all but FXHS, etc. High limit All pin types. ====\n");

    VERBOSE( TMU.MeasureFrequencyByCount(pinGroup32, expCount, HSHigh, results, HSHigh));
    VERBOSE( TMU.MeasureFrequencyByCount(pinGroup32, expCount, FX2High, results, FX2High));
    VERBOSE( TMU.MeasureFrequencyByCount(pinGroup32, expCount, FX1High, results, FX1High));
    VERBOSE( TMU.MeasureFrequencyByCount(pinGroup32, expCount, HVHigh, results, HVHigh));

    ////////////////////////////////////////////////////////////////////////////
    //
    dprintf("  ==== Pass for all boards. Per board type limits. ====\n");

    TMU.MeasureFrequencyByCount(HSPins, expCount, HSok, results, HSok);
    TMU.MeasureFrequencyByCount(HVPins, expCount, HVok, results, HVok);
    TMU.MeasureFrequencyByCount(FX1Pins, expCount, FX1ok, results, FX1ok);
    TMU.MeasureFrequencyByCount(FX2Pins, expCount, FX2ok, results, FX2ok);

    ////////////////////////////////////////////////////////////////////////////
    // the FXHV (lowest limit) should work on all boards
    dprintf("  ==== Pass for all pin types. FXHV (lowest limit) should work on all boards. ====\n");

    TMU.MeasureFrequencyByCount(pinGroup32, expCount, HVok, results, HVok);
    TMU.MeasureFrequencyByCount(pinGroup32, expCount, Allok, results, Allok);

    printf("end   ExpectedCounts\n");

}
#endif



////////////////////////////////////////////////////////////////////////////////
// Tests the default values
#if TEST_DefaultValues

TEST(DefaultValues)
{

    printf("===============================================================\n");
    printf("begin DefaultValues\n");

    PinML pins("MeasurePins");
    CHECK( pins.Valid());
    TMU.Initialize(pins);

    ////////////////////////////////////////////////////////////////////////////
    //
    double tolerance = 1.0e-10;

    ////////////////////////////////////////////////////////////////////////////
    //  Trigger
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ));
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ));

    ////////////////////////////////////////////////////////////////////////////
    //  Measure

    CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), tolerance);
    CHECK_EQUAL( UTL::TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ));
    CHECK_EQUAL( UTL::TMU_CMP_LOW, TMU.GetStartComparator( pins ));
    CHECK_EQUAL( UTL::TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetStopEdge( pins ));

    ////////////////////////////////////////////////////////////////////////////
    // Timeout
    // QQQ the timeout should be 1.0
    CHECK_CLOSE( 1.0, TMU.GetTimeout(), tolerance);

    printf("end   DefaultValues\n");
}
#endif

////////////////////////////////////////////////////////////////////////////////
// Tests constraints
#if TEST_Constraints

TEST(Constraints)
{
    printf("===============================================================\n");
    printf("begin Constraints\n");

    ////////////////////////////////////////////////////////////////////////////
    //
    double FXTMP_VFORCE_MAX   = 100.0;
    double FXTMP_VFORCE_MIN   =-100.0;
    double FXTMP_MAX_EXP_FREQ = 80.0e+6;
    double FXTMP_MIN_EXP_FREQ = 1000.0;
    double FXTMP_MIN_VOLTAGE  = -100.0;
    double FXTMP_MAX_VOLTAGE  =  100.0;

    PinML pins("fxa");
    TMU.Initialize(pins);

    FloatS1D minFloat, maxFloat;
    UnsignedS1D minUnsigned, maxUnsigned;
    UnsignedS1D minInt, maxInt;

    ////////////////////////////////////////////////////////////////////////////
    // Connection

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMAX, maxFloat, minFloat);
    CHECK( maxFloat == FXTMP_VFORCE_MAX);
    CHECK( minFloat == FXTMP_VFORCE_MIN);

    TMU.GetConstraints(pins, TMU_CONSTR_RANGE_VMIN, maxFloat, minFloat);
    CHECK( maxFloat == FXTMP_VFORCE_MAX);
    CHECK( minFloat == FXTMP_VFORCE_MIN);

    ////////////////////////////////////////////////////////////////////////////
    // Levels

    TMU.GetConstraints(pins, TMU_CONSTR_VOH, maxFloat, minFloat);
    CHECK( maxFloat == FXTMP_VFORCE_MAX);
    CHECK( minFloat == FXTMP_VFORCE_MIN);

    TMU.GetConstraints(pins, TMU_CONSTR_VOL, maxFloat, minFloat);
    CHECK( maxFloat == FXTMP_VFORCE_MAX);
    CHECK( minFloat == FXTMP_VFORCE_MIN);

    TMU.GetConstraints(pins, TMU_CONSTR_VTRIG, maxFloat, minFloat);
    CHECK_EQUAL( FXTMP_MAX_VOLTAGE, maxFloat);
    CHECK_EQUAL( FXTMP_MIN_VOLTAGE, minFloat);
    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.GetConstraints(pins, TMU_CONSTR_FILTER_FREQUENCY, maxFloat, minFloat);
    CHECK_EQUAL( FXTMP_MAX_EXP_FREQ, maxFloat);
    CHECK_EQUAL( FXTMP_MIN_EXP_FREQ, minFloat);

    ////////////////////////////////////////////////////////////////////////////
    //
    TMU.GetConstraints(pins, TMU_CONSTR_VOH_HYST, maxFloat, minFloat);
    CHECK_EQUAL( FXTMP_MAX_VOLTAGE, maxFloat);
    CHECK_EQUAL( FXTMP_MIN_VOLTAGE, minFloat);

    TMU.GetConstraints(pins, TMU_CONSTR_VOL_HYST, maxFloat, minFloat);
    CHECK_EQUAL( FXTMP_MAX_VOLTAGE, maxFloat);
    CHECK_EQUAL( FXTMP_MIN_VOLTAGE, minFloat);

    TMU.GetConstraints(pins, TMU_CONSTR_VTRIG_HYST, maxFloat, minFloat);
    CHECK_EQUAL( FXTMP_MAX_VOLTAGE, maxFloat);
    CHECK_EQUAL( FXTMP_MIN_VOLTAGE, minFloat);

    ////////////////////////////////////////////////////////////////////////////
    //


    printf("end   Constraints\n");

}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_Connection

TEST( Connection )
{

    printf("===============================================================\n");
    printf("begin Connection\n");

#define MAX_FILTER_FREQ 1.0e7

#define MAX_V_BUF1_RANGE 100.0
#define MIN_V_BUF1_RANGE -15.0
#define MAX_V_BUF2_RANGE 25.0
#define MIN_V_BUF2_RANGE -5.0
#define MAX_V_DIR_RANGE 2.5
#define MIN_V_DIR_RANGE -2.5

#define MAX_V_BUF1_HYST_RANGE 2.0
#define MIN_V_BUF1_HYST_RANGE 0.40
#define MAX_V_BUF2_HYST_RANGE 0.50
#define MIN_V_BUF2_HYST_RANGE 0.10
#define MAX_V_DIR_HYST_RANGE 0.10
#define MIN_V_DIR_HYST_RANGE 0.02

    PinML pins("fxa");
    double max = 15.0, min = -5;

    TMU.Initialize(pins);

    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    CHECK(TMU.GetConnectPath(pins) == TMU_DIRECT_TO_DUT);

    TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1000.0);
    TMU.SetRange(pins, max, min, UTL::TMU_MEASURE_VOLTAGE);

    CHECK_CLOSE( max, TMU.GetRangeMax( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10);
    CHECK_CLOSE( min, TMU.GetRangeMin( pins, UTL::TMU_MEASURE_VOLTAGE ), 1e-10);

    VERBOSE( TMU.SetFilter(pins, TMU_FILTER_BYPASS, MAX_FILTER_FREQ * 10));

    VERBOSE( TMU.SetRange(pins, MAX_V_BUF1_RANGE + 1, MIN_V_BUF1_RANGE, UTL::TMU_MEASURE_VOLTAGE));
    VERBOSE( TMU.SetRange(pins, MAX_V_BUF1_RANGE, MIN_V_BUF1_RANGE - 1, UTL::TMU_MEASURE_VOLTAGE));
    VERBOSE( TMU.SetRange(pins, min, max, UTL::TMU_MEASURE_VOLTAGE));
    TMU.Disconnect(pins);

    ////////////////////////////////////////////////////////////////////////////
    //
#if 0 //QQQ crash
    TMU.Initialize("P00");
    VERBOSE( TMU.Connect(PinML("P00"), TMU_DIRECT_TO_DUT) );
    VERBOSE( TMU.SetFilter(PinML("P00"), TMU_FILTER_BYPASS, 1000.0) );
    VERBOSE( TMU.SetRange(PinML("P00"), max, min, UTL::TMU_MEASURE_VOLTAGE));
    TMU.Disconnect(PinML("P00"));
    TMU.Initialize("P00");
#endif
    printf("end   Connection\n");
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
#if TEST_Levels

TEST( Levels )
{

    printf("===============================================================\n");
    printf("begin Levels\n");

    PinML pins("fxa");
    PinM pin = pins[0];

    int numpins = pins.GetNumPins();

    enum
    {
        TMUVLevels = 4,
        TMUILevels = 7
    };

    double voh[TMUVLevels] = { 1.0, 5.0, 15.0, 55.0 };
    double vol[TMUVLevels] = { -1.0, -2.5, -10.0, -15.0 };

    double tmp_val, rmax, rmin;
    rmax = 100.0;
    rmin = -15.0;
    
    TMU.Initialize(pins);
    
    TMU.Connect(pins, TMU_DIRECT_TO_DUT);
    
    FloatM1D rd_flt;
    TMU.SetRange(pins, rmax, rmin, UTL::TMU_MEASURE_VOLTAGE);
    
    for (int vdx = 0; vdx < TMUVLevels; ++vdx)
    {
        TMU.SetVoh(pins, voh[vdx]);
        
        rd_flt = TMU.GetVoh(pins);
        CHECK_CLOSE( voh[ vdx ], rd_flt, 1e-10);
        
        TMU.SetVol(pins, vol[vdx]);
        
        rd_flt = TMU.GetVol(pins);
        CHECK_CLOSE( vol[ vdx ], rd_flt, 1e-10);
        
        TMU.SetVohVol(pins, voh[vdx], vol[vdx]);
        
        rd_flt = TMU.GetVoh(pins);
        CHECK_CLOSE( voh[ vdx ], rd_flt, 1e-10);
        
        rd_flt = TMU.GetVol(pins);
        CHECK_CLOSE( vol[ vdx ], rd_flt, 1e-10);
    }
    
    TMUCMPStateM1D cmpState(pins.GetNumPins());
    TMUCMPStateS testState(TMU_CMP_STATE_LOW);
    TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW);
    TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, (TMUCMPStateM) UTL_VOID);

    TMResultM stateRes;
    TMU.TestCompareState(pins, testState, TMU_CMP_VOLTAGE, stateRes);
    //		CHECK_EQUAL( UTL::TM_PASS, stateRes );

    // SPR 147163 - PinM version of TMU.TestCompareState doesn't compile
    TMU.TestCompareState(pin, testState, TMU_CMP_VOLTAGE, stateRes);
    //		CHECK_EQUAL( UTL::TM_PASS, stateRes );
    
    printf("end   Levels\n");
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_Negative

TEST(Negative)
{
    printf("===============================================================\n");
    printf("begin Negative\n");
    
    PinML pins("fxa");
    uint32_t numPins = pins.GetNumPins();
    
    TMU.Initialize(pins);

    ////////////////////////////////////////////////////////////////////////////
    // Connection
    {
        // QQQ. No negative tests here???
        enum
        {
            TMUConnectPathSize = 4
        };

        TMU_CONNECT_PATH path[TMUConnectPathSize] = { TMU_DIRECT_TO_DUT, TMU_BUFFERED_TO_DUT, TMU_DISCONNECTED };

        for (int pdx = 0; pdx < TMUConnectPathSize; ++pdx)
        {
            TMU.Connect(pins, path[pdx]);
        }

        VERBOSE( TMU.Connect(pins, (TMU_CONNECT_PATH) 999));

        TMU.Disconnect(pins);
        TMU.GetConnectPath(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Filter
    {
        // QQQ. No negative tests here???
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1 MHz);
        TMU.SetFilter(pins, TMU_FILTER_LOW_PASS, 1 MHz);
        TMU.GetFilterType(pins);
        TMU.GetFilterFrequency(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Levels
    {

        TMU.SetVoh(pins, 2 V, 40 mV);
        TMU.SetVol(pins, -2 V, 40 mV);
        TMU.SetVohVol(pins, 2 V, -2 V);
        TMU.SetVtrig(pins, 2 V, 40 mV);
        TMU.SetVtrig(pins, 2 V);
        TMU.GetVohHysteresis(pins);
        TMU.GetVolHysteresis(pins);
        TMU.GetVtrig(pins);
        TMU.GetVtrigHysteresis(pins);

        TMU.SetRange(pins, 1 V, 20 mV, UTL::TMU_MEASURE_VOLTAGE);

        VERBOSE( TMU.SetVoh(pins, 1 V, 40 mV));
        VERBOSE( TMU.SetVoh(pins, 2 V, 10 mV));
        VERBOSE( TMU.SetVoh(pins, 1 V, 10 mV));

        VERBOSE( TMU.SetVol(pins, 1 V, 40 mV));
        VERBOSE( TMU.SetVol(pins, 2 V, 10 mV));
        VERBOSE( TMU.SetVoh(pins, 10 mV, 10 mV));

        VERBOSE( TMU.SetVohVol(pins, 2 V, 0.5 V));
        VERBOSE( TMU.SetVohVol(pins, 0.5 V, -2 V));

        VERBOSE( TMU.SetVtrig(pins, 1 V, 40 mV));
        VERBOSE( TMU.SetVtrig(pins, 2 V, 10 mV));
        VERBOSE( TMU.SetVtrig(pins, 1 V, 10 mV));
    }

    ////////////////////////////////////////////////////////////////////////////
    // Trigger
    {
        VERBOSE( TMU.SetTrigger(pins, TMU_TRIGGER_IMMEDIATE, "SyncRef"));
        VERBOSE( TMU.SetTrigger(pins, TMU_TRIGGER_ON_PIN, "SyncRef"));
        VERBOSE( TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE));
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    {
        TMU.SetTriggerEventDelay(pins, 1);
        TMU.GetTriggerEventDelay(pins);
    }

    ////////////////////////////////////////////////////////////////////////////
    // Read and Test Current compare state
    {
        TMUCMPStateM1D cmpState(pins.GetNumPins());
        TMUCMPStateS testState(TMU_CMP_STATE_LOW);
        TMResultM stateRes;
        VERBOSE( TMU.ReadCompareState(pins, TMU_CMP_CURRENT, cmpState, TMU_CMP_STATE_LOW));
        VERBOSE( TMU.TestCompareState(pins, testState, TMU_CMP_CURRENT, stateRes));
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU.ReadSamples with TMU_TRIGGER_IMMEDIATE
    {
        FloatM2D results(numPins, 0);
        uint32_t numSamples = 16;
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_IMMEDIATE);
        VERBOSE( TMU.MeasureRiseTime(pins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID));
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU.ReadMeasureStats();
    {
        FloatM1D results(numPins, 0);
        uint32_t numSamples = 16;

        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN);
        TMU.MeasurePeriod(pins, FloatM1D(numPins, 10e6), TMU_RISING_EDGE, UnsignedM1D(numPins, numSamples), results, (FloatM1D) UTL_VOID);
        TMUStatStruct stats;
        TMUStatStruct simVal;
        simVal.Resize(pins.GetNumPins());
        simVal.Max = UTL_VOID;
        simVal.Min = UTL_VOID;
        simVal.EventCount = UTL_VOID;
        simVal.StandDev = UTL_VOID;
        VERBOSE( TMU.ReadMeasureStats(pins, stats, simVal));
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetPrescaler
    {
        TMU.SetPrescaler(pins, 1);
        CHECK_EQUAL(1, TMU.GetPrescaler(pins));
        TMU.SetPrescaler(pins, 3);
        CHECK_EQUAL(1, TMU.GetPrescaler(pins));
    }
    printf("end   Negative\n");

}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_Triggers

TEST( Trigger )
{
    printf("===============================================================\n");
    printf("begin Triggers\n");

    PinML pins("P08");
    PinML tpins("P09");

    TMU.Initialize(pins + tpins);

    int numpins = pins.GetNumPins();
    FloatM1D fres(numpins, 0.0), fchk(numpins, 1e-3);
    UnsignedM1D ures(numpins, 0), uchk(numpins, 23);

    TMU.Initialize(pins);
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    TMU.SetTrigger(pins, pins, UTL::TMU_TRIGGER_IMMEDIATE);
    CHECK_EQUAL( UTL::TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ));
    CHECK_EQUAL( UTL::TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ));

    TMU.SetTrigger(pins, tpins, UTL::TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
    PinML chktpins = TMU.GetMeasureTriggerPins();
    CHECK_EQUAL(tpins, chktpins);
    CHECK_EQUAL( UTL::TMU_TRIGGER_ON_PIN, TMU.GetTriggerType( pins ));
    CHECK_EQUAL( UTL::TMU_FALLING_EDGE, TMU.GetTriggerEdge( pins ));

    TMU.SetTriggerTimeDelay(pins, 1e-3);
    fres = TMU.GetTriggerTimeDelay(pins);

    CHECK_CLOSE( fchk, TMU.GetTriggerTimeDelay( pins ), 1e-10);

    fchk = 2e-3;
    TMU.SetTriggerTimeDelay(pins, fchk);
    fres = TMU.GetTriggerTimeDelay(pins);

    CHECK_CLOSE( fchk, TMU.GetTriggerTimeDelay( pins ), 1e-10);

    TMU.SetTriggerEventDelay(pins, 23);
    ures = TMU.GetTriggerEventDelay(pins);

    CHECK_EQUAL( uchk, TMU.GetTriggerEventDelay( pins ));

    printf("end   Triggers\n");

}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MeasureDigitize
TEST (MeasureDigitize)
{
    printf("===============================================================\n");
    printf("begin MeasureDigitize\n");

    PinML pins("P08");
    PinML tpins("P09");
    
    int numpins = pins.GetNumPins();
    double ExpFreqArray[] = { 5e+6, 25e+6, 35e+6, 45e+6, 55e+6, 80e+6 };
    unsigned PrescalerArray[] = { 1, 1, 1, 1, 1, 1 };
    bool MuxedArray[] = { false, true, true, true, true, true };
    unsigned SamplesArray[] = { 1, 10, 100, 1000, 10000, 100000 };

    int numvals = 6;
    TMUMuxModeM1D mmres(numpins, TMU_DUAL_MUXED);  // Non muxed will be first result read
    UnsignedM1D preres(numpins, 5);
    TMUEdgeTypeM1D Edgeres(numpins, TMU_RISING_EDGE);
    TMUDigitizeModeM1D Digres(numpins, TMU_DIGITIZE_RELATIVE);
    UnsignedM1D sampleres(numpins, 1);

    TMU.Initialize(pins);

    // Just the Expected Digitize
    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.Initialize(pins);
        TMU.SetTrigger(pins, tpins, UTL::TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);
        
        TMU.SetDigitizeMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]),
                               UnsignedM1D(numpins, SamplesArray[idx]),
                               idx % 2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                               idx % 3 ? TMU_DIGITIZE_ABSOLUTE : TMU_DIGITIZE_RELATIVE);

        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        Digres = TMU.GetDigitizeMode(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        CHECK_EQUAL(Digres, TMUDigitizeModeM1D(numpins, idx%3 ? TMU_DIGITIZE_ABSOLUTE : TMU_DIGITIZE_RELATIVE));
    }

    for (int idx = 0; idx < numvals; idx++)
    {

        TMU.SetDigitizeMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]),
                               UnsignedM1D(numpins, SamplesArray[idx]),
                               idx % 2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                               idx % 3 ? TMU_DIGITIZE_ABSOLUTE : TMU_DIGITIZE_RELATIVE);
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        Edgeres = TMU.GetStartEdge(pins);
        Digres = TMU.GetDigitizeMode(pins);
        sampleres = TMU.GetMeasureSamples(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        CHECK_EQUAL(Edgeres, TMUEdgeTypeM1D(numpins, idx%2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(Digres, TMUDigitizeModeM1D(numpins, idx%3 ? TMU_DIGITIZE_ABSOLUTE : TMU_DIGITIZE_RELATIVE));
        CHECK_EQUAL(sampleres, UnsignedM1D(numpins, SamplesArray[idx] ));

    }
    
    printf("end   MeasureDigitize\n");

}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MeasureDutyCycle

TEST (MeasureDutyCycle)
{
    printf("===============================================================\n");
    printf("begin MeasureDutyCycle\n");

    PinML pins("P08");
    PinML tpins("P09");
    int numpins = pins.GetNumPins();

    double ExpFreqArray[] = { 5e+6, 25e+6, 35e+6, 45e+6, 55e+6, 80e+6 };
    unsigned PrescalerArray[] = { 1, 1, 1, 1, 1, 1 };
    bool MuxedArray[] = { false, true, true, true, true, true };
    unsigned SamplesArray[] = { 1, 10, 100, 1000, 10000, 100000 };

    int numvals = 6;
    TMUMuxModeM1D mmres(numpins, TMU_DUAL_MUXED);  // Non muxed will be first result read
    UnsignedM1D preres(numpins, 5);
    TMUEdgeTypeM1D Edgeres(numpins, TMU_RISING_EDGE);
    UnsignedM1D sampleres(numpins, 0);
    TMUStatusM1D  tmuStatus;

    TMU.Initialize(pins);
    TMU.SetTrigger(pins, tpins, UTL::TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);

    // Just the Expected Frequency
    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.SetDutyCycleMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]));
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        TMU.ReadStatus(pins,  tmuStatus, (TMUStatusM) UTL_VOID);
        TMU.ReadStatus(pins,  tmuStatus, TMU_STATUS_IDLE);
        CHECK_EQUAL(TMU_STATUS_IDLE, tmuStatus);
    }

    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.SetDutyCycleMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]), idx % 2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE, UnsignedM1D(numpins, SamplesArray[idx]));
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        Edgeres = TMU.GetStartEdge(pins);
        sampleres = TMU.GetMeasureSamples(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        CHECK_EQUAL(Edgeres, TMUEdgeTypeM1D(numpins, idx%2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(sampleres, UnsignedM1D(numpins, SamplesArray[idx] ));
    }
    printf("end   MeasureDutyCycle\n");
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MeasureFrequency

TEST (MeasureFrequency)
{
    printf("===============================================================\n");
    printf("begin MeasureFrequency\n");

    PinML pins("P08");
    PinML tpins("P09");
    int numpins = pins.GetNumPins();

    double ExpFreqArray[] = { 5e+6, 25e+6, 35e+6, 45e+6, 55e+6, 80e+6 };
    unsigned PrescalerArray[] = { 1, 1, 1, 1, 1, 1 };
    bool MuxedArray[] = { false, true, true, true, true, true };
    unsigned SamplesArray[] = { 1, 10, 100, 1000, 10000, 100000 };

    int numvals = 6;
    TMUMuxModeM1D mmres(numpins, TMU_DUAL_MUXED);  // Non muxed will be first result read
    UnsignedM1D preres(numpins, 5);
    TMUEdgeTypeM1D Edgeres(numpins, TMU_RISING_EDGE);
    UnsignedM1D sampleres(numpins, 0);
    
    TMU.Initialize(pins);
    TMU.SetTrigger(pins, tpins, UTL::TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);

    // Just the Expected Frequency
    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.SetFrequencyMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]));
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
    }

    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.SetFrequencyMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]), idx % 2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE, UnsignedM1D(numpins, SamplesArray[idx]));
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        Edgeres = TMU.GetStartEdge(pins);
        sampleres = TMU.GetMeasureSamples(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        CHECK_EQUAL(Edgeres, TMUEdgeTypeM1D(numpins, idx%2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(sampleres, UnsignedM1D(numpins, SamplesArray[idx] ));
    }
    printf("end   MeasureFrequency\n");
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MeasurePeriod

TEST (MeasurePeriod)
{

    printf("===============================================================\n");
    printf("begin MeasurePeriod\n");
    PinML pins("P08");
    int numpins = pins.GetNumPins();

    //------------------------------------------------------------
    //  PERIOD
    //------------------------------------------------------------
    double ExpFreqArray[] = { 5e+6, 25e+6, 35e+6, 45e+6, 55e+6, 80e+6 };
    unsigned PrescalerArray[] = { 1, 1, 2, 4, 8, 16 };
    bool MuxedArray[] = { false, true, true, true, true, true };
    unsigned SamplesArray[] = { 1, 10, 100, 1000, 10000, 100000 };

    int numvals = 6;
    TMUMuxModeM1D mmres(numpins, TMU_DUAL_MUXED);  // Non muxed will be first result read
    UnsignedM1D preres(numpins, 5);
    TMUEdgeTypeM1D Edgeres(numpins, TMU_RISING_EDGE);
    UnsignedM1D sampleres(numpins, 0);

    TMU.Initialize(pins);

    // Just the Expected Period
    for (int idx = 0; idx < numvals; idx++)
    {

        TMU.SetPeriodMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]));
        TMU.SetPrescaler(pins, PrescalerArray[idx]);
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
    }

    for (int idx = 0; idx < numvals; idx++)
    {
        TMU.SetPrescaler(pins, PrescalerArray[idx]);
        TMU.SetPeriodMeasure(pins, FloatM1D(numpins, ExpFreqArray[idx]), idx % 2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE, UnsignedM1D(numpins, SamplesArray[idx]));
        mmres = TMU.GetMuxMode(pins);
        preres = TMU.GetPrescaler(pins);
        Edgeres = TMU.GetStartEdge(pins);
        sampleres = TMU.GetMeasureSamples(pins);

        CHECK_EQUAL(mmres, TMUMuxModeM1D(numpins, MuxedArray[idx] ? TMU_DUAL_MUXED : TMU_NON_MUXED));
        CHECK_EQUAL(preres, UnsignedM1D(numpins, PrescalerArray[idx] ));
        CHECK_EQUAL(Edgeres, TMUEdgeTypeM1D(numpins, idx%2 ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(sampleres, UnsignedM1D(numpins, SamplesArray[idx] ));

    }
    printf("end   MeasurePeriod\n");
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TEST_MeasureDelay

TEST (MeasureDelay)
{

    printf("===============================================================\n");
    printf("begin MeasureDelay\n");
    PinML pins("P08");
    PinML rpins("P09");

    int numpins = pins.GetNumPins();

    TMUComparatorM1D startc(numpins, TMU_CMP_HIGH);
    TMUEdgeTypeM1D starte(numpins, TMU_RISING_EDGE);
    TMUComparatorM1D stopc(numpins, TMU_CMP_HIGH);
    TMUEdgeTypeM1D stope(numpins, TMU_RISING_EDGE);
    TMUDelayDirectionM1D dlydir(numpins, TMU_DELAY_INPUT_TO_OUTPUT);
    UnsignedM1D sampleres(numpins, 0);

    TMU.Initialize(pins);

    // Just the minimum args
    for (int idx = 0; idx < 16; idx++)
    {

        TMU.SetDelayMeasure(pins, rpins,
                            (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW,
                            (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW);

        startc = TMU.GetStartComparator(pins);
        starte = TMU.GetStartEdge(pins);
        stopc = TMU.GetStopComparator(pins);
        stope = TMU.GetStopEdge(pins);
        PinML refpins = TMU.GetMeasureRefPins();

        CHECK_EQUAL(starte, TMUEdgeTypeM1D(numpins, (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(startc, TMUComparatorM1D(numpins, (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW));
        CHECK_EQUAL(stope, TMUEdgeTypeM1D(numpins, (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(stopc, TMUComparatorM1D(numpins, (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW));
        CHECK_EQUAL(rpins, refpins);
    }

    // Add direction
    for (int idx = 0; idx < 64; idx++)
    {
        TMU.SetDelayMeasure(pins, rpins,
                            (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW,
                            (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW,
                            TMUDelayDirectionS(TMU_DELAY_DIRECTION(idx & 0x30) >> 4));

        startc = TMU.GetStartComparator(pins);
        starte = TMU.GetStartEdge(pins);
        stopc = TMU.GetStopComparator(pins);
        stope = TMU.GetStopEdge(pins);
//         dlydir = TMU.GetDelayDirection(pins);

        CHECK_EQUAL(starte, TMUEdgeTypeM1D(numpins, (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(startc, TMUComparatorM1D(numpins, (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW));
        CHECK_EQUAL(stope, TMUEdgeTypeM1D(numpins, (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(stopc, TMUComparatorM1D(numpins, (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW));
//         CHECK_EQUAL (dlydir, TMUDelayDirectionsM1D(numpins, (TMU_DELAY_DIRECTION(idx & 0x30) >> 4)));
    }

    // Add Samples
    for (int idx = 0; idx < 64; idx++)
    {
        TMU.SetDelayMeasure(pins, rpins,
                            (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW,
                            (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE,
                            (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW,
                            TMUDelayDirectionS(TMU_DELAY_DIRECTION(idx & 0x30) >> 4),
                            idx * 1000);

        startc = TMU.GetStartComparator(pins);
        starte = TMU.GetStartEdge(pins);
        stopc = TMU.GetStopComparator(pins);
        stope = TMU.GetStopEdge(pins);
//         dlydir = TMU.GetDelayDirection(pins);
        sampleres = TMU.GetMeasureSamples(pins);

        CHECK_EQUAL(starte, TMUEdgeTypeM1D(numpins, (idx & 0x01) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(startc, TMUComparatorM1D(numpins, (idx & 0x02) ? TMU_CMP_HIGH : TMU_CMP_LOW));
        CHECK_EQUAL(stope, TMUEdgeTypeM1D(numpins, (idx & 0x04) ? TMU_RISING_EDGE : TMU_FALLING_EDGE));
        CHECK_EQUAL(stopc, TMUComparatorM1D(numpins, (idx & 0x08) ? TMU_CMP_HIGH : TMU_CMP_LOW));
//         CHECK_EQUAL (dlydir, TMUDelayDirectionsM1D(numpins, (TMU_DELAY_DIRECTION(idx & 0x30) >> 4)));
        CHECK_EQUAL(sampleres, UnsignedM1D(numpins, (idx * 1000) ));
    }
    printf("end   MeasureDelay\n");
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
#if TEST_Miscellaneous

TEST( Miscellaneous )
{
    printf("===============================================================\n");
    printf("begin Miscellaneous\n");
    ////////////////////////////////////////////////////////////////////////////
    PinML pins("P08");
    int numPins = pins.GetNumPins();

    // TMU.SetTimeout, TMU.GetTimeout
    {
        FloatS fsres(0.0), fschk(2.0);

        fschk = 2.0;
        TMU.SetTimeout(2.0);
        fsres = TMU.GetTimeout();
        CHECK_CLOSE( fschk, fsres, 1e-10);

        fschk = 1.5;
        TMU.SetTimeout(1.5);
        fsres = TMU.GetTimeout();
        CHECK_CLOSE( fschk, fsres, 1e-10);
    }

    ////////////////////////////////////////////////////////////////////////////
    // TMU.SetInvalidMeasureValue, TMU.GetInvalidMeasureValue
    {
        FloatM1D fmres(numPins, 0.0), fmchk(numPins, 0.0);

        for (int i = 0; i < numPins; i++)
        {
            FloatM tmp(1.2 + (i * 0.1));
            fmchk.SetValue(i, tmp);
        }

        TMU.SetInvalidMeasureValue(pins, fmchk);

        fmres = TMU.GetInvalidMeasureValue(pins);
        CHECK_CLOSE(fmchk, fmres, 1e-10);
    }

    ////////////////////////////////////////////////////////////////////////////
    // SetPrescaler
    {
        TMU.SetPrescaler(pins, 1);
        CHECK_EQUAL(1, TMU.GetPrescaler(pins));
        TMU.SetPrescaler(pins, 2);
        CHECK_EQUAL(2, TMU.GetPrescaler(pins));
        TMU.SetPrescaler(pins, 4);
        CHECK_EQUAL(4, TMU.GetPrescaler(pins));
        TMU.SetPrescaler(pins, 8);
        CHECK_EQUAL(8, TMU.GetPrescaler(pins));
        TMU.SetPrescaler(pins, 16);
        CHECK_EQUAL(16, TMU.GetPrescaler(pins));
    }


    ////////////////////////////////////////////////////////////////////////////
    // TMU.ReadMeasureStats();
    {
        FloatM2D results(numPins, 0);
        uint32_t numSamples = 16;
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN);
        TMU.MeasureRiseTime(pins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);
        TMUStatStruct stats;
        TMUStatStruct simVal;
        simVal.Resize(pins.GetNumPins());
        simVal.Max = UTL_VOID;
        simVal.Min = UTL_VOID;
        simVal.EventCount = UTL_VOID;
        simVal.StandDev = UTL_VOID;
        TMU.ReadMeasureStats(pins, stats, simVal);
    }



    printf("end   Miscellaneous\n");
    printf("===============================================================\n");
}
#endif



////////////////////////////////////////////////////////////////////////////////
//
#if TEST_GDT
TEST(GDT)
{
    printf("===============================================================\n");
    printf("begin GDT\n");
    printf("end   GDT\n");
    printf("===============================================================\n");
}
#endif


