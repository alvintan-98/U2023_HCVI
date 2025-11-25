//-----------------------------------------------------------------------------
// digital PD3xLevelsHUTLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <limits>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "pd3x_digital_levels.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include <UTLErrorHandlerSA.hxx>


using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace LTXC::PD3x; // for RuntimeManager

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    enum { cpmIdx12p5V = 0, cpmIdx25V = 1 }; // compliance modes: 12.5V and 25V
    bool systemFail = false;
    double tolerance(0.01);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    static StringS ActiveBurst;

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

    static TMResultM ExecBurst ()
    {
        return DIGITAL.TestPattern (ActiveBurst);
    }

    // bool IsOnTester() {
    //     static bool onTester = evc_RunTime::ConnectedToTester();
    //     return onTester;
    // }

    FloatM1D& VarigateFloatM1D(FloatM1D& v) {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            SITE site = (*siter);
            for (int i = 0; i < v.GetSize(); ++i)
                v[site][i] += float(site) / 10.0 + (float(i) / 100.0);
        }
        return v;
    }

    // UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    // {
    //     static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
    //     if (DigitalPropMgr == NULL) {
    //         DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    //     }
    //     return (DigitalPropMgr);
    // }

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2, int num)
    {
        IMPORT_UT_CONTEXT();

        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        IntS dlog_minorID = 100;
        if (num==2) {
            dlog_minorID = 200;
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

        DIGITAL.Initialize(FromPins + ToPins);

        VI.Initialize(FromPins + ToPins);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 4 mA);
        VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 2 mA);
        VI.Force(FromPins, VI_FORCE_I, 0 mA, 4 mA, 40 mV, -100 mV);

        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 128);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 4e-3);
        VI.SetMeasureVRange(FromPins, -1.0); // using -2V range since some measured values can be negative

        // Setup for FromPins
        utl_IPinML iFromPins = UTL_GetInternalPinML (FromPins);
        const char *fromPinsHWTypeFamilyName = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(iFromPins.Begin()->GetHardwareType());

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 4mA range,  Measure Voltage, save M1
        if (fromPinsHWTypeFamilyName == LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD)
            VI.Force(FromPins, VI_FORCE_I, FI1, FI1, 2.0 V, -2.0 V); // PD3x
        else
            VI.Force(FromPins, VI_FORCE_I, FI1, FI1, 2.0 V, -1.0 V); // GX1 or DPIN96 

        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(8*FI1); // 8 Ohm * 1mA = 8mV
        VI.MeasureVAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnectionBin", UTL_VOID, dlog_minorID, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnectionBin", UTL_VOID, dlog_minorID, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, local_result);
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - 1st Measurement");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (3 mA) on 4mA range,  Measure Voltage,  save M2
        if (fromPinsHWTypeFamilyName == LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD)
            VI.Force(FromPins, VI_FORCE_I, FI2, FI2, 2.0 V, -2.0 V); // PD3x
        else
            VI.Force(FromPins, VI_FORCE_I, FI2, FI2, 2.0 V, -1.0 V); // GX1 or DPIN96

        TIME.Wait(200e-3);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(8*FI2); // 8 Ohm * 3mA = 24mV
        VI.MeasureVAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.25);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.25);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnectionBin", UTL_VOID, dlog_minorID+10, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnectionBin", UTL_VOID, dlog_minorID+10, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, local_result);
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - 2nd Measurement");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnectionBin", UTL_VOID, dlog_minorID+20, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnectionBin", UTL_VOID, dlog_minorID+20, ER_PASS, true);
        CHECK_EQUAL(TM_PASS, local_result);
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // TODO: put back this line and remove the next line when FW supports power consumption
        //VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 4 mA);
        VI.Force(ToPins, VI_FORCE_V, 0 mV, 40 mV, 2 mA);
        VI.Force(FromPins, VI_FORCE_I, 0 mA, 4 mA, 10 mV, -10 mV);

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    } // CheckConnectionResistance

    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t len = colons - begin;
        return (prettyFunction.substr(begin, len));
    }

    static void checkSearchResults (const PinML& pins, double expectedVal, double measGB, StringS unit, bool pos, StringS msg, const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_) 
    {

        int nPins = pins.GetNumPins();
        FloatM1D expectedVals(nPins, expectedVal), TransitionValues(nPins);
        FloatM1D LLimit1D(nPins, expectedVal - measGB), ULimit1D(nPins, expectedVal + measGB);
        if (pos) {
            DIGITAL.ReadSearchResult(TransitionValues, expectedVals);
            TMResultM resultM = DLOG.Value(pins, TransitionValues, LLimit1D, ULimit1D, unit , msg);
            CHECK(resultM == TM_PASS);
       }
       else {
            DIGITAL.ReadSearchResult(TransitionValues, expectedVals);
            TMResultM resultM = DLOG.Value(pins, TransitionValues, ULimit1D, LLimit1D, unit , msg);
            CHECK(resultM == TM_PASS);
       }

    }

    class TestMsg 
    {
    private:
        const std::string _test;
        const LTXC::Cosmos::CpuTickTime startTime;

    public:
        TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    // bool isSim()
    // {
    //     static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
    //     return isSim;
    // }
} // namespace

// For SQA test: PD3x slot 5 and GX1 or DPIN96 slot 14.
//     AdapterBoards: GX1x_PD3x_9Sites_AdapterBoard_12p5V/GX1x_PD3x_9Sites_AdapterBoard_25V or DPIN96_PD3x_3Sites_AdapterBoard_12p5V/DPIN96_PD3x_3Sites_AdapterBoard_25V
//
// For multi board test, here are the PD3x/GX1 slot pairs: 5/14, 2/3, 16/4, 12/10
//     AdaperBoards: 
//         1 pair of PD3x/GX1  slots (5/14):                    GX1x_PD3x_9Sites_AdapterBoard_12p5V/GX1x_PD3x_9Sites_AdapterBoard_25V
//         2 pairs of PD3x/GX1 slots (5/14), 2/3):              GX1x_PD3x_18Sites_AdapterBoard_12p5V/GX1x_PD3x_12Sites_AdapterBoard_25V
//         3 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4):        GX1x_PD3x_27Sites_AdapterBoard_12p5V/GX1x_PD3x_27Sites_AdapterBoard_25V
//         4 pairs of PD3x/GX1 slots (5/14), 2/3, 16/4, 12/10): GX1x_PD3x_36Sites_AdapterBoard_12p5V/GX1x_PD3x_36Sites_AdapterBoard_25V
// If the setup will have different pairs of slots, make sure the update the adapterboard accordingly.

bool isGx1Installed(false), isDpin96Installed(false), isPd3xInstalled(false), ABDone(false);

void DoSetAdapterBoard(int cpmIdx)
{
    IMPORT_UT_CONTEXT();
    {
        const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
        std::string adapterName;
        IntS imaMod(SYS.GetIMAModuleNumber());
        int numImas(SYS.GetNumberOfIMAModules());

        if (!isMultiSlotTest()) {
            std::cout << "not isMultiSlotTest()" << std::endl;
            const int gx1OrDpin96SlotEnv(getGx1OrDpin96SlotEnv());
            // if env is not set, use default slot (14 or 4); otherwise, use the slot from env
            const int gx1Dpin96Slot(gx1OrDpin96SlotEnv == -1 ? (isVtap ? (imaMod ? 36 : 4) : (imaMod ? 46 : 14)) : gx1OrDpin96SlotEnv);

            const int pd3xSlotEnv(getPd3xSlotEnv());
            // if env is not set, use default slot (5); otherwise, use the slot from env
            const int pd3xSlot(pd3xSlotEnv == -1 ? (imaMod ? 37 : 5) : pd3xSlotEnv);

            BoolS isGx1Dpin96SlotValid(false);
            BoolS isPd3xSlotValid(false);
            BoardInfoStruct gx1Dpin96Info = SYS.TesterBoardInfo(TESTHEAD_CRATE, gx1Dpin96Slot, isGx1Dpin96SlotValid);
            BoardInfoStruct pd3xInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, pd3xSlot, isPd3xSlotValid);

            if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_GX1") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_GX1_256") == 0))) &&
                (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
            {
                isGx1Installed = true;
                isPd3xInstalled = true;
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1x_PD3x_9Sites_AdapterBoard_12p5V" : "GX1x_PD3x_9Sites_AdapterBoard_25V");
                if (numImas > 1)  adapterName += "_Mima";
                if (isVtap)
                    adapterName += "_DxV";
            }
            else if ((isGx1Dpin96SlotValid && ((strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_32") == 0) || (strcmp(gx1Dpin96Info.PartName, "PHX_DD1096_64") == 0))) &&
                     (isPd3xSlotValid && ((strcmp(pd3xInfo.PartName, "PHX_PD3x") == 0))))
            {
                isDpin96Installed = true;
                isPd3xInstalled = true;
                adapterName = (cpmIdx == cpmIdx12p5V ? "DPIN96_PD3x_3Sites_AdapterBoard_12p5V" : "DPIN96_PD3x_3Sites_AdapterBoard_25V");
                if (numImas > 1)  adapterName += "_Mima";
                if (isVtap)
                    adapterName += "_DxV";
            }

            if (!isGx1Installed && !isDpin96Installed){
                CHECK(false);
                cout << endl << endl << "DoGlobalInit failed, no GX1 or DPIN96 installed" << endl;
                return;
            }
            if (!isPd3xInstalled){
                CHECK(false);
                cout << endl << endl << "DoGlobalInit failed, no PD3x installed" << endl;
                return;
            }
        } else {
            std::cout << "isMultiSlotTest()" << std::endl;        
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
                ABDone = false;
                CHECK(ABDone == true);
                return;
            }
            const int numPairsOfBoards(numOfGx1Boards < numOfPd3xBoards ? numOfGx1Boards : numOfPd3xBoards);
            isGx1Installed = true;

            switch (numPairsOfBoards) {
            case 1:           
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1x_PD3x_9Sites_AdapterBoard_12p5V" : "GX1x_PD3x_9Sites_AdapterBoard_25V");
                if (numImas > 1)  adapterName += "_Mima";
                break;
            case 2:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1x_PD3x_18Sites_AdapterBoard_12p5V" : "GX1x_PD3x_18Sites_AdapterBoard_25V");
                break;
            case 3:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1x_PD3x_27Sites_AdapterBoard_12p5V" : "GX1x_PD3x_27Sites_AdapterBoard_25V");
                break;
            case 4:
            default:
                adapterName = (cpmIdx == cpmIdx12p5V ? "GX1x_PD3x_36Sites_AdapterBoard_12p5V" : "GX1x_PD3x_36Sites_AdapterBoard_25V");
                break;
            }
        }

        Loadboard* lb = (Loadboard *)TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD);
        CHECK(lb != NULL);
        if (lb != NULL) {
            std::cout << "Adapter = " << adapterName << std::endl;
            SharedMemory::lock shmLock; // get semaphore to access shared memory
            EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
            ABDone = true;
        }
        CHECK(ABDone == true);

        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START); // GX1 will get stuck in DUT-safe mode when changing adapterboards without this ProcessEvent call. This is a GX1 bug. 
    }
}

////////////////////////////////////////////////////////////////////////////////
// This HUT uses InterConnect_GX1_PD3x load board and relies on proper 
//      connections between GX1/D96 and PD3x.
//      If this test fails (connections are not proper), do not execute other
//      tests which are bound to fail 
void DoSystemCheckTest(int cpmIdx)
{
    cout << "----------- TEST(SystemCheckTest) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        systemFail = false;
        PinML digPins("AllDrivePins"); // drv(GX1)
        CHECK(digPins.Valid());
        PinML pd3xPins("AllComparePins"); // cmp(PD3x)
        CHECK(pd3xPins.Valid());

        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatM LoLimit(2);
        FloatM LoLimit(0);
        FloatM HiLimit(25);

        FloatS FI1(1 mA);
        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatS FI2(3 mA);
        FloatS FI2(2 mA);

        TMResultM CheckEven = CheckConnectionResistance(digPins, pd3xPins, LoLimit, HiLimit, FI1, FI2, 1);
        CHECK(CheckEven == TM_PASS);
        TMResultM CheckOdd = CheckConnectionResistance(pd3xPins, digPins, LoLimit, HiLimit, FI1, FI2, 2);
        CHECK(CheckOdd == TM_PASS);
        if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS))
        {
            systemFail = true;
        }
    }
}

void DoConnect(int cpmIdx)
{
    cout << "----------- TEST(Connect) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_ConnectTest");
        OpVar op_var2 = OpVar::Find("En_NoLoadBoard_Tests");    
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        // datalog
        TMResultM local_result = TM_NOTEST;
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        PinML pins("AllComparePins"); // PD3x pins
        CHECK(pins.Valid());     

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));    

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));    

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DigitalLoadModeM1D loadMode(pins.GetNumPins());
        loadMode.SetValue(0, DIGITAL_LD_MODE_OFF);
        loadMode.SetValue(1, DIGITAL_LD_MODE_ACTIVE_LOAD);
        loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
        loadMode.SetValue(3, DIGITAL_LD_MODE_OFF);

        DIGITAL.SetLoadMode(pins, loadMode);
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        // make sure previous load mode is restored.
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

        // Disconnect all
        DIGITAL.Disconnect(pins, DIGITAL_ALL_PATHS);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));    

        // Check connect state on a per pin basis
        PinM p1 = pins[0];
        DIGITAL.Connect(p1, DIGITAL_DCL_TO_DUT);
        PinM p2 = pins[1];
        DIGITAL.Disconnect(p2, DIGITAL_DCL_TO_DUT);
        PinM p3 = pins[2];
        DIGITAL.Connect(p3, DIGITAL_DCL_TO_DUT);
        PinM p4 = pins[3];
        DIGITAL.Disconnect(p4, DIGITAL_ALL_PATHS);

        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p1, DIGITAL_DCL_TO_DUT));
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p2, DIGITAL_DCL_TO_DUT));
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(p3, DIGITAL_DCL_TO_DUT));
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(p4, DIGITAL_DCL_TO_DUT));

        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        TestProg.SetDatalogFilter(saved_dlog_filter);
    }
}

void DoPinModes(int cpmIdx)
{
    cout << "----------- TEST(PinModes) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_PinModesTest");
        OpVar op_var2 = OpVar::Find("En_NoLoadBoard_Tests");    
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }    
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        // datalog
        TMResultM local_result = TM_NOTEST;
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        PinML pins("AllComparePins"); // PD3x pins
        CHECK(pins.Valid());     

        // DriveMode
        DigitalDrvModeM1D drvMode(pins.GetNumPins(), DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveMode(pins, drvMode);
        CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));

        // CompareMode
        DigitalCmpModeM1D cmpMode(pins.GetNumPins(), DIGITAL_CMP_MODE_PATTERN);
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);    
        cmpMode[(SITE)startSite] = DIGITAL_CMP_MODE_MASK;
        DIGITAL.SetCompareMode(pins, cmpMode);
        // MAKE_PD_DIGITAL Temporarily commented out, PSR_MODE_STB register is not ready yet, GetCompareMode() returns only DIGITAL_CMP_MODE_PATTERN at present.
        //CHECK_EQUAL(cmpMode, DIGITAL.GetCompareMode(pins));

        // LoadMode
        DigitalLoadModeM1D loadMode(pins.GetNumPins(), DIGITAL_LD_MODE_OFF);
        loadMode[(SITE)startSite] = DIGITAL_LD_MODE_ACTIVE_LOAD;
        loadMode.SetValue(2, DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetLoadMode(pins, loadMode);
        CHECK_EQUAL(loadMode, DIGITAL.GetLoadMode(pins));

        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        TestProg.SetDatalogFilter(saved_dlog_filter);
    }
}

void DoLevels(int cpmIdx)
{
    cout << "----------- TEST(Levels) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_LevelsTest");
        OpVar op_var2 = OpVar::Find("En_NoLoadBoard_Tests");    
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        // datalog
        TMResultM local_result = TM_NOTEST;
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        PinML pins("AllComparePins"); // PD3x pins
        CHECK(pins.Valid());   

        // set Ioh/Iol at 0A: Ioh will be promoted down to -10uA and Iol will be promoted up to 10uA
        DIGITAL.SetIoh(pins, 0.0);
        DIGITAL.SetIol(pins, 0.0);
        CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);

        // Ioh/Iol
        // TODO: put back this line and remove the next line when FW supports power consumption
        //FloatM1D ioh(pins.GetNumPins(), -2.0 mA);
        FloatM1D ioh(pins.GetNumPins(), -1.5 mA);
        FloatM1D iol(pins.GetNumPins(),  1.0 mA);
        FloatM1D vref(pins.GetNumPins(), 3.0 V);

        // apply Scalar value
        DIGITAL.SetIoh(pins, ioh);
        DIGITAL.SetIol(pins, iol);
        CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        CHECK_CLOSE(iol, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);

        // test the min IOH (isink) and max IOL (isource) values
        // TODO: put back these four lines and remove the next four lines when FW supports power consumption
#if 0
        DIGITAL.SetIoh(pins, -4 mA);
        CHECK_CLOSE(-4e-3, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        DIGITAL.SetIol(pins, 4 mA);
        CHECK_CLOSE(4e-3, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
#endif
#if 1
        DIGITAL.SetIoh(pins, -2 mA);
        CHECK_CLOSE(-2e-3, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        DIGITAL.SetIol(pins, 2 mA);
        CHECK_CLOSE(2e-3, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
#endif
    
        DIGITAL.SetIohIol(pins, ioh, iol, vref);
        CHECK_CLOSE(ioh, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        CHECK_CLOSE(iol, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
        CHECK_EQUAL(IOH_IOL_RANGE, DIGITAL.GetIohRange(pins));
        CHECK_EQUAL(IOH_IOL_RANGE, DIGITAL.GetIolRange(pins));
    
        // Rlv
        SiteIter siteItr = ActiveSites.Begin();
        int startSite(*siteItr);    
        FloatM1D rlv(pins.GetNumPins(), 950.00);
        FloatM1D expected_rlv(pins.GetNumPins(),3000.00);
        rlv.SetValue(2, 3100.00);
        expected_rlv.SetValue(2, 27000.00);    
        rlv[(SITE)startSite] = 50.0;
        expected_rlv[(SITE)startSite] = 50.0;
        DIGITAL.SetRlv (pins, rlv);
        CHECK_CLOSE(expected_rlv, DIGITAL.GetRlv(pins), 1e-9);

        // Voh/Vol
        FloatM1D voh(pins.GetNumPins(), 1.5 V);
        FloatM1D vol(pins.GetNumPins(), 1.0 V);
        DIGITAL.SetVohVol(pins, voh, vol);
        CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
        CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);

        // Vref
        DIGITAL.SetVref(pins, vref);
        CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

        VarigateFloatM1D(vref);
        DIGITAL.SetVref(pins, vref);
        CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        TestProg.SetDatalogFilter(saved_dlog_filter);
    }
}

void DoLevels_LoadBoard(int cpmIdx)
{
    cout << "----------- TEST(Levels_LoadBoard - InterConnect_GX1/D96_PD3x) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_LevelsTest");
        OpVar op_var2 = OpVar::Find("En_LoadBoard_Tests");    
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        bool bool_En_Integration_Tests = false;
        OpVar op_var3 = OpVar::Find("En_Integration_Tests");    
        if (op_var3.Valid() && (op_var3.GetContent().GetType() == SV_BOOL) && (op_var3.GetContent().GetBoolValue() == true))
            bool_En_Integration_Tests = true;

        // datalog
        TMResultM local_result = TM_NOTEST;
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        RunTime.Breakpoint ("AfterTest_Levels_LB_Scramble", "BeforeTest");

        struct test_params
        {
            // DIGITAL setup
            DIGITAL_LOAD_MODE load_mode;
            double iol;
            double ioh;
            double vref;
            double rlv;
        
            // VI setup
            double forceV;
        
            // VI measurement
            double exp_result;
        
            StringS test_desc;
        };

        // MODE_OFF: test cases starts with 0, ACTIVE_LOAD: test cases starts with 1, RLOAD: test cases starts with 2
        test_params testParams[] = {

            // ACTIVE_LOAD with balanced Iol/Ioh values (Rlv n/a)
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0023, -0.0023, 2.5,   50.0,  5.0,  0.0023,    "[10 - Validate ACTIVE_LOAD and Ioh using balanced Iol/Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0013, -0.0013, 2.5,   50.0,  5.0,  0.0013,    "[10 - Validate ACTIVE_LOAD and Ioh using balanced Iol/Ioh] "},
            // meas = 0.002; (Ioh path)
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0023, -0.002, 2.5,   50.0,  0.0, -0.0023,    "[11 - Validate ACTIVE_LOAD and Iol using balanced Iol/Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0013, -0.001, 2.5,   50.0,  0.0, -0.0013,    "[11 - Validate ACTIVE_LOAD and Iol using balanced Iol/Ioh] "},
            // meas = 0.002; (Iol path) 
            // PD vref > GX1 ForceV, the current will be sourcing from PD to GX1.  With measurement performed at GX1 and current sinking into GX1, the meas will have -ve polarity (-0.002)

            // ACTIVE_LOAD with non-balanced Iol/Ioh values (Rlv n/a)      
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.004, -0.003, 2.5,   50.0,  0.0, -0.004,    "[12 - Validate ACTIVE_LOAD and Iol using non-balanced Iol/Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.002, -0.001, 2.5,   50.0,  0.0, -0.002,    "[12 - Validate ACTIVE_LOAD and Iol using non-balanced Iol/Ioh] "},
            // meas = 0.004; (Iol path) 
            // PD vref > GX1 ForceV, the current will be sourcing from PD to GX1.  With measurement performed at GX1 and current sinking into GX1, the meas will have -ve polarity (-0.004)

            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.004, -0.003, 2.5,   50.0,  5.0,  0.003,    "[13 - Validate ACTIVE_LOAD and Ioh using non-balanced Iol/Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.002, -0.001, 2.5,   50.0,  5.0,  0.001,    "[13 - Validate ACTIVE_LOAD and Ioh using non-balanced Iol/Ioh] "},
            // meas = 0.003; (Ioh path)
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            // ACTIVE_LOAD with change in vref (Rlv n/a)
            // l3oad_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.004, -0.003, 0.0,   50.0,  1.5,  0.003,    "[14 - Validate ACTIVE_LOAD and Vref using Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.002, -0.001, 0.0,   50.0,  1.5,  0.001,    "[14 - Validate ACTIVE_LOAD and Vref using Ioh] "},       
            // meas = 0.003; (Ioh path)
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.004, -0.003, 5.0,   50.0, -1.3, -0.004,    "[15 - Validate ACTIVE_LOAD and Vref using Iol] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.002, -0.001, 5.0,   50.0, -1.3, -0.002,    "[15 - Validate ACTIVE_LOAD and Vref using Iol] "},
            // meas = 0.004; (Iol path) 
            // PD vref > GX1 ForceV, the current will be sourcing from PD to GX1.  With measurement performed at GX1 and current sinking into GX1, the meas will have -ve polarity (-0.004)

            // transition from ACTIVE_LOAD to LOAD_OFF
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_OFF,         0.004, -0.003, 0.0,   50.0, -1.0,  0.0,      "[00 - Validate LOAD_OFF (transition from ACTIVE_LOAD) no Current flow] "},
            {DIGITAL_LD_MODE_OFF,         0.002, -0.001, 0.0,   50.0, -1.0,  0.0,      "[00 - Validate LOAD_OFF (transition from ACTIVE_LOAD) no Current flow] "},

            // RLOAD with changes in Rlv and Vref (Ioh/Iol n/a)
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            {DIGITAL_LD_MODE_RLOAD,       0.000,  0.000, 0.0, 3000.0,  5.4,  0.0018,   "[20 - Validate RLOAD high resistence] "},  
            //  meas = (5.4V-0V)/3000 = 1.8 mA
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            {DIGITAL_LD_MODE_RLOAD,       0.000,  0.000, 7.0, 3000.0,  5.4, -0.000533, "[21 - Validate RLOAD high resistence with change in Vref] "}, 
            // meas = (7V-5.4V)/3000 = 0.533 mA; 
            // PD vref > GX1 ForceV, the current will be sourcing from PD to GX1.  With measurement performed at GX1 and current sinking into GX1, the meas will have -ve polarity (-0.533 mA)
        
            {DIGITAL_LD_MODE_RLOAD,       0.000,  0.000, 0.0,  350.0,  5.4,  0.002,    "[22 - Validate RLOAD low resistence] "}, 
            //  meas = (5.4V-0V)/350 = 0.0154, clamped (3 mA) to 0.003
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            // transition from RLOAD to LOAD_OFF
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_OFF,         0.001, -0.003, 5.0,  350.0,  5.4,  0.0,      "[01 - Validate LOAD_OFF (transition from RLOAD) no Current flow] "},
            {DIGITAL_LD_MODE_OFF,         0.001, -0.002, 5.0,  350.0,  5.4,  0.0,      "[01 - Validate LOAD_OFF (transition from RLOAD) no Current flow] "}, 

            // transition from LOAD_OFF to ACTIVE_LOAD
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            // TODO: put back this line and remove the next line when FW supports power consumption
            //{DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0023, -0.002, 2.5,   50.0,  5.0,  0.0023, "[16 - Validate ACTIVE_LOAD and Iol using balanced Iol/Ioh] "},
            {DIGITAL_LD_MODE_ACTIVE_LOAD, 0.0013, -0.001, 2.5,   50.0,  5.0,  0.0013, "[16 - Validate ACTIVE_LOAD and Iol using balanced Iol/Ioh] "},
            // meas = 0.002; (Ioh path)
            // PD vref < GX1 ForceV, the current will be sourcing from GX1.

            // transition from ACTIVE_LOAD to RLOAD
            // load_mode,                 Iol     Ioh    Vref   Rlv    ForceV exp_result
            {DIGITAL_LD_MODE_RLOAD,       0.000,  0.000, 0.0, 3000.0,  5.4,  0.0018,  "[23 - Validate RLOAD low resistence] "},  
            //  Result = (5.4V-0V)/3000 = 0.0018
        };

        const int num_tests = sizeof(testParams) / sizeof(test_params);

        { // scrambled pin values
            PinML digPins("D01 + D05"); // drv(GX1)
            CHECK(digPins.Valid());
            PinML pd3xPins("C01 + C05"); // cmp(PD3x)
            CHECK(pd3xPins.Valid());
            PinML pins(digPins + pd3xPins); // drv(GX1) + cmp(PD3x)
            CHECK(pins.Valid());

            int num_pd3x_pins = pd3xPins.GetNumPins();
            int num_dig_pins = digPins.GetNumPins();
            tolerance = 0.001; // 1.0 mA

            DigitalLoadModeM1D loadMode(num_pd3x_pins, DIGITAL_LD_MODE_OFF);
            FloatM1D iol(num_pd3x_pins,  0.0);
            FloatM1D ioh(num_pd3x_pins, 0.0);
            FloatM1D vref(num_pd3x_pins, 0.0);
            FloatM1D rlv(num_pd3x_pins, 0.0);

            FloatM1D forceV(num_dig_pins, 0.0);
            FloatM1D Results(num_dig_pins, 0.0);

            FloatM1D expResult(num_dig_pins, 0.0);
            FloatM1D expMinResult(num_dig_pins, 0.0);
            FloatM1D expMaxResult(num_dig_pins, 0.0);

            DIGITAL.Connect(pd3xPins, DIGITAL_DCL_TO_DUT);
            VI.Connect(digPins, VI_TO_DUT,VI_MODE_LOCAL);

            for (int ii = 0 ; ii < num_tests; ++ii) {
                // ToDo randomize jj
                int jj = (ii + 1) % num_tests;

                // PD3x DIGITAL setup
                loadMode.SetValue(0, testParams[ii].load_mode);
                loadMode.SetValue(1, testParams[jj].load_mode);
                DIGITAL.SetLoadMode(pd3xPins, loadMode);

                iol.SetValue(0, testParams[ii].iol);
                iol.SetValue(1, testParams[jj].iol);
                ioh.SetValue(0, testParams[ii].ioh);
                ioh.SetValue(1, testParams[jj].ioh);
                vref.SetValue(0, testParams[ii].vref);
                vref.SetValue(1, testParams[jj].vref);
                DIGITAL.SetIohIol(pd3xPins, ioh, iol, vref);

                rlv.SetValue(0, testParams[ii].rlv);
                rlv.SetValue(1, testParams[jj].rlv);
                DIGITAL.SetRlv(pd3xPins, rlv);

                // VI setup
                forceV.SetValue(0, testParams[ii].forceV);
                forceV.SetValue(1, testParams[jj].forceV);
                VI.ForceV(digPins, forceV);

                TIME.Wait(0.100);

                // VI measurement
                expResult.SetValue(0, testParams[ii].exp_result);
                expResult.SetValue(1, testParams[jj].exp_result);
                VI.MeasureIAverage(digPins, Results, expResult);

                expMinResult = expResult - tolerance;
                expMaxResult = expResult + tolerance;
                TMResultM local_result3 = DLOG.Value(digPins[0], Results[0], expMinResult[0], expMaxResult[0], "A", (testParams[ii].test_desc), UTL_VOID, UTL_VOID, (1000+ii), ER_PASS, false);
                if ((local_result3 != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                    DLOG.Value(digPins[0], Results[0], expMinResult[0], expMaxResult[0], "A", (testParams[ii].test_desc), UTL_VOID, UTL_VOID, (1000+ii), ER_PASS, true);
                CHECK_EQUAL(TM_PASS, local_result3);
                TMResultM local_result4 = DLOG.Value(digPins[1], Results[1], expMinResult[1], expMaxResult[1], "A", (testParams[jj].test_desc), UTL_VOID, UTL_VOID, (1000+ii+1), ER_PASS, false);
                if ((local_result4 != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                    DLOG.Value(digPins[1], Results[1], expMinResult[1], expMaxResult[1], "A", (testParams[jj].test_desc), UTL_VOID, UTL_VOID, (1000+ii+1), ER_PASS, true);
                CHECK_EQUAL(TM_PASS, local_result4);

                if (local_result3 != TM_PASS || local_result4 != TM_PASS) {
                    DLOG.Text("\nSetup:\n");

                    DigitalLoadModeM1D retLoadMode = DIGITAL.GetLoadMode(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retLoadMode, retLoadMode, retLoadMode, UTL_VOID, "GetLoadMode() 0:OFF, 1:AL, 4:RL", UTL_VOID, UTL_VOID, (1000+ii+2), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        local_result = DLOG.Value(pd3xPins, retLoadMode, retLoadMode, retLoadMode, UTL_VOID, "GetLoadMode() 0:OFF, 1:AL, 4:RL", UTL_VOID, UTL_VOID, (1000+ii+2), ER_PASS, true);

                    FloatM1D retIoh = DIGITAL.GetIoh(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retIoh, ioh-PE_ISINK_REF_VAL_LSB, ioh+PE_ISINK_REF_VAL_LSB, "A", "GetIoh()", UTL_VOID, UTL_VOID, (1000+ii+3), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retIoh, ioh-PE_ISINK_REF_VAL_LSB, ioh+PE_ISINK_REF_VAL_LSB, "A", "GetIoh()", UTL_VOID, UTL_VOID, (1000+ii+3), ER_PASS, true);

                    FloatM1D retIol = DIGITAL.GetIol(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retIol, iol-PE_ISOURCE_REF_VAL_LSB, iol+PE_ISOURCE_REF_VAL_LSB, "A", "GetIol()", UTL_VOID, UTL_VOID, (1000+ii+4), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retIol, iol-PE_ISOURCE_REF_VAL_LSB, iol+PE_ISOURCE_REF_VAL_LSB, "A", "GetIol()", UTL_VOID, UTL_VOID, (1000+ii+4), ER_PASS, true);
                
                    FloatM1D retVref = DIGITAL.GetVref(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retVref, vref-PE_VREF_REF_VAL_LSB, vref+PE_VREF_REF_VAL_LSB, "V", "GetVref()", UTL_VOID, UTL_VOID, (1000+ii+5), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retVref, vref-PE_VREF_REF_VAL_LSB, vref+PE_VREF_REF_VAL_LSB, "V", "GetVref()", UTL_VOID, UTL_VOID, (1000+ii+5), ER_PASS, true);

                    FloatM1D retRlv = DIGITAL.GetRlv(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retRlv, rlv-tolerance, rlv+tolerance, "V", "GetRlv()", UTL_VOID, UTL_VOID, (1000+ii+6), ER_PASS,false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retRlv, rlv-tolerance, rlv+tolerance, "V", "GetRlv()", UTL_VOID, UTL_VOID, (1000+ii+6), ER_PASS, true);

                    FloatM1D retForceV = VI.GetForceV(digPins);
                    local_result = DLOG.Value(digPins, retForceV, forceV-PE_FV_REF_VAL_LSB, forceV+PE_FV_REF_VAL_LSB, "V", "GetForceV()", UTL_VOID, UTL_VOID, (1000+ii+7), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(digPins, retForceV, forceV-PE_FV_REF_VAL_LSB, forceV+PE_FV_REF_VAL_LSB, "V", "GetForceV()", UTL_VOID, UTL_VOID, (1000+ii+7), ER_PASS, true);

                    FloatM1D retMeasIRange = VI.GetMeasureIRange(digPins);
                    local_result = DLOG.Value(digPins, retMeasIRange, retMeasIRange, retMeasIRange, "A", "GetMeasureIRange()", UTL_VOID, UTL_VOID, (1000+ii+8), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(digPins, retMeasIRange, retMeasIRange, retMeasIRange, "A", "GetMeasureIRange()", UTL_VOID, UTL_VOID, (1000+ii+8), ER_PASS, true);

                    DLOG.Text("");
                } // local_result

                RunTime.Breakpoint ("AfterTest_Levels_LB_Scramble", "AfterTest");
            } // for ii

            // Disconnect all
            DIGITAL.SetLoadMode(pd3xPins, DIGITAL_LD_MODE_OFF);
            DIGITAL.SetCompareMode(pd3xPins, DIGITAL_CMP_MODE_MASK);
            DIGITAL.Disconnect(pd3xPins, DIGITAL_ALL_PATHS);
            VI.Disconnect(digPins);
        } // scrambled pin values

        if (bool_En_Integration_Tests) { // No scrambling
            DLOG.Text("\nIntegration Test: No Scrambling, all PD3x pins are used");
            PinML digPins("AllDrivePins"); // drv(GX1)
            CHECK(digPins.Valid());
            PinML pd3xPins("AllComparePins"); // cmp(PD3x)
            CHECK(pd3xPins.Valid());
            PinML pins("AllPins"); // drv(GX1) + cmp(PD3x)
            CHECK(pins.Valid());

            int num_pd3x_pins = pd3xPins.GetNumPins();
            int num_dig_pins = digPins.GetNumPins();
            tolerance = 0.001; // 1.0 mA

            DigitalLoadModeM1D loadMode(num_pd3x_pins, DIGITAL_LD_MODE_OFF);
            FloatM1D iol(num_pd3x_pins,  0.0);
            FloatM1D ioh(num_pd3x_pins, 0.0);
            FloatM1D vref(num_pd3x_pins, 0.0);
            FloatM1D rlv(num_pd3x_pins, 0.0);

            FloatM1D forceV(num_dig_pins, 0.0);
            FloatM1D Results(num_dig_pins, 0.0);

            FloatM1D expResult(num_dig_pins, 0.0);
            FloatM1D expMinResult(num_dig_pins, 0.0);
            FloatM1D expMaxResult(num_dig_pins, 0.0);

            DIGITAL.Connect(pd3xPins, DIGITAL_DCL_TO_DUT);
            VI.Connect(digPins, VI_TO_DUT,VI_MODE_LOCAL);

            for (int ii = 0 ; ii < num_tests; ++ii) {

                // DIGITAL setup
                loadMode = testParams[ii].load_mode;
                DIGITAL.SetLoadMode(pd3xPins, loadMode);
            
                iol = testParams[ii].iol;
                ioh = testParams[ii].ioh;
                vref = testParams[ii].vref;
                DIGITAL.SetIohIol(pd3xPins, ioh, iol, vref);

                rlv = testParams[ii].rlv;
                DIGITAL.SetRlv(pd3xPins, rlv);

                // VI setup
                forceV = testParams[ii].forceV;
                VI.ForceV(digPins, forceV);

                // VI measurement
                expResult = testParams[ii].exp_result;
                VI.MeasureIAverage(digPins, Results, expResult);

                expMinResult = expResult - tolerance;
                expMaxResult = expResult + tolerance;
                local_result = DLOG.Value(digPins, Results, expMinResult, expMaxResult, "A", (testParams[ii].test_desc), UTL_VOID, UTL_VOID, (2000+ii), ER_PASS, false);
                if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                    DLOG.Value(digPins, Results, expMinResult, expMaxResult, "A", (testParams[ii].test_desc), UTL_VOID, UTL_VOID, (2000+ii), ER_PASS, true);
                CHECK_EQUAL(TM_PASS, local_result);

                if (local_result != TM_PASS) {
                    DLOG.Text("\nSetup:\n");

                    DigitalLoadModeM1D retLoadMode = DIGITAL.GetLoadMode(pd3xPins);
                    //StringM1D retLoadModeString(num_pd3x_pins, "");
                    //GetLoadModeString(pd3xPins, retLoadMode, retLoadModeString);
                    local_result = DLOG.Value(pd3xPins, retLoadMode, retLoadMode, retLoadMode, UTL_VOID, "GetLoadMode() 0:OFF, 1:AL, 4:RL", UTL_VOID, UTL_VOID, (2000+ii+1), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retLoadMode, retLoadMode, retLoadMode, UTL_VOID, "GetLoadMode() 0:OFF, 1:AL, 4:RL", UTL_VOID, UTL_VOID, (2000+ii+1), ER_PASS, true);

                    FloatM1D retIoh = DIGITAL.GetIoh(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retIoh, ioh-PE_ISINK_REF_VAL_LSB, ioh+PE_ISINK_REF_VAL_LSB, "A", "GetIoh()", UTL_VOID, UTL_VOID, (2000+ii+2), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retIoh, ioh-PE_ISINK_REF_VAL_LSB, ioh+PE_ISINK_REF_VAL_LSB, "A", "GetIoh()", UTL_VOID, UTL_VOID, (2000+ii+2), ER_PASS, true);

                    FloatM1D retIol = DIGITAL.GetIol(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retIol, iol-PE_ISOURCE_REF_VAL_LSB, iol+PE_ISOURCE_REF_VAL_LSB, "A", "GetIol()", UTL_VOID, UTL_VOID, (2000+ii+3), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retIol, iol-PE_ISOURCE_REF_VAL_LSB, iol+PE_ISOURCE_REF_VAL_LSB, "A", "GetIol()", UTL_VOID, UTL_VOID, (2000+ii+3), ER_PASS, true);
                
                    FloatM1D retVref = DIGITAL.GetVref(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retVref, vref-PE_VREF_REF_VAL_LSB, vref+PE_VREF_REF_VAL_LSB, "V", "GetVref()", UTL_VOID, UTL_VOID, (2000+ii+4), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retVref, vref-PE_VREF_REF_VAL_LSB, vref+PE_VREF_REF_VAL_LSB, "V", "GetVref()", UTL_VOID, UTL_VOID, (2000+ii+4), ER_PASS, true);

                    FloatM1D retRlv = DIGITAL.GetRlv(pd3xPins);
                    local_result = DLOG.Value(pd3xPins, retRlv, rlv-tolerance, rlv+tolerance, "V", "GetRlv()", UTL_VOID, UTL_VOID, (2000+ii+5), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(pd3xPins, retRlv, rlv-tolerance, rlv+tolerance, "V", "GetRlv()", UTL_VOID, UTL_VOID, (2000+ii+5), ER_PASS, true);

                    FloatM1D retForceV = VI.GetForceV(digPins);
                    local_result = DLOG.Value(digPins, retForceV, forceV-PE_FV_REF_VAL_LSB, forceV+PE_FV_REF_VAL_LSB, "V", "GetForceV()", UTL_VOID, UTL_VOID, (2000+ii+6), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(digPins, retForceV, forceV-PE_FV_REF_VAL_LSB, forceV+PE_FV_REF_VAL_LSB, "V", "GetForceV()", UTL_VOID, UTL_VOID, (2000+ii+6), ER_PASS, true);

                    FloatM1D retMeasIRange = VI.GetMeasureIRange(digPins);
                    local_result = DLOG.Value(digPins, retMeasIRange, retMeasIRange, retMeasIRange, "A", "GetMeasureIRange()", UTL_VOID, UTL_VOID, (2000+ii+7), ER_PASS, false);
                    if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF))
                        DLOG.Value(digPins, retMeasIRange, retMeasIRange, retMeasIRange, "A", "GetMeasureIRange()", UTL_VOID, UTL_VOID, (2000+ii+7), ER_PASS, true);

                    DLOG.Text("");
                } // local_result

                RunTime.Breakpoint ("AfterTest_Levels_LB_NoScramble",  (testParams[ii].test_desc));
            } // for ii

            // Disconnect all
            DIGITAL.SetLoadMode(pd3xPins, DIGITAL_LD_MODE_OFF);
            DIGITAL.SetCompareMode(pd3xPins, DIGITAL_CMP_MODE_MASK);
            DIGITAL.Disconnect(pd3xPins, DIGITAL_ALL_PATHS);
            VI.Disconnect(digPins);
        } // bool_En_Integration_Tests

        TestProg.SetDatalogFilter(saved_dlog_filter);
    }
}

void DoFunctional(int cpmIdx)
{
    cout << "----------- TEST(Functional) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_FunctionalTest");
        OpVar op_var2 = OpVar::Find("En_LoadBoard_Tests");     
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }    
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
        UnitTestSetupObjects setup_objects ("TestGroup_BasicFunctional", "ACMask" , "DCMask", "PatSetup_BasicFunctional", "BasicLevels");
        CHECK(setup_objects.Valid());

        PinML AllPins("AllPins");                            
    
        DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
        DIGITAL.SetTimeout(2);

        CallbackFunction CB(ExecBurst);
        ActiveBurst = "BasicFuncBurst";
        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);

        cout << "-------------------------------------" << endl;
        cout << "  Performing ExecuteSearch(Binary)" << endl;
        cout << "-------------------------------------" << endl;

        PinML searchPins("AllComparePins");
        double tolerance = 0.50;
        double expectedVal = 350e-3;
        double measGB = expectedVal * tolerance;
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(searchPins, Axis("Axis_vol"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkSearchResults(searchPins, expectedVal, measGB, "V", true, "Vol Search" , m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Vol Search)\n"));

        expectedVal = 2.8;
        measGB = expectedVal * tolerance;
        status = DIGITAL.ExecuteSearch(searchPins, Axis("Axis_voh"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkSearchResults(searchPins, expectedVal, measGB, "V", true, "Voh Search" , m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Voh Search)\n"));

        // this part of the test only works with GX1 but not DPIN96
        if (isGx1Installed) {
        expectedVal = 1.6e-3;
        measGB = expectedVal * tolerance;
        DIGITAL.SetVol(searchPins, 0.35_V);
        status = DIGITAL.ExecuteSearch(searchPins, Axis("Axis_iol"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkSearchResults(searchPins, expectedVal, measGB, "A", true, "Iol Search" , m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Iol Search)\n"));
        DIGITAL.SetVol(searchPins, 1_V);

        expectedVal = -1.5e-3;
        measGB = expectedVal * tolerance;
        DIGITAL.SetVoh(searchPins, 2.67_V);
        status = DIGITAL.ExecuteSearch(searchPins, Axis("Axis_ioh"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkSearchResults(searchPins, expectedVal, measGB, "A", false, "Ioh Search" , m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Ioh Search)\n"));
        DIGITAL.SetVoh(searchPins, 2_V);

        expectedVal = 2.0;
        measGB = expectedVal * tolerance;
        DIGITAL.SetVoh(searchPins, 2.67_V);
        status = DIGITAL.ExecuteSearch(searchPins, Axis("Axis_vref"), ActiveBurst, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkSearchResults(searchPins, expectedVal, measGB, "V", true, "Vref Search" , m_details, testResults_);
        if (RunTime.BreakpointActive("AfterSearch"))
            RunTime.Breakpoint("AfterSearch", StringS("ExecuteSearch(Vref Search)\n"));
        DIGITAL.SetVoh(searchPins, 2_V);
        }
        
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);

    }
}

void DoInitialize(int cpmIdx)
{
    cout << "----------- TEST(Initialize) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {
        bool enable_test = false;
        OpVar op_var1 = OpVar::Find("En_InitializeTest");
        OpVar op_var2 = OpVar::Find("En_NoLoadBoard_Tests");    
        if (op_var1.Valid() && (op_var1.GetContent().GetType() == SV_BOOL) && (op_var1.GetContent().GetBoolValue() == true) && 
            op_var2.Valid() && (op_var2.GetContent().GetType() == SV_BOOL) && (op_var2.GetContent().GetBoolValue() == true)) {
            enable_test = true;
        }
        if (!enable_test) {   
            cout << " ** Test is bypassed **" << endl;
            return;
        }
        if (systemFail) {   
            cout << " ** Test is bypassed: Loadboard Connection test failed**" << endl;
            return;
        }

        // datalog
        TMResultM local_result = TM_NOTEST;
        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }

        PinML pins("AllComparePins"); // PD3x pins
        CHECK(pins.Valid());

        // Levels
        DIGITAL.SetIoh(pins, -2.0 mA);
        DIGITAL.SetIol(pins, 1.0 mA);
        DIGITAL.SetRlv (pins, 910.0);

        // Levels - compliance mode dependent
        DIGITAL.SetVoh(pins, 2.3 V);
        DIGITAL.SetVol(pins, 0.9 V);
        DIGITAL.SetVref(pins, 1.7 V);

        // Pin Modes
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RLOAD);

        // Connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.Initialize(pins);
        // After Initialize(), verify properties are reset to default values.  In PD3x all reads are from HW
    
        // Levels
        CHECK_CLOSE(DEF_IOH, DIGITAL.GetIoh(pins), PE_ISINK_REF_VAL_LSB);
        CHECK_CLOSE(DEF_IOL, DIGITAL.GetIol(pins), PE_ISOURCE_REF_VAL_LSB);
        CHECK_CLOSE(DEF_RLV, DIGITAL.GetRlv(pins), tolerance);

        // Compliance mode
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        ComplianceModeM1D complianceModeM1D;
        RuntimeManager::Reference().getComplianceMode(iPins, complianceModeM1D);

        // Levels - compliance mode dependent
        FloatM1D voh(pins.GetNumPins()), vol(pins.GetNumPins()), vref(pins.GetNumPins());

        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter cpmItr(complianceModeM1D, pinItr);
        utl_IRWFloatM1DIter vohItr(voh, pinItr);
        utl_IRWFloatM1DIter volItr(vol, pinItr);
        utl_IRWFloatM1DIter vrefItr(vref, pinItr);        
        for (pinItr = iPins.Begin() ; !pinItr.End() ; pinItr++) {
            if (*cpmItr == COMPLIANCE_MODE_25V) {
                *vohItr = VOH_MIN_MODE_25V;
                *volItr = VOL_MIN_MODE_25V;
                *vrefItr = VREF_MIN_MODE_25V;                
            } else if (*cpmItr == COMPLIANCE_MODE_12p5V) {
                *vohItr = VOH_MIN_MODE_12p5V;
                *volItr = VOL_MIN_MODE_12p5V;
                *vrefItr = VREF_MIN_MODE_12p5V;            
            } else { // COMPLIANCE_MODE_INVALID
                *vohItr = VOH_MIN_MODE_12p5V;
                *volItr = VOL_MIN_MODE_12p5V;
                *vrefItr = VREF_MIN_MODE_12p5V;
            }
        }

        CHECK_CLOSE(voh, DIGITAL.GetVoh(pins), PE_CMP_VOH_REF_VAL_LSB);
        CHECK_CLOSE(vol, DIGITAL.GetVol(pins), PE_CMP_VOL_REF_VAL_LSB);
        CHECK_CLOSE(vref, DIGITAL.GetVref(pins), PE_VREF_REF_VAL_LSB);

        // Pin Modes
        CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(pins));
        // MAKE_PD_DIGITAL Temporarily commented out, PSR_MODE_STB register is not ready yet, GetCompareMode() returns only DIGITAL_CMP_MODE_PATTERN at present.    
        //CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));

        // Pin States
        CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(pins));

        // Connect
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT));

        TestProg.SetDatalogFilter(saved_dlog_filter);
    }
}

void DoVref(int cpmIdx)
{
    cout << "----------- TEST(SetGetVref) ------" << endl; 

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {   
        PinML pins("AllComparePins");
        PinML gxPins("AllDrivePins");
        CHECK(pins.Valid());
        CHECK(gxPins.Valid());

        // Test SetVref
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(pins,DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_RLOAD);
        DIGITAL.SetRlv(pins, 100000.0);
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.Disconnect(gxPins, DIGITAL_ALL_PATHS);

        // Test Compare States with SetVref
        DIGITAL.SetVref(pins, 1.7 V);
        DIGITAL.SetVoh(pins, 1.5 V);
        DIGITAL.SetVol(pins, 0.4 V);
        CHECK_CLOSE( 1.7 V , DIGITAL.GetVref(pins), 0.01);

        DigitalCmpStateM1D cmpState(pins.GetNumPins());
        DigitalCmpStateM1D expState(pins.GetNumPins());

        expState = DIGITAL_CMP_STATE_HIGH;
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

        DIGITAL.SetVref(pins, 0.2 V);
        CHECK_CLOSE( 0.2 V , DIGITAL.GetVref(pins), 0.01);

        expState = DIGITAL_CMP_STATE_LOW;
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

        DIGITAL.SetVref(pins, 1.0 V);
        CHECK_CLOSE( 1.0 V , DIGITAL.GetVref(pins), 0.01);

        expState = DIGITAL_CMP_STATE_FLOAT;
        DIGITAL.ReadCompareState(pins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

        //Disconnect all -  end of test
        DIGITAL.SetLoadMode(pins,DIGITAL_LD_MODE_OFF);
        DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
        TIME.Wait(0.05);
    }
}

void DoPinStates(int cmpIdx)
{
    cout << "----------- TEST(PinStates) ------" << endl;

    if (!ABDone) {
        cout << "Skipping" << endl;
        return;
    }

    IMPORT_UT_CONTEXT();
    {   
        PinML drvPins("AllDrivePins");
        PinML cmpPins("AllComparePins");
        PinML allPins("AllPins");
        CHECK(drvPins.Valid());
        CHECK(cmpPins.Valid());
        CHECK(allPins.Valid());

        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

        // Test Compare States
        DIGITAL.SetVihVil(drvPins, 2.5 V, 0.6 V);
        DIGITAL.SetVoh(cmpPins, 2.0 V);
        DIGITAL.SetVol(cmpPins, 1.0 V);
        DIGITAL.SetVref(cmpPins, 1.5 V);
        CHECK_CLOSE( 1.5 V , DIGITAL.GetVref(cmpPins), 0.01);

        DIGITAL.SetDriveMode(drvPins, DIGITAL_DRV_MODE_PATTERN);

        DigitalCmpStateM1D cmpState(cmpPins.GetNumPins());
        DigitalCmpStateM1D expState(cmpPins.GetNumPins());

        // DriveMode Pattern - DriveState Low - CompareState Low
        DIGITAL.SetDriveState(drvPins, DIGITAL_DRV_STATE_LOW);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(drvPins));
        expState = DIGITAL_CMP_STATE_LOW;
        DIGITAL.ReadCompareState(cmpPins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

        TMResultM result = DIGITAL.TestCompareState(cmpPins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);
        result = DIGITAL.TestCompareState(cmpPins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);

        // CompareStateSequential test
        FloatM1D delay(cmpPins.GetNumPins(), 0.01);
        DigitalDrvStateM1D seqDrvState(cmpPins.GetNumPins(), DIGITAL_DRV_STATE_OFF);
        result = DIGITAL.TestCompareStateSequential(cmpPins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result); 


        // DriveMode Pattern - DriveState High - CompareState High
        DIGITAL.SetDriveState(drvPins, DIGITAL_DRV_STATE_HIGH);
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(drvPins));
        expState = DIGITAL_CMP_STATE_HIGH;
        DIGITAL.ReadCompareState(cmpPins, cmpState, expState);
        CHECK_EQUAL(expState, cmpState);

        result = DIGITAL.TestCompareState(cmpPins, DIGITAL_CMP_STATE_LOW, TMResultM(TM_FAIL));
        CHECK_EQUAL(TMResultM(TM_FAIL), result);
        result = DIGITAL.TestCompareState(cmpPins, DIGITAL_CMP_STATE_HIGH, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result);

        // CompareStateSequential test
        result = DIGITAL.TestCompareStateSequential(cmpPins, seqDrvState, expState, delay, TMResultM(TM_PASS));
        CHECK_EQUAL(TMResultM(TM_PASS), result); 

        DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetLoadMode(allPins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(drvPins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetCompareMode(allPins, DIGITAL_CMP_MODE_PATTERN);
    }
}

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

// Tests for Mode 1 (12.5V compliance mode)

TEST(SetAdapterBoard_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoSetAdapterBoard(cpmIdx12p5V);
}

TEST(SystemCheckTest_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoSystemCheckTest(cpmIdx12p5V);
}

TEST(Connect_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoConnect(cpmIdx12p5V);
}

TEST(PinModes_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoPinModes(cpmIdx12p5V);
}

TEST(Functional_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoFunctional(cpmIdx12p5V);
}

TEST(Levels_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLevels(cpmIdx12p5V);
}

TEST(Levels_LoadBoard_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLevels_LoadBoard(cpmIdx12p5V);
}

TEST(Initialize_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoInitialize(cpmIdx12p5V);
}

TEST(Vref_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoVref(cpmIdx12p5V);
}

TEST(PinStates_12p5V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoPinStates(cpmIdx12p5V);
}

// Tests for Mode 2 (25V compliance mode)

TEST(SetAdapterBoard_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoSetAdapterBoard(cpmIdx25V);
}

TEST(SystemCheckTest_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoSystemCheckTest(cpmIdx25V);
}

TEST(Connect_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoConnect(cpmIdx25V);
}

TEST(PinModes_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoPinModes(cpmIdx25V);
}

TEST(Functional_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoFunctional(cpmIdx25V);
}

TEST(Levels_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLevels(cpmIdx25V);
}

TEST(Levels_LoadBoard_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoLevels_LoadBoard(cpmIdx25V);
}

TEST(Initialize_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoInitialize(cpmIdx25V);
}

TEST(Vref_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoVref(cpmIdx25V);
}

TEST(PinStates_25V)
{
    TestMsg tm(__PRETTY_FUNCTION__);
    Profiler p((StringS) (TestName(__PRETTY_FUNCTION__).c_str()));    
    DoPinStates(cpmIdx25V);
}
