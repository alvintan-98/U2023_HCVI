//-----------------------------------------------------------------------------
// Gx1PpmuDeviceSetupEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "unit_test/LtxUtso.h"
#include "dev/UnisonDriver.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "unit_test/UnitTestDebug.h"
#include "UNO_DeviceSetupEnums.h"

#define SETUP_INFO                           1
#define NEGATIVE_TEST                        1
#define DEVICE_SETUP_ACTION_TEST             1
#define FORCE_V_TEST                         1
#define FORCE_I_TEST                         1
#define UPDATE_VALUE_OF_TASK_TEST            1
#define SCALAR_VALUE_IN_MULTIPLE_TASK_TEST   1
#define NON_SCALAR_TEST                      1
#define RTV_TASK_TEST                        1
#define NON_RTV_TASK_OVERRITE_RTV_TASK_TEST  1
#define SELECTED_SITE_TEST                   1
#define STATE_TRANSITION_TEST                1
#define EXTENDED_VALIDATION_TEST             1
#define FORCE_V_I_FROM_NON_SCALAR_STATE_TEST 1
#define GCOV_IMPROVE_TEST                    1

#define ENABLE_CHANGE_VOLTAGE_CURRENT 0
using namespace UT_DEBUG;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof(_arr[0]))
namespace {
    // ---------------------------------------------------------------------------
    bool DisableModelDriverCalls = false;

    void UTLGenerateViDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("gx1_ppmu");//UTL_GetSelfSufficientPropertyManager ("gx1_ppmu", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                std::cout << "Can't find property manager.\n";
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (VI_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char* pins;
        const BasicVar& value;
        const bool rtvFlag;
        const int tc;
    };

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;

        UTL_DeviceSetupTask task;
        for (int ii = 0; ii < numData; ++ii) {
            task.CxtInfo = "CxtInfo NotDefined";
            task.TaskEnum = data[ii].taskEnum;
            task.Pins = PinML(data[ii].pins);
            task.Value = data[ii].value;
            task.RtvFlag = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;
            
            setup.Tasks.push_back(task);
        }
        return (setup);
    }

    void setupPreCondition(const PinML& pins, const VI_CONNECT_PATH path, const VI_CONNECT_MODE mode, const VI_FORCE_TYPE type, double forceValue) {
        if (VI_DISCONNECTED == path) {
            VI.Disconnect(pins);
        }
        else {
            VI.Connect(pins, VI_TO_DUT, mode);
        }
        
        if (VI_FORCE_V == type) {
            VI.ForceV(pins, forceValue);
        }
        else {
            VI.ForceI(pins, forceValue);
        }
        IMPORT_UT_CONTEXT();
        CHECK_EQUAL(path      , VI.GetConnectPath(pins));
        CHECK_EQUAL(type      , VI.GetForceType  (pins));
        CHECK_EQUAL(mode      , VI.GetConnectMode(pins));
        CHECK_CLOSE(forceValue, VI_FORCE_V == type ? VI.GetForceV(pins) : VI.GetForceI(pins), 1e-9);
    }

    PinML PMUOdPins("PMUOdPins");
    PinML PMUEvPins("PMUEvPins");
    PinML PMUPins("PMUOdPins+PMUEvPins");
    constexpr double FORCEV_RANGE(5.8);
    DSSupplyConnectModeM REMOTE_MODE(DS_SupplyConnectMode::Remote);
    DSSupplyConnectModeM LOCAL_MODE(DS_SupplyConnectMode::Local);

    InputTaskData DefaultConnectMode[] = {
        // task                                          pins,      value,   rtv,  tc
        // ---------------------------------------, ---------, ----------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "AllPins", LOCAL_MODE, false,   1 },
    };

    void setDefaultConnectMode() {
        UTL_DeviceSetupStruct defaultConnectModeSetup(BuildDeviceSetupStruct(10000, UTL_DeviceSetupTaskAction::PREP, 1, DefaultConnectMode, ARRAY_SIZE(DefaultConnectMode)));
        UTLGenerateViDeviceSetupEvent(PinML("AllPins"), defaultConnectModeSetup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PinML("AllPins"), defaultConnectModeSetup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    // DevieSetup implement a internal global connectMode Cache, so the cache have to be preset by execute DeviceSetup to make sure the connectMode cache is what we expect.
    void setDeviceSetupPreCondition(const char *pinName, const DSSupplyConnectModeM mode) {
        InputTaskData testData[] = {
            // task                                            pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , pinName, mode, false,   1 },
        };
        UTL_DeviceSetupStruct testDataSetup = BuildDeviceSetupStruct(10000, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData));
        UTLGenerateViDeviceSetupEvent(PinML(pinName), testDataSetup, UTL_DeviceSetupTaskAction::PREP);

        UTLGenerateViDeviceSetupEvent(PinML(pinName), testDataSetup, UTL_DeviceSetupTaskAction::CLEAR);
    } 

    uint64_t uniqueId(0);
}

#if SETUP_INFO
TEST(SetupInfo)
{
    PrintTestName();
    displayPins("AllPins");
}
#endif // SETUP_INFO

#if NEGATIVE_TEST
TEST(Negative)
{
    PrintTestName();
    uniqueId = 0;

    subTestHeader("Invalid parameter type.");
    InputTaskData test1[] = {
        // task                                          pins,          value,   rtv,  tc
        // ---------------------------------------, -----------, ------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", IntM(0)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", IntM(1)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins", IntM(2)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", IntM(3)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", IntM(3)     , false,   1 },
#if ENABLE_CHANGE_VOLTAGE_CURRENT
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUOdPins", IntM(4)     , false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins", IntM(5)     , false,   1 },
#if ENABLE_CHANGE_VOLTAGE_CURRENT
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUOdPins", IntM(6)     , false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins", IntM(7)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins", IntM(8)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins", IntM(9)     , false,   1 },        
    };

    // Test
    UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::PREP));

    
    subTestHeader("Unsupported task");
    InputTaskData test2[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Voh ,               "PMUOdPins", FloatM(3.9)        , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test2Setup, UTL_DeviceSetupTaskAction::PREP));


    subTestHeader("Unsupported Action");
    // Test
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test2Setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));


    subTestHeader("Odd pins are not allowed to make a remote conenction");
    InputTaskData test3[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", REMOTE_MODE                 , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(3_V)                  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)                , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)                , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test3Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test3, ARRAY_SIZE(test3)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test3Setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("Invalid supply connect mode is detected");
    InputTaskData test4[] = {
        // task                                            pins,                                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", static_cast<DSSupplyConnectModeM>(-1), false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test4Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test4, ARRAY_SIZE(test4)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test4Setup, UTL_DeviceSetupTaskAction::PREP));
#if ENABLE_CHANGE_VOLTAGE_CURRENT
    subTestHeader("ChangeVoltage/Current task must be executed when connected");
    InputTaskData test5[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUOdPins", FloatM(1.3_V)                , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)                , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-75_mA)               , false,   1 },
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUEvPins", FloatM(30_mA)                , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(5.8_V)                , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(0_V)                  , false,   1 },
    };

    // Pre-condition
    VI.Disconnect(PMUOdPins + PMUEvPins);

    // Test
    UTL_DeviceSetupStruct test5Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test5, ARRAY_SIZE(test5)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test5Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test5Setup, UTL_DeviceSetupTaskAction::EXECUTE));

    subTestHeader("ChangeVoltage/Current when current force type is inconsistent");
    InputTaskData test6[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUEvPins", FloatM(1.3_V)                , false,   1 },
    };

    InputTaskData test7[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUOdPins", FloatM(30_mA)                , false,   1 },
    };

    // Pre-condition
    VI.Connect(PMUEvPins + PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(PMUEvPins, 30_mA);
    VI.ForceV(PMUOdPins, 0);

    // Test
    UTL_DeviceSetupStruct test6Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test6, ARRAY_SIZE(test6)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test6Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test6Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTL_DeviceSetupStruct test7Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test7, ARRAY_SIZE(test7)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test7Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test7Setup, UTL_DeviceSetupTaskAction::EXECUTE));

    subTestHeader("ChangeVoltage over the previous force range");
    InputTaskData test8[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUEvPins", FloatM(5.9_V)                , false,   1 },
    };

    // Pre-condition
    VI.Connect(PMUEvPins, VI_TO_DUT, VI_MODE_LOCAL);

    // Test
    UTL_DeviceSetupStruct test8Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test8, ARRAY_SIZE(test8)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test8Setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("ChangeCurrent over the previous force range");
    InputTaskData test9[] = {
        // task                                            pins,                        value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUOdPins", FloatM(3_mA)                 , false,   1 },
    };

    // Pre-condition
    VI.Connect(PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(PMUOdPins, 2_mA, 2_mA);

    // Test
    UTL_DeviceSetupStruct test9Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test9, ARRAY_SIZE(test9)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test9Setup, UTL_DeviceSetupTaskAction::PREP));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test9Setup, UTL_DeviceSetupTaskAction::EXECUTE);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test9Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
    subTestHeader("SetVoltage/Current comes without both MinAllowedCurrent/Voltage and MaxAllowedCurrent/Voltage");
    InputTaskData test10[] = {
        // task                                      pins,        value,   rtv,  tc
        // ---------------------------------, -----------, ------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage, "PMUEvPins", FloatM(3.6_V), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent, "PMUOdPins", FloatM(30_mA), false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test10Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test10, ARRAY_SIZE(test10)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test10Setup, UTL_DeviceSetupTaskAction::PREP));
#if ENABLE_CHANGE_VOLTAGE_CURRENT
    subTestHeader("Execute when the setup is invalid");
    InputTaskData test11[] = {
        // task                                          pins,        value,   rtv,  tc
        // -------------------------------------, -----------, ------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage, "PMUEvPins", FloatM(3.6_V), false,  1 },
        { UTL_DeviceSetupTaskEnum::ChangeVoltage, "PMUOdPins", FloatM(3.9_V), false,  1 }
    };

    // Test
    UTL_DeviceSetupStruct test11Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test11, ARRAY_SIZE(test11)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test11Setup, UTL_DeviceSetupTaskAction::PREP);
    test11Setup.Tasks[0].Value = IntM(3);
    test11Setup.Tasks[0].TransactionCount++;
    test11Setup.Tasks[1].Value = IntM(3);
    test11Setup.Tasks[1].TransactionCount++;
    test11Setup.GlobalTransactionCount++;
    VI.ForceV(PMUEvPins+PMUOdPins, 0);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test11Setup, UTL_DeviceSetupTaskAction::PREP));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test11Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 0, VI.GetForceV(PMUEvPins), 1e-9));

    // Clean up
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test5Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test6Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test7Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test11Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
}
#endif // NEGATIVE

#if DEVICE_SETUP_ACTION_TEST
TEST(ActionTest)
{
    PrintTestName();

    uniqueId = 100;
    double vForce_1_3(1.3);
    double vForce_1_9(1.9);
    double maxIClamp(75e-3);

    InputTaskData test1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE         , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(vForce_1_3) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(maxIClamp)  , false,   1 },
    };
    InputTaskData test2[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(vForce_1_9) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(maxIClamp)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-maxIClamp) , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
    UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test2Setup, UTL_DeviceSetupTaskAction::PREP);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT,    VI.GetConnectPath(PMUOdPins)));
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V,   VI.GetForceType(PMUOdPins)));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, vForce_1_3,   VI.GetForceV(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, maxIClamp,    VI.GetClampImax(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, -maxIClamp,   VI.GetClampImin(PMUOdPins), 1e-9));

    
    // Test
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify    
    CHECK(UT_DEBUG::checkClose(PMUOdPins, vForce_1_9,   VI.GetForceV(PMUOdPins), 1e-9));
    
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, test1Setup, UTL_DeviceSetupTaskAction::DUMP));
    
    // Clean up
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test2Setup, UTL_DeviceSetupTaskAction::CLEAR);

    // Dump UniqueID = 9999
    UTL_DeviceSetupStruct test3Setup(BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test3Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test3Setup, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, test3Setup, UTL_DeviceSetupTaskAction::CLEAR);

}
#endif // DEVICE_SETUP_ACTION_TEST

#if FORCE_V_TEST
TEST(ForceVTest)
{
    PrintTestName();

    uniqueId = 200;
    double vForceTest1(1.5);
    double vForceTest2(1.9);
    double maxIClampTest1(75e-3);
    double maxIClampTest2(15e-3);
    InputTaskData testData1[] = {
        // task                                          pins,                     value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE             , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUEvPins", LOCAL_MODE             , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins", FloatM(vForceTest1)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(maxIClampTest1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-maxIClampTest1), false,   1 },
#if ENABLE_CHANGE_VOLTAGE_CURRENT
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUEvPins", FloatM(vForceTest2)    , false,   1 },
#else
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUEvPins", FloatM(vForceTest2)    , false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUEvPins", FloatM(vForceTest2)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUEvPins", FloatM(maxIClampTest2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUEvPins", FloatM(-maxIClampTest2), false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins+PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT,       VI.GetConnectPath(PMUOdPins)));
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V,      VI.GetForceType(PMUOdPins)));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, vForceTest1,     VI.GetForceV(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, FORCEV_RANGE,    VI.GetForceVRange(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, maxIClampTest1,  VI.GetClampImax(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, -maxIClampTest1, VI.GetClampImin(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V,      VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, vForceTest2,     VI.GetForceV(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, FORCEV_RANGE,    VI.GetForceVRange(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, maxIClampTest2,  VI.GetClampImax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, -maxIClampTest2, VI.GetClampImin(PMUEvPins), 1e-9));

    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // FORCE_V_TEST

#if FORCE_I_TEST
TEST(ForceITest)
{
    PrintTestName();

    uniqueId = 300;
    double iForceTest1(300e-6);
    double iRangeTest1(2e-3);
    double iForceTest2(190e-6);
    double iRangeTest2(200e-6);
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins", FloatM(iForceTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins", FloatM(iForceTest1), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins", FloatM(5.8_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins", FloatM(-1_V)        , false,   1 },
#if ENABLE_CHANGE_VOLTAGE_CURRENT
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUEvPins", FloatM(iForceTest2), false,   1 },
#else
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", FloatM(iForceTest2), false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUEvPins", FloatM(iForceTest2), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(5.8_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(-1_V)        , false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins+PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

    // Test
    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT,    VI.GetConnectPath(PMUOdPins)));
    CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I,   VI.GetForceType(PMUOdPins)));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, iForceTest1,  VI.GetForceI(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUOdPins, iRangeTest1,  VI.GetForceIRange(PMUOdPins), 1e-9));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,   VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iForceTest2,  VI.GetForceI(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iRangeTest2,  VI.GetForceIRange(PMUEvPins), 1e-9));

    UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // FORCE_I_TEST

#if UPDATE_VALUE_OF_TASK_TEST
TEST(UpdateValueOfTaskTest)
{
    PrintTestName();

    uniqueId = 400;
    double vForce_1_6(1.6);
    double vForce_1_3(1.3);
    InputTaskData supplyConnectMode[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUEvPins", REMOTE_MODE        , false,   1 },
    };
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUEvPins", FloatM(vForce_1_6) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUEvPins", FloatM(3.9)        , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUEvPins", FloatM(75_mA)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUEvPins", FloatM(-75_mA)      , false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct supplyConnectModeSetup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, supplyConnectMode, ARRAY_SIZE(supplyConnectMode)));
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, supplyConnectModeSetup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,      VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V,     VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, vForce_1_6,     VI.GetForceV(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, FORCEV_RANGE,   VI.GetForceVRange(PMUEvPins), 1e-9));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(vForce_1_3);
    testData1Setup.Tasks[0].TransactionCount++;
    testData1Setup.GlobalTransactionCount++;
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,      VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V,     VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, vForce_1_3,     VI.GetForceV(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, FORCEV_RANGE,   VI.GetForceVRange(PMUEvPins), 1e-9));


    UTLGenerateViDeviceSetupEvent(PMUEvPins, supplyConnectModeSetup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // UPDATE_VALUE_OF_TASK_TEST

#if SCALAR_VALUE_IN_MULTIPLE_TASK_TEST
TEST(ScalarValueInMultipleTaskTest)
{
    PrintTestName();

    uniqueId = 500;
    double iForce_30mA(30e-3);
    double iRange_50mA(50e-3);
    double vClampMax(3.6);
    double vClampMin(0);

    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUEvPins", REMOTE_MODE        , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P000+P002", FloatM(iForce_30mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P004+P006", FloatM(iForce_30mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P008+P010", FloatM(iForce_30mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P012+P014", FloatM(iForce_30mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "P000+P002", FloatM(iRange_50mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "P004+P006", FloatM(iRange_50mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "P008+P010", FloatM(iRange_50mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "P012+P014", FloatM(iRange_50mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P000+P002", FloatM(vClampMax)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P004+P006", FloatM(vClampMax)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P008+P010", FloatM(vClampMax)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P012+P014", FloatM(vClampMax)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P000+P002", FloatM(vClampMin)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P004+P006", FloatM(vClampMin)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P008+P010", FloatM(vClampMin)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P012+P014", FloatM(vClampMin)  , false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,      VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,     VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iForce_30mA,    VI.GetForceI(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iRange_50mA,    VI.GetForceIRange(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, vClampMax,      VI.GetClampVmax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, vClampMin,      VI.GetClampVmin(PMUEvPins), 1e-9));

    // Clean up
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //SCALAR_VALUE_IN_MULTIPLE_TASK_TEST

#if NON_SCALAR_TEST
TEST(NonScalarTest)
{
    PrintTestName();

    uniqueId = 600;
    double iForce_P000_P002(190e-6);
    double iForce_P004_P006(260e-6);
    double iForce_P008_P010(3e-3);
    double iForce_P012_P014(30e-3);
    double vClampMax_P000_P002(3.6);
    double vClampMax_P004_P006(2.6);
    double vClampMax_P008_P010(1.6);
    double vClampMax_P012_P014(0.9);
    double vClampMin_P000_P002(-1);
    double vClampMin_P004_P006(-0.6);
    double vClampMin_P008_P010(-0.3);
    double vClampMin_P012_P014(0);

    InputTaskData testData1[] = {
        // task                                          pins,                         value,   rtv,  tc
        // ---------------------------------------, -----------, ---------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "P000+P002", REMOTE_MODE                , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "P004+P006", LOCAL_MODE                 , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "P008+P010", REMOTE_MODE                , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "P012+P014", LOCAL_MODE                 , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P000+P002", FloatM(iForce_P000_P002)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P004+P006", FloatM(iForce_P004_P006)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P008+P010", FloatM(iForce_P008_P010)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P012+P014", FloatM(iForce_P012_P014)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P000+P002", FloatM(vClampMax_P000_P002), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P004+P006", FloatM(vClampMax_P004_P006), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P008+P010", FloatM(vClampMax_P008_P010), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "P012+P014", FloatM(vClampMax_P012_P014), false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P000+P002", FloatM(vClampMin_P000_P002), false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P004+P006", FloatM(vClampMin_P004_P006), false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P008+P010", FloatM(vClampMin_P008_P010), false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "P012+P014", FloatM(vClampMin_P012_P014), false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PinML("P000+P002"), VI_MODE_REMOTE,      VI.GetConnectMode(PinML("P000+P002"))));
    CHECK(UT_DEBUG::checkEqual(PinML("P004+P006"), VI_MODE_LOCAL ,      VI.GetConnectMode(PinML("P004+P006"))));
    CHECK(UT_DEBUG::checkEqual(PinML("P008+P010"), VI_MODE_REMOTE,      VI.GetConnectMode(PinML("P008+P010"))));
    CHECK(UT_DEBUG::checkEqual(PinML("P012+P014"), VI_MODE_LOCAL ,      VI.GetConnectMode(PinML("P012+P014"))));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins,   VI_TO_DUT,           VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins,   VI_FORCE_I,          VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002"), iForce_P000_P002,    VI.GetForceI(PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P004+P006"), iForce_P004_P006,    VI.GetForceI(PinML("P004+P006")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P008+P010"), iForce_P008_P010,    VI.GetForceI(PinML("P008+P010")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P012+P014"), iForce_P012_P014,    VI.GetForceI(PinML("P012+P014")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002"), vClampMax_P000_P002, VI.GetClampVmax(PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P004+P006"), vClampMax_P004_P006, VI.GetClampVmax(PinML("P004+P006")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P008+P010"), vClampMax_P008_P010, VI.GetClampVmax(PinML("P008+P010")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P012+P014"), vClampMax_P012_P014, VI.GetClampVmax(PinML("P012+P014")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002"), vClampMin_P000_P002, VI.GetClampVmin(PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P004+P006"), vClampMin_P004_P006, VI.GetClampVmin(PinML("P004+P006")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P008+P010"), vClampMin_P008_P010, VI.GetClampVmin(PinML("P008+P010")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P012+P014"), vClampMin_P012_P014, VI.GetClampVmin(PinML("P012+P014")), 1e-9));

    // Clean up
    UTL_DeviceSetupStruct defaultConnectModeSetup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, DefaultConnectMode, ARRAY_SIZE(DefaultConnectMode)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // NON_SCALAR_TEST

#if RTV_TASK_TEST
TEST(RtvTaskTest)
{
    PrintTestName();

    uniqueId = 700;
    double iForceTest1(30e-3);
    double iForceTest2(1.3e-3);
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", FloatM(iForceTest1), true ,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(3.9_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(0_V)         , false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,     VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,    VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iForceTest1,   VI.GetForceI(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 50e-3,         VI.GetForceIRange(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 3.9,           VI.GetClampVmax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 0,             VI.GetClampVmin(PMUEvPins), 1e-9));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(iForceTest2);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,     VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,    VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, iForceTest2,   VI.GetForceI(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 50e-3,         VI.GetForceIRange(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 3.9,           VI.GetClampVmax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 0,             VI.GetClampVmin(PMUEvPins), 1e-9));
    
    // Clean up
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // RTV_TASK_TEST

#if NON_RTV_TASK_OVERRITE_RTV_TASK_TEST
TEST(NonRtvTaskOverwriteRtvTaskTest)
{
    PrintTestName();

    uniqueId = 800;
    double iForceTest1(30e-3);
    double iForceTest2(1.3e-3);
    double iForceTest1Rtv(33e-3);
    InputTaskData testData1[] = {
        // task                                          pins,                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", FloatM(iForceTest1), true ,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(3.9_V)       , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(0_V)         , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "P000+P002", FloatM(iForceTest2), false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,     VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,    VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 3.9,           VI.GetClampVmax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 0,             VI.GetClampVmin(PMUEvPins), 1e-9));

    CHECK(UT_DEBUG::checkClose(PMUEvPins-PinML("P000+P002"), iForceTest1, VI.GetForceI(PMUEvPins-PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins-PinML("P000+P002"), 50e-3      , VI.GetForceIRange(PMUEvPins-PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002")          , iForceTest2, VI.GetForceI(PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002")          , 0.05       , VI.GetForceIRange(PinML("P000+P002")), 1e-9));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(iForceTest1Rtv);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,     VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I,    VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 3.9,           VI.GetClampVmax(PMUEvPins), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 0,             VI.GetClampVmin(PMUEvPins), 1e-9));

    CHECK(UT_DEBUG::checkClose(PMUEvPins-PinML("P000+P002"), iForceTest1Rtv, VI.GetForceI(PMUEvPins-PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PMUEvPins-PinML("P000+P002"), 50e-3         , VI.GetForceIRange(PMUEvPins-PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002")          , iForceTest2   , VI.GetForceI(PinML("P000+P002")), 1e-9));
    CHECK(UT_DEBUG::checkClose(PinML("P000+P002")          , 0.05          , VI.GetForceIRange(PinML("P000+P002")), 1e-9));

    // Clean up
    UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // NON_RTV_TASK_OVERRITE_RTV_TASK_TEST

#if SELECTED_SITE_TEST
TEST(SelectedSiteTest)
{
    PrintTestName();
    
    uniqueId = 900;

    InputTaskData testData1[] = {
        // task (enum)                            ,        pins,        value,   rtv, tc
        // ---------------------------------------, -----------, ------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUEvPins", FloatM(1.2_V), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUEvPins", FloatM(75_mA), false, 1 },
    };

    InputTaskData testData2[] = {
        // task (enum)                            ,        pins,        value,   rtv, tc
        // ---------------------------------------, -----------, ------------, -----, --
        { UTL_DeviceSetupTaskEnum::RemoveSupply      , "PMUEvPins", UTL_VOID    , false, 1 },
    };

    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));

    // pre-condition
    setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

    // test
    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

    // verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL,  VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,      VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V,     VI.GetForceType(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 1.2,            VI.GetForceV(PMUEvPins), 1e-9));

    // test
    Sites storedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_2);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

    // verify
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL  ,  VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_DISCONNECTED,  VI.GetConnectPath(PMUEvPins)));

    RunTime.SetActiveSites(SITE_1);
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
    CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT,     VI.GetConnectPath(PMUEvPins)));
    CHECK(UT_DEBUG::checkClose(PMUEvPins, 1.2,           VI.GetForceV(PMUEvPins), 1e-9));

    RunTime.SetActiveSites(storedSites);


    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(PMUEvPins, setup2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // DUTSETUP_SELECTED_SITE_TEST

#if STATE_TRANSITION_TEST
TEST(StateTransitionTest)
{
    PrintTestName();

    uniqueId = 1000;

    subTestHeader("State transition from state#5 to state#7");
    {
        InputTaskData testData1[] = {
            // task                                             pins,          value,   rtv,  tc
            // ---------------------------------------, ------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 1.6          , VI.GetForceV(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 5.8          , VI.GetForceVRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 75e-3        , VI.GetClampImax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, -75e-3       , VI.GetClampImin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#6 to state#7");
    {
        InputTaskData testData1[] = {
            // task                                                            pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 1.6          , VI.GetForceV(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 5.8          , VI.GetForceVRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 75e-3        , VI.GetClampImax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, -75e-3       , VI.GetClampImin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#8 to state#7");
    {
        InputTaskData testData1[] = {
            // task                                                            pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 1.6          , VI.GetForceV(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 5.8          , VI.GetForceVRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 75e-3        , VI.GetClampImax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, -75e-3       , VI.GetClampImin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#5 to state#8");
    {
        InputTaskData testData1[] = {
            // task                                             pins,          value,   rtv,  tc
            // ---------------------------------------, ------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins", FloatM(300_uA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins", FloatM(0_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 300e-6       , VI.GetForceI(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 2e-3         , VI.GetForceIRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 3            , VI.GetClampVmax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0            , VI.GetClampVmin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#6 to state#8");
    {
        InputTaskData testData1[] = {
            // task                                             pins,          value,   rtv,  tc
            // ---------------------------------------, ------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins", FloatM(300_uA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins", FloatM(0_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 300e-6       , VI.GetForceI(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 2e-3         , VI.GetForceIRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 3            , VI.GetClampVmax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0            , VI.GetClampVmin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#7 to state#8");
    {
        InputTaskData testData1[] = {
            // task                                            pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins", FloatM(300_uA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins", FloatM(0_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I   , VI.GetForceType(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 300e-6       , VI.GetForceI(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 2e-3         , VI.GetForceIRange(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 3            , VI.GetClampVmax(PMUOdPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0            , VI.GetClampVmin(PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif // STATE_TRANSITION_TEST

#if EXTENDED_VALIDATION_TEST
TEST(ExtendedValidationTest)
{
    PrintTestName();

    uniqueId = 1100;

    InputTaskData testData1[] = {
        // task                                           pins,          value,   rtv,  tc
        // --------------------------------------, -----------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "PMUEvPins", FloatM(75_mA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "PMUEvPins", FloatM(-75_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "PMUOdPins", FloatM(3_V)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, "PMUOdPins", FloatM(0_V)    , false,   1 },
    };

    // Pre-condition
    setupPreCondition(PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);
    setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

    // Test
    UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(false);
    EV_CURTP->SetExtendedValidationMode(false);

    UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // EXTENDED_VALIDATION_TEST

#if FORCE_V_I_FROM_NON_SCALAR_STATE_TEST
TEST(ForceVIFromNonScalarStateTest)
{
    PrintTestName();

    uniqueId = 1000;

    subTestHeader("State transition for SetVoltage");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUOdPins+PMUEvPins", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUOdPins+PMUEvPins", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins+PMUEvPins", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins+PMUEvPins", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins+PMUEvPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_TO_DUT     , VI.GetConnectPath(PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_FORCE_V    , VI.GetForceType  (PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_MODE_LOCAL , VI.GetConnectMode(PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 1.6           , VI.GetForceV     (PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 5.8           , VI.GetForceVRange(PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 75e-3         , VI.GetClampImax  (PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, -75e-3        , VI.GetClampImin  (PMUOdPins+PMUEvPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#if ENABLE_CHANGE_VOLTAGE_CURRENT
    subTestHeader("State transition for ChangeVoltage");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUOdPins+PMUEvPins", FloatM(1.6)   , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE));

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT      , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V     , VI.GetForceType  (PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE , VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_DISCONNECTED, VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I     , VI.GetForceType  (PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_VM     , VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 0              , VI.GetForceV     (PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0              , VI.GetForceI     (PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("State transition for SetCurrent");
    {
        InputTaskData testData1[] = {
            // task                                                      pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUOdPins+PMUEvPins", FloatM(300_uA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUOdPins+PMUEvPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUOdPins+PMUEvPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUOdPins+PMUEvPins", FloatM(0_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUOdPins+PMUEvPins", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_TO_DUT    , VI.GetConnectPath(PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_FORCE_I   , VI.GetForceType  (PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins+PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUOdPins+PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 300e-6       , VI.GetForceI     (PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 2e-3         , VI.GetForceIRange(PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 3            , VI.GetClampVmax  (PMUOdPins+PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins+PMUEvPins, 0            , VI.GetClampVmin  (PMUOdPins+PMUEvPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#if ENABLE_CHANGE_VOLTAGE_CURRENT
    subTestHeader("State transition for ChangeCurrent");
    {
        InputTaskData testData1[] = {
            // task                                                      pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PMUOdPins+PMUEvPins", FloatM(200_uA) , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE));

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT      , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_DISCONNECTED, VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I     , VI.GetForceType  (PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_V     , VI.GetForceType  (PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE , VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_VM     , VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 0              , VI.GetForceI     (PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0              , VI.GetForceV     (PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
}
#endif // FORCE_V_I_FROM_NON_SCALAR_STATE_TEST

#if GCOV_IMPROVE_TEST
TEST(GcovImproveTest)
{
    PrintTestName();

    uniqueId = 1100;

    subTestHeader("Data has different Serializer subset: Preset different forceType on MaxAllowedVoltage task pins");
    {
        InputTaskData testData1[] = {
            // task                                                      pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "PMUOdPins", FloatM(1.6_V) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)                , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUOdPins", FloatM(75_mA)                , false,   1 },
        };

        InputTaskData testData2[] = {
            // task                                                      pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "PMUOdPins+PMUEvPins", FloatM(5.8_V) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUEvPins", FloatM(2_mA)   , false,   1 },
        };

        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        // Do Prepare first for both testData1 and testData2
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTL_DeviceSetupStruct testData2Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2));
        UTLGenerateViDeviceSetupEvent(PMUPins, testData2Setup, UTL_DeviceSetupTaskAction::PREP);

        // Do Execute for testData1
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Do Execute for testData2, it would raise error when doing executing because MaxAllowedVoltage can not set when the force type of PMUOdPins is ForceV
        //QQQ do not rise error
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("Data has different Serializer subset: Preset different connectMode on SetCurrent task pins");
    {
        InputTaskData testData1[] = {
            // task                                            pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", FloatM(300_uA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUEvPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(0_V)    , false,   1 },
        };

        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);
        setupPreCondition(PinML("P002"), VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT    , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I   , VI.GetForceType(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 300e-6       , VI.GetForceI(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 2e-3         , VI.GetForceIRange(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 3            , VI.GetClampVmax(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 0            , VI.GetClampVmin(PMUEvPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("Data has different Serializer subset: Preset different connectMode on SetVoltage task pins");
    {
        InputTaskData testData1[] = {
            // task                                            pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PMUEvPins", FloatM(1.6_V), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PMUEvPins", FloatM(1.6_V), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PMUEvPins", FloatM(300_uA), false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUEvPins", FloatM(-300_uA), false,   1 },
        };

        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);
        setupPreCondition(PinML("P002"), VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT    , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V   , VI.GetForceType(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,          1.6_V, VI.GetForceV(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,          5.8_V, VI.GetForceVRange(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,         300_uA, VI.GetClampImax(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,        -300_uA, VI.GetClampImin(PMUEvPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("Data has same Serializer subset but different dataset: Use different connectMode from preset on SetCurrent task pins");
    {
        InputTaskData testData1[] = {
            // task                                            pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "P002"     , LOCAL_MODE   , true,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", FloatM(300_uA) , true,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PMUEvPins", FloatM(2_mA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", FloatM(3_V)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", FloatM(0_V)    , false,   1 },
        };

        UTL_DeviceSetupStruct defaultConnectModeSetup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, DefaultConnectMode, ARRAY_SIZE(DefaultConnectMode)));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::CLEAR);
        setDeviceSetupPreCondition("PMUEvPins", REMOTE_MODE);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);

        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT    , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_I   , VI.GetForceType(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins-PinML("P002") , VI_MODE_REMOTE, VI.GetConnectMode(PMUEvPins-PinML("P002"))));
        CHECK(UT_DEBUG::checkEqual(PinML("P002")           , VI_MODE_LOCAL, VI.GetConnectMode(PinML("P002"))));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 300e-6       , VI.GetForceI(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 2e-3         , VI.GetForceIRange(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 3            , VI.GetClampVmax(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 0            , VI.GetClampVmin(PMUEvPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        setDefaultConnectMode();
    }
#if ENABLE_CHANGE_VOLTAGE_CURRENT
    subTestHeader("multiple ChangeCurrent tasks within a DeviceSetup");
    {
        // Improve GCOV for multiple ChangeCurrent tasks within a DeviceSetup
        InputTaskData testData1[] = {
            // task                                          pins,                 value,   rtv,  tc
            // ---------------------------------------, -----------, -------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent, "PMUOdPins", FloatM(100_uA), false,   1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent, "PMUEvPins", FloatM(100_uA), false,   1 },
        };

        // Pre-condition
        setupPreCondition(PMUEvPins+PMUOdPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTLGenerateViDeviceSetupEvent(PMUEvPins+PMUOdPins, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins+PMUOdPins, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUPins,  VI_TO_DUT,  VI.GetConnectPath(PMUPins)));
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_FORCE_I,  VI.GetForceType(PMUPins)));
        CHECK(UT_DEBUG::checkClose(PMUPins,      100_uA,  VI.GetForceI(PMUPins), 1e-9));

        UTLGenerateViDeviceSetupEvent(PMUOdPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeVoltage with MinAllowedCurrent only");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PMUOdPins+PMUEvPins", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PMUOdPins+PMUEvPins", FloatM(25_uA) , false,   1 },
        };

        setupPreCondition(PMUOdPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        // PMUOdPins would set failed. Warning: GX: To execute the ChangeVoltage task, the previous hardware state must be connected.
        NEGATIVE(UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE));

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_TO_DUT      , VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_FORCE_V     , VI.GetForceType  (PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE , VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_DISCONNECTED, VI.GetConnectPath(PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_FORCE_I     , VI.GetForceType  (PMUOdPins)));
        CHECK(UT_DEBUG::checkEqual(PMUOdPins, VI_MODE_VM     , VI.GetConnectMode(PMUOdPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins, 0              , VI.GetForceV     (PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUOdPins, 0              , VI.GetForceI     (PMUOdPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeCurrent with MinAllowedVoltage only");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent    , "PMUOdPins+PMUEvPins", FloatM(200_uA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, "PMUOdPins+PMUEvPins", FloatM(-1_V) , false,   1 },
        };

        setupPreCondition(PMUPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_TO_DUT      , VI.GetConnectPath(PMUPins)));
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_FORCE_I     , VI.GetForceType  (PMUPins)));
        CHECK(UT_DEBUG::checkClose(PMUPins, 200_uA          , VI.GetForceI     (PMUPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeCurrent with parts of pins given in MaxExpectedCurrent task");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent    , "PMUOdPins+PMUEvPins", FloatM(200_uA)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,          "PMUOdPins", FloatM(500_uA)   , false,   1 },        
        };

        setupPreCondition(PMUPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_TO_DUT      , VI.GetConnectPath(PMUPins)));
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_FORCE_I     , VI.GetForceType  (PMUPins)));
        CHECK(UT_DEBUG::checkClose(PMUPins, 200_uA          , VI.GetForceI     (PMUPins), 1e-9));

        // Update ChangeCurrent value
        testData1Setup.Tasks[0].Value = FloatM(190e-6);
        testData1Setup.Tasks[0].TransactionCount++;
        testData1Setup.GlobalTransactionCount++;

        // Test
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkClose(PMUPins, 190_uA          , VI.GetForceI     (PMUPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeVoltage with parts of pins given in MaxExpectedVoltage task");
    {
        InputTaskData testData1[] = {
            // task                                                     pins,          value,   rtv,  tc
            // ---------------------------------------, --------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage    , "PMUOdPins+PMUEvPins", FloatM(1.6_V)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,          "PMUOdPins", FloatM(1.6_V)   , false,   1 },        
        };

        setupPreCondition(PMUPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(PMUPins,  VI_TO_DUT, VI.GetConnectPath(PMUPins)));
        CHECK(UT_DEBUG::checkEqual(PMUPins, VI_FORCE_V, VI.GetForceType  (PMUPins)));
        CHECK(UT_DEBUG::checkClose(PMUPins,       1.6_V, VI.GetForceV     (PMUPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUPins,       5.8_V, VI.GetForceVRange(PMUPins), 1e-9));

        // Update ChangeVoltage value
        testData1Setup.Tasks[0].Value = FloatM(1.3_V);
        testData1Setup.Tasks[0].TransactionCount++;
        testData1Setup.GlobalTransactionCount++;

        // Test
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkClose(PMUPins,       1.3_V, VI.GetForceV     (PMUPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUPins,       5.8_V, VI.GetForceVRange(PMUPins), 1e-9));
        
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("Non-Scalar value given in each task");
    {
        DSSupplyConnectModeM ConnectModeValue(REMOTE_MODE);
        ConnectModeValue[SITE_1] = DS_SupplyConnectMode::Local;
        FloatM IForceValue(190e-6);
        IForceValue[SITE_1] = 260e-6;
        FloatM vClampMax(3.6);
        vClampMax[SITE_1] = 2.6;
        FloatM vClampMin(-1);
        vClampMin[SITE_1] = -0.6;

        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PMUEvPins", ConnectModeValue, false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PMUEvPins", IForceValue     , true,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PMUEvPins", vClampMax       , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PMUEvPins", vClampMin       , false,   1 },
        };

        // Pre-condition
        setupPreCondition(PMUEvPins, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        Sites storedSites = ActiveSites;
        // Verify SITE_1
        RunTime.SetActiveSites(SITE_1);
        CHECK(UT_DEBUG::checkEqual(PMUEvPins,     VI_TO_DUT, VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins,    VI_FORCE_I, VI.GetForceType(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_LOCAL, VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,        260e-6, VI.GetForceI(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,           2.6, VI.GetClampVmax(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,          -0.6, VI.GetClampVmin(PMUEvPins), 1e-9));

        // Verify Other Sites
        RunTime.SetActiveSites(storedSites-SITE_1);
        CHECK(UT_DEBUG::checkEqual(PMUEvPins,      VI_TO_DUT, VI.GetConnectPath(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins,     VI_FORCE_I, VI.GetForceType(PMUEvPins)));
        CHECK(UT_DEBUG::checkEqual(PMUEvPins, VI_MODE_REMOTE, VI.GetConnectMode(PMUEvPins)));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,         190e-6, VI.GetForceI(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,            3.6, VI.GetClampVmax(PMUEvPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(PMUEvPins,             -1, VI.GetClampVmin(PMUEvPins), 1e-9));

        RunTime.SetActiveSites(storedSites);

        // Update SetCurrent value
        testData1Setup.Tasks[1].Value = FloatM(190e-6);
        testData1Setup.Tasks[1].TransactionCount++;
        testData1Setup.GlobalTransactionCount++;

        // Test
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkClose(PMUEvPins,         190e-6, VI.GetForceI(PMUEvPins), 1e-9));

        // Clean up
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        setDefaultConnectMode();
    }

    subTestHeader("Do SupplyConnectMode tasks multiple times with the same unique ID");
    {
        // Improve GCOV for multiple SupplyConnectMode tasks within a DeviceSetup
        InputTaskData testData1[] = {
            // task                                          pins,          value,   rtv,  tc
            // ---------------------------------------, -----------, ------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "PMUEvPins", LOCAL_MODE, false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,"PMUEvPins", FloatM(75_mA), false,   1 },
        };

        // Pre-condition
        setupPreCondition(PMUEvPins, VI_TO_DUT, VI_MODE_REMOTE, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // update value and TC
        testData1Setup.Tasks[0].Value = REMOTE_MODE;
        testData1Setup.Tasks[0].TransactionCount++;
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP); // should not change anything because Global TC not getting updated
        testData1Setup.GlobalTransactionCount++;

        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUEvPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(PMUOdPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        setDefaultConnectMode();
    }

    subTestHeader("Test MaxAllowedVoltage task only");
    {
        InputTaskData testData1[] = {
            // task                                                      pins,          value,   rtv,  tc
            // ---------------------------------------, ---------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "PMUOdPins+PMUEvPins", FloatM(5.8_V) , false,   1 },
        };

        setupPreCondition(PMUPins, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkClose(PMUPins,           5.8, VI.GetClampVmax(PMUPins), 1e-9));

        // Update MaxAllowedVoltage value
        testData1Setup.Tasks[0].Value = FloatM(3.4_V);
        testData1Setup.Tasks[0].TransactionCount++;
        testData1Setup.GlobalTransactionCount++;

        // Test
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkClose(PMUPins,           3.4, VI.GetClampVmax(PMUPins), 1e-9));

        UTLGenerateViDeviceSetupEvent(PMUPins, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif // GCOV_IMPROVE_TEST
