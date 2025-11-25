#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include <config/phx_gx1/GX1Globals.h>
#include "testerbus/manager/TesterBusIf.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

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
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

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
namespace {
    bool systemFail = false;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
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
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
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
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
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

//------------------------------------------------------------------------------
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
    static bool val = UTL::SYS.GetProgramFileName().Length() == 0;
    return val;
}

////////////////////////////////////////////////////////////////////////////////
bool getBoolVariable(const char* name)
{
    BoolM result(false);
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = expr.GetBoolValue();
        }
    }
    return result == true;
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
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if ((getBoolVariable(mTestName.c_str())) && (!systemFail))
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
        if (getBoolVariable(mTestName.c_str()))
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

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
bool compareData(UnsignedM1D& expectData, UnsignedM1D& actualData, uint32_t mask = 0xFFFFFFFF)
{
    uint result = expectData.GetSize() == actualData.GetSize();

    uint32_t numWords = min(expectData.GetSize(), actualData.GetSize());
    if (!isSim())
    {
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()) && (result == true); ++siteItr)
        {
            uint32_t printLimit = 1024;
            SITE site = *siteItr;
            for (uint32_t wordNo = 0; (wordNo < numWords) && (result == true); wordNo++)
            {
                uint32_t expectWord = mask & expectData[site][wordNo];
                uint32_t actualWord = mask & actualData[site][wordNo];
                if (expectWord != actualWord)
                {
                    result = false;
                }
            }
        }
    }

    if (result == false)
    {
        printf("\nData Compare\n\n");

        printf("Site WordNo   expect                            actual                            diff\n");
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            uint32_t printLimit = 64;

            SITE site = *siteItr;

            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                uint32_t expectWord = mask & expectData[site][wordNo];
                uint32_t actualWord = mask & actualData[site][wordNo];
                uint32_t diffWord = expectWord ^ actualWord;

                if (!printLimit)
                {
                    printf("more ...\n");
                    break;
                }
                else
                {
                    if (expectWord != actualWord)
                    {
                        printf("%4d%7d   ", site, wordNo);

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (expectWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("  ");

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (actualWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("  ");

                        for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                        {
                            uint32_t bit = (diffWord >> (31 - bitNo)) & 0x00000001;
                            printf("%d", bit);
                        }
                        printf("\n");

                        printLimit--;
                    }
                }
            }
            printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
        }

    }

    return result;
}

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

////////////////////////////////////////////////////////////////////////////////
uint32_t calculateBitMask(const PinML& pinML)
{

    uint32_t mask = 0;
    uint32_t bitNo = 0;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(getHwAttr());
    //iPins.DisableInvalidPins();

    SiteIter siteIter = ActiveSites.Begin();
    SITE siteNo = siteIter.GetValue();

    for (bitNo = 0; bitNo < numPins; bitNo++)
    {
        const utl_PinSRec& pinSrec = iPins.GetFilteredPinRec(siteNo, numPins - bitNo - 1);

        if (pinSrec.Valid())
        {
            mask |= (1 << bitNo);
        }
    }

    return mask;
}

////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
TEST(Info)
{
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Loaded  Sites = " << LoadedSites << endl;
    cout << endl;
}

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);
    if (getBoolVariable(testName.c_str()))
    {
        FloatM LoLimit(1), HiLimit(6);
        FloatS FI1(1 mA), FI2(25 mA);
        TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
        CHECK(CheckEven == TM_PASS);
        TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
        CHECK(CheckOdd == TM_PASS);
        if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
            systemFail = true;
        }
        ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    }
}

////////////////////////////////////////////////////////////////////////////////
#if 1

TEST(MtdBurst)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());


        ////////////////////////////////////////////////////////////////////////////
        if (isOnTester()) DIGITAL.SetTimeout(2);
        else DIGITAL.SetTimeout(0.0);

        ////////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////////
        {
            TMResultM expectResult = TM_PASS;
            TMResultM result = DIGITAL.TestPattern("Burst1", false, expectResult);
            CHECK_EQUAL(expectResult, result);

        }

        ////////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCycles = 30;
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        BREAKPOINT("ATP");
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////

#if 1

TEST(MtdDspSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        if (isOnTester()) DIGITAL.SetTimeout(2);
        else DIGITAL.SetTimeout(0.0);

        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        UnsignedM expectCycles = 325;
        UnsignedM expectFails = 0;
        uint32_t maxWords = 32;
        UnsignedM wordCount = 0;

        UnsignedM1D sendDataA(maxWords);
        UnsignedM1D sendDataB(maxWords);
        UnsignedM1D sendDataC(maxWords);
        UnsignedM1D compDataA(maxWords);
        UnsignedM1D compDataB(maxWords);
        UnsignedM1D compDataC(maxWords);
        UnsignedM1D captData(maxWords);

        uint32_t bitMask = calculateBitMask("InPinsA") & calculateBitMask("OutPinsA");

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendDataA[site][(i + 1) % maxWords] = value;
                compDataA[site][(i + 1) % maxWords] = value;

                sendDataB[site][(i + 2) % maxWords] = value;
                compDataB[site][(i + 2) % maxWords] = value;

                sendDataC[site][(i + 3) % maxWords] = value;
                compDataC[site][(i + 3) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.DefineParallelSend("InPinsA", "DspSendA", "DspRefA", "DspGroupA", maxWords);
        DIGITAL.DefineParallelSend("OutPinsA", "DspCompA", "DspRefA", "DspGroupA", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsA", "CaptA", "CaptRefA", maxWords);

        DIGITAL.LoadSend("DspSendA", sendDataA);
        DIGITAL.LoadSend("DspCompA", compDataA);

        DIGITAL.StartCapture("CaptA");
        DIGITAL.StartSend("DspSendA");

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.DefineParallelSend("InPinsB", "DspSendB", "DspRefB", "DspGroupB", maxWords);
        DIGITAL.DefineParallelSend("OutPinsB", "DspCompB", "DspRefB", "DspGroupB", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsB", "CaptB", "CaptRefB", maxWords);

        DIGITAL.LoadSend("DspSendB", sendDataB);
        DIGITAL.LoadSend("DspCompB", compDataB);

        DIGITAL.StartCapture("CaptB");
        DIGITAL.StartSend("DspSendB");

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.DefineParallelSend("InPinsC", "DspSendC", "DspRefC", "DspGroupC", maxWords);
        DIGITAL.DefineParallelSend("OutPinsC", "DspCompC", "DspRefC", "DspGroupC", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsC", "CaptC", "CaptRefC", maxWords);

        DIGITAL.LoadSend("DspSendC", sendDataC);
        DIGITAL.LoadSend("DspCompC", compDataC);

        DIGITAL.StartCapture("CaptC");
        DIGITAL.StartSend("DspSendC");

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        ////////////////////////////////////////////////////////////////////////////
        {
            TMResultM expectResult = TM_PASS;
            TMResultM result = DIGITAL.TestPattern("Burst2", false, expectResult);
            CHECK_EQUAL(expectResult, result);

        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain A
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptA");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptA", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptA", captData, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(true, compareData(sendDataA, captData, bitMask));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain B
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptB");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptB", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptB", captData, UTL_VOID);

            if (isOnTester())
            {

                CHECK_EQUAL(true, compareData(sendDataB, captData, bitMask));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain C
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptC");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptC", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptC", captData, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(true, compareData(sendDataC, captData, bitMask));
            }
        }

        BREAKPOINT("ATP");
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////

#if 1

TEST(MtdRegSend)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        if (isOnTester()) DIGITAL.SetTimeout(2);
        else DIGITAL.SetTimeout(0.0);

        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        UnsignedM expectCycles = 97;
        UnsignedM expectFails = 0;
        uint32_t maxWords = 32;
        UnsignedM wordCount = 0;

        UnsignedM1D sendDataA(maxWords);
        UnsignedM1D sendDataB(maxWords);
        UnsignedM1D sendDataC(maxWords);
        UnsignedM1D compDataA(maxWords);
        UnsignedM1D compDataB(maxWords);
        UnsignedM1D compDataC(maxWords);
        UnsignedM1D captData(maxWords);

        uint32_t bitMask = calculateBitMask("InPinsA") & calculateBitMask("OutPinsA");

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendDataA[site][(i + 1) % maxWords] = value;
                compDataA[site][(i + 1) % maxWords] = value;

                sendDataB[site][(i + 2) % maxWords] = value;
                compDataB[site][(i + 2) % maxWords] = value;

                sendDataC[site][(i + 3) % maxWords] = value;
                compDataC[site][(i + 3) % maxWords] = value;
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.DefineParallelSend("InPinsA", "RegSendA", "RegRefA", "RegGroupA", maxWords);
        DIGITAL.DefineParallelSend("OutPinsA", "RegCompA", "RegRefA", "RegGroupA", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsA", "CaptA", "CaptRefA", maxWords);

        DIGITAL.LoadSend("RegSendA", sendDataA);
        DIGITAL.LoadSend("RegCompA", compDataA);

        DIGITAL.StartCapture("CaptA");
        DIGITAL.StartSend("RegSendA");

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.DefineParallelSend("InPinsB", "RegSendB", "RegRefB", "RegGroupB", maxWords);
        DIGITAL.DefineParallelSend("OutPinsB", "RegCompB", "RegRefB", "RegGroupB", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsB", "CaptB", "CaptRefB", maxWords);

        DIGITAL.LoadSend("RegSendB", sendDataB);
        DIGITAL.LoadSend("RegCompB", compDataB);

        DIGITAL.StartCapture("CaptB");
        DIGITAL.StartSend("RegSendB");

        //////////////////////////////////////////////////////////////////////
        DIGITAL.DefineParallelSend("InPinsC", "RegSendC", "RegRefC", "RegGroupC", maxWords);
        DIGITAL.DefineParallelSend("OutPinsC", "RegCompC", "RegRefC", "RegGroupC", maxWords);
        DIGITAL.DefineParallelCapture("OutPinsC", "CaptC", "CaptRefC", maxWords);

        DIGITAL.LoadSend("RegSendC", sendDataC);
        DIGITAL.LoadSend("RegCompC", compDataC);

        DIGITAL.StartCapture("CaptC");
        DIGITAL.StartSend("RegSendC");

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("BTP");

        {
            TMResultM expectResult = TM_PASS;
            TMResultM result = DIGITAL.TestPattern("Burst3", false, expectResult);
            CHECK_EQUAL(expectResult, result);
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain A
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptA");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptA", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptA", captData, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(true, compareData(sendDataA, captData, bitMask));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain B
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptB");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptB", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptB", captData, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(true, compareData(sendDataB, captData, bitMask));
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Domain C
        {
            BoolM timeout = DIGITAL.WaitForCapture("CaptC");
            CHECK_EQUAL(false, timeout.AnyEqual(true));

            DIGITAL.ReadCaptureWordCount("CaptC", wordCount, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(maxWords, wordCount);
            }

            DIGITAL.ReadCapture("CaptC", captData, UTL_VOID);

            if (isOnTester())
            {
                CHECK_EQUAL(true, compareData(sendDataC, captData, bitMask));
            }
        }

        BREAKPOINT("ATP");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

    }
}
#endif



////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(CleanUp)
{
}
#endif
/////////////////////////////// Done ///////////////////////////////////////////

