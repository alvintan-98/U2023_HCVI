//-----------------------------------------------------------------------------
// Digital GX1DeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLDeviceSetupSupport.h"
#include <limits>
#include "support_lib/gx_digital/cal_support/GXModesCache.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/waveform_compile/GX_WFCompiler.h"   // WFCompilerManager
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "unit_test/UnitTestDebug.h"                                 // /vobs/sys/include/unit_test/UnitTestDebug.h
#include "UNO_DeviceSetupEnums.h"
#include "UTL_ModelInterface.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace std;
using namespace GX;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;

#if 1
#define invalidMeasure  -NAN
#else
#define invalidMeasure  9999
#endif

namespace {
    int UniqueId;
    double patternFrequency = 1e+5;
    double patternPeriod = 1 / patternFrequency;

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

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

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char *pins;
        UTL::BasicVar value;
        const bool rtvFlag;
        const int tc;
    };

    bool DisableModelDriverCalls(false);
    void UTLGenerateDigitalDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        if (!pins.ValidGroup()) {
            // Pattern task do not need pins to pass in
            deviceSetup.Action = newAction;
            UTL_DeviceSetup_Pattern(pins, deviceSetup);
            return;
        }

        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_GetSelfSufficientPropertyManager (DIGITAL_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (DIGITAL_PR_DEVICE_SETUP, pins, deviceSetup);
    }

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

    void PrepDigital (PinML Pins, PinML ForceFailPins)
    {
        TMResultM local_result = TM_PASS;
    
        DIGITAL.SetVil (Pins, 0.1_V);
        DIGITAL.SetVih (Pins, 2.9_V);
        DIGITAL.SetVol (Pins, 1.1_V);
        DIGITAL.SetVoh (Pins, 1.9_V);
        DIGITAL.SetVref (Pins, 1.55_V);
        if ((ForceFailPins != UTL_VOID) && (ActiveSites.IsSiteEnabled(SITE_2))) {
            FloatM fail_val = 1.1_V;
            fail_val[SITE_2] = -1_V;
            DIGITAL.SetVol (ForceFailPins, fail_val);
        }
    }

    void presetModeState(const UTL::PinML &pins)
    {
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
    }

    unsigned short convertVoltToHex(double voltage, double lsb)
    {
        const double voltageOffsetForZero = -1.4;
        return (((voltage - voltageOffsetForZero)/lsb) + 0.5);
    }

    bool CheckVil(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, DRL_REF_VAL_LSB);
        // cout << "CheckVil(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "DRL_REF", DRL_REF, DRL_REF_VAL, DRL_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVil(pins), 0.01);
    }

    bool CheckVih(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, DRH_REF_VAL_LSB);
        // cout << "CheckVih(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "DRH_REF", DRH_REF, DRH_REF_VAL, DRH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVih(pins), 0.01);
    }

    bool CheckVol(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, CMPL_TH_REF_VAL_LSB);
        // cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "CMPL_TH_REF", CMPL_TH_REF, CMPL_TH_REF_VAL, CMPL_TH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVol(pins), 0.01);
    }

    bool CheckVoh(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, CMPH_TH_REF_VAL_LSB);
        // cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "CMPH_TH_REF", CMPH_TH_REF, CMPH_TH_REF_VAL, CMPH_TH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVoh(pins), 0.01);
    }

    bool CheckRlv(const UTL::PinML &pins, double value)
    {
        static const int RESISTOR_LOAD_COUNT = 4;
        struct RlvRes
        {
            double rlv;
            unsigned int res_bits;
        };
        const RlvRes rlv_res[RESISTOR_LOAD_COUNT] =
        {
            {680.0,    0x0009},
            {820.0,    0x000A},
            {1000.0,   0x000B},
            {4200.0,   0x000C}
        };

        int expect(rlv_res[RESISTOR_LOAD_COUNT-1].res_bits);
        for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
            if (value <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
                expect = rlv_res[i].res_bits;
                break;
            }
        }

        // cout << "CheckRlv(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "RLOAD_VAL", RLOAD_VAL, RLOAD_VAL_RES, RLOAD_VAL_RES_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetRlv(pins), 0.01);
    }

    bool CheckVref(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, VTERM_REF_VAL_LSB);
        // cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "VTERM_REF", VTERM_REF, VTERM_REF_VAL, VTERM_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVref(pins), 0.01);
    }

    bool CheckDriveMode(const UTL::PinML &pins, DIGITAL_DRV_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetDriveMode(pins));
    }

    bool CheckCmpMode(const UTL::PinML &pins, DIGITAL_CMP_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetCompareMode(pins));
    }

    bool CheckLoadMode(const UTL::PinML &pins, DIGITAL_LOAD_MODE value)
    {
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetLoadMode(pins));
    }

    bool CheckDriveState(const UTL::PinML &pins, DIGITAL_DRV_STATE value)
    {
        // DriveState can only validate Cache, the register should be verified on hardware
        return UT_DEBUG::checkEqual(pins, value, DIGITAL.GetDriveState(pins));
    }

    bool CheckCmpState(const UTL::PinML& pins, DIGITAL_CMP_STATE expectedState)
    {
        DigitalCmpStateM1D cmpState;
        DIGITAL.ReadCompareState(pins, cmpState, expectedState);
        return UT_DEBUG::checkEqual(pins, expectedState, cmpState);
    }

    static utl_HWAttr &GetGXHWAttrFilter()
    {
        return GX::GXDigitalSupport::GetGXHWAttrFilter();
    }

    int32 getTotalCycleCountFunc(const PinML& pins, const int32 simVal)
    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.SetFilter(GetGXHWAttrFilter());
        const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
        int32 val = reg.read(regAddr);
        if (UT_DEBUG::isSim()) val = simVal;
        return val;
    }

    void resetDCLState(const PinML& pins)
    {
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetCompareMode(pins, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetDriveState(pins, DIGITAL_DRV_STATE_OFF);
    }
}

// ---------------------------------------------------------------------------

// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 0;

    displayPins("ALLPins");
}

// ---------------------------------------------------------------------------

TEST(LevelsTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 50;

    InputTaskData levelsSetup[] = {
        //                     taskEnum,    pins,            value,   rtv, tc
        // ----------------------------,  ------, ----------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG1", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG1", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG2", FloatM(  "2.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG2", FloatM(  "3.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG3", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG3", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG4", FloatM(  "0.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG4", FloatM(  "1.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG5", FloatM(  "2.6V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG5", FloatM(  "0.1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG6", FloatM(  "2.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG6", FloatM(  "2.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG7", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG7", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG8", FloatM(  "1.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG8", FloatM(  "1.3V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref,   "PG9", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG9", FloatM(  "1.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG9", FloatM(  "0.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,  "PG10", FloatM(    "2V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Rlv,  "PG11", FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref,  "PG11", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,  "PG11", FloatM(  "2.1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,  "PG11", FloatM(  "1.5V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,  "PG12", FloatM(    "2V"), false, 1 }
    };

    InputTaskData pinModeSetup[] = {
        //                            taskEnum,    pins,                                   value,   rtv, tc
        // -----------------------------------,  ------, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG1",        DSDriveModeM(DS_DriveMode::High), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,   "PG2", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG2",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,   "PG2",         DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG3",         DSDriveModeM(DS_DriveMode::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,   "PG4", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG4",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,   "PG4",         DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,   "PG5", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG5",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,   "PG5",         DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG6",         DSDriveModeM(DS_DriveMode::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,   "PG7", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG7",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,   "PG7",         DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,   "PG8",        DSDriveModeM(DS_DriveMode::High), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,   "PG9",           DSLoadModeM(DS_LoadMode::VTT), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,   "PG9", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG10",        DSDriveModeM(DS_DriveMode::High), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG11",         DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG11", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG12",        DSDriveModeM(DS_DriveMode::High), false, 1 },
    };

    UTL_DeviceSetupStruct levelsDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup, sizeof(levelsSetup) / sizeof(InputTaskData));
    UTL_DeviceSetupStruct pinModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    CHECK(CheckVih("PG1", 3));
    CHECK(CheckVil("PG3", 1));
    CHECK(CheckVoh("PG5", 2.6));
    CHECK(CheckVol("PG7", 1));
    CHECK(CheckVref("PG9", 0));
    CHECK(CheckRlv("PG11", 680));

    DIGITAL.Connect("ALLPins", DIGITAL_DCL_TO_DUT);
    CHECK(CheckCmpState(PinML("PG2"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG4"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG5"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG7"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG9"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_FLOAT));

    Breakpoint("Vih test");
    DIGITAL.SetVoh(PinML("PG2"), 2.7_V);
    CHECK(CheckCmpState(PinML("PG2"), DIGITAL_CMP_STATE_HIGH));

    Breakpoint("Vil test");
    DIGITAL.SetVol(PinML("PG4"), 1.3_V);
    CHECK(CheckCmpState(PinML("PG4"), DIGITAL_CMP_STATE_LOW));

    Breakpoint("Voh test");
    DIGITAL.SetVil(PinML("PG6"), 2.9_V);
    CHECK(CheckCmpState(PinML("PG5"), DIGITAL_CMP_STATE_HIGH));

    Breakpoint("Vol test");
    DIGITAL.SetVih(PinML("PG8"), 0.7);
    CHECK(CheckCmpState(PinML("PG7"), DIGITAL_CMP_STATE_LOW));

    Breakpoint("Vref test");
    DIGITAL.SetVih(PinML("PG10"), 3);
    CHECK(CheckCmpState(PinML("PG9"), DIGITAL_CMP_STATE_HIGH));

    Breakpoint("Rlv test");
    DIGITAL.SetVih(PinML("PG12"), 3);
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_HIGH));
    DIGITAL.SetRlv(PinML("PG11"), 1_kOhm);
    DIGITAL.SetVoh(PinML("PG11"), 2.6);
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_HIGH));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    DIGITAL.Disconnect("ALLPins", DIGITAL_DCL_TO_DUT);
}

// ---------------------------------------------------------------------------

TEST(LevelsWithRtvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 100;

    InputTaskData levelsSetup[] = {
        //                     taskEnum,    pins,            value,   rtv, tc
        // ----------------------------,  ------, ----------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG1", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG1", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG2", FloatM(  "2.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG2", FloatM(  "3.3V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG3", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG3", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG4", FloatM(  "0.7V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG4", FloatM(  "1.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG5", FloatM(  "2.6V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG5", FloatM(  "0.1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG6", FloatM(  "2.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG6", FloatM(  "2.3V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG7", FloatM(    "1V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG7", FloatM(    "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,   "PG8", FloatM(  "1.9V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil,   "PG8", FloatM(  "1.3V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref,   "PG9", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,   "PG9", FloatM(  "1.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,   "PG9", FloatM(  "0.7V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,  "PG10", FloatM(    "2V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Rlv,  "PG11", FloatM("680Ohm"),  true, 1 },
        { UTL_DeviceSetupTaskEnum::Vref,  "PG11", FloatM(    "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Voh,  "PG11", FloatM(  "2.1V"),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::Vol,  "PG11", FloatM(  "1.5V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih,  "PG12", FloatM(    "2V"),  true, 1 }
    };

    InputTaskData pinModeSetup[] = {
        //                            taskEnum,   pins,                                   value,   rtv, tc
        // -----------------------------------, ------, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG1", DSDriveModeM(DS_DriveMode::High)       , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG2", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG2", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG2", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG3", DSDriveModeM(DS_DriveMode::Low)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG4", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG4", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG4", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG5", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG5", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG5", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG6", DSDriveModeM(DS_DriveMode::Low)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG7", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG7", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG7", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG8", DSDriveModeM(DS_DriveMode::High)       , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG9", DSLoadModeM(DS_LoadMode::VTT)          , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG9", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG10", DSDriveModeM(DS_DriveMode::High)       , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG11", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG11", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG12", DSDriveModeM(DS_DriveMode::High)       , false, 1 },
    };

    UTL_DeviceSetupStruct levelsDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, levelsSetup, sizeof(levelsSetup) / sizeof(InputTaskData));
    UTL_DeviceSetupStruct pinModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    CHECK(CheckVih("PG1", 3));
    CHECK(CheckVil("PG3", 1));
    CHECK(CheckVoh("PG5", 2.6));
    CHECK(CheckVol("PG7", 1));
    CHECK(CheckVref("PG9", 0));
    CHECK(CheckRlv("PG11", 680));

    DIGITAL.Connect("ALLPins", DIGITAL_DCL_TO_DUT);
    CHECK(CheckCmpState(PinML("PG2"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG4"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG5"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG7"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG9"), DIGITAL_CMP_STATE_FLOAT));
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_FLOAT));

    levelsDeviceSetup.Tasks[3].Value = FloatM("2.7V");   // VOH of PG2
    levelsDeviceSetup.Tasks[6].Value = FloatM("1.3V");   // VOL of PG4
    levelsDeviceSetup.Tasks[11].Value = FloatM("2.9V");  // VIL of PG6
    levelsDeviceSetup.Tasks[14].Value = FloatM("0.7V");  // VIH of PG8
    levelsDeviceSetup.Tasks[19].Value = FloatM("3V");    // VIH of PG10
    levelsDeviceSetup.Tasks[20].Value = FloatM("1kOhm"); // RLV of PG11
    levelsDeviceSetup.Tasks[22].Value = FloatM("2.6V");  // VOH of PG11
    levelsDeviceSetup.Tasks[24].Value = FloatM("3V");    // VIH of PG12
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    CHECK(CheckCmpState(PinML("PG2"), DIGITAL_CMP_STATE_HIGH));
    CHECK(CheckCmpState(PinML("PG4"), DIGITAL_CMP_STATE_LOW));
    CHECK(CheckCmpState(PinML("PG5"), DIGITAL_CMP_STATE_HIGH));
    CHECK(CheckCmpState(PinML("PG7"), DIGITAL_CMP_STATE_LOW));
    CHECK(CheckCmpState(PinML("PG9"), DIGITAL_CMP_STATE_HIGH));
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_HIGH));
    CHECK(CheckCmpState(PinML("PG11"), DIGITAL_CMP_STATE_HIGH));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", levelsDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    DIGITAL.Disconnect("ALLPins", DIGITAL_DCL_TO_DUT);
}

// ---------------------------------------------------------------------------

TEST(PinModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 150;

    PinML ALLPins("ALLPins");
    presetModeState(ALLPins);
    DIGITAL.Connect(ALLPins, DIGITAL_DCL_TO_DUT);

    InputTaskData pinModeSetup[] = {
        //                            taskEnum,   pins,                                   value,   rtv, tc
        // -----------------------------------, ------, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG1", DSDriveModeM(DS_DriveMode::Pattern)    , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG1", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG1", DSLoadModeM(DS_LoadMode::Off)          , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG2", DSDriveModeM(DS_DriveMode::Low)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG2", DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG2", DSLoadModeM(DS_LoadMode::Off)          , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG3", DSDriveModeM(DS_DriveMode::High)       , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG3", DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG3", DSLoadModeM(DS_LoadMode::Off)          , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG4", DSDriveModeM(DS_DriveMode::On)         , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG4", DSCompareModeM(DS_CompareMode::Mask)   , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG4", DSLoadModeM(DS_LoadMode::Off)          , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG5", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG5", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG5", DSLoadModeM(DS_LoadMode::VTT)          , false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG6", DSDriveModeM(DS_DriveMode::Off)        , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG6", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG6", DSLoadModeM(DS_LoadMode::Rload)        , false, 1 },
    };

    UTL_DeviceSetupStruct pinModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    CHECK(CheckDriveMode("PG1", DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckCmpMode  ("PG1", DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode ("PG1", DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode("PG2", DIGITAL_DRV_MODE_LOW));
    CHECK(CheckCmpMode  ("PG2", DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode ("PG2", DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode("PG3", DIGITAL_DRV_MODE_HIGH));
    CHECK(CheckCmpMode  ("PG3", DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode ("PG3", DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode("PG4", DIGITAL_DRV_MODE_ON));
    CHECK(CheckCmpMode  ("PG4", DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode ("PG4", DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode("PG5", DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode  ("PG5", DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode ("PG5", DIGITAL_LD_MODE_VTT));
    CHECK(CheckDriveMode("PG6", DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode  ("PG6", DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode ("PG6", DIGITAL_LD_MODE_RLOAD));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("PG1", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    resetDCLState(ALLPins);
}

// ---------------------------------------------------------------------------

TEST(PinModeHighLowTest)
{
    /* Test DriveMode in High and Low Mode */
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 200;

    PinML DigitalOddPinA("P046");
    PinML DigitalOddPinB("P048");
    PinML DigitalPin(DigitalOddPinA + DigitalOddPinB);
    PinML PPMUEvenPinA("P047");
    PinML PPMUEvenPinB("P049");
    PinML PPMUPin(PPMUEvenPinA + PPMUEvenPinB);
    DIGITAL.Connect(DigitalPin, DIGITAL_DCL_TO_DUT);
    VI.Connect(PPMUPin, VI_TO_DUT, VI_MODE_VM);

    InputTaskData pinLevelSetup[] = {
        //                     taskEnum,   pins,               value,   rtv, tc
        // ----------------------------, ------, -------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vih, "P046",  FloatM(      "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P046",  FloatM(      "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih, "P048",  FloatM(    "1.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P048",  FloatM(    "1.3V"), false, 1 },
    };

    UTL_DeviceSetupStruct pinLevelDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinLevelSetup, sizeof(pinLevelSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLevel");

    // Test DriveMode in HIGH mode
    InputTaskData pinModeSetup[] = {
        //                            taskEnum,         pins,                            value,   rtv, tc
        // -----------------------------------, ------------, --------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::High), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeHighDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveMode to High");

    FloatM1D result;
    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 3.0_V);
    checkClose(PPMUEvenPinA, 3_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.9_V);
    checkClose(PPMUEvenPinB, 1.9_V, result, 0.1);

    // Test DriveMode in LOW mode
    InputTaskData pinModeSetup2[] = {
        //                            taskEnum,         pins,                            value,   rtv, tc
        // -----------------------------------, ------------, --------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048",  DSDriveModeM(DS_DriveMode::Low), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeLowDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup2, sizeof(pinModeSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveMode to Low");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 0.0_V);
    checkClose(PPMUEvenPinA, 0_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.3_V);
    checkClose(PPMUEvenPinB, 1.3_V, result, 0.1);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_LOW));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));

    VI.Disconnect(PPMUPin);
    resetDCLState(DigitalPin);
}

// ---------------------------------------------------------------------------

TEST(PinStateHighLowTest)
{
    /* Test DriveState in HIGH and LOW state when DriveMode is ON mode */
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 250;

    PinML DigitalOddPinA("P046");
    PinML DigitalOddPinB("P048");
    PinML DigitalPin(DigitalOddPinA + DigitalOddPinB);
    PinML PPMUEvenPinA("P047");
    PinML PPMUEvenPinB("P049");
    PinML PPMUPin(PPMUEvenPinA + PPMUEvenPinB);

    DIGITAL.Connect(DigitalPin, DIGITAL_DCL_TO_DUT);
    VI.Connect(PPMUPin, VI_TO_DUT, VI_MODE_VM);

    InputTaskData pinLevelSetup[] = {
        //                     taskEnum,   pins,               value,   rtv, tc
        // ----------------------------, ------, -------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vih, "P046",  FloatM(      "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P046",  FloatM(      "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih, "P048",  FloatM(    "1.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P048",  FloatM(    "1.3V"), false, 1 },
    };

    UTL_DeviceSetupStruct pinLevelDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinLevelSetup, sizeof(pinLevelSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLevel");

    // Test DriveState in HIGH state
    InputTaskData pinModeStateSetup[] = {
        //                            taskEnum,         pins,                              value,   rtv, tc
        // -----------------------------------, ------------, ----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048",     DSDriveModeM(DS_DriveMode::On), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048", DSDriveStateM(DS_DriveState::High), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeStateHighDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeStateSetup, sizeof(pinModeStateSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveState to High");

    FloatM1D result;
    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 3.0_V);
    checkClose(PPMUEvenPinA, 3_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.9_V);
    checkClose(PPMUEvenPinB, 1.9_V, result, 0.1);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_ON));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_HIGH));

    // Test DriveState in LOW state
    InputTaskData pinModeStateSetup2[] = {
        //                            taskEnum,         pins,                             value,   rtv, tc
        // -----------------------------------, ------------, ---------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048",    DSDriveModeM(DS_DriveMode::On), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048", DSDriveStateM(DS_DriveState::Low), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeStateLowDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeStateSetup2, sizeof(pinModeStateSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveState to Low");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 0.0_V);
    checkClose(PPMUEvenPinA, 0_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.3_V);
    checkClose(PPMUEvenPinB, 1.3_V, result, 0.1);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_ON));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_LOW));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));

    VI.Disconnect(PPMUPin);
    resetDCLState(DigitalPin);
}

// ---------------------------------------------------------------------------

TEST(PinStateHighLowModePatternTest)
{
    /* Test DriveState in HIGH and LOW state when DriveMode is PATTERN  mode */
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 300;

    PinML DigitalOddPinA("P046");
    PinML DigitalOddPinB("P048");
    PinML DigitalPin(DigitalOddPinA + DigitalOddPinB);
    PinML PPMUEvenPinA("P047");
    PinML PPMUEvenPinB("P049");
    PinML PPMUPin(PPMUEvenPinA + PPMUEvenPinB);

    DIGITAL.Connect(DigitalPin, DIGITAL_DCL_TO_DUT);
    VI.Connect(PPMUPin, VI_TO_DUT, VI_MODE_VM);

    InputTaskData pinLevelSetup[] = {
        //                     taskEnum,   pins,               value,   rtv, tc
        // ----------------------------, ------, -------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Vih, "P046",  FloatM(      "3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P046",  FloatM(      "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vih, "P048",  FloatM(    "1.9V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Vil, "P048",  FloatM(    "1.3V"), false, 1 },
    };

    UTL_DeviceSetupStruct pinLevelDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinLevelSetup, sizeof(pinLevelSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLevel");

    // Test DriveState in HIGH state
    InputTaskData pinModeStateSetup[] = {
        //                            taskEnum,         pins,                               value,   rtv, tc
        // -----------------------------------, ------------, -----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048",  DSDriveStateM(DS_DriveState::High), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeStateHighDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeStateSetup, sizeof(pinModeStateSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveState to High");

    FloatM1D result;
    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 3.0_V);
    checkClose(PPMUEvenPinA, 3_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.9_V);
    checkClose(PPMUEvenPinB, 1.9_V, result, 0.1);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_HIGH));

    // Test DriveState in LOW state
    InputTaskData pinModeStateSetup2[] = {
        //                            taskEnum,         pins,                               value,   rtv, tc
        // -----------------------------------, ------------, -----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048",   DSDriveStateM(DS_DriveState::Low), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeStateLowDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeStateSetup2, sizeof(pinModeStateSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetDriveState to Low");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 0.0_V);
    checkClose(PPMUEvenPinA, 0_V, result, 0.1);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.3_V);
    checkClose(PPMUEvenPinB, 1.3_V, result, 0.1);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_LOW));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateHighDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeStateLowDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));

    VI.Disconnect(PPMUPin);
    resetDCLState(DigitalPin);
}

// ---------------------------------------------------------------------------

TEST(PinLoadModeTest)
{
    /* Test LoadMode in VTT and RLOAD mode when DriveMode is OFF mode or DriveMode is PATTERN mode with DriveState is OFF state */
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 350;

    PinML DigitalOddPinA("P046");
    PinML DigitalOddPinB("P048");
    PinML DigitalPin(DigitalOddPinA + DigitalOddPinB);
    PinML PPMUEvenPinA("P047");
    PinML PPMUEvenPinB("P049");
    PinML PPMUPin(PPMUEvenPinA + PPMUEvenPinB);

    DIGITAL.Connect(DigitalPin, DIGITAL_DCL_TO_DUT);
    VI.Connect(PPMUPin, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ForceV(PPMUPin, 1.5_V);

    InputTaskData pinLevelSetup[] = {
        //                     taskEnum,   pins,               value,   rtv, tc
        // ----------------------------, ------, -------------------, -----, --
        { UTL_DeviceSetupTaskEnum::Vref, "P046",  FloatM(      "0V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Rlv, "P046",  FloatM(  "680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref, "P048",  FloatM(    "0.3V"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Rlv, "P048",  FloatM( "1000Ohm"), false, 1 },
    };

    UTL_DeviceSetupStruct pinLevelDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinLevelSetup, sizeof(pinLevelSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLevel");

    // Test LoadMode in Vtt Mode
    InputTaskData pinModeVttSetup[] = {
        //                            taskEnum,         pins,                           value,   rtv, tc
        // -----------------------------------, ------------, -------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "P046+P048", DSLoadModeM(DS_LoadMode::VTT)  , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeVttDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeVttSetup, sizeof(pinModeVttSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLoadModeto Vtt");

    FloatM1D result;
    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 30_mA);
    checkClose(PPMUEvenPinA, 30_mA, result, 0.01);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 24_mA);
    checkClose(PPMUEvenPinB, 24_mA, result, 0.01);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_OFF));
    CHECK(CheckLoadMode(DigitalPin, DIGITAL_LD_MODE_VTT));

    // Test LoadMode in Rload Mode
    InputTaskData pinModeRloadSetup[] = {
        //                            taskEnum,         pins,                           value,   rtv, tc
        // -----------------------------------, ------------, -------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "P046+P048", DSLoadModeM(DS_LoadMode::Rload), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeRloadDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeRloadSetup, sizeof(pinModeRloadSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLoadModeto Rload");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 2.2_mA);
    checkClose(PPMUEvenPinA, 2.2_mA, result, 0.01);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.2_mA);
    checkClose(PPMUEvenPinB, 1.2_mA, result, 0.01);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_OFF));
    CHECK(CheckLoadMode(DigitalPin, DIGITAL_LD_MODE_RLOAD));

    // Test LoadMode in Vtt Mode
    InputTaskData pinModeVttSetup2[] = {
        //                            taskEnum,         pins,                               value,   rtv, tc
        // -----------------------------------, ------------, -----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048", DSDriveStateM(DS_DriveState::Off)  , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "P046+P048", DSLoadModeM(DS_LoadMode::VTT)      , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeVttDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeVttSetup2, sizeof(pinModeVttSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLoadModeto Vtt");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 30_mA);
    checkClose(PPMUEvenPinA, 30_mA, result, 0.01);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 24_mA);
    checkClose(PPMUEvenPinB, 24_mA, result, 0.01);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_OFF));
    CHECK(CheckLoadMode(DigitalPin, DIGITAL_LD_MODE_VTT));

    // Test LoadMode in Rload Mode
    InputTaskData pinModeRloadSetup2[] = {
        //                            taskEnum,         pins,                               value,   rtv, tc
        // -----------------------------------, ------------, -----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P046+P048", DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "P046+P048", DSDriveStateM(DS_DriveState::Off)  , false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "P046+P048", DSLoadModeM(DS_LoadMode::Rload)    , false, 1 },
    };
    UTL_DeviceSetupStruct pinModeRloadDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeRloadSetup2, sizeof(pinModeRloadSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    Breakpoint("SetLoadModeto Rload");

    VI.StartMeasure(PPMUEvenPinA, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinA, result, 2.2_mA);
    checkClose(PPMUEvenPinA, 2.2_mA, result, 0.01);
    VI.StartMeasure(PPMUEvenPinB, VI_MEASURE_I, VI_MEASURE_AVERAGE);
    VI.ReadMeasureAverage(PPMUEvenPinB, result, 1.2_mA);
    checkClose(PPMUEvenPinB, 1.2_mA, result, 0.01);
    CHECK(CheckDriveMode(DigitalPin, DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(DigitalPin, DIGITAL_DRV_STATE_OFF));
    CHECK(CheckLoadMode(DigitalPin, DIGITAL_LD_MODE_RLOAD));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinLevelDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeVttDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(DigitalPin, pinModeRloadDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));

    VI.Disconnect(PPMUPin);
    resetDCLState(DigitalPin);
}

// ---------------------------------------------------------------------------

TEST(PinDriveModePatternTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 400;

    PinML Pins("DIG1Pins");
    PinML TestPins("P048+P049+P050+P051");
    StringS PatternName("Pat0");
    int CycleCounterNum = 234;

    UnitTestSetupObjects setupObjects("DIGTest__0", "Mask1", "DIGSetup1", "diag_levels");
    RunTime.GetActivePatternSetup().SetActivePins(TestPins);
    CHECK(setupObjects.Valid());
    DIGITAL.Connect(Pins, DIGITAL_DCL_TO_DUT);

    Breakpoint("BeforeTest");

    // DIGITAL.SetDriveMode(PATTERN);
    InputTaskData pinModeSetup[] = {
        //                            taskEnum,                   pins,                               value,   rtv, tc
        // -----------------------------------, ----------------------, -----------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P048+P049+P050+P051", DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    // Set the TestPins as active pins for functional failure
    PatternSetup ActivePatSetup = RunTime.GetActivePatternSetup();
    if (ActivePatSetup.Valid()) {
        ActivePatSetup.SetActivePins(Pins);
    }

    {
        // Perform pattern execution (expect pass)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Set DriveMode to HIGH
    InputTaskData pinModeHighSetup[] = {
        //                            taskEnum,                   pins,                            value,   rtv, tc
        // -----------------------------------, ----------------------, --------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P048+P049+P050+P051", DSDriveModeM(DS_DriveMode::High), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeHighDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeHighSetup, sizeof(pinModeHighSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fail on TestPins[except 1st])
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        ExpectFailCount.SetValue(0, 4);
        ExpectFailCount.SetValue(1, 175);
        ExpectFailCount.SetValue(2, 2);
        ExpectFailCount.SetValue(3, 176);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        if (UT_DEBUG::isSim()) FailCount = ExpectFailCount;
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    // Set DriveMode to LOW
    InputTaskData pinModeLowSetup[] = {
        //                            taskEnum,                   pins,                            value,   rtv, tc
        // -----------------------------------, ----------------------, --------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "P048+P049+P050+P051",  DSDriveModeM(DS_DriveMode::Low), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeLowDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeLowSetup, sizeof(pinModeLowSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect pass)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        ExpectFailCount.SetValue(0, 20);
        ExpectFailCount.SetValue(1, 32);
        ExpectFailCount.SetValue(2, 19);
        ExpectFailCount.SetValue(3, 31);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        if (UT_DEBUG::isSim()) FailCount = ExpectFailCount;
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Set DriveMode to PATTERN again to passing all pins
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent("P048+P049+P050+P051", pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fail on TestPins)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeHighDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeLowDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));

    resetDCLState(Pins);
}

// ---------------------------------------------------------------------------

TEST(PinCompareModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 450;

    PinML Pins("DIG1Pins");
    PinML TestPins("P001+P003+P005");
    StringS PatternName("Pat0");
    int CycleCounterNum = 234;

    UnitTestSetupObjects setupObjects("DIGTest__0", "Mask1", "DIGSetup1", "diag_levels");
    RunTime.GetActivePatternSetup().SetActivePins(TestPins);
    CHECK(setupObjects.Valid());
    DIGITAL.Connect(Pins, DIGITAL_DCL_TO_DUT);

    Breakpoint("BeforeTest");

    // Set the levels to passing on all pins
    PrepDigital (Pins, UTL_VOID);
    // Set the TestPins as active pins for functional failure
    PatternSetup ActivePatSetup = RunTime.GetActivePatternSetup();
    if (ActivePatSetup.Valid()) {
        ActivePatSetup.SetActivePins(TestPins);
    }

    {
        // Perform pattern execution (expect pass)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Update the levels to make TestPins fail
    PrepDigital (Pins, TestPins);

    {
        // Perform pattern execution (expect fail on TestPins)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        ExpectFailCount[SITE_2][0] = 176;
        ExpectFailCount[SITE_2][1] = 176;
        ExpectFailCount[SITE_2][2] = 178;
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        if (UT_DEBUG::isSim()) FailCount = ExpectFailCount;
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    // Set the compare mode to MASK failure on TestPins[0]
    InputTaskData pinModeSetup[] = {
        //                            taskEnum,   pins,                                value,   rtv, tc
        // -----------------------------------, ------, ------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "P001", DSCompareModeM(DS_CompareMode::Mask), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup, sizeof(pinModeSetup) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins[0], pinModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins[0], pinModeDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fail on TestPins[except 1st])
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        ExpectFailCount[SITE_2][0] = 0;
        ExpectFailCount[SITE_2][1] = 176;
        ExpectFailCount[SITE_2][2] = 178;
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        if (UT_DEBUG::isSim()) FailCount = ExpectFailCount;
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    // Set the compare mode to MASK failure on all TestPins
    InputTaskData pinModeSetup2[] = {
        //                            taskEnum,             pins,                                value,   rtv, tc
        // -----------------------------------, ----------------, ------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "P001+P003+P005", DSCompareModeM(DS_CompareMode::Mask), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup2, sizeof(pinModeSetup2) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect pass)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Set the compare mode to PATTERN on all TestPins
    InputTaskData pinModeSetup3[] = {
        //                            taskEnum,             pins,                                   value,   rtv, tc
        // -----------------------------------, ----------------, ---------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "P001+P003+P005", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct pinModeDeviceSetup3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, pinModeSetup3, sizeof(pinModeSetup3) / sizeof(InputTaskData));

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::PREP));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::EXECUTE));

    {
        // Perform pattern execution (expect fail on TestPins)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        ExpectFailCount[SITE_2][0] = 176;
        ExpectFailCount[SITE_2][1] = 176;
        ExpectFailCount[SITE_2][2] = 178;
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        if (UT_DEBUG::isSim()) FailCount = ExpectFailCount;
        checkEqual(TestPins, ExpectFailCount, FailCount);

        Breakpoint("AfterTest");
    }

    // Set the levels to passing on all pins
    PrepDigital (Pins, UTL_VOID);

    {
        // Perform pattern execution (expect pass)
        DIGITAL.TestPattern (PatternName, true);
        UnsignedM Value, SimValue = CycleCounterNum;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, SimValue);
        checkEqual(CycleCounterNum, Value);

        UnsignedM1D FailCount;
        UnsignedM1D ExpectFailCount(TestPins.GetNumPins(), 0);
        DIGITAL.ReadCounter(TestPins, DIGITAL_FAIL_COUNTER, FailCount, 0);
        checkEqual(TestPins, ExpectFailCount, FailCount);
        Breakpoint("AfterTest");
    }

    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup2, UTL_DeviceSetupTaskAction::CLEAR));
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(TestPins, pinModeDeviceSetup3, UTL_DeviceSetupTaskAction::CLEAR));

    resetDCLState(Pins);
}

// ---------------------------------------------------------------------------

TEST(DeviceSetupPatternTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    UniqueId = 500;
    PinML AllPins("DIG1Pins");
    const int Pat0CycleCount = 234;
    const int Pat1CycleCount = 1361;
    const int Th0CycleCount  = 234;
    const int Th1CycleCount  = 1074;
    const int Pat1LabelPat11CycleCount = 1104;

    UnitTestSetupObjects setupObjects("DIGTest__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins(AllPins);
    CHECK(setupObjects.Valid());

    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT);

    subTestHeader("ExecutePattern task.");
    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,            value,   rtv, tc
            // --------------------------------------, -----, ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat0"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat0CycleCount);
        CHECK(cycleCount == Pat0CycleCount);
        if (cycleCount != Pat0CycleCount) {
            cout << "Normal burst ExecutePattern(Pat0) cycle count without KA = " << cycleCount << ".  Expected = " << Pat0CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat0");

    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,            value,   rtv, tc
            // --------------------------------------, -----, ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat1"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1CycleCount);
        CHECK(cycleCount == Pat1CycleCount);
        if (cycleCount != Pat1CycleCount) {
            cout << "Normal burst ExecutePattern(Pat1) cycle count without KA = " << cycleCount << ".  Expected = " << Pat1CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat1");

    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,           value,   rtv, tc
            // --------------------------------------, -----, ---------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Th0"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Th0CycleCount);
        CHECK(cycleCount == Th0CycleCount);
        if (cycleCount != Th0CycleCount) {
            cout << "Normal burst ExecutePattern(Th0) cycle count without KA = " << cycleCount << ".  Expected = " << Th0CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Th0");

    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,           value,   rtv, tc
            // --------------------------------------, -----, ---------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Th1"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Th1CycleCount);
        CHECK(cycleCount == Th1CycleCount);
        if (cycleCount != Th1CycleCount) {
            cout << "Normal burst ExecutePattern(Th1) cycle count without KA = " << cycleCount << ".  Expected = " << Th1CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Th1");

    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,                  value,   rtv, tc
            // --------------------------------------, -----, ----------------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat1.Pat11"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
               cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_NOTEST" << endl;
            }
        }

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat1LabelPat11CycleCount);
        CHECK(cycleCount == Pat1LabelPat11CycleCount);
        if (cycleCount != Pat1LabelPat11CycleCount) {
            cout << "Normal burst ExecutePattern(Pat1.Pat11) cycle count without KA = " << cycleCount << ".  Expected = " << Pat1LabelPat11CycleCount << endl;
        }

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ExecutePattern Pat1.Pat11");

    subTestHeader("KeepAlivePattern task");
    {
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum, pins,              value,   rtv, tc
            // ----------------------------------------,-----, ------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS("PatKap"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat0"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat0CycleCount);
        CHECK(cycleCount == Pat0CycleCount);
        if (cycleCount != Pat0CycleCount) {
            cout << "Normal burst TestPattern(Pat0) cycle count with KA= " << cycleCount << ".  Expected = " << Pat0CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }
    Breakpoint("After KeepAlivePattern PatKap");

    {
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum, pins,               value,   rtv, tc
            // ----------------------------------------,-----, -------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS("PatKap2"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat0"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat0CycleCount);
        CHECK(cycleCount == Pat0CycleCount);
        if (cycleCount != Pat0CycleCount) {
            cout << "Normal burst TestPattern(Pat0) cycle count with KA= " << cycleCount << ".  Expected = " << Pat0CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap2");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }
    Breakpoint("After KeepAlivePattern PatKap2");

    {
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum,  pins,        value,   rtv, tc
            // ----------------------------------------, -----, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,    "",  StringS(""), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat0"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat0CycleCount);
        CHECK(cycleCount == Pat0CycleCount);
        if (cycleCount != Pat0CycleCount) {
            cout << "Normal burst TestPattern(Pat0) cycle count with KA= " << cycleCount << ".  Expected = " << Pat0CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap == Pattern());
        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After ClearKeepAlivePattern");

    subTestHeader("HaltPattern task");
    {   // execute a pattern end end in KeepAlive
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum, pins,               value,   rtv, tc
            // ----------------------------------------, ----, -------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS("PatKap2"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat0"));
        // TIME.Wait(1.0);

        int32 cycleCount = getTotalCycleCountFunc(AllPins, Pat0CycleCount);
        CHECK(cycleCount == Pat0CycleCount);
        if (cycleCount != Pat0CycleCount) {
            cout << "Normal burst TestPattern(Pat0) cycle count with KA= " << cycleCount << ".  Expected = " << Pat0CycleCount << endl;
        }

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap2");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        // KeepAlive is running use HaltPattern to stop the KeepAlive pattern
        InputTaskData HaltPattern[] = {
            //                            taskEnum,  pins,        value,   rtv, tc
            // -----------------------------------, -----, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::HaltPattern,    "",  StringS(""), false, 1 },
        };

        // call HaltPattern while pattern is in KeepAlive
        UTL_DeviceSetupStruct HaltPatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, HaltPattern, sizeof(HaltPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify the pattern is stopped.
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }

    {
        // clear active KeepAlive pattern
        InputTaskData RunPattern[] = {
            //                                 taskEnum,  pins,                    value,   rtv, tc
            // ----------------------------------------, -----, ------------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,    "",              StringS(""), false, 1 },
            {   UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat1.CPULoop"), false, 1 },
        };

        // execute the pattern (disable KAP and ExecutePattern
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, RunPattern, sizeof(RunPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify the pattern is still running
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);

        InputTaskData HaltPattern[] = {
            //                            taskEnum,  pins,        value,   rtv, tc
            // -----------------------------------, -----, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::HaltPattern,    "",  StringS(""), false, 1 },
        };

        // call HaltPattern while pattern is in a CPU Loop
        UTL_DeviceSetupStruct HaltPatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, HaltPattern, sizeof(HaltPattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        //verify the pattern is stopped
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        // call HaltPattern when the pattern is idle, verify this runs with no errors.
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), HaltPatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    Breakpoint("After KeepHaltPattern");

    ev_RunTime.Zap();
    resetDCLState(AllPins);
}

// ---------------------------------------------------------------------------


