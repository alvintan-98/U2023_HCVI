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

#include <unit_test/LtxUtso.h>
#include "config/phx_gx1/GX1Globals.h"
#include "tmu/gx1_tmu/gx1_tmu.h"
#include <map>
#include "dev/UTL_ModelSupport.h" // for UTLTestProgSupport

#define TEST_MeasureRiseTime 1
#define TEST_MeasureFallTime 1
#define TEST_MeasurePulseWidth 1
#define TEST_MeasureDutyCycle 1
#define TEST_MeasurePeriod 1
#define TEST_MeasurePeriodTrig 0
#define TEST_MeasureFrequency 1
#define TEST_MeasureDigitize 1
#define TEST_MeasureDelay 1
#define TEST_Wait 1
#define TEST_MeasureFrequencyByCount 1
#define TEST_MeasureFrequencyByCountWithPrescaler 1
#define TEST_ReadGateTime 1
#define TEST_ReadPulseCount 1

#if 1
#define invalidMeasure  -NAN
#else
#define invalidMeasure  9999
#endif

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_GX1;
using namespace SEG1;
using namespace STG;
using namespace Cosmos;
#define USES_BUS_TRACER  BusTracer busTracer

////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
////////////////////////////////////////////////////////////////////////////////
static std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage;
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
static bool isOnTester();
static bool isSim();
////////////////////////////////////////////////////////////////////////////////
static string opString(const char* name);

////////////////////////////////////////////////////////////////////////////////
static void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag);
static void Breakpoint(const char* file, int line, const char* func, string label);
#define BREAKPOINT(name, failFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), failFlag)

////////////////////////////////////////////////////////////////////////////////
static void dump(const char* file, int line, const char* func, const char *msg);
#define DUMP(msg) dump(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
static std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

////////////////////////////////////////////////////////////////////////////////
static bool isOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//------------------------------------------------------------------------------
static bool isSim()
{
    static bool val = LTXC::Core::TesterBusIf().isSimMode();
    return val;
}


////////////////////////////////////////////////////////////////////////////////
static string opString(const char* name)
{
    string result("");
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_STRING)
        {
            result = string(expr.GetStringValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
static void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any));

    snprintf(byFunc, 512, "%s", label);
    if (RunTime.BreakpointActive(byFunc));

    snprintf(byLabel, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byLabel));


    if ((BoolS("DumpOnFail") && failFlag) || BoolS("DumpAlways"))
    {
        cout << msg << endl;
        DUMP(msg);
    }

    if (RunTime.BreakpointActive("Any"))
    {
        cout << msg << endl;
        RunTime.Breakpoint("Any", msg);
    }

    if (BoolS("BreakOnFail") && (failFlag || BoolS("ForceFail")))
    {
        cout << msg << endl;
        EV_BreakPoint(msg);
    }
    else if (RunTime.BreakpointActive("OnFail") && (failFlag || BoolS("ForceFail")))
    {
        cout << msg << endl;
        RunTime.Breakpoint("OnFail", msg);
    }
    else if (BoolS("CompaundBreakpoins"))
    {
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
    else
    {
        if (RunTime.BreakpointActive(byFunc))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byFunc, msg);
        }

        if (RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
}

//------------------------------------------------------------------------------
static void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};

////////////////////////////////////////////////////////////////////////////////

struct OPTION: public map<uint32_t, uint32_t>
{
    enum
    {
        Hints,
        Verbose,
        BusTracer,
        Prescaler,
        CheckPatternStatus,
        CheckCycleCounter,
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

////////////////////////////////////////////////////////////////////////////////
typedef enum tagSWITCH
{
    OFF,
    ON,
} SWITCH;

struct BusTracer
{

    bool mIsOwner;
    BusTracer(SWITCH sw)
    {
        mIsOwner = 0;
        if (sw == ON) on();
    }

    void on()
    {
        if (option.isSet(OPTION::BusTracer))
        {
            if (!Core::TesterBus::TesterItf::isLoggingOn())
            {
                Core::TesterBus::TesterItf::enableLog();
                mIsOwner = true;
            }
        }
    }

    void off()
    {
        if (mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
        }
    }

    ~BusTracer()
    {
        if (mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
        }

    }
};

static BusTracer busTracer(OFF);

////////////////////////////////////////////////////////////////////////////////
static void dump(const char* file, int line, const char* func, const char *msg)
{
    string str = opString("Dumper");
    if (str != "")
    {
        system(str.c_str());
    }
}


////////////////////////////////////////////////////////////////////////////////
static bool checkEqual(BoolM1D& expVal, BoolM1D& results, uint32_t numPins)
{

    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {

            bool e = expVal[site][pinNo];
            bool r = results[site][pinNo];
            failFlag |= (e != r);
        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatM1D& expVal, FloatM1D& results, double tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double e = expVal[site][pinNo];
            double r = results[site][pinNo];
            failFlag |= (fabs(e - r) > fabs(tolerance));

        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatM1D& expVal, FloatM1D& results, FloatM1D tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double e = expVal[site][pinNo];
            double r = results[site][pinNo];
            double t = tolerance[site][pinNo];
            failFlag |= (fabs(e - r) > fabs(t));

        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(UnsignedM1D& expVal, UnsignedM1D& results, UnsignedM1D tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double e = expVal[site][pinNo];
            double r = results[site][pinNo];
            double t = tolerance[site][pinNo];
            failFlag |= (fabs(e - r) > fabs(t));

        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatM1D& expVal, FloatM1D& altVal, FloatM1D& results, double tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            bool failFlag1 = false;
            bool failFlag2 = false;

            double e = expVal[site][pinNo];
            double a = altVal[site][pinNo];
            double r = results[site][pinNo];

            failFlag1 = (fabs(e - r) > fabs(tolerance));
            failFlag2 = (fabs(a - r) > fabs(tolerance));

            failFlag |= failFlag1 && failFlag2;
        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatM2D& expVal, FloatM2D& results, double tolerance, uint32_t numPins, uint32_t numSamples)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double e = expVal[site][pinNo][sampleNo];
                double r = results[site][pinNo][sampleNo];
                failFlag |= (fabs(e - r) > fabs(tolerance));
            }
        }
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatM2D& expVal, FloatM2D& altVal, FloatM2D& results, double tolerance, uint32_t numPins, uint32_t numSamples)
{
    bool failFlag = false;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                bool failFlag1 = false;
                bool failFlag2 = false;

                double e = expVal[site][pinNo][sampleNo];
                double a = altVal[site][pinNo][sampleNo];
                double r = results[site][pinNo][sampleNo];

                failFlag1 = (fabs(e - r) > fabs(tolerance));
                failFlag2 = (fabs(a - r) > fabs(tolerance));

                failFlag |= failFlag1 && failFlag2;
            }
        }
    }
    return failFlag;
}




////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatS1D& expVal, FloatS1D& results, double tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        double e = expVal[pinNo];
        double r = results[pinNo];
        failFlag |= (fabs(e - r) > fabs(tolerance));
        
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatS1D& expVal, FloatS1D& altVal, FloatS1D& results, double tolerance, uint32_t numPins)
{
    bool failFlag = false;
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        bool failFlag1 = false;
        bool failFlag2 = false;
        
        double e = expVal[pinNo];
        double a = altVal[pinNo];
        double r = results[pinNo];
        
        failFlag1 = (fabs(e - r) > fabs(tolerance));
        failFlag2 = (fabs(a - r) > fabs(tolerance));
        
        failFlag |= failFlag1 && failFlag2;
    }
    return failFlag;
}

////////////////////////////////////////////////////////////////////////////////
static bool checkClose(FloatS2D& expVal, FloatS2D& results, double tolerance, uint32_t numPins, uint32_t numSamples)
{
    bool failFlag = false;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
        {
            double e = expVal[pinNo][sampleNo];
            double r = results[pinNo][sampleNo];
            failFlag |= (fabs(e - r) > fabs(tolerance));
        }
    }
    return failFlag;
}



////////////////////////////////////////////////////////////////////////////////
static void print(BoolM1D& expVal, BoolM1D& results, uint32_t numPins)
{
    const char* trueFalse[] = { "false", "true" };

    printf("%6s%6s%12s%12s\n", "site", "pin", "expected", "observed");
    printf("%6s%6s%12s%12s\n", "----", "---", "--------", "--------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            bool e = expVal[site][pinNo];
            bool r = results[site][pinNo];
            printf("%6d%6d%12s%12s\n", site, pinNo, trueFalse[e], trueFalse[r]);
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static void print(FloatM2D& expVal, FloatM2D tolerance, FloatM2D& results, uint32_t numPins, uint32_t numSamples)
{
    printf("\nSamples\n");
    printf("%6s%6s%8s%16s%16s%16s%12s\n", "site", "pin", "sample", "expected", "   +/-  ", "observed", "diff");
    printf("%6s%6s%8s%16s%16s%16s%12s\n", "----", "---", "------", "--------", "--------", "--------", "----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                printf("%6d%6d%8d%16.6f%16.6g%16.6f%12.3g\n", site, pinNo, sampleNo, expVal[site][pinNo][sampleNo], tolerance[site][pinNo][sampleNo], results[site][pinNo][sampleNo], expVal[site][pinNo][sampleNo] - results[site][pinNo][sampleNo]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static void print(FloatM1D& expVal, FloatM1D tolerance, FloatM1D& results, uint32_t numPins)
{
    printf("\nAverage\n");
    printf("%6s%6s%16s%16s%16s%14s\n", "site", "pin", "expected", "   +/-  ", "observed", "diff");
    printf("%6s%6s%16s%16s%16s%14s\n", "----", "---", "--------", "--------", "--------", "----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            printf("%6d%6d%16.6f%16.6g%16.6f%14.3g\n", site, pinNo, expVal[site][pinNo], (double) tolerance[site][pinNo], results[site][pinNo], expVal[site][pinNo] - results[site][pinNo]);
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static void print(UnsignedM1D& expVal, UnsignedM1D tolerance, UnsignedM1D& results, uint32_t numPins)
{
    printf("\nAverage\n");
    printf("%6s%6s%16s%16s%16s%12s\n", "site", "pin", "expected", "   +/-  ", "observed", "diff");
    printf("%6s%6s%16s%16s%16s%12s\n", "----", "---", "--------", "--------", "--------", "----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            printf("%6d%6d%16d%16d%16d%12d\n", site, pinNo, expVal[site][pinNo], tolerance[site][pinNo], results[site][pinNo], expVal[site][pinNo] - results[site][pinNo]);
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static void print(FloatM1D& expVal, FloatM1D& altVal, FloatM1D tolerance, FloatM1D& results, uint32_t numPins)
{
    printf("\nAverage\n");
    printf("%6s%6s%16s%16s%16s%14s\n", "site", "pin", "expected", "   +/-  ", "observed", "diff");
    printf("%6s%6s%16s%16s%16s%14s\n", "----", "---", "--------", "--------", "--------", "----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE site = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double e = expVal[site][pinNo];
            double a = altVal[site][pinNo];
            double r = results[site][pinNo];
            double t = tolerance[site][pinNo];
            if (fabs(e - r) <= fabs(a - r))
                printf("%6d%6d%16.6f%16.6g%16.6f%14.3g\n", site, pinNo, e, t, r, e - r);
            else
                printf("%6d%6d%16.6f%16.6g%16.6f%14.3g\n", site, pinNo, a, t, r, a - r);

        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
static double patternFrequency = 1e+5;
static double patternPeriod = 1 / patternFrequency;

map<TMU_EDGE_TYPE, const char*> edgeName;
map<TMU_COMPARATOR, const char*> comparatorName;

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Info)
{

    static int loopNo = 0;
    loopNo++;
    char* str = NULL;

    option.set(OPTION::Verbose, IntS("Verbose"));
    option.set(OPTION::Hints, BoolS("Hints"));
    option.set(OPTION::BusTracer, BoolS("BusTracer"));
    option.set(OPTION::Prescaler, IntS("Prescaler"));
    option.set(OPTION::CheckPatternStatus, BoolS("CheckPatternStatus"));
    option.set(OPTION::CheckCycleCounter, BoolS("CheckCycleCounter"));

    str = getenv("LTX_UT_ERROR_HANDLER");
    if (str && strcmp(str, "Learn") == 0)
    {
        option.set(OPTION::Hints);
    }

    str = getenv("VERBOSE");
    if (str) option.set(OPTION::Verbose, strtol(str, &str, 10));

    cout << "========================= Info =================================" << endl;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
    cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
    cout << endl;

    if (option.get(OPTION::Verbose > 0))
    {
        printf("Verbose                  = %d\n", option.get(OPTION::Verbose));
        printf("Prescaler                = %d\n", option.get(OPTION::Prescaler));
        printf("Hints                    = %s\n", option.isSet(OPTION::Hints) ? "On" : "Off");
        printf("Bus Tracer               = %s\n", option.isSet(OPTION::BusTracer) ? "On" : "Off");
        printf("Check Pattern Status     = %s\n", option.isSet(OPTION::CheckPatternStatus) ? "On" : "Off");
        printf("Check Cycle Counter      = %s\n", option.isSet(OPTION::CheckCycleCounter) ? "On" : "Off");
    }

    ////////////////////////////////////////////////////////////////////////////
    edgeName[TMU_RISING_EDGE] = "TMU_RISING_EDGE";
    edgeName[TMU_FALLING_EDGE] = "TMU_FALLING_EDGE";
    comparatorName[TMU_CMP_HIGH] = "TMU_CMP_HIGH";
    comparatorName[TMU_CMP_LOW] = "TMU_CMP_LOW";

    PinML allPins("AllPins");
    PinML measPins("MeasPins");
    PinML refPins("RefPins");

    printf("Loop No %d\n", loopNo);

    TMU_CONNECT_PATH expectedTmuConnectPath = TMU_DIGITAL_TO_DUT;
    if (loopNo == 1)
        CHECK_EQUAL(TMU_DISCONNECTED, TMU.GetConnectPath(measPins));
    else
        CHECK_EQUAL(TMU_DIGITAL_TO_DUT, TMU.GetConnectPath(measPins));

    RunTime.BreakpointActive("AfterSetup");
    RunTime.BreakpointActive("BeforeTest");
    RunTime.BreakpointActive("AfterTest");
    RunTime.BreakpointActive("AfterStart");

}


void DoMeasureRiseTime(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureRiseTime levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;
        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples"))
        {
            bool testFail = false;

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetRiseTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

//            TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

            ////////////////////////////////////////////////////////////////////
            {
                {
                    TMUStatusM1D tmuStatus;
                    TMU.ReadStatus(measPins, tmuStatus, TMUStatusM1D(numPins, UTL_VOID));
                    CHECK(tmuStatus == TMU_STATUS_IDLE);
                }

                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);
                double tolerance = 1e-6;

                expVal = 4 * patternPeriod;

                TMU.MeasureRiseTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

                if (isSim()) results = expVal;

                if (oneSiteFails) {
                    // verify site1 passes and verify site2 fails
                    FloatS2D site1Results = results[SITE_1];
                    FloatS2D site1Expect = expVal[SITE_1];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);

                    FloatS2D site2Results = results[SITE_2];
                    FloatS2D site2Expect(numPins, numSamples);
                    site2Expect = invalidMeasure;
                    fail |= checkClose(site2Expect, site2Results, tolerance, numPins, numSamples);
                }
                else
                    fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Rise Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Average") && oneSiteFails == false)
        {

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.SetRiseTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRF");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal = 4 * patternPeriod;

                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Rise Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_IMMEDIATE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);

            }

            ////////////////////////////////////////////////////////////////////
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Samples") && oneSiteFails == false)
        {

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.SetRiseTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRF");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);
                double tolerance = 1e-6;

                expVal = 4 * patternPeriod;

                TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Rise Time ( %s, ..., %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_IMMEDIATE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureRiseTime )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureRiseTime("Levels1", false);
}

TEST( MeasureRiseTimeOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureRiseTime("LevelsFailSite2", true);
}

void DoMeasureFallTime(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureFallTime levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples"))
        {

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetFallTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);
                double tolerance = 1e-6;

                expVal = 2 * patternPeriod;

                TMU.MeasureFallTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

                if (isSim()) results = expVal;

                if (oneSiteFails) {
                    // verify site1 passes and verify site2 fails
                    FloatS2D site1Results = results[SITE_1];
                    FloatS2D site1Expect = expVal[SITE_1];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);

                    FloatS2D site2Results = results[SITE_2];
                    FloatS2D site2Expect(numPins, numSamples);
                    site2Expect = invalidMeasure;
                    fail |= checkClose(site2Expect, site2Results, tolerance, numPins, numSamples);
                }
                else {
                    fail |= checkClose(expVal, results, tolerance, numPins, numSamples);
                }

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Fall Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Average") && oneSiteFails == false)
        {

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.SetFallTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRF");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal = 2 * patternPeriod;

                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Fall Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_IMMEDIATE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Samples") && oneSiteFails == false)
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.SetFallTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRF");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);
                double tolerance = 1e-6;

                expVal = 2 * patternPeriod;

                TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Fall Time ( %s, ..., %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_IMMEDIATE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureFallTime )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureFallTime("Levels1", false);
}

TEST( MeasureFallTimeOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureFallTime("LevelsFailSite2", true);
}

void DoMeasurePulseWidth(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasurePulseWidth levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetPulseWidthMeasure(measPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM2D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_COMPARATOR, EndComparators> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 7 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 11 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 5 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 3 * patternPeriod);

            bool oneLoop = false;
            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end() && (oneSiteFails == false || oneLoop == false); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndComparators& endComparators = it->second;

                    for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end() && (oneSiteFails == false || oneLoop == false); it++)
                    {
                        TMU_COMPARATOR endComparator = it->first;
                        {
                            bool fail = false;

                            BREAKPOINT("BeforeTest", 0);

                            ExpectedValue & expVal = it->second;
                            ExpectedValue results(numPins, numSamples);

                            double tolerance = 1e-6;

                            TMU.MeasurePulseWidth(measPins, startEdge, startComparator, endComparator, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

                            if (isSim()) results = expVal;
                            if (oneSiteFails) {
                                // verify site1 passes and verify site2 fails
                                FloatS2D site1Results = results[SITE_1];
                                FloatS2D site1Expect = expVal[SITE_1];
                                fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);
                                
                                FloatS2D site2Results = results[SITE_2];
                                FloatS2D site2Expect(numPins, numSamples);
                                site2Expect = invalidMeasure;
                                fail |= checkClose(site2Expect, site2Results, tolerance, numPins, numSamples);
                                
                                oneLoop = true;  // we have executed one loop, only test the first TMU.MeasePulseWidth when timeout occurs
                            }
                            else {
                                fail |= checkClose(expVal, results, tolerance, numPins, numSamples);
                            }

                            if (option.get(OPTION::Verbose) >= 1 || fail)
                            {
                                printf("%4d : Measure Pulse Width ( %s, ..., %16s, %16s, %12s, %12s, ... )\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], comparatorName[endComparator]);
                            }

                            if (option.get(OPTION::Verbose) >= 2 || fail)
                            {
                                print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                            }

                            CHECK(!fail);
                            BREAKPOINT("AfterTest", fail);
                        }
                    }
                }
            }
            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            DIGITAL.AbortPattern();

        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average") && oneSiteFails == false)
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM1D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_COMPARATOR, EndComparators> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, 5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, 7 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, 11 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, 5 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, 3 * patternPeriod);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndComparators& endComparators = it->second;

                    for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                    {
                        TMU_COMPARATOR endComparator = it->first;

                        {
                            TMU.Initialize(measPins);
                            TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                            TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                            TMU.SetPulseWidthMeasure(measPins, startEdge, startComparator, endComparator, numSamples);
                            TMU.Start(measPins);

                            BREAKPOINT("AfterSetup", 0);
                        }

                        {
                            bool fail = false;

                            BREAKPOINT("BeforeTest", 0);

                            ExpectedValue & expVal = it->second;
                            ExpectedValue results(numPins);
                            double tolerance = 1e-6;

                            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                            if (isSim()) results = expVal;

                            fail |= checkClose(expVal, results, tolerance, numPins);

                            if (option.get(OPTION::Verbose) >= 1 || fail)
                            {
                                printf("%4d : Measure Pulse Width ( %s, ..., %16s, %16s, %12s, %12s, ... )\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], comparatorName[endComparator]);
                            }

                            if (option.get(OPTION::Verbose) >= 2 || fail)
                            {
                                print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                            }

                            CHECK(!fail);

                            BREAKPOINT("AfterTest", fail);
                        }
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasurePulseWidth)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasurePulseWidth("Levels1", false);
}

TEST( MeasurePulseWidthOneSiteFails)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasurePulseWidth("LevelsFailSite2", true);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(MeasurePulseWidthCounterWrappingAround)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 8;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetPulseWidthMeasure(measPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstCounterWrapsAround");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM2D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_COMPARATOR, EndComparators> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            double patternPeriod1 = patternPeriod *500;

            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 5 * patternPeriod1);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 9 * patternPeriod1);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 7 * patternPeriod1);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 11 * patternPeriod1);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 9 * patternPeriod1);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 7 * patternPeriod1);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, 5 * patternPeriod1);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 3 * patternPeriod1);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndComparators& endComparators = it->second;

                    for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                    {
                        TMU_COMPARATOR endComparator = it->first;
                        {
                            bool fail = false;

                            BREAKPOINT("BeforeTest", 0);

                            ExpectedValue & expVal = it->second;
                            ExpectedValue results(numPins, numSamples);

                            double tolerance = 1e-6;

                            TMU.MeasurePulseWidth(measPins, startEdge, startComparator, endComparator, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

                            if (isSim()) results = expVal;

                            fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                            if (option.get(OPTION::Verbose) >= 1 || fail)
                            {
                                printf("%4d : Measure Pulse Width ( %s, ..., %16s, %16s, %12s, %12s, ... )\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], comparatorName[endComparator]);
                            }

                            if (option.get(OPTION::Verbose) >= 2 || fail)
                            {
                                print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                            }

                            CHECK(!fail);
                            BREAKPOINT("AfterTest", fail);
                        }
                    }
                }
            }
            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            DIGITAL.AbortPattern();

        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM1D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_COMPARATOR, EndComparators> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, 5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, 7 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, 11 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, 5 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, 3 * patternPeriod);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndComparators& endComparators = it->second;

                    for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                    {
                        TMU_COMPARATOR endComparator = it->first;

                        {
                            TMU.Initialize(measPins);
                            TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                            TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                            TMU.SetPulseWidthMeasure(measPins, startEdge, startComparator, endComparator, numSamples);
                            TMU.Start(measPins);

                            BREAKPOINT("AfterSetup", 0);
                        }

                        {
                            bool fail = false;

                            BREAKPOINT("BeforeTest", 0);

                            ExpectedValue & expVal = it->second;
                            ExpectedValue results(numPins);
                            double tolerance = 1e-6;

                            TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                            if (isSim()) results = expVal;

                            fail |= checkClose(expVal, results, tolerance, numPins);

                            if (option.get(OPTION::Verbose) >= 1 || fail)
                            {
                                printf("%4d : Measure Pulse Width ( %s, ..., %16s, %16s, %12s, %12s, ... )\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], comparatorName[endComparator]);
                            }

                            if (option.get(OPTION::Verbose) >= 2 || fail)
                            {
                                print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                            }

                            CHECK(!fail);

                            BREAKPOINT("AfterTest", fail);
                        }
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


void DoMeasureDutyCycle(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureDutyCycle levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        {
            TMU.Initialize(measPins);
            TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM1D ExpectedValue;
            typedef map<TMU_EDGE_TYPE, ExpectedValue> Edges;

            Edges edges;

            edges[TMU_RISING_EDGE] = FloatM1D(numPins, 3 / 14. * 100);
            edges[TMU_FALLING_EDGE] = FloatM1D(numPins, 5 / 14. * 100);

            for (Edges::iterator it = edges.begin(); it != edges.end(); it++)
            {
                TMU_EDGE_TYPE edge = it->first;
                ExpectedValue & expVal = it->second;

                {
                    TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                    TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE); //qqq

                    busTracer.on();
                    TMU.SetDutyCycleMeasure(measPins, 0.0, edge, numSamples);

                    busTracer.off();
                    TMU.Start(measPins);

                    BREAKPOINT("AfterSetup", 0);
                }

                ////////////////////////////////////////////////////////////////
                {
                    BREAKPOINT("BeforeTest", 0);

                    bool fail = false;

                    FloatM1D results(numPins);
                    double tolerance = 1e-2;

                    TMU.MeasureDutyCycle(measPins, 1. / 14 / 2 * patternFrequency, edge, numSamples, results, (FloatM1D) UTL_VOID);

                    if (isSim()) results = expVal;

                    if (oneSiteFails) {
                        // verify site1 passes and verify site2 fails
                        FloatS1D site1Results = results[SITE_1];
                        FloatS1D site1Expect = expVal[SITE_1];
                        fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                        
                        FloatS1D site2Results = results[SITE_2];
                        FloatS1D site2Expect(numPins, numSamples);
                        site2Expect = invalidMeasure;
                        fail |= checkClose(site2Expect, site2Results, tolerance, numPins);
                    }
                    else
                        fail |= checkClose(expVal, results, tolerance, numPins);
                

                    if (option.get(OPTION::Verbose) >= 1 || fail)
                    {
                        printf("%4d :  Measure Duty Cycle ( %s, ..., %16s, ...,  %12s, ....)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", edgeName[edge]);
                    }

                    if (option.get(OPTION::Verbose) >= 2 || fail)
                    {
                        print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                    }

                    CHECK(!fail);

                    BREAKPOINT("AfterTest", fail);
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples") && oneSiteFails == false)
        {

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM2D ExpectedValue;
            typedef map<TMU_EDGE_TYPE, ExpectedValue> Edges;

            Edges edges;

            edges[TMU_RISING_EDGE] = FloatM2D(numPins, numSamples, 3 / 14. * 100);
            edges[TMU_FALLING_EDGE] = FloatM2D(numPins, numSamples, 5 / 14. * 100);

            for (Edges::iterator it = edges.begin(); it != edges.end(); it++)
            {
                TMU_EDGE_TYPE edge = it->first;

                ExpectedValue & expVal = it->second;

                {
                    TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);

                    busTracer.on();
                    TMU.SetDutyCycleMeasure(measPins, 0.0, edge, numSamples);
                    busTracer.off();
                    TMU.Start(measPins);
                    BREAKPOINT("AfterSetup", 0);

                }

                ////////////////////////////////////////////////////////////////////
                {
                    BREAKPOINT("BeforeTest", 0);

                    bool fail = false;

                    FloatM2D results(numPins, numSamples);
                    double tolerance = 1e-2;

                    TMU.ReadMeasureSamples(measPins, results, (FloatM2D) UTL_VOID);

                    if (isSim()) results = expVal;

                    fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                    if (option.get(OPTION::Verbose) >= 1 || fail)
                    {
                        printf("%4d :  Measure Duty Cycle ( %s, ..., %16s, ..., %12s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[edge]);
                    }

                    if (option.get(OPTION::Verbose) >= 2 || fail)
                    {
                        print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                    }

                    CHECK(!fail);

                    BREAKPOINT("AfterTest", fail);

                }

            }
            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureDutyCycle )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureDutyCycle("Levels1", false);
}

TEST( MeasureDutyCycleOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureDutyCycle("LevelsFailSite2", true);
}


void DoMeasureDelay(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureDelay levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML refPins("RefPins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Average") && oneSiteFails == false)
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            typedef FloatM1D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_EDGE_TYPE, EndComparators> EndEdges;
            typedef map<TMU_COMPARATOR, EndEdges> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -3 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 10 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 2 * patternPeriod);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndEdges& endEdges = it->second;

                    for (EndEdges::iterator it = endEdges.begin(); it != endEdges.end(); it++)
                    {
                        TMU_EDGE_TYPE endEdge = it->first;
                        EndComparators& endComparators = it->second;

                        for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                        {
                            TMU_COMPARATOR endComparator = it->first;
                            ExpectedValue & expVal = it->second;
                            double tolerance = 1e-6;

                            {
                                ////////////////////////////////////////////////////////////////////
                                {

                                    TMU.Initialize(measPins);
                                    TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                                    TMU.SetTrigger(measPins, refPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetTrigger(refPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetDelayMeasure(measPins, refPins, startEdge, startComparator, endEdge, endComparator, numSamples);
                                    TMU.SetPrescaler(measPins, 1);
									TMU.Start(measPins);

                                    BREAKPOINT("AfterSetup", 0);
                                }

                                ////////////////////////////////////////////////////////////////////
                                StringS burstName("PatternBurstRF");

                                DIGITAL.StartPattern(burstName);

                                ////////////////////////////////////////////////////////////////////
                                {
                                    BREAKPOINT("BeforeTest", 0);

                                    bool fail = false;

                                    FloatM1D results(numPins);

                                    TMU.Wait(measPins);
                                    TMU.Wait(refPins);

                                    TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                                    if (isSim()) results = expVal;

                                    fail |= checkClose(expVal, results, tolerance, numPins);

                                    if (option.get(OPTION::Verbose) >= 1 || fail)
                                    {
                                        printf("%4d : Measure Delay ( %s, ...,  %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_IMMEDIATE", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
                                    }
                                    if (option.get(OPTION::Verbose) >= 2 || fail)
                                    {
                                        print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                                    }

                                    CHECK(!fail);

                                    BREAKPOINT("AfterTest", fail);
                                }

                                ////////////////////////////////////////////////////////////////////
                                {
                                    TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                                    CHECK_EQUAL(TM_FAIL, result);
                                }

                                DIGITAL.AbortPattern();
                            }
                        }
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        if (1 && BoolS("TriggerImmediate") && BoolS("Samples") && oneSiteFails == false)
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 8;

            typedef FloatM2D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_EDGE_TYPE, EndComparators> EndEdges;
            typedef map<TMU_COMPARATOR, EndEdges> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, -5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, -3 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 3 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 0 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 10 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 2 * patternPeriod);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndEdges& endEdges = it->second;

                    for (EndEdges::iterator it = endEdges.begin(); it != endEdges.end(); it++)
                    {
                        TMU_EDGE_TYPE endEdge = it->first;
                        EndComparators& endComparators = it->second;

                        for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                        {
                            TMU_COMPARATOR endComparator = it->first;
                            ExpectedValue & expVal = it->second;
                            ExpectedValue altValue(numPins, numSamples);

                            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                            {
                                SITE site = it.GetValue();

                                for (int pinNo = 0; pinNo < numPins; pinNo++)
                                {

                                    for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                                    {
                                        altValue[site][pinNo][sampleNo] = 14 * patternPeriod - expVal[site][pinNo][sampleNo];
                                    }
                                }
                            }

                            {
                                ////////////////////////////////////////////////////////////////////
                                {

                                    TMU.Initialize(measPins);
                                    TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                                    TMU.SetTrigger(measPins, refPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetTrigger(refPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetDelayMeasure(measPins, refPins, startEdge, startComparator, endEdge, endComparator, numSamples);
                                    TMU.SetPrescaler(measPins, 1);
                                    TMU.Start(measPins);

                                    BREAKPOINT("AfterSetup", 0);
                                }

                                ////////////////////////////////////////////////////////////////////
                                StringS burstName("PatternBurstRF");

                                DIGITAL.StartPattern(burstName);

                                ////////////////////////////////////////////////////////////////////
                                TMU.Wait(measPins);

                                {
                                    BREAKPOINT("BeforeTest", 0);

                                    bool fail = false;

                                    FloatM2D results(numPins, numSamples);
                                    double tolerance = 1e-6;

                                    TMU.Wait(measPins);
                                    TMU.Wait(refPins);

                                    TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                                    if (isSim()) results = expVal;

                                    fail |= checkClose(expVal, altValue, results, tolerance, numPins, numSamples);

                                    if (option.get(OPTION::Verbose) >= 1 || fail)
                                    {
                                        printf("%4d : Measure Delay ( %s, ..., %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_IMMEDIATE", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
                                    }

                                    if (option.get(OPTION::Verbose) >= 2 || fail)
                                    {
                                        print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                                    }

                                    CHECK(!fail);

                                    BREAKPOINT("AfterTest", fail);
                                }

                                ////////////////////////////////////////////////////////////////////
                                {
                                    TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                                    CHECK_EQUAL(TM_FAIL, result);
                                }

                                DIGITAL.AbortPattern();
                            }
                        }
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (1 && BoolS("TriggerOnPin") && BoolS("Average"))
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;
            ////////////////////////////////////////////////////////////////
            {

                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(refPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetTrigger(measPins, refPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetPrescaler(measPins, 1);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            typedef FloatM1D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_EDGE_TYPE, EndComparators> EndEdges;
            typedef map<TMU_COMPARATOR, EndEdges> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH]= FloatM1D(numPins, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -3 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);

            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 10 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 2 * patternPeriod);

            bool oneLoop = false;
            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end() && (oneSiteFails == false || oneLoop == false); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end() && (oneSiteFails == false || oneLoop == false); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndEdges& endEdges = it->second;

                    for (EndEdges::iterator it = endEdges.begin(); it != endEdges.end() && (oneSiteFails == false || oneLoop == false); it++)
                    {
                        TMU_EDGE_TYPE endEdge = it->first;
                        EndComparators& endComparators = it->second;

                        for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end() && (oneSiteFails == false || oneLoop == false); it++)
                        {
                            TMU_COMPARATOR endComparator = it->first;
                            ExpectedValue & expVal = it->second;
                            ExpectedValue altValue(numPins);

                            ////////////////////////////////////////////////////
                            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                            {
                                SITE site = it.GetValue();

                                for (int pinNo = 0; pinNo < numPins; pinNo++)
                                {
                                    if (expVal[site][pinNo] >= 0)
                                        altValue[site][pinNo] = (-14 * patternPeriod) + expVal[site][pinNo];
                                    else
                                        altValue[site][pinNo] = (14 * patternPeriod) + expVal[site][pinNo];
                                }
                            }

                            ////////////////////////////////////////////////////
                            {
                                BREAKPOINT("BeforeTest", 0);

                                bool fail = false;

                                FloatM1D results(numPins);
                                double tolerance = 1e-6;

                                TMU.MeasureDelay(measPins, refPins, startEdge, startComparator, endEdge, endComparator, results, (FloatM1D) UTL_VOID);

                                if (isSim()) results = expVal;
                                if (oneSiteFails) {
                                    // verify site1 passes and verify site2 fails
                                    FloatS1D site1Results = results[SITE_1];
                                    FloatS1D site1AltVal = altValue[SITE_1];
                                    FloatS1D site1Expect = expVal[SITE_1];
                                    fail |= checkClose(site1Expect, site1AltVal, site1Results, tolerance, numPins);
                                    
                                    FloatS1D site2Results = results[SITE_2];
                                    FloatS1D site2Expect(numPins, numSamples);
                                    FloatS1D site2AltVal(numPins, numSamples);
                                    site2Expect = invalidMeasure;
                                    site2AltVal = invalidMeasure;
                                    fail |= checkClose(site2Expect, site2AltVal, site2Results, tolerance, numPins);
                                    oneLoop = true; // we have executed one loop, only test the first TMU.MeasePulseWidth when timeout occurs
                                }
                                else
                                    fail |= checkClose(expVal, altValue, results, tolerance, numPins);

                                if (option.get(OPTION::Verbose) >= 1 || fail)
                                {
                                    printf("%4d : Measure Delay ( %s, ..., %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
                                }

                                if (option.get(OPTION::Verbose) >= 2 || fail)
                                {
                                    print(expVal, altValue, FloatM1D(numPins, tolerance), results, numPins);
                                }

                                CHECK(!fail);

                                BREAKPOINT("AfterTest", fail);
                            }
                        }
                    }
                }
            }

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureDelay )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureDelay("Levels1", false);
}

TEST( MeasureDelayOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureDelay("LevelsFailSite2", true);
}

TEST( MeasureDelayWithPrescaler )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML refPins("RefPins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerImmediate") && BoolS("Average"))
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            typedef FloatM1D ExpectedValue;
            typedef map<TMU_COMPARATOR, ExpectedValue> EndComparators;
            typedef map<TMU_EDGE_TYPE, EndComparators> EndEdges;
            typedef map<TMU_COMPARATOR, EndEdges> StartComparators;
            typedef map<TMU_EDGE_TYPE, StartComparators> StartEdges;

            StartEdges startEdges;

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod);

            for (StartEdges::iterator it = startEdges.begin(); it != startEdges.end(); it++)
            {
                TMU_EDGE_TYPE startEdge = it->first;
                StartComparators & startComparators = it->second;

                for (StartComparators::iterator it = startComparators.begin(); it != startComparators.end(); it++)
                {
                    TMU_COMPARATOR startComparator = it->first;
                    EndEdges& endEdges = it->second;

                    for (EndEdges::iterator it = endEdges.begin(); it != endEdges.end(); it++)
                    {
                        TMU_EDGE_TYPE endEdge = it->first;
                        EndComparators& endComparators = it->second;

                        for (EndComparators::iterator it = endComparators.begin(); it != endComparators.end(); it++)
                        {
                            TMU_COMPARATOR endComparator = it->first;
                            ExpectedValue & expVal = it->second;
                            double tolerance = 1e-6;


                            // The delay measurements set the user defined prescaler to provide possibility
                            // for measurement delays when frequencies above 100 MHz. However the prescaler value
                            // should't affect results. The purpose of using prescaler in this test is to verify that.

                            for (int prescaler = 1; prescaler <= 8; prescaler *= 2)
                            {
                                ////////////////////////////////////////////////////////////////////
                                {

                                    TMU.Initialize(measPins);
                                    TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                                    TMU.SetTrigger(measPins, refPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetTrigger(refPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetDelayMeasure(measPins, refPins, startEdge, startComparator, endEdge, endComparator, numSamples);
                                    if (startComparator == endComparator && startEdge == endEdge )
                                        TMU.SetPrescaler(measPins, prescaler);
                                    else
                                        TMU.SetPrescaler(measPins, 1);
                                    TMU.Start(measPins);

                                    BREAKPOINT("AfterSetup", 0);
                                }

                                ////////////////////////////////////////////////////////////////////
                                StringS burstName("PatternBurstRF");

                                DIGITAL.StartPattern(burstName);

                                ////////////////////////////////////////////////////////////////////
                                {
                                    BREAKPOINT("BeforeTest", 0);

                                    bool fail = false;

                                    FloatM1D results(numPins);

                                    TMU.Wait(measPins);
                                    TMU.Wait(refPins);

                                    TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                                    if (isSim()) results = expVal;

                                    fail |= checkClose(expVal, results, tolerance, numPins);

                                    if (option.get(OPTION::Verbose) >= 1 || fail)
                                    {
                                        printf("%4d : Measure Delay (Prescaler = %2d, %s, ..., %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, prescaler, "Average", "TMU_TRIGGER_IMMEDIATE", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
                                    }
                                    if (option.get(OPTION::Verbose) >= 2 || fail)
                                    {
                                        print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                                    }

                                    CHECK(!fail);

                                    BREAKPOINT("AfterTest", fail);
                                }

                                ////////////////////////////////////////////////////////////////////
                                {
                                    TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                                    CHECK_EQUAL(TM_FAIL, result);
                                }

                                DIGITAL.AbortPattern();
                            }
                        }
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

void DoMeasurePeriod(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasurePeriod levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
//                TMU.SetPeriodMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);
//                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////

            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal = 14 * patternPeriod;

                TMU.MeasurePeriod(measPins, 0.0, TMU_RISING_EDGE, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                if (oneSiteFails) {
                    // verify site1 passes and verify site2 fails
                    FloatS1D site1Results = results[SITE_1];
                    FloatS1D site1Expect = expVal[SITE_1];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                    
                    FloatS1D site2Results = results[SITE_2];
                    FloatS1D site2Expect(numPins, numSamples);
                    site2Expect = invalidMeasure;
                    fail |= checkClose(site2Expect, site2Results, tolerance, numPins);
                }
                else
                    fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Period ( %s, ..., %s, ..., %s)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_RISING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal = 14 * patternPeriod;

                TMU.MeasurePeriod(measPins, 0.0, TMU_FALLING_EDGE, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Period ( %s, ..., %s, ..., %s)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_FALLING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasurePeriod )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasurePeriod("Levels1", false);
}


TEST( MeasurePeriodOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasurePeriod("LevelsFailSite2", true);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasurePeriodWithPrescaler)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            for (int prescaler = 1; prescaler <= 8; prescaler *= 2)
            {
                ////////////////////////////////////////////////////////////////////
                {
                    TMU.Initialize(measPins);
                    TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                    TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
//                TMU.SetPeriodMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);
//                TMU.Start(measPins);

                    BREAKPOINT("AfterSetup", 0);
                }

                ////////////////////////////////////////////////////////////////////
                StringS burstName("PatternBurstRFCpu");
                DIGITAL.StartPattern(burstName);

                ////////////////////////////////////////////////////////////////////
                {
                    BREAKPOINT("BeforeTest", 0);

                    bool fail = false;

                    FloatM1D results(numPins);
                    FloatM1D expVal(numPins);
                    double tolerance = 1e-6;

                    expVal = 14 * patternPeriod;

                    TMU.MeasurePeriod(measPins, 0 * prescaler, TMU_RISING_EDGE, results, (FloatM1D) UTL_VOID);

                    if (isSim())
                        results = expVal;

                    fail |= checkClose(expVal, results, tolerance, numPins);

                    if (option.get(OPTION::Verbose) >= 1 || fail)
                    {
                        printf("%4d : Measure Period ( Prescaler = %d, %s, ..., %s, ..., %s)\n", __LINE__, prescaler, "Average", "TMU_TRIGGER_ON_PIN", "TMU_RISING_EDGE");
                    }

                    if (option.get(OPTION::Verbose) >= 2 || fail)
                    {
                        print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                    }

                    CHECK(!fail);

                    BREAKPOINT("AfterTest", fail);
                }
                ////////////////////////////////////////////////////////////////////
                if (isOnTester())
                {
                    CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                }

                {
                    TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                    CHECK_EQUAL(TM_FAIL, result);
                }

                DIGITAL.AbortPattern();
            }
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


void DoMeasureFrequency(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureFrequency levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-1;

                expVal = 1. / 14 * patternFrequency;

                TMU.MeasureFrequency(measPins, 0.0, TMU_RISING_EDGE, numSamples, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                if (oneSiteFails) {
                    // verify site1 passes and verify site2 fails
                    FloatS1D site1Results = results[SITE_1];
                    FloatS1D site1Expect = expVal[SITE_1];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                    
                    FloatS1D site2Results = results[SITE_2];
                    FloatS1D site2Expect(numPins, numSamples);
                    site2Expect = invalidMeasure;
                    fail |= checkClose(site2Expect, site2Results, tolerance, numPins);
                }
                else
                    fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Frequency ( %s, ..., %s, ..., %s)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_RISING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-1;

                expVal = 1. / 14 * patternFrequency;

                TMU.MeasureFrequency(measPins, 0.0, TMU_FALLING_EDGE, numSamples, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Frequency ( %s, ..., %s, ..., %s)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_FALLING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);

            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
}


////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureFrequency )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureFrequency("Levels1", false);
}

TEST( MeasureFrequencyOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
        DoMeasureFrequency("LevelsFailSite2", true);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureAllPatternWithoutMidLevels )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Average"))
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 16;

            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
//                TMU.SetFrequencyMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);
//                TMU.Start(measPins);
//
                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst4");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal.SetValue(0, 6250 * 1);
                expVal.SetValue(1, 6250 * 2);
                expVal.SetValue(2, 6250 * 4);
                expVal.SetValue(3, 6250 * 8);

                TMU.SetFrequencyMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);

                TMU.Start(measPins);
                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Frequency ( %s, ..., %s, ..., %s)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_RISING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal.SetValue(0, 0 * 1);
                expVal.SetValue(1, 0 * 2);
                expVal.SetValue(2, 0 * 4);
                expVal.SetValue(3, 0 * 8);

                TMU.SetRiseTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);
                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Rise Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);

            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-6;

                expVal.SetValue(0, 0 * 1);
                expVal.SetValue(1, 0 * 2);
                expVal.SetValue(2, 0 * 4);
                expVal.SetValue(3, 0 * 8);

                TMU.SetFallTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);
                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Fall Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);

            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                double tolerance = 1e-3;

                expVal.SetValue(0, 0.5 * 100);
                expVal.SetValue(1, 0.5 * 100);
                expVal.SetValue(2, 0.5 * 100);
                expVal.SetValue(3, 0.5 * 100);

                TMU.SetDutyCycleMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);
                TMU.Start(measPins);
                TMU.ReadMeasureAverage(measPins, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Duty Cycle ( %s, ..., %16s, ...,  %12s, ....)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN", "TMU_RISING_EDGE");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM1D(numPins, tolerance), results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);

            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


#if 0

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureDigitize )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("P01");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        Sites savedSites = ActiveSites;
        SITE activeSite = *ActiveSites.Begin();
        RunTime.SetActiveSites(activeSite);

        ////////////////////////////////////////////////////////////////////////
        if (BoolS("TriggerOnPin") && BoolS("Samples"))
        {
            bool testFail = false;

            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 5;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

            }

            ////////////////////////////////////////////////////////////////////
            typedef FloatM2D ExpectedValue;
            typedef map<TMU_DIGITIZE_MODE, ExpectedValue> DigitizeModes;
            typedef map<TMU_EDGE_TYPE, DigitizeModes> Edges;

            Edges edges;
            map<TMU_DIGITIZE_MODE, const char*> digitizeModeName;
            digitizeModeName[TMU_DIGITIZE_RELATIVE] = "TMU_DIGITIZE_RELATIVE";
            digitizeModeName[TMU_DIGITIZE_ABSOLUTE] = "TMU_DIGITIZE_ABSOLUTE";

            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE] = FloatM2D(numPins, numSamples);
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][0] = 0 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][1] = 3 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][2] = 11 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][3] = 3 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][4] = 11 * patternPeriod;

            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE] = FloatM2D(numPins, numSamples);
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][0] = 0 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][1] = 3 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][2] = 14 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][3] = 17 * patternPeriod;
            edges[TMU_RISING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][4] = 28 * patternPeriod;

            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE] = FloatM2D(numPins, numSamples);
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][0] = 0 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][1] = 11 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][2] = 3 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][3] = 11 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_RELATIVE][activeSite][0][4] = 3 * patternPeriod;

            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE] = FloatM2D(numPins, numSamples);
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][0] = 0 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][1] = 11 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][2] = 14 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][3] = 25 * patternPeriod;
            edges[TMU_FALLING_EDGE][TMU_DIGITIZE_ABSOLUTE][activeSite][0][4] = 28 * patternPeriod;

            for (Edges::iterator it = edges.begin(); it != edges.end(); it++)
            {
                TMU_EDGE_TYPE edge = it->first;
                DigitizeModes& digitizeModes = it->second;

                for (DigitizeModes::iterator it = digitizeModes.begin(); it != digitizeModes.end(); it++)
                {
                    TMU_DIGITIZE_MODE digitizeMode = it->first;
                    ExpectedValue & expVal = it->second;

                    ////////////////////////////////////////////////////////////////////
                    {
                        TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, edge);
                        TMU.SetDigitizeMeasure(measPins, FloatM1D(numPins, 0.0), UnsignedM1D(numPins, numSamples), edge, digitizeMode);

                        TMU.Start(measPins);
                        BREAKPOINT("AfterSetup", 0);
                    }

                    ////////////////////////////////////////////////////////////////////
                    {
                        BREAKPOINT("BeforeTest", 0);

                        bool fail = false;

                        FloatM2D results(numPins, numSamples);
                        double tolerance = 10 * patternPeriod;
                        // TMU.MeasureDigitize(measPins, FloatM1D(numPins, 0.0), UnsignedM1D(numPins, numSamples), edge, digitizeMode, results, (FloatM2D) UTL_VOID);
                        TMU.Wait(measPins);
                        TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                        if (isSim()) results = expVal;

                        fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                        if (option.get(OPTION::Verbose) >= 1 || fail)
                        {
                            printf("%4d : Measure Digitize ( %s, ..., %s, ..., %s, %s)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[edge], digitizeModeName[digitizeMode]);
                        }

                        if (option.get(OPTION::Verbose) >= 2 || fail)
                        {
                            print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                        }

                        CHECK(!fail);

                        BREAKPOINT("AfterTest", fail);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        RunTime.SetActiveSites(savedSites);
        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
TEST( Wait )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("P00");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetRiseTimeMeasure(measPins, numSamples);
                TMU.Start(measPins);

                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            // negative test: pattern did not run
            {
                bool fail = false;

                TMU.SetTimeout(0.2);
                BoolM1D results = TMU.Wait(measPins);
                BoolM1D expVal(numPins, true);

                if (isSim()) results = expVal;

                fail |= checkEqual(expVal, results, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Wait  ( Before Pattern Start )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, results, numPins);
                }

                TMU.SetTimeout(1.0);

                CHECK(!fail);
            }

            ////////////////////////////////////////////////////////////////////
            // negative test: pattern did not run
            {
                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);

                expVal = 4 * patternPeriod;
                double tolerance = 1e-6;

                TMU.MeasureFallTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);
            }



            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurstRFCpu");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                bool fail = false;

                TMU.SetTimeout(0.2);
                BoolM1D results = TMU.Wait(measPins);
                BoolM1D expVal(numPins, false);

                if (isSim()) results = expVal;

                fail |= checkEqual(expVal, results, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Wait  ( After Pattern Start )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, results, numPins);
                }

                TMU.SetTimeout(1.0);

                CHECK(!fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM2D results(numPins, numSamples);
                FloatM2D expVal(numPins, numSamples);

                expVal = 4 * patternPeriod;
                double tolerance = 1e-6;

                TMU.MeasureRiseTime(measPins, UnsignedM1D(numPins, numSamples), results, (FloatM2D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Measure Rise Time ( %s, ..., %s, ...)\n", __LINE__, "Average", "TMU_TRIGGER_ON_PIN");
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }
            ////////////////////////////////////////////////////////////////////

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureFrequencyByCount )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());


        {
            ////////////////////////////////////////////////////////////////////
            int numPins = measPins.GetNumPins();

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst1");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = (1 << (numPins - pinNo));   // half of period
                        expVal[site][pinNo] = patternFrequency / nPow;
                    }
                }

                tolerance = 100;   //expVal * 0.30;


                TMU.SetTrigger (measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                DIGITAL.SetVoh(measPins, 1.8 V);
                DIGITAL.SetVol(measPins, 1.2 V);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., Comparator High, VOH below VIH, ... )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = (1 << (numPins - pinNo));   // half of period
                        expVal[site][pinNo] = patternFrequency / nPow;
                    }
                }

                tolerance = 100;

                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
                DIGITAL.SetVoh(measPins, 1.8 V);
                DIGITAL.SetVol(measPins, 1.2 V);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., Comparator  Low, VOL above VIL,  ... )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }


            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        expVal[site][pinNo] = 0;
                    }
                }

                tolerance = 1;

                ////////////////////////////////////////////////////////////////
                // Using HI Comparator, set VOH above VIH, should measure 0
                TMU.SetTrigger (measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                DIGITAL.SetVoh(measPins, 4 V);
                DIGITAL.SetVol(measPins, 1.2 V);

                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., Comparator High, VOH above VIH  ... )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        expVal[site][pinNo] = 0;
                    }
                }

                tolerance = 1;


                ////////////////////////////////////////////////////////////////
                // Using LO Comparator, set VOL below VIL, should measure 0
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
                DIGITAL.SetVoh(measPins, 1.8 V);
                DIGITAL.SetVol(measPins, -0.01 V);

                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., Comparator  Low, VOL below VIL  ... )\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }


            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

#if TEST_MeasureFrequencyByCountWithPrescaler
////////////////////////////////////////////////////////////////////////////////
TEST( MeasureFrequencyByCountAutoBasePeriod)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);


        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2", "SyncTable1");
        CHECK(setupObjects.Valid());

        double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        double patternFrequency = 24.99475e6;
        double patternPeriod = 1 / patternFrequency;

        for (uint32_t frequencyRange = 0; frequencyRange < 4; frequencyRange++)
        {
            ////////////////////////////////////////////////////////////////////
            int numPins = measPins.GetNumPins();

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst1");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = (1 << (numPins - pinNo));    // half of period
                        expVal[site][pinNo] = patternFrequency / nPow;
                    }
                }

                double expectedFrequency = 0;
                switch (frequencyRange)
                {
                    case 0:
                        expectedFrequency = 50e6;  // 0< f <66.7  MHz
                        break;
                    case 1:
                        expectedFrequency = 100e6;  // 66.7< f <166 MHz
                        break;
                    case 2:
                        expectedFrequency = 200e6;  // 166< f <332  MHz
                        break;
                    case 3:
                        expectedFrequency = 400e6;  // 332< f <664  MHz
                        break;
                }
                tolerance = 1 / min(0.08, nPulseCount * expectedFrequency) * (1 << frequencyRange);

                TMU.MeasureFrequencyByCount(measPins, nPulseCount, expectedFrequency, results, (FloatM1D) UTL_VOID);
                TMU.ReadResolution(measPins, tolerance, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., range = %d, ... )\n", __LINE__, frequencyRange);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            ////////////////////////////////////////////////////////////////////
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif

#if 0
////////////////////////////////////////////////////////////////////////////////
// MeasureFrequencyByCount can use either VOH or VOL comparator
// the comparator can be specified by argument Edge of API call
//    void  UTL_TMU::SetTrigger (const PinML&  pins, const PinML& TriggerPins, const TMUTriggerTypeS& Type,  const TMUEdgeTypeS& Edge)
// TriggerPins any valid GX1 pins
TEST( MeasureFrequencyByCountLoHiComparators )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML trigPins("RefPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        for (uint32_t prescaler = 1; prescaler <= 8; prescaler *= 2)
        {
            ////////////////////////////////////////////////////////////////////
            int numPins = measPins.GetNumPins();

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst0");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        expVal[site][pinNo] = patternFrequency / 25 * 2 * (pinNo +1);
                    }
                }

                tolerance = 200;

                TMU.SetPrescaler(measPins, prescaler);
                TMU.SetTrigger (measPins, trigPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., prescaler = %d, ... )\n", __LINE__, prescaler);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        expVal[site][pinNo] = patternFrequency / 25 * 1 * (pinNo +1);
                    }
                }

                tolerance = 200;

                TMU.SetPrescaler(measPins, prescaler);
                TMU.SetTrigger(measPins, trigPins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., prescaler = %d, ... )\n", __LINE__, prescaler);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
TEST( ReadGateTime )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        int numPins = measPins.GetNumPins();

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.Initialize(measPins);
            TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
        }

        ////////////////////////////////////////////////////////////////////////
        StringS burstName("PatternBurst1");
        DIGITAL.StartPattern(burstName);

        ////////////////////////////////////////////////////////////////////////
        {
            BREAKPOINT("BeforeTest", 0);

            bool fail = false;

            FloatM1D results(numPins);
            FloatM1D expVal(numPins);
            FloatM1D tolerance(numPins);

            unsigned int nPulseCount = 200;

            for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
            {
                SITE site = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    int nPow = (1 << (numPins - pinNo));   // half of period
                    expVal[site][pinNo] = nPulseCount / patternFrequency;
                }
            }

            tolerance = expVal * 0.1;

            TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);
            TMU.ReadGateTime(measPins, results, (FloatM1D) UTL_VOID);

            if (isSim()) results = expVal;

            fail |= checkClose(expVal, results, tolerance, numPins);

            if (option.get(OPTION::Verbose) >= 1 || fail)
            {
                printf("%4d : Gate Time  (...)\n", __LINE__);
            }

            if (option.get(OPTION::Verbose) >= 2 || fail)
            {
                print(expVal, tolerance, results, numPins);
            }

            CHECK(!fail);

            BREAKPOINT("AfterTest", fail);
        }

        ////////////////////////////////////////////////////////////////////////
        if (isOnTester())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        }

        {
            TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK_EQUAL(TM_FAIL, result);
        }

        DIGITAL.AbortPattern();

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//

TEST( ReadPulseCountAutoBasePeriod )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2", "SyncTable1");
        CHECK(setupObjects.Valid());

        double periodRatio = UTLTestProgSupport::GetActivePeriodRatio();
        double patternFrequency = 24.99475e6;
        double patternPeriod = 1 / patternFrequency;

        ////////////////////////////////////////////////////////////////////////
        int numPins = measPins.GetNumPins();


        {
            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst1");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                UnsignedM1D results(numPins);
                UnsignedM1D expVal(numPins);
                UnsignedM1D tolerance(numPins);
                FloatM1D frequency(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = 1 << (numPins - pinNo);   // half of period
                        expVal[site][pinNo] = nPulseCount / nPow;
                    }
                }

                tolerance = 1;

                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, frequency, (FloatM1D) UTL_VOID);
                TMU.ReadPulseCount(measPins, results, (UnsignedM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Pulse Count (...)\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( ReadPulseCount )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        int numPins = measPins.GetNumPins();


        {
            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);
                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                BREAKPOINT("AfterSetup", 0);
            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst1");
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                UnsignedM1D results(numPins);
                UnsignedM1D expVal(numPins);
                UnsignedM1D tolerance(numPins);
                FloatM1D frequency(numPins);
                unsigned int nPulseCount = 200;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = 1 << (numPins - pinNo);   // half of period
                        expVal[site][pinNo] = nPulseCount / nPow;
                    }
                }

                tolerance = 1;

                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, frequency, (FloatM1D) UTL_VOID);
                TMU.ReadPulseCount(measPins, results, (UnsignedM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Pulse Count (...)\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST( MeasurePeriodTrig )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        StringS burstName("PatternBurstRFTrig");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Measure

        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            double noMeasure = 999999.0;

            FloatM1D results(measPins.GetNumPins(), 0.0);
            FloatM1D expVal(measPins.GetNumPins(), 0.0001);

            TMU.Initialize(measPins);

            TMU.SetInvalidMeasureValue(measPins, noMeasure);
            TMU.SetPeriodMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);

#if 1
//              TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPat1");
            TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPat2");
#else

            TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
#endif

            TMU.Start(measPins);
            BREAKPOINT("AfterStart", 0);

            DIGITAL.SetTimeout(2);
            DIGITAL.StartPattern(burstName);

            ////////////////////////////////////////////////////////////////////
            if (isOnTester())
            {

                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

                {
                    TMUStatusM1D tmuStatus;
                    TMU.ReadStatus(measPins, tmuStatus, TMUStatusM1D(numPins, UTL_VOID));
                    CHECK(tmuStatus == TMU_STATUS_IDLE);
                }

                ////////////////////////////////////////////////////////////////////
                // The trigger event will occur after this block, so this measure must timeout and return invalid measure values
                {
                    BREAKPOINT("BeforeTest", 0);

                    bool fail = false;

                    FloatM2D results(numPins, numSamples);
                    FloatM2D expVal(numPins, numSamples);
                    double tolerance = 1e-6;

                    expVal = noMeasure;

                    TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                    if (isSim()) results = expVal;

                    fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                    if (option.get(OPTION::Verbose) >= 1 || fail)
                    {
                        printf("%4d : Measure Period ( %s, ..., %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_SYNCREF");
                    }

                    if (option.get(OPTION::Verbose) >= 2 || fail)
                    {
                        print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                    }

                    CHECK(!fail);

                    BREAKPOINT("AfterTest", fail);
                }

#if 1
//            TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPat1");
//                TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPat2");
#else

                TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
#endif

                TMU.Start(measPins);
                BREAKPOINT("AfterStart", 0);

                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

                ////////////////////////////////////////////////////////////////////
                {
                    {
                        TMUStatusM1D tmuStatus;
                        TMU.ReadStatus(measPins, tmuStatus, TMUStatusM1D(numPins, UTL_VOID));
                        CHECK(tmuStatus == TMU_STATUS_IDLE);
                    }

                    BREAKPOINT("BeforeTest", 0);

                    bool fail = false;

                    FloatM2D results(numPins, numSamples);
                    FloatM2D expVal(numPins, numSamples);
                    double tolerance = 1e-6;

                    expVal = 14 * patternPeriod;

                    TMU.ReadMeasureSamples(measPins, results, (FloatM1D) UTL_VOID);

                    if (isSim()) results = expVal;

                    fail |= checkClose(expVal, results, tolerance, numPins, numSamples);

                    if (option.get(OPTION::Verbose) >= 1 || fail)
                    {
                        printf("%4d : Measure Period ( %s, ..., %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_SYNCREF");
                    }

                    if (option.get(OPTION::Verbose) >= 2 || fail)
                    {
                        print(expVal, FloatM2D(numPins, numSamples, tolerance), results, numPins, numSamples);
                    }

                    CHECK(!fail);

                    BREAKPOINT("AfterTest", fail);
                }

                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_FAIL);
                CHECK_EQUAL(TM_FAIL, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
TEST( SyncMeasureFrequencyByCount )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) || BoolS("EnableAll"))
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());


        {
            ////////////////////////////////////////////////////////////////////
            int numPins = measPins.GetNumPins();

            ////////////////////////////////////////////////////////////////////
            {
                TMU.Initialize(measPins);
                TMU.SetInvalidMeasureValue(measPins, invalidMeasure);

            }

            ////////////////////////////////////////////////////////////////////
            StringS burstName("PatternBurst1");
            ////////////////////////////////////////////////////////////////////
            {
                BREAKPOINT("BeforeTest", 0);

                bool fail = false;

                FloatM1D results(numPins);
                FloatM1D expVal(numPins);
                FloatM1D tolerance(numPins);
                unsigned int nPulseCount = 10000;

                for (SiteIter it = LoadedSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();

                    for (int pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        int nPow = (1 << (numPins - pinNo));   // half of period
                        expVal[site][pinNo] = patternFrequency / nPow;
                    }
                }

                tolerance = 100;   //expVal * 0.30;

                TMU.MeasureFrequencyByCount(measPins, burstName, nPulseCount, patternFrequency, TMU_TRIGGER_NOW, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (...)\n", __LINE__);
                }

                if (option.get(OPTION::Verbose) >= 2 || fail)
                {
                    print(expVal, tolerance, results, numPins);
                }

                CHECK(!fail);

                BREAKPOINT("AfterTest", fail);
            }
        }
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
// 160413  GX1x, potential DUT escape issue when using TMU pins
TEST( TmuTiggersAndFunctionalCompare )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()) && isOnTester() )
    {

        PinML allPins("AllPins");
        PinML measPins("P03+P05+P07");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.Connect(measPins, TMU_DIGITAL_TO_DUT);
            DIGITAL.SetCompareMode(allPins, DIGITAL_CMP_MODE_PATTERN);

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncComparePass");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 6;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][5]);

                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][5]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 7;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][5]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][6]);

                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL(".F.F.F.F", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][5]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][6]);

                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareMasked");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }

                BREAKPOINT("AfterTest", 1);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetCompareMode("P07", DIGITAL_CMP_MODE_MASK);

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncComparePass");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 6;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][5]);

                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][5]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 7;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][5]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][6]);

                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL(".F.F.F..", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][5]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][6]);

                    }
                }
                BREAKPOINT("AfterTest", 1);

            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareMasked");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.Disconnect(allPins);
            DIGITAL.SetCompareMode(allPins, DIGITAL_CMP_MODE_PATTERN);

            ////////////////////////////////////////////////////////////////////
            // Check if the burst passes. It should.
            {
                StringS burstName("PatternBurstFuncComparePass");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 3;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][2]);

                        CHECK_EQUAL(".F......", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F....", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][2]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareMasked");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
            }

        }

        ////////////////////////////////////////////////////////////////////////
        {
            StringS const sync1("SyncRowPin1");
            DIGITAL.ConnectSyncRefTrigger(sync1, "P05", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

            DIGITAL.SetCompareMode(allPins, DIGITAL_CMP_MODE_PATTERN);
            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncComparePass");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 6;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][5]);

                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][5]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 7;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][3]);
                        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[site][4]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][5]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][6]);

                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL(".F...F..", patternPinInfo.DatalogChar[site][2]);
                        CHECK_EQUAL("...F.F..", patternPinInfo.DatalogChar[site][3]);
                        CHECK_EQUAL("...F.F.F", patternPinInfo.DatalogChar[site][4]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][5]);
                        CHECK_EQUAL(".....F..", patternPinInfo.DatalogChar[site][6]);

                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareMasked");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        {
            StringS const sync1("SyncRowPin1");
            DIGITAL.ConnectSyncRefTrigger(sync1, "P05", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

            DIGITAL.SetCompareMode("P05", DIGITAL_CMP_MODE_MASK);
            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncComparePass");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 3;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[site][1]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[site][2]);
                        CHECK_EQUAL(".F......", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("...F....", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL("...F...F", patternPinInfo.DatalogChar[site][2]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }

            ////////////////////////////////////////////////////////////////////
            //
            {
                StringS burstName("PatternBurstFuncCompareMasked");
                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                CHECK_EQUAL(expectResult, result);

                ////////////////////////////////////////////////////////////////
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE site = it.GetValue();
                    int numRecords = patternPinInfo.NumRecords[site];
                    int numExpectedRecords = 1;
                    CHECK_EQUAL(numExpectedRecords, numRecords);

                    if (numRecords == numExpectedRecords)
                    {
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[site][0]);
                        CHECK_EQUAL("........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
                BREAKPOINT("AfterTest", 1);
            }
        }

        DIGITAL.DisconnectSyncRefs();
        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

////////////////////////////////////////////////////////////////////////////////
// End the test with Tmu Connected and check on the next program start that it stays connected
TEST(LeaveTmuConnected)
{
    TMU.Connect(PinML("AllPins"), TMU_DIGITAL_TO_DUT);
}

