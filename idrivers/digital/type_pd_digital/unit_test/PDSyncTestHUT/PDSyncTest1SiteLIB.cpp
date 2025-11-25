#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/eventbus/EventFolder.h"
#include <unit_test/LtxUtso.h>
#include <UnisonDriver.h>

#include <config/phx_pd3x/PD3xGlobals.h>
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "pd_digital.h"


////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace PHX_PD3x;
using namespace SEG1;
using namespace PD3;
using namespace Cosmos;
using namespace std;

#define LOCAL static

////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

class EntryExitMessage;
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag);
LOCAL void Breakpoint(const char* file, int line, const char* func, string label);
#define BREAKPOINT(name, failFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), failFlag)

LOCAL void dumpRegisters(const char* file, int line, const char* func, const char *msg);
#define DUMP_REGISTERS(msg) dumpRegisters(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

LOCAL void dumpEvents(const char* file, int line, const char* func, const char *msg);
#define DUMP_EVENTS(msg) dumpEvents(__FILE__,__LINE__,__CLASS_NAME__.c_str(),msg)

LOCAL void clearEvents();
#define CLEAR_EVENTS() clearEvents()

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

    static bool isOnTester()
    {
        static bool onTester = evc_RunTime::ConnectedToTester();
        return onTester;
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
        DIGITAL.SetInstrumentMode("AllDrivePins", "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode ("AllDrivePins", DIGITAL_LD_MODE_VTT);
        DIGITAL.SetLoadMode ("AllComparePins", DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        DIGITAL.Initialize(FromPins + ToPins);
        VI.Initialize(FromPins + ToPins);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 4 mA);
        VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 2 mA);
        VI.Force(FromPins, VI_FORCE_I, 0 mA, 4 mA, 40 mV, -100 mV);
        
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
//| [6:0]     |  RW |  0    |  CH:  Channel to select as trigger source.    |
//+-----------+-----+-------+-----------------------------------------------+

LOCAL void dumpRegisters(const char* file, int line, const char* func, const char *msg)
{
    std::set<RegisterBus*> buses;

    {

        PinML allPins("AllPins");
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        // KK iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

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
    
    printf("\n................................................................\n");
    cout << "Events  at " << msg << " ";
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    cout << endl;

}

////////////////////////////////////////////////////////////////////////////////
LOCAL void clearEvents()
{
    std::cout.setstate(std::ios_base::badbit);
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
    std::cout.clear();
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
    OpVar var("PatTrigOnly");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)){
        //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
        if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
            CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1677, 00, 01))); // LTXC_PHX_MAINSTREET_VTAP5
        } else {
            // The PD3x SQA Finger Board (part # 974-1841) is assembled in the DMDx 50 OHM Fixture Board for SQA testing
            CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6436, 0, 100))); // LTXC_50 OHM Fixture Board
        }
    }
}

void PrintTriggerTestParam(uint32_t combination, int numTrigs, bool trig1=false,bool trig2=false,bool trig3=false,bool trig4=false,bool trig5=false,bool trig6=false,bool trig7=false,bool trig8=false)
{
    if (IntS("Verbose") > 0)
    {
        const char* onOff[] = { "false", "true" };
        string tab = "  ";

        cout << ("\n________________________________________________________________\n");
        cout << "Running Test With Following Parameters ( combination " << (combination + 1) << ")" << endl << endl;
       
        cout << tab << "trig1 (pat) " << onOff[trig1] << endl;
        cout << tab << "trig2 (pat) " << onOff[trig2] << endl;
        cout << tab << "trig3 (pat) " << onOff[trig3] << endl;
        cout << tab << "trig4 (pat) " << onOff[trig4] << endl;
        if (numTrigs > 4)
        {
            cout << tab << "trig5 (pat) " << onOff[trig5] << endl;
            cout << tab << "trig6 (pat) " << onOff[trig6] << endl;
            cout << tab << "trig7 (pat) " << onOff[trig7] << endl;
            cout << tab << "trig8 (pat) " << onOff[trig8] << endl;
        }
        cout << endl;
    }    
}

void CheckTriggerStatus(std::string bpText, bool checkFalse, int numTrigs, bool trig1=false,bool trig2=false,bool trig3=false,bool trig4=false,bool trig5=false,bool trig6=false,bool trig7=false,bool trig8=false)
{
    IMPORT_UT_CONTEXT();  // bring in CHECK_EQUAL and CHECK

    PinML const trigIn1("TrigIn1");
    PinML const trigIn2("TrigIn2");
    PinML const trigIn3("TrigIn3");
    PinML const trigIn4("TrigIn4");
    PinML const trigIn5("TrigIn5");
    PinML const trigIn6("TrigIn6");
    PinML const trigIn7("TrigIn7");
    PinML const trigIn8("TrigIn8");

    bool failState = false;
    bool fail1State = false;
    bool fail2State = false;
    bool fail3State = false;
    bool fail4State = false;
    bool fail5State = false;
    bool fail6State = false;
    bool fail7State = false;
    bool fail8State = false;

    failState |= fail1State |= !(trig1 == SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), trig1)));
    failState |= fail2State |= !(trig2 == SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), trig2)));
    failState |= fail3State |= !(trig3 == SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), trig3))) | BoolS("ForceFail");
    if (numTrigs > 3)
    failState |= fail4State |= !(trig4 == SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), trig4)));
    if (numTrigs > 4)
    {
        failState |= fail5State |= !(trig5 == SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), trig5)));
        failState |= fail6State |= !(trig6 == SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), trig6)));
        failState |= fail7State |= !(trig7 == SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), trig7)));
        failState |= fail8State |= !(trig8 == SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), trig8)));    
    }

    if (failState || (IntS("Verbose") > 0))
    {
        const char* onOff[] = { "Off", "On" };
        const char* passFail[] = { "false", "true" };

        printf("%12s%s", "", "________________________________________________________________\n");
        if (numTrigs > 4)
        {
            printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4", "trig5", "trig6", "trig7", "trig8");
            printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3], onOff[trig4], onOff[trig5], onOff[trig6], onOff[trig7], onOff[trig8]);
            printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "", "-----", "-----", "-----", "-----", "-----", "-----", "-----", "-----");
            printf("%12s%8s%8s%8s%8s%8s%8s%8s%8s\n", "failed", passFail[fail1State], passFail[fail2State], passFail[fail3State], passFail[fail4State], passFail[fail5State], passFail[fail6State], passFail[fail7State], passFail[fail8State]);
        }
        else 
        {
            printf("%12s%8s%8s%8s%8s\n", "", "trig1", "trig2", "trig3", "trig4");
            printf("%12s%8s%8s%8s%8s\n", "on/off", onOff[trig1], onOff[trig2], onOff[trig3], onOff[trig4]);
            printf("%12s%8s%8s%8s%8s\n", "", "-----", "-----", "-----","-----" );
            printf("%12s%8s%8s%8s%8s\n", "failed", passFail[fail1State], passFail[fail2State], passFail[fail3State], passFail[fail4State]);
        }
        printf("\n");

        CHECK(!failState);
        if (checkFalse)
        {
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn1, BoolM1D(trigIn1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2, BoolM1D(trigIn2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn3, BoolM1D(trigIn3.GetNumPins(), false)));
            if (numTrigs > 3)
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn4, BoolM1D(trigIn4.GetNumPins(), false)));
            if (numTrigs > 4)
            {
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn5, BoolM1D(trigIn5.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn6, BoolM1D(trigIn6.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn7, BoolM1D(trigIn7.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn8, BoolM1D(trigIn8.GetNumPins(), false)));
            }
        }
    }
    BREAKPOINT(bpText.c_str(), failState);
}


//----------------------------------------------------------------------------

static bool GX1Installed = false, DPIN96Installed = false, PD3xInstalled = false, DBDone = false;


TEST(AdapterBoardSetup)
{

    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    const int numImas(SYS.GetNumberOfIMAModules());

    const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
    // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
    const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? ((numImas > 1) ? (isVtap ? 36 : 46) : (isVtap ? 4 : 14)) : gx1OrDpin96SlotEnv);

    const int pd3xSlotEnv(getPd3xSlotEnv());
    // if env is not set, use default slot (5); otherwise, use the slot from env
    const int pd3xSlot(pd3xSlotEnv == -1 ?((numImas > 1) ? 37 : 5) : pd3xSlotEnv);

    BoolS isGx1Dpin96SlotValid(false);
    BoolS isPd3xSlotValid(false);
    BoardInfoStruct gx1Dpin96Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, gx1Dpin96Slot, isGx1Dpin96SlotValid);
    BoardInfoStruct pd3xInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, pd3xSlot, isPd3xSlotValid);

    StringS AdapterObjectName("");
    if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_GX1") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_GX1_256") == 0))) &&
        (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
    {
        GX1Installed = true;
        PD3xInstalled = true;
        AdapterObjectName = "GX1x_PD3x_Board";
        if (numImas > 1) AdapterObjectName += "_Mima";
        if (isVtap)
            AdapterObjectName += "_DxV";
    }
    else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
             (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
    {
        DPIN96Installed = true;
        PD3xInstalled = true;
        AdapterObjectName = "DPIN96_PD3x_Board";
        if (numImas > 1) AdapterObjectName += "_Mima";
        if (isVtap)
            AdapterObjectName += "_DxV";
    }
    //NO GX or DPin
    else {
        BoolS SlotValid(false);
        IntS imaMod(SYS.GetIMAModuleNumber());
        int slot((imaMod == 0) ? 1 : 33);
        int numOfBoards(20 + slot);
        for ( ; slot < numOfBoards && PD3xInstalled == false; slot++) {
            BoardInfoStruct Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
            if ((SlotValid) && ((strcmp(Info.PartName, "PHX_PD3x") == 0))) {
                PD3xInstalled = true;
                break;
            }
        }
        if (PD3xInstalled)
            AdapterObjectName = "PD_Only_AdapterBoard";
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


//----------------------------------------------------------------------------

TEST(SystemCheckTest)
{
    systemFail = false;

    OpVar var("SystemCheckTest");
    OpVar Trigvar("PatTrigOnly");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false) || (DBDone == false) || Trigvar.Valid() && (Trigvar.GetContent().GetBoolValue() == true)) {
        cout << endl << endl << "Skipping TEST(SystemCheckTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(SystemCheckTest)" << endl;
    
    if((GX1Installed == false && DPIN96Installed == false)){
        CHECK(false);
        systemFail = true;
        cout << endl << endl << "TEST(SystemCheckTest) failed, no GX or DP installed" << endl;
        return;
    }
    
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatM LoLimit(2);
    FloatM LoLimit(0);
    FloatM HiLimit(25);

    FloatS DriveI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS DriveI2(3 mA);
    FloatS DriveI2(2 mA);
    FloatM DriveIRange(4 mA), CompIRange(4 mA);
    
    PinML drivePins = (DPIN96Installed ? "AllDrivePinsDP" : "AllDrivePins");
    PinML comparePins = (DPIN96Installed ? "AllComparePinsDP" : "AllComparePins");
    
    TMResultM CheckDIG = CheckConnectionResistance (drivePins, comparePins, LoLimit, HiLimit, DriveI1, DriveI2, DriveIRange, CompIRange);
    CHECK(CheckDIG == TM_PASS);

    FloatS CompI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS CompI2(4 mA);
    FloatS CompI2(2 mA);    
    TMResultM CheckPD = CheckConnectionResistance (comparePins, drivePins, LoLimit, HiLimit, CompI1, CompI2, CompIRange, DriveIRange);
    CHECK(CheckPD == TM_PASS);
    
    if ((CheckDIG != TM_PASS) || (CheckPD != TM_PASS)) {
        systemFail = true;
        cout << endl << endl << "TEST(SystemCheckTest) failed, Connection Resistance failed" << endl;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    
    cout << "End of TEST(SystemCheckTest)" << endl;    

}




////////////////////////////////////////////////////////////////////////////////
TEST(PDSyncTypePattern_Burst)
{

    OpVar op_var = OpVar::Find("TestSyncPatBurst");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) && (PD3xInstalled)) {
        cout << endl << endl << "Skipping PDSyncTypePattern_Burst Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDSyncTypePattern_Burst)" << endl;

    string testName = className(__PRETTY_FUNCTION__);

    DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
    // KK DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);
    
    UnitTestSetupObjects setupObjects("TestGroupSyncPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPat", "SyncTablePat");
    CHECK(setupObjects.Valid());
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    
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
    
    bool trig1 = false;
    bool trig2 = false;
    bool trig3 = false;
    bool trig4 = false;
    bool trig5 = false;
    bool trig6 = false;
    bool trig7 = false;
    bool trig8 = false;
    
    // Connect generators
    DIGITAL.ConnectSyncRefs(burstName);
    
    // Connect actors
    SYS.ConnectSyncRef(trigIn1, sync1);
    SYS.ConnectSyncRef(trigIn2, sync2);
    SYS.ConnectSyncRef(trigIn3, sync3);
    SYS.ConnectSyncRef(trigIn4, sync4);
    SYS.ConnectSyncRef(trigIn5, sync5);
    SYS.ConnectSyncRef(trigIn6, sync6);
    SYS.ConnectSyncRef(trigIn7, sync7);
    SYS.ConnectSyncRef(trigIn8, sync8);
    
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
    
    SYS.ClearTrigger(trigIn1);
    SYS.ClearTrigger(trigIn2);
    SYS.ClearTrigger(trigIn3);
    SYS.ClearTrigger(trigIn4);
    SYS.ClearTrigger(trigIn5);
    SYS.ClearTrigger(trigIn6);
    SYS.ClearTrigger(trigIn7);
    SYS.ClearTrigger(trigIn8);
    
    //        TIME.Wait(0.1);
    // Step_1: check Trigger State for all 8 Sync Lines (Expect false)
    CheckTriggerStatus("BeforeTest", true /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);
    
    UnsignedM counter;
    UnsignedM expectCycles = 33;
    
    TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
    
    // Step_2: check Trigger State for all 8 Sync Lines after TESTPattern (Expect true) by turning on 1 line at a time
    for (uint32_t trigNo = 0; trigNo < 8; trigNo++){
        CLEAR_EVENTS();      
        
        trig1 = (trigNo == 0);
        trig2 = (trigNo == 1);
        trig3 = (trigNo == 2);
        trig4 = (trigNo == 3);
        trig5 = (trigNo == 4);
        trig6 = (trigNo == 5);
        trig7 = (trigNo == 6);
        trig8 = (trigNo == 7);
        
        PrintTriggerTestParam(trigNo, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);
        
        if (isOnTester()) {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
        }
        
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);
        
        // TIME.Wait(0.5);
        {
            // Syncronize History
            Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
            
            for (int i = 0; i < activeEvents.size(); i++) {
                if (activeEvents[i]) {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }
            CheckTriggerStatus("AfterTest", false /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);        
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
        
    } // (for trigNo)
    
    // triggers are cleared by SetFlag
    trig1 = false;
    trig2 = false;
    trig3 = false;
    trig4 = false;
    trig5 = false;
    trig6 = false;
    trig7 = false;
    trig8 = false;
    
    result = DIGITAL.WaitForPatternResult(TM_PASS);
    CHECK_EQUAL(TM_PASS, result);
    
    expectCycles += 7;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
    CHECK_EQUAL(expectCycles, counter);
    
    // Step_3: check Trigger State for all 8 Sync Lines (Expect false)
    {
        // Syncronize History
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i])  {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }
        CheckTriggerStatus("AfterTest", true /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);           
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
    
    CLEAR_EVENTS();
    cout << endl << "End of TEST(PDSyncTypePattern_Burst)" << endl;
}

////////////////////////////////////////////////////////////////////////////////
TEST(PDSyncTypePattern_Pat)
{

    OpVar op_var = OpVar::Find("TestSyncPattern");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) && (PD3xInstalled)) {
        cout << endl << endl << "Skipping PDSyncTypePattern_Pat Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDSyncTypePattern_Pat)" << endl;

    string testName = className(__PRETTY_FUNCTION__);
    
    DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
    // KK DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);
    
    UnitTestSetupObjects setupObjects("TestGroupSyncPat", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPat", "SyncTablePat");
    CHECK(setupObjects.Valid());
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    
    StringS const patternName("PatternPat");
    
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
    
    bool trig1 = false;
    bool trig2 = false;
    bool trig3 = false;
    bool trig4 = false;
    bool trig5 = false;
    bool trig6 = false;
    bool trig7 = false;
    bool trig8 = false;
    
    // Connect generators
    DIGITAL.ConnectSyncRefs(patternName);
    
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
    
    // Syncronize History
    for (int i = 0; i < activeEvents.size(); i++) {
        if (activeEvents[i])  {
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
    // Step_1: check Trigger State for all 8 Sync Lines (Expect false)
    CheckTriggerStatus("BeforeTest", true /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);
    
    UnsignedM counter;
    UnsignedM expectCycles = 33;
    
    TMResultM result = DIGITAL.TestPattern(patternName, false, TM_NOTEST);
    
    // Step_2: check Trigger State for all 8 Sync Lines after TESTPattern (Expect true) by turning on 1 line at a time, 
    for (uint32_t trigNo = 0; trigNo < 8; trigNo++) {
        CLEAR_EVENTS();
        
        trig1 = (trigNo == 0);
        trig2 = (trigNo == 1);
        trig3 = (trigNo == 2);
        trig4 = (trigNo == 3);
        trig5 = (trigNo == 4);
        trig6 = (trigNo == 5);
        trig7 = (trigNo == 6);
        trig8 = (trigNo == 7);
        
        PrintTriggerTestParam(trigNo, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);
        
        if (isOnTester()) {
            CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
        }
        
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);
        
        //  TIME.Wait(0.5);
        
        {
            // Syncronize History
            for (int i = 0; i < activeEvents.size(); i++) {
                if (activeEvents[i]) {
                    activeEvents[i]->syncronizeHistory(hwc);
                    break;
                }
            }
            CheckTriggerStatus("AfterTest", false /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);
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
    
    // triggers are cleared by SetFlag
    trig1 = false;
    trig2 = false;
    trig3 = false;
    trig4 = false;
    trig5 = false;
    trig6 = false;
    trig7 = false;
    trig8 = false;
    
    result = DIGITAL.WaitForPatternResult(TM_PASS);
    CHECK_EQUAL(TM_PASS, result);
    
    expectCycles += 7;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
    CHECK_EQUAL(expectCycles, counter);
    
    {
        // Syncronize History
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i])  {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }        
        CheckTriggerStatus("AfterTest", false /*checkFalse*/, 8 /*numTrigs*/, trig1,trig2,trig3,trig4,trig5,trig6,trig7,trig8);        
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
    
    CLEAR_EVENTS();
    cout << endl << "End of TEST(PDSyncTypePattern_Pat)" << endl;
}
#if 1
////////////////////////////////////////////////////////////////////////////////
TEST(PDSyncTypePin_Burst_GX)
{

    OpVar op_var = OpVar::Find("TestSyncPin");
    OpVar Trigvar("PatTrigOnly");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)  || (!GX1Installed) || (Trigvar.Valid() && (Trigvar.GetContent().GetBoolValue() == true))) {
        cout << endl << endl << "Skipping PDSyncTypePin_Burst_GX Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDSyncTypePin_Burst_Gx)" << endl;
    

    string testName = className(__PRETTY_FUNCTION__);

    DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("TrigAux", DIGITAL_DRV_STATE_LOW);//
    
    UnitTestSetupObjects setupObjects("TestGroupSyncPin", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPin", "SyncTablePin");
    CHECK(setupObjects.Valid());
    
    DIGITAL.SetVihVil("TrigPins", 3.0, 0.0);
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    
    StringS const burstName("PatternBurstPin");
    
    StringS const sync1("SyncRowPin1");
    StringS const sync2("SyncRowPin2");
    StringS const sync3("SyncRowPin3");
    StringS const sync4("SyncRowPin4");
    
    // Connect generators
    DIGITAL.ConnectSyncRefs(burstName);//
    
    PinML const trigIn1("TrigIn1");
    PinML const trigIn2("TrigIn2");
    PinML const trigIn3("TrigIn3");
    PinML const trigIn4("TrigIn4");
    
    bool trig1 = false;
    bool trig2 = false;
    bool trig3 = false;
    bool trig4 = false;
    
    CHECK(PinML("TrigIn").Valid());
    CHECK(PinML("TrigPins").Valid());
    
    for (uint32_t combinationNo = 0; combinationNo < 16; combinationNo++) {
        CLEAR_EVENTS();
        
        trig1 = combinationNo & 1;
        trig2 = combinationNo & 2;
        trig3 = combinationNo & 4;
        trig4 = combinationNo & 8;
        PrintTriggerTestParam(combinationNo, 4 /*numTrigs*/, trig1,trig2,trig3, trig4);
        
        // Connect generators
        if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
        if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
        if (trig4) DIGITAL.ConnectSyncRefTrigger(sync4, "TrigOut4", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        
        // TIME.Wait(0.1);
        Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
        
        // Syncronize History
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i]) {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }
        
        SYS.ClearTrigger(trigIn1);
        SYS.ClearTrigger(trigIn2);
        SYS.ClearTrigger(trigIn3);          
        SYS.ClearTrigger(trigIn4);          
        
        CheckTriggerStatus("BeforeTest", true /*checkFalse*/, 4 /*numTrigs*/);
        
        TM_RESULT exepectedResult = TM_PASS;
//        if (trig1 || trig2 ||  trig3 || trig4) {
//            // The functional test will fail because pins trig1,trig2, trig3, and trig4 are connected to SyncRef and have functional strobe. See SPR 160413
//            exepectedResult = TM_FAIL;
//        }
        
        TMResultM result = DIGITAL.TestPattern(burstName, false, exepectedResult);
        CHECK_EQUAL(exepectedResult, result);
        
        UnsignedM counter;
        UnsignedM expectCycles = 100;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);
        
        // TIME.Wait(0.5);
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i]) {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }
        CheckTriggerStatus("AfterTest", false /*checkFalse*/, 4 /*numTrigs*/, trig1,trig2,trig3, trig4);
        
        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        
        if (trig1) DIGITAL.DisconnectSyncRef(sync1);
        if (trig2) DIGITAL.DisconnectSyncRef(sync2);
        if (trig3) DIGITAL.DisconnectSyncRef(sync3);
        if (trig4) DIGITAL.DisconnectSyncRef(sync4);
    }
    
    DIGITAL.DisconnectSyncRef(sync1);
    DIGITAL.DisconnectSyncRef(sync2);
    DIGITAL.DisconnectSyncRef(sync3);
    DIGITAL.DisconnectSyncRef(sync4);
    DIGITAL.DisconnectSyncRefs();
    
    CLEAR_EVENTS();
    cout << endl << "End of TEST(PDSyncTypePin_Burst_Gx)" << endl;
}

TEST(PDSyncTypePin_Burst_DP)
{

    OpVar op_var = OpVar::Find("TestSyncPin");
    OpVar Trigvar("PatTrigOnly");
    if (false /*DPIN not driving therefore pin triggers not occuring*/|| (op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail) || (!DPIN96Installed) || (Trigvar.Valid() && (Trigvar.GetContent().GetBoolValue() == true))) {
        cout << endl << endl << "Skipping PDSyncTypePin_Burst_DP Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDSyncTypePin_Burst_DP)" << endl;
    

    string testName = className(__PRETTY_FUNCTION__);

    DIGITAL.Connect("TrigPinsDP", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("TrigAuxDP", DIGITAL_DRV_STATE_LOW);//
    
    UnitTestSetupObjects setupObjects("TestGroupSyncPinDP", "MaskTiming", "MaskLevels", "Levels1DP", "PatternSetupPinDP", "SyncTablePinDP");
    CHECK(setupObjects.Valid());
    
    DIGITAL.SetVihVil("TrigPinsDP", 3.0, 0.0);
    
    Core::TesterBusIf tbusIf;
    Core::TesterBus::ThreadInfo &tInfo(tbusIf.getThreadInfo());
    Core::HWContext &hwc(tInfo.getHWContext());
    
    StringS const burstName("PatternBurstPinDP");
    
    StringS const sync1("SyncRowPin1");
    StringS const sync2("SyncRowPin2");
    StringS const sync3("SyncRowPin3");
    
    // Connect generators
    DIGITAL.ConnectSyncRefs(burstName);//
    
    PinML const trigIn1("TrigIn1");
    PinML const trigIn2("TrigIn2");
    PinML const trigIn3("TrigIn3");
    
    bool trig1 = false;
    bool trig2 = false;
    bool trig3 = false;
    
    CHECK(PinML("TrigIn").Valid());
    CHECK(PinML("TrigPinsDP").Valid());
    
    for (uint32_t combinationNo = 0; combinationNo < 8; combinationNo++) {
        CLEAR_EVENTS();
        
        trig1 = combinationNo & 1;
        trig2 = combinationNo & 2;
        trig3 = combinationNo & 4;
        PrintTriggerTestParam(combinationNo, 3 /*numTrigs*/, trig1,trig2,trig3, false);
        
        // Connect generators
        if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
        if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);
        
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        
        // TIME.Wait(0.1);
        Core::TesterBus::ThreadInfo::ActiveEvents const activeEvents(tInfo.getActiveEvents());
        
        // Syncronize History
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i]) {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }
        
        SYS.ClearTrigger(trigIn1);
        SYS.ClearTrigger(trigIn2);
        SYS.ClearTrigger(trigIn3);          
        
        CheckTriggerStatus("BeforeTest", true /*checkFalse*/, 3 /*numTrigs*/);
        
        TM_RESULT exepectedResult = TM_PASS;
//        if (trig1 || trig2 ||  trig3 || trig4) {
//            // The functional test will fail because pins trig1,trig2, trig3, and trig4 are connected to SyncRef and have functional strobe. See SPR 160413
//            exepectedResult = TM_FAIL;
//        }
        
        TMResultM result = DIGITAL.TestPattern(burstName, false, exepectedResult);
        CHECK_EQUAL(exepectedResult, result);
        
        UnsignedM counter;
        UnsignedM expectCycles = 100;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);
        
        // TIME.Wait(0.5);
        for (int i = 0; i < activeEvents.size(); i++) {
            if (activeEvents[i]) {
                activeEvents[i]->syncronizeHistory(hwc);
                break;
            }
        }
        CheckTriggerStatus("AfterTest", false /*checkFalse*/, 3 /*numTrigs*/, trig1,trig2,trig3, false);
        
        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        
        if (trig1) DIGITAL.DisconnectSyncRef(sync1);
        if (trig2) DIGITAL.DisconnectSyncRef(sync2);
        if (trig3) DIGITAL.DisconnectSyncRef(sync3);
    }
    
    DIGITAL.DisconnectSyncRef(sync1);
    DIGITAL.DisconnectSyncRef(sync2);
    DIGITAL.DisconnectSyncRef(sync3);
    DIGITAL.DisconnectSyncRefs();
    
    CLEAR_EVENTS();
    cout << endl << "End of TEST(PDSyncTypePin_Burst_DP)" << endl;
}
#endif





