/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "UNO_DeviceSetupEnums.h"
#include "unit_test/UnitTestDebug.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "VIS16.h"

using namespace LTXC;
using namespace UT_DEBUG;

#define ENABLE_CHANGE_VOLTAGE 0
#define ENABLE_CHANGE_CURRENT 0

#define SETUP_INFO                          1
#define NEGATIVE_TEST                       1
#define DEVICE_SETUP_ACTION_TEST            1
#define FORCE_V_TEST                        1
#define FORCE_I_TEST                        1
#define UPDATE_VALUE_OF_TASK_TEST           1
#define RTV_TASK_TEST                       1
#define SELECTED_SITE_TEST                  1
#define SETVOLTAGE_TRANSITION_TEST          1
#define SETCURRENT_TRANSITION_TEST          1
#define EXTENDED_VALIDATION_TEST            1
#define GCOV_IMPROVE_TEST                   1
#define DEVICE_SETUP_ICLAMP_TEST            1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof(_arr[0]))
namespace {
    uint64_t uniqueId(0);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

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
            //PMan = dvrMgr->GetPropertyManager("hdvi");
            if (PMan == NULL) {
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan->WriteProperty (VI_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    // ---------------------------------------------------------------------------

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char *pins;
        UTL::BasicVar value;
        const bool rtvFlag;
        const int tc;
    };

    // ---------------------------------------------------------------------------

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;
        for (int ii = 0; ii < numData; ++ii) {
            UTL_DeviceSetupTask task;
            task.TaskEnum = data[ii].taskEnum;
            task.Pins = PinML(data[ii].pins);
            task.Value = data[ii].value;
            task.RtvFlag = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;
            task.CxtInfo = "CxtInfo NotDefined";

            setup.Tasks.push_back(task);
        }
        return (setup);
    }

    PinML pg1("pinGroup1");
    PinML pgEven1("pinGroupEven1");
    PinML pgOdd1("pinGroupOdd1");

    DSSupplyConnectModeM REMOTE_MODE(DS_SupplyConnectMode::Remote);
    DSSupplyConnectModeM LOCAL_MODE(DS_SupplyConnectMode::Local);

    // assume all test pins using in this test would be pinGroup1, need ApplyXXX task here to make sure connect mode do apply.
    InputTaskData DefaultConnectMode[] = {
        // task                                          pins,      value,   rtv,  tc
        // ---------------------------------------, ---------, ----------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroup1", LOCAL_MODE, false,   1 },
    };

    void setDefaultConnectMode() {
        UTL_DeviceSetupStruct defaultConnectModeSetup(BuildDeviceSetupStruct(10000, UTL_DeviceSetupTaskAction::PREP, 1, DefaultConnectMode, ARRAY_SIZE(DefaultConnectMode)));
        UTLGenerateViDeviceSetupEvent(pg1, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(pg1, defaultConnectModeSetup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}

#if SETUP_INFO
TEST(SetupInfo)
{
    PrintTestName();
    displayPins("pinGroup1");
}
#endif // SETUP_INFO

#if NEGATIVE_TEST
TEST(Negative)
{
    PrintTestName();
    uniqueId = 0;

    subTestHeader("Invalid parameter type.");
    InputTaskData test1[] = {
        // task                                               pins,    value,   rtv,  tc
        // ---------------------------------------,    -----------, --------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroup1", IntM(0) , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "pinGroup1", IntM(1) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", IntM(2) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", IntM(3) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", IntM(3) , false,   1 },
#if ENABLE_CHANGE_VOLTAGE
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroup1", IntM(4) , false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "pinGroup1", IntM(5) , false,   1 },
#if ENABLE_CHANGE_CURRENT
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroup1", IntM(6) , false,   1 },
#endif
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroup1", IntM(7) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroup1", IntM(8) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroup1", IntM(9) , false,   1 },        
    };

    // Test
    UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::PREP));


    subTestHeader("Unsupported task");
    InputTaskData test2[] = {
        // task                            pins,             value,   rtv,  tc
        // -------------------------, -----------, ---------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Voh ,  "pinGroup1", FloatM(3.9) , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test2Setup, UTL_DeviceSetupTaskAction::PREP));


    subTestHeader("Unsupported Action");
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test2Setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));


    subTestHeader("Invalid supply connect mode is detected");
    InputTaskData test3[] = {
        // task                                            pins,                                 value,   rtv,  tc
        // ---------------------------------------, -----------, -------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroup1", static_cast<DSSupplyConnectModeM>(-1), false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test3Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test3, ARRAY_SIZE(test3)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test3Setup, UTL_DeviceSetupTaskAction::PREP));

#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task must be executed when gate on");

    InputTaskData test5[] = {
        // task                                            pins,             value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroup1", FloatM(3.2_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(15_uA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-20_uA) , false,   1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);

    // Test
    UTL_DeviceSetupStruct test5Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test5, ARRAY_SIZE(test5)));
    UTLGenerateViDeviceSetupEvent(pg1, test5Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test5Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("ChangeCurrent task must be executed when gate on");
    InputTaskData test6[] = {
        // task                                            pins,             value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroup1", FloatM(300_uA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroup1", FloatM(5.8_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroup1", FloatM(-5.8_V) , false,   1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);

    // Test
    UTL_DeviceSetupStruct test6Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test6, ARRAY_SIZE(test6)));
    UTLGenerateViDeviceSetupEvent(pg1, test6Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test6Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task must be executed when connected");
    InputTaskData test7[] = {
        // task                                            pins,             value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroup1", FloatM(3.2_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(15_uA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-20_uA) , false,   1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);

    // Test
    UTL_DeviceSetupStruct test7Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test7, ARRAY_SIZE(test7)));
    UTLGenerateViDeviceSetupEvent(pg1, test7Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test7Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("ChangeCurrent task must be executed when connected");
    InputTaskData test8[] = {
        // task                                            pins,             value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroup1", FloatM(300_uA)  , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroup1", FloatM(5.8_V)  , false,  1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroup1", FloatM(-5.8_V) , false,  1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);

    // Test
    UTL_DeviceSetupStruct test8Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test8, ARRAY_SIZE(test8)));
    UTLGenerateViDeviceSetupEvent(pg1, test8Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test8Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage is not allowed when the force type is inconsistent");
    InputTaskData test9[] = {
        // task                                            pins,            value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroup1", FloatM(2.3_V) , false,  1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(pg1, 30_mA);

    // Test
    UTL_DeviceSetupStruct test9Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test9, ARRAY_SIZE(test9)));
    UTLGenerateViDeviceSetupEvent(pg1, test9Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test9Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("ChangeCurrent is not allowed when the force type is inconsistent");
    InputTaskData test10[] = {
        // task                                        pins,            value,   rtv,  tc
        // -----------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent , "pinGroup1", FloatM(30_mA) , false,  1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pg1, 0);

    UTL_DeviceSetupStruct test10Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test10, ARRAY_SIZE(test10)));
    UTLGenerateViDeviceSetupEvent(pg1, test10Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test10Setup, UTL_DeviceSetupTaskAction::EXECUTE));


    subTestHeader("ChangeCurrent out of the range");
    InputTaskData test11[] = {
        // task                                        pins,                  value,   rtv,  tc
        // -----------------------------------, -----------, ----------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent , "pinGroupOdd1",  FloatM(300.1_mA)   , false,  1 },
        { UTL_DeviceSetupTaskEnum::ChangeCurrent , "pinGroupEven1", FloatM(-300.01_mA) , false,  1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(pg1, 300_mA, 300_mA);

    UTL_DeviceSetupStruct test11Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test11, ARRAY_SIZE(test11)));
    UTLGenerateViDeviceSetupEvent(pg1, test11Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test11Setup, UTL_DeviceSetupTaskAction::EXECUTE));
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage out of the range");
    InputTaskData test12[] = {
        // task                                        pins,               value,   rtv,  tc
        // -----------------------------------, -----------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage ,  "pinGroupOdd1", FloatM(60.1_V)   , false,  1 },
        { UTL_DeviceSetupTaskEnum::ChangeVoltage , "pinGroupEven1", FloatM(-60.01_V) , false,  1 },
    };

    // Pre-condition
    VI.ForceI(pg1, 20_mA, 20_mA); // force range can not set to 60_V if iClamps is 300_mA
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pg1, 60_V);

    UTL_DeviceSetupStruct test12Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test12, ARRAY_SIZE(test12)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test12Setup, UTL_DeviceSetupTaskAction::PREP));
    UTLGenerateViDeviceSetupEvent(pg1, test12Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    subTestHeader("SetVoltage/SetCurrent task should be passed with MaxAllowedCurrent/Voltage or MinAllowedCurrent/Voltage");
    InputTaskData test13[] = {
        // task                                      pins,          value,   rtv,  tc
        // ---------------------------------, -----------,  -------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage, "pinGroup1",  FloatM(3_V), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent, "pinGroup1", FloatM(2_mA), false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test13Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test13, ARRAY_SIZE(test13)));
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, test13Setup, UTL_DeviceSetupTaskAction::PREP));
#endif

    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, test3Setup, UTL_DeviceSetupTaskAction::CLEAR);
#if ENABLE_CHANGE_VOLTAGE
    UTLGenerateViDeviceSetupEvent(pg1, test5Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_CURRENT
    UTLGenerateViDeviceSetupEvent(pg1, test6Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_VOLTAGE
    UTLGenerateViDeviceSetupEvent(pg1, test7Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_CURRENT
    UTLGenerateViDeviceSetupEvent(pg1, test8Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_VOLTAGE
    UTLGenerateViDeviceSetupEvent(pg1, test9Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_CURRENT
    UTLGenerateViDeviceSetupEvent(pg1, test10Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, test11Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_VOLTAGE
    UTLGenerateViDeviceSetupEvent(pg1, test12Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, test13Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif

    if (1) //Prep time errors. No ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 101mA) with MaxExpectedVoltage = 60V.");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(101_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 25_V, 60_V, 100_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 301mA) with MaxExpectedVoltage = 20V.");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(2_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(301_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 15_V, 20_V, 200_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    if (1) //Exec time errors. No ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 101mA) without MaxExpectedVoltage.");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
           //     { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(101_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 25_V, 60_V, 100_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 301mA) without MaxExpectedVoltage.");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(2_V), false, 1 },
       //         { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(301_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 15_V, 20_V, 300_mA, 300_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    if (1) //Prep time errors. Ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 201mA) with MaxExpectedVoltage = 60V.");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(201_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 25_V, 60_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 601mA) with MaxExpectedVoltage = 20V.");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(2_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(601_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 2_V, 20_V, 600_mA, 600_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    if (1) //Exec time errors. Ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 201mA) without MaxExpectedVoltage");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(25_V), false, 1 },
//                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(201_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 25_V, 60_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE));
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 601mA) without MaxExpectedVoltage");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(2_V), false, 1 },
//                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(601_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 15_V, 20_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE));
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}

#endif // NEGATIVE_TEST

#if DEVICE_SETUP_ACTION_TEST
TEST(DeviceSetupActionTest)
{
    PrintTestName();

    uniqueId = 50;
    double vForce_1_3(1.3);
    double vForce_1_9(1.9);

    InputTaskData test1[] = {
        // task                                          pins,              value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroup1", LOCAL_MODE   , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "pinGroup1", FloatM(1.3_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", FloatM(1.3_V),  false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(15_uA) , false,   1 },
    };
    InputTaskData test2[] = {
        // task                                          pins,               value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "pinGroup1", FloatM(1.9_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", FloatM(1.9_V),   false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(15_uA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-10_uA) , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
    UTLGenerateViDeviceSetupEvent(pg1, test2Setup, UTL_DeviceSetupTaskAction::PREP);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.3_V,  VI.GetForceV(pg1),    1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       15_uA,  VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -15_uA,  VI.GetClampImin(pg1), 1e-9));

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify    
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.9_V,  VI.GetForceV(pg1),    1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       15_uA,  VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_uA,  VI.GetClampImin(pg1), 1e-9));
    
    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::DUMP);
    
    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, test2Setup, UTL_DeviceSetupTaskAction::CLEAR);

    UTLGenerateViDeviceSetupEvent(pg1, test1Setup, UTL_DeviceSetupTaskAction::DUMP);
}
#endif // DEVICE_SETUP_ACTION_TEST

#if ENABLE_CHANGE_VOLTAGE
#if FORCE_V_TEST
TEST(ForceVoltageTest)
{
    PrintTestName();

    uniqueId = 75;
    InputTaskData testData1[] = {
        // task                                            pins,            value,   rtv,  tc
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroupOdd1", FloatM(3.1_V) , false,   1 },

        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroupEven1", FloatM(3.2_V), false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroupEven1", REMOTE_MODE , false,   1 },
    };

    InputTaskData testData2[] = {
        // task                                            pins,            value,   rtv,  tc
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroupOdd1", FloatM(6.1_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroupOdd1", FloatM(6.1_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroupOdd1", FloatM(15_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroupOdd1", FloatM(-15_mA), false,   1 },

        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroupEven1", FloatM(1.2_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroupEven1", FloatM(1.2_V) , false,   1 },
    };

    // Pre-condition
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(pg1, VI_FORCE_V, 0_V, 20_V, 300_mA);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_V,  VI.GetForceType(pg1)));
    // SupplyConnectMode only works with Apply task
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_MODE_LOCAL,  VI.GetConnectMode(pg1)));

    CHECK(UT_DEBUG::checkClose(pgOdd1,    3.1_V,  VI.GetForceV(pgOdd1),      1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,   VIS16_VFORCE_RANGE_20V, VI.GetForceVRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,   300_mA,  VI.GetClampImax(pgOdd1),   1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,  -300_mA,  VI.GetClampImin(pgOdd1),   1e-9));

    CHECK(UT_DEBUG::checkClose(pgEven1,   3.2_V,  VI.GetForceV(pgEven1),     1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,  VIS16_VFORCE_RANGE_20V, VI.GetForceVRange(pgEven1),1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,  300_mA,  VI.GetClampImax(pgEven1),  1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, -300_mA,  VI.GetClampImin(pgEven1),  1e-9));

    // Test Data2
    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify 
    CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_V,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_MODE_LOCAL,  VI.GetConnectMode(pg1)));

    CHECK(UT_DEBUG::checkClose(pgOdd1,   6.1_V,  VI.GetForceV(pgOdd1),        1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,   VIS16_VFORCE_RANGE_20V, VI.GetForceVRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,   15_mA,  VI.GetClampImax(pgOdd1),     1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,  -15_mA,  VI.GetClampImin(pgOdd1),     1e-9));

    CHECK(UT_DEBUG::checkClose(pgEven1,   1.2_V,  VI.GetForceV(pgEven1),      1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,  VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,  300_mA,  VI.GetClampImax(pgEven1),   1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, -300_mA,  VI.GetClampImin(pgEven1),   1e-9));

    // Clear
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // FORCE_V_TEST
#endif

#if ENABLE_CHANGE_CURRENT
#if FORCE_I_TEST
TEST(ForceCurrentTest)
{
    PrintTestName();

    uniqueId = 90;
    InputTaskData testData1[] = {
        // task                                            pins,            value,   rtv,  tc
        // ---------------------------------------,   -----------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroupOdd1" , FloatM(8.1_mA) , false,   1 },

        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroupEven1", FloatM(8.2_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroupEven1", REMOTE_MODE   , false,   1 },
    };

    InputTaskData testData2[] = {
        // task                                            pins,            value,   rtv,  tc
        // ---------------------------------------,   -----------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroupOdd1", FloatM(2.9_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroupOdd1", FloatM(2.9_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroupOdd1", FloatM(3.3_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroupOdd1", FloatM(-3.3_V) , false,   1 },

        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroupEven1", FloatM(31_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroupEven1", FloatM(31_mA) , false,   1 },
    };

    // Pre-condition
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(pg1, VI_FORCE_I, 1_mA, 30_mA, 6_V);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_I,  VI.GetForceType(pg1)));
    // SupplyConnectMode only works with Apply task
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_MODE_LOCAL,  VI.GetConnectMode(pg1)));

    CHECK(UT_DEBUG::checkClose(pgOdd1,       8.1_mA,  VI.GetForceI(pgOdd1),      1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,       VIS16_IRANGE_30MA, VI.GetForceIRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,          6_V,  VI.GetClampVmax(pgOdd1),   1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,         -6_V,  VI.GetClampVmin(pgOdd1),   1e-9));

    CHECK(UT_DEBUG::checkClose(pgEven1,      8.2_mA,  VI.GetForceI(pgEven1),     1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,      VIS16_IRANGE_30MA, VI.GetForceIRange(pgEven1),1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,         6_V,  VI.GetClampVmax(pgEven1),  1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,        -6_V,  VI.GetClampVmin(pgEven1),  1e-9));

    // Test Data2
    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_I,  VI.GetForceType(pg1)));

    CHECK(UT_DEBUG::checkClose(pgOdd1,       2.9_mA,  VI.GetForceI(pgOdd1),      1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,       VIS16_IRANGE_3MA,  VI.GetForceIRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,        3.3_V,  VI.GetClampVmax(pgOdd1),   1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,       -3.3_V,  VI.GetClampVmin(pgOdd1),   1e-9));

    CHECK(UT_DEBUG::checkClose(pgEven1,       31_mA,  VI.GetForceI(pgEven1),     1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,       VIS16_IRANGE_100MA,  VI.GetForceIRange(pgEven1),1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,         6_V,  VI.GetClampVmax(pgEven1),  1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,        -6_V,  VI.GetClampVmin(pgEven1),  1e-9));

    // Clear
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // FORCE_I_TEST
#endif

#if UPDATE_VALUE_OF_TASK_TEST
TEST(UpdateValueOfTaskTest)
{
    PrintTestName();

    uniqueId = 100;
    InputTaskData testData1[] = {
        // task                                          pins,              value,   rtv,  tc
        // ---------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "pinGroupOdd1",  FloatM(1.6_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroupOdd1",  FloatM(1.6_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroupOdd1",  FloatM(3_mA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroupOdd1",  FloatM(-3_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroup1"   ,  REMOTE_MODE  , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "pinGroupEven1", FloatM(1.0_mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroupEven1", FloatM(1.2_mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroupEven1", FloatM(3.3)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroupEven1", FloatM(0.3)  , false,   1 },
    };

    // Pre-condition
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pgOdd1, 0);
    VI.ForceI(pgEven1, 256_mA, 256_mA);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,    VI_MODE_REMOTE,  VI.GetConnectMode(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pgOdd1,     VI_FORCE_V,  VI.GetForceType(pgOdd1)));
    CHECK(UT_DEBUG::checkClose(pgOdd1,           1.6_V,  VI.GetForceV(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,            3_mA,  VI.GetClampImax(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,           -3_mA,  VI.GetClampImin(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgEven1,    VI_FORCE_I,  VI.GetForceType(pgEven1)));
    CHECK(UT_DEBUG::checkClose(pgEven1,         1.0_mA,  VI.GetForceI(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, VIS16_IRANGE_3MA, VI.GetForceIRange(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,          3.3_V,  VI.GetClampVmax(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,         -0.3_V,  VI.GetClampVmin(pgEven1), 1e-9));

    // Test. Update TC
    testData1Setup.Tasks[0].Value = FloatM(3.5_V);
    testData1Setup.Tasks[1].Value = FloatM(3.5_V);
    testData1Setup.Tasks[2].Value = FloatM(60_mA);
    testData1Setup.Tasks[3].Value = FloatM(-55_mA);
    testData1Setup.Tasks[4].Value = LOCAL_MODE;
    testData1Setup.Tasks[5].Value = FloatM(8.8_mA);
    testData1Setup.Tasks[6].Value = FloatM(8.8_mA);
    testData1Setup.Tasks[7].Value = FloatM(2.0_V);
    testData1Setup.Tasks[8].Value = FloatM(1.2_V);
    testData1Setup.Tasks[0].TransactionCount++;
    testData1Setup.Tasks[1].TransactionCount++;
    testData1Setup.Tasks[2].TransactionCount++;
    testData1Setup.Tasks[3].TransactionCount++;
    testData1Setup.Tasks[4].TransactionCount++;
    testData1Setup.Tasks[5].TransactionCount++;
    testData1Setup.Tasks[6].TransactionCount++;
    testData1Setup.Tasks[7].TransactionCount++;
    testData1Setup.Tasks[8].TransactionCount++;
    testData1Setup.GlobalTransactionCount++;
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_MODE_LOCAL,  VI.GetConnectMode(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pgOdd1,     VI_FORCE_V,  VI.GetForceType(pgOdd1)));
    CHECK(UT_DEBUG::checkClose(pgOdd1,           3.5_V,  VI.GetForceV(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,           60_mA,  VI.GetClampImax(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,          -55_mA,  VI.GetClampImin(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgEven1,    VI_FORCE_I,  VI.GetForceType(pgEven1)));
    CHECK(UT_DEBUG::checkClose(pgEven1,         8.8_mA,  VI.GetForceI(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, VIS16_IRANGE_30MA, VI.GetForceIRange(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,          2.0_V,  VI.GetClampVmax(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,         -1.2_V,  VI.GetClampVmin(pgEven1), 1e-9));

    // Clear
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // UPDATE_VALUE_OF_TASK_TEST

#if RTV_TASK_TEST
TEST(RtvTaskTest)
{
    PrintTestName();

    uniqueId = 150;
    InputTaskData testData1[] = {
        // task                                          pins,               value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pinGroup1", FloatM(1.6_V)  , true,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", FloatM(1.6_V)  , true,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(0.02_A) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-0.01_A), false,   1 },
    };

    // Pre-condition
    VI.Disconnect(pg1);
    VI.ForceI(pg1, 10_mA, 10_mA);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.6_V,  VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       20_mA,  VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_mA,  VI.GetClampImin(pg1), 1e-9));

    // Test
    testData1Setup.Tasks[0].Value = FloatM(1.4_V);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.4_V,  VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       20_mA,  VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_mA,  VI.GetClampImin(pg1), 1e-9));
    
    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);

    InputTaskData testData2[] = {
        // task                                          pins,               value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pinGroup1",    FloatM(3.2_mA) ,  true,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroup1",    FloatM(3.2_mA) ,  true,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pinGroup1",    FloatM(3.9_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pinGroup1",    FloatM(0_V)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pinGroupOdd1", FloatM(1.3_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pinGroupOdd1", FloatM(1.3_mA) , false,   1 },
    };

    // Pre-condition
    VI.Disconnect(pg1);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(pg1, 7_V);

    // Test
    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,     VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,    VI_FORCE_I,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,          3.9_V,  VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,            0_V,  VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1,      1.3_mA,  VI.GetForceI(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1, VIS16_IRANGE_3MA, VI.GetForceIRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,     3.2_mA,  VI.GetForceI(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, VIS16_IRANGE_30MA, VI.GetForceIRange(pgEven1), 1e-9));

    // Test
    testData2Setup.Tasks[0].Value = FloatM(3.1_mA);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,  VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_I,  VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       3.9_V,  VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,         0_V,  VI.GetClampVmin(pg1), 1e-9));
    
    CHECK(UT_DEBUG::checkClose(pgOdd1,   1.3_mA,  VI.GetForceI(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgOdd1, VIS16_IRANGE_3MA, VI.GetForceIRange(pgOdd1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1,  3.1_mA,  VI.GetForceI(pgEven1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pgEven1, VIS16_IRANGE_30MA, VI.GetForceIRange(pgEven1), 1e-9));
    //
    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // RTV_TASK_TEST

#if SELECTED_SITE_TEST
TEST(SelectedSiteTaskTest)
{
    PrintTestName();

    uniqueId = 200;
    InputTaskData testData1[] = {
        // task                                          pins,               value,   rtv,  tc
        // ---------------------------------------, -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pinGroup1", FloatM(1.2_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", FloatM(1.2_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(0.02_A) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-0.01_A), false,   1 },
    };

    InputTaskData testData2[] = {
        // task                                          pins,             value,   rtv,  tc
        // ------------------------------------------, -----------, ------------, -----, ---
#if ENABLE_CHANGE_VOLTAGE
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pinGroup1", FloatM(2.1_V), false,   1 },
#else
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pinGroup1", FloatM(2.1_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1", FloatM(2.1_V)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1", FloatM(0.02_A) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1", FloatM(-0.01_A), false,   1 },
#endif
    };

    // Pre-condition
    VI.Disconnect(pg1);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,   VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,   VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.2_V,   VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       20_mA,   VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_mA,   VI.GetClampImin(pg1), 1e-9));

    Sites storedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_2);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);
    RunTime.SetActiveSites(SITE_1);
    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,   VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,   VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       1.2_V,   VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       20_mA,   VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_mA,   VI.GetClampImin(pg1), 1e-9));

    RunTime.SetActiveSites(SITE_2);
    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1,  VI_TO_DUT,   VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1, VI_FORCE_V,   VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,       2.1_V,   VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,       20_mA,   VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,      -10_mA,   VI.GetClampImin(pg1), 1e-9));

    RunTime.SetActiveSites(storedSites);

    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // SELECTED_SITE_TEST

#if SETVOLTAGE_TRANSITION_TEST
TEST(SetVoltageTransistionTest)
{
    PrintTestName();
    uniqueId = 250;
    subTestHeader("State transition from state#1 to state#7");

    InputTaskData testData1[] = {
        // task                                          pins,               value,   rtv,  tc
        // ---------------------------------------, -----------,     -------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pinGroup1",  FloatM(1.6_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pinGroup1",  FloatM(1.6_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pinGroup1",  FloatM(30_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pinGroup1",  FloatM(-25_mA), false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroupOdd1",  REMOTE_MODE  , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroupEven1", LOCAL_MODE   , false,   1 },
    };

    // Pre-condition - state#1
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pg1);
    VI.ForceV(pg1, 0_V);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#2 to state#7");

    // Pre-condition - state#2
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pg1);
    VI.ForceI(pg1, 0_A);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#3 to state#7");

    // Pre-condition - state#3
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(pg1, 3.7_V);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#4 to state#7");

    // Pre-condition - state#4
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceI(pg1, 20_mA);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#5 to state#7");

    // Pre-condition - state#5
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);
    VI.ForceV(pg1, 2.1_V);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#6 to state#7");

    // Pre-condition - state#6
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);
    VI.ForceI(pg1, 12_mA);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#8 to state#7");

    // Pre-condition - state#8
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceI(pg1, 256_mA);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_V, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              1.6_V, VI.GetForceV(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetClampImax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,             -25_mA, VI.GetClampImin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));

    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // SETVOLTAGE_TRANSITION_TEST

#if SETCURRENT_TRANSITION_TEST
TEST(SetCurrentTransistionTest)
{
    PrintTestName();
    uniqueId = 300;
    subTestHeader("State transition from state#1 to state#8");

    InputTaskData testData1[] = {
        // task                                           pins,               value,   rtv,  tc
        // ---------------------------------------,  -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent,          "pinGroup1",  FloatM(30_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,  "pinGroup1",  FloatM(30_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage ,  "pinGroup1",  FloatM(1.5_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage ,  "pinGroup1",  FloatM(0_V)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroupOdd1",  REMOTE_MODE  , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pinGroupEven1",  LOCAL_MODE   , false,   1 },
    };

    // Pre-condition - state#1
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pg1);
    VI.ForceV(pg1, 0_V);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#7
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#2 to state#8");

    // Pre-condition - state#2
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Disconnect(pg1);
    VI.ForceI(pg1, 0_A);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#3 to state#8");

    // Pre-condition - state#3
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(pg1, 2.3_V);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#4 to state#8");

    // Pre-condition - state#4
    VI.Gate(pg1, VI_GATE_OFF_LOZ);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceI(pg1, 2_mA);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#5 to state#8");

    // Pre-condition - state#5
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);
    VI.ForceV(pg1, 2.3_V);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#6 to state#8");

    // Pre-condition - state#6
    VI.Gate(pg1, VI_GATE_ON);
    VI.Disconnect(pg1);
    VI.ForceI(pg1, 12_mA);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));


    subTestHeader("State transition from state#7 to state#8");

    // Pre-condition - state#7
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pgOdd1 , VI_TO_DUT, VI_MODE_LOCAL);
    VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(pg1, 2.2_V);

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify - state#8
    CHECK(UT_DEBUG::checkEqual(pg1,         VI_TO_DUT, VI.GetConnectPath(pg1)));
    CHECK(UT_DEBUG::checkEqual(pg1,        VI_FORCE_I, VI.GetForceType(pg1)));
    CHECK(UT_DEBUG::checkClose(pg1,              30_mA, VI.GetForceI(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1, VIS16_IRANGE_30MA, VI.GetForceIRange(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,              1.5_V, VI.GetClampVmax(pg1), 1e-9));
    CHECK(UT_DEBUG::checkClose(pg1,                0_V, VI.GetClampVmin(pg1), 1e-9));
    CHECK(UT_DEBUG::checkEqual(pgOdd1, VI_MODE_REMOTE, VI.GetConnectMode(pgOdd1)));
    CHECK(UT_DEBUG::checkEqual(pgEven1, VI_MODE_LOCAL, VI.GetConnectMode(pgEven1)));

    subTestHeader("RemoveSupply");

    InputTaskData testData2[] = {
        // task                                           pins,               value,   rtv,  tc
        // ---------------------------------------,  -----------, -----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply,        "pinGroup1", UTL_VOID , false,   1 },
    };

    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));

    // Test
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(pg1, VI_DISCONNECTED, VI.GetConnectPath(pg1)));
    // Clean up
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // SETCURRENT_TRANSITION_TEST

#if EXTENDED_VALIDATION_TEST
TEST(ExtendedValidationTest)
{
    PrintTestName();

    uniqueId = 350;

    UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);


    subTestHeader("Max/MinAllowedCurrent are disregarded because the force type not correct");
    InputTaskData testData1[] = {
        // task                                           pins,          value,   rtv,  tc
        // --------------------------------------, -----------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroupOdd1",  FloatM(75_mA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pinGroupOdd1",  FloatM(-75_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "pinGroupEven1", FloatM(3_V)    , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, "pinGroupEven1", FloatM(0_V)    , false,   1 },
    };

    // Pre-condition
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(pgOdd1, 2_mA);
    VI.ForceV(pgEven1, 2_V);

    // Test
    UTL_DeviceSetupStruct testData1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1)));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTLGenerateViDeviceSetupEvent(pg1, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);

#if ENABLE_CHANGE_CURRENT
    subTestHeader("ChangeCurrent with Max/MinAllowedCurrent passed in");
    InputTaskData test2[] = {
        // task                                        pins,                 value,   rtv,  tc
        // --------------------------------------, -----------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeCurrent    , "pinGroup1", FloatM(30.1_mA) , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroup1", FloatM(31_mA)   , false,  1 }, };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceI(pg1, 256_mA, 256_mA);

    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTLGenerateViDeviceSetupEvent(pg1, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage with Max/MinAllowedVoltage passed in");
    InputTaskData test3[] = {
        // task                                        pins,             value,   rtv,  tc
        // --------------------------------------, -----------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage    , "pinGroup1", FloatM(5_V) , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "pinGroup1", FloatM(5_V) , false,  1 },
    };

    // Pre-condition
    VI.Gate(pg1, VI_GATE_ON);
    VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Force(pg1, VI_FORCE_V, 5_V, 5_V, 300_mA);

    UTL_DeviceSetupStruct testData3Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test3, ARRAY_SIZE(test3)));
    UTLGenerateViDeviceSetupEvent(pg1, testData3Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, testData3Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTLGenerateViDeviceSetupEvent(pg1, testData3Setup, UTL_DeviceSetupTaskAction::CLEAR);
#endif

    subTestHeader("SetCurrent with Max/MinAllowedCurrent passed in");
    InputTaskData test4[] = {
        // task                                        pins,                 value,   rtv,  tc
        // --------------------------------------, -----------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent       , "pinGroup1", FloatM(30.1_mA) , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "pinGroup1", FloatM(3_V)     , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroup1", FloatM(31_mA)   , false,  1 },
    };

    UTL_DeviceSetupStruct testData4Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test4, ARRAY_SIZE(test4)));
    UTLGenerateViDeviceSetupEvent(pg1, testData4Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, testData4Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTLGenerateViDeviceSetupEvent(pg1, testData4Setup, UTL_DeviceSetupTaskAction::CLEAR);


    subTestHeader("SetVoltage with Max/MinAllowedVoltage passed in");
    InputTaskData test5[] = {
        // task                                        pins,                 value,   rtv,  tc
        // --------------------------------------, -----------, ------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage       , "pinGroup1", FloatM(5_V)     , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroup1", FloatM(31_mA)   , false,  1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "pinGroup1", FloatM(7_V)     , false,  1 },
    };

    UTL_DeviceSetupStruct testData5Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test5, ARRAY_SIZE(test5)));
    UTLGenerateViDeviceSetupEvent(pg1, testData5Setup, UTL_DeviceSetupTaskAction::PREP);
    NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, testData5Setup, UTL_DeviceSetupTaskAction::EXECUTE));
    UTLGenerateViDeviceSetupEvent(pg1, testData5Setup, UTL_DeviceSetupTaskAction::CLEAR);


    UTL_DRIVER_MANAGER::GetDriverManager()->SetExtendedValidation(false);
    EV_CURTP->SetExtendedValidationMode(false);

}
#endif // EXTENDED_VALIDATION_TEST

#if GCOV_IMPROVE_TEST
TEST(GcovImproveTest)
{
    PrintTestName();
    uniqueId = 500;

    subTestHeader("DeviceSetupActionTest with uniqueID 9999");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", REMOTE_MODE , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(0.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::DUMP);
    }
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("ChangeVoltage task comes only with disconnected state");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(0.7), false, 1 },
        };


        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Gate(pg1, VI_GATE_ON);
        VI.Disconnect(pgEven1);
        VI.Connect(pgOdd1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pgOdd1, VI_FORCE_V, 0_V, 0_V, 256_mA);

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("NegativeTest: Invalid variable type detected in SupplyConnect task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pinGroup1", FloatM(1.1), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        //Invalid variable type detected
        NEGATIVE(UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP));
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("SetVoltage with MinAlloweCurrent task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.1) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(-0.01), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_REMOTE, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1, 1.1 , VI.GetForceV     (pg1), 1e-9));
        CHECK(checkClose(pg1, VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
        CHECK(checkClose(pg1, 0.01 , VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pg1, -0.01, VI.GetClampImin  (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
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

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pg1, VI_FORCE_V, 0_V, 6_V, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1,  4.0, VI.GetForceV     (pg1), 1e-9));
        CHECK(checkClose(pg1,  VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pg1), 1e-9));
        CHECK(checkClose(pg1,  0.2, VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pg1, -0.2, VI.GetClampImin  (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeVoltage task without MinAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroupEven1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroupOdd1" , FloatM(0.02), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pg1, VI_FORCE_V, 0_V, 6_V, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1, 4.0 , VI.GetForceV     (pg1), 1e-9));
        CHECK(checkClose(pg1, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pg1), 1e-9));
        CHECK(checkClose(pgEven1,  0.2, VI.GetClampImax  (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -0.2, VI.GetClampImin  (pgEven1), 1e-9));
        CHECK(checkClose(pgOdd1,  0.02, VI.GetClampImax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -0.02, VI.GetClampImin  (pgOdd1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeVoltage task without MaxAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(4.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroupEven1", FloatM(-0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroupOdd1" , FloatM(-0.02), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pg1, VI_FORCE_V, 0_V, 6_V, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1, 4.0 , VI.GetForceV     (pg1), 1e-9));
        CHECK(checkClose(pg1, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pg1), 1e-9));
        CHECK(checkClose(pgEven1,  0.2, VI.GetClampImax  (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -0.2, VI.GetClampImin  (pgEven1), 1e-9));
        CHECK(checkClose(pgOdd1,  0.02, VI.GetClampImax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -0.02, VI.GetClampImin  (pgOdd1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("ChangeCurrent task without MinAllowedVoltage task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     ,  "pinGroup1", FloatM(4.0_mA) , true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pinGroupEven1", FloatM(3.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage ,  "pinGroupOdd1" , FloatM(3.0), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceI(pg1, 256_mA, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1, 4.0_mA , VI.GetForceI     (pg1), 1e-9));
        CHECK(checkClose(pg1, VIS16_IRANGE_300MA, VI.GetForceIRange(pg1), 1e-9));
        CHECK(checkClose(pgEven1,  3.2, VI.GetClampVmax  (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -3.2, VI.GetClampVmin  (pgEven1), 1e-9));
        CHECK(checkClose(pgOdd1,  3.0, VI.GetClampVmax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -3.0, VI.GetClampVmin  (pgOdd1), 1e-9));

        setup.Tasks[0].Value = FloatM(3.3_mA);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("ChangeCurrent task without MaxAllowedVoltage task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     ,  "pinGroup1", FloatM(4.0_mA) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage ,  "pinGroupEven1", FloatM(-0.2_V) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage ,  "pinGroupOdd1" , FloatM(0.0_V), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceI(pg1, 256_mA, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1, 4.0_mA , VI.GetForceI     (pg1), 1e-9));
        CHECK(checkClose(pg1, VIS16_IRANGE_300MA, VI.GetForceIRange(pg1), 1e-9));
        CHECK(checkClose(pgEven1,  0.2, VI.GetClampVmax  (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -0.2, VI.GetClampVmin  (pgEven1), 1e-9));
        CHECK(checkClose(pgOdd1,  0.0, VI.GetClampVmax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -0.0, VI.GetClampVmin  (pgOdd1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("MaxAllowedCurrent Task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.2) , false, 1 },
        };

        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pg1, 0_V);

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(pg1,  0.2, VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pg1, -0.2, VI.GetClampImin  (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("MinAllowedCurrent Task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(-0.1) , false, 1 },
        };

        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pg1, 0_V);

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(pg1,  0.1, VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pg1, -0.1, VI.GetClampImin  (pg1), 1e-9)); 

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MaxAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroupEven1", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(-0.01), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(pgEven1, 0.2 , VI.GetClampImax  (pgEven1), 1e-9));
        CHECK(checkClose(pg1, -0.01, VI.GetClampImin  (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MinAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1" , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroupEven1", FloatM(-0.01), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(pg1, 0.2, VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pgOdd1,   -0.2, VI.GetClampImin  (pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1, -0.01, VI.GetClampImin  (pgEven1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

#if ENABLE_CHANGE_VOLTAGE and ENABLE_CHANGE_CURRENT
    subTestHeader("DeviceSetup contains ChangeVoltage task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroupOdd1", FloatM(4.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroupOdd1", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroupEven1", FloatM(1.2_mA) , false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pgOdd1, VI_FORCE_V, 0_V, 0_V, 256_mA);
        VI.ForceI(pgEven1, 256_mA, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pgOdd1, 4.3, VI.GetForceV     (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1,  256_mA, VI.GetClampImax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -256_mA, VI.GetClampImin  (pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1, 1.2_mA, VI.GetForceI     (pgEven1), 1e-9));
        // test
        setup.Tasks[0].Value = FloatM(5.6);
        setup.Tasks[2].Value = FloatM(1.7_mA);
        ++setup.Tasks[0].TransactionCount;
        ++setup.Tasks[2].TransactionCount;
        ++setup.GlobalTransactionCount;
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pgOdd1, 5.6 , VI.GetForceV     (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, VIS16_VFORCE_RANGE_6V , VI.GetForceVRange(pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1,  256_mA, VI.GetClampImax  (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1, -256_mA, VI.GetClampImin  (pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1, 1.7_mA, VI.GetForceI     (pgEven1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("DeviceSetup scalar value in multiple ChangeVoltage tasks");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroupOdd1" , FloatM(1.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroupOdd1" , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroupEven1", FloatM(1.4) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroupEven1", FloatM(1.5) , false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // Pre-condition
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pg1, VI_FORCE_V, 0_V, 0_V, 256_mA);
        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pgOdd1 ,  1.3, VI.GetForceV     (pgOdd1), 1e-9));
        CHECK(checkClose(pgOdd1 ,  VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1,  1.4, VI.GetForceV     (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -256_mA, VI.GetClampImin(pgEven1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("DeviceSetup SetVoltage from state#1, #2 with different ForceType conditions");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage       , "pinGroupOdd1" , FloatM(1.3),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,"pinGroupOdd1" , FloatM(1.5),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pinGroupOdd1" , FloatM(-20_mA),false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage       , "pinGroupEven1", FloatM(1.4),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,"pinGroupEven1", FloatM(1.5),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroupEven1", FloatM(15_mA), false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // Pre-condition
        VI.Gate(pg1, VI_GATE_OFF_LOZ);
        VI.Disconnect(pg1);
        VI.ForceV(PinML("pin1"), 0_V);
        VI.ForceI(pg1 - PinML("pin1"), 256_mA, 256_mA);

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkClose(pgOdd1 ,  1.3, VI.GetForceV     (pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1,  20_mA, VI.GetClampImax(pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1, -20_mA, VI.GetClampImin(pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1,  1.4, VI.GetForceV     (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1,  15_mA, VI.GetClampImax(pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -15_mA, VI.GetClampImin(pgEven1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("DeviceSetup SetVoltage from state#3, #4 with different ConnectMode conditions");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pinGroupOdd1" , LOCAL_MODE  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage       , "pinGroupOdd1" , FloatM(1.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,"pinGroupOdd1" , FloatM(1.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pinGroupOdd1" , FloatM(-20_mA) , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage       , "pinGroupEven1", FloatM(1.4) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,"pinGroupEven1", FloatM(1.4) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pinGroupEven1", FloatM(15_mA) , false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // Pre-condition
        VI.Gate(pg1, VI_GATE_OFF_LOZ);
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pg1, 0_V);

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkClose(pgOdd1 ,  1.3, VI.GetForceV     (pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1,  20_mA, VI.GetClampImax(pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1, -20_mA, VI.GetClampImin(pgOdd1), 1e-9));
        CHECK(checkClose(pgEven1,  1.4, VI.GetForceV     (pgEven1), 1e-9));
        CHECK(checkClose(pgEven1,  15_mA, VI.GetClampImax(pgEven1), 1e-9));
        CHECK(checkClose(pgEven1, -15_mA, VI.GetClampImin(pgEven1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#if ENABLE_CHANGE_CURRENT
    subTestHeader("DeviceSetup ChangeCurrent from state#8 with different ConnectMode conditions");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pinGroup1" , FloatM(1.3_mA) , false, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // Pre-condition
        VI.Gate(pg1, VI_GATE_ON);
        VI.Connect(pgOdd1, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Connect(pgEven1, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceI(pg1, 256_mA, 256_mA);

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkClose(pgOdd1 , 1.3_mA,  VI.GetForceI    (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("DeviceSetup evaluate RTV value only in EXECUTE");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroupOdd1" , REMOTE_MODE  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroupEven1", REMOTE_MODE  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", FloatM(-0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     ,  "pinGroup1", FloatM(1.1) ,  true, 1 },
        };

        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAY_SIZE(aryTest));

        // test
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(checkEqual(pg1, VI_MODE_REMOTE, VI.GetConnectMode(pg1)));
        CHECK(checkClose(pg1,   1.1, VI.GetForceV     (pg1), 1e-9));
        CHECK(checkClose(pg1,   VIS16_VFORCE_RANGE_2V, VI.GetForceVRange(pg1), 1e-9));
        CHECK(checkClose(pg1,  0.02, VI.GetClampImax  (pg1), 1e-9));
        CHECK(checkClose(pg1, -0.01, VI.GetClampImin  (pg1), 1e-9));
        // test
        setup.Tasks[2].Value = FloatM(0.7);
        setup.Tasks[5].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(pg1, 0.7 , VI.GetForceV     (pg1), 1e-9));

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
#endif
    subTestHeader("Non-Scalar value given in each task");
    {
        DSSupplyConnectModeM ConnectModeValue(REMOTE_MODE);
        // TODO: set site 1 to be local mode
        ConnectModeValue[SITE_1] = DS_SupplyConnectMode::Local;
        FloatM VForceValue(1.2);
        VForceValue[SITE_1] = 1.1;
        FloatM IClampMax(0.02);
        IClampMax[SITE_1] = 0.025;
        FloatM IClampMin(-0.01);
        IClampMin[SITE_1] = -0.015;

        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", ConnectModeValue, true,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", VForceValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pinGroup1", VForceValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", IClampMax, false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pinGroup1", IClampMin, false, 1 },
        };

        // Test
        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        Sites storedSites = ActiveSites;
        // Verify SITE_1
        RunTime.SetActiveSites(SITE_1);
        CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_V, VI.GetForceType(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1,  VI_MODE_LOCAL, VI.GetConnectMode(pg1)));
        CHECK(UT_DEBUG::checkClose(pg1,            1.1, VI.GetForceV(pg1), 1e-9));
        CHECK(UT_DEBUG::checkClose(pg1,          0.025, VI.GetClampImax(pg1), 1e-9));
        CHECK(UT_DEBUG::checkClose(pg1,  -0.015, VI.GetClampImin(pg1), 1e-9));

        // Verify Other Sites
        RunTime.SetActiveSites(storedSites-SITE_1);
        CHECK(UT_DEBUG::checkEqual(pg1,      VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1,     VI_FORCE_V, VI.GetForceType(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1, VI_MODE_REMOTE, VI.GetConnectMode(pg1)));
        CHECK(UT_DEBUG::checkClose(pg1,            1.2, VI.GetForceV(pg1), 1e-9));
        CHECK(UT_DEBUG::checkClose(pg1,           0.02, VI.GetClampImax(pg1), 1e-9));
        CHECK(UT_DEBUG::checkClose(pg1,  -0.01, VI.GetClampImin(pg1), 1e-9));

        RunTime.SetActiveSites(storedSites);


        // Clean up
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);

        // Renew DeviceSetup ConnectMode to default value
        setDefaultConnectMode();
    }

    subTestHeader("no pins given in MinAllowedCurrent task");
    {
        DSSupplyConnectModeM ConnectModeValue(REMOTE_MODE);
        ConnectModeValue[SITE_1] = DS_SupplyConnectMode::Local;
        FloatM VForceValue(1.2);
        VForceValue[SITE_1] = 1.1;
        FloatM IClampMax(0.02);
        IClampMax[SITE_1] = 0.025;
        FloatM IClampMin(-0.01);
        IClampMin[SITE_1] = -0.015;

        InputTaskData testData1[] = {
            // task                                            pins,                         value,   rtv,  tc
            // ---------------------------------------,   -----------, ---------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pinGroup1", ConnectModeValue, false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pinGroup1", VForceValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pinGroup1", IClampMax, false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "", IClampMin, false, 1 },
        };

        // Test
        UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Renew DeviceSetup ConnectMode to default value
        setDefaultConnectMode();

        UTLGenerateViDeviceSetupEvent(pg1, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("MaxAllowedCurrentNonGangState7e (copy from HUT)");
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");

        const double vForce1_2(5.0);
        const double iForce3_4(14e-3);
        const double iClampMax1_2(175e-3);
        const double iClampMin1_2(-170e-3);
        const double vClampMax3_4(6.5);
        const double vClampMin3_4(-6.5);  // defaulting to a negative value of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);

        InputTaskData testData1[] = {
            // task (enum)                                  pins,                  value,            rtv,   tc
            // ----------------------------------------,    ------,                -------- -------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pinGroup1",        REMOTE_MODE,      false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin2",        FloatM("5V"),     false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2",        FloatM("5V"),     false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin2",        FloatM("175mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin2",        FloatM("-170mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pinGroup1",        FloatM("6.5V"),   false, 1 },
        };

        UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, testData1, sizeof(testData1)/sizeof(InputTaskData));
        InputTaskData testData2[] = {
            // task (enum)                                  pins,                  value,          rtv,   tc
            // -----------------------------------,         ------,                ----------- --, -----, --
#if ENABLE_CHANGE_CURRENT
            { UTL_DeviceSetupTaskEnum::ChangeCurrent,      "pin3+pin4",           FloatM("14mA"), false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetCurrent,         "pin3+pin4",           FloatM("14mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pinGroup1",           FloatM("6.5V"), false, 1 },
#endif
        };

        UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++uniqueId, UTL_DeviceSetupTaskAction::PREP, 1, testData2, sizeof(testData2)/sizeof(InputTaskData));

        VI.Initialize(pg1);
        VI.Connect(pg1, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Force(pin1_2, VI_FORCE_V, 0.2, 1.8, 10e-3); // preconditioning to 0.2_V and iclamp of 10_mA
        VI.Force(pin3_4, VI_FORCE_I, 2e-3, 8e-3, 2.0); // preconditioning to 2_mA and vclamp of 2_V
        VI.Gate(pg1, VI_GATE_ON);
        CHECK(UT_DEBUG::checkEqual(pg1, VI_GATE_ON, VI.GetGateState(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1, VI_MODE_REMOTE, VI.GetConnectMode(pg1)));
        CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
        CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
        CHECK(UT_DEBUG::checkClose(pin1_2, 0.2, VI.GetForceV(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, 2e-3, VI.GetForceI(pin3_4), 1e-9));
        TIME.WaitForAllDelays(); // flush the system queue delay

        // start state transitioning
        UTLGenerateViDeviceSetupEvent(pg1, test1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, test2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pg1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(pg1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

        // post-conditioning check
        CHECK(UT_DEBUG::checkEqual(pg1, VI_GATE_ON, VI.GetGateState(pg1)));
        CHECK(UT_DEBUG::checkEqual(pg1, VI_TO_DUT, VI.GetConnectPath(pg1)));
        CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
        CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
        CHECK(UT_DEBUG::checkEqual(pg1, connectMode, VI.GetConnectMode(pg1))); // only pin1+pin2 using Apply task
        CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_2, VIS16_VFORCE_RANGE_6V, VI.GetForceVRange(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, VIS16_IRANGE_30MA, VI.GetForceIRange(pin3_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));
    }
}
#endif //GCOV_IMPROVE_TEST


#if DEVICE_SETUP_ICLAMP_TEST
TEST(DeviceIclampTest)
{
    PrintTestName();

    uniqueId = 1000;

    if (1) //No prep no exec time errors. No ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 100mA) with MaxExpectedVoltage = 60V.");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(100_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 25_V, 60_V, 100_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 300mA) with MaxExpectedVoltage = 20V.");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(2_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(300_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 15_V, 20_V, 200_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    if (1) //No prep no exec time errors. No ganging.
        {
            subTestHeader("MaxAllowedCurrent (60V, 100mA) without MaxExpectedVoltage.");
            InputTaskData test1[] = {
                    // task                                               pins,    value,   rtv,  tc
                    // ---------------------------------------,    -----------, --------, -----, ---
                    { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                    { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
//                    { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(60_V), false, 1 },
                    { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(100_mA), false, 1 },
                    { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
            };

            // Pre-condition
            VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 25_V, 60_V, 100_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
    //        // Test
            UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::PREP);
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

            subTestHeader("MaxAllowedCurrent (20V, 300mA) without MaxExpectedVoltage.");
            InputTaskData test2[] = {
                    // task                                               pins,    value,   rtv,  tc
                    // ---------------------------------------,    -----------, --------, -----, ---
                    { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin1+pin2", LOCAL_MODE, false, 1 },
                    { UTL_DeviceSetupTaskEnum::SetVoltage, "pin1+pin2", FloatM(2_V), false, 1 },
//                    { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM(20_V), false, 1 },
                    { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin1+pin2", FloatM(300_mA), false, 1 },
                    { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin1+pin2", FloatM(0_mA), false, 1 },
            };

            // Pre-condition
            VI.Connect(PinML("pin1+pin2"), VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(PinML("pin1+pin2"),  VI_FORCE_V, 15_V, 20_V, 200_mA, 100_mA, 0_mA,VI_FORCE_APPLY);
    //        // Test
            UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::PREP);
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);
            UTLGenerateViDeviceSetupEvent("pin1+pin2", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
        }
    if (1) //No prep no exec time errors. Ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 200mA) with MaxExpectedVoltage = 60V.");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(200_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 25_V, 60_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 600mA) with MaxExpectedVoltage = 20V.");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(2_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(600_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 2_V, 20_V, 600_mA, 600_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    if (1) //No prep no exec time errors. Ganging.
    {
        subTestHeader("MaxAllowedCurrent (60V, 201mA) without MaxExpectedVoltage");
        InputTaskData test1[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(25_V), false, 1 },
//                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(60_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(200_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 25_V, 60_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test1Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test1, ARRAY_SIZE(test1)));
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin5", test1Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("MaxAllowedCurrent (20V, 600mA) without MaxExpectedVoltage");
        InputTaskData test2[] = {
                // task                                               pins,    value,   rtv,  tc
                // ---------------------------------------,    -----------, --------, -----, ---
                { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pin5", LOCAL_MODE, false, 1 },
                { UTL_DeviceSetupTaskEnum::SetVoltage, "pin5", FloatM(2_V), false, 1 },
//                { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5", FloatM(20_V), false, 1 },
                { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pin5", FloatM(600_mA), false, 1 },
                { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pin5", FloatM(0_mA), false, 1 },
        };

        // Pre-condition
        VI.Connect(PinML("pin5"), VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(PinML("pin5"),  VI_FORCE_V, 15_V, 20_V, 200_mA, 200_mA, 0_mA,VI_FORCE_APPLY);
//        // Test
        UTL_DeviceSetupStruct test2Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test2, ARRAY_SIZE(test2)));
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin5", test2Setup, UTL_DeviceSetupTaskAction::CLEAR);

        subTestHeader("RemoveSupply. Gang");
        InputTaskData test3[] = {
               // task                                               pins,    value,   rtv,  tc
               // ---------------------------------------,    -----------, --------, -----, ---
               { UTL_DeviceSetupTaskEnum::RemoveSupply, "pin5", UTL_VOID, false, 1 },
       };

        UTL_DeviceSetupStruct test3Setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, test3, ARRAY_SIZE(test3)));
        UTLGenerateViDeviceSetupEvent("pin5", test3Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent("pin5", test3Setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent("pin5", test3Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif
