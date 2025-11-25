//-----------------------------------------------------------------------------
// tmuGx1Lib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the gx1_tmu/tmu driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDigitalSupport.h>


#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include <unit_test/LtxUtso.h>
#include "config/phx_gx1/GX1Globals.h"
#include "tmu/gx1_tmu/gx1_tmu.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;
using namespace std;

////////////////////////////////////////////////////////////////////////////////
#define USE_TMU_CONNECT 1

////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

void hint(const char* file, int line, const char* func, const char* msg)
{
    stringstream s;
    s << file << ":" << line << ": " << "Expect error : " << "\"" << msg << "\"";
    UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, s.str().c_str());
///    UTL_ReportError(UTL_ERR_GENERIC_WARNING, s.str().c_str());
}

#define HINT(msg) if (BoolS("Hints")) hint(__FILE__,__LINE__,className(__PRETTY_FUNCTION__).c_str(),msg)

////////////////////////////////////////////////////////////////////////////////
std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

//------------------------------------------------------------------------------
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
bool isOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//------------------------------------------------------------------------------
bool isSim()
{
    static bool val = LTXC::Core::TesterBusIf().isSimMode();
    return val;
}

//------------------------------------------------------------------------------
bool isEUT()
{
    static bool val = SYS.GetProgramFileName().Length() == 0;
    return val;
}

////////////////////////////////////////////////////////////////////////////////
void Breakpoint(const char* file, int line, const char* func, const char* label)
{
    char msg[512];
    char name[512];

    snprintf(name, 512, "%s", label);
    snprintf(msg, 512, "Breakpoint \"%s\" at %s:%i", label, func, line);

    if (RunTime.BreakpointActive(name))
    {
        RunTime.Breakpoint(name, msg);
    }

    snprintf(name, 512, "%s:%s:%i", label, func, line);
    if (RunTime.BreakpointActive(name))
    {
        RunTime.Breakpoint(name, msg);
    }
}

//------------------------------------------------------------------------------
void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

//------------------------------------------------------------------------------
#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name))

////////////////////////////////////////////////////////////////////////////////

class EntryExitMessage
{
#if 0 //1 - make only sense if running from eclipse. It affects way of how eclipse is coloring messages.
#define COLON ":"
#else
#define COLON ""
#endif

public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << COLON <<" begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << COLON <<" skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << COLON <<" end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
struct OPTION: public map<uint32_t, uint32_t>
{
    enum
    {
        Hints,
        Verbose,
        Negative,
        Positive,
        NotImplemented,
        NotSupported,
    };

    bool isSet(uint32_t option)
    {
        return get(option);
    }
    bool isReset(uint32_t option)
    {
        return !get(option);
    }
    uint32_t get(uint32_t option)
    {
        return operator[](option);
    }
    uint32_t set(uint32_t option, uint32_t val = 1)
    {
        return operator[](option) = val;
    }
    uint32_t reset(uint32_t option)
    {
        return operator[](option) = 0;
    }
}static option;


namespace
{
static double patternFrequency = 100e+3;
}

////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    char* str = NULL;

    option.set(OPTION::Verbose, IntS("Verbose"));
    option.set(OPTION::Hints, BoolS("Hints"));
    option.set(OPTION::Negative, BoolS("Negative"));
    option.set(OPTION::Positive, BoolS("Positive"));
    option.set(OPTION::NotImplemented, BoolS("NotImplemented"));
    option.set(OPTION::NotSupported, BoolS("NotSupported"));

    str = getenv("LTX_UT_ERROR_HANDLER");
    if (str && strcmp(str, "Learn") == 0)
    {
        printf("Learn On\n");
        option.set(OPTION::Hints);
    }

//    system("echo LTX_UT_ERROR_HANDLER=$LTX_UT_ERROR_HANDLER");

    str = getenv("VERBOSE");
    if (str) option.set(OPTION::Verbose, strtol(str, &str, 10));

    if (option.isSet(OPTION::Verbose))
    {
        cout << "========================= Info =================================" << endl;

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
        cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
        cout << endl;

        printf("Hints                    = %s\n", option.isSet(OPTION::Hints) ? "On" : "Off");
        printf("Verbose                  = %d\n", option.get(OPTION::Verbose));

        printf("Negative Tests           = %s\n", option.isSet(OPTION::Negative) ? " On" : "Off");
        printf("Positive Tests           = %s\n", option.isSet(OPTION::Positive) ? "On" : "Off");
        printf("Not Implemented          = %s\n", option.isSet(OPTION::NotImplemented) ? "On" : "Off");
        printf("Not Supported            = %s\n", option.isSet(OPTION::NotSupported) ? "On" : "Off");
    }
}

////////////////////////////////////////////////////////////////////////////////
// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        char const pinnameGX[] = "pinGroup1";
        char const IU_NAME_GX[] = "GX1";
        char const drivername[] = "gx1_tmu";

        int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("GX1");
        UTL_AddValidationTypes("pinGroup1", &hwType, 1);
        UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("gx1_tmu")->GetPropertyManager()->SetExtendedValidation(true);

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);

        FloatM1D results(pins.GetNumPins(), 0.0);

        TMU.SetTriggerTimeDelay(pins, GX1_MAX_TRIGGER_TIME_DELAY);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Test the default status values
TEST( Defaults )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        PinML pins("pinGroup1");
        CHECK( pins.Valid());

        TMU.Initialize(pins);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);

// Trigger /////////////////////////////////////////////////////////////////////

        CHECK_EQUAL( TMU_TRIGGER_IMMEDIATE, TMU.GetTriggerType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetTriggerEdge( pins ));
        CHECK_EQUAL( GX1_MIN_TRIGGER_TIME_DELAY, TMU.GetTriggerTimeDelay( pins ));
        CHECK_EQUAL( "", TMU.GetTriggerSyncRef( pins ));

// Measure Setup  //////////////////////////////////////////////////////////////

        CHECK_CLOSE( UTL_FAIL_VALUE, TMU.GetInvalidMeasureValue( pins ), 1e-10);
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));
        CHECK_EQUAL( TMU_MEASURE_FREQUENCY, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins ));

// Frequency Measurement By Counting  //////////////////////////////////////////

        CHECK_EQUAL( TMU_TRIGGER_NOW, TMU.GetTriggerMode( pins ));

// Miscellaneous ///////////////////////////////////////////////////////////////

        CHECK_CLOSE( 1.0, TMU.GetTimeout(), 1e-10);
    }
}


////////////////////////////////////////////////////////////////////////////////
TEST( Constraints )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        PinML pins("pinGroup1");
        UnsignedS1D min, max;

// Measure Setup  //////////////////////////////////////////////////////////////

        TMU.GetConstraints(pins, TMU_CONSTR_MEASURE_SAMPLES, max, min);
        CHECK(max == GX1_TMU_MAX_SAMPLES);
        CHECK(min == 1);
    }
}


////////////////////////////////////////////////////////////////////////////////
// Negative test
TEST(NegativeTests)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");

        // run on simulator only
        if (isOnTester())
            return;

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");
        PinML wrongRefPins("Lbus");

// Connection  /////////////////////////////////////////////////////////////////

        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

        double max = 15.0, min = -5;
        HINT("Unsupported API  TMU.SetRange( ... , TMU_MEASURE_VOLTAGE )");
        TMU.SetRange(pins, max, min,  TMU_MEASURE_VOLTAGE);
        BREAKPOINT("OnFail");

        HINT("Unsupported API  TMU.GetRangeMax( ... , TMU_MEASURE_VOLTAGE)");
        TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetRangeMin( ... , TMU_MEASURE_VOLTAGE)");
        TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetFilter( ..., TMU_FILTER_BYPASS, ... )");
        TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1 MHz);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetFilterType( ...);");
        TMU.GetFilterType(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetFilterFrequency( ... );");
        TMU.GetFilterFrequency(pins);
        BREAKPOINT("OnFail");

// Levels //////////////////////////////////////////////////////////////////////

        HINT("Unsupported API TMU.SetVoh( ... );");
        TMU.SetVoh(pins, 2 V, 40 mV);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVoh( ... )");
        TMU.SetVoh(pins, 2 V);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVol( ... )");
        TMU.SetVol(pins, -2 V, 40 mV);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVol( ... );");
        TMU.SetVol(pins, -2 V);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVohVol( ... );");
        TMU.SetVohVol(pins, 2 V, -2 V);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVtrig( ... );");
        TMU.SetVtrig(pins, 2 V, 40 mV);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetVtrig( ... );");
        TMU.SetVtrig(pins, 2 V);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVoh( ... );");
        TMU.GetVoh(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVohHysteresis( ... );");
        TMU.GetVohHysteresis(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVol( ... )");
        TMU.GetVol(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVolHysteresis( ... )");
        TMU.GetVolHysteresis(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVtrig( ... )");
        TMU.GetVtrig(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetVtrigHysteresis( ... )");
        TMU.GetVtrigHysteresis(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetIoh( ... )");
        TMU.SetIoh(pins, 200.0e-9);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetIol( ... )");
        TMU.SetIol(pins, 200.0e-9);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetIohIol( ... )");
        TMU.SetIohIol(pins, 200.0e-9, 200.0e-9);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetIoh( ... )");
        TMU.GetIoh(pins);
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.GetIol( ... )");
        TMU.GetIol(pins);
        BREAKPOINT("OnFail");


        TMUCMPStateM1D cmpState(pins.GetNumPins());
        TMResultM stateRes;

//        HINT("Unsupported API TMU.ReadCompareState( ... )"); Because of simulated value cannot fail it on simulator.
//        TMU.ReadCompareState(pins, TMU_CMP_VOLTAGE, cmpState, TMU_CMP_STATE_LOW);
//        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.TestCompareState( ... )");
        TMU.TestCompareState(pins, TMU_CMP_STATE_LOW, TMU_CMP_VOLTAGE, stateRes);
        BREAKPOINT("OnFail");

// Trigger /////////////////////////////////////////////////////////////////////
        HINT("Value out of range TMU.SetTriggerTimeDelay( ... , 1.28e-06) ");
        TMU.SetTriggerTimeDelay(pins, 1.28e-06);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetTriggerEventDelay( ... , 128)");
        TMU.SetTriggerEventDelay(pins, 128);
        BREAKPOINT("OnFail");

        HINT("Invalid parameter TMU.SetTrigger( ... , TMU_TRIGGER_TYPE = 10,  TMU_EDGE_TYPE =  10)");
        TMU.SetTrigger(pins, refpins, (TMU_TRIGGER_TYPE) 10, (TMU_EDGE_TYPE) 10);
        BREAKPOINT("OnFail");

// Measure Setup ///////////////////////////////////////////////////////////////

        HINT("Value out of range TMU.SetRiseTimeMeasure( ... , Samples = 65)");
        TMU.SetRiseTimeMeasure(pins, 65);
        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetFallTimeMeasure( ..., Samples = 65);");
        TMU.SetFallTimeMeasure(pins, 65);
        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetPulseWidthMeasure( ... , Samples = 0)");
        TMU.SetPulseWidthMeasure(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 0);
//        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Wrong Ref Pins TMU.SetDelayMeasure( ... )");
        TMU.SetDelayMeasure(pins, wrongRefPins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 100);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetDelayMeasure( ... , Samples = 129) // Valid Samples value is from 1 to 128");
        TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 129);
//        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetDigitizeMeasure( ..., Samples = 0 )");
        TMU.SetDigitizeMeasure(pins, 1.0, 0, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE);
//        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetFrequencyMeasure( ..., Samples = 128) // Valid Samples value is from 1 to 127");
        TMU.SetFrequencyMeasure(pins, 1.0, TMU_RISING_EDGE, 128);
        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetPeriodMeasure( ..., Samples = 0)");
        TMU.SetPeriodMeasure(pins, 1.0, TMU_RISING_EDGE, 0);
//        TMU.Start(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetDutyCycleMeasure( ..., Samples = 64) // Valid Samples value is from 1 to 63");
        TMU.SetDutyCycleMeasure(pins, 1.0, TMU_RISING_EDGE, 64);
        TMU.Start(pins);
        BREAKPOINT("OnFail");

        FloatM1D ResultsM1D(pins.GetNumPins());
        FloatM2D ResultsM2DBase(pins.GetNumPins(), 10);
        FloatM2D ResultsM2D(pins.GetNumPins(), 10);

        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);


        HINT("Value out of range TMU.MeasureRiseTime( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureRiseTime( ..., Samples = 0)");
        ResultsM2D = ResultsM2DBase;
        TMU.MeasureRiseTime(pins, 0, ResultsM2D, 1.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasureFallTime( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureFallTime( ..., Samples = 0)");

        ResultsM2D = ResultsM2DBase;
        TMU.MeasureFallTime(pins, 0, ResultsM2D, 1.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasurePulseWidth( ..., Samples =  128)");
        ResultsM2D = ResultsM2DBase;
        TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 128, ResultsM2D, 1.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasureDelay( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureDelay( ..., Samples = 0)");

        ResultsM2D = ResultsM2DBase;
        TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, TMUDelayDirectionS(TMU_DELAY_INPUT_TO_OUTPUT), 0, ResultsM2D, 1.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasureDigitize( ..., Samples = 129)");
        HINT("Value out of range TMU.MeasureDigitize( ..., Samples = 129)");
        ResultsM2D = ResultsM2DBase;
        TMU.MeasureDigitize(pins, 1.0, 129, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE, ResultsM2D, 1.0);
        BREAKPOINT("OnFail");


        HINT("Value out of range TMU.MeasureFrequency( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureFrequency( ..., Samples = 0)");
        TMU.MeasureFrequency(pins, 1e+3, TMU_RISING_EDGE, 0, ResultsM1D, 1e+3);
        BREAKPOINT("OnFail");


        HINT("Value out of range TMU.MeasurePeriod( ..., Samples = 128)");
        TMU.MeasurePeriod(pins, 1e-3, TMU_RISING_EDGE, 128, ResultsM1D, 1e-3);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasureDutyCycle( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureDutyCycle( ..., Samples = 0)");
        TMU.MeasureDutyCycle(pins, 1.0, TMU_RISING_EDGE, 0, ResultsM1D, 1.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.MeasureDutyCycle( ..., Samples = 0)");
        HINT("Value out of range TMU.MeasureDutyCycle( ..., Samples = 0)");
        TMU.MeasureDutyCycle(pins, FloatM1D(pins.GetNumPins(), 1.0), TMU_RISING_EDGE, UnsignedM1D(pins.GetNumPins(), 0), ResultsM1D, FloatM1D(pins.GetNumPins(), 1.0));
        BREAKPOINT("OnFail");

        HINT("Unsupported API TMU.SetMeasureMode( ... )");
        TMU.SetMeasureMode(pins, TMU_MEASURE_CURRENT);
        BREAKPOINT("OnFail");


        HINT("Unsupported API TMU.GetMeasureMode( ... )");
        TMU.GetMeasureMode(pins);
        BREAKPOINT("OnFail");


// Measure Setup: Misc /////////////////////////////////////////////////////////

        HINT("Value out of range TMU.SetFrequencyMeasure( ... , TMU_EDGE_TYPE = 10, ...)");
        TMU.SetFrequencyMeasure(pins, 1.0, (TMU_EDGE_TYPE) 10, 80);
        BREAKPOINT("OnFail");


        HINT("Value out of range TMU.SetPulseWidthMeasure( ..., TMU_EDGE_TYPE = 10, ... )");
        TMU.SetPulseWidthMeasure(pins, (TMU_EDGE_TYPE) 10, TMU_CMP_HIGH, TMU_CMP_HIGH, 80);
        BREAKPOINT("OnFail");


        ResultsM2D = ResultsM2DBase;
        TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, 0.0);  // SetValidSamples

        HINT("Value out of range  TMU.MeasureDelay( ... , TMU_COMPARATOR = 10, ... )");
        ResultsM2D = ResultsM2DBase;
        TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, (TMU_COMPARATOR) 10, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, 0.0);
        BREAKPOINT("OnFail");


        HINT("Value out of range TMU.MeasureDutyCycle( ..., TMU_EDGE_TYPE = 10, ... )");
        TMU.MeasureDutyCycle(pins, 0.0, (TMU_EDGE_TYPE) 10, 10, ResultsM1D, 0.0);
        BREAKPOINT("OnFail");

        HINT("Value out of range TMU.SetDigitizeMeasure( ..., TMU_DIGITIZE_MODE = 10 )");
        TMU.SetDigitizeMeasure(pins, 0.0, (TMU_DIGITIZE_MODE) 10);
        BREAKPOINT("OnFail");

        TMU.SetRiseTimeMeasure(pins, 20);
        TMU.SetFallTimeMeasure(refpins, 20);

        HINT("Invalid Setup TMU.Start( pins + refpins )");
        TMU.Start(pins + refpins);
        BREAKPOINT("OnFail");


        TMU.SetRiseTimeMeasure(pins + refpins, 20);

        TMU.SetTrigger(refpins, refpins, TMU_TRIGGER_IMMEDIATE);
        TMU.SetTrigger(pins, pins, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE);

        HINT("Invalid Setup TMU.Start( pins + refpins )");
        TMU.Start(pins + refpins);
        BREAKPOINT("OnFail");


// Miscellaneous ///////////////////////////////////////////////////////////////

        HINT("Unsupported API TMU.GetMuxMode( ... );");
        TMU.GetMuxMode(pins);
        BREAKPOINT("OnFail");

        HINT("Value out of range  TMU.SetPrescaler( ..., 0);");
        TMU.SetPrescaler(pins, (UnsignedM) 0);
        BREAKPOINT("OnFail");

        HINT("Value out of range  TMU.SetPrescaler( ..., 9);");
        TMU.SetPrescaler(pins, (UnsignedM) 9);
        BREAKPOINT("OnFail");

    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TriggerSetup)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

// TriggerSetup ////////////////////////////////////////////////////////////////

        UnitTestSetupObjects setupObjects("SyncTable1");
        CHECK(setupObjects.Valid());

        PinML pSource("pSource");
        PinML pDest("pDest");

        TMU.Initialize(pDest);

        TMU.SetTrigger(pDest, TMU_TRIGGER_ON_SYNCREF, "Sync1"); // TMU can only be a syncRef destination.
        CHECK_EQUAL( "Sync1", TMU.GetTriggerSyncRef( pDest ));

        TMU.SetTriggerTimeDelay(pDest, GX1_MAX_TRIGGER_TIME_DELAY);
        CHECK_CLOSE( GX1_MAX_TRIGGER_TIME_DELAY, TMU.GetTriggerTimeDelay( pDest ), 1e-9);
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperRiseFallTime)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

// TimeStamper - RiseFallTimeMeasure ///////////////////////////////////////////

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);

        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

        FloatM1D results(pins.GetNumPins(), 0.0);

        TMU.SetInvalidMeasureValue(pins, 1e33);
        CHECK_CLOSE( 1e33, TMU.GetInvalidMeasureValue( pins ), 1);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
        int startEdge;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
            TMU.SetRiseTimeMeasure(pins);
            CHECK_EQUAL( TMU_MEASURE_RISE_TIME, TMU.GetMeasurementType( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
            CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStartComparator( pins ));
            CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
        }

        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));
        TMU.Start(pins);
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
        FloatM2D ResultsM2D;
        TMU.MeasureFallTime(pins, 10, ResultsM2D, 0.0);
        CHECK_EQUAL( TMU_MEASURE_FALL_TIME, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperPulseWidth)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
// TimeStamper - PulseWidthMeasure /////////////////////////////////////////////

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);


        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);


        FloatM1D results(pins.GetNumPins(), 0.0);
        FloatM1D expVal(pins.GetNumPins(), 0.0);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
        TMU_COMPARATOR cmp[2] = { TMU_CMP_HIGH, TMU_CMP_LOW };
        int startEdge, stopEdge, startCmp, stopCmp;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);


            TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, (FloatM1D) UTL_VOID);
            TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, results, expVal);

            CHECK_EQUAL( TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
            CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
            CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
            CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
        }
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
        for (startEdge = 0; startEdge < 2; ++startEdge)
            for (startCmp = 0; startCmp < 2; ++startCmp)
                for (stopCmp = 0; stopCmp < 2; ++stopCmp)
                {
                    TMU.SetPulseWidthMeasure(pins, edge[startEdge], cmp[startCmp], cmp[stopCmp]);
                    CHECK_EQUAL( edge[ startEdge ], TMU.GetStartEdge( pins ));
                    CHECK_EQUAL( edge[ (startEdge + 1) % 2 ], TMU.GetStopEdge( pins ));
                    CHECK_EQUAL( cmp[ startCmp ], TMU.GetStartComparator( pins ));
                    CHECK_EQUAL( cmp[ stopCmp ], TMU.GetStopComparator( pins ));
                }

        TMU.Start(pins);

        FloatM2D ResultsM2D;

        TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 10, ResultsM2D, (FloatM2D) UTL_VOID);
        TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 10, ResultsM2D, expVal);
        CHECK_EQUAL( TMU_MEASURE_PULSE_WIDTH, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    }

    ////////////////////////////////////////////////////////////////////////////
    // SPR 160562 : Testing API
    // void UTL_TMU::MeasurePulseWidth (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
    // const UnsignedM&   Samples,  FloatM1D&   Results,  const FloatM&   SimulatedValues )
    {
        PinM pin = "P00";

        UnsignedM numSamples;
        uint32_t maxSamples = 0;
        FloatM1D results;
        FloatM simulatedValue;

        TMU.Connect(pin, TMU_DIGITAL_TO_DUT);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            numSamples[siteNo] = siteNo;
            simulatedValue[siteNo] = siteNo;
            maxSamples = max((uint32_t) numSamples[siteNo], maxSamples);
        }

        TMU.MeasurePulseWidth(pin, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, numSamples, results, simulatedValue);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            CHECK_EQUAL(maxSamples, results[siteNo].GetSize());

            for (int sampleNo = 0; sampleNo < numSamples[siteNo]; sampleNo++)
            {
                CHECK_EQUAL(simulatedValue[siteNo], results[siteNo][sampleNo]);
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDelay)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
// TimeStamper - DelayMeasure //////////////////////////////////////////////////
        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);


        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);


        FloatM1D results(pins.GetNumPins(), 0.0);
        FloatM1D expVal(pins.GetNumPins(), 0.0);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
        TMU_COMPARATOR cmp[2] = { TMU_CMP_HIGH, TMU_CMP_LOW };
        int startEdge, stopEdge, startCmp, stopCmp;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
            TMU.SetTrigger(refpins, pins, TMU_TRIGGER_ON_PIN, edge[startEdge]);

            TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, (FloatM1D) UTL_VOID);
            TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, results, expVal);
            CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins ));

            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins ));
            CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins ));

            CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
            CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
        }
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);
        for (startEdge = 0; startEdge < 2; ++startEdge)
            for (stopEdge = 0; stopEdge < 2; ++stopEdge)
                for (startCmp = 0; startCmp < 2; ++startCmp)
                    for (stopCmp = 0; stopCmp < 2; ++stopCmp)
                    {
                        TMU.SetDelayMeasure(pins, refpins, edge[startEdge], cmp[startCmp], edge[stopEdge], cmp[stopCmp]);
                        CHECK_EQUAL( edge[ startEdge ], TMU.GetStartEdge( refpins ));
                        CHECK_EQUAL( cmp[ startCmp ], TMU.GetStartComparator( refpins ));
                        CHECK_EQUAL( edge[ stopEdge ], TMU.GetStopEdge( pins ));
                        CHECK_EQUAL( cmp[ stopCmp ], TMU.GetStopComparator( pins ));
                    }

        TMU.Start(pins);
        FloatM2D ResultsM2D;


        TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, (FloatM2D) UTL_VOID);
        TMU.MeasureDelay(pins, refpins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 10, ResultsM2D, expVal);

        CHECK_EQUAL( TMU_MEASURE_DELAY, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( refpins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( refpins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStopEdge( pins ));
        CHECK_EQUAL( TMU_CMP_LOW, TMU.GetStopComparator( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    }
}


////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperFrequencyPeriod)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

// TimeStamper - FrequencyPeriodMeasure ////////////////////////////////////////

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);

        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

        FloatM1D results(pins.GetNumPins(), 0.0);
        FloatM1D expVal(pins.GetNumPins(), 0.0);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };

        int startEdge;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
            TMU.SetPeriodMeasure(pins, 0.0);
            CHECK_EQUAL(TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_PERIOD), TMU.GetMeasurementType( pins ));
            BREAKPOINT("OnFail");
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStopEdge( pins ));
            CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
            CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
        }
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));

        TMU.Start(pins);

        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);


        TMU.MeasureFrequency(pins, 0.0, TMU_FALLING_EDGE, 10, results, (FloatM) UTL_VOID);
        TMU.MeasureFrequency(pins, 0.0, TMU_FALLING_EDGE, 10, results, 0.0);
        CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_FREQUENCY), TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStartComparator( pins ));
        CHECK_EQUAL( TMU_CMP_HIGH, TMU.GetStopComparator( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));

    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDutyCycle)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

// TimeStamper - DutyCycleMeasure //////////////////////////////////////////////

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);

        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);

        FloatM1D results(pins.GetNumPins(), 0.0);
        FloatM1D expVal(pins.GetNumPins(), 0.0);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
        int startEdge;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
            TMU.SetDutyCycleMeasure(pins, 0.0);
            CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
        }
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));
        TMU.Start(pins);

        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);


        TMU.MeasureDutyCycle(pins, 0.0, TMU_FALLING_EDGE, 10, results, (FloatM) UTL_VOID);
        TMU.MeasureDutyCycle(pins, 0.0, TMU_FALLING_EDGE, 10, results, 0.0);
        CHECK_EQUAL( TMUMeasureTypeM1D(pins.GetNumPins(),TMU_MEASURE_DUTY_CYCLE), TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    }
}

////////////////////////////////////////////////////////////////////////////////
TEST(TimeStamperDigitize)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

// TimeStamper - DigitizeMeasure ///////////////////////////////////////////////

        PinML pins("pinGroup1");
        PinML refpins("pinGroup2");

        TMU.Initialize(pins);
        TMU.Initialize(refpins);


        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        TMU.Connect(refpins, TMU_DIGITAL_TO_DUT);


        FloatM1D results(pins.GetNumPins(), 0.0);
        FloatM1D expVal(pins.GetNumPins(), 0.0);

        TMU_EDGE_TYPE edge[2] = { TMU_RISING_EDGE, TMU_FALLING_EDGE };
        int startEdge;

        for (startEdge = 0; startEdge < 2; ++startEdge)
        {
            TMU.SetTrigger(pins, refpins, TMU_TRIGGER_ON_PIN, edge[startEdge]);
            TMU.SetDigitizeMeasure(pins, 0.0, TMU_DIGITIZE_ABSOLUTE);
            CHECK_EQUAL( TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType( pins ));
            CHECK_EQUAL( TMU_RISING_EDGE, TMU.GetStartEdge( pins ));
            CHECK_EQUAL( TMU_DIGITIZE_ABSOLUTE, TMU.GetDigitizeMode( pins ));
        }
        CHECK_EQUAL( 1, TMU.GetMeasureSamples( pins ));
        TMU.Start(pins);

        FloatM2D ResultsM2D;
        TMU.SetTrigger(pins, refpins, TMU_TRIGGER_IMMEDIATE);

        TMU.MeasureDigitize(pins, 0.0, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, ResultsM2D, (FloatM) UTL_VOID);
        TMU.MeasureDigitize(pins, 0.0, 10, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE, ResultsM2D, 0.0);
        CHECK_EQUAL( TMU_MEASURE_DIGITIZED, TMU.GetMeasurementType( pins ));
        CHECK_EQUAL( TMU_FALLING_EDGE, TMU.GetStartEdge( pins ));
        CHECK_EQUAL( TMU_DIGITIZE_RELATIVE, TMU.GetDigitizeMode( pins ));
        CHECK_EQUAL( 10, TMU.GetMeasureSamples( pins ));
    }
}

void printResults(int numSites, int numPins, FloatM1D expFrequency, UnsignedM1D count, FloatM1D resGateTime, FloatM1D resResolution)
{
    printf("%6s%6s%12s%12s%12s%12s%12s\n", "Site", "Pin", "Frequency", "Count", "Gate Time", "Resolution", "Error");
    printf("%6s%6s%12s%12s%12s%12s%12s\n", "----", "---", "---------", "-----", "---------", "----------", "-----");
    for (int i = 0; i < numSites; i++)
    {
        SITE site = (SITE) (i + 1);
        for (int pin = 0; pin < numPins; pin++)
        {
            printf("%6d%6d%12.4g%12d%12.4g%12.4g%12.3g\n", site, pin, expFrequency[site][pin], count[site][pin], resGateTime[site][pin], resResolution[site][pin], resResolution[site][pin]
                                                                                                                                                                   / expFrequency[site][pin]);
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
// This test verifies calculations of GateTime and Resolution
TEST(FrequencyCounterByCount)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        PinML pinsFC1("pinGroup1");
        PinML pinsFC2("pinGroup2");

        TMU.Connect(pinsFC1, TMU_DIGITAL_TO_DUT);
        TMU.Connect(pinsFC2, TMU_DIGITAL_TO_DUT);


        FloatM1D results;
        UnsignedM1D resCount;
        FloatM1D resGateTime;
        FloatM1D resResolution;

        UnsignedM1D expCount(pinsFC1.GetNumPins(), 0);
        FloatM1D expFrequency(pinsFC1.GetNumPins(), 0.0);
        FloatM1D expResolution(pinsFC1.GetNumPins(), 0.0);
        FloatM1D expGateTime(pinsFC1.GetNumPins(), 0.0);

        int numSites = 2;
        int numPins  = 5;
        const uint32_t maxCount = 0xFFFF00;
        const double maxGateTime = 21.0;  

        ////////////////////////////////////////////////////////////////////////
        //  Same Frequency,Count for all pins
        {
            double tolerance  = 0.05;
            uint32_t prescaler = 1;
            for (uint32_t count = 100; count <= maxCount; count *= 10)
            {
                for (double frequency = 1000; frequency < 600e6; frequency += 50e6)
                {
                    if (frequency < 66.7e6)
                        prescaler = 1;
                    else  if (frequency < 166e6)
                        prescaler = 2;
                    else  if (frequency < 332e6)
                        prescaler = 4;
                    else
                        prescaler = 8;

                    for (int i = 0; i < numSites; i++)
                    {
                        SITE site = (SITE) (i + 1);
                        for (int pin = 0; pin < numPins; pin++)
                        {
                            expCount[site][pin] = count;
                            expFrequency[site][pin] = frequency;
                            expGateTime[site][pin] = min(min(maxCount*prescaler, expCount[site][pin]) / expFrequency[site][pin], maxGateTime);
                            expResolution[site][pin] = 1. / expGateTime[site][pin] * prescaler;
                        }
                    }

                    TMU.MeasureFrequencyByCount(pinsFC2, expCount, expFrequency, results, (FloatM1D) UTL_VOID);
                    TMU.ReadPulseCount(pinsFC2, resCount, (UnsignedM1D) UTL_VOID);
                    TMU.ReadGateTime(pinsFC2, resGateTime, (FloatM1D) UTL_VOID);
                    TMU.ReadResolution(pinsFC2, resResolution, (FloatM1D) UTL_VOID);


                    if (resGateTime > (expGateTime * (1 + tolerance))
                        || resGateTime < (expGateTime / (1 + tolerance))
                        || resResolution > (expResolution * (1 + tolerance))
                        || resResolution < (expResolution / (1 + tolerance))
                           )
                    {
                        printResults(numSites, numPins, expFrequency, expCount, resGateTime, resResolution);
                    }

                    CHECK_CLOSE(expGateTime, resGateTime, expGateTime*tolerance);
                    CHECK_CLOSE(expResolution, resResolution, expResolution*tolerance);
                }
            }
        }


        ////////////////////////////////////////////////////////////////////////
        //  Different Frequencies,Counts per pin
        {
            double tolerance = 0.05;

            for (int i = 0; i < numSites; i++)
            {
                SITE site = (SITE) (i + 1);

                for (int pin = 0; pin < numPins; pin++)
                {
                    expCount[site][pin] = 1000 * site;
                    expFrequency[site][pin] = 10e6 * (pin + 1);
                    expGateTime[site][pin] = 0.0002;
                    expResolution[site][pin] = 1. / expGateTime[site][pin];
                }
            }

            TMU.MeasureFrequencyByCount(pinsFC2, expCount, expFrequency, results, (FloatM1D) UTL_VOID);
            TMU.ReadPulseCount(pinsFC2, resCount, (UnsignedM1D) UTL_VOID);
            TMU.ReadGateTime(pinsFC2, resGateTime, (FloatM1D) UTL_VOID);
            TMU.ReadResolution(pinsFC2, resResolution, (FloatM1D) UTL_VOID);

            if (resGateTime > (expGateTime * (1 + tolerance))
                || resGateTime < (expGateTime / (1 + tolerance))
                || resResolution > (expResolution * (1 + tolerance))
                || resResolution < (expResolution / (1 + tolerance))
                   )
            {
                printResults(numSites, numPins, expFrequency, expCount, resGateTime, resResolution);
            }

            CHECK_CLOSE(expGateTime, resGateTime, expGateTime*tolerance);
            CHECK_CLOSE(expResolution, resResolution, expResolution*tolerance);
        }

        TMU.Connect(pinsFC1, TMU_DIGITAL_TO_DUT);
        TMU.Connect(pinsFC2, TMU_DIGITAL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
bool checkRegisterValues(PinML pinML,  uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
{
    bool pass = true;

    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for ( SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t value = (reg.read(regNo) & mask) >> offset;
                uint32_t expectedValue = expectedValues[siteNo][pinSrec.GetPinIndex()];

                if (value != expectedValue)
                {
                    printf("Site %d, Pin %4s, Resource %-12s : read 0x%08X  -  expected 0x%08X\n", siteNo, (const char*) pinSrec.GetPinName(), (const char*) pinSrec.GetResourceName(), value, expectedValue);
                    pass = false;
                }
            }
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
bool checkRegisterValue(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expectedValue)
{
    return checkRegisterValues(pinML, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expectedValue));
}

////////////////////////////////////////////////////////////////////////////////
// Checks that TMU.Disconnect restores prescaler field of TG_MODE_STB register
// to its default value
TEST(SPR16222)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {
        PinML pinsFC1("pinGroup1");
        PinML pinsFC2("pinGroup2");

        TMU.Disconnect(pinsFC1);
        TMU.Disconnect(pinsFC2);
        TMU.Connect(pinsFC1, TMU_DIGITAL_TO_DUT);
        TMU.Connect(pinsFC2, TMU_DIGITAL_TO_DUT);

        FloatM1D resultsFC1(pinsFC1.GetNumPins());
        FloatM1D resultsFC2(pinsFC2.GetNumPins());

        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));


        TMU.MeasureFrequencyByCount(pinsFC1, 100, 70e6, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasureFrequencyByCount(pinsFC2, 100, 200e6, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 1));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 2));

        TMU.Disconnect(pinsFC1);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 2));

        TMU.Disconnect(pinsFC2);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));

        TMU.Connect(pinsFC1, TMU_DIGITAL_TO_DUT);
        TMU.Connect(pinsFC2, TMU_DIGITAL_TO_DUT);

        TMU.SetPrescaler(pinsFC1, 8);
        TMU.MeasureDelay(pinsFC1, pinsFC1, TMU_RISING_EDGE,TMU_CMP_HIGH,TMU_RISING_EDGE,TMU_CMP_LOW, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 3));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));

        TMU.MeasureFrequency(pinsFC1, 50e6, TMU_RISING_EDGE, 1, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasureFrequency(pinsFC2, 150e6, TMU_RISING_EDGE, 1, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 1));

        TMU.MeasureFrequency(pinsFC1, 250e6, TMU_RISING_EDGE, 1, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasureFrequency(pinsFC2, 450e6, TMU_RISING_EDGE, 1, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 2));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 3));



        TMU.MeasurePeriod(pinsFC1, 50e6, TMU_RISING_EDGE, 1, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasurePeriod(pinsFC2, 150e6, TMU_RISING_EDGE, 1, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 1));

        TMU.MeasurePeriod(pinsFC1, 250e6, TMU_RISING_EDGE, 1, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasurePeriod(pinsFC2, 450e6, TMU_RISING_EDGE, 1, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 2));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 3));


        TMU.MeasureRiseTime(pinsFC1, resultsFC1, (FloatM1D) UTL_VOID);
        TMU.MeasureFallTime(pinsFC2, resultsFC2, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));
        CHECK(checkRegisterValue(pinsFC2, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));

        TMU.MeasureFrequencyByCount(pinsFC1, 100, 100e6, resultsFC1, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 1));

        TMU.MeasurePulseWidth(pinsFC1, TMU_RISING_EDGE,TMU_CMP_HIGH,TMU_CMP_LOW, resultsFC1, (FloatM1D) UTL_VOID);
        CHECK(checkRegisterValue(pinsFC1, TG_MODE_STB, TG_MODE_STB_PRE, TG_MODE_STB_PRE_OFFSET, 0));

        TMU.Disconnect(pinsFC1);
        TMU.Disconnect(pinsFC2);

    }
}




