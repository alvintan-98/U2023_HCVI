//-----------------------------------------------------------------------------
// tmuPd3xLib.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the pd3x_tmu/tmu driver.
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <UTLDigitalSupport.h>

#include "testerbus/manager/TesterBusIf.h"

#include <unit_test/LtxUtso.h>
#include "config/phx_pd3x/PD3xGlobals.h"
#include "tmu/pd3x/pd3xTmu.h"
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
#define TEST_MeasureFrequencyByCountAutoBasePeriod 1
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
using namespace PHX_PD3x;
using namespace SEG1;
using namespace PD3;
using namespace Cosmos;

static StringS ActiveBurst;

TMResultM ExecBurst()
{
    return DIGITAL.TestPattern(ActiveBurst);
}

namespace {

    static bool DBDone(false);
    static int numPairsOfBoards(0);

    // setenv PD3x_HUT_MULTI_SLOT_TEST 1
    bool isMultiSlotTest() {
        static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
        return multiSlotTest;
    }

    int getGx1OrDpin96SlotEnv() {
        static char * gx1OrDpin96SlotStr(::getenv("PD3x_HUT_GX1_OR_DPIN96_SLOT"));
        static int gx1OrDpin96Slot(gx1OrDpin96SlotStr != NULL ? atoi(gx1OrDpin96SlotStr) : -1);
        return gx1OrDpin96Slot;
    }

    int getPd3xSlotEnv() {
        static char * pd3xSlotStr(::getenv("PD3x_HUT_PD3x_SLOT"));
        static int pd3xSlot(pd3xSlotStr != NULL ? atoi(pd3xSlotStr) : -1);
        return pd3xSlot;
    }

    bool systemFail = false;
    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2, FloatM FromIRange, FloatM ToIRange)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;
        
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            // TODO: put back this line and remove the next line when FW supports power consumption
            //FI2 = 3 mA;
            FI2 = 2 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());
        
        // Set all pins to V mode (0V)
        DIGITAL.SetInstrumentMode("DrivePins", "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode ("DrivePins", DIGITAL_LD_MODE_VTT);
        DIGITAL.SetLoadMode ("MeasPins", DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 128);

        // Set up for ToPins
        // Force 0V on 4 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, ToIRange);
        VI.SetMeasureVRange(FromPins, -1.0); // using -2V range since some measured values can be negative

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 4 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, FromIRange, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(8*FI1); // 8 Ohm * 1mA = 8mV
        VI.MeasureVAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (3 mA) on 4 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, FromIRange, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(8*FI2); // 8 Ohm * 3mA = 24mV
        VI.MeasureVAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);   
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);

        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}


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
    else
    {
        //   system("TmuLib.py tmu.dump TM_TSU_CSR TM_TSU_MODE TM_TSU_MEM --pins=1");
        system("TmuLib.py tmu.dump TM_FREQ_CSR TM_FREQ_GATE TM_FREQ_CTR TM_GATE_DLY --pins=1");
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

// must be the first test
TEST(LoadBoardCheck)
{
    //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
    if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1677, 00, 01))); // LTXC_PHX_MAINSTREET_VTAP5
    } else {
        // The PD3x SQA Finger Board (part # 974-1841) is assembled in the DMDx 50 OHM Fixture Board for SQA testing
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // LTXC_50 OHM Fixture Board
    }
}

// For SQA test: PD3x slot 5 and GX1 or DPIN96 slot 14.
//     AdapterBoards: GX1x_PD3x_3Sites_AdapterBoard or DPIN96_PD3x_3Sites_AdapterBoard
//
// For multi board test, here are the PD3x/GX1 slot pairs: 5/14, 2/3, 16/4, 12/10
//     AdaperBoards: 
//         1 pair of PD3x/GX1  slots (5/14):                    GX1x_PD3x_3Sites_AdapterBoard
//         2 pairs of PD3x/GX1 slots (5/14), 2/3):              GX1x_PD3x_6Sites_AdapterBoard
//         3 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4):        GX1x_PD3x_9Sites_AdapterBoard
//         4 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4, 12/10): GX1x_PD3x_12Sites_AdapterBoard
// If the setup will have different pairs of slots, make sure the update the adapterboard accordingly.

TEST(AdapterBoardSetup)
{

    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    StringS AdapterObjectName("");
    IntS imaMod(SYS.GetIMAModuleNumber());
    int numImas(SYS.GetNumberOfIMAModules());
    if (!isMultiSlotTest()) {
        const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
        // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
        const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? (isVtap ? (imaMod ? 36: 4) : (imaMod ? 46 : 14)) : gx1OrDpin96SlotEnv);
    
        const int pd3xSlotEnv(getPd3xSlotEnv());
        // if env is not set, use default slot (5); otherwise, use the slot from env
        const int pd3xSlot(pd3xSlotEnv == -1 ? (imaMod ? 37 : 5)  : pd3xSlotEnv);
    
        BoolS isGx1Dpin96SlotValid(false);
        BoolS isPd3xSlotValid(false);
        BoardInfoStruct gx1Dpin96Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, gx1Dpin96Slot, isGx1Dpin96SlotValid);
        BoardInfoStruct pd3xInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, pd3xSlot, isPd3xSlotValid);
    
        std::cout << "Slot " << gx1Dpin96Slot << ": " << gx1Dpin96Info.PartName << std::endl;
        std::cout << "Slot " << pd3xSlot      << ": " << pd3xInfo.PartName      << std::endl;
    
        if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_GX1") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_GX1_256") == 0))) &&
            (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
        {
            numPairsOfBoards = 1;
            AdapterObjectName = "GX1x_PD3x_3Sites_AdapterBoard";
            if (numImas > 1) 
                AdapterObjectName += "_Mima";
            if (isVtap)
                AdapterObjectName += "_DxV";
        }
        else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
                 (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
        {
            numPairsOfBoards = 1;
            AdapterObjectName = "DPIN96_PD3x_3Sites_AdapterBoard";
            if (numImas > 1) 
                AdapterObjectName += "_Mima";
            if (isVtap)
                AdapterObjectName += "_DxV";
        }
    } else {
        int numOfPd3xBoards(0);
        int numOfGx1Boards(0);
        BoardInfoStruct slotInfo;
        BoolS isSoltValid(false);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int slot((imaMod == 0) ? 1 : 33);
        int numOfBoards(20 + slot);
        for (; slot < numOfBoards; ++slot){
            slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
            if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
                ++numOfPd3xBoards;
            if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_GX1") == 0) || (strcmp(slotInfo.PartName, "PHX_GX1_256") == 0)))
                ++numOfGx1Boards;
        }
        if (numOfPd3xBoards == 0 || numOfGx1Boards == 0) {
            cout << "No PD3x or GX1 board in the tester" << endl;
            DBDone = false;
            CHECK(DBDone == true);
            return;
        }
        int numPairsOfBoards = numOfGx1Boards < numOfPd3xBoards ? numOfGx1Boards : numOfPd3xBoards;

        switch (numPairsOfBoards) {
        case 1:
            AdapterObjectName = "GX1x_PD3x_3Sites_AdapterBoard";
            if (numImas > 1) 
                AdapterObjectName += "_Mima";
            if (isVtap)
                AdapterObjectName += "_DxV";                
            break;
        case 2:
            AdapterObjectName = "GX1x_PD3x_6Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "GX1x_PD3x_9Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "GX1x_PD3x_12Sites_AdapterBoard";
            break;
        }
    }
    

    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }
    CHECK(DBDone == true);
    
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

TEST(OpenShorts)
{
    systemFail = false;
    cout << endl << "Start of TEST(OpenShorts)" << endl;
    if (!DBDone) {
        cout << "Skipping" << endl;
        return;
    }

    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatM LoLimit(2), HiLimit(25);
    FloatM LoLimit(0), HiLimit(25);

    FloatS DriveI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS DriveI2(3 mA);
    FloatS DriveI2(2 mA);
    FloatM DriveIRange(4 mA), CompIRange(4 mA);
    
    TMResultM CheckDIG = CheckConnectionResistance ("DrivePins - TrigPin", "MeasPins", LoLimit, HiLimit, DriveI1, DriveI2, DriveIRange, CompIRange);
    CHECK(CheckDIG == TM_PASS);

    FloatS CompI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS CompI2(4 mA);    
    FloatS CompI2(2 mA);
    TMResultM CheckPD = CheckConnectionResistance ("MeasPins", "DrivePins - TrigPin", LoLimit, HiLimit, CompI1, CompI2, CompIRange, DriveIRange);
    CHECK(CheckPD == TM_PASS);
    
    if ((CheckDIG != TM_PASS) || (CheckPD != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    
    cout << "End of TEST(OpenShorts)" << endl;    

}


////////////////////////////////////////////////////////////////////////////////
//
TEST(Info)
{

    if (!DBDone || systemFail) {
        cout << "Skipping TEST(Info)" << endl;
        return;
    }

    static int loopNo = 0;
    loopNo++;
    char* str = NULL;

    option.set(OPTION::Verbose, IntS("Verbose"));
    option.set(OPTION::Hints, BoolS("Hints"));
    option.set(OPTION::BusTracer, BoolS("BusTracer"));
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
    PinML DrivePins("DrivePins");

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

    DIGITAL.SetTimeout(2.0);
}

TEST(BasicFunctional)
{
    cout << endl << "Start of TEST(BasicFunctional)" << endl;
    if (!DBDone || systemFail) {
        cout << "Skipping" << endl;
        return;
    }

    ActiveBurst = "PatternBurstFunctional";
    CallbackFunction CB(ExecBurst);

    PinML allPins("AllPins");

    UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");

    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM testResult = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(), true);
    DLOG.Functional(allPins, testResult);

    RunTime.Breakpoint("AfterBurst", "AfterBurst - Basic Functional");

    CHECK(testResult == TM_PASS);

    testResult = DIGITAL.TestPattern("PatternBurstRFCpu", DigitalBurstModes(), true);
   
    BoolM cpuFlag; 
    DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, cpuFlag, UTL_VOID);

    if (cpuFlag == true)
    {
        RunTime.Breakpoint("AfterBurst", "InCpuLoop");
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        testResult = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(allPins, testResult);
        CHECK(testResult == TM_PASS);
    }
    else
    {
        CHECK(FALSE);
    }

    RunTime.Breakpoint("AfterBurst", "AfterCpuBurst");

    DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

    cout << endl << "End of TEST(BasicFunctional)" << endl;
}



void DoMeasureRiseTime(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureRiseTime levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());
        SITE firstSite = ActiveSites.Begin().GetValue();    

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
                    FloatS2D site1Results = results[firstSite];
                    FloatS2D site1Expect = expVal[firstSite];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);

                    FloatS2D site2Results = results[(SITE)(firstSite+1)];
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureRiseTime("Levels1", false);
}

TEST( MeasureRiseTimeOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureRiseTime("LevelsFailSite2", true);
}

void DoMeasureFallTime(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureFallTime levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1"/* , "SyncTable1" */);
        CHECK(setupObjects.Valid());
        SITE firstSite = ActiveSites.Begin().GetValue();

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
                    FloatS2D site1Results = results[firstSite];
                    FloatS2D site1Expect = expVal[firstSite];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);

                    FloatS2D site2Results = results[firstSite];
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureFallTime("Levels1", false);
}

TEST( MeasureFallTimeOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureFallTime("LevelsFailSite2", true);
}

void DoMeasurePulseWidth(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasurePulseWidth levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1" /* , "SyncTable1" */);
        CHECK(setupObjects.Valid());
        SITE firstSite = ActiveSites.Begin().GetValue();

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
                                FloatS2D site1Results = results[firstSite];
                                FloatS2D site1Expect = expVal[firstSite];
                                fail |= checkClose(site1Expect, site1Results, tolerance, numPins, numSamples);
                                
                                FloatS2D site2Results = results[(SITE)(firstSite+1)];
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasurePulseWidth("Levels1", false);
}

TEST( MeasurePulseWidthOneSiteFails)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasurePulseWidth("LevelsFailSite2", true);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(MeasurePulseWidthCounterWrappingAround)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /* , "SyncTable1" */);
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
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, (7 * patternPeriod1) + (1 * patternPeriod)); //one extra tri-state vector added in pattern
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, (11 * patternPeriod1) + (1 * patternPeriod));

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, (9 * patternPeriod1) + (1 * patternPeriod));
            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_CMP_HIGH] = ExpectedValue(numPins, numSamples, 7 * patternPeriod1);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_CMP_LOW] = ExpectedValue(numPins, numSamples, (5 * patternPeriod1) + (1 * patternPeriod));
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
        PinML DrivePins("DrivePins");
        SITE firstSite = ActiveSites.Begin().GetValue();
        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1" /* , "SyncTable1" */);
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
                    //TMU.SetTrigger(measPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE); 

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
                    double tolerance = 0.75;

                    TMU.MeasureDutyCycle(measPins, 0.0, edge, numSamples, results, (FloatM1D) UTL_VOID);

                    if (isSim()) results = expVal;
                    
                    if (oneSiteFails) {
                        // verify site1 passes and verify site2 fails
                        FloatS1D site1Results = results[firstSite];
                        FloatS1D site1Expect = expVal[firstSite];
                        fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                        
                        FloatS1D site2Results = results[(SITE)(firstSite+1)];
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
                    double tolerance = 0.75;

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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureDutyCycle("Levels1", false);
}

TEST( MeasureDutyCycleOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureDutyCycle("LevelsFailSite2", true);
}


void DoMeasureDelay(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureDelay levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("C01 + C02");
        PinML DrivePins("DrivePins");
        PinML refPins("C03 + C04");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);
        SITE firstSite = ActiveSites.Begin().GetValue();
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1" , "SyncTable1");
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

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod); 
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -4 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 5 * patternPeriod);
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
                                    //TMU.SetTrigger(refPins, measPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                                    TMU.SetDelayMeasure(measPins, refPins, startEdge, startComparator, endEdge, endComparator, numSamples);
                                    //TMU.SetRiseTimeMeasure(refPins, numSamples); 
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
                                    TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                                    CHECK_EQUAL(TM_PASS, result);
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

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 0 * patternPeriod); 
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, -4 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM2D(numPins, numSamples, 0 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM2D(numPins, numSamples, 5 * patternPeriod);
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
                                    TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                                    CHECK_EQUAL(TM_PASS, result);
                                }

                                DIGITAL.AbortPattern();
                            }
                        }
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////
        if (1 && BoolS("TriggerOnPin") && BoolS("Samples"))
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }
           
            PinML measPinsSameSeg("C01");
            PinML refPinsSameSeg("C04"); 
            int numPins = measPinsSameSeg.GetNumPins();
            int numSites = 1;
            int numSamples = 4;
            ////////////////////////////////////////////////////////////////
            {

                TMU.Initialize(measPinsSameSeg);
                TMU.SetInvalidMeasureValue(measPinsSameSeg, invalidMeasure);
                TMU.SetTrigger(refPinsSameSeg, measPinsSameSeg, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetTrigger(measPinsSameSeg, refPinsSameSeg, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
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

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -3 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod); 
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -4 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 5 * patternPeriod);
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

                                TMU.MeasureDelay(measPinsSameSeg, refPinsSameSeg, startEdge, startComparator, endEdge, endComparator, results, (FloatM1D) UTL_VOID);

                                if (isSim()) results = expVal;
                                if (oneSiteFails) {
                                    // verify site1 passes and verify site2 fails
                                    FloatS1D site1Results = results[firstSite];
                                    FloatS1D site1AltVal = altValue[firstSite];
                                    FloatS1D site1Expect = expVal[firstSite];
                                    fail |= checkClose(site1Expect, site1AltVal, site1Results, tolerance, numPins);
                                    
                                    FloatS1D site2Results = results[(SITE)(firstSite+1)];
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
                                    printf("%4d : Measure Delay ( %s, ..., %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        } 

        ////////////////////////////////////////////////////////////////////
        if (1 && BoolS("TriggerOnPin") && BoolS("Samples"))     // cross segment measurements with no pattern start trigger, will not be accurate. 
        {
            if (option.get(OPTION::Verbose) >= 1)
            {
                printf("\n");
            }
           
            PinML measPinsDiffSeg("C02");
            PinML refPinsDiffSeg("C03"); 
            int numPins = measPinsDiffSeg.GetNumPins();
            int numSites = 1;
            int numSamples = 4;
            ////////////////////////////////////////////////////////////////
            {

                TMU.Initialize(measPinsDiffSeg);
                TMU.SetInvalidMeasureValue(measPinsDiffSeg, invalidMeasure);
                TMU.SetTrigger(refPinsDiffSeg, measPinsDiffSeg, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
                TMU.SetTrigger(measPinsDiffSeg, refPinsDiffSeg, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE);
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

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 4 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -5 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -3 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 0 * patternPeriod); 
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -4 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -9 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_RISING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, -7 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 7 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 3 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, -2 * patternPeriod);
            startEdges[TMU_FALLING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_HIGH] = FloatM1D(numPins, 0 * patternPeriod);

            startEdges[TMU_RISING_EDGE][TMU_CMP_LOW][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 9 * patternPeriod);
            startEdges[TMU_RISING_EDGE][TMU_CMP_HIGH][TMU_FALLING_EDGE][TMU_CMP_LOW] = FloatM1D(numPins, 5 * patternPeriod);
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
                                double tolerance = 10e-6; // Increase tolerance for cross segment measurements

                                TMU.MeasureDelay(measPinsDiffSeg, refPinsDiffSeg, startEdge, startComparator, endEdge, endComparator, results, (FloatM1D) UTL_VOID);

                                if (isSim()) results = expVal;
                                if (oneSiteFails) {
                                    // verify site1 passes and verify site2 fails
                                    FloatS1D site1Results = results[firstSite];
                                    FloatS1D site1AltVal = altValue[firstSite];
                                    FloatS1D site1Expect = expVal[firstSite];
                                    fail |= checkClose(site1Expect, site1AltVal, site1Results, tolerance, numPins);
                                    
                                    FloatS1D site2Results = results[(SITE)(firstSite+1)];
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
                                    printf("%4d : Measure Delay ( %s, ..., %s, ..., %s, %s, %s, %s, ...)\n", __LINE__, "Samples", "TMU_TRIGGER_ON_PIN", edgeName[startEdge], comparatorName[startComparator], edgeName[endEdge], comparatorName[endComparator]);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureDelay("Levels1", false);
}

TEST( MeasureDelayOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureDelay("LevelsFailSite2", true);
}


void DoMeasurePeriod(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasurePeriod levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1"/*, "SyncTable1"*/);
        CHECK(setupObjects.Valid());
        SITE firstSite = ActiveSites.Begin().GetValue();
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
                    FloatS1D site1Results = results[firstSite];
                    FloatS1D site1Expect = expVal[firstSite];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                    
                    FloatS1D site2Results = results[(SITE)(firstSite+1)];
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasurePeriod("Levels1", false);
}


TEST( MeasurePeriodOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasurePeriod("LevelsFailSite2", true);
}


void DoMeasureFrequency(const char* levels, bool oneSiteFails)
{
    IMPORT_UT_CONTEXT();
    std::cout << "DoMeasureFrequency levels = " << levels << ", oneSiteFails = " << oneSiteFails << std::endl;

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", levels, "PatternSetup1" /*, "SyncTable1"*/);
        CHECK(setupObjects.Valid());
        SITE firstSite = ActiveSites.Begin().GetValue();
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
                    FloatS1D site1Results = results[firstSite];
                    FloatS1D site1Expect = expVal[firstSite];
                    fail |= checkClose(site1Expect, site1Results, tolerance, numPins);
                    
                    FloatS1D site2Results = results[(SITE)(firstSite+1)];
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureFrequency("Levels1", false);
}

TEST( MeasureFrequencyOneSiteFails )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
        DoMeasureFrequency("LevelsFailSite2", true);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST( MeasureAllPatternWithoutMidLevels )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
                double tolerance = 1.0;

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
                double tolerance = 0.75;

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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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
TEST( MeasureDigitize )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("C01");
        PinML DrivePins("DrivePins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        }

        RunTime.SetActiveSites(savedSites);
        ////////////////////////////////////////////////////////////////////////
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


////////////////////////////////////////////////////////////////////////////////
//
TEST( Wait )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    // Execute this negative test if number of pair of PD3x and GX1 boards is 1 since error file only supports 1 pair
    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && numPairsOfBoards == 1 && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("C01");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
                BoolM1D results;

		results = TMU.Wait(measPins);
		CHECK_EQUAL(true, results);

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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
            DIGITAL.StartPattern(burstName, true);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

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
            // Advance the pattern to a CPU loop while FAIL_ON is enabled
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));  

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
                DIGITAL.SetVol(measPins, 0.0 V);
                DIGITAL.SetVil(DrivePins, 0.075 V);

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

            DIGITAL.SetVoh(measPins, 1.8 V);
            DIGITAL.SetVol(measPins, 1.2 V);
            DIGITAL.SetVil(DrivePins, 0.0 V);
            TIME.Wait(0.010);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            ////////////////////////////////////////////////////////////////////
            

            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
		DLOG.Functional(allPins, result, "Pattern result of MeasureFrequencyByCount");
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        }
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}

#if TEST_MeasureFrequencyByCountAutoBasePeriod
////////////////////////////////////////////////////////////////////////////////
TEST( MeasureFrequencyByCountAutoBasePeriod)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);


        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

	PatternSetup patSetup("PatternSetup2");
	if (patSetup.Valid())
	{
            std::cout << "Get Master Period: " << patSetup.GetMasterPeriodValue() << std::endl;
            std::cout << "Get Master Clock: " << patSetup.GetMasterClockValue() << std::endl;
	}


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
            DIGITAL.StartPattern(burstName, true);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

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


		FloatM1D resultsGate(measPins.GetNumPins());
		UnsignedM1D resultsPulse(measPins.GetNumPins());

                TMU.ReadGateTime(measPins, resultsGate, (FloatM1D) UTL_VOID);
                TMU.ReadPulseCount(measPins, resultsPulse, (UnsignedM1D) UTL_VOID);

		std::cout << "Gate Time: " << resultsGate << std::endl;
		std::cout << "Pulse Count: " << resultsPulse << std::endl;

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

            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

            //Advance the pattern to next CPU flag that utilizes FAIL_ON. FAIL_ON routine is not needed for this TEST macro.
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);        

            ////////////////////////////////////////////////////////////////////
            
            TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
//	    DLOG.Functional(allPins, result, "Pattern result of MeasureFrequencyByCountAutoBasePeriod");
            RunTime.Breakpoint("bp", " Auto Base - after datalog of burst.");
//            CHECK_EQUAL(TM_PASS, result); Catrina - to be fixed
           
        }

        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
// MeasureFrequencyByCount can use either VOH or VOL comparator
// the comparator can be specified by argument Edge of API call
//    void  UTL_TMU::SetTrigger (const PinML&  pins, const PinML& TriggerPins, const TMUTriggerTypeS& Type,  const TMUEdgeTypeS& Edge)
// TriggerPins any valid PD3x pins
TEST( MeasureFrequencyByCountLoHiComparators )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML trigPins("RefPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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

                TMU.SetTrigger (measPins, trigPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim()) results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., ... )\n", __LINE__);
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

                TMU.SetTrigger(measPins, trigPins, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE);
                TMU.MeasureFrequencyByCount(measPins, nPulseCount, patternFrequency, results, (FloatM1D) UTL_VOID);

                if (isSim())
                    results = expVal;

                fail |= checkClose(expVal, results, tolerance, numPins);

                if (option.get(OPTION::Verbose) >= 1 || fail)
                {
                    printf("%4d : Frequency (..., ... )\n", __LINE__);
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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        }
        TMU.Disconnect(allPins);

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


////////////////////////////////////////////////////////////////////////////////
//
TEST( ReadGateTime )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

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
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

        //Advance the pattern to next CPU flag that utilizes FAIL_ON. FAIL_ON routine is not needed for this TEST macro.
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);    

        
        TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);
        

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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2" /*, "SyncTable1"*/);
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
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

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
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

            //Advance the pattern to next CPU flag that utilizes FAIL_ON. FAIL_ON routine is not needed for this TEST macro.
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);    

            TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
//            CHECK_EQUAL(TM_PASS, result); Catrina - to be fixed
            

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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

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
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));

            //Advance the pattern to next CPU flag that utilizes FAIL_ON. FAIL_ON routine is not needed for this TEST macro.
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false); 
  
            {
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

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

            TMU.SetTimeout(0.2);
            TMU.Initialize(measPins);

            TMU.SetInvalidMeasureValue(measPins, noMeasure);
            TMU.SetPeriodMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);

            TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPat2");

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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.SetTimeout(2);
        TMU.Disconnect(allPins);
        DIGITAL.DisconnectSyncRefs();
        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif
////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST( MeasurePeriodPinTrig )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {
        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(measPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable2");
        CHECK(setupObjects.Valid());

        StringS burstName("PatternBurstRFPinTrig");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefTrigger("SyncRowPin1", "TrigPin", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); 

        ////////////////////////////////////////////////////////////////////////
        // Measure

        {
            int numPins = measPins.GetNumPins();
            int numSites = 1;
            int numSamples = 4;

            double noMeasure = 999999.0;

            FloatM1D results(measPins.GetNumPins(), 0.0);
            FloatM1D expVal(measPins.GetNumPins(), 0.0001);

            TMU.SetTimeout(0.2);
            TMU.Initialize(measPins);

            TMU.SetInvalidMeasureValue(measPins, noMeasure);
            TMU.SetPeriodMeasure(measPins, 0.0, TMU_RISING_EDGE, numSamples);

            TMU.SetTrigger(measPins, TMU_TRIGGER_ON_SYNCREF, "SyncRowPin1");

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
                TMResultM result = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK_EQUAL(TM_PASS, result);
            }

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        TMU.SetTimeout(2);
        TMU.Disconnect(measPins);
        DIGITAL.DisconnectSyncRef("SyncRowPin1");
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

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        TMU.Connect(allPins, TMU_DIGITAL_TO_DUT);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1" /*, "SyncTable1"*/);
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
TEST( TmuTiggersAndFunctionalCompare )
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str()) || BoolS("EnableAll")) && DBDone && !systemFail)
    {

        PinML allPins("AllPins");
        PinML measPins("MeasPins");
        PinML DrivePins("DrivePins");

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState(DrivePins, DIGITAL_DRV_STATE_LOW);

        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        {
            TMU.Connect(measPins, TMU_DIGITAL_TO_DUT);
            DIGITAL.SetCompareMode(allPins, DIGITAL_CMP_MODE_PATTERN);

            ////////////////////////////////////////////////////////////////////
           

            {
                StringS burstName("PatternBurstFuncCompareFail");
                TMResultM expectResult = TM_FAIL;
                TMResultM result = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
                //DLOG.Functional(allPins, result, UTL_VOID, UTL_VOID, UTL_VOID, 0, ER_FAIL);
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

                        CHECK_EQUAL(".....F...", patternPinInfo.DatalogChar[site][0]);
                        CHECK_EQUAL("......F..", patternPinInfo.DatalogChar[site][1]);
                        CHECK_EQUAL("......FFF", patternPinInfo.DatalogChar[site][2]);
                    }
                }
            }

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
                        CHECK_EQUAL(".........", patternPinInfo.DatalogChar[site][0]);
                    }
                }
             }
        }
        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}


////////////////////////////////////////////////////////////////////////////////
// End the test with Tmu Connected and check on the next program start that it stays connected
TEST(LeaveTmuConnected)
{
    TMU.Connect(PinML("AllPins"), TMU_DIGITAL_TO_DUT);
} 

