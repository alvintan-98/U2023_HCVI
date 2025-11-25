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

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "GXMspgMultiPortLIB.h"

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

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
static utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

////////////////////////////////////////////////////////////////////////////////
static uint32_t calculateBitMask(const PinML& pinML)
{


    uint32_t mask = 0;
    uint32_t bitNo = 0;

    uint32_t numPins = pinML.GetNumPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);

    iPins.SetFilter(getHwAttr());
    iPins.DisableInvalidPins();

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

//    print(pinML);
//    printf("Mask = %x\n", mask);
    return mask;
}

////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
static string dumpPatternInfo(SITE siteNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

    int globalNo = 1;
    txt << setw(18) << "   No" << setw(6) << "Cycle" << setw(8) << "Vector" << setw(8) << "Line" << setw(36) << "File" << endl;
    txt << setw(18) << "-----" << setw(6) << "-----" << setw(8) << "------" << setw(8) << "----" << setw(36) << "----" << endl;

    int numSiteRecords = patternInfo.NumRecords[siteNo];

    for (int no = 0; no < numSiteRecords; no++)
    {
        txt << setw(18) << no + 1
            << setw(6) << patternInfo.Count[siteNo][no]
            << setw(8) << patternInfo.VecOffset[siteNo][no]
            << setw(8) << patternInfo.SourceLine[siteNo][no]
            << setw(36) << patternInfo.SourceFile[siteNo][no]
            << endl;
    }
    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
static string dumpPatternPinInfo2(SITE siteNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

    txt << setw(96) << "0000000000111111111122222222223333333333444444444455555555556666" << endl;
    txt << setw(18) << "   No" << setw(6) << "Cycle" << setw(6) << "Count" << setw(66) << "0123456789012345678901234567890123456789012345678901234567890123" << endl;
    txt << setw(18) << "-----" << setw(6) << "-----" << setw(6) << "-----" << setw(66) << "----------------------------------------------------------------" << endl;

    {
        int NumRecords = patternPinInfo.NumRecords[siteNo];
        int NumPins = patternPinInfo.Pins.GetNumPins();

        for (int rec_index = 0; rec_index < NumRecords; rec_index++)
        {
            txt << setw(18) << rec_index + 1
                << setw(6) << patternInfo.Count[siteNo][rec_index]
                << setw(6) << patternPinInfo.FailingPinsCount[siteNo][rec_index];

            txt << setw(3);

            for (int pin_index = 0; pin_index < NumPins; pin_index++)
            {
                txt << patternPinInfo.DatalogChar[siteNo][rec_index][pin_index];
            }
            txt << endl;
        }
    }
    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
static string patternPinInfoRecord(SITE siteNo, uint32_t recNo, uint32_t cycleNo)
{
    stringstream txt;

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

    int NumRecords = patternPinInfo.NumRecords[siteNo];
    int NumPins = patternPinInfo.Pins.GetNumPins();

    recNo = recNo - 1;

    if (recNo < NumRecords)
    {
        txt << "'";
        for (int pin_index = 0; pin_index < NumPins; pin_index++)
        {
            txt << patternPinInfo.DatalogChar[siteNo][recNo][pin_index];
        }

        txt << "'";

        if (patternInfo.Count[siteNo][recNo] != cycleNo)
        {
            txt << "," << setw(5) << patternInfo.Count[siteNo][recNo];
        }
    }
    else txt << "''";

    return txt.str();
}

////////////////////////////////////////////////////////////////////////////////
static string dumpPatternAndPinInfo()
{
    stringstream txt;
    string str;
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = *it;
        txt << "Site " << siteNo << endl;
        txt << dumpPatternInfo(siteNo);
        txt <<  endl;
        txt << dumpPatternPinInfo2(siteNo);
    }
    return txt.str();
}

static bool checkStringCrc(string txt, uint32_t crcExpect)
{
    uint32_t crc = calcCrc(txt);
    bool result = crcExpect == crc;

    if ( (isOnTester() && !result) || IntS("Verbose") >= 2)
    {
        cout << txt;
        cout << "Text src = " << crc << endl;
    }
    return result;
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
    static unsigned int loopNo = 1;
    if (loopNo == 1)
    {
        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

        cout << "========================= Info =================================" << endl;
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Loaded  Sites = " << LoadedSites << endl;
        cout << endl;

        ////////////////////////////////////////////////////////////////////////
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
            CHECK(setupObjects.Valid());
        }
        {
            UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
            CHECK(setupObjects.Valid());
        }

        print("AllPins");
    }
    printf("Loop %u\n", loopNo++);
}

////////////////////////////////////////////////////////////////////////////////
TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);
    if (BoolS(testName.c_str()))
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
//                                                                            //
////////////////////////////////////////////////////////////////////////////////

#if 1
TEST(PvpgSimple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, "FailPvpgSimple", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(24);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 1577);

        BREAKPOINT("AfterTest", pass);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgSingle)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, "FailMspgSingle", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(217);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 1039);

        BREAKPOINT("AfterTest", pass);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif



////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMultiple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;
        //result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);
        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, "FailMspgMultiple", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(426);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 557);

        BREAKPOINT("AfterTest", pass);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMatchPass)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_PASS;

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, "FailMspgMatchPass", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(517);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 2766);

        BREAKPOINT("AfterTest", pass);


        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(MspgMatchFail)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup1");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        expectResult = TM_FAIL;
        DIGITAL.SetTimeout(2);

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, "FailMspgMatchFail", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(2833);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 4093);

        BREAKPOINT("AfterTest", pass);

        ////////////////////////////////////////////////////////////////////////

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif


#if 1
////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
TEST(RspgFailsOn)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        //  Sites that  pass       1  2  3  4
        bool passingSites[] = { 0, 1, 1, 1, 1 };

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = ~value;
            }
            if (passingSites[site])
            {
                compData[site][site] = sendData[site][site];
            }
        }

        DIGITAL.ClearAllSends();

        DIGITAL.DefineParallelSend("InPins3", "DspSend3", "DspRef3", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins3", "DspComp3", "DspRef3", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins3", "RegSend3", "RegRef3", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins3", "RegComp3", "RegRef3", "RegGroup", maxWords);

        DIGITAL.DefineParallelSend("InPins4", "DspSend4", "DspRef4", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins4", "DspComp4", "DspRef4", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins4", "RegSend4", "RegRef4", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins4", "RegComp4", "RegRef4", "RegGroup", maxWords);


        DIGITAL.LoadSend("DspSend3", sendData);
        DIGITAL.LoadSend("DspComp3", compData);
        DIGITAL.LoadSend("RegSend3", sendData);
        DIGITAL.LoadSend("RegComp3", compData);

        DIGITAL.LoadSend("DspSend4", sendData);
        DIGITAL.LoadSend("DspComp4", compData);
        DIGITAL.LoadSend("RegSend4", sendData);
        DIGITAL.LoadSend("RegComp4", compData);

        DIGITAL.StartSend("DspSend3");
        DIGITAL.StartSend("RegComp3");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            expectResult[site] = TM_FAIL;
        }

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);


        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(1949);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 972);

        if (isOnTester())
        {
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;

                CHECK_EQUAL("'..F...............'", patternPinInfoRecord(siteNo, 1, 13));
                CHECK_EQUAL("'..FF..............'", patternPinInfoRecord(siteNo, 2, 250));
                CHECK_EQUAL("'..FFF.............'", patternPinInfoRecord(siteNo, 3, 449 + siteNo* 100));
                CHECK_EQUAL("'..FFFF............'", patternPinInfoRecord(siteNo, 4, 457 + siteNo* 100));
                CHECK_EQUAL("'..FFFFF...........'", patternPinInfoRecord(siteNo, 5, 1022));
                CHECK_EQUAL("'..FFFFFF..........'", patternPinInfoRecord(siteNo, 6, 1023));
                CHECK_EQUAL("'..FFFFFFF.........'", patternPinInfoRecord(siteNo, 7, 1024));
                CHECK_EQUAL("'..FFFFFFFF........'", patternPinInfoRecord(siteNo, 8, 1025));

                CHECK_EQUAL("'..........F.......'", patternPinInfoRecord(siteNo, 9, 1030));
                CHECK_EQUAL("'..........FF......'", patternPinInfoRecord(siteNo,10, 1267));
                CHECK_EQUAL("'..........FFF.....'", patternPinInfoRecord(siteNo,11, 1366+ siteNo* 100));
                CHECK_EQUAL("'..........FFFF....'", patternPinInfoRecord(siteNo,12, 1373+ siteNo* 100));
                CHECK_EQUAL("'..........FFFFF...'", patternPinInfoRecord(siteNo,13, 1938));
                CHECK_EQUAL("'..........FFFFFF..'", patternPinInfoRecord(siteNo,14, 1939));
                CHECK_EQUAL("'..........FFFFFFF.'", patternPinInfoRecord(siteNo,15, 1940));
            }
        }

        BREAKPOINT("AfterTest", pass);

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(RspgFailsOff)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        bool pass = true;

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData(maxWords);
        UnsignedM1D compData(maxWords);

        //  Sites that  pass       1  2  3  4
        bool passingSites[] = { 0, 1, 1, 1, 1 };

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            int numSites = ActiveSites.GetNumSites();

            for (uint32_t i = 0; i < maxWords; i++)
            {
                uint32_t value = i ? -1 : 0;
                sendData[site][(i + site) % maxWords] = value;
                compData[site][(i + site) % maxWords] = ~value;
            }
            if (passingSites[site])
            {
                compData[site][site] = sendData[site][site];
            }
        }

        DIGITAL.ClearAllSends();

        DIGITAL.DefineParallelSend("InPins3", "DspSend3", "DspRef3", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins3", "DspComp3", "DspRef3", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins3", "RegSend3", "RegRef3", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins3", "RegComp3", "RegRef3", "RegGroup", maxWords);

        DIGITAL.DefineParallelSend("InPins4", "DspSend4", "DspRef4", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins4", "DspComp4", "DspRef4", "DspGroup", maxWords);
        DIGITAL.DefineParallelSend("InPins4", "RegSend4", "RegRef4", "RegGroup", maxWords);
        DIGITAL.DefineParallelSend("OutPins4", "RegComp4", "RegRef4", "RegGroup", maxWords);


        DIGITAL.LoadSend("DspSend3", sendData);
        DIGITAL.LoadSend("DspComp3", compData);
        DIGITAL.LoadSend("RegSend3", sendData);
        DIGITAL.LoadSend("RegComp3", compData);

        DIGITAL.LoadSend("DspSend4", sendData);
        DIGITAL.LoadSend("DspComp4", compData);
        DIGITAL.LoadSend("RegSend4", sendData);
        DIGITAL.LoadSend("RegComp4", compData);

        DIGITAL.StartSend("DspSend3");
        DIGITAL.StartSend("RegComp3");

        ////////////////////////////////////////////////////////////////////////
        TMResultM expectResult;
        TMResultM result;

        ////////////////////////////////////////////////////////////////////////
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);
            expectResult[site] = TM_FAIL;
        }

        result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        ////////////////////////////////////////////////////////////////////////
        pass = pass && checkPatternStatus(expectResult, result);
        pass = pass && checkCycleCounter(1942);
        pass = pass && checkStringCrc(dumpPatternAndPinInfo(), 93);

        if (isOnTester())
        {
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;

                CHECK_EQUAL("'..F...............'", patternPinInfoRecord(siteNo, 1, 13));
                CHECK_EQUAL("'..FF..............'", patternPinInfoRecord(siteNo, 2, 14));
                CHECK_EQUAL("'..FFF.............'", patternPinInfoRecord(siteNo, 3, 449 + siteNo* 100));
                CHECK_EQUAL("'..FFFF............'", patternPinInfoRecord(siteNo, 4, 456 + siteNo* 100));
                CHECK_EQUAL("'..FFFFF...........'", patternPinInfoRecord(siteNo, 5, 1018));
                CHECK_EQUAL("'..FFFFFF..........'", patternPinInfoRecord(siteNo, 6, 1019));
                CHECK_EQUAL("'..FFFFFFF.........'", patternPinInfoRecord(siteNo, 7, 1020));
                CHECK_EQUAL("'..FFFFFFFF........'", patternPinInfoRecord(siteNo, 8, 1021));

                CHECK_EQUAL("'..........F.......'", patternPinInfoRecord(siteNo, 9, 1022));
                CHECK_EQUAL("'..........FF......'", patternPinInfoRecord(siteNo,10, 1023));
                CHECK_EQUAL("'..........FFF.....'", patternPinInfoRecord(siteNo,11, 1358+ siteNo* 100));
                CHECK_EQUAL("'..........FFFF....'", patternPinInfoRecord(siteNo,12, 1365+ siteNo* 100));
                CHECK_EQUAL("'..........FFFFF...'", patternPinInfoRecord(siteNo,13, 1929));
                CHECK_EQUAL("'..........FFFFFF..'", patternPinInfoRecord(siteNo,14, 1930));
                CHECK_EQUAL("'..........FFFFFFF.'", patternPinInfoRecord(siteNo,15, 1931));
            }
        }

        BREAKPOINT("AfterTest", pass);

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();

        DIGITAL.Disconnect("AllPins", DIGITAL_DCL_TO_DUT);
    }
}
#endif


////////////////////////////////////////////////////////////////////////////////
//                                                                            //
////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(DspgMatchMultiple)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("Mask1", "Levels1", "PatternSetup2");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 24;
        UnsignedM1D sendData1(maxWords);
        UnsignedM1D sendData2(maxWords);
        UnsignedM1D compData1(maxWords);
        UnsignedM1D compData2(maxWords);

        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////
        {
            bool pass = true;

            //  Sites that  pass        1  2  3  4
            bool passingSites1[] = { 0, 1, 1, 1, 1 };
            bool passingSites2[] = { 0, 1, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = LoadedSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value1 = i ? -1 : 0;
                    sendData1[site][(i + site) % maxWords] = value1;
                    compData1[site][(i + site) % maxWords] = ~value1 ;

                    uint32_t value2 = i ? 0 : -1;
                    sendData2[site][(i + site) % maxWords] = value2;
                    compData2[site][(i + site) % maxWords] = ~value2 ;
                }


                if (passingSites1[site])
                {
                    compData1[site][site] = sendData1[site][site] ;
                }
                if (passingSites2[site])
                {
                    compData2[site][site] = sendData2[site][site] ;
                }
            }


            if (IntS("Verbose")>=3)
                print(compData1,sendData1,calculateBitMask("InPins3") & calculateBitMask("OutPins3"));

            DIGITAL.DefineParallelSend("InPins3", "DspSend1a3", "DspRef3", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "DspComp1a3", "DspRef3", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins3", "RegSend1a3", "RegRef3", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "RegComp1a3", "RegRef3", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins3", "DspSend2a3", "DspRef3", "DspGroup2a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "DspComp2a3", "DspRef3", "DspGroup2a", maxWords);

            DIGITAL.DefineParallelSend("InPins4", "DspSend1a4", "DspRef4", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "DspComp1a4", "DspRef4", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins4", "RegSend1a4", "RegRef4", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "RegComp1a4", "RegRef4", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins4", "DspSend2a4", "DspRef4", "DspGroup2a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "DspComp2a4", "DspRef4", "DspGroup2a", maxWords);

            DIGITAL.LoadSend("DspSend1a3", sendData1);
            DIGITAL.LoadSend("DspComp1a3", compData1);
            DIGITAL.LoadSend("RegSend1a3", sendData1);
            DIGITAL.LoadSend("RegComp1a3", compData1);
            DIGITAL.LoadSend("DspSend2a3", sendData2);
            DIGITAL.LoadSend("DspComp2a3", compData2);

            DIGITAL.LoadSend("DspSend1a4", sendData1);
            DIGITAL.LoadSend("DspComp1a4", compData1);
            DIGITAL.LoadSend("RegSend1a4", sendData1);
            DIGITAL.LoadSend("RegComp1a4", compData1);
            DIGITAL.LoadSend("DspSend2a4", sendData2);
            DIGITAL.LoadSend("DspComp2a4", compData2);

            StringS1D dspSendNames(2);
            dspSendNames[0] = "DspSend1a3";
            dspSendNames[1] = "DspSend2a3";

            StringS1D regSendNames(1);
            regSendNames[0] = "RegSend1a3";
            //regSendNames[1] = "RegComp1a";

            DIGITAL.StartSend(dspSendNames);
            DIGITAL.StartSend(regSendNames);
            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !(passingSites1[site] & passingSites2[site]);
            }

            DIGITAL.SetTimeout(2);
            //result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);
            result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            ////////////////////////////////////////////////////////////////////////
            pass = pass && checkPatternStatus(expectResult, result);
            pass = pass && checkCycleCounter(11252);
           // checkStringCrc(dumpPatternAndPinInfo(), 1018);

            BREAKPOINT("AfterTest", pass);
            ////////////////////////////////////////////////////////////////////////



            if (isSim()) DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        {
            bool pass = true;

            //   Sites that  pass       1  2  3  4
            bool passingSites1[] = { 0, 1, 1, 1, 1 };
            bool passingSites2[] = { 0, 0, 1, 1, 1 };

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                int numSites = LoadedSites.GetNumSites();

                for (uint32_t i = 0; i < maxWords; i++)
                {
                    uint32_t value1 = i ? -1 : 0;
                    sendData1[site][(i + site) % maxWords] = value1;
                    compData1[site][(i + site) % maxWords] = ~value1;

                    uint32_t value2 = i ? 0 : -1;
                    sendData2[site][(i + site) % maxWords] = value2;
                    compData2[site][(i + site) % maxWords] = ~value2;
                }

                if (passingSites1[site])
                {
                    compData1[site][site] = sendData1[site][site];
                }
                if (passingSites2[site])
                {
                    compData2[site][site] = sendData2[site][site];
                }
            }

            DIGITAL.ClearAllSends();

            DIGITAL.DefineParallelSend("InPins3", "DspSend1a3", "DspRef3", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "DspComp1a3", "DspRef3", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins3", "RegSend1a3", "RegRef3", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "RegComp1a3", "RegRef3", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins3", "DspSend2a3", "DspRef3", "DspGroup2a", maxWords);
            DIGITAL.DefineParallelSend("OutPins3", "DspComp2a3", "DspRef3", "DspGroup2a", maxWords);

            DIGITAL.DefineParallelSend("InPins4", "DspSend1a4", "DspRef4", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "DspComp1a4", "DspRef4", "DspGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins4", "RegSend1a4", "RegRef4", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "RegComp1a4", "RegRef4", "RegGroup1a", maxWords);
            DIGITAL.DefineParallelSend("InPins4", "DspSend2a4", "DspRef4", "DspGroup2a", maxWords);
            DIGITAL.DefineParallelSend("OutPins4", "DspComp2a4", "DspRef4", "DspGroup2a", maxWords);

            DIGITAL.LoadSend("DspSend1a3", sendData1);
            DIGITAL.LoadSend("DspComp1a3", compData1);
            DIGITAL.LoadSend("RegSend1a3", sendData1);
            DIGITAL.LoadSend("RegComp1a3", compData1);
            DIGITAL.LoadSend("DspSend2a3", sendData2);
            DIGITAL.LoadSend("DspComp2a3", compData2);

            DIGITAL.LoadSend("DspSend1a4", sendData1);
            DIGITAL.LoadSend("DspComp1a4", compData1);
            DIGITAL.LoadSend("RegSend1a4", sendData1);
            DIGITAL.LoadSend("RegComp1a4", compData1);
            DIGITAL.LoadSend("DspSend2a4", sendData2);
            DIGITAL.LoadSend("DspComp2a4", compData2);


            StringS1D dspSendNames(2);
            dspSendNames[0] = "DspSend1a3";
            dspSendNames[1] = "DspSend2a3";

            StringS1D regSendNames(1);
            regSendNames[0] = "RegSend1a3";
            //regSendNames[1] = "RegComp1a";

            DIGITAL.StartSend(dspSendNames);
            DIGITAL.StartSend(regSendNames);

            ////////////////////////////////////////////////////////////////////////
            TMResultM expectResult;
            TMResultM result;

            ////////////////////////////////////////////////////////////////////////

            ////////////////////////////////////////////////////////////////////////
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = (*siteItr);
                expectResult[site] = (TM_RESULT) !(passingSites1[site] & passingSites2[site]);
            }

            DIGITAL.SetTimeout(2);

            //result = DIGITAL.TestPattern(testName.c_str(), false, expectResult);
            result = DIGITAL.TestPattern(testName.c_str(), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1024), true, expectResult);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

            ////////////////////////////////////////////////////////////////////////

            pass = pass && checkPatternStatus(expectResult, result);
            pass = pass && checkCycleCounter(12052);
         //  checkStringCrc(dumpPatternAndPinInfo(), 3859);

            BREAKPOINT("AfterTest", pass);

            ////////////////////////////////////////////////////////////////////////

        }

        DIGITAL.ClearAllCaptures();
        DIGITAL.ClearAllSends();
    }
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 0
TEST(Scratch)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);
    if ((BoolS(testName.c_str())) && (!systemFail))
    {
    }
}
#endif

/////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(CleanUp)
{
}
#endif
/////////////////////////////// Done ///////////////////////////////////////////

