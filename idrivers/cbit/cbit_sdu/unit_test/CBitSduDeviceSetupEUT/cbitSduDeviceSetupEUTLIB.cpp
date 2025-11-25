//-----------------------------------------------------------------------------
// CBit cbitSduDeviceSetupEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "dev/UTLDeviceSetupSupport.h"
#include "unit_test/UnitTestDebug.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "UNO_DeviceSetupEnums.h"

using namespace UT_DEBUG;

#define TEST_SETUPINFO                              1
#define TEST_NEGATIVE                               1
#define TEST_ACTIONS                                1
#define TEST_EXECUTE_SITES                          1
#define TEST_TRANSACTION_COUNT                      1
#define TEST_RTV_TASK                               1
#define TEST_NON_RTV_OVERWRITE_RTV                  1
#define TEST_RTV_OVERWRITE_NON_RTV                  1

namespace {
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
                                return PM;
                            }
                        }
                    }
                }
            }
        }
        return NULL;
    }

    bool DisableModelDriverCalls = false;
    void UTLGenerateCBitDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_GetSelfSufficientPropertyManager ("cbit", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (CBIT_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char *pins;
        UTL::BasicVar value;
        const bool rtvFlag;
        const int tc;
    };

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

    bool CheckBooleanStatus(const PinML& pins, bool expected)
    {
        return checkEqual(pins, expected, CBIT.GetBooleanStatus(pins));
    }
}

#if TEST_SETUPINFO
TEST(SetupInfo)
{
    PrintTestName();
    displayPins("AllPins");
}
#endif // TEST_SETUPINFO

#if TEST_NEGATIVE
TEST(Negative)
{
    PrintTestName();

    subTestHeader("Invalid unison variable type of CBit.");
    UTL_DeviceSetupStruct setup;
    setup.UniqueID = 1;
    setup.Action = UTL_DeviceSetupTaskAction::PREP;
    setup.GlobalTransactionCount = 1;

    UTL_DeviceSetupTask task;
    task.TaskEnum = UTL_DeviceSetupTaskEnum::CBit;
    task.Pins = "PG1";
    task.Value = IntS(3);
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("Unsupported task.");
    setup.UniqueID = 2;
    task.TaskEnum = UTL_DeviceSetupTaskEnum::SetVoltage;
    task.Pins = PinML("PG1");
    task.Value = DSCBitM(DS_CBit::Close);
    task.RtvFlag = false;
    task.TransactionCount = 1;
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("Unsupported task action");
    task.TaskEnum = UTL_DeviceSetupTaskEnum::CBit;
    task.Pins = PinML("PG1");
    task.Value = DSCBitM(DS_CBit::Close);
    task.RtvFlag = false;
    task.TransactionCount = 1;
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));

    subTestHeader("Execute when the setup is invalid");
    task.TaskEnum = UTL_DeviceSetupTaskEnum::CBit;
    task.Pins = PinML("PG1");
    task.Value = DSCBitM(DS_CBit::Close);
    task.RtvFlag = false;
    task.TransactionCount = 1;
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    UTL_DeviceSetupTask task2;
    task2.TaskEnum = UTL_DeviceSetupTaskEnum::CBit;
    task2.Pins = PinML("PG3");
    task2.Value = DSCBitM(DS_CBit::Close);
    task2.RtvFlag = false;
    task2.TransactionCount = 1;
    task2.CxtInfo = "CxtInfo NotDefined 2";
    setup.Tasks.push_back(task2);
    UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP);
    setup.Tasks[0].Value = IntM(3);
    setup.Tasks[0].TransactionCount++;
    setup.Tasks[1].Value = IntM(3);
    setup.Tasks[1].TransactionCount++;
    setup.GlobalTransactionCount++;
    NEGATIVE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    NEGATIVE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", false));
    UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_NEGATIVE

#if TEST_ACTIONS
TEST(DeviceSetupActionsTest)
{
    PrintTestName();

    subTestHeader("1: Create test1 data (PREP/EXECUTE), verify HW and caches by reading back.");
    InputTaskData taskData[] = {
        // task (enum)                   pins,                   value,   rtv, tc
        // --------------------------, ------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,  "PG1", DSCBitM(DS_CBit::Open ), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,  "PG3", DSCBitM(DS_CBit::Close), false, 1 },
    };
    UTL_DeviceSetupStruct setup = BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, taskData, sizeof(taskData)/sizeof(InputTaskData));
    CBIT.Close("PG1");
    CBIT.Open("PG3");
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    CHECK(CheckBooleanStatus("PG1", true));
    CHECK(CheckBooleanStatus("PG3", false));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", false));
    CHECK(CheckBooleanStatus("PG3", true));

    subTestHeader("2: Create test1 data (PREP/EXECUTE), verify HW and caches by reading back.");
    InputTaskData taskData2[] = {
        // task (enum)                   pins,                   value,   rtv, tc
        // --------------------------, ------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,  "PG1", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,  "PG3", DSCBitM(DS_CBit::Open ), false, 1 },
    };
    UTL_DeviceSetupStruct setup2 = BuildDeviceSetupStruct(2, UTL_DeviceSetupTaskAction::PREP, 1, taskData2, sizeof(taskData2)/sizeof(InputTaskData));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", true));
    CHECK(CheckBooleanStatus("PG3", false));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", false));
    CHECK(CheckBooleanStatus("PG3", true));

    UTL_DeviceSetupStruct dumpAll(BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::DUMP, 1, NULL, 0));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", dumpAll, UTL_DeviceSetupTaskAction::DUMP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", dumpAll, UTL_DeviceSetupTaskAction::DUMP));
}
#endif // TEST_ACTIONS

#if TEST_EXECUTE_SITES
TEST(DeviceSetupExecuteSitesTest)
{
    PrintTestName();

    InputTaskData data1[] = {
        // task (enum)                   pins,                   value,   rtv, tc
        // --------------------------, ------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,  "PG1", DSCBitM(DS_CBit::Open ), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,  "PG3", DSCBitM(DS_CBit::Close), false, 1 },
    };

    InputTaskData data2[] = {
        // task (enum)                   pins,                   value,   rtv, tc
        // --------------------------, ------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,  "PG1", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,  "PG3", DSCBitM(DS_CBit::Open ), false, 1 },
    };

    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data1, sizeof(data1)/sizeof(InputTaskData)));
    UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(2, UTL_DeviceSetupTaskAction::PREP, 1, data2, sizeof(data2)/sizeof(InputTaskData)));

    subTestHeader("1. Execute the setup2 and check the hardware/cache result");
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::DUMP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", true));
    CHECK(CheckBooleanStatus("PG3", false));

    if (ActiveSites.IsSiteEnabled(SITE_1) && ActiveSites.IsSiteEnabled(SITE_2) && ActiveSites.IsSiteEnabled(SITE_3) && ActiveSites.IsSiteEnabled(SITE_4)) {
        Sites savedSites = ActiveSites;

        subTestHeader("2. Only enable one site and update hardware using setup1.");
        RunTime.SetActiveSites(SITE_3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_4) == false);
        VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::EXECUTE));
        CHECK(CheckBooleanStatus("PG1", false));
        CHECK(CheckBooleanStatus("PG3", true));

        subTestHeader("3. Check other sites are not updated.");
        Sites otherSites;
        otherSites += SITE_1;
        otherSites += SITE_2;
        otherSites += SITE_4;
        RunTime.SetActiveSites(otherSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
        CHECK(CheckBooleanStatus("PG1", true));
        CHECK(CheckBooleanStatus("PG3", false));

        subTestHeader("4. Enable all sites and execute using setup1 data. (All sites now have setup1 data)");
        RunTime.SetActiveSites(savedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
        VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::EXECUTE));
        CHECK(CheckBooleanStatus("PG1", false));
        CHECK(CheckBooleanStatus("PG3", true));
    }

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::CLEAR));
}
#endif // TEST_EXECUTE_SITES

#if TEST_TRANSACTION_COUNT
TEST(DeviceSetupTransactionCountTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // task (enum)                   pins,                    value,   rtv, tc
        // --------------------------, ------,  -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,  "PG1",  DSCBitM(DS_CBit::Open ), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,  "PG3",  DSCBitM(DS_CBit::Close), false, 1 },
    };

    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", false));
    CHECK(CheckBooleanStatus("PG3", true));

    // Update task value, TC and global TC.
    setup.Tasks[1].Value = DSCBitM(DS_CBit::Open);
    setup.Tasks[1].TransactionCount++;
    setup.GlobalTransactionCount++;
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1", false));
    CHECK(CheckBooleanStatus("PG3", false));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
}
#endif // TEST_TRANSACTION_COUNT

#if TEST_RTV_TASK
TEST(DeviceSetupRtvTaskTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // task (enum)                  pins,                   value,   rtv, tc
        // --------------------------, -----, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit, "AllPG", DSCBitM(DS_CBit::Open ), true, 1 },
        { UTL_DeviceSetupTaskEnum::CBit, "PG3", DSCBitM(DS_CBit::Close),  false, 1 },
    };
    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("AllPG", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("AllPG", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG-PG3", false));
    CHECK(CheckBooleanStatus("PG3", true));

    setup.Tasks[0].Value = DSCBitM(DS_CBit::Close);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("AllPG", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG-PG3", true));
    CHECK(CheckBooleanStatus("PG3", true));

    setup.Tasks[0].Value = DSCBitM(DS_CBit::Open);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("AllPG", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG-PG3", false));
    CHECK(CheckBooleanStatus("PG3", true));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("AllPG", setup, UTL_DeviceSetupTaskAction::CLEAR));
}
#endif // TEST_RTV_TASK

#if TEST_NON_RTV_OVERWRITE_RTV
TEST(DeviceSetupNonRtvOverwriteRtvTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // task (enum)                        pins,                   value,   rtv, tc
        // --------------------------, -----------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,     "AllPG", DSCBitM(DS_CBit::Close),  true, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG1", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG2", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG4", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG5", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG6", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,   "PG7+PG8", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit, "P003+P009", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,      "P039", DSCBitM(DS_CBit::Close), false, 1 },
    };
    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG", true));

    setup.Tasks[0].Value = DSCBitM(DS_CBit::Open);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG-PG3", true));
    CHECK(CheckBooleanStatus("PG3", false));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
}
#endif // TEST_NON_RTV_OVERWRITE_RTV

#if TEST_RTV_OVERWRITE_NON_RTV
TEST(DeviceSetupRtvOverwriteNonRtvTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // task (enum)                        pins,                   value,   rtv, tc
        // --------------------------, -----------, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CBit,     "AllPG", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG1", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG2", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG4", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG5", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,       "PG6", DSCBitM(DS_CBit::Close),  true, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,   "PG7+PG8", DSCBitM(DS_CBit::Close),  true, 1 },
        { UTL_DeviceSetupTaskEnum::CBit, "P003+P009", DSCBitM(DS_CBit::Close), false, 1 },
        { UTL_DeviceSetupTaskEnum::CBit,      "P039", DSCBitM(DS_CBit::Close),  true, 1 },
    };
    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG", true));

    setup.Tasks[5].Value = DSCBitM(DS_CBit::Open);
    setup.Tasks[6].Value = DSCBitM(DS_CBit::Open);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("AllPG-PG6-PG7-PG8", true));
    CHECK(CheckBooleanStatus("PG6+PG7+PG8", false));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
}
#endif // TEST_RTV_OVERWRITE_NON_RTV
