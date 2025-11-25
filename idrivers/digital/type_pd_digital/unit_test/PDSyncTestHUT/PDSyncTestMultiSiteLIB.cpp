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

#include "testerbus/eventbus/EventFolder.h"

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

    static bool isOnTester()
    {
        static bool onTester = evc_RunTime::ConnectedToTester();
        return onTester;
    }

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

//------------------------------------------------------------------------------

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
//utl_HWAttr& getHwAttr()
//{
//    return GetPDDigitalFilter();
//}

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

void printRegs(const char* file, int line, const char* func, const char *msg)
{
    std::set<RegisterBus*> buses;

    if (getBoolVariable("PRINT_REGS"))
    {
        PinML allPins("TrigPins");

        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        //        iPins.SetFilter(getHwAttr());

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

//----------------------------------------------------------------------------

static bool GX1Installed(false), DPIN96Installed(false), PD3xInstalled(false), DBDone(false);

// For SQA test: PD3x slot 5 and GX1 or DPIN96 slot 14.
//     AdapterBoards: GX1x_PD3x_4Sites_Board or DPIN96_PD3x_4Sites_Board
//
// For multi board test, here are the PD3x/GX1 slot pairs: 5/14, 2/3, 16/4, 12/10
//     AdaperBoards: 
//         1 pair of PD3x/GX1  slots (5/14):                    GX1x_PD3x_4Sites_Board
//         2 pairs of PD3x/GX1 slots (5/14), 2/3):              GX1x_PD3x_8Sites_Board
//         3 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4):        GX1x_PD3x_12Sites_Board
//         4 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4, 12/10): GX1x_PD3x_16Sites_Board
// If the setup will have different pairs of slots, make sure the update the adapterboard accordingly.

TEST(AdapterBoardSetup)
{

    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    const int numImas(SYS.GetNumberOfIMAModules());
    StringS AdapterObjectName("");

    if (!isMultiSlotTest()) {
        const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
        // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
        const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? ((numImas > 1) ? (isVtap ? 36 : 46) : (isVtap ? 4 : 14)) : gx1OrDpin96SlotEnv);
    
        const int pd3xSlotEnv(getPd3xSlotEnv());
        // if env is not set, use default slot (5); otherwise, use the slot from env
        const int pd3xSlot(pd3xSlotEnv == -1 ?((numImas > 1) ? 37 : 5) : pd3xSlotEnv);

        // if env is not set, use default slot (5); otherwise, use the slot from env
        BoolS isGx1Dpin96SlotValid(false);
        BoolS isPd3xSlotValid(false);
        BoardInfoStruct gx1Dpin96Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, gx1Dpin96Slot, isGx1Dpin96SlotValid);
        BoardInfoStruct pd3xInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, pd3xSlot, isPd3xSlotValid);

        if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_GX1") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_GX1_256") == 0))) &&
            (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
        {
            GX1Installed = true;
            PD3xInstalled = true;
            AdapterObjectName = "GX1x_PD3x_4Sites_Board";
            if (numImas > 1) AdapterObjectName += "_Mima";
            if (isVtap)
                AdapterObjectName += "_DxV";
        }
        else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
                 (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
        {
            DPIN96Installed = true;
            PD3xInstalled = true;
            AdapterObjectName = "DPIN96_PD3x_4Sites_Board";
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
    } else {
        const int numOfBoards(64);
        int numOfPd3xBoards(0);
        int numOfGx1Boards(0);
        BoardInfoStruct slotInfo;
        BoolS isSoltValid(false);
        for (int slot(1); slot < numOfBoards; ++slot){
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
        const int numPairsOfBoards(numOfGx1Boards < numOfPd3xBoards ? numOfGx1Boards : numOfPd3xBoards);

        switch (numPairsOfBoards) {
        case 1:
            AdapterObjectName = "GX1x_PD3x_4Sites_Board";
            break;
        case 2:
            AdapterObjectName = "GX1x_PD3x_8Sites_Board";
            break;
        case 3:
            AdapterObjectName = "GX1x_PD3x_12Sites_Board";
            break;
        case 4:
        default:
            AdapterObjectName = "GX1x_PD3x_16Sites_Board";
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
        systemFail = true;
        cout << endl << endl << "TEST(SystemCheckTest) failed, no GX or DP installed" << endl;
        return;
    }
    SITE firstSite = ActiveSites.Begin().GetValue();        
    if (DPIN96Installed) RunTime.SetActiveSites(firstSite+(SITE)(firstSite+1)+(SITE)(firstSite+2));
    
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatM LoLimit(2);
    FloatM LoLimit(0);
    FloatM HiLimit(20);

    FloatS DriveI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS DriveI2(3 mA);
    FloatS DriveI2(2 mA);
    FloatM DriveIRange(4 mA), CompIRange(4 mA);
    
    TMResultM CheckDIG = CheckConnectionResistance ("AllDrivePins", "AllComparePins", LoLimit, HiLimit, DriveI1, DriveI2, DriveIRange, CompIRange);
    CHECK(CheckDIG == TM_PASS);

    FloatS CompI1(1 mA);
    // TODO: put back this line and remove the next line when FW supports power consumption
    //FloatS CompI2(4 mA);
    FloatS CompI2(2 mA);
    TMResultM CheckPD = CheckConnectionResistance ("AllComparePins", "AllDrivePins", LoLimit, HiLimit, CompI1, CompI2, CompIRange, DriveIRange);
    CHECK(CheckPD == TM_PASS);
    
    if ((CheckDIG != TM_PASS) || (CheckPD != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    
    cout << "End of TEST(SystemCheckTest)" << endl;    

}



TEST(DPinFuncTest)
{
    cout << endl << "Start DPinFuncTest" <<std::endl;
    UnitTestSetupObjects setupObjects("TestGroupSyncPin", /*"MaskTiming",*/ "MaskCom", "Levels1", "PatternSetupPin", "SyncTablePin");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
    StringS const burstName("PatternBurstPin");
    
    DIGITAL.SetVihVil("TrigPins", 3.0, 0.0);
    
    TMResultM result = DIGITAL.TestPattern(burstName, false, TM_PASS);
    BREAKPOINT("After TestPattern");
    cout << endl << "End DPinFuncTest" <<std::endl;
}




//------------------------------------------------------------------------------
#if 1
TEST(TestSyncPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);
    
    OpVar Trigvar("PatTrigOnly");
    if ((getBoolVariable(testName.c_str())) && (!systemFail) && (Trigvar.Valid() && (Trigvar.GetContent().GetBoolValue() == false)))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigAux", DIGITAL_DRV_STATE_LOW);


        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPin", /*"MaskTiming",*/ "MaskCom", "Levels1", "PatternSetupPin", "SyncTablePin");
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
        Sites savedSites = ActiveSites;
        uint32_t combinations = (DPIN96Installed ? 8 : 16);
        SITE firstSite = ActiveSites.Begin().GetValue();    
        
        for (uint32_t combinationNo = 1; combinationNo < combinations; combinationNo++)
        {
            BoolM1D res(1, false);
            Sites activeSites;

            if (combinationNo & 1)
            {
                res[firstSite][0] = true;
                activeSites = activeSites + firstSite;
            }

            if (combinationNo & 2)
            {
                res[(SITE)(firstSite+1)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+1);
            }
            if (combinationNo & 4)
            {
                res[(SITE)(firstSite+2)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+2);
            }
            if (combinationNo & 8)
            {
                res[(SITE)(firstSite+3)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+3);
            }

            RunTime.SetActiveSites(activeSites);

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

    }else{
        cout << endl << endl << "Skipping Pin Test" << endl;
    }
}
#endif

//------------------------------------------------------------------------------
#if 1
TEST(TestSyncSharedPin)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    OpVar Trigvar("PatTrigOnly");
    if ((getBoolVariable(testName.c_str())) && (!systemFail) && (Trigvar.Valid() && (Trigvar.GetContent().GetBoolValue() == false)))
    {
        DIGITAL.Connect("TrigPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("TrigAux", DIGITAL_DRV_STATE_LOW);

        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPin", /*"MaskTiming",*/ "MaskCom", "Levels1", "PatternSetupPin", "SyncTablePin");
        CHECK(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatternBurstPin");

        StringS const sync2("SyncRowPin2");

        PinML const trigIn2("TrigIn2");

        CHECK(PinML("TrigIn").Valid());
        CHECK(PinML("TrigOut").Valid());
        CHECK(PinML("TrigPins").Valid());


        ////////////////////////////////////////////////////////////////////////
        // TrigOut2 is a shared digital trigger across all sites
        // The purpose of this test is to ensure digital triggers always fire
        Sites savedSites = ActiveSites;
        uint32_t combinations = (DPIN96Installed ? 8 : 16);
        SITE firstSite = ActiveSites.Begin().GetValue();        
        for (uint32_t combinationNo = 1; combinationNo < combinations; combinationNo++)
        {
            BoolM1D res(1, true);
            Sites activeSites;

            if (combinationNo & 1)
            {
                res[firstSite][0] = true;
                activeSites = activeSites + firstSite;
            }

            if (combinationNo & 2)
            {
                res[(SITE)(firstSite+1)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+1);
            }
            if (combinationNo & 4)
            {
                res[(SITE)(firstSite+2)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+2);
            }
            if (combinationNo & 8)
            {
                res[(SITE)(firstSite+3)][0] = true;
                activeSites = activeSites + (SITE)(firstSite+3);
            }

            RunTime.SetActiveSites(activeSites);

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

    }else{
        cout << endl << endl << "Skipping Pin Test" << endl;
    }
}
#endif

//------------------------------------------------------------------------------
#if 1

TEST(TestSyncPat)
{
//    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);

    if ((getBoolVariable(testName.c_str())) && (PD3xInstalled))
    {
        cout << "Start of TEST(TestSyncPat)" << endl;
        
        DIGITAL.Connect("TrigOut", DIGITAL_DCL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("TestGroupSyncPat",  /*"MaskTiming",*/ "MaskCom", "Levels1", "PatternSetupPat", "SyncTablePat");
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
    }else{
        cout << "Skipping TEST(TestSyncPat)" << endl;
    }
    cout << "End of TEST(TestSyncPat)" << endl;
}
#endif

//------------------------------------------------------------------------------
