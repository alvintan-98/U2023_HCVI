#include <sys/utsname.h>

#include <vector>
#include <limits>
#include <tuple>
#include <string.h>
#include <string>
#include <algorithm>

#include "Unison.h"
#include "unit_test/LtxUtso.h"
#include "unit_test/UnitTestDebug.h"
#include "dev/UTLViSupport.h"

using namespace LTXC;
using namespace UT_DEBUG;
using namespace UTL;
using namespace std;


////////////////////////////////////////////////////////////////////
//

#define DOUT_1(v1) \
            do \
            { \
                dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << (v1) << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) << endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) << endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) << endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) << endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) <<", "<< #v6 <<" = "<< (v6) << endl; \
            } while (0)

#define DOUT_7(v1,v2,v3,v4,v5,v6,v7) \
            do \
            { \
               dout<< __FILE__<<" "<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) <<", "<< #v6 <<" = "<< (v6) <<", "<< #v7 <<" = "<< (v7) << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, _7,  N, ...) N

#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_7,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)

#define DTRACE() if (1) cout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl

///////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, bool expected, BoolM1D (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

///////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, FloatM1D (*fn)(const PinML&))
{
    return dump(pins, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(PinML pins, EnumM1D<T> (*fn)(const PinML&))
{
    dump(pins, fn(pins));
}

///////////////////////////////////////////////////////////////////////////////
//
void SetViState(const PinML &pins, VI_GATE_STATE gate, VI_CONNECT_PATH path, VI_CONNECT_MODE mode, VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMax, double clampMin)
{
    VI.Initialize(pins);
    VI.Connect(pins, path, mode);
    VI.Gate(pins, gate);
    VI.Force(pins, forceType, forceValue, forceRange, clampMax, clampMin);
    //TIME.Wait(0.0);    // flush the system queue delay
}

///////////////////////////////////////////////////////////////////////////////
//
typedef tuple<int, VI_GATE_STATE, VI_CONNECT_PATH, VI_CONNECT_MODE, VI_FORCE_TYPE, double, double, double, double> VIState;
typedef vector<VIState> VIStates;

void SetViState(PinML &pins, VIState viState)
{
    SetViState(pins, get<1>(viState), get<2>(viState), get<3>(viState), get<4>(viState), get<5>(viState), get<6>(viState), get<7>(viState), get<8>(viState));
}

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

        cout << endl;
        printf("Load Board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);
        if (isTester())
        {
            if (boolVar("LoadBoardCheck", false)) CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) + UT_LoadBoard(974, 1505, 0, 100)));  // Osprey. CCTest
        }
    }

    loopNo++;
}

///////////////////////////////////////////////////////////////////////////////
// HDVI Jig Resistors
// +--------------+--------------------------+              
// |  Channel(s)  |  Resistor                |
// +--------------+--------------------------+
// |  0-1         |  1 M _Ohms               |
// |  2-3         |  1 M _Ohms, 0.1 uF       |
// |  4-7         |  40 _Ohms                |
// |  8-11        |  392 _Ohms               |
// |  12-15       |  3920 _Ohms              |
// |  16-19       |  8 _Ohms (ganged by 2)   |
// |  20-23       |  8 _Ohms (ganged by 2)   |
// |  24-31       |  4 _Ohms (ganged by 4)   |
// |  32-39       |  4 _Ohms (ganged by 4)   |
// |  40-55       |  2 _Ohms (ganged by 8)   |
// |  56-71       |  2 _Ohms (ganged by 8)   |
// +--------------+--------------------------+


static vector<double> hdviJigLoads =
{
    1.00_MOhm, 1.00_MOhm, 1.00_MOhm, 1.00_MOhm, 40.00_Ohm, 40.00_Ohm, 40.00_Ohm, 40.00_Ohm,  //0
    392.0_Ohm, 392.0_Ohm, 392.0_Ohm, 392.0_Ohm, 3.92_KOhm, 3.92_KOhm, 3.92_KOhm, 3.92_KOhm,  //8
    8.000_Ohm, 8.000_Ohm, 8.000_Ohm, 8.000_Ohm, 8.000_Ohm, 8.000_Ohm, 8.000_Ohm, 8.000_Ohm,  //16
    4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm,  //24
    4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm, 4.000_Ohm,  //32
    2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm,  //40
    2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm,  //48
    2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm,  //56
    2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm, 2.000_Ohm,  //64
};

///////////////////////////////////////////////////////////////////////////////
//
FloatM1D getResistiveLoad(const PinML &pinML)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pinIter;

    FloatM1D loads(pins.GetNumPins(), NAN);
    utl_IRWFloatM1DIter loadIter(loads, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int channel = pinIter->GetBoardChannel();
        if (channel >= 126) channel = (channel - 126) * 8;
        else if (channel >= 108) channel = (channel - 108) * 4;
        else if (channel >= 72) channel = (channel - 72) * 2;
        *loadIter = hdviJigLoads[channel];
    }
    return loads;
}

///////////////////////////////////////////////////////////////////////////////
//
void setResistiveLoad(const PinML &pinML, const FloatM1D &loads)
{
    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    utl_IPinMLIter pinIter;

    utl_IRFloatM1DIter loadIter(loads, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
        int channel = pinIter->GetBoardChannel();
        if (channel >= 126) channel = (channel - 126) * 8;
        else if (channel >= 108) channel = (channel - 108) * 4;
        else if (channel >= 72) channel = (channel - 72) * 2;
        hdviJigLoads[channel] = *loadIter;
    }
}

///////////////////////////////////////////////////////////////////////////////
// Sets I measure range by using VI.SetMeasureIRange  
FloatM1D SetupForMeasureAndMeasureVariant1(int line, PinML pins, double current, double range)
{
    ostringstream s;
    s << __FILE__ << ":" << line << ": info: Testing VI.SetMeasureIRange(..., Measure I Range = " << setw(6) << range << ")";
    dout << s.str() << endl;
    VI.Force(pins, VI_FORCE_V, getResistiveLoad(pins) * current, getResistiveLoad(pins) * current, FloatM1D(pins.GetNumPins(), current), FloatM1D(pins.GetNumPins(), -current));
    VI.SetMeasureIRange(pins, range);
    VI.SetSamplesAverageCount(pins, UnsignedM1D(pins.GetNumPins(), 100));
    VI.SetMeasureSamples(pins, UnsignedM1D(pins.GetNumPins(), 10));
    TIME.Wait(0.01);
    FloatM1D measure(pins.GetNumPins(), NAN);
    VI.MeasureIAverage(pins, measure, current);
    
    return measure;
}

////////////////////////////////////////////////////////////////////////////////
// Sets I measure range by using VI.StartMeasure
FloatM1D SetupForMeasureAndMeasureVariant2(int line, PinML pins, double current, double range)
{
    ostringstream s;
    s << __FILE__ << ":" << line << ": info: Testing VI.StartMeasure(..., Measure I Range = " << setw(6) << range << ")";
    dout << s.str() << endl;
    VI.Force(pins, VI_FORCE_V, getResistiveLoad(pins) * current, getResistiveLoad(pins) * current, FloatM1D(pins.GetNumPins(), current * 1.2), FloatM1D(pins.GetNumPins(), -current * 1.2));
    VI.ClearMeasurements(pins);
    TIME.Wait(0.10);
    FloatM1D measure(pins.GetNumPins(), NAN);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, range, 100, 0, 10);
    VI.ReadMeasureAverage(pins, measure, current);
    
    return measure;
}

////////////////////////////////////////////////////////////////////////////////
// Sets I measure range by using DCTEST.Setup
FloatM1D SetupForMeasureAndMeasureVariant3(int line, PinML pins, double current, double range)
{
    ostringstream s;
    s << __FILE__ << ":" << line << ": info: Testing DCTEST.Setup(..., Measure I Range = " << setw(6) << range << ")";
    dout << s.str() << endl;
    FloatM1D measure(pins.GetNumPins(), NAN);

    DCTEST.Setup(pins, VI_FORCE_V, getResistiveLoad(pins) * current, getResistiveLoad(pins) * current, VI_MEASURE_I, FloatM1D(pins.GetNumPins(), range), FloatM1D(pins.GetNumPins(), current * 1.2), FloatM1D(pins.GetNumPins(), -current * 1.2));
    DCTEST.Measure(pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 0.01, 0, 100, measure, current);

    return measure;
}

////////////////////////////////////////////////////////////////////////////////
// Sets I measure range by using DCTEST.Measure
FloatM1D SetupForMeasureAndMeasureVariant4(int line, PinML pins, double current, double range)
{
    ostringstream s;
    s << __FILE__ << ":" << line << ": info: Testing DCTEST.Measure(..., Measure I Range = " << setw(6) << range << ")";
    dout << s.str() << endl;
    FloatM1D measure(pins.GetNumPins(), NAN);
    double voltage = (double) (getResistiveLoad(pins)[0][SITE_1]) * current;
    DCTEST.Measure(pins, VI_FORCE_V, voltage, voltage, current * 1.2, -current * 1.2, VI_MEASURE_I, range, 100, 0.01, VI_NO_CONNECT, measure, FloatM(current));

    return measure;
}

////////////////////////////////////////////////////////////////////////////////
//
static vector<FloatM1D (*)(int, PinML, double, double)> SetupForMeasureAndMeasureVariants
{
    SetupForMeasureAndMeasureVariant1,  // Sets I measure range by using VI.SetMeasureIRange
    SetupForMeasureAndMeasureVariant2,  // Sets I measure range by using VI.StartMeasure
    SetupForMeasureAndMeasureVariant3,  // Sets I measure range by using DCTEST.Setup
    SetupForMeasureAndMeasureVariant4   // Sets I measure range by using DCTEST.Measure
};

///////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ResisterCheckTest)
{
    PrintTestName();

    PinML p1, p2, p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8"), p9("p9"), p10("p10"), p11("p11"), p12("p12"), p13("p13"), p14("p14");
    PinML pg1 = p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8;
    PinML pg2 = p9 + p10;
    PinML pg4 = p11 + p12;
    PinML pg8 = p13 + p14;
    PinML pins = pg1 + pg2 + pg4 + pg8;

    PinML pg_1_MOhm = p1 + p2;
    PinML pg_40_Ohm = p3 + p4;
    PinML pg_392_Ohm = p5 + p6;
    PinML pg_3920_Ohm = p7 + p8;
    PinML pg_8_Ohm = p9 + p10;
    PinML pg_4_Ohm = p11 + p12;
    PinML pg_2_Ohm = p13 + p14;
    
    VI.Initialize(pins);

    SetViState(pg_1_MOhm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 5_V, 5_V, 5_V/1_MOhm*2, 0.0));
    SetViState(pg_40_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 5_V, 5_V, 5_V/40_Ohm*2, 0.0));
    SetViState(pg_392_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 5_V, 5_V, 5_V/392_Ohm*2, 0.0));
    SetViState(pg_3920_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 5_V, 5_V, 5_V/3920_Ohm*2, 0.0));
    SetViState(pg_8_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1_V, 1_V, 1_V/8_Ohm*2, 0.0));
    SetViState(pg_4_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1_V, 1_V, 1_V/4_Ohm*2, 0.0));
    SetViState(pg_2_Ohm, make_tuple(__LINE__, VI_GATE_ON, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1_V, 1_V, 1_V/2_Ohm*2, 0.0));

//    DUMP(pins, VI.GetGateState);
//    DUMP(pins, VI.GetConnectMode);
//    DUMP(pins, VI.GetConnectPath);
//    DUMP(pins, VI.GetForceType);
//    DUMP(pins, VI.GetForceV);
//    DUMP(pins, VI.GetForceVRange);
//    DUMP(pins, VI.GetClampImax);
//    DUMP(pins, VI.GetClampImin);

    FloatM1D current(pins.GetNumPins(), NAN);
    VI.SetInvalidMeasureValue (pins, NAN);
    VI.SetMeasureIRange(pins, VI.GetForceV(pins)/getResistiveLoad(pins)*2);
    VI.SetSamplesAverageCount(pins, UnsignedM1D(pins.GetNumPins(),100));
    VI.SetMeasureSamples(pins, UnsignedM1D(pins.GetNumPins(),10));

    TIME.Wait(0.01);
    VI.MeasureIAverage(pins, current, VI.GetForceV(pins)/getResistiveLoad(pins));
    VERBOSE_CHECK_CLOSE(pins, getResistiveLoad(pins), VI.GetForceV(pins)/current, getResistiveLoad(pins)*0.2);
    if (boolVar("ResisterCalibartionEnable", 0))
    {
        setResistiveLoad(pins,VI.GetForceV(pins)/current);
        VI.MeasureIAverage(pins, current, VI.GetForceV(pins)/getResistiveLoad(pins));
        VERBOSE_CHECK_CLOSE(pins, getResistiveLoad(pins), VI.GetForceV(pins)/current, getResistiveLoad(pins)*0.2);
    }

}
#endif
#if 1
///////////////////////////////////////////////////////////////////////////////
// From SPR190466_POR_Approval_12212023.pdf, attached to SPR190466  
// 1. Correct HDVI ganged behavior with VI.EnableDynamicGanging(Pins) 
// Measure current ranges with VI.EnableDynamicGanging(Pins)
// 
// +-------------------------------------------------------------------------------------------------------------------------------+
// | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | HW             SW           |  HW              SW            | HW              SW           | HW              SW              |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | +/- 15.625uA | +/- 15.625uA |  +/- 15.625uA  | +/- 15.625uA  | +/- 15.625uA  | +/- 15.625uA | +/- 15.625uA  | +/- 15.625uA    |
// | +/- 125uA    | +/- 125uA    |  +/- 125uA     | +/- 125uA     | +/- 125uA     | +/- 125uA    | +/- 125uA     | +/- 125uA       |
// | +/- 1mA      | +/- 1mA      |  +/- 1mA       | +/- 1mA       | +/- 1mA       | +/- 1mA      | +/- 1mA       | +/- 1mA         |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
// | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
// | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
// +-------------------------------------------------------------------------------------------------------------------------------+

TEST(EnableDynamicGangingTest)
{
    PrintTestName();

    PinML p1, p2, p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8"), p9("p9"), p10("p10"), p11("p11"), p12("p12"), p13("p13"), p14("p14");

    PinML pg_1_MOhm = p1 + p2;
    PinML pg_40_Ohm = p3 + p4;
    PinML pg_392_Ohm = p5 + p6;
    PinML pg_3920_Ohm = p7 + p8;
    PinML pg_8_Ohm = p9 + p10;
    PinML pg_4_Ohm = p11 + p12;
    PinML pg_2_Ohm = p13 + p14;

    PinML pg1 = pg_40_Ohm;  // ganged by 1 (N = 1)
    PinML pg2 = pg_8_Ohm;   // ganged by 2 (N = 2)
    PinML pg4 = pg_4_Ohm;   // ganged by 4 (N = 4)
    PinML pg8 = pg_2_Ohm;   // ganged by 8 (N = 8) 
    PinML all = pg1 + pg2 + pg4 + pg8;

    ///////////////////////////////////////////////////////////////////////////
    // Initialize, connect, and set dynamic ganging mode.
    VI.Initialize(all);
    VI.Connect(all, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(all, VI_GATE_ON);
    VI.SetInvalidMeasureValue (all, NAN);
    VI.EnableDynamicGanging(all);

    VERBOSE_CHECK_EQUAL(all, true, VI.GetDynamicGangingEnable);

    ///////////////////////////////////////////////////////////////////////////
    // Upper Ranges Tests (Lower ranges cannot be tested with HDVI Jig 
    for (auto SetupForMeasureAndMeasure: SetupForMeasureAndMeasureVariants)
    {
        // +=============================+--------------------------------+------------------------------+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +=============================+--------------------------------+------------------------------+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +=============================+--------------------------------+------------------------------+---------------------------------+

        if (1)  
        {
            PinML pins = pg1;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 0.80_mA);   
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 20.00_mA, 4.00_mA), 1.60_mA);
            VERBOSE_CHECK_CLOSE(pins, 8.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 150.0_mA, 80.0_mA), 32.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 128.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 160.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 160.0_mA, 160.0_mA), 32.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 256.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+================================+------------------------------+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+================================+------------------------------+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+================================+------------------------------+---------------------------------+

        if (1)
        {
            PinML pins = pg2;  ///pg_8_Ohm = p9 + p10;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 0.80_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 40_mA, 4.00_mA), VI.GetMeasureIRange(pins)*0.25);
            VERBOSE_CHECK_CLOSE(pins, 16.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 400.0_mA, 80.0_mA),VI.GetMeasureIRange(pins)*0.25);
            VERBOSE_CHECK_CLOSE(pins, 256.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 400.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 400.0_mA, 400.0_mA), 80.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 512.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+--------------------------------+==============================+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+--------------------------------+==============================+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+--------------------------------+==============================+---------------------------------+

        if (1)
        {
            PinML pins = pg4;  ///pg_4_Ohm = p11 + p12;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 2.00_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 40.0_mA, 4.00_mA), 5.50_mA);
            VERBOSE_CHECK_CLOSE(pins, 32.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 700.0_mA, 80.0_mA), 80.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 512.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 800.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 800.0_mA, 800.0_mA), 160.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 1024.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+--------------------------------+------------------------------+=================================+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+--------------------------------+------------------------------+=================================+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+--------------------------------+------------------------------+=================================+

        if (1)
        {
            PinML pins = pg8;  //pg_2_Ohm = p13 + p14;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 2.50_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 200.0_mA, 4.00_mA), 10.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 64.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 1200.0_mA, 80.0_mA), 200.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 1024.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 1200.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 1200.0_mA, 1200.0_mA), 240.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 2048.0_mA, VI.GetMeasureIRange, 1_nA);
        }
    }
    VERBOSE_CHECK_EQUAL(all, true, VI.GetDynamicGangingEnable);

    ///////////////////////////////////////////////////////////////////////////
    // Disconnect and initialize
    VI.ForceV(all, 0);
    VI.Gate(all, VI_GATE_OFF_LOZ);
    VI.Disconnect(all);
    VI.Initialize(all);
}
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////
// From SPR190466_POR_Approval_12212023.pdf, attached to SPR190466
// 1. Correct HDVI ganged behavior with VI.EnableDynamicGanging(Pins)
// Measure current ranges with VI.EnableDynamicGanging(Pins)
// 
// +-------------------------------------------------------------------------------------------------------------------------------+
// | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | HW             SW           |  HW              SW            | HW              SW           | HW              SW              |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | +/- 15.625uA | +/- 15.625uA |                                |                              |                                 |
// | +/- 125uA    | +/- 125uA    |                                |                              |                                 |
// | +/- 1mA      | +/- 1mA      |                                |                              |                                 |
// +-------------------------------------------------------------------------------------------------------------------------------+
// | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
// | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
// | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
// +-------------------------------------------------------------------------------------------------------------------------------+

TEST(DisableDynamicGangingTest)
{
    PrintTestName();
    
    PinML p1, p2, p3("p3"), p4("p4"), p5("p5"), p6("p6"), p7("p7"), p8("p8"), p9("p9"), p10("p10"), p11("p11"), p12("p12"), p13("p13"), p14("p14");

    PinML pg_1_MOhm = p1 + p2;
    PinML pg_40_Ohm = p3 + p4;
    PinML pg_392_Ohm = p5 + p6;
    PinML pg_3920_Ohm = p7 + p8;
    PinML pg_8_Ohm = p9 + p10;
    PinML pg_4_Ohm = p11 + p12;
    PinML pg_2_Ohm = p13 + p14;
    
    PinML pg1 = pg_40_Ohm;  // ganged by 1
    PinML pg2 = pg_8_Ohm;   // ganged by 2
    PinML pg4 = pg_4_Ohm;   // ganged by 4 
    PinML pg8 = pg_2_Ohm;   // ganged by 8
    
    PinML all = pg1 + pg2 + pg4 + pg8;

    ///////////////////////////////////////////////////////////////////////////
    // Initialize, connect, and set dynamic ganging mode.
    VI.Initialize(all);
    VI.Connect(all, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(all, VI_GATE_ON);
    VI.SetInvalidMeasureValue (all, NAN);
    VI.DisableDynamicGanging(all);

    VERBOSE_CHECK_EQUAL(all, false, VI.GetDynamicGangingEnable);

    ///////////////////////////////////////////////////////////////////////////
    // Upper Ranges Tests (Lower ranges cannot be tested with HDVI Jig
    for (auto SetupForMeasureAndMeasure: SetupForMeasureAndMeasureVariants)
    {
        // +=============================+--------------------------------+------------------------------+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +=============================+--------------------------------+------------------------------+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +=============================+--------------------------------+------------------------------+---------------------------------+

        if (1)
        {
            PinML pins = pg1;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 0.80_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 20.00_mA, 4.00_mA), 1.60_mA);
            VERBOSE_CHECK_CLOSE(pins, 8.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 150.0_mA, 80.0_mA), 32.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 128.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 160.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 160.0_mA, 160.0_mA), 32.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 256.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+================================+------------------------------+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+================================+------------------------------+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+================================+------------------------------+---------------------------------+

        if (1)
        {
            PinML pins = pg2;  ///pg_8_Ohm = p9 + p10;

            VERBOSE_CHECK_CLOSE(pins, 4.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 4.00_mA, 4.00_mA), 0.80_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 40_mA, 4.00_mA), VI.GetMeasureIRange(pins)*0.25);
            VERBOSE_CHECK_CLOSE(pins, 16.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 400.0_mA, 80.0_mA), VI.GetMeasureIRange(pins)*0.25);
            VERBOSE_CHECK_CLOSE(pins, 256.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 400.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 400.0_mA, 400.0_mA), 80.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 512.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+--------------------------------+==============================+---------------------------------+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+--------------------------------+==============================+---------------------------------+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+--------------------------------+==============================+---------------------------------+

        if (1)
        {
            PinML pins = pg4;  ///pg_4_Ohm = p11 + p12;

            VERBOSE_CHECK_CLOSE(pins, 6.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 6.00_mA, 6.00_mA), 1.50_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 40.0_mA, 6.00_mA), 6.00_mA);
            VERBOSE_CHECK_CLOSE(pins, 32.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 700.0_mA, 80.0_mA), 80.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 512.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 800.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 800.0_mA, 800.0_mA), 160.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 1024.0_mA, VI.GetMeasureIRange, 1_nA);
        }

        // +-----------------------------+--------------------------------+------------------------------+=================================+
        // | N = 1                       |  N = 2                         | N = 4                        | N = 8                           |
        // +-----------------------------+--------------------------------+------------------------------+=================================+
        // | +/- 8mA      | +/- 8mA      |  +/- 16mA      | +/- 16mA      | +/- 32mA      | +/- 32mA     | +/- 64mA      | +/- 64mA        |
        // | +/- 128mA    | +/- 128mA    |  +/- 256mA     | +/- 256mA     | +/- 512mA     | +/- 512mA    | +/- 1024mA    | +/- 1024mA (1A) |
        // | +/- 256mA    | +/- 256mA    |  +/- 512mA     | +/- 512mA     | +/- 1024mA )  | +/- 1024mA   | +/- 2048mA    | +/- 2048mA (2A) |
        // +-----------------------------+--------------------------------+------------------------------+=================================+

        if (1)
        {
            PinML pins = pg8;  //pg_2_Ohm = p13 + p14;

            VERBOSE_CHECK_CLOSE(pins, 30.00_mA, SetupForMeasureAndMeasure(__LINE__, pins, 30.00_mA, 30.0_mA), 3.00_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 200.0_mA, 30.0_mA), 10.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 64.00_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 80.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 80.0_mA, 80.0_mA), 16.0_mA);
            VERBOSE_CHECK_CLOSE(pins, VI.GetMeasureIRange(pins)*1.25, SetupForMeasureAndMeasure(__LINE__, pins, 1200.0_mA, 80.0_mA), 200.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 1024.0_mA, VI.GetMeasureIRange, 1_nA);

            VERBOSE_CHECK_CLOSE(pins, 1200.0_mA, SetupForMeasureAndMeasure(__LINE__, pins, 1200.0_mA, 1200.0_mA), 240.0_mA);
            VERBOSE_CHECK_CLOSE(pins, 2048.0_mA, VI.GetMeasureIRange, 1_nA);
        }
    }
    
    VERBOSE_CHECK_EQUAL(all, false, VI.GetDynamicGangingEnable);

    ///////////////////////////////////////////////////////////////////////////
    // disconnect and initialize
    VI.ForceV(all, 0);
    VI.Gate(all, VI_GATE_OFF_LOZ);
    VI.Disconnect(all);
    VI.Initialize(all);
}
#endif
