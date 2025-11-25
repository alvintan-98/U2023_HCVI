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
#include "testerbus/manager/ThreadInfo.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#include "testerbus/eventbus/EventFolder.h"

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

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

//+-----------+-----+-------+-----------------------------------------------+
//| BIT FIELD | R/W | RESET |           DESCRIPTION                         |
//+-----------+-----+-------+-----------------------------------------------+
//| [14]      |  WE |  -    |  EN_WE: write enable for [13:10]              |
//+-----------+-----+-------+-----------------------------------------------+
//| [13]      |  RW |  0    |  EN:  Enable event.                           |
//+-----------+-----+-------+-----------------------------------------------+
//| [12:10]   |  RW |  0    |  EV:  Event number to drive                   |
//+-----------+-----+-------+-----------------------------------------------+
//| [9]       |  WE |  -    |  CMP_WE: write enable for [8:0]               |
//+-----------+-----+-------+-----------------------------------------------+
//| [8]       |  RW |  0    |  CMP:  Comparator to select.                  |
//|           |     |       |    0: Comparator Low Vol                      |
//|           |     |       |    1: Comparator High Voh                     |
//+-----------+-----+-------+-----------------------------------------------+
//| [7]       |  RW |  0    |  POL:  Polarity                               |
//|           |     |       |    0: Dut  falling edge generates event pulse |
//|           |     |       |    1: Dut rising edge generates event pulse   |
//+-----------+-----+-------+-----------------------------------------------+
//| [5:0]     |  RW |  0    |  CH:  Channel to select as trigger source.    |
//+-----------+-----+-------+-----------------------------------------------+

void printRegs(const char* file, int line, const char* func, const char *msg)
{
    std::set<RegisterBus*> buses;

    if (getBoolVariable("PRINT_REGS"))
    {
        PinML allPins("TrigPins");

        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(getHwAttr());

        for (LTXC::Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            buses.insert(segItr->currRegisterBus());
        }

        printf("______________________________________________________________________________________________\n");
        cout << file << ":" << line << ":" << "info: " << func << " : \"" << msg << "\"" << endl;

        printf("Pin Triggers (register TG_COMP_TRIG):\n");
        printf("%4s%8s%8s%12s%10s%9s%10s\n", "Seg", "Enable", "Event", "Comparator", "Polarity", "Channel", "     Raw");
        printf("%4s%8s%8s%12s%10s%9s%10s\n", "---", "------", "-----", "----------", "--------", "-------", "--------");

        for (std::set<RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++)
        {
            RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(TG_COMP_TRIG);
            printf("%4d%8c%8d%12c%10c%9d  %08X\n", seg, "NY"[(val >> 13) & 1], (val >> 10) & 3, "LH"[(val >> 8) & 1], "\\/"[(val >> 7) & 1], (val >> 0) & 0x3F, val);

        }

        printf("\n");
        printf("Pattern Triggers (register TRIG_FLG_EN):\n");
        printf("%4s%10s%10s\n", " Seg", "01234567", "  Raw");
        printf("%4s%10s%10s\n", "----", "--------", "--------");
        for (std::set<RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++)
        {
            RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(TRIG_FLG_EN);
            printf("%4d%3c%c%c%c%c%c%c%c  %08X\n", seg, " *"[(val >> 0) & 1], " *"[(val >> 1) & 1], " *"[(val >> 2) & 1], " *"[(val >> 3) & 1], " *"[(val >> 4) & 1], " *"[(val >> 5) & 1], " *"[(val >> 6) & 1],
                    " *"[(val >> 7) & 1], val);
        }

        printf("\n");
        printf("EVMAP:\n");
        printf("%4s%10s\n", " Seg", "  Raw");
        printf("%4s%10s\n", "----", "--------");
        for (std::set<RegisterBus*>::iterator it = buses.begin(); it != buses.end(); it++)
        {
            RegisterBus* bus = *it;
            int baseRscr = bus->getBaseRsrc();
            uint32_t seg = bus->getUid();
            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(*bus);

            uint32_t val = reg.read(CPIN::EVMAP);
            printf("%4d  %08X\n", seg, val);
        }
        printf("\n");
    }
    Breakpoint(file, line, func, "DUMP");
}

#define PRINT_REGS(msg) printRegs(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void DisplayEvents(const char* file, int line, const char* func, const char *msg)
{
    if (isOnTester())
    {
        if (getBoolVariable("PRINT_EVENTS"))
        {
            cout << func << ":" << line << ": Events " << msg << " ";
            LTXC::Core::TesterBusIf().displayEvents(std::cout);
            Breakpoint(file, line, func, "Events");
        }
    }
}

#define DISPLAY_EVENTS(msg) DisplayEvents(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    int numImas(SYS.GetNumberOfIMAModules());
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    std::cout << "ActiveAdapterName = " << ActiveAdapterName << std::endl;

    std::string adapterName((numImas > 1) ? (isVtap ? "AdapterBoardMima_DxV" : "AdapterBoardMima") : "AdapterBoard");
    {
        BaseSymbol *symb = TR_FindSymbol(adapterName.c_str());
        if (symb != NULL)
        {
            std::cout << "Selecting Loadboard: "<< adapterName << std::endl;    
            EV_CURTP->SetActiveLoadboard(symb);
        }
    }
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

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
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "BinPass", UTL_VOID, 10, ER_FAIL);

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

//------------------------------------------------------------------------------
#if 1
TEST(TestSyncPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);


        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPin", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPin", "SyncTablePin");
        CHECK(setupObjects.Valid());

        PatternSetup patSetup("PatternSetupPin");
        CHECK(patSetup.Valid());
        PinML trigPins("TrigPins");
        patSetup.SetActivePins(trigPins);

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPin");

        StringS const sync1("SyncRowPin1");

        PinML const trigIn1("TrigIn1");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigPins").Valid());

        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 16;
        UnsignedM1D sendData(maxWords);

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                sendData[site][i] = 0xFFFFFFFF;
            }
        }


        PinML dspPins = "TrigOut1+TrigAux1+TrigOut2+TrigAux2";
        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend(dspPins, "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.StartSend("DspSend");

        ////////////////////////////////////////////////////////////////////////
        Sites savedSites = ActiveSites;
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);    
        for (uint32_t combinationNo = 1; combinationNo < 8; combinationNo++)
        {
            BoolM1D res(1, false);
            Sites activeSites;
std::cout << __LINE__ << " combination = " << combinationNo << " activeSites = " << activeSites << std::endl;

            if (combinationNo & 1)
            {
                int site(startSite);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }

            if (combinationNo & 2)
            {
                int site(startSite + 1);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }
            if (combinationNo & 4)
            {
                int site(startSite + 2);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }

            RunTime.SetActiveSites(activeSites);
std::cout << __LINE__ << " activeSites = " << activeSites << " res = " << res << std::endl;

            ////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

            ////////////////////////////////////////////////////////////////////
            // Connect actors
            RunTime.SetActiveSites(savedSites);
            SYS.ConnectSyncRef(trigIn1, sync1);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            SYS.ClearTrigger(trigIn1);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));

            PRINT_REGS("CONNECTED");
            BREAKPOINT("BTP");

            RunTime.SetActiveSites(activeSites);
            TMResultM result = DIGITAL.TestPattern(burstName, false, TM_PASS);

            CHECK_EQUAL(TM_PASS, result);
            UnsignedM counter;
            UnsignedM expectCycles = 357;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            DISPLAY_EVENTS("After TestPattern");
            BREAKPOINT("ATP");

            RunTime.SetActiveSites(savedSites);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(res, SYS.ReadTriggerState(trigIn1, res));
            SYS.ClearTrigger(trigIn1);

            ////////////////////////////////////////////////////////////////////
            // disconnect
            SYS.DisconnectSyncRef(trigIn1);
            RunTime.SetActiveSites(activeSites);
            DIGITAL.DisconnectSyncRef(sync1);
        }
        ////////////////////////////////////////////////////////////////////////
        // restore sites
        RunTime.SetActiveSites(savedSites);

    }
}
#endif

//------------------------------------------------------------------------------
#if 1
TEST(TestSyncSharedPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPin", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPin", "SyncTablePin");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPin");

        StringS const sync2("SyncRowPin2");

        PinML const trigIn2("TrigIn2");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigOut").Valid());
        CHECK(PinML("TrigPins").Valid());


        ////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 16;
        UnsignedM1D sendData(maxWords);

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = (*siteItr);

            for (uint32_t i = 0; i < maxWords; i++)
            {
                sendData[site][i] = 0xFFFFFFFF;
            }
        }

        PinML dspPins = "TrigOut1+TrigAux1+TrigOut2+TrigAux2";
        DIGITAL.ClearAllSends();
        DIGITAL.DefineParallelSend(dspPins, "DspSend", "DspRef", "DspGroup", maxWords);
        DIGITAL.LoadSend("DspSend", sendData);
        DIGITAL.StartSend("DspSend");


        ////////////////////////////////////////////////////////////////////////
        // TrigOut2 is a shared digital trigger across all sites
        // The purpose of this test is to ensure digital triggers always fire
        Sites savedSites = ActiveSites;
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);    
        for (uint32_t combinationNo = 1; combinationNo < 8; combinationNo++)
        {
            BoolM1D res(1, true);
            Sites activeSites;
std::cout << __LINE__ << " combination = " << combinationNo << " activeSites = " << activeSites << std::endl;

            if (combinationNo & 1)
            {
                int site(startSite);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }

            if (combinationNo & 2)
            {
                int site(startSite + 1);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }
            if (combinationNo & 4)
            {
                int site(startSite + 2);
                res[(SITE)site][0] = true;
                activeSites = activeSites + (SITE)site;
            }


            RunTime.SetActiveSites(activeSites);
std::cout << __LINE__ << " activeSites = " << activeSites << " res = " << res << std::endl;
            ////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_RISING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

            ////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigIn2, sync2);

            RunTime.SetActiveSites(savedSites);
            SYS.ConnectSyncRef(trigIn2, sync2);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            SYS.ClearTrigger(trigIn2);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            RunTime.SetActiveSites(activeSites);

            PRINT_REGS("CONNECTED");
            BREAKPOINT("BTP");
            TMResultM result = DIGITAL.TestPattern(burstName, false, TM_PASS);

            CHECK_EQUAL(TM_PASS, result);
            UnsignedM counter;
            UnsignedM expectCycles = 357;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            DISPLAY_EVENTS("After TestPattern");
            BREAKPOINT("ATP");

            RunTime.SetActiveSites(savedSites);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            if (res != SYS.ReadTriggerState(trigIn2, res))
            {
                cout << "Active Sites = " << activeSites << endl;
                CHECK_EQUAL(res, SYS.ReadTriggerState(trigIn2, res));
            }
            SYS.ClearTrigger(trigIn2);

            ////////////////////////////////////////////////////////////////////
            // disconnect
            SYS.DisconnectSyncRef(trigIn2);
            DIGITAL.DisconnectSyncRef(sync2);
        }

        ////////////////////////////////////////////////////////////////////////
        // restore sites
        RunTime.SetActiveSites(savedSites);

    }
}
#endif

//------------------------------------------------------------------------------
#if 1

TEST(TestSyncPat)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPat", "SyncTablePat");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPat");

        StringS const sync1("SyncRowPat1");

        PinML const trigIn1("TrigIn1");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigPins").Valid());

        ////////////////////////////////////////////////////////////////////////
        // serialize sites and run trigger tests

        Sites savedSites = ActiveSites;

        for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
        {
            // disable site
            Sites activeSites(*siteItr);
            RunTime.SetActiveSites(activeSites);

            ////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefs(burstName);

            RunTime.SetActiveSites(savedSites);

            ////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigIn1, sync1);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            SYS.ClearTrigger(trigIn1);

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));

            RunTime.SetActiveSites(activeSites);

            UnsignedM counter;
            UnsignedM expectCycles = 33;

            PRINT_REGS("BTP");
            BREAKPOINT("BTP");

            TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);

            for (uint32_t loopNo = 0; loopNo < 1; loopNo++)
            {
                if (isOnTester())
                {
                    CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                }

                BREAKPOINT("CPULOOP");
                DISPLAY_EVENTS("CPULOOP");

                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);

                RunTime.SetActiveSites(savedSites);

                ////////////////////////////////////////////////////////////////
                // Syncronize History
                {
                    Core::TesterBusIf tbusIf;
                    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                    Core::HWContext &hwc(tInfo.getHWContext());
                    Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                    for (int j = 0; j < activeEvents.size(); j++)
                    {
                        if (activeEvents[j])
                        {
                            activeEvents[j]->syncronizeHistory(hwc);
                            break;
                        }
                    }
                }

                ////////////////////////////////////////////////////////////////
                CHECK_EQUAL(true, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), true)));
                SYS.ClearTrigger(trigIn1);

                RunTime.SetActiveSites(activeSites);
                expectCycles += 13;
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            }

            result = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK_EQUAL(TM_PASS, result);

            expectCycles += 7;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            RunTime.SetActiveSites(savedSites);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            {
                Core::TesterBusIf tbusIf;
                Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
                Core::HWContext &hwc(tInfo.getHWContext());
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            DISPLAY_EVENTS("After TestPattern");

            BREAKPOINT("ATP");

            ////////////////////////////////////////////////////////////////////
            // disconnect
            DIGITAL.DisconnectSyncRefs();
            RunTime.SetActiveSites(savedSites);
            SYS.DisconnectSyncRef(trigIn1);
        }
    }
}
#endif

//------------------------------------------------------------------------------
