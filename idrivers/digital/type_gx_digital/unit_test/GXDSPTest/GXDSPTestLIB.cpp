#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif



#include <unit_test/LtxUtso.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include <config/phx_gx1/GX1Globals.h>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GXDSPTestDebug.cpp"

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

#undef  V
#define V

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

////////////////////////////////////////////////////////////////////////////////
uint32_t calcCrc(uint8_t* ptr, uint32_t len, uint32_t crc = 0xFFFFFFFF)
{
    while (len--)
    {
        crc = crc ^ *ptr++;
        for (int i = 0; i < 8; i++)
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
    }

    return crc;
}

////////////////////////////////////////////////////////////////////////////////
UnsignedM calcCrc(UnsignedM1D data, uint32_t len, UnsignedM crc = 0)
{
    UnsignedM newCrc;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = *it;

        uint32_t* startPtr;
        uint32_t* endPtr;    // unused variable;

        data[siteNo].GetPointers(startPtr, endPtr);
        newCrc[siteNo] = calcCrc((uint8_t*) startPtr, len * 4, crc[siteNo]);
    }

    return newCrc;
}

////////////////////////////////////////////////////////////////////////////////
uint32_t calculateBitMask(const PinML& pinML)
{

    uint32_t mask = 0;
    uint32_t bitNo = 0;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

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
TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    PrintTestName();

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS))
    {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE);  // To ensure PWT objects get executed

}

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(SimpleBurst)
{
    PrintTestName();

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS, DIGITAL.TestPattern("SimpleBurst", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 16;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        BREAKPOINT("AfterTest", 1);
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
//
TEST(ParallelDspSend1)
{
    PrintTestName();

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 8;

        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend("InPins1", "DspRef", maxWords);
        DIGITAL.DefineParallelSend("InPins1", "DspSend", "DspRef", "DspGroup1", maxWords);

        UnsignedM1D sendData(maxWords);

        ////////////////////////////////////////////////////////////////////////
        sendData.Clear();
        sendData.Resize(maxWords);

        // Walking One's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo);
        }

        DIGITAL.LoadSend("DspRef", sendData);

        ////////////////////////////////////////////////////////////////////////
        sendData.Clear();
        sendData.Resize(maxWords);

        // Walking Zeros's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, ((uint32_t) 0xFFFF7F7F) >> wordNo);
        }

        DIGITAL.LoadSend("DspSend", sendData);

        StringS1D names(2);
        names[0] = "DspRef";
        names[1] = "DspSend";

        DIGITAL.StartSend(names);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("ParallelDspSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 566;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);
        DIGITAL.ClearAllSends();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- Pattern
TEST(ParallelCapture1)
{
    PrintTestName();

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t maxWords = 256;
        PinML captPins = "OutPins1+OutPins2+OutPins3+OutPins4";

        DIGITAL.ClearAllCaptures();
        DIGITAL.DefineParallelCapture(captPins, "CaptRef", maxWords);
        DIGITAL.StartCapture(StringS1D(1, "CaptRef"));

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("ParallelCapture1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 280;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("CaptRef")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("CaptRef", wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read whole capture
        {
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                uint32_t value = (wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24);
                sendData.SetValue(wordNo, value);
            }

            DIGITAL.ReadCapture("CaptRef", captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask(captPins)));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read some number of capture words  from offset
        {
            uint32_t offset = maxWords / 4;
            uint32_t num = maxWords / 2;

            UnsignedM1D captData;
            UnsignedM1D sendData(num);

            for (uint32_t wordNo = offset; wordNo < offset + num; wordNo++)
            {
                uint32_t value = (wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24);
                sendData.SetValue(wordNo - offset, value);
            }

            DIGITAL.ReadCapture("CaptRef", offset, num, captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask(captPins)));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read single capture word from offset
        {
            uint32_t offset = maxWords / 2;
            uint32_t num = 1;

            UnsignedM1D captData;
            UnsignedM1D sendData(num);

            for (uint32_t wordNo = offset; wordNo < offset + num; wordNo++)
            {
                uint32_t value = (wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24);
                sendData.SetValue(wordNo - offset, value);
            }

            DIGITAL.ReadCapture("CaptRef", offset, num, captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask(captPins)));
        }

        ////////////////////////////////////////////////////////////////////////

        BREAKPOINT("AfterTest", 1);
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- Pattern
TEST(SerialLsbCapture1)
{
    PrintTestName();

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineSerialCapture("P001", "Capt", "CaptRef", maxWords, wordSize, WORD_LSB_FIRST);
        DIGITAL.StartCapture("Capt");

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialLsbCapture1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1048;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read whole capture
        {
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            // walking one's
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << wordNo);
            }

            DIGITAL.ReadCapture("Capt", captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read number of captured words from offset
        {
            uint32_t offset = maxWords / 4;
            uint32_t num = maxWords / 2;

            UnsignedM1D captData;
            UnsignedM1D sendData(num);

            for (uint32_t wordNo = offset; wordNo < offset + num; wordNo++)
            {
                sendData.SetValue(wordNo - offset, 1 << wordNo);
            }

            DIGITAL.ReadCapture("Capt", offset, num, captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- Pattern
TEST(SerialMsbCapture1)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineSerialCapture("P001", "Capt", "CaptRef", maxWords, wordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture("Capt");

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialMsbCapture1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1048;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        // Read whole capture
        {
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            // walking one's
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << ((uint32_t) wordSize - wordNo - 1));
            }

            DIGITAL.ReadCapture("Capt", captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- DspSend
TEST(ParallelDspSend2)
{
    PrintTestName();

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);

        // Walking One's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo);
        }

        DIGITAL.ClearAllSends();

        DIGITAL.DefineParallelCapture("OutPins", "Capt", "CaptRef", maxWords);
        DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", maxWords);

        DIGITAL.StartCapture("Capt");
        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.StartSend("DspSend");

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("ParallelDspSend2", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 286;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ReadCapture("Capt", captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask("InPins") & calculateBitMask("OutPins")));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Parallel  Capture <- Serial WORD_LSB_FIRST DspSend
TEST(SerialDspSend1)
{
    PrintTestName();

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);
        uint32_t expectWords = maxWords * wordSize;
        UnsignedM1D expectData(expectWords);

        // Walking one's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo);
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture("P001", "Capt", "CaptRef", expectWords);
        DIGITAL.DefineSerialSend("P000", "DspSend", "DspRef", maxWords, wordSize, WORD_LSB_FIRST);

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.StartCapture("Capt");
        DIGITAL.LoadSend("DspSend", sendData);

        StringS1D sendNames;

        sendNames.Resize(1);
        sendNames[0] = "DspSend";

        DIGITAL.StartSend(sendNames);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialDspSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1278;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, expectWords);
            VERBOSE_CHECK(checkEqual(expectWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            for (uint32_t bitNo = 0; bitNo < wordSize; bitNo++)
            {
                for (uint32_t wordNo = 0; wordNo < wordSize; wordNo++)
                {
                    expectData.SetValue(bitNo * wordSize + wordNo, bitNo == wordNo);
                }
            }

            DIGITAL.ReadCapture("Capt", captData, expectData);
            VERBOSE_CHECK(checkEqual(expectData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Parallel  Capture <- Serial WORD_MSB_FIRST DspSend
TEST(SerialDspSend2)
{
    PrintTestName();

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////

        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);
        uint32_t expectWords = maxWords * wordSize;
        UnsignedM1D expectData(expectWords);

        // Walking one's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << (maxWords - wordNo - 1));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture("P001", "Capt", "CaptRef", expectWords);
        DIGITAL.StartCapture("Capt");

        DIGITAL.DefineSerialSend("P000", "DspSend", "DspRef", "DspGroup", maxWords, wordSize, WORD_MSB_FIRST);
        DIGITAL.LoadSend("DspSend", sendData);

        StringS1D sendNames;
        sendNames.Resize(1);
        sendNames[0] = "DspSend";

        DIGITAL.StartSend(sendNames);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialDspSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1278;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, expectWords);
            VERBOSE_CHECK(checkEqual(expectWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            for (uint32_t bitNo = 0; bitNo < wordSize; bitNo++)
            {
                for (uint32_t wordNo = 0; wordNo < wordSize; wordNo++)
                {
                    expectData.SetValue(bitNo * wordSize + wordNo, bitNo == wordNo);
                }
            }

            DIGITAL.ReadCapture("Capt", captData, expectData);
            VERBOSE_CHECK(checkEqual(expectData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

}
#endif

//qqq
/////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(ParallelRegSend1)
{
    PrintTestName();

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////

        uint32_t maxWords = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);

        // Walking Zeros's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, ~(1 << wordNo));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture("OutPins", "Capt", "CaptRef", maxWords);
        DIGITAL.DefineParallelSend("InPins", "RegSend", "RegRef", maxWords);

        DIGITAL.LoadSend("RegSend", sendData);

        DIGITAL.StartCapture("Capt");
        DIGITAL.StartSend("RegSend");

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("ParallelRegSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1055;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ReadCapture("Capt", captData, sendData);
            VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask("InPins") & calculateBitMask("OutPins")));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(SerialRegSend1)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);
        uint32_t expectWords = maxWords * wordSize;
        UnsignedM1D expectData(expectWords);

        // Walking one's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << wordNo);
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture("P001", "Capt", "CaptRef", expectWords);
        DIGITAL.DefineSerialSend("P000", "RegSend", "RegRef", maxWords, wordSize, WORD_LSB_FIRST);

        DIGITAL.StartCapture("Capt");
        DIGITAL.LoadSend("RegSend", sendData);

        StringS1D sendNames;

        sendNames.Resize(1);
        sendNames[0] = "RegSend";

        DIGITAL.StartSend(sendNames);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialRegSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1055;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, expectWords);
            VERBOSE_CHECK(checkEqual(expectWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            for (uint32_t bitNo = 0; bitNo < wordSize; bitNo++)
            {
                for (uint32_t wordNo = 0; wordNo < wordSize; wordNo++)
                {
                    expectData.SetValue(bitNo * wordSize + wordNo, bitNo == wordNo);
                }
            }

            DIGITAL.ReadCapture("Capt", captData, expectData);
            VERBOSE_CHECK(checkEqual(expectData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(SerialRegSend2)
{
    PrintTestName();

    if (!systemFail)
    {
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 32;
        uint32_t wordSize = 32;
        UnsignedM1D captData;
        UnsignedM1D sendData(maxWords);
        uint32_t expectWords = maxWords * wordSize;
        UnsignedM1D expectData(expectWords);

        // Walking one's
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 1 << (maxWords - wordNo - 1));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture("P001", "Capt", "CaptRef", expectWords);
        DIGITAL.StartCapture("Capt");

        DIGITAL.DefineSerialSend("P000", "RegSend", "RegRef", "RegGroup", maxWords, wordSize, WORD_MSB_FIRST);
        DIGITAL.LoadSend("RegSend", sendData);

        StringS1D sendNames;

        sendNames.Resize(1);

        sendNames[0] = "RegSend";

        DIGITAL.StartSend(sendNames);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialRegSend2", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM expectCounter = 1055;
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
            VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount("Capt", wordCount, expectWords);
            VERBOSE_CHECK(checkEqual(expectWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            for (uint32_t bitNo = 0; bitNo < wordSize; bitNo++)
            {
                for (uint32_t wordNo = 0; wordNo < wordSize; wordNo++)
                {
                    expectData.SetValue(bitNo * wordSize + wordNo, bitNo == wordNo);
                }
            }

            DIGITAL.ReadCapture("Capt", captData, expectData);
            VERBOSE_CHECK(checkEqual(expectData, captData, 0xFFFFFFFF));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Serial Capture <- Serial Dsp Send (4-128 bit). WORD_LSB_FIRST
TEST(SerialLsbCapture2)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////

        vector<uint32_t> testParams;

        for (uint32_t numBits = 4; numBits <= 128; numBits++)
        {
            testParams.push_back(numBits);
        }

        uint32_t numTests = testParams.size();

        for (uint32_t testNo = 0; testNo < numTests; testNo++)
        {

            uint32_t numBits = testParams[testNo];
            uint32_t numWords = 1024 / numBits;
            uint32_t wordSize = (numBits + 31) / 32;
            ////////////////////////////////////////////////////////////////////

            UnsignedM1D captData;
            UnsignedM1D sendData(numWords * wordSize);
            UnsignedM1D expectData(numWords * wordSize);

            //
            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                int bitNo = wordNo % numBits;
                for (uint32_t offset = 0; offset < wordSize; offset++)
                {
                    if (bitNo >= 32) sendData.SetValue(wordNo * wordSize + offset, -1);
                    else if (bitNo > 0) sendData.SetValue(wordNo * wordSize + offset, uint32_t(1 << bitNo) - 1);
                    else sendData.SetValue(wordNo * wordSize + offset, 0);
                    bitNo -= 32;
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();

            DIGITAL.DefineSerialCapture("P001", "Capt", "CaptRef", numWords, numBits, WORD_LSB_FIRST);
            DIGITAL.DefineSerialSend("P000", "RegSend", "RegRef", numWords, numBits, WORD_LSB_FIRST);

            DIGITAL.StartCapture("Capt");
            DIGITAL.LoadSend("RegSend", sendData);

            StringS1D sendNames;

            sendNames.Resize(1);
            sendNames[0] = "RegSend";

            DIGITAL.StartSend(sendNames);

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);
                VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialLsbCapture2", false, TM_PASS)));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCounter = 1055;
                UnsignedM actualCounter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
            }

            ////////////////////////////////////////////////////////////////////
            {
                VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, numWords);
                VERBOSE_CHECK(checkEqual(numWords, wordCount));
            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture("Capt", captData, sendData);
                VERBOSE_CHECK(checkEqual(sendData, captData, 0xFFFFFFFF));
            }

            BREAKPOINT("AfterTest", 1);
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Serial Capture <- Serial Dsp Send (4-128 bit). WORD_MSB_FIRST
TEST(SerialMsbCapture2)
{
    PrintTestName();

    if (!systemFail)
    {
        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        vector<uint32_t> testParams;

        for (uint32_t numBits = 4; numBits <= 128; numBits++)
        {
            testParams.push_back(numBits);
        }

        uint32_t numTests = testParams.size();

        for (uint32_t testNo = 0; testNo < numTests; testNo++)
        {

            uint32_t numBits = testParams[testNo];
            uint32_t numWords = 1024 / numBits;
            uint32_t wordSize = (numBits + 31) / 32;

            UnsignedM1D captData;
            UnsignedM1D sendData(numWords * wordSize);
            UnsignedM1D expectData(numWords * wordSize);

            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                int bitNo = wordNo % numBits;
                for (uint32_t offset = 0; offset < wordSize; offset++)
                {
                    if (bitNo >= 32) sendData.SetValue(wordNo * wordSize + offset, -1);
                    else if (bitNo > 0) sendData.SetValue(wordNo * wordSize + offset, uint32_t(1 << bitNo) - 1);
                    else sendData.SetValue(wordNo * wordSize + offset, 0);

                    bitNo -= 32;
                }
            }

            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();

            DIGITAL.DefineSerialCapture("P001", "Capt", "CaptRef", numWords, numBits, WORD_MSB_FIRST);
            DIGITAL.DefineSerialSend("P000", "RegSend", "RegRef", numWords, numBits, WORD_MSB_FIRST);

            DIGITAL.StartCapture("Capt");
            DIGITAL.LoadSend("RegSend", sendData);

            StringS1D sendNames;

            sendNames.Resize(1);
            sendNames[0] = "RegSend";

            DIGITAL.StartSend(sendNames);

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);
                VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SerialMsbCapture2", false, TM_PASS)));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCounter = 1055;
                UnsignedM actualCounter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
            }

            ////////////////////////////////////////////////////////////////////
            {
                VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, numWords);
                VERBOSE_CHECK(checkEqual(numWords, wordCount));
            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture("Capt", captData, sendData);
                VERBOSE_CHECK(checkEqual(sendData, captData, 0xFFFFFFFF));
            }

            ////////////////////////////////////////////////////////////////////
            BREAKPOINT("AfterTest", 1);

        }
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
//
struct ParallelRegSendAndCaptureInCpuLoopParams
{
    uint32_t type;
    uint32_t numPins;
    PinML sendPins;
    StringS sendName;
    UnsignedM1D sendData;
    StringS captName;
    PinML captPins;
    UnsignedM1D expectData;
};

TEST(ParallelRegSendAndCaptureInCpuLoop)
{
    PrintTestName();

    if (!systemFail)
    {
        map<uint32_t, ParallelRegSendAndCaptureInCpuLoopParams> params;

        uint32_t numLoops = 10;
        uint32_t maxWords = 32;
        uint32_t numPins;
        UnsignedM1D captData;
        ////////////////////////////////////////////////////////////////////////
        UnsignedM expectCycles = 55;
        UnsignedM wordCount = 0;

        TMResultM result = TM_PASS;
        BoolM timeout = false;
        BoolM status = true;
        UnsignedM counter = 0;

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // It should be OK to execute burst that has DSP references even if Send and Capture
        // are not defined and armed.
        // There shouldn't be any error messages
        if (isSim())
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("ParallelRegSend1", false, TM_PASS)));
        }

        ////////////////////////////////////////////////////////////////////////
        // Preparing Test Params

        uint32_t waveformNo = 0;
        ////////////////////////////////////////////////////////////////////////
        waveformNo = 0;

        params[waveformNo].sendName = "RegSend_0";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, ((wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24)) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        waveformNo = 1;

        params[waveformNo].sendName = "RegSend_0";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (uint32_t(1 << (wordNo % params[waveformNo].numPins)) - 1) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        waveformNo = 2;

        params[waveformNo].sendName = "RegSend_1";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_1";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (~(uint32_t(1 << (wordNo % params[waveformNo].numPins)) - 1)) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        waveformNo = 3;

        params[waveformNo].sendName = "RegSend_2";
        params[waveformNo].sendPins = "InPins1";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_2";
        params[waveformNo].captPins = "OutPins1";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (1 << (wordNo % params[waveformNo].numPins)) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        for (map<uint32_t, ParallelRegSendAndCaptureInCpuLoopParams>::iterator it = params.begin(); it != params.end(); ++it)
        {
            DIGITAL.DefineParallelCapture(it->second.captPins, it->second.captName, "CaptRef", maxWords);
            DIGITAL.DefineParallelSend(it->second.sendPins, it->second.sendName, "RegRef", maxWords);
        }

        ////////////////////////////////////////////////////////////////////////
        // Prologue
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Arming register send capture before statring burst

        waveformNo = 0;

        DIGITAL.StartCapture(params[waveformNo].captName);
        DIGITAL.LoadSend(params[waveformNo].sendName, params[waveformNo].sendData);
        DIGITAL.StartSend(params[waveformNo].sendName);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.SetJSRIAddress(StringM("s2pat71.Label1"));

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_NOTEST,DIGITAL.TestPattern("ParallelRegSendAndCaptureInCpuLoop", false, TM_NOTEST)));
        }

        ////////////////////////////////////////////////////////////////////////
        // Loops
        ////////////////////////////////////////////////////////////////////////
        for (uint32_t loopNo = 0; loopNo < numLoops; loopNo++)
        {

            dprintf("   %d. Waveform No = %d; Send Name =  %s; Capture Name = %s; Num Pins = %d\n", loopNo, waveformNo, (const char*) params[waveformNo].sendName, (const char*) params[waveformNo].captName, params[waveformNo].sendPins.GetNumPins());

            ////////////////////////////////////////////////////////////////////
            if (0)  // WaitForCapture before CPU LOOP
            {
                VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture(params[waveformNo].captName)));
            }

            if (!isSim())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM actualCounter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCycles);
                VERBOSE_CHECK(checkEqual(expectCycles, actualCounter));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount(params[waveformNo].captName, wordCount, maxWords);
                VERBOSE_CHECK(checkEqual(maxWords, wordCount));
            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture(params[waveformNo].captName, captData, params[waveformNo].sendData);
                uint32_t compareMask = calculateBitMask(params[waveformNo].sendPins) & calculateBitMask(params[waveformNo].captPins);
                int32_t result;
                VERBOSE_CHECK(result = checkEqual(params[waveformNo].sendData, captData, compareMask));
                BREAKPOINT("AfterTest", result);
            }

            ////////////////////////////////////////////////////////////////////
            // Arm again

            waveformNo = (loopNo + 1) % params.size();

            DIGITAL.StartCapture(params[waveformNo].captName);
            DIGITAL.LoadSend(params[waveformNo].sendName, params[waveformNo].sendData);
            DIGITAL.StartSend(params[waveformNo].sendName);

            expectCycles += 33;

            DIGITAL.SetJSRIAddress(StringM("s2pat71.Label1"));

            ////////////////////////////////////////////////////////////////////

            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        }

        ////////////////////////////////////////////////////////////////////////
        // Epilogue
        ////////////////////////////////////////////////////////////////////////
        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
        }

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        ////////////////////////////////////////////////////////////////////////
        {
            result = DIGITAL.WaitForPatternResult(TM_PASS);
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM actualCounter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCycles);
            VERBOSE_CHECK(checkEqual(expectCycles, actualCounter));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture(params[waveformNo].captName)));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM wordCount;
            DIGITAL.ReadCaptureWordCount(params[waveformNo].captName, wordCount, maxWords);
            VERBOSE_CHECK(checkEqual(maxWords, wordCount));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ReadCapture(params[waveformNo].captName, captData, params[waveformNo].sendData);
            uint32_t compareMask = calculateBitMask(params[waveformNo].sendPins) & calculateBitMask(params[waveformNo].captPins);
            VERBOSE_CHECK(checkEqual(params[waveformNo].sendData, captData, compareMask));
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        if (isSim()) DIGITAL.AbortPattern();

        // It should be OK to execute burst that does not have DSP references even if Reg Send and Capture were
        // armed in Park/CPU loop in the previous burst
        // There shouldn't be any error messages
        if (isSim())
        {
            DIGITAL.SetTimeout(2);
            VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("SimpleBurst", false, TM_PASS)));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

#if 1

struct ParallelRegSendAndCaptureWithFlushParams
{
    uint32_t numPins;
    PinML sendPins;
    StringS sendName;
    UnsignedM1D sendData;

    StringS captName;
    PinML captPins;
    UnsignedM1D expectData;
};

TEST(ParallelRegSendAndCaptureWithFlush)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        map<uint32_t, ParallelRegSendAndCaptureWithFlushParams> params;

        UnsignedM expectedCrc = 0;
        uint32_t numLoops = 16;
        uint32_t maxWords = 32;
        uint32_t maxCaptWords = (numLoops + 1) * maxWords;
        uint32_t numPins;
        ////////////////////////////////////////////////////////////////////////////
        UnsignedM expectCycles = 55;
        UnsignedM wordCount = 0;

        TMResultM result = TM_PASS;
        BoolM timeout = false;
        BoolM status = true;
        UnsignedM counter = 0;

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////////
        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        // It should be OK to execute burst that has DSP references even if Send and Capture
        // are not defined and armed.
        // There shouldn't be any error messages
        if (isSim())
        {
            DIGITAL.SetTimeout(2);

            TMResultM expectResult = TM_PASS;
            TMResultM result = DIGITAL.TestPattern("ParallelRegSend1", false, expectResult);

            if (expectResult != result)
            {
                cout << "TestPattern:  Expected = " << expectResult << " but was = " << result;
                CHECK(false);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Preparing Test Params

        uint32_t waveformNo = 0;
        ////////////////////////////////////////////////////////////////////////
        waveformNo = 0;

        params[waveformNo].sendName = "RegSend_0";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, ((wordNo << 0) | (wordNo << 8) | (wordNo << 16) | (wordNo << 24)) & calculateBitMask(params[waveformNo].sendPins));
        }

#if 1
        ////////////////////////////////////////////////////////////////////////
        waveformNo = 1;

        params[waveformNo].sendName = "RegSend_0";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (uint32_t(1 << (wordNo % params[waveformNo].numPins)) - 1) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        waveformNo = 2;

        params[waveformNo].sendName = "RegSend_1";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (~(uint32_t(1 << (wordNo % params[waveformNo].numPins)) - 1)) & calculateBitMask(params[waveformNo].sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        waveformNo = 3;

        params[waveformNo].sendName = "RegSend_2";
        params[waveformNo].sendPins = "InPins";
        params[waveformNo].sendData.Resize(maxWords);
        params[waveformNo].captName = "DspCapt_0";
        params[waveformNo].captPins = "OutPins";
        params[waveformNo].numPins = params[waveformNo].sendPins.GetNumPins();

        params[waveformNo].sendData.Resize(maxWords);
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
            params[waveformNo].sendData.SetValue(wordNo, (1 << (wordNo % params[waveformNo].numPins)) & calculateBitMask(params[waveformNo].sendPins));
        }
#endif
        ////////////////////////////////////////////////////////////////////////
        for (map<uint32_t, ParallelRegSendAndCaptureWithFlushParams>::iterator it = params.begin(); it != params.end(); ++it)
        {
            DIGITAL.DefineParallelCapture(it->second.captPins, it->second.captName, "CaptRef", maxCaptWords);
            DIGITAL.DefineParallelSend(it->second.sendPins, it->second.sendName, "RegRef", maxWords);
            //  print2Arrays(it->second.sendData, it->second.sendData, calculateBitMask(it->second.sendPins));
        }

        ////////////////////////////////////////////////////////////////////////
        // Prologue
        ////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////
        // Arming register send capture before starting burst

        waveformNo = 0;

        DIGITAL.StartCapture(params[waveformNo].captName);
        DIGITAL.LoadSend(params[waveformNo].sendName, params[waveformNo].sendData);
        expectedCrc = calcCrc(params[waveformNo].sendData, 32);
        DIGITAL.StartSend(params[waveformNo].sendName);

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.SetJSRIAddress(StringM("s2pat72.Label1"));

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.SetTimeout(2);

            TMResultM expectResult = TM_NOTEST;
            TMResultM result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

            if (expectResult != result)
            {
                cout << "TestPattern:  Expected = " << expectResult << " but was = " << result;
                CHECK(false);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Loops
        ////////////////////////////////////////////////////////////////////////
        uint32_t loopNo = 0;
        for (; loopNo < numLoops; loopNo++)
        {
            dprintf("   %d. Waveform No = %d; Send Name =  %s; Capture Name = %s; Num Pins = %d\n", loopNo, waveformNo, (const char*) params[waveformNo].sendName, (const char*) params[waveformNo].captName, params[waveformNo].sendPins.GetNumPins());

            ////////////////////////////////////////////////////////////////////
            if (0)  // WaitForCapture before CPU LOOP
            {
                timeout = DIGITAL.WaitForCapture(params[waveformNo].captName);
                CHECK_EQUAL(false, timeout.AnyEqual(true));
            }

            if (!isSim())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);
            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCaptureWordCount(params[waveformNo].captName, wordCount, 32 * (loopNo + 1));
                CHECK_EQUAL(32 * (loopNo +1), wordCount);
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM1D captData;
                DIGITAL.ReadCapture(params[waveformNo].captName, 32 * loopNo, 32, captData, params[waveformNo].sendData);

                uint32_t compareMask = calculateBitMask(params[waveformNo].sendPins) & calculateBitMask(params[waveformNo].captPins);
                VERBOSE_CHECK(checkEqual(params[waveformNo].sendData, captData, compareMask));
            }

            ////////////////////////////////////////////////////////////////////////
            {
                UnsignedM1D captData;
                UnsignedM captCrc;
                DIGITAL.ReadCapture(params[waveformNo].captName, 0, 32 * (loopNo + 1), captData, UTL_VOID);

                captCrc = calcCrc(captData, 32 * (loopNo + 1));

                if (isSim()) captCrc = expectedCrc;

                int32_t fail = expectedCrc != captCrc;

                if (fail)
                {
                    cout << "crc of captured data does match expected" << endl;
                    CHECK_EQUAL(expectedCrc, captCrc);
                }

                BREAKPOINT("After ReadCapture", fail);
            }

            BREAKPOINT("Before Setup", 0);
            ////////////////////////////////////////////////////////////////////
            // Arm again

            waveformNo = (loopNo + 1) % params.size();

//            DIGITAL.StartCapture(params[waveformNo].captName);
            DIGITAL.LoadSend(params[waveformNo].sendName, params[waveformNo].sendData);
            expectedCrc = calcCrc(params[waveformNo].sendData, 32, expectedCrc);
            DIGITAL.StartSend(params[waveformNo].sendName);

            expectCycles += 33;

            DIGITAL.SetJSRIAddress(StringM("s2pat72.Label1"));

            ////////////////////////////////////////////////////////////////////
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        }

        ////////////////////////////////////////////////////////////////////////
        // Epilogue
        ////////////////////////////////////////////////////////////////////////
        if (!isSim())
        {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
        }

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        ////////////////////////////////////////////////////////////////////////
        {
            result = DIGITAL.WaitForPatternResult(TM_PASS);
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);
        }

        ////////////////////////////////////////////////////////////////////////
        {
            timeout = DIGITAL.WaitForCapture(params[waveformNo].captName);
            CHECK_EQUAL(false, timeout.AnyEqual(true));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.ReadCaptureWordCount(params[waveformNo].captName, wordCount, 32 * (loopNo + 1));
            CHECK_EQUAL(32 * (loopNo + 1), wordCount);
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM1D captData;
            DIGITAL.ReadCapture(params[waveformNo].captName, 32 * loopNo, 32, captData, params[waveformNo].sendData);

            uint32_t compareMask = calculateBitMask(params[waveformNo].sendPins) & calculateBitMask(params[waveformNo].captPins);
            VERBOSE_CHECK(checkEqual(params[waveformNo].sendData, captData, compareMask));
        }

        ////////////////////////////////////////////////////////////////////////
        {
            UnsignedM1D captData;
            UnsignedM captCrc;
            DIGITAL.ReadCapture(params[waveformNo].captName, 0, 32 * (loopNo + 1), captData, UTL_VOID);

            captCrc = calcCrc(captData, 32 * (loopNo + 1));

            if (isSim()) captCrc = expectedCrc;

            int32_t fail = expectedCrc != captCrc;

            if (fail)
            {
                cout << "crc of captured data does match expected" << endl;
                CHECK_EQUAL(expectedCrc, captCrc);
            }

            BREAKPOINT("After ReadCapture", fail);
        }

        ////////////////////////////////////////////////////////////////////////
        BREAKPOINT("AfterTest", 1);

        if (isSim()) DIGITAL.AbortPattern();

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
// SPR_155329
// To insure that DSP Send data loaded on all sites, regardless if sites are Active or not.
TEST(DspSendLoadOnDemand)
{
    if (isEUT())
    {
        PrintTestName();

        string testName = className(__PRETTY_FUNCTION__);

        if (!systemFail)
        {
            DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

            ////////////////////////////////////////////////////////////////////
            UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
            CHECK(setupObjects.Valid());

            ////////////////////////////////////////////////////////////////////

            uint32_t maxWords = 32;
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            // Walking One's
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << wordNo);
            }

            ////////////////////////////////////////////////////////////////////
            // To reproduce condition required by SPR 155329 define waveform's with reduced number of sites
            Sites SavedSites = ActiveSites;
            RunTime.SetActiveSites(*ActiveSites.Begin());

            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();

            DIGITAL.DefineParallelCapture("OutPins", "Capt", "CaptRef", maxWords);
            DIGITAL.DefineParallelSend("InPins", "DspSend", "DspRef", maxWords);
            RunTime.SetActiveSites(SavedSites);

            ////////////////////////////////////////////////////////////////////
            DIGITAL.StartCapture("Capt");
            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.StartSend("DspSend");

            ////////////////////////////////////////////////////////////////////

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);

                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

                if (expectResult != result)
                {
                    cout << "TestPattern:  Expected = " << expectResult << " but was = " << result;
                    CHECK(false);
                }
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCycles = 286;
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);
            }

            ////////////////////////////////////////////////////////////////////
            {
                BoolM timeout = DIGITAL.WaitForCapture("Capt");
                CHECK_EQUAL(false, timeout.AnyEqual(true));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                CHECK_EQUAL(maxWords, wordCount);
            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture("Capt", captData, sendData);
                uint32_t compareMask = calculateBitMask("InPins") & calculateBitMask("OutPins");
                VERBOSE_CHECK(checkEqual(sendData, captData, compareMask));
            }

            ////////////////////////////////////////////////////////////////////
            // Checks for SPR 155329
            utl_IPinML iPins = UTL_GetInternalPinML("AllPins");

            for (LTXC::Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
            {
                RegisterBus* bus = segItr->currRegisterBus();
                int baseRscr = bus->getBaseRsrc();

                LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
                LTXC::Core::Register &reg(hwc.getRegister());
                reg.setRegisterBus(*bus);

                uint32_t vDSPSOT_EN = (reg.read(DSPSOT_LEN) >> DSPSOT_LEN_EN_OFFSET) & 1;
                if (!vDSPSOT_EN)
                {
                    CHECK(false);
                    cout << "DSP waveform should've been loaded on all sites,  hardware segment " << bus->getUid() << "  should be primed, see SPR 155329" << endl;
                }
            }

            ////////////////////////////////////////////////////////////////////
            BREAKPOINT("AfterTest", 1);

            ////////////////////////////////////////////////////////////////////
            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();
        }
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- DspSend (a number of words from an offset)
TEST(DspSendPartialLoad)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        PinML allPins = "AllPins";
        PinML inPins = "InPins";
        PinML outPins = "OutPins";

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        // array size passed to LoadSend is smaller than defined
        if (1)
        {
            uint32_t maxWords = 32;
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            // Walking One's
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << wordNo);
            }

            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelCapture(outPins, "Capt", "CaptRef", maxWords);
            DIGITAL.DefineParallelSend(inPins, "DspSend", "DspRef", maxWords * 10);

            DIGITAL.StartCapture("Capt");

            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.StartSend("DspSend");

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);
                VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("DspSendPartialLoad", false, TM_PASS)));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCounter = 1278;
                UnsignedM actualCounter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
            }

            ////////////////////////////////////////////////////////////////////
            {
                VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                VERBOSE_CHECK(checkEqual(maxWords, wordCount));

            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture("Capt", captData, sendData);
                VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask(inPins) & calculateBitMask(outPins)));
            }

            ////////////////////////////////////////////////////////////////////
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Send: Load a number of words with offset
        if (1)
        {
            int numPins = inPins.GetNumPins();
            PinML sendPins;
            PinML captPins;
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                sendPins += inPins[pinNo];
                captPins += outPins[pinNo];

                int step = 1;

                if (!boolVar("Thorough"))
                {
                    step = 1024 / 5;
                    if (sendPins.GetNumPins() % 7 != 0)
                        continue;
                }

                for (int maxWords = 6; maxWords < 1024; maxWords += step)
                {
                    DIGITAL.ClearAllSends();
                    DIGITAL.ClearAllCaptures();

                    DIGITAL.DefineParallelCapture(captPins, "Capt", "CaptRef", maxWords);
                    DIGITAL.DefineParallelSend(sendPins, "Send", "DspRef", maxWords);
                    DIGITAL.StartCapture("Capt");

                    if (verboseLevel() > 1)
                    {
                        dout << "   Parallel:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 0 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                        dout << "   Parallel:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 1 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                        dout << "   Parallel:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 2 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                    }

                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords, 0x11111111), 0, maxWords);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xCCCCCCCC), maxWords / 3 * 0, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xAAAAAAAA), maxWords / 3 * 1, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xFFFFFFFF), maxWords / 3 * 2, maxWords / 3);


                    DIGITAL.StartSend("Send");

                    ////////////////////////////////////////////////////////////
                    {
                        DIGITAL.SetTimeout(2);
                        VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("DspSendPartialLoad", false, TM_PASS)));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM expectCounter = 1278;
                        UnsignedM actualCounter = 0;
                        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                        VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM wordCount;
                        DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                        VERBOSE_CHECK(checkEqual(maxWords, wordCount));

                    }

                    ////////////////////////////////////////////////////////////
                    for (unsigned int sliceNo = 0; sliceNo < 3; sliceNo++)
                    {
                        UnsignedM1D captData;
                        int32_t result = 0;
                        DIGITAL.ReadCapture("Capt", maxWords / 3 * sliceNo, maxWords / 3, captData, UTL_VOID);

                        uint32_t compareMask = calculateBitMask(sendPins) & calculateBitMask(captPins);

                        if (!isSim())
                        {
                            switch (sliceNo)
                            {
                                case 0:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xCCCCCCCC), captData, compareMask));
                                    break;
                                case 1:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xAAAAAAAA), captData, compareMask));
                                    break;
                                case 2:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xFFFFFFFF), captData, compareMask));
                                    break;
                            }
                        }
                    }

                    ////////////////////////////////////////////////////////////////////////////
                    BREAKPOINT("AfterTest", 1);
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        // Serial Send: Load a number of words with offset
        if (1)
        {
            PinML sendPins = inPins[0];
            PinML captPins = outPins[0];
            int numPins = sendPins.GetNumPins();

            int step = 1;
            if (!boolVar("Thorough"))
            {
                step = 7;
            }

            for (int wordSize = 4; wordSize < 128; wordSize += step)
            {
                for (int maxWords = 6; maxWords < 1024 / wordSize; maxWords += 1) //1024 / wordSize / 5)
                {
                    DIGITAL.ClearAllSends();
                    DIGITAL.ClearAllCaptures();

                    DIGITAL.DefineSerialCapture(captPins, "Capt", "CaptRef", maxWords, wordSize, WORD_LSB_FIRST);
                    DIGITAL.DefineSerialSend(sendPins, "Send", "DspRef", maxWords, wordSize, WORD_LSB_FIRST);
                    DIGITAL.StartCapture("Capt");

                    if (verboseLevel() > 1)
                    {
                        dout << "   Serial:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 0 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                        dout << "   Serial:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 1 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                        dout << "   Serial:  numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 2 << ";  numWords= " << maxWords / 3 - 1 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                    }

                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 1 * (wordSize + 31) / 32, 0x11111111), 0, maxWords);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0x0CCCCCCC), maxWords / 3 * 0, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0xAAAAAAAA), maxWords / 3 * 1, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0x00FFFF00), maxWords / 3 * 2, maxWords / 3);
                    DIGITAL.StartSend("Send");

                    ////////////////////////////////////////////////////////////
                    {
                        DIGITAL.SetTimeout(2);
                        VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("DspSendPartialLoad", false, TM_PASS)));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM expectCounter = 1278;
                        UnsignedM actualCounter = 0;
                        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                        VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM wordCount;
                        DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                        VERBOSE_CHECK(checkEqual(maxWords, wordCount));

                    }

                    ////////////////////////////////////////////////////////////
                    for (unsigned int sliceNo = 0; sliceNo < 3; sliceNo++)
                    {
                        UnsignedM1D captData;
                        int32_t result = 0;
                        DIGITAL.ReadCapture("Capt", maxWords / 3 * sliceNo, maxWords / 3, captData, UTL_VOID);

                        uint32_t compareMask = calculateBitMask(sendPins) & calculateBitMask(captPins);

                        if (!isSim())
                        {
                            switch (sliceNo)
                            {
                                case 0:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0x0CCCCCCC), captData, compareMask));
                                    break;
                                case 1:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0xAAAAAAAA), captData, compareMask));
                                    break;
                                case 2:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0x00FFFF00), captData, compareMask));
                                    break;
                            }
                        }
                    }

                    ////////////////////////////////////////////////////////////////////////////
                    BREAKPOINT("AfterTest", 1);
                }
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
// Capture <- DspSend (a number of words from an offset)
TEST(RegSendPartialLoad)
{
    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        UnitTestSetupObjects setupObjects("Test2", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        PinML allPins = "AllPins";
        PinML inPins = "InPins";
        PinML outPins = "OutPins";

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        // array size passed to LoadSend is smaller than defined
        if (1)
        {
            uint32_t maxWords = 32;
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords);

            // Walking One's
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << wordNo);
            }

            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();

            DIGITAL.DefineParallelCapture(outPins, "Capt", "CaptRef", maxWords);
            DIGITAL.DefineParallelSend(inPins, "RegSend", "RegRef", maxWords * 10);

            DIGITAL.StartCapture("Capt");

            DIGITAL.LoadSend("RegSend", sendData);
            DIGITAL.StartSend("RegSend");

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);
                VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("RegSendPartialLoad", false, TM_PASS)));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCounter = 1055;
                UnsignedM actualCounter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
            }

            ////////////////////////////////////////////////////////////////////
            {
                VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
            }

            ////////////////////////////////////////////////////////////////////
            {
                UnsignedM wordCount;
                DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                VERBOSE_CHECK(checkEqual(maxWords, wordCount));

            }

            ////////////////////////////////////////////////////////////////////
            {
                DIGITAL.ReadCapture("Capt", captData, sendData);
                VERBOSE_CHECK(checkEqual(sendData, captData, calculateBitMask(inPins) & calculateBitMask(outPins)));
            }

            ////////////////////////////////////////////////////////////////////
            BREAKPOINT("AfterTest", 1);
        }

        ////////////////////////////////////////////////////////////////////////
        // Parallel Send: Load a number of words with offset
        if (1)
        {
            int numPins = inPins.GetNumPins();
            PinML sendPins;
            PinML captPins;
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                sendPins += inPins[pinNo];
                captPins += outPins[pinNo];

                int step = 1;

                if (!boolVar("Thorough"))
                {
                    step = 1024 / 5;
                    if (sendPins.GetNumPins() % 7 != 0)
                        continue;
                }

                for (int maxWords = 6; maxWords < 1024; maxWords += step)
                {

                    DIGITAL.ClearAllSends();
                    DIGITAL.ClearAllCaptures();

                    DIGITAL.DefineParallelCapture(captPins, "Capt", "CaptRef", maxWords);
                    DIGITAL.DefineParallelSend(sendPins, "Send", "RegRef", maxWords);
                    DIGITAL.StartCapture("Capt");

                    if (verboseLevel() > 1)
                    {
                        dout << "    Parallel: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 0 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                        dout << "    Parallel: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 1 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                        dout << "    Parallel: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 2 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << endl;
                    }

                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords, 0x11111111), 0, maxWords);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xCCCCCCCC), maxWords / 3 * 0, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xAAAAAAAA), maxWords / 3 * 1, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3, 0xFFFFFFFF), maxWords / 3 * 2, maxWords / 3);

                    DIGITAL.StartSend("Send");

                    ////////////////////////////////////////////////////////////
                    {
                        DIGITAL.SetTimeout(2);
                        VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("RegSendPartialLoad", false, TM_PASS)));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM expectCounter = 1055;
                        UnsignedM actualCounter = 0;
                        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                        VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM wordCount;
                        DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                        VERBOSE_CHECK(checkEqual(maxWords, wordCount));

                    }

                    ////////////////////////////////////////////////////////////
                    for (unsigned int sliceNo = 0; sliceNo < 3; sliceNo++)
                    {
                        UnsignedM1D captData;
                        int32_t result = 0;
                        DIGITAL.ReadCapture("Capt", maxWords / 3 * sliceNo, maxWords / 3, captData, UTL_VOID);

                        uint32_t compareMask = calculateBitMask(sendPins) & calculateBitMask(captPins);

                        if (!isSim())
                        {
                            switch (sliceNo)
                            {
                                case 0:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xCCCCCCCC), captData, compareMask));
                                    break;
                                case 1:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xAAAAAAAA), captData, compareMask));
                                    break;
                                case 2:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D(maxWords / 3, 0xFFFFFFFF), captData, compareMask));
                                    break;
                            }
                        }
                    }

                    ////////////////////////////////////////////////////////////////////////////
                    BREAKPOINT("AfterTest", 1);
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        // Serial Send: Load a number of words with offset
        if (1)
        {
            PinML sendPins = inPins[0];
            PinML captPins = outPins[0];
            int numPins = sendPins.GetNumPins();

            int step = 1;
            if (!boolVar("Thorough"))
            {
                step = 7;
            }

            for (int wordSize = 4; wordSize < 128; wordSize += step)
            {
                int maxWords = 1000 / wordSize;
                for (int maxWords = 6; maxWords < 1024 / wordSize; maxWords += 1) //1024 / wordSize / 5)
                {
                    DIGITAL.ClearAllSends();
                    DIGITAL.ClearAllCaptures();

                    DIGITAL.DefineSerialCapture(captPins, "Capt", "CaptRef", maxWords, wordSize, WORD_MSB_FIRST);
                    DIGITAL.DefineSerialSend(sendPins, "Send", "RegRef", maxWords, wordSize, WORD_MSB_FIRST);
                    DIGITAL.StartCapture("Capt");

                    if (verboseLevel() > 1)
                    {
                        dout << "    Serial: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 0 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                        dout << "    Serial: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 1 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                        dout << "    Serial: numPins = " << sendPins.GetNumPins() << ";  offset= " << maxWords / 3 * 2 << ";  numWords= " << maxWords / 3 << "; maxWords= " << maxWords << "; wordsSize= " << wordSize << endl;
                    }

                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords * (wordSize + 31) / 32, 0x11111111), 0, maxWords);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0x0CCCCCCC), maxWords / 3 * 0, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0xAAAAAAAA), maxWords / 3 * 1, maxWords / 3);
                    DIGITAL.LoadSend("Send", UnsignedM1D(maxWords / 3 * (wordSize + 31) / 32, 0xFFFFFF00), maxWords / 3 * 2, maxWords / 3);

                    DIGITAL.StartSend("Send");

                    ////////////////////////////////////////////////////////////
                    {
                        DIGITAL.SetTimeout(2);
                        VERBOSE_CHECK(checkEqual(TM_PASS,DIGITAL.TestPattern("RegSendPartialLoad", false, TM_PASS)));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM expectCounter = 1055;
                        UnsignedM actualCounter = 0;
                        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, actualCounter, expectCounter);
                        VERBOSE_CHECK(checkEqual(expectCounter, actualCounter));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        VERBOSE_CHECK(checkEqual(FALSE, DIGITAL.WaitForCapture("Capt")));
                    }

                    ////////////////////////////////////////////////////////////
                    {
                        UnsignedM wordCount;
                        DIGITAL.ReadCaptureWordCount("Capt", wordCount, maxWords);
                        VERBOSE_CHECK(checkEqual(maxWords, wordCount));

                    }

                    ////////////////////////////////////////////////////////////
                    for (unsigned int sliceNo = 0; sliceNo < 3; sliceNo++)
                    {
                        UnsignedM1D captData;
                        int32_t result = 0;
                        DIGITAL.ReadCapture("Capt", maxWords / 3 * sliceNo, maxWords / 3, captData, UTL_VOID);

                        uint32_t compareMask = calculateBitMask(sendPins) & calculateBitMask(captPins);

                        if (!isSim())
                        {
                            switch (sliceNo)
                            {
                                case 0:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0x0CCCCCCC), captData, compareMask));
                                    break;
                                case 1:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0xAAAAAAAA), captData, compareMask));
                                    break;
                                case 2:
                                    VERBOSE_CHECK(checkEqual(UnsignedM1D((maxWords / 3 - 1) * (wordSize + 31) / 32, 0xFFFFFF00), captData, compareMask));
                                    break;
                            }
                        }
                    }

                    ////////////////////////////////////////////////////////////////////////////
                    BREAKPOINT("AfterTest", 1);
                }
            }
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
    }
}
#endif


#if 1
// Negative test: if runs on tester causes cache underflow error .
TEST(DspSendCacheError)
{
    if (isEUT()) return;

    PrintTestName();

    string testName = className(__PRETTY_FUNCTION__);

    if (!systemFail)
    {
        if (isSim())
        {
            cout << "Online this test is supposed to produce cache underflow error." << endl;
            cout << "Related to cache underflow mismatches with GXDSPTestLIB.err file can happen on simulator and should be ignored." << endl;
        }

        UnitTestSetupObjects setupObjects("Test3", "Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        Sites savedSites = ActiveSites;
        for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
        {
            RunTime.SetActiveSites(*siter);
            ////////////////////////////////////////////////////////////////////////////
            DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);

            ////////////////////////////////////////////////////////////////////////////
            uint32_t maxWords = 1 << 16;
            UnsignedM1D captData;
            UnsignedM1D sendData(maxWords * 2);

            // Walking One's
            for (uint32_t wordNo = 0; wordNo < maxWords * 2; wordNo++)
            {
                sendData.SetValue(wordNo, 1 << (wordNo / 2 % 32));
            }

            DIGITAL.ClearAllSends();
            DIGITAL.DefineParallelSend("AllPins", "DspSend", "DspRef", maxWords);
            DIGITAL.LoadSend("DspSend", sendData);
            DIGITAL.StartSend("DspSend");

            ////////////////////////////////////////////////////////////////////////////
            {
                DIGITAL.SetTimeout(2);

                TMResultM expectResult = TM_PASS;
                TMResultM result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);

                if (expectResult != result)
                {
                    cout << "TestPattern:  Expected = " << expectResult << " but was = " << result;
                    CHECK(false);
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            {
                UnsignedM expectCycles = 39516;
                UnsignedM counter = 0;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);
            }

            ////////////////////////////////////////////////////////////////////////////
            BREAKPOINT("AfterTest", 1);

            ////////////////////////////////////////////////////////////////////////////
            DIGITAL.ClearAllSends();
            DIGITAL.ClearAllCaptures();
        }
        RunTime.SetActiveSites(savedSites);
    }
}
#endif

/////////////////////////////////////////////////////////////////////////////////
#if 0
TEST(CleanUp)
{
}
#endif
/////////////////////////////// Done ///////////////////////////////////////////

