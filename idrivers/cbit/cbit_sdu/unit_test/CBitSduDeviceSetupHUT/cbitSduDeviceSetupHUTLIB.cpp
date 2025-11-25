//-----------------------------------------------------------------------------
// CBit cbitSduDeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "dev/UTLDeviceSetupSupport.h"
#include "unit_test/UnitTestDebug.h"
#include "UNO_DeviceSetupEnums.h"

using namespace UT_DEBUG;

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
        BoolM1D statusM1D;
        CBIT.ReadBooleanStatus(pins, statusM1D, UTL_VOID);
        return checkEqual(pins, expected, statusM1D);
    }
}

TEST(SetupInfo)
{
    PrintTestName();
    displayPins("AllPins");
}

TEST(DeviceSetupExecuteSitesTest)
{
    PrintTestName();

    InputTaskData data1[] = {
        // taskEnum                     , pins             , value                  , rtv  , tc
        // -----------------------------, -----------------, -----------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::CBit, "PG1+PG2+PG5+PG6", DSCBitM(DS_CBit::Open ), false, 1 },
        {  UTL_DeviceSetupTaskEnum::CBit, "PG3+PG4+PG7+PG8", DSCBitM(DS_CBit::Close), false, 1 },
    };

    InputTaskData data2[] = {
        // taskEnum                     , pins             , value                  , rtv  , tc
        // -----------------------------, -----------------, -----------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::CBit, "PG1+PG2+PG5+PG6", DSCBitM(DS_CBit::Close), false, 1 },
        {  UTL_DeviceSetupTaskEnum::CBit, "PG3+PG4+PG7+PG8", DSCBitM(DS_CBit::Open ), false, 1 },
    };

    UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data1, sizeof(data1)/sizeof(InputTaskData)));
    UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(2, UTL_DeviceSetupTaskAction::PREP, 1, data2, sizeof(data2)/sizeof(InputTaskData)));

    subTestHeader("1. Execute the setup2 and check the hardware/cache result");
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", true));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", false));

    if (ActiveSites.IsSiteEnabled(SITE_1) && ActiveSites.IsSiteEnabled(SITE_2) && ActiveSites.IsSiteEnabled(SITE_3) && ActiveSites.IsSiteEnabled(SITE_4)) {
        Sites savedSites = ActiveSites;

        subTestHeader("2. Only enable one site and update hardware using setup1.");
        RunTime.SetActiveSites(SITE_3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_4) == false);
        VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::EXECUTE));
        CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
        CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));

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
        CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", true));
        CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", false));

        subTestHeader("4. Enable all sites and execute using setup1 data. (All sites now have setup1 data)");
        RunTime.SetActiveSites(savedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_4) == true);
        VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::EXECUTE));
        CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
        CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));
    }

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup1, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup2, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupTransactionCountTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // taskEnum                     , pins             , value                  , rtv  , tc
        // -----------------------------, -----------------, -----------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::CBit, "PG1+PG2+PG5+PG6", DSCBitM(DS_CBit::Open ), false, 1 },
        {  UTL_DeviceSetupTaskEnum::CBit, "PG3+PG4+PG7+PG8", DSCBitM(DS_CBit::Close), false, 1 },
    };

    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));

    // Update task value, TC without global TC update.
    setup.Tasks[0].Value = DSCBitM(DS_CBit::Close);
    setup.Tasks[0].TransactionCount++;
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));

    // The task value has been updated, but now update global TC.
    setup.Tasks[1].Value = DSCBitM(DS_CBit::Open);
    setup.Tasks[1].TransactionCount++;
    setup.GlobalTransactionCount++;
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", true));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", false));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
}

TEST(DeviceSetupRtvTaskTest)
{
    PrintTestName();

    InputTaskData data[] = {
        // taskEnum                     , pins             , value                  , rtv  , tc
        // -----------------------------, -----------------, -----------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::CBit, "PG1+PG2+PG5+PG6", DSCBitM(DS_CBit::Open ), false, 1 },
        {  UTL_DeviceSetupTaskEnum::CBit, "PG3+PG4+PG7+PG8", DSCBitM(DS_CBit::Close), true,  1 },
    };
    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, data, sizeof(data)/sizeof(InputTaskData)));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));

    setup.Tasks[1].Value = DSCBitM(DS_CBit::Open);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", false));

    setup.Tasks[0].Value = DSCBitM(DS_CBit::Close);
    setup.Tasks[1].Value = DSCBitM(DS_CBit::Close);
    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckBooleanStatus("PG1+PG2+PG5+PG6", false));
    CHECK(CheckBooleanStatus("PG3+PG4+PG7+PG8", true));

    VERBOSE(UTLGenerateCBitDeviceSetupEvent("PG1", setup, UTL_DeviceSetupTaskAction::CLEAR));
}
