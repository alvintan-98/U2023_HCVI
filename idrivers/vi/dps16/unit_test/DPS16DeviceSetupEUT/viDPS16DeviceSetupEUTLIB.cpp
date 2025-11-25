//-----------------------------------------------------------------------------
// VI viDPS16DeviceSetupEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/UnitTestDebug.h"

#define ENABLE_CHANGE_VOLTAGE 0

using namespace LTXC;
using namespace LTXC::UT_DEBUG;

#define TEST_SETUPINFO                             1
#define TEST_NEGATIVE_COMMON_TEST                  1
#define TEST_NEGATIVE_BOUNDARY_TEST                1
#define TEST_DEVICESETUP_TASK_FUNCTION_TEST        1
#define TEST_DEVICESETUP_ACTION_TEST               1
#define TEST_DEVICESETUP_UPDATE_VALUE_OF_TASK_TEST 1
#define TEST_DEVICESETUP_MULTIPLE_TASKS_TEST       1
#define TEST_DEVICESETUP_RTV_TASK_TEST             1
#define TEST_DEVICESETUP_SELECTED_SITE_TEST        1
#define TEST_GCOV_IMPROVE_TEST                     1

#define ARRAYSIZE(_ary) (sizeof(_ary) / sizeof(_ary[0]))
#define DPS1_USE_XDB_POWER_FACTORS
#define DUTSETUP_DEBUG


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

    // Max and min Voltage Forcing and range
    const double DPS16_VFORCE_MIN(0.0);
    const double DPS16_VFORCE_MAX(6.0);
    const double DPS16_VFORCE_RANGE(6.0);
    const double DPS16_VFORCE_DEF(DPS16_VFORCE_MIN);

    // Max and min current clamp and clamp range
    const double DPS16_ICLAMP_MAX(2.0);      // per DPS element
    const double DPS16_ICLAMP_MIN(0.010);    // 10 ma
    const double DPS16_ICLAMP_RANGE(2.0);      // per DPS element
    double const DPS16_ICLAMP_SRC_MIN(0.0); // sw min

    const double lsb1P5V = 23.25e-6;
    constexpr double vTolerance(1e-9);
    constexpr double iTolerance(1e-9);
    //UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    unsigned uniqueID = 0;

    // Global pin declaration
    PinML pin1("pin1"), pin2("pin2"), pin3("pin3"), pin4("pin4");
    PinML oddPins("pgOdd");
    PinML evenPins("pgEven");
    PinML testPins("pinGroup1");

    // ---------------------------------------------------------------------------

#ifdef UNUSED_CODE
    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }
#endif

    // ---------------------------------------------------------------------------
    // This routine will find the specified PropertyManager and then check if it has SelfSufficient
    // physical drivers connected to it. If not, the routine will return a NULL pointer.
    UTL_PROPERTY_MANAGER *UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
    {
        if (generic_driver_name != NULL) {
            static UTL_DRIVER_MANAGER *DM = NULL;
            if (DM == NULL)
                DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL) {
                UTL_PROPERTY_MANAGER *PM = DM -> GetPropertyManager(generic_driver_name);
                if (PM != NULL) {                                   // check that there are valid self sufficient physical drivers
                    int ndrivers = DM -> GetDriversNum();
                    for (int ii = 0; ii < ndrivers; ii++) {
                        UTL_DRIVER *drv = DM -> GetDriver(ii);
                        if ((drv != NULL) && ((drv -> GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) || 
                                              (drv -> GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL))) {
                            const char *drv_gen = drv -> GetGenericName();
                            if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0)) {
                                if (drv -> ModelSupported(model))
                                    return PM;
                            }
                        }
                    }
                }
            }
        }
        return NULL;
    }

    // ---------------------------------------------------------------------------
    bool DisableModelDriverCalls = false;

    void UTLGenerateViDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_GetSelfSufficientPropertyManager (VI_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (VI_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    // ---------------------------------------------------------------------------

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char *pins;
        const UTL::BasicVar value;
        const bool rtvFlag;
        const int tc;

        InputTaskData(const UTL_DeviceSetupTaskEnum taskEnum, const char *pins, const UTL::BasicVar &value, const bool rtvFlag, const int tc) : 
            taskEnum(taskEnum), pins(pins), value(value), rtvFlag(rtvFlag), tc(tc) {}
    };

    void SetDeviceSetupTask(UTL_DeviceSetupTask &task, const InputTaskData &test, const char *cxt) {
        task.TaskEnum = test.taskEnum;
        task.Pins     = UTL::PinML(test.pins);
        task.Value    = test.value;
        task.RtvFlag  = test.rtvFlag;
        task.TransactionCount = test.tc;
        task.CxtInfo  = std::string(cxt);
    }

    // ---------------------------------------------------------------------------

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;

        UTL_DeviceSetupTask task;
        for (int ii = 0; ii < numData; ++ii) {
            SetDeviceSetupTask(task, data[ii], "CxtInfo NotDefined");
            setup.Tasks.push_back(task);
        }
        return (setup);
    }

    bool CheckGateState(const UTL::PinML &pins, VI_GATE_STATE expect)
    {
        VIGateStateM1D gateM1D(VI.GetGateState(pins));
        VIGateStateM1D expectM1D(pins.GetNumPins(), expect);
        return UT_DEBUG::checkEqual(pins, expectM1D, gateM1D);
    }

    bool CheckConnectMode(const UTL::PinML &pins, VI_CONNECT_MODE expect)
    {
        VIConnectModeM1D modeM1D(VI.GetConnectMode(pins));
        VIConnectModeM1D expectM1D(pins.GetNumPins(), expect);
        return UT_DEBUG::checkEqual(pins, expectM1D, modeM1D);
    }

    bool CheckConnectPath(const UTL::PinML &pins, VI_CONNECT_PATH expect)
    {
        VIConnectPathM1D modeM1D(VI.GetConnectPath(pins));
        VIConnectPathM1D expectM1D(pins.GetNumPins(), expect);
        return UT_DEBUG::checkEqual(pins, expectM1D, modeM1D);
    }

    // to setup pre-condition for VI test
    // pre-condition:
    // gate : false -> VI_GATE_OFF_LOZ
    //        true  -> VI_GATE_ON
    // mode : false -> disconnected
    //        true  -> connected
    void SetupPrecondition(const PinML &pins,
                           bool gate,
                           bool mode,
                           Core::SlotRsrcIter &iter,
                           const char *task)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        char buf[1024];
        unsigned state = (!gate && !mode)? 1 :
                            (!gate &&  mode)? 3 :
                            ( gate && !mode)? 5 :
                            ( gate &&  mode)? 7 : 0;
        if (task && sprintf(buf, "%s_PreCondition_State%d.begin", task, state) ) {
            iter.getRegisterBus().tracerMark(buf);
        }

        // state  gate  connect
        // -----  ----  -------
        // 1      off   off    
        // 3      off   on     
        // 5      on    off    
        // 7      on    on     
        if (!gate && !mode) { // state 1
            VI.Initialize(pins);
            VI.ForceV(pins, DPS16_VFORCE_DEF);
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS16_VFORCE_DEF, VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        } else if (!gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, DPS16_VFORCE_DEF);
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS16_VFORCE_DEF, VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        } else if (gate && !mode) {
            VI.Initialize(pins);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, 0.0);
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(0.0            , VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        } else if (gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, DPS16_VFORCE_DEF);
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS16_VFORCE_DEF, VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        }

        if (task && sprintf(buf, "%s_PreCondition_State%d.end", task, state) ) {
            iter.getRegisterBus().tracerMark(buf);
        }
    }

#ifdef UNUSED_CODE
    bool SetupPrecondition(const PinML &pins,
                           UTL::VI_GATE_STATE gate,
                           UTL::VI_CONNECT_PATH path,
                           double forceV,
                           double forceVRange,
                           double clampImax,
                           double clampImin)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        VI.Initialize(pins);
        VI.Connect(pins, path, VI_MODE_REMOTE);
        VI.Gate(pins, gate);
        VI.Force(pins, VI_FORCE_V, forceV, forceVRange, clampImax, clampImin);
        CHECK_EQUAL(gate      , VI.GetGateState  (pins));
        CHECK_EQUAL(path      , VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType  (pins));
        CHECK_CLOSE(forceV    , VI.GetForceV     (pins), vTolerance);
        TIME.Wait(0.0); // flush the system queue delay
        return true;
    }
#endif

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);

} // namespace

// ---------------------------------------------------------------------------

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();

    displayPins(testPins);
    std::cout << "VI.GetGateState()  :" << VI.GetGateState  (testPins) << "\n";
    std::cout << "VI.GetConnectMode():" << VI.GetConnectMode(testPins) << "\n";
    std::cout << "VI.GetConnectPath():" << VI.GetConnectPath(testPins) << "\n";
    std::cout << "VI.GetForceV()     :" << VI.GetForceV     (testPins) << "\n";
    std::cout << "VI.GetForceVRange():" << VI.GetForceVRange(testPins) << "\n";
    std::cout << "VI.GetClampImax()  :" << VI.GetClampImax  (testPins) << "\n";
    std::cout << "VI.GetClampImin()  :" << VI.GetClampImin  (testPins) << "\n";
    std::cout << "VI.GetConfigI()    :" << VI.GetConfigI    (testPins) << "\n";
}
#endif // TEST_SETUPINFO

#if TEST_NEGATIVE_COMMON_TEST
TEST(NegativeCommonTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UTL_DeviceSetupStruct setup;
    uniqueID = 100;

    subTestHeader("Invalid unison variable type of levels.");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,   value,   rtv, tc
            // ---------------------------------------, ---------, -------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", IntM(1), false, 1 },
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", IntM(4), false, 1 },
#endif
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", IntM(2), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", IntM(2), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", IntM(1), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
    }

    subTestHeader("Unsupported task.");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::Vol               ,  "pinGroup1", IntM(1)     , false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetCurrent        ,  "pinGroup1", FloatM(0.02), false, 1 },
        };
#if ENABLE_CHANGE_CURRENT
        InputTaskData aryTest3[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     ,  "pinGroup1", FloatM(0.02), false, 1 },
        };
#endif
        InputTaskData aryTest4[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,  "pinGroup1", FloatM(0.2) , false, 1 },
        };

        InputTaskData aryTest5[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage ,  "pinGroup1", FloatM(1.5) , false, 1 },
        };

        InputTaskData aryTest6[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage ,  "pinGroup1", FloatM(0.0) , false, 1 },
        };

        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest1, ARRAYSIZE(aryTest1));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest2, ARRAYSIZE(aryTest2));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
#if ENABLE_CHANGE_CURRENT
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest3, ARRAYSIZE(aryTest3));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
#endif
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest4, ARRAYSIZE(aryTest4));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest5, ARRAYSIZE(aryTest5));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest6, ARRAYSIZE(aryTest6));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
    }

    subTestHeader("Unsupported task action");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,      value,   rtv, tc
            // ---------------------------------------, ---------, ----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", modeRemote, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));
    }

    VI.Initialize(testPins);
}
#endif // TEST_NEGATIVE_COMMON_TEST

#if TEST_NEGATIVE_BOUNDARY_TEST
TEST(NegativeBoundaryTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UTL_DeviceSetupStruct setup;
    uniqueID = 200;

    subTestHeader("invalid SupplyConnectMode task value");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,     value,   rtv, tc
            // ---------------------------------------, ---------, ---------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", modeLocal, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
    }

#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task with gate off");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(0.7), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, VI_GATE_OFF_LOZ, VI_TO_DUT, 1.0, 1.5, 0.2, 0.01);
        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }

    subTestHeader("ChangeVoltage task with disconnected");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(0.7), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, VI_GATE_ON, VI_DISCONNECTED, 1.0, 1.5, 0.2, 0.01);
        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }

    subTestHeader("ChangeVoltage with forceV higher than upper bound");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(7.5), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, VI_GATE_ON, VI_TO_DUT, 1.0, 1.5, 0.2, 0.01);
        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }

    subTestHeader("ChangeVoltage with forceV lower than lower bound");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(-0.5), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, VI_GATE_ON, VI_TO_DUT, 1.0, 1.5, 0.2, 0.01);
        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }
#endif
    VI.Initialize(testPins);
}
#endif // TEST_NEGATIVE_BOUNDARY_TEST

#if TEST_DEVICESETUP_TASK_FUNCTION_TEST
TEST(DeviceSetupTaskFunctionTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = 300;

    subTestHeader("SupplyConnectMode task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1",  modeRemote, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "SupplyConnectMode");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_DISCONNECTED));
    }

    subTestHeader("RemoveSupply task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,  "pinGroup1",    UTL_VOID, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "RemoveSupply1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(checkClose(testPins, 0.0, VI.GetForceV(testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_MIN, VI.GetClampImax(testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin(testPins), iTolerance));
    }

    subTestHeader("RemoveSupply task with selected pins from state 1");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,   "pgOdd",    UTL_VOID, false, 1 },
        };

        PinML otherPins(testPins - oddPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "RemoveSupply2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins  , VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(oddPins  , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins  , VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(CheckGateState  (otherPins, VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(otherPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(otherPins, VI_CONNECT_PATH::VI_DISCONNECTED));
    }

    subTestHeader("RemoveSupply task with selected pins from state 3");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,   "pgOdd",    UTL_VOID, false, 1 },
        };

        PinML otherPins(testPins - oddPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, true, slotIter, "RemoveSupply3");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins  , VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(oddPins  , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins  , VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(CheckGateState  (otherPins, VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(otherPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(otherPins, VI_CONNECT_PATH::VI_TO_DUT));
    }

    subTestHeader("RemoveSupply task with selected pins from state 5");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,   "pgOdd",    UTL_VOID, false, 1 },
        };

        PinML otherPins(testPins - oddPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, false, slotIter, "RemoveSupply4");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins  , VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(oddPins  , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins  , VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(CheckGateState  (otherPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(otherPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(otherPins, VI_CONNECT_PATH::VI_DISCONNECTED));
    }

    subTestHeader("RemoveSupply task with selected pins from state 7");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,   "pgOdd",    UTL_VOID, false, 1 },
        };

        PinML otherPins(testPins - oddPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "RemoveSupply5");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins  , VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(oddPins  , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins  , VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(CheckGateState  (otherPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(otherPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(otherPins, VI_CONNECT_PATH::VI_TO_DUT));
    }

    subTestHeader("SetVoltage task from state1");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.1) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "SetVoltage1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.1 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state3");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.3), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(1.5), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, false, true, slotIter, "SetVoltage2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.3 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state5");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(3.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, false, slotIter, "SetVoltage3");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 3.5 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE  , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state7");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(5.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(5.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "SetVoltage4");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 5.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task from state7");
    {
        UTL_DeviceSetupStruct setup1;
        UTL_DeviceSetupStruct setup2;

        InputTaskData aryPre[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(6.0) , false, 1 },
        };

        setup1 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryPre , ARRAYSIZE(aryPre ));
        setup2 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "ChangeVoltage1");
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 4.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }
#endif
    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_TASK_FUNCTION_TEST

#if TEST_DEVICESETUP_ACTION_TEST
TEST(DeviceSetupActionTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup1;
    UTL_DeviceSetupStruct setup2;
    uniqueID = 400;

    subTestHeader("DeviceSetupActionTest");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1",  modeRemote , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(0.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
#if ENABLE_CHANGE_VOLTAGE            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1",  FloatM(0.5), false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1",  FloatM(0.5), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
#endif
        };

        setup1 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest1, ARRAYSIZE(aryTest1));
        setup2 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest2, ARRAYSIZE(aryTest2));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupActionTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::PREP);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 0.8 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.5 , VI.GetForceV     (testPins), vTolerance));
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::DUMP);
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_ACTION_TEST

#if TEST_DEVICESETUP_UPDATE_VALUE_OF_TASK_TEST
TEST(DeviceSetupUpdateValueOfTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = 500;

    subTestHeader("DeviceSetup of apply voltage");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(0.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupUpdateValueOfTaskTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 0.9 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        // test
        setup.Tasks[0].Value = modeRemote;
        setup.Tasks[1].Value = FloatM(1.3);
        setup.Tasks[2].Value = FloatM(1.5);
        setup.Tasks[3].Value = FloatM(0.025);
        setup.Tasks[4].Value = FloatM(0.015);
        ++setup.Tasks[0].TransactionCount;
        ++setup.Tasks[1].TransactionCount;
        ++setup.Tasks[2].TransactionCount;
        ++setup.Tasks[3].TransactionCount;
        ++setup.Tasks[4].TransactionCount;
        ++setup.GlobalTransactionCount;
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.3 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.025, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_UPDATE_VALUE_OF_TASK_TEST

#if TEST_DEVICESETUP_MULTIPLE_TASKS_TEST
TEST(DeviceSetupMultipleTasksTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = 600;

    subTestHeader("DeviceSetup scalar value in multiple tasks");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgOdd" , FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgOdd" , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgOdd" , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgEven", FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgEven", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgEven", FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupMultipleTasksTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(oddPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(CheckGateState  (evenPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(evenPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(evenPins, VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(oddPins ,  1.0, VI.GetForceV     (oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  DPS16_VFORCE_RANGE, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  0.2, VI.GetClampImax  (oddPins), iTolerance));
        CHECK(checkClose(oddPins , DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (oddPins), iTolerance));
        CHECK(checkClose(evenPins,  1.0, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  DPS16_VFORCE_RANGE, VI.GetForceVRange(evenPins), vTolerance));
        CHECK(checkClose(evenPins,  0.2, VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(evenPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (evenPins), iTolerance));
    }

    subTestHeader("DeviceSetup of apply voltage with different pins");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgOdd" , FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgOdd" , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgOdd" , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgEven", FloatM(4.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgEven", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgEven", FloatM(0.02), false, 1 },

        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupMultipleTasksTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(oddPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(CheckGateState  (evenPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(evenPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(evenPins, VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(oddPins ,  1.0, VI.GetForceV     (oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  DPS16_VFORCE_RANGE, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  0.2, VI.GetClampImax  (oddPins), iTolerance));
        CHECK(checkClose(oddPins , DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (oddPins), iTolerance));
        CHECK(checkClose(evenPins,  4.5, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  DPS16_VFORCE_RANGE, VI.GetForceVRange(evenPins), vTolerance));
        CHECK(checkClose(evenPins, 0.02, VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(evenPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (evenPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_MULTIPLE_TASKS_TEST

#if TEST_DEVICESETUP_RTV_TASK_TEST
TEST(DeviceSetupRtvTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = 700;

    subTestHeader("DeviceSetup evaluate RTV value only in EXECUTE");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupRtvTaskTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.2 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        // test
        setup.Tasks[0].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.7 , VI.GetForceV     (testPins), vTolerance));
    }

    subTestHeader("DeviceSetup not evaluate non-RTV value in EXECUTE");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgEven", FloatM(0.5) , false, 1 },
        };

        const PinML otherPins(testPins - evenPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupRtvTaskTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(evenPins , 0.5 , VI.GetForceV     (evenPins ), vTolerance));
        CHECK(checkClose(evenPins , DPS16_VFORCE_RANGE , VI.GetForceVRange(evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 0.02, VI.GetClampImax  (evenPins ), iTolerance));
        CHECK(checkClose(evenPins , DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (evenPins ), iTolerance));
        CHECK(checkClose(otherPins, 1.2 , VI.GetForceV     (otherPins), vTolerance));
        CHECK(checkClose(otherPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(otherPins), vTolerance));
        CHECK(checkClose(otherPins, 0.02, VI.GetClampImax  (otherPins), iTolerance));
        CHECK(checkClose(otherPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (otherPins), iTolerance));
        // test
        setup.Tasks[0].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(evenPins , 0.5 , VI.GetForceV     (evenPins ), vTolerance));
        CHECK(checkClose(evenPins , DPS16_VFORCE_RANGE , VI.GetForceVRange(evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 0.02, VI.GetClampImax  (evenPins ), iTolerance));
        CHECK(checkClose(evenPins , DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (evenPins ), iTolerance));
        CHECK(checkClose(otherPins, 0.7 , VI.GetForceV     (otherPins), vTolerance));
        CHECK(checkClose(otherPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(otherPins), vTolerance));
        CHECK(checkClose(otherPins, 0.02, VI.GetClampImax  (otherPins), iTolerance));
        CHECK(checkClose(otherPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (otherPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_RTV_TASK_TEST

#if TEST_DEVICESETUP_SELECTED_SITE_TEST
TEST(DeviceSetupSelectedSiteTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup1;
    UTL_DeviceSetupStruct setup2;
    uniqueID = 800;

    subTestHeader("DeviceSetup apply task value of active site");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(0.8) ,  true, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(0.8) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
#endif
        };

        setup1 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest1, ARRAYSIZE(aryTest1));
        setup2 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest2, ARRAYSIZE(aryTest2));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupSelectedSiteTest1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.2 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        Sites storedSites = ActiveSites;
        // test
        RunTime.SetActiveSites(SITE_2);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        RunTime.SetActiveSites(SITE_1);
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.2 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        RunTime.SetActiveSites(SITE_2);
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 0.8 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        RunTime.SetActiveSites(storedSites);
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_SELECTED_SITE_TEST

#if TEST_GCOV_IMPROVE_TEST
TEST(GcovImproveTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = 1000;

    subTestHeader("DeviceSetupActionTest with uniqueID 9999");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1",  modeRemote , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(0.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
        };

        setup = BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupActionTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::DUMP);
    }

#if  EANBLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task with disconnected");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(0.7), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        SetupPrecondition(evenPins, VI_GATE_ON, VI_DISCONNECTED, 1.0, 1.5, 0.2 , 0.01);
        SetupPrecondition( oddPins, VI_GATE_ON, VI_TO_DUT      , 1.1, 1.5, 0.02, 0.01);

        // QQQ Actually, next line does not generate erorrs
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("NegativeTest: Invalid variable type detected in SupplyConnect task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pinGroup1", FloatM(1.1), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        //Invalid variable type detected
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("SetVoltage with MinAlloweCurrent task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.1) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "SetVoltage1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.1 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.01 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task with MaxAllowedCurrent task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "ChangeVoltage2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 4.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeVoltage task without MaxAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgEven", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgOdd" , FloatM(0.02), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "ChangeVoltage3");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 4.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.01 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("MaxAllowedCurrent Task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "MaxAllowedCurrent1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("MinAllowedCurrent Task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "MinAllowedCurrent1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance)); 

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MaxAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgEven", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "Clamp1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(evenPins, 0.2 , VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MinAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgEven", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "Clamp2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("DeviceSetup contains ChangeVoltage task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(6.0) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "DeviceSetupUpdateValueOfTaskTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 4.3 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.01, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        // test
        setup.Tasks[0].Value = FloatM(5.6);
        ++setup.Tasks[0].TransactionCount;
        ++setup.GlobalTransactionCount;
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 5.6 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.01, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif

#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("DeviceSetup scalar value in multiple ChangeVoltage tasks");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pgOdd" , FloatM(1.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgOdd" , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pgEven", FloatM(1.4) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgEven", FloatM(1.5) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "DeviceSetupMultipleTasksTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (oddPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(oddPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(oddPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(CheckGateState  (evenPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(evenPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(evenPins, VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(oddPins ,  1.3, VI.GetForceV     (oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  DPS16_VFORCE_RANGE, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(evenPins,  1.4, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  DPS16_ICLAMP_SRC_MIN, VI.GetClampImin(evenPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif

    subTestHeader("DeviceSetup evaluate RTV value only in EXECUTE part2");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgOdd" , modeRemote  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgEven", modeRemote  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupRtvTaskTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.2 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, DPS16_VFORCE_RANGE, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin  (testPins), iTolerance));
        // test
        setup.Tasks[2].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.7 , VI.GetForceV     (testPins), vTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("Non-Scalar value given in each task");
    {
        DSSupplyConnectModeM ConnectModeValue(modeRemote);
        FloatM VForceValue(1.2);
        VForceValue[SITE_1] = 1.1;
        FloatM IClampMax(0.02);
        IClampMax[SITE_1] = 0.025;
        FloatM IClampMin(0.01);
        IClampMin[SITE_1] = 0.015;

        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", ConnectModeValue, false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", VForceValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", IClampMax, false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", IClampMin, false, 1 },
        };

        // Pre-condition
        SetupPrecondition(testPins, false, false, slotIter, 0);

        // Test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAYSIZE(testData1));
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        Sites storedSites = ActiveSites;
        // Verify SITE_1
        RunTime.SetActiveSites(SITE_1);
        CHECK(UT_DEBUG::checkEqual(testPins,      VI_TO_DUT, VI.GetConnectPath(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins,     VI_FORCE_V, VI.GetForceType(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_MODE_REMOTE, VI.GetConnectMode(testPins)));
        CHECK(UT_DEBUG::checkClose(testPins,            1.1, VI.GetForceV(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,          0.025, VI.GetClampImax(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,  DPS16_ICLAMP_SRC_MIN, VI.GetClampImin(testPins), 1e-9));

        // Verify Other Sites
        RunTime.SetActiveSites(storedSites-SITE_1);
        CHECK(UT_DEBUG::checkEqual(testPins,      VI_TO_DUT, VI.GetConnectPath(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins,     VI_FORCE_V, VI.GetForceType(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_MODE_REMOTE, VI.GetConnectMode(testPins)));
        CHECK(UT_DEBUG::checkClose(testPins,            1.2, VI.GetForceV(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,           0.02, VI.GetClampImax(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,  DPS16_ICLAMP_SRC_MIN, VI.GetClampImin(testPins), 1e-9));

        RunTime.SetActiveSites(storedSites);

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("Update the value to invalid value. MinAllowedCurrent task only with Non-Scalar value");
    {
        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(1.0) , false, 1 },
        };

        // Pre-condition
        SetupPrecondition(testPins, VI_GATE_ON, VI_TO_DUT, 1.0, 1.5, 0.2, 0.01);

        // Test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAYSIZE(testData1));
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        setup.Tasks[0].Value = FloatM(1.2V);
        setup.Tasks[0].TransactionCount++;
        setup.GlobalTransactionCount++;
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("no pins given in MinAllowedCurrent task");
    {
        DSSupplyConnectModeM ConnectModeValue(modeRemote);
        FloatM VForceValue(1.2);
        VForceValue[SITE_1] = 1.1;
        FloatM IClampMax(0.02);
        IClampMax[SITE_1] = 0.025;
        FloatM IClampMin(0.01);
        IClampMin[SITE_1] = 0.015;

        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "", ConnectModeValue, false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "", VForceValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "", IClampMax, false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "", IClampMin, false, 1 },
        };

        // Pre-condition
        SetupPrecondition(testPins, false, false, slotIter, 0);

        // Test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAYSIZE(testData1));
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::DUMP);

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

#if ENABLE_CHANGE_VOLTAGE // QQQ This subtest contains errors

    subTestHeader("ChangeVoltage task with partial pins disconnected");
    {
        const double vForce(4.0);
        const double iClampMax(175e-3);
        const double iClampMin(17e-3);

        InputTaskData testData1[] = {
            // task (enum)                                  pins,                  value,          rtv,   tc
            // -----------------------------------,         ------,                ----------- --, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage,      "pinGroup1",            FloatM("4V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pinGroup1",           FloatM("175mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pinGroup1",           FloatM("17mA"), false, 1 },
        };

        UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, testData1, sizeof(testData1)/sizeof(InputTaskData));

        SetupPrecondition(testPins, VI_GATE_ON, VI_TO_DUT, 0.2, 1.8, 0.2, 0.01);
        CHECK(UT_DEBUG::checkEqual(testPins, VI_GATE_ON, VI.GetGateState(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_TO_DUT, VI.GetConnectPath(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_MODE_REMOTE, VI.GetConnectMode(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_FORCE_V, VI.GetForceType(testPins)));
        CHECK(UT_DEBUG::checkClose(testPins, 0.2, VI.GetForceV(testPins), 1e-9));

        // start state transitioning
        UTLGenerateViDeviceSetupEvent(testPins, test1, UTL_DeviceSetupTaskAction::PREP);
        VI.Disconnect(pin2);
        // QQQ Actually, next line generates erorr:
        // Warning: dps1: To execute the ChangeVoltage task, required hardware state must be connected and gate on.
        UTLGenerateViDeviceSetupEvent(testPins, test1, UTL_DeviceSetupTaskAction::EXECUTE);

        // post-conditioning check
        CHECK(UT_DEBUG::checkEqual(testPins, VI_GATE_ON, VI.GetGateState(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_MODE_REMOTE, VI.GetConnectMode(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_FORCE_V, VI.GetForceType(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins-pin2, VI_TO_DUT, VI.GetConnectPath(testPins-pin2)));
        CHECK(UT_DEBUG::checkClose(testPins-pin2, 4, VI.GetForceV(testPins-pin2), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins-pin2, iClampMax, VI.GetClampImax(testPins-pin2), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins, DPS16_ICLAMP_SRC_MIN, VI.GetClampImin(testPins), 1e-9));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
}
#endif //TEST_GCOV_IMPROVE_TEST
