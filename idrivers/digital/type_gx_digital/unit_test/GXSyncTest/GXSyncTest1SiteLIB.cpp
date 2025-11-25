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
#include "XDB/Phoenix/derived/registers/THCTL.h"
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

#define LOCAL static

////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "

////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage;
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
LOCAL bool isOnTester();

////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag);
LOCAL void Breakpoint(const char* file, int line, const char* func, string label);
#define BREAKPOINT(name, failFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), failFlag)

////////////////////////////////////////////////////////////////////////////////
LOCAL utl_HWAttr& getHwAttr();

////////////////////////////////////////////////////////////////////////////////
LOCAL void dumpRegisters(const char* file, int line, const char* func, const char *msg);
#define DUMP_REGISTERS(msg) dumpRegisters(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

////////////////////////////////////////////////////////////////////////////////
LOCAL void dumpEvents(const char* file, int line, const char* func, const char *msg);
#define DUMP_EVENTS(msg) dumpEvents(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

LOCAL void clearEvents();
#define CLEAR_EVENTS() clearEvents()

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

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
LOCAL bool isOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}


////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any))
    {
        // RunTime.Breakpoint(any, msg);
    }

    snprintf(byFunc, 512, "%s", label);
    if (RunTime.BreakpointActive(byFunc))
    {
        //RunTime.Breakpoint(byFunc, msg);
    }

    snprintf(byLabel, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byLabel))
    {
        //RunTime.Breakpoint(byLabel, msg);
    }

    if (BoolS("DumpOnFail") && failFlag)
    {

        cout << endl;
        DUMP_REGISTERS(msg);
        DUMP_EVENTS(msg);
    }

    if (BoolS("DumpRegisters") && !failFlag)
    {
        DUMP_REGISTERS(msg);
    }

    if (BoolS("DumpEvents") && !failFlag)
    {
        DUMP_EVENTS(msg);
    }

    if (RunTime.BreakpointActive("OnFail") && failFlag)
    {

        cout << msg << endl;
        if (BoolS("DumpRegisters"))
        {
            DUMP_REGISTERS(msg);
        }

        if (BoolS("DumpEvents"))
        {
            DUMP_EVENTS(msg);
        }

        RunTime.Breakpoint("OnFail", msg);
    }
    else if (BoolS("CompaundBreakpoins"))
    {
        //snprintf(name, 512, "%s (%s:%i)", label, func, line);
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            if (BoolS("DumpRegisters"))
            {
                DUMP_REGISTERS(msg);
            }

            if (BoolS("DumpEvents"))
            {
                DUMP_EVENTS(msg);
            }
            RunTime.Breakpoint(byLabel, msg);
        }
    }
    else
    {
        if (RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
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
LOCAL void Breakpoint(const char* file, int line, const char* func, string label)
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

        if ((BoolS(mTestName.c_str())) && (!systemFail))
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

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for GX1 instrument that supports pattern triggering
LOCAL utl_HWAttr& getHwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

////////////////////////////////////////////////////////////////////////////////
// TG_COMP_TRIG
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

LOCAL void dumpRegisters(const char* file, int line, const char* func, const char *msg)
{
    std::set<RegisterBus*> buses;

    {

        PinML allPins("AllPins");
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(getHwAttr());

        for (LTXC::Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr)
        {
            buses.insert(segItr->currRegisterBus());
        }

        printf("\n................................................................\n");
        //cout << file << ":" << line << ":" << "info: " << func << " : \"" << msg << "\"" << endl;
        cout << "Registers at " << msg << endl << endl;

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
                   " *"[(val >> 7) & 1],
                   val);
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
}

////////////////////////////////////////////////////////////////////////////////
LOCAL void dumpEvents(const char* file, int line, const char* func, const char *msg)
{
    if (isOnTester())
    {
        printf("\n................................................................\n");
        cout << "Events  at " << msg << " ";
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
        cout << endl;
    }
}

////////////////////////////////////////////////////////////////////////////////
LOCAL void clearEvents()
{
    if (isOnTester())
    {
        std::cout.setstate(std::ios_base::badbit);
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
        std::cout.clear();
    }
}

////////////////////////////////////////////////////////////////////////////////
struct BusTracer
{
    enum SWITCH
    {
        OFF,
        ON,
    };

    bool mIsOwner;
    BusTracer(SWITCH sw)
    {
        mIsOwner = 0;
        if (sw == ON) on();
    }

    void on()
    {
        if (BoolS("BusTracer"))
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

static BusTracer busTracer(BusTracer::OFF);

#define USES_BUS_TRACER  BusTracer busTracer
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
    static uint32_t loopNo = 0;
    loopNo++;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

    cout << endl;
    cout << "========================= Info =================================" << endl;
    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Loaded  Sites = " << LoadedSites << endl;
    cout << "Loop          = " << loopNo << endl;
    cout << endl;

    if ((loopNo % 8) == 0)
    {
//        printf("//////////////////\n");
//        system("/u/talton/bin/EVtest.py -t=ena_logs");
    }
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

////////////////////////////////////////////////////////////////////////////////
#if 1

TEST(TestSyncPatBurst)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPat", "SyncTablePat");
        CHECK(setupObjects.Valid());

        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPat");

        StringS const sync1("SyncRowPat1");
        StringS const sync2("SyncRowPat2");
        StringS const sync3("SyncRowPat3");
        StringS const sync4("SyncRowPat4");
        StringS const sync5("SyncRowPat5");
        StringS const sync6("SyncRowPat6");
        StringS const sync7("SyncRowPat7");
        StringS const sync8("SyncRowPat8");

        PinML const trigIn1("TrigIn1");
        PinML const trigIn2("TrigIn2");
        PinML const trigIn3("TrigIn3");
        PinML const trigIn4("TrigIn4");
        PinML const trigIn5("TrigIn5");
        PinML const trigIn6("TrigIn6");
        PinML const trigIn7("TrigIn7");
        PinML const trigIn8("TrigIn8");

        CHECK(PinML("TrigIn").Valid());

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);
        SYS.ConnectSyncRef(trigIn6, sync6);
        SYS.ConnectSyncRef(trigIn7, sync7);
        SYS.ConnectSyncRef(trigIn8, sync8);

        ////////////////////////////////////////////////////////////////////////
        // Syncronize History
        Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

        for (int i = 0; i < activeEvents.size(); i++)
        {
            if (activeEvents[i])
            {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        SYS.ClearTrigger(trigIn1);
        SYS.ClearTrigger(trigIn2);
        SYS.ClearTrigger(trigIn3);
        SYS.ClearTrigger(trigIn4);
        SYS.ClearTrigger(trigIn5);
        SYS.ClearTrigger(trigIn6);
        SYS.ClearTrigger(trigIn7);
        SYS.ClearTrigger(trigIn8);

//        TIME.Wait(0.1);

        {
            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            failFlag |= trig1Fail |= !(false == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            failFlag |= trig2Fail |= !(false == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            failFlag |= trig3Fail |= !(false == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
            failFlag |= trig4Fail |= !(false == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
            failFlag |= trig5Fail |= !(false == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
            failFlag |= trig6Fail |= !(false == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
            failFlag |= trig7Fail |= !(false == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
            failFlag |= trig8Fail |= !(false == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false]);
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                printf("\n");

                CHECK(!failFlag);

                if (1)
                {
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));
                }
            }
            BREAKPOINT("BeforeTest", failFlag);
        }

        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);

        for (uint32_t trigNo = 0; trigNo < 8; trigNo++)
        {
            CLEAR_EVENTS();

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            bool trig1 = trigNo == 0;
            bool trig2 = trigNo == 1;
            bool trig3 = trigNo == 2;
            bool trig4 = trigNo == 3;
            bool trig5 = trigNo == 4;
            bool trig6 = trigNo == 5;
            bool trig7 = trigNo == 6;
            bool trig8 = trigNo == 7;

            if (IntS("Verbose") > 0)
            {
                string tab = "  ";
                printf("\n________________________________________________________________\n");
                cout << "Running Test With Following Parameters ( combination " << trigNo + 1 << " )" << endl << endl;
                cout << tab << "trig1 (pat) " << ((const char*[] ) { "Off", "On" } )[trig1] << endl;
                cout << tab << "trig2 (pat) " << ((const char*[] ) { "Off", "On" } )[trig2] << endl;
                cout << tab << "trig3 (pat) " << ((const char*[] ) { "Off", "On" } )[trig3] << endl;
                cout << tab << "trig4 (pat) " << ((const char*[] ) { "Off", "On" } )[trig4] << endl;
                cout << tab << "trig5 (pat) " << ((const char*[] ) { "Off", "On" } )[trig5] << endl;
                cout << tab << "trig6 (pat) " << ((const char*[] ) { "Off", "On" } )[trig6] << endl;
                cout << tab << "trig7 (pat) " << ((const char*[] ) { "Off", "On" } )[trig7] << endl;
                cout << tab << "trig8 (pat) " << ((const char*[] ) { "Off", "On" } )[trig8] << endl;
                cout << endl;
            }

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            // TIME.Wait(0.5);
            {
                ////////////////////////////////////////////////////////////////
                // Syncronize History
                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

                for (int i = 0; i < activeEvents.size(); i++)
                {
                    if (activeEvents[i])
                    {
                        activeEvents[i]->syncronizeHistory(hwc);
                        break;
                    }
                }

                failFlag |= trig1Fail |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1)));
                failFlag |= trig2Fail |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2)));
                failFlag |= trig3Fail |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3))) | BoolS("ForceFail");
                failFlag |= trig4Fail |= !(trig4 == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), trig4)));
                failFlag |= trig5Fail |= !(trig5 == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), trig5)));
                failFlag |= trig6Fail |= !(trig6 == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), trig6)));
                failFlag |= trig7Fail |= !(trig7 == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), trig7)));
                failFlag |= trig8Fail |= !(trig8 == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), trig8)));

                if (failFlag || (IntS("Verbose") > 0))
                {
                    const char* onOff[] = { "Off", "On" };
                    const char* passFail[] = { "", "Yes" };

                    printf("%12s%s", "", "________________________________________________________________\n");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3], onOff[trig4], onOff[trig5], onOff[trig6], onOff[trig7], onOff[trig8]);
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                    printf("\n");

                    CHECK(!failFlag);

                }
                BREAKPOINT("AfterTest", failFlag);
            }

            SYS.ClearTrigger(trigIn1);
            SYS.ClearTrigger(trigIn2);
            SYS.ClearTrigger(trigIn3);
            SYS.ClearTrigger(trigIn4);
            SYS.ClearTrigger(trigIn5);
            SYS.ClearTrigger(trigIn6);
            SYS.ClearTrigger(trigIn7);
            SYS.ClearTrigger(trigIn8);

//            TIME.Wait(0.1);

            expectCycles += 13;
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        }

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        expectCycles += 7;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        {
            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            failFlag |= trig1Fail |= !(false == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            failFlag |= trig2Fail |= !(false == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            failFlag |= trig3Fail |= !(false == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
            failFlag |= trig4Fail |= !(false == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
            failFlag |= trig5Fail |= !(false == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
            failFlag |= trig6Fail |= !(false == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
            failFlag |= trig7Fail |= !(false == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
            failFlag |= trig8Fail |= !(false == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false]);
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                printf("\n");

                CHECK(!failFlag);

            }
            BREAKPOINT("AfterTest", failFlag);
        }

        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);
        SYS.DisconnectSyncRef(trigIn6);
        SYS.DisconnectSyncRef(trigIn7);
        SYS.DisconnectSyncRef(trigIn8);

        DIGITAL.DisconnectSyncRefs();
    }

    CLEAR_EVENTS();
}

#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(TestSyncPattern)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPat", "SyncTablePat");
        CHECK(setupObjects.Valid());

        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternPat");

        StringS const sync1("SyncRowPat1");
        StringS const sync2("SyncRowPat2");
        StringS const sync3("SyncRowPat3");
        StringS const sync4("SyncRowPat4");
        StringS const sync5("SyncRowPat5");
        StringS const sync6("SyncRowPat6");
        StringS const sync7("SyncRowPat7");
        StringS const sync8("SyncRowPat8");

        PinML const trigIn1("TrigIn1");
        PinML const trigIn2("TrigIn2");
        PinML const trigIn3("TrigIn3");
        PinML const trigIn4("TrigIn4");
        PinML const trigIn5("TrigIn5");
        PinML const trigIn6("TrigIn6");
        PinML const trigIn7("TrigIn7");
        PinML const trigIn8("TrigIn8");

        CHECK(PinML("TrigIn").Valid());

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);
        SYS.ConnectSyncRef(trigIn6, sync6);
        SYS.ConnectSyncRef(trigIn7, sync7);
        SYS.ConnectSyncRef(trigIn8, sync8);

        Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

        ////////////////////////////////////////////////////////////////////////
        // Syncronize History
        for (int i = 0; i < activeEvents.size(); i++)
        {
            if (activeEvents[i])
            {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }

        SYS.ClearTrigger(trigIn1);
        SYS.ClearTrigger(trigIn2);
        SYS.ClearTrigger(trigIn3);
        SYS.ClearTrigger(trigIn4);
        SYS.ClearTrigger(trigIn5);
        SYS.ClearTrigger(trigIn6);
        SYS.ClearTrigger(trigIn7);
        SYS.ClearTrigger(trigIn8);

//        TIME.Wait(0.1);

        {
            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            failFlag |= trig1Fail |= !(false == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            failFlag |= trig2Fail |= !(false == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            failFlag |= trig3Fail |= !(false == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
            failFlag |= trig4Fail |= !(false == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
            failFlag |= trig5Fail |= !(false == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
            failFlag |= trig6Fail |= !(false == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
            failFlag |= trig7Fail |= !(false == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
            failFlag |= trig8Fail |= !(false == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false]);
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                printf("\n");

                CHECK(!failFlag);

                if (1)
                {
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
                    CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));
                }
            }
            BREAKPOINT("BeforeTest", failFlag);
        }

        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);

        for (uint32_t trigNo = 0; trigNo < 8; trigNo++)
        {
            CLEAR_EVENTS();

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            bool trig1 = trigNo == 0;
            bool trig2 = trigNo == 1;
            bool trig3 = trigNo == 2;
            bool trig4 = trigNo == 3;
            bool trig5 = trigNo == 4;
            bool trig6 = trigNo == 5;
            bool trig7 = trigNo == 6;
            bool trig8 = trigNo == 7;

            if (IntS("Verbose") > 0)
            {
                string tab = "  ";
                printf("\n________________________________________________________________\n");
                cout << "Running Test With Following Parameters ( combination " << trigNo + 1 << ")" << endl << endl;
                cout << tab << "trig1 (pat) " << ((const char*[] ) { "Off", "On" } )[trig1] << endl;
                cout << tab << "trig2 (pat) " << ((const char*[] ) { "Off", "On" } )[trig2] << endl;
                cout << tab << "trig3 (pat) " << ((const char*[] ) { "Off", "On" } )[trig3] << endl;
                cout << tab << "trig4 (pat) " << ((const char*[] ) { "Off", "On" } )[trig4] << endl;
                cout << tab << "trig5 (pat) " << ((const char*[] ) { "Off", "On" } )[trig5] << endl;
                cout << tab << "trig6 (pat) " << ((const char*[] ) { "Off", "On" } )[trig6] << endl;
                cout << tab << "trig7 (pat) " << ((const char*[] ) { "Off", "On" } )[trig7] << endl;
                cout << tab << "trig8 (pat) " << ((const char*[] ) { "Off", "On" } )[trig8] << endl;
                cout << endl;
            }

            if (isOnTester())
            {
                CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
            }

            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            //  TIME.Wait(0.5);

            {
                ////////////////////////////////////////////////////////////////
                // Syncronize History
                for (int i = 0; i < activeEvents.size(); i++)
                {
                    if (activeEvents[i])
                    {
                        activeEvents[i]->syncronizeHistory(hwc);
                        break;
                    }
                }

                failFlag |= trig1Fail |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1)));
                failFlag |= trig2Fail |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2)));
                failFlag |= trig3Fail |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3)));
                failFlag |= trig4Fail |= !(trig4 == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), trig4)));
                failFlag |= trig5Fail |= !(trig5 == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), trig5)));
                failFlag |= trig6Fail |= !(trig6 == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), trig6)));
                failFlag |= trig7Fail |= !(trig7 == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), trig7)));
                failFlag |= trig8Fail |= !(trig8 == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), trig8)));

                if (failFlag || (IntS("Verbose") > 0))
                {
                    const char* onOff[] = { "Off", "On" };
                    const char* passFail[] = { "", "Yes" };

                    printf("%12s%s", "", "________________________________________________________________\n");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3], onOff[trig4], onOff[trig5], onOff[trig6], onOff[trig7], onOff[trig8]);
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                    printf("\n");

                    CHECK(!failFlag);
                }
            }

            BREAKPOINT("AfterTest", failFlag);

            SYS.ClearTrigger(trigIn1);
            SYS.ClearTrigger(trigIn2);
            SYS.ClearTrigger(trigIn3);
            SYS.ClearTrigger(trigIn4);
            SYS.ClearTrigger(trigIn5);
            SYS.ClearTrigger(trigIn6);
            SYS.ClearTrigger(trigIn7);
            SYS.ClearTrigger(trigIn8);

//            TIME.Wait(0.1);

            expectCycles += 13;
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        }

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        expectCycles += 7;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        {
            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            failFlag |= trig1Fail |= !(false == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            failFlag |= trig2Fail |= !(false == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            failFlag |= trig3Fail |= !(false == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
            failFlag |= trig4Fail |= !(false == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
            failFlag |= trig5Fail |= !(false == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
            failFlag |= trig6Fail |= !(false == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
            failFlag |= trig7Fail |= !(false == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
            failFlag |= trig8Fail |= !(false == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false]);
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                printf("\n");

                CHECK(!failFlag);

            }
            BREAKPOINT("AfterTest", failFlag);
        }

        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);
        SYS.DisconnectSyncRef(trigIn6);
        SYS.DisconnectSyncRef(trigIn7);
        SYS.DisconnectSyncRef(trigIn8);

        DIGITAL.DisconnectSyncRefs();

    }
    CLEAR_EVENTS();
}
#endif

////////////////////////////////////////////////////////////////////////////////
#if 1
TEST(TestSyncPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {

        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPin", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPin", "SyncTablePin");
        CHECK(setupObjects.Valid());

        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPin");

        StringS const sync1("SyncRowPin1");
        StringS const sync2("SyncRowPin2");
        StringS const sync3("SyncRowPin3");

        PinML const trigIn1("TrigIn1");
        PinML const trigIn2("TrigIn2");
        PinML const trigIn3("TrigIn3");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigPins").Valid());

        for (uint32_t combinationNo = 0; combinationNo < 8; combinationNo++)
        {
            CLEAR_EVENTS();

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;

            bool trig1 = combinationNo & 1;
            bool trig2 = combinationNo & 2;
            bool trig3 = combinationNo & 4;

            if (IntS("Verbose") > 0)
            {
                string tab = "  ";
                printf("\n________________________________________________________________\n");
                cout << "Running Test With Following Parameters ( combination " << combinationNo + 1 << " )" << endl << endl;
                cout << tab << "trig1 (seg1) " << ((const char*[] ) { "Off", "On" } )[trig1] << endl;
                cout << tab << "trig2 (seg2) " << ((const char*[] ) { "Off", "On" } )[trig2] << endl;
                cout << tab << "trig3 (seg3) " << ((const char*[] ) { "Off", "On" } )[trig3] << endl;
                cout << endl;
            }

            ////////////////////////////////////////////////////////////////////
            // Connect generators
            if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
            if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
            if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOL, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

            ////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigIn1, sync1);
            SYS.ConnectSyncRef(trigIn2, sync2);
            SYS.ConnectSyncRef(trigIn3, sync3);

            // TIME.Wait(0.1);
            Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            SYS.ClearTrigger(trigIn1);
            SYS.ClearTrigger(trigIn2);
            SYS.ClearTrigger(trigIn3);

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));

            BREAKPOINT("BeforeTest", 0);


            TM_RESULT exepectedResult = TM_PASS;
            if (trig1|| trig2 ||  trig3)
            {
                // The functional test will fail because pins trig1,trig2, and trig3 are connected to SyncRef and have functional strobe. See SPR 160413
                exepectedResult = TM_FAIL;
            }

            TMResultM result = DIGITAL.TestPattern(burstName, false, exepectedResult);
            CHECK_EQUAL(exepectedResult, result);

            UnsignedM counter;
            UnsignedM expectCycles = 100;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            // TIME.Wait(0.5);
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            failFlag |= trig1Fail |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1)));
            failFlag |= trig2Fail |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2))) | BoolS("ForceFail");
            failFlag |= trig3Fail |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3)));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s\n", "", "trig1", "trig2", "trig3");
                printf("%12s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3]);
                printf("%12s%8s%8s%8s\n", "", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail]);
                printf("\n");

                CHECK(!failFlag);

                if (0)
                {
                    CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1)));
                    CHECK_EQUAL(trig2, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2)));
                    CHECK_EQUAL(trig3, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3)));

                }
            }

            BREAKPOINT("AfterTest", failFlag);

            // disconnect
            SYS.DisconnectSyncRef(trigIn1);
            SYS.DisconnectSyncRef(trigIn2);
            SYS.DisconnectSyncRef(trigIn3);

            DIGITAL.DisconnectSyncRefs();
        }
    }
    CLEAR_EVENTS();
}
#endif

//------------------------------------------------------------------------------
#if 1

TEST(TestSyncPinPat)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {
        // Connect
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPinPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPinPat", "SyncTablePinPat");
        CHECK(setupObjects.Valid());

        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());

        ////////////////////////////////////////////////////////////////////////
        StringS const PatternName("PatternPinPat");

        StringS const sync1("SyncRowPin1");
        StringS const sync2("SyncRowPin2");
        StringS const sync3("SyncRowPin3");
        StringS const sync4("SyncRowPat4");
        StringS const sync5("SyncRowPat5");
        StringS const sync6("SyncRowPat6");
        StringS const sync7("SyncRowPat7");
        StringS const sync8("SyncRowPat8");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(PatternName);        // connects sync4-sync8

        PinML const trigIn1("TrigIn1");
        PinML const trigIn2("TrigIn2");
        PinML const trigIn3("TrigIn3");
        PinML const trigIn4("TrigIn4");
        PinML const trigIn5("TrigIn5");
        PinML const trigIn6("TrigIn6");
        PinML const trigIn7("TrigIn7");
        PinML const trigIn8("TrigIn8");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigPins").Valid());

        for (uint32_t combinationNo = 0; combinationNo < 8; combinationNo++)
        {
            CLEAR_EVENTS();

            bool failFlag = false;
            bool trig1Fail = false;
            bool trig2Fail = false;
            bool trig3Fail = false;
            bool trig4Fail = false;
            bool trig5Fail = false;
            bool trig6Fail = false;
            bool trig7Fail = false;
            bool trig8Fail = false;

            bool trig1 = combinationNo & 1;
            bool trig2 = combinationNo & 2;
            bool trig3 = combinationNo & 4;

            if (IntS("Verbose") > 0)
            {
                string tab = "  ";
                printf("\n________________________________________________________________\n");
                cout << "Running Test With Following Parameters ( combination " << combinationNo + 1 << " )" << endl << endl;

                cout << tab << "trig1 (seg1) " << ((const char*[] ) { "Off", "On" } )[trig1] << endl;
                cout << tab << "trig2 (seg2) " << ((const char*[] ) { "Off", "On" } )[trig2] << endl;
                cout << tab << "trig3 (seg3) " << ((const char*[] ) { "Off", "On" } )[trig3] << endl;
                cout << tab << "trig4 (pat)  " << ((const char*[] ) { "Off", "On" } )[true] << endl;
                cout << tab << "trig5 (pat)  " << ((const char*[] ) { "Off", "On" } )[true] << endl;
                cout << tab << "trig6 (pat)  " << ((const char*[] ) { "Off", "On" } )[true] << endl;
                cout << tab << "trig7 (pat)  " << ((const char*[] ) { "Off", "On" } )[true] << endl;
                cout << tab << "trig8 (pat)  " << ((const char*[] ) { "Off", "On" } )[true] << endl;
                cout << endl;
            }

            ////////////////////////////////////////////////////////////////////
            // Connect generators
            if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
            if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
            if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

            Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

            ////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigIn1, sync1);
            SYS.ConnectSyncRef(trigIn2, sync2);
            SYS.ConnectSyncRef(trigIn3, sync3);
            SYS.ConnectSyncRef(trigIn4, sync4);
            SYS.ConnectSyncRef(trigIn5, sync5);
            SYS.ConnectSyncRef(trigIn6, sync6);
            SYS.ConnectSyncRef(trigIn7, sync7);
            SYS.ConnectSyncRef(trigIn8, sync8);

//            TIME.Wait(0.1);

            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            SYS.ClearTrigger(trigIn1);
            SYS.ClearTrigger(trigIn2);
            SYS.ClearTrigger(trigIn3);
            SYS.ClearTrigger(trigIn4);
            SYS.ClearTrigger(trigIn5);
            SYS.ClearTrigger(trigIn6);
            SYS.ClearTrigger(trigIn7);
            SYS.ClearTrigger(trigIn8);
#if B==1
            Core::Resource rscr("Slot30_EVS");
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            hwc.getRegister().setResource(rscr);
//            hwc.getRegister().write(THCTL::SEG1::EVS::EVLATCH0, 0XFFFFFFFF);
            int preEvState(hwc.getRegister().read(THCTL::SEG1::EVS::EVLATCH0));
#endif

            {
                bool failFlag = false;
                bool trig1Fail = false;
                bool trig2Fail = false;
                bool trig3Fail = false;
                bool trig4Fail = false;
                bool trig5Fail = false;
                bool trig6Fail = false;
                bool trig7Fail = false;
                bool trig8Fail = false;

                failFlag |= trig1Fail |= !(false == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
                failFlag |= trig2Fail |= !(false == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
                failFlag |= trig3Fail |= !(false == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
                failFlag |= trig4Fail |= !(false == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
                failFlag |= trig5Fail |= !(false == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
                failFlag |= trig6Fail |= !(false == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
                failFlag |= trig7Fail |= !(false == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
                failFlag |= trig8Fail |= !(false == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));

                if (failFlag || (IntS("Verbose") > 0))
                {
                    const char* onOff[] = { "Off", "On" };
                    const char* passFail[] = { "", "Yes" };

                    printf("%12s%s", "", "________________________________________________________________\n");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false], onOff[false]);
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                    printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                    printf("\n");

                    CHECK(!failFlag);
                }
                BREAKPOINT("BeforeTest", failFlag);
            }

#if B==1
            hwc.getRegister().setResource(rscr);
//            hwc.getRegister().write(THCTL::SEG1::EVS::EVLATCH0, 0XFFFFFFFF);
            int midEvState(hwc.getRegister().read(THCTL::SEG1::EVS::EVLATCH0));
#endif
//            BREAKPOINT("BeforeTest", 0);

            DIGITAL.SetTimeout(2);
            TM_RESULT exepectedResult = TM_PASS;
            if (trig1|| trig2 ||  trig3)
            {
                // The functional test will fail because pins trig1,trig2, and trig3 are connected to SyncRef and have functional strobe. See SPR 160413
                exepectedResult = TM_FAIL;
            }

            TMResultM result = DIGITAL.TestPattern(PatternName, false, exepectedResult);
            CHECK_EQUAL(exepectedResult, result);

#if B==1
            hwc.getRegister().setResource(rscr);
            int postEvState(hwc.getRegister().read(THCTL::SEG1::EVS::EVLATCH0));
//            printf("preEvState = 0x%08X, midEvState = 0x%08X, postEvState = 0x%08X\n", preEvState, midEvState, postEvState);
#endif

            UnsignedM counter;
            UnsignedM expectCycles = 400;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

//            TIME.Wait(0.5);
            ////////////////////////////////////////////////////////////////////
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++)
            {
                if (activeEvents[i])
                {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }

            failFlag |= (trig1Fail |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1))));
            failFlag |= (trig2Fail |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2))));
            failFlag |= (trig3Fail |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3))));
            failFlag |= (trig4Fail |= !(true == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn3.GetNumPins(), true))));
            failFlag |= (trig5Fail |= !(true == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn3.GetNumPins(), true))));
            failFlag |= (trig6Fail |= !(true == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn3.GetNumPins(), true))));
            failFlag |= (trig7Fail |= !(true == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn3.GetNumPins(), true))));
            failFlag |= (trig8Fail |= !(true == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn3.GetNumPins(), true))));

            if (failFlag || (IntS("Verbose") > 0))
            {
                const char* onOff[] = { "Off", "On" };
                const char* passFail[] = { "", "Yes" };

                printf("%12s%s", "", "________________________________________________________________\n");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3], onOff[true], onOff[true], onOff[true], onOff[true], onOff[true]);
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
                printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail], passFail[trig4Fail], passFail[trig5Fail], passFail[trig6Fail], passFail[trig7Fail], passFail[trig8Fail]);
                printf("\n");

                CHECK(!failFlag);
            }

            BREAKPOINT("AfterTest", failFlag);

            // disconnect
            SYS.DisconnectSyncRef(trigIn1);
            SYS.DisconnectSyncRef(trigIn2);
            SYS.DisconnectSyncRef(trigIn3);
            SYS.DisconnectSyncRef(trigIn4);
            SYS.DisconnectSyncRef(trigIn5);
            SYS.DisconnectSyncRef(trigIn6);
            SYS.DisconnectSyncRef(trigIn7);
            SYS.DisconnectSyncRef(trigIn8);

            if (trig1) DIGITAL.DisconnectSyncRef(sync1);
            if (trig2) DIGITAL.DisconnectSyncRef(sync2);
            if (trig3) DIGITAL.DisconnectSyncRef(sync3);
        }

        ////////////////////////////////////////////////////////////////////////
        // Disconnect SyncRefs
        DIGITAL.DisconnectSyncRef(sync1);
        DIGITAL.DisconnectSyncRef(sync2);
        DIGITAL.DisconnectSyncRef(sync3);
        DIGITAL.DisconnectSyncRefs();

    }
    CLEAR_EVENTS();
}
#endif

#if 1

TEST(TestOutPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((BoolS(testName.c_str())) && (!systemFail))
    {

        // busTracer.on();
        DigitalCmpStateM sumulatedValue = DIGITAL_CMP_STATE_LOW;
        DigitalCmpStateM1D compareState;
        
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_HIGH);

        UnitTestSetupObjects setupObjects("TestGroupOutPin", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupOutPin", "SyncTablePin");
        CHECK(setupObjects.Valid());

        Core::TesterBusIf tbusIf;
        Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
        Core::HWContext &hwc(tInfo.getHWContext());

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.TestPattern("PatternOutPin1", false, TM_PASS);
            DIGITAL.ReadCompareState("TrigOut", compareState, sumulatedValue);
            if (compareState.AnyEqual(DIGITAL_CMP_STATE::DIGITAL_CMP_STATE_FLOAT))
            {
                cout << "Skipping. The reason: the test is supposed to run only if odd-even adapter board is mounted" << endl;
                return;
            }
        }

        BREAKPOINT("AfterTest", 0);

        //DIGITAL.SetActiveKeepAlivePattern("PatKap");

        StringS const burstName("PatternOutPin2");

        StringS const sync1("SyncRowPin1");
        StringS const sync2("SyncRowPin2");
        StringS const sync3("SyncRowPin3");

        PinML const trigIn1("TrigIn1");
        PinML const trigIn2("TrigIn2");
        PinML const trigIn3("TrigIn3");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigPins").Valid());

        bool trig1 = true;
        bool trig2 = false;
        bool trig3 = true;

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

        if (IntS("Verbose") > 0) DUMP_EVENTS("Before Connect actors (expect no events)");
        CLEAR_EVENTS();

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);

        for (uint32_t i = 0; i < 3; i++)
        ////////////////////////////////////////////////////////////////////////
        {

            ////////////////////////////////////////////////////////////////////
            {
                CLEAR_EVENTS();

                BOOL failFlag = false;
                BOOL trig1Fail = false;
                BOOL trig2Fail = false;
                BOOL trig3Fail = false;

                Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());

                ////////////////////////////////////////////////////////////////
                // Syncronize History
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }

                SYS.ClearTrigger(trigIn1);
                SYS.ClearTrigger(trigIn2);
                SYS.ClearTrigger(trigIn3);

                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));

                DIGITAL.SetTimeout(2);
                DIGITAL.ReadCompareState("TrigOut", compareState, sumulatedValue);

                if (IntS("Verbose") > 0) DUMP_EVENTS("Before Test (expect no events)");
                CLEAR_EVENTS();

                BREAKPOINT("BeforeTest", 0);

                DIGITAL.TestPattern(burstName, false, TM_PASS);

                UnsignedM counter;
                UnsignedM expectCycles = 100;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
                CHECK_EQUAL(expectCycles, counter);

                ////////////////////////////////////////////////////////////////
                // Syncronize History
                for (int j = 0; j < activeEvents.size(); j++)
                {
                    if (activeEvents[j])
                    {
                        activeEvents[j]->syncronizeHistory(hwc);
                        break;
                    }
                }

                failFlag |= (trig1Fail |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1))));
                failFlag |= (trig2Fail |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2))));
                failFlag |= (trig3Fail |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3))));

                if (failFlag || (IntS("Verbose") > 0))
                {

                    const char* onOff[] = { "N", "Y" };
                    const char* passFail[] = { "", "Yes" };

                    printf("%12s%s", "", "___________________________________\n");
                    printf("\n");
                    cout << "Test " << i << endl;
                    cout << "Before burst compare state was " << compareState << endl;
                    printf("\n");
                    printf("%12s%8s%8s%8s\n", "", "trig1", "trig2", "trig3");
                    printf("%12s%8s%8s%8s\n", "yes/no", onOff[trig1], onOff[trig2], onOff[trig3]);
                    printf("%12s%8s%8s%8s\n", "", "-----", "-----", "-----");
                    printf("%12s%8s%8s%8s\n", "fail", passFail[trig1Fail], passFail[trig2Fail], passFail[trig3Fail]);
                    printf("%12s%s", "", "___________________________________\n");
                    printf("\n");
                }

                CHECK(!failFlag);
                BREAKPOINT("AfterTest", failFlag);

                trig1 = false;
                trig2 = false;
                trig3 = false;

            }
        }
        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);

        DIGITAL.DisconnectSyncRef(sync1);
        DIGITAL.DisconnectSyncRef(sync2);
        DIGITAL.DisconnectSyncRef(sync3);
    }

    // busTracer.off();
    CLEAR_EVENTS();
}

#endif

