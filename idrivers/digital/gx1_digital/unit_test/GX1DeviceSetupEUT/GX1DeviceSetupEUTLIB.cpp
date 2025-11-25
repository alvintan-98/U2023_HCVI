//-----------------------------------------------------------------------------
// Digital GX1DeviceSetupEUTLIB.cpp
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
#include "unit_test/UnitTestDebug.h"
#include "UNO_DeviceSetupEnums.h"
#include "UTL_ModelInterface.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
// using namespace UT_DEBUG;

#define TEST_SETUPINFO                                        1
#define TEST_NEGATIVE                                         1
#define TEST_DEVICESETUP_LEVELS_ACTIONS                       1
#define TEST_DEVICESETUP_LEVELS_EXECUTE_TEST                  1
#define TEST_DEVICESETUP_LEVELS_TRANSACTION_COUNT_TEST        1
#define TEST_DEVICESETUP_LEVELS_RTV_TASK_TEST                 1
#define TEST_DEVICESETUP_LEVELS_DUPLICATE_TASKS_TEST          1
#define TEST_DEVICESETUP_LEVELS_PARTIAL_TASKS_TEST            1
#define TEST_DEVICESETUP_LEVELS_NON_SCALAR_TEST               1
#define TEST_DEVICESETUP_LEVELS_SCALAR_TEST                   1
#define TEST_DEVICESETUP_LEVELS_RTV_REWRITE_BY_NONRTV_TEST    1
#define TEST_DEVICESETUP_LEVELS_NONRTV_REWRITE_BY_RTV_TEST    1
#define TEST_DEVICESETUP_PINMODE                              1
#define TEST_DEVICESETUP_PINSTATE                             1
#define TEST_DEVICESETUP_PINMODESTATE                         1
#define TEST_DEVICESETUP_PINMODESTATE_MULTISITE               1
#define TEST_DEVICESETUP_PINMODESTATE_RTV                     1
#define TEST_DEVICESETUP_PINMODESTATE_DUPLICATE               1
#define TEST_DEVICESETUP_PINMODESTATE_NONSCALAR               1
#define TEST_DEVICESETUP_PATTERN                              1
#define TEST_DEVICESETUP_DELAY                                1
#define TEST_DEVICESETUP_IOL_IOH                              1
#define TEST_DEVICESETUP_SPR191248                            1

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    int UniqueId;

    UTL_DRIVER_MANAGER *dvrMgr   = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DELAY_MANAGER  *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

    // ---------------------------------------------------------------------------

#ifdef UNUSED_CODE
    UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    {
        static UTL_PROPERTY_MANAGER* DigitalPropMgr = NULL;
        if (DigitalPropMgr == NULL) {
            DigitalPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
        }
        return (DigitalPropMgr);
    }
#endif

    // ---------------------------------------------------------------------------

    void Breakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    // ---------------------------------------------------------------------------

    void DisplayDeviceSetup (const char* func, const UTL::PinML& pins, const UTL_DeviceSetupStruct& setupData)
    {
        std::cout << "DisplayDeviceSetup( called from " << func << " )" << std::endl;
        std::cout << "    UniqueID: " << setupData.UniqueID
                  << ", Action: " << (int)(setupData.Action)
                  << ", GlobalTransactionCount: " << setupData.GlobalTransactionCount
                  << ", setupData.Tasks.size(): " << setupData.Tasks.size()
                  << ", ActiveSites: " << ActiveSites
                  << std::endl;
        int numTasks = setupData.Tasks.size();
        for (int taskIndex = 0; taskIndex < numTasks; ++taskIndex) {
            const UTL_DeviceSetupTask& task(setupData.Tasks[taskIndex]);
            std::cout << "    [" << taskIndex << "]: "
                      << "TaskEnum: " << (int)(task.TaskEnum)
                      << ", Pins: " << task.Pins
                      << ", Value: " << task.Value
                      << ", RtvFlag: " << task.RtvFlag
                      << ", TransactionCount: " << task.TransactionCount
                      << ", CxtInfo: " << task.CxtInfo
                      << std::endl;
            std::cout << "         Value attributes - GetType(): " << task.Value.GetType()
                      << ", GetConfig(): " << task.Value.GetConfig()
                      << ", GetDataConfig(): " << task.Value.GetDataConfig()
                      << std::endl;
        }
    }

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

    void UTLGenerateDigitalDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction, bool enableDeviceSetupDisplay = false)
    {
        if (!pins.ValidGroup()) {
            // Pattern & Delay task do not need pins to pass in
            deviceSetup.Action = newAction;
            switch(deviceSetup.Tasks[0].TaskEnum) {
                case UTL_DeviceSetupTaskEnum::Delay:
                    UTL_DeviceSetup_Delay(pins, deviceSetup);
                    break;
                default:
                    UTL_DeviceSetup_Pattern(pins, deviceSetup);
                    break;
            }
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
        if (enableDeviceSetupDisplay) {
            DisplayDeviceSetup(__FUNCTION__, pins, deviceSetup);
        }
        PMan -> WriteProperty (DIGITAL_PR_DEVICE_SETUP, pins, deviceSetup);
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

    auto FillDeviceSetupTask = [](UTL_DeviceSetupStruct& setup, InputTaskData* data, int numData) {
        setup.Tasks.clear();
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
    };

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;
        FillDeviceSetupTask(setup, data, numData);
        return (setup);
    }

    unsigned short convertVoltToHex(double voltage, double lsb)
    {
        const double voltageOffsetForZero = -1.4;
        return (((voltage - voltageOffsetForZero)/lsb) + 0.5);
    }

#ifdef UNUSED_CODE
    bool CheckVil(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, DRL_REF_VAL_LSB);
        //cout << "CheckVil(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "DRL_REF", DRL_REF, DRL_REF_VAL, DRL_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVil(pins), 0.01);
    }
#endif

    bool CheckVil(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VilValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, DRL_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVil(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "DRL_REF", DRL_REF, DRL_REF_VAL, DRL_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VilValues, DIGITAL.GetVil(pins), 0.01);
    }

#ifdef UNUSED_CODE
    bool CheckVih(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, DRH_REF_VAL_LSB);
        //cout << "CheckVih(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "DRH_REF", DRH_REF, DRH_REF_VAL, DRH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVih(pins), 0.01);
    }
#endif

    bool CheckVih(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VihValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, DRH_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVih(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "DRH_REF", DRH_REF, DRH_REF_VAL, DRH_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VihValues, DIGITAL.GetVih(pins), 0.01);
    }

#ifdef UNUSED_CODE
    bool CheckVol(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, CMPL_TH_REF_VAL_LSB);
        //cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "CMPL_TH_REF", CMPL_TH_REF, CMPL_TH_REF_VAL, CMPL_TH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVol(pins), 0.01);
    }
#endif

    bool CheckVol(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VolValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, CMPL_TH_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "CMPL_TH_REF", CMPL_TH_REF, CMPL_TH_REF_VAL, CMPL_TH_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VolValues, DIGITAL.GetVol(pins), 0.01);
    }

#ifdef UNUSED_CODE
    bool CheckVoh(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, CMPH_TH_REF_VAL_LSB);
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "CMPH_TH_REF", CMPH_TH_REF, CMPH_TH_REF_VAL, CMPH_TH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVoh(pins), 0.01);
    }
#endif

    bool CheckVoh(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VohValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, CMPH_TH_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "CMPH_TH_REF", CMPH_TH_REF, CMPH_TH_REF_VAL, CMPH_TH_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VohValues, DIGITAL.GetVoh(pins), 0.01);
    }

#ifdef UNUSED_CODE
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

        //cout << "CheckRlv(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "RLOAD_VAL", RLOAD_VAL, RLOAD_VAL_RES, RLOAD_VAL_RES_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetRlv(pins), 0.01);
    }
#endif

    bool CheckRlv(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D RlvValues(pins.GetNumPins(), value);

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

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect(rlv_res[RESISTOR_LOAD_COUNT-1].res_bits);
            for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
                if (_value <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
                    expect = rlv_res[i].res_bits;
                    break;
                }
            }
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckRlv(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "RLOAD_VAL", RLOAD_VAL, RLOAD_VAL_RES, RLOAD_VAL_RES_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, RlvValues, DIGITAL.GetRlv(pins), 0.01);
    }

#ifdef UNUSED_CODE
    bool CheckVref(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, VTERM_REF_VAL_LSB);
        //cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "VTERM_REF", VTERM_REF, VTERM_REF_VAL, VTERM_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVref(pins), 0.01);
    }
#endif

    bool CheckVref(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VrefValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, VTERM_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "VTERM_REF", VTERM_REF, VTERM_REF_VAL, VTERM_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VrefValues, DIGITAL.GetVref(pins), 0.01);
    }

    bool CheckDriveMode(const UTL::PinML &pins, DS_DriveMode value, DIGITAL_DRV_MODE expect_value)
    {
        static const unsigned int TG_PEFMT_FIOE_PAT = 0x00000000;
        static const unsigned int TG_PEFMT_FIOE_OFF = 0x00004000;
        static const unsigned int TG_PEFMT_FIOE_ON  = 0x00006000;
        static const unsigned int TG_PEFMT_FDAT_PAT = 0x00000000;
        static const unsigned int TG_PEFMT_FDAT_LO  = 0x00000800;
        static const unsigned int TG_PEFMT_FDAT_HI  = 0x00000C00;

        unsigned int expect_FIOE(0);
        unsigned int expect_FDAT(0);
        switch (value) {
            case DS_DriveMode::Pattern:
                expect_FIOE = TG_PEFMT_FIOE_PAT >> TG_PEFMT_FIOE_OFFSET;
                expect_FDAT = TG_PEFMT_FDAT_PAT >> TG_PEFMT_FDAT_OFFSET;
                break;
            case DS_DriveMode::Low:
                expect_FIOE = TG_PEFMT_FIOE_ON >> TG_PEFMT_FIOE_OFFSET;
                expect_FDAT = TG_PEFMT_FDAT_LO >> TG_PEFMT_FDAT_OFFSET;
                break;
            case DS_DriveMode::High:
                expect_FIOE = TG_PEFMT_FIOE_ON >> TG_PEFMT_FIOE_OFFSET;
                expect_FDAT = TG_PEFMT_FDAT_HI >> TG_PEFMT_FDAT_OFFSET;
                break;
            case DS_DriveMode::On:
                expect_FIOE = TG_PEFMT_FIOE_ON >> TG_PEFMT_FIOE_OFFSET;
                break;
            case DS_DriveMode::Off:
                expect_FIOE = TG_PEFMT_FIOE_OFF >> TG_PEFMT_FIOE_OFFSET;
                break;
            default:
                break;
        }

        //cout << "CheckDriveMode(pins=" << pins << ", expect_value=" << expect_value << ", expect_FIOE=" << expect_FIOE << ", expect_FDAT=" << expect_FDAT << endl;
        return UT_DEBUG::checkRegister(pins, "TG_PEFMT", TG_PEFMT, TG_PEFMT_FIOE, TG_PEFMT_FIOE_OFFSET, expect_FIOE) && UT_DEBUG::checkRegister(pins, "TG_PEFMT", TG_PEFMT, TG_PEFMT_FDAT, TG_PEFMT_FDAT_OFFSET, expect_FDAT) && UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetDriveMode(pins));
    }

    bool CheckCmpMode(const UTL::PinML &pins, DS_CompareMode value, DIGITAL_CMP_MODE expect_value)
    {
        unsigned int expect(0);
        switch (value) {
            //case DS_CompareMode::Pattern: {
            //    break;
            //}
            case DS_CompareMode::Mask: {
                expect = PSR_MODE_STB_MASK;
                break;
            }
            default:
                break;
        }
        //cout << "CheckCmpMode(pins=" << pins << ", expect_value_=" << expect_value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PSR_MODE_STB", PSR_MODE_STB, PSR_MODE_STB_MASK , PSR_MODE_STB_MASK_OFFSET, expect) && UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetCompareMode(pins));
    }

    bool CheckLoadMode(const UTL::PinML &pins, DS_LoadMode value, DIGITAL_LOAD_MODE expect_value)
    {
        unsigned int expect_VTT(0);
        unsigned int expect_RLOAD(0);
        switch (value) {
            case DS_LoadMode::VTT:
                expect_VTT = 1;
                break;
            case DS_LoadMode::Rload:
                expect_RLOAD = 1;
                break;
            default:
                break;
        }
        //cout << "CheckLoadMode(pins=" << pins << ", expect_value=" << expect_value << ", expect_VTT=" << expect_VTT << ", expect_RLOAD=" << expect_RLOAD << endl;
        return UT_DEBUG::checkRegister(pins, "TG_MODE_DRV", TG_MODE_DRV, TG_MODE_DRV_TERM_RLOAD , TG_MODE_DRV_TERM_RLOAD_OFFSET, expect_RLOAD) && UT_DEBUG::checkRegister(pins, "TG_MODE_DRV", TG_MODE_DRV, TG_MODE_DRV_TERM_VTT, TG_MODE_DRV_TERM_VTT_OFFSET, expect_VTT) && UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetLoadMode(pins));
    }

    bool CheckDriveState(const UTL::PinML &pins, DS_DriveState value, DIGITAL_DRV_STATE expect_value)
    {
        // DriveState can only validate Cache, the register should be verified on hardware
        //cout << "CheckDriveState(pins=" << pins << ", expect_value=" << expect_value << endl;
        return UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetDriveState(pins));
    }

    // Global pin declaration
    PinML P000("P000"), P001("P001"), P002("P002"), P003("P003"), P004("P004"), P005("P005"), P006("P006"), P007("P007");
    PinML P008("P008"), P009("P009"), P010("P010"), P011("P011"), P012("P012"), P013("P013"), P014("P014"), P015("P015");
    PinML P016("P016"), P017("P017"), P018("P018"), P019("P019"), P020("P020"), P021("P021"), P022("P022"), P023("P023");
    PinML P024("P024"), P025("P025"), P026("P026"), P027("P027"), P028("P028"), P029("P029"), P030("P030"), P031("P031");
    PinML P032("P032"), P033("P033"), P034("P034"), P035("P035"), P036("P036"), P037("P037"), P038("P038"), P039("P039");
    PinML P040("P040"), P041("P041"), P042("P042"), P043("P043"), P044("P044"), P045("P045"), P046("P046"), P047("P047");
    PinML P048("P048"), P049("P049"), P050("P050"), P051("P051"), P052("P052"), P053("P053"), P054("P054"), P055("P055");
    PinML P056("P056"), P057("P057"), P058("P058"), P059("P059"), P060("P060"), P061("P061"), P062("P062"), P063("P063");
    PinML PG1("PG1");
    PinML PG2("PG2");
    PinML PG3("PG3");
    PinML PG4("PG4");
    PinML PG5("PG5");
    PinML PG6("PG6");
    PinML PG7("PG7");
    PinML PG8("PG8");
    PinML AllPG("AllPG");
    PinML AllPins("AllPins");
} // namespace

// ---------------------------------------------------------------------------

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 0;

    displayPins(AllPins);
}
#endif // TEST_SETUPINFO

// ---------------------------------------------------------------------------

#if TEST_NEGATIVE
TEST(NegativeTests)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 50;

    subTestHeader("Invalid unison variable type of levels.");
    UTL_DeviceSetupStruct setup;
    setup.UniqueID = ++UniqueId;
    setup.Action = UTL_DeviceSetupTaskAction::PREP;
    setup.GlobalTransactionCount = 1;

    InputTaskData dataTest[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , IntM(  "0")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , IntM(  "3")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , IntM(  "1")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , IntM(  "2")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , IntM("680")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , IntM(  "1")     , false, 1 }
    };

    FillDeviceSetupTask(setup, dataTest, sizeof(dataTest)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("Unsupported task.");
    UTL_DeviceSetupTask task;
    task.TaskEnum = UTL_DeviceSetupTaskEnum::SetVoltage;
    task.Pins = PinML("PG1");
    task.Value = FloatM("0.1");
    task.RtvFlag = false;
    task.TransactionCount = 1;
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("Unsupported task action");
    task.TaskEnum = UTL_DeviceSetupTaskEnum::Vol;
    task.Pins = PinML("PG1");
    task.Value = FloatM("0.1");
    task.RtvFlag = false;
    task.TransactionCount = 1;
    task.CxtInfo = "CxtInfo NotDefined";
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));

    subTestHeader("Set level voltage out of constraints.");
    InputTaskData outOfConstraintsTest[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM("-1.1")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM( "5.8")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM("-1.1")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM( "5.8")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM( "5.8")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM("-1.1")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM("-1.3")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM( "5.8")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM("-1.3")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM( "5.8")  , false, 1 },
    };

    FillDeviceSetupTask(setup, outOfConstraintsTest, sizeof(outOfConstraintsTest)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid DriveMode data
    subTestHeader("Invalid Gx1 DriveMode value.");
    InputTaskData invalidDriveMode[] = {
        // taskEnum                                  , pins       , value                          , rtv  , tc
        // ------------------------------------------, -----------, -------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG1"      , static_cast<DSDriveModeM>( 5)  , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG1"      , static_cast<DSDriveModeM>(-1)  , false, 1 },
    };
    UTL_DeviceSetupStruct invalidDriveModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidDriveMode, sizeof(invalidDriveMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidDriveModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid LoadMode data
    subTestHeader("Invalid Gx1 LoadMode value.");
    InputTaskData invalidLoadMode[] = {
        // taskEnum                                  , pins       , value                                        , rtv  , tc
        // ------------------------------------------, -----------, ---------------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG1"      , static_cast<DSLoadModeM>(99)                 , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG1"      , static_cast<DSLoadModeM>(-1)                 , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG1"      , static_cast<DSLoadModeM>(DS_LoadMode::Active), false, 1 },
    };
    UTL_DeviceSetupStruct invalidLoadModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidLoadMode, sizeof(invalidLoadMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidLoadModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid CompareMode data
    subTestHeader("Invalid Gx1 CompareMode value.");
    InputTaskData invalidCompareMode[] = {
        // taskEnum                                  , pins       , value                          , rtv  , tc
        // ------------------------------------------, -----------, -------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG1"      , static_cast<DSCompareModeM>( 2), false, 1 }, 
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG1"      , static_cast<DSCompareModeM>(-1), false, 1 }, 
    };
    UTL_DeviceSetupStruct invalidCompareModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidCompareMode, sizeof(invalidCompareMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidCompareModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid DriveState data
    subTestHeader("Invalid Gx1 DriveState value.");
    InputTaskData invalidDriveState[] = {
        // taskEnum                                  , pins       , value                          , rtv  , tc
        // ------------------------------------------, -----------, -------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::DriveState        , "PG1"      , static_cast<DSDriveStateM>( 3) , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState        , "PG1"      , static_cast<DSDriveStateM>(-1) , false, 1 },
    };
    UTL_DeviceSetupStruct invalidDriveStateDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidDriveState, sizeof(invalidDriveState)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidDriveStateDeviceSetup, UTL_DeviceSetupTaskAction::PREP));
 
    // Create invalid Pattern data
    subTestHeader("Invalid Gx1 ExecutePattern/KeepAlivePattern value with Pattern not setup correctly.");
    InputTaskData invalidExecutePattern[] = {
        // taskEnum                                  , pins       , value                          , rtv  , tc
        // ------------------------------------------, -----------, -------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ExecutePattern    , ""         , StringS("Pat_NotExist")        , false, 1 },
    };
    UTL_DeviceSetupStruct invalidExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidExecutePattern, sizeof(invalidExecutePattern)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    InputTaskData invalidKeepAlivePattern[] = {
        // taskEnum                                  , pins       , value                          , rtv  , tc
        // ------------------------------------------, -----------, -------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::KeepAlivePattern  , ""         , StringS("PatKap_NotExist")     , false, 1 },
    };
    UTL_DeviceSetupStruct invalidKeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidKeepAlivePattern, sizeof(invalidKeepAlivePattern)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidKeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    // Pattern setup correctly
    subTestHeader("Invalid Gx1 ExecutePattern/KeepAlivePattern value with Pattern setup correctly");
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins(AllPins);
    CHECK(setupObjects.Valid());

    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""),   invalidExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidKeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    // Create invalid delay data
    subTestHeader("Invalid Gx1 Delay value");
    InputTaskData invalidDelay[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Delay             , ""         , FloatS(-0.5)    , false, 1 },
    };
    UTL_DeviceSetupStruct invalidDelayDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidDelay, sizeof(invalidDelay)/sizeof(InputTaskData));

    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidDelayDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidDelayDeviceSetup, static_cast<UTL_DeviceSetupTaskAction>(-1)));

    subTestHeader("Execute when the setup is invalid");
    InputTaskData invalidPrepCall[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM("0.0")   , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM("2.6")   , false, 1 },
    };

    // Test    
    UTL_DeviceSetupStruct invalidPrepCallSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidPrepCall, sizeof(invalidPrepCall)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidPrepCallSetup, UTL_DeviceSetupTaskAction::PREP);
    invalidPrepCallSetup.Tasks[0].Value = IntM(3);
    invalidPrepCallSetup.Tasks[0].TransactionCount++;
    invalidPrepCallSetup.Tasks[1].Value = IntM(3);
    invalidPrepCallSetup.Tasks[1].TransactionCount++;
    invalidPrepCallSetup.GlobalTransactionCount++;
    DIGITAL.SetVil(PG1, 0);
    DIGITAL.SetVih(PG1, 3);
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidPrepCallSetup, UTL_DeviceSetupTaskAction::PREP));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidPrepCallSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3_V));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidPrepCallSetup, UTL_DeviceSetupTaskAction::CLEAR));

    // Create invalid rtv value
    subTestHeader("Invalid rtv value");
    InputTaskData invalidData[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM( "0.0")  , true , 1 },
    };
    UTL_DeviceSetupStruct invalidDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidData, sizeof(invalidData)/sizeof(InputTaskData));

    UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidDeviceSetup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
    invalidDeviceSetup.Tasks[0].Value = FloatM("-1.3V");
    UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

    UTLGenerateDigitalDeviceSetupEvent(PinML("PG1"), invalidDeviceSetup, UTL_DeviceSetupTaskAction::CLEAR);

    subTestHeader("Set level voltage HV but mode is set to HS.");
    DIGITAL.SetInstrumentMode(PG1, StringM1D(PG1.GetNumPins(), "GX1:PWRMODE:HISPEED"));
    InputTaskData vihVilTest[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM( "-1")   , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM("3.5")   , false, 1 },
    };

    FillDeviceSetupTask(setup, vihVilTest, sizeof(vihVilTest)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    DIGITAL.ExecutePattern("Pat0");
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::CLEAR));
    DIGITAL.SetInstrumentMode(PG1, StringM1D(PG1.GetNumPins(), "GX1:PWRMODE:HIVOLTAGE"));

    subTestHeader("Set level voltage HS but mode is set to FE.");
    DIGITAL.SetInstrumentMode(PG1, StringM1D(PG1.GetNumPins(), "GX1:PWRMODE:FASTEDGE"));
    task.Pins = PinML("PG1");
    task.Value = FloatM("2.61");
    task.RtvFlag = false;
    task.TransactionCount = 1;
    setup.Tasks.clear();
    setup.Tasks.push_back(task);
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    DIGITAL.ExecutePattern("Pat0");
    VERBOSE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::CLEAR));
    DIGITAL.SetInstrumentMode(PG1, StringM1D(PG1.GetNumPins(), "GX1:PWRMODE:HIVOLTAGE"));
}
#endif // TEST_NEGATIVE

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_ACTIONS
// DeviceSetupActionsTest: Validate actions PREP, EXECUTE, CLEAR and DUMP using two unique test data sets.
TEST(DeviceSetupActionsTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 100;

    // Subtest 1: Dump the DigitalSetup cache (expect empty cache)
    UTL_DeviceSetupStruct dumpAll = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::DUMP, 1, (InputTaskData*)NULL, 0);
    UTLGenerateDigitalDeviceSetupEvent(PG1, dumpAll, UTL_DeviceSetupTaskAction::DUMP);

    // Subtest 1.1: Dump the DigitalSetup cache with UniqueID 9999
    dumpAll = BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::DUMP, 1, (InputTaskData*)NULL, 0);
    UTLGenerateDigitalDeviceSetupEvent(PG1, dumpAll, UTL_DeviceSetupTaskAction::DUMP);

    // Subtest 2: Create Test1 data (Prep), Dump Test1 data (Dump), Execute Test1 data (Execute), Verify HW by reading back
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 3: Create Test2 data (Prep), Dump Test2 data (Dump), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.1V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "0.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.0V"), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.1_V));
    CHECK(CheckVih(PG1, 2.0_V));
    CHECK(CheckVol(PG1, 0.5_V));
    CHECK(CheckVoh(PG1, 1.5_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.0_V));
    Breakpoint ("Test2_ALL");

    // Subtest 4: Execute Test1 again
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 5: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, dumpAll, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, dumpAll, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, dumpAll, UTL_DeviceSetupTaskAction::DUMP);
}
#endif // TEST_DEVICESETUP_LEVELS_ACTIONS

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_EXECUTE_TEST
// DeviceSetupExecuteTest: Validate EXECUTE for sub-set of sites.
TEST(DeviceSetupExecuteTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 150;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);

    // Subtest 2: Create Test2 data (Prep), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.1V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "0.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.0V"), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.1_V));
    CHECK(CheckVih(PG1, 2.0_V));
    CHECK(CheckVol(PG1, 0.5_V));
    CHECK(CheckVoh(PG1, 1.5_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.0_V));
    Breakpoint ("Test2_ALL");

    // Subtest 3: Execute Test1 data for reduced/subset site (SITE_2 only).
    //            Confirm hardware updated for SITE_2 with Test1 data.
    //            Confirm hardware NOT updated for SITE_1 and SITE3 (still have Test2 data).
    if ((ActiveSites.IsSiteEnabled(SITE_1) == true) && (ActiveSites.IsSiteEnabled(SITE_2) == true) && (ActiveSites.IsSiteEnabled(SITE_3) == true)) {
        Sites SavedSites = ActiveSites;
        // 3.1:  scope down to single site and update hardware using test1 (only site2 have test1 data)
        RunTime.SetActiveSites(SITE_2);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == false);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckVil(PG1, 0.0_V));
        CHECK(CheckVih(PG1, 3.0_V));
        CHECK(CheckVol(PG1, 1.0_V));
        CHECK(CheckVoh(PG1, 2.0_V));
        CHECK(CheckRlv(PG1, 680_Ohm));
        CHECK(CheckVref(PG1, 1.5_V));
        Breakpoint ("Test1_S2");

        // 3.2 switch to other sites to make sure they are NOT updated (site1, site3 still have test2 data)
        Sites s1s3;
        s1s3 += SITE_1;
        s1s3 += SITE_3;
        RunTime.SetActiveSites(s1s3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(CheckVil(PG1, 0.1_V));
        CHECK(CheckVih(PG1, 2.0_V));
        CHECK(CheckVol(PG1, 0.5_V));
        CHECK(CheckVoh(PG1, 1.5_V));
        CHECK(CheckRlv(PG1, 680_Ohm));
        CHECK(CheckVref(PG1, 1.0_V));
        Breakpoint ("Test2_S1S3");

        // 3.3: restore back Test1 context across original sites (all sites now have test1 data)
        RunTime.SetActiveSites(SavedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckVil(PG1, 0.0_V));
        CHECK(CheckVih(PG1, 3.0_V));
        CHECK(CheckVol(PG1, 1.0_V));
        CHECK(CheckVoh(PG1, 2.0_V));
        CHECK(CheckRlv(PG1, 680_Ohm));
        CHECK(CheckVref(PG1, 1.5_V));
        Breakpoint ("Test1_S1S2S3");
    }

    // Subtest 4: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_EXECUTE_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_TRANSACTION_COUNT_TEST
// DeviceSetupTransactionCountTest: Validate transaction count update handling.
TEST(DeviceSetupTransactionCountTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 200;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Update global transaction count and transaction count for one of the level (VIH)
    test1.Tasks[1].Value = FloatM("2.5V");   // Updates to BasicVar with TransactionCount update
    test1.Tasks[1].TransactionCount++;
    test1.Tasks[3].Value = FloatM("1.5V");   // Updates to BasicVar without TransactionCount update does no-action
    // test1.Tasks[3].TransactionCount++;
    test1.GlobalTransactionCount++;
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 2.5_V));  // New value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));  // Old value, No updates as TransactionCount was not bumped
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_NewVIH");

    // Subtest 4: Update task transaction count for one of the level (VOH), but no global transaction count update (results in no-action)
    test1.Tasks[3].Value = FloatM("1.6V");   // Updates to BasicVar with TransactionCount update
    test1.Tasks[3].TransactionCount++;
    // test1.GlobalTransactionCount++;       // No updates to globacl transaction count, results in no-action
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 2.5_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));  // Old value, No updates as global transaction count was not bumped
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_SameGTC_NoAction");

    // Subtest 5: Update global transaction count and PREP will pick VOH updates
    test1.GlobalTransactionCount++;  // Updates to globacl transaction count, results in VOH updates to happen
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 2.5_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 1.6_V));  // New VOH value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_NewVOH");

    // Subtest 6: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_TRANSACTION_COUNT_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_RTV_TASK_TEST
// DeviceSetupRtvTaskTest: Validate RTV task values update handling.
TEST(DeviceSetupRtvTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 250;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), true , 1 },  // RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), true , 1 },  // RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Update RTV values of both BasicVar (VIH, VOH). No updates needed to task/global transaction count
    test1.Tasks[1].Value = FloatM("2.5V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[3].Value = FloatM("1.5V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 2.5_V));  // New RTV value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 1.5_V));  // New RTV value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_RTV1");

    // Subtest 3: Update RTV values of single BasicVar (VOH). No updates needed to task/global transaction count
    test1.Tasks[3].Value = FloatM("1.6V");   // Updates to BasicVar with TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 2.5_V));  // Last RTV value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 1.6_V));  // New RTV value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_RTV2");

    // Subtest 4: Update RTV values of both BasicVar (VIH, VOH). No updates needed to task/global transaction count
    test1.Tasks[1].Value = FloatM("3.0V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[3].Value = FloatM("2.0V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));  // New RTV value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));  // New RTV value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_RTV3");

    // Subtest 5: Update RTV values of none of the BasicVar. No updates needed to task/global transaction count
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));  // Last RTV value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));  // Last RTV value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_RTV4");

    // Subtest 6: Update RTV values of both BasicVar (VIH, VOH) to Non-Scalar values. No updates needed to task/global transaction count
    FloatM VihValue("3.0V");
    VihValue[SITE_1] = 2.99;
    FloatM VohValue("2.0V");
    VohValue[SITE_1] = 1.99;
    test1.Tasks[1].Value = VihValue;   // Updates to BasicVar without TransactionCount update
    test1.Tasks[3].Value = VohValue;// Updates to BasicVar without TransactionCount update

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, VihValue));  // New RTV value
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, VohValue));  // New RTV value
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_RTV5");

    // Subtest 7: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    subTestHeader("Create Test data for validating Non-Scalar RTV value");
    {
        FloatM VihValue("3.0V");
        VihValue[SITE_1] = 2.99;
        FloatM VohValue("2.0V");
        VohValue[SITE_1] = 1.99;

        InputTaskData dataTest[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , VihValue        , true , 1 },
            { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , VohValue        , true , 1 },
        };
        UTL_DeviceSetupStruct test = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest, sizeof(dataTest)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PG1, test, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(CheckVih(PG1, VihValue));
        CHECK(CheckVoh(PG1, VohValue));

        // Clear Test data
        UTLGenerateDigitalDeviceSetupEvent(PG1, test, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif // TEST_DEVICESETUP_LEVELS_RTV_TASK_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_DUPLICATE_TASKS_TEST
// DeviceSetupDuplicateTasksTest: Separate pins, same value
TEST(DeviceSetupDuplicateTasksTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 300;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                   , pins  , value         , rtv  , tc
        // ---------------------------, ------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil, "P000", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P000", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P000", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P000", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P000", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P000", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P001", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P001", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P001", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P001", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P001", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P001", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P002", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P002", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P002", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P002", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P002", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P002", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P003", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P003", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P003", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P003", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P003", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P003", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P004", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P004", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P004", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P004", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P004", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P004", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P005", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P005", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P005", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P005", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P005", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P005", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P006", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P006", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P006", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P006", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P006", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P006", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P007", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P007", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P007", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P007", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P007", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P007", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P008", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P008", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P008", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P008", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P008", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P008", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P009", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P009", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P009", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P009", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P009", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P009", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P010", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P010", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P010", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P010", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P010", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P010", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P011", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P011", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P011", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P011", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P011", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P011", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P012", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P012", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P012", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P012", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P012", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P012", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P013", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P013", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P013", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P013", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P013", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P013", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P014", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P014", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P014", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P014", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P014", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P014", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P015", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P015", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P015", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P015", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P015", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P015", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P016", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P016", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P016", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P016", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P016", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P016", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P017", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P017", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P017", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P017", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P017", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P017", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P018", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P018", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P018", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P018", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P018", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P018", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P019", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P019", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P019", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P019", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P019", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P019", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P020", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P020", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P020", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P020", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P020", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P020", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P021", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P021", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P021", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P021", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P021", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P021", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P022", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P022", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P022", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P022", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P022", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P022", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P023", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P023", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P023", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P023", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P023", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P023", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P024", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P024", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P024", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P024", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P024", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P024", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P025", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P025", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P025", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P025", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P025", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P025", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P026", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P026", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P026", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P026", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P026", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P026", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P027", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P027", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P027", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P027", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P027", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P027", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P028", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P028", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P028", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P028", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P028", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P028", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P029", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P029", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P029", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P029", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P029", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P029", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P030", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P030", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P030", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P030", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P030", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P030", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P031", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P031", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P031", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P031", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P031", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P031", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P032", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P032", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P032", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P032", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P032", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P032", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P033", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P033", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P033", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P033", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P033", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P033", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P034", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P034", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P034", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P034", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P034", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P034", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P035", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P035", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P035", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P035", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P035", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P035", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P036", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P036", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P036", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P036", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P036", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P036", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P037", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P037", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P037", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P037", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P037", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P037", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P038", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P038", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P038", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P038", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P038", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P038", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P039", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P039", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P039", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P039", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P039", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P039", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P040", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P040", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P040", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P040", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P040", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P040", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P041", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P041", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P041", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P041", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P041", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P041", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P042", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P042", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P042", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P042", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P042", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P042", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P043", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P043", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P043", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P043", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P043", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P043", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P044", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P044", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P044", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P044", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P044", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P044", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P045", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P045", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P045", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P045", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P045", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P045", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P046", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P046", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P046", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P046", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P046", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P046", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P047", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P047", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P047", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P047", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P047", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P047", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P048", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P048", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P048", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P048", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P048", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P048", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P049", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P049", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P049", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P049", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P049", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P049", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P050", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P050", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P050", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P050", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P050", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P050", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P051", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P051", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P051", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P051", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P051", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P051", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P052", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P052", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P052", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P052", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P052", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P052", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P053", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P053", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P053", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P053", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P053", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P053", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P054", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P054", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P054", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P054", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P054", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P054", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P055", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P055", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P055", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P055", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P055", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P055", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P056", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P056", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P056", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P056", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P056", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P056", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P057", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P057", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P057", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P057", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P057", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P057", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P058", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P058", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P058", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P058", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P058", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P058", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P059", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P059", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P059", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P059", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P059", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P059", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P060", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P060", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P060", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P060", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P060", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P060", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P061", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P061", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P061", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P061", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P061", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P061", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P062", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P062", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P062", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P062", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P062", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P062", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil, "P063", FloatM("0.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vih, "P063", FloatM("3.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vol, "P063", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P063", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Rlv, "P063", FloatM("680Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P063", FloatM("1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPins, 0.0_V));
    CHECK(CheckVih(AllPins, 3.0_V));
    CHECK(CheckVol(AllPins, 1.0_V));
    CHECK(CheckVoh(AllPins, 2.0_V));
    CHECK(CheckRlv(AllPins, 680_Ohm));
    CHECK(CheckVref(AllPins, 1.5_V));
    Breakpoint ("test1_ALL");

    // Subtest 6: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_DUPLICATE_TASKS_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_PARTIAL_TASKS_TEST
// SimpleDeviceSetupTest6: DeviceSetup with not all levels defined
TEST(DeviceSetupPartialTasksTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 350;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.0_V));
    CHECK(CheckVih(PG1, 3.0_V));
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckRlv(PG1, 680_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 3: Create Test2 data (Prep), Dump Test2 data (Dump), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM("0.1V")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM("2.0V")  , false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1, 0.1_V));  // New value from test2
    CHECK(CheckVih(PG1, 2.0_V));  // New value from test2
    CHECK(CheckVol(PG1, 1.0_V));  // Old value from test1
    CHECK(CheckVoh(PG1, 2.0_V));  // Old value from test1
    CHECK(CheckRlv(PG1, 680_Ohm));// Old value from test1
    CHECK(CheckVref(PG1, 1.5_V)); // Old value from test1
    Breakpoint ("Test2_VIL_VIH");

    // Subtest 4: Create Test3 data (Prep), Dump Test3 data (Dump), Execute Test3 data (Execute), Verify HW by reading back
    InputTaskData dataTest3[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "P001"     , FloatM("0.2V")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "P002"     , FloatM("2.2V")  , false, 1 }
    };
    UTL_DeviceSetupStruct test3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3, sizeof(dataTest3)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(    P001, 0.2_V));  // New value from test3
    CHECK(CheckVil(PG1-P001, 0.1_V));  // New value from test2
    CHECK(CheckVih(    P002, 2.2_V));  // New value from test3
    CHECK(CheckVih(PG1-P002, 2.0_V));  // New value from test2
    CHECK(CheckVol(PG1, 1.0_V));       // Old value from test1
    CHECK(CheckVoh(PG1, 2.0_V));       // Old value from test1
    CHECK(CheckRlv(PG1, 680_Ohm));     // Old value from test1
    CHECK(CheckVref(PG1, 1.5_V));      // Old value from test1
    Breakpoint ("Test3_P1VIL_P2VIH");

    // Subtest 5: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_PARTIAL_TASKS_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_NON_SCALAR_TEST
// DeviceSetupNonScalarTest: Some values different per pins, some values same across pins
TEST(DeviceSetupNonScalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 450;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil               , "PG2"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG2"      , FloatM(  "2.9V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG2"      , FloatM(  "1.1V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG2"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG2"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG2"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG3"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG3"      , FloatM(  "2.8V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG3"      , FloatM(  "1.2V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG3"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG3"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG3"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG4"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG4"      , FloatM(  "2.7V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG4"      , FloatM(  "1.3V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG4"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG4"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG4"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG5"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG5"      , FloatM(  "2.6V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG5"      , FloatM(  "1.4V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG5"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG5"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG6"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG6"      , FloatM(  "2.5V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG6"      , FloatM(  "1.5V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG6"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG6"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG6"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG7"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG7"      , FloatM(  "2.4V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG7"      , FloatM(  "1.6V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG7"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG7"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG7"      , FloatM(  "1.5V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vil               , "PG8"      , FloatM(  "0.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vih               , "PG8"      , FloatM(  "2.3V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG8"      , FloatM(  "1.7V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG8"      , FloatM(  "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG8"      , FloatM("680Ohm"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Vref              , "PG8"      , FloatM(  "1.5V"), false, 1 }  // Same      value as PG1
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(PG1+PG2+PG3+PG4+PG5+PG6+PG7+PG8, 0.0_V));
    CHECK(CheckVih(PG1                            , 3.0_V));
    CHECK(CheckVih(    PG2                        , 2.9_V));
    CHECK(CheckVih(        PG3                    , 2.8_V));
    CHECK(CheckVih(            PG4                , 2.7_V));
    CHECK(CheckVih(                PG5            , 2.6_V));
    CHECK(CheckVih(                    PG6        , 2.5_V));
    CHECK(CheckVih(                        PG7    , 2.4_V));
    CHECK(CheckVih(                            PG8, 2.3_V));
    CHECK(CheckVol(PG1                            , 1.0_V));
    CHECK(CheckVol(    PG2                        , 1.1_V));
    CHECK(CheckVol(        PG3                    , 1.2_V));
    CHECK(CheckVol(            PG4                , 1.3_V));
    CHECK(CheckVol(                PG5            , 1.4_V));
    CHECK(CheckVol(                    PG6        , 1.5_V));
    CHECK(CheckVol(                        PG7    , 1.6_V));
    CHECK(CheckVol(                            PG8, 1.7_V));
    CHECK(CheckVoh(PG1+PG2+PG3+PG4+PG5+PG6+PG7+PG8, 2.0_V));
    CHECK(CheckRlv(PG1+PG2+PG3+PG4+PG5+PG6+PG7+PG8, 680_Ohm));
    CHECK(CheckVref(PG1+PG2+PG3+PG4+PG5+PG6+PG7+PG8, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    // Subtest 3: Create Test2 data for Non-Scalar updating cache.
    FloatM VilValue("0.0V");
    VilValue[SITE_1] = 0.01;

    FloatM VihValue("3.0V");
    VihValue[SITE_1] = 2.99;

    FloatM VolValue("1.0V");
    VolValue[SITE_1] = 1.01;

    FloatM VohValue("2.0V");
    VohValue[SITE_1] = 1.99;

    FloatM RlvValue("680Ohm");
    RlvValue[SITE_1] = (1000);

    FloatM VrefValue("1.5V");
    VrefValue[SITE_1] = 1.49;

    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , VilValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , VihValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , VolValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , VohValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , RlvValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , VrefValue       , false, 1 },
    };

    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

    CHECK(CheckVil(PG1,  VilValue));
    CHECK(CheckVih(PG1,  VihValue));
    CHECK(CheckVol(PG1,  VolValue));
    CHECK(CheckVoh(PG1,  VohValue));
    CHECK(CheckRlv(PG1,  RlvValue));
    CHECK(CheckVref(PG1, VrefValue));

    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_NON_SCALAR_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_SCALAR_TEST
// DeviceSetupScalarTest: Duplicate definition
TEST(DeviceSetupScalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 500;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "AllPG"    , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "AllPG"    , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "AllPG"    , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "AllPG"    , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "AllPG"    , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "AllPG"    , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG2"      , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG3"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG4"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM("680Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG6"      , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vil               , "PG7+PG8"  , FloatM(  "0.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vih               , "PG7+PG8"  , FloatM(  "3.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "P001+P002", FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "P063+P000", FloatM(  "2.0V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG, 0.0_V));
    CHECK(CheckVih(AllPG, 3.0_V));
    CHECK(CheckVol(AllPG, 1.0_V));
    CHECK(CheckVoh(AllPG, 2.0_V));
    CHECK(CheckRlv(AllPG, 680_Ohm));
    CHECK(CheckVref(AllPG, 1.5_V));
    Breakpoint ("Test1_ALLDUP");

    // Subtest 2: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_SCALAR_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_RTV_REWRITE_BY_NONRTV_TEST
// DeviceSetupRtvRewriteByNonRtvTest: Duplicate definition with mix of RTV and Non-RTV task having issue (as non-RTV overwrite comes after RTV).
TEST(DeviceSetupRtvRewriteByNonRtvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 550;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vil               , "AllPG"    , FloatM(  "0.0V"), false, 1 },  // [ 0]
        { UTL_DeviceSetupTaskEnum::Vih               , "AllPG"    , FloatM(  "3.0V"), false, 1 },  // [ 1]
        { UTL_DeviceSetupTaskEnum::Vol               , "AllPG"    , FloatM(  "1.0V"), true , 1 },  // [ 2] RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Voh               , "AllPG"    , FloatM(  "2.0V"), true , 1 },  // [ 3] RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Rlv               , "AllPG"    , FloatM("680Ohm"), false, 1 },  // [ 4]
        { UTL_DeviceSetupTaskEnum::Vref              , "AllPG"    , FloatM(  "1.5V"), false, 1 },  // [ 5]
        { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(  "0.0V"), false, 1 },  // [ 6]
        { UTL_DeviceSetupTaskEnum::Vih               , "PG2"      , FloatM(  "3.0V"), false, 1 },  // [ 7]
        { UTL_DeviceSetupTaskEnum::Vol               , "PG3"      , FloatM(  "1.0V"), false, 1 },  // [ 8] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Voh               , "PG4"      , FloatM(  "2.0V"), false, 1 },  // [ 9] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM("680Ohm"), false, 1 },  // [10]
        { UTL_DeviceSetupTaskEnum::Vref              , "PG6"      , FloatM(  "1.6V"), false, 1 },  // [11]
        { UTL_DeviceSetupTaskEnum::Vil               , "PG7+PG8"  , FloatM(  "0.0V"), false, 1 },  // [12]
        { UTL_DeviceSetupTaskEnum::Vih               , "PG7+PG8"  , FloatM(  "3.0V"), false, 1 },  // [13]
        { UTL_DeviceSetupTaskEnum::Vol               , "P001+P002", FloatM(  "1.0V"), false, 1 },  // [14] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Voh               , "P063+P000", FloatM(  "2.0V"), false, 1 },  // [15] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Vref              , "P003+P004", FloatM(  "1.7V"), false, 1 }   // [16]
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG, 0.0_V));
    CHECK(CheckVih(AllPG, 3.0_V));
    CHECK(CheckVol(AllPG-(PG3)-(P001+P002), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG4)-(P063+P000), 2.0_V));
    CHECK(CheckVol(      (PG3)            , 1.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVoh(      (PG4)            , 2.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVol(            (P001+P002), 1.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVoh(            (P063+P000), 2.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckRlv(AllPG, 680_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P003+P004), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V)); // Overwrite for PG6      , by index [11]
    CHECK(CheckVref(            (P003+P004), 1.7_V)); // Overwrite for P003+P004, by index [16]
    Breakpoint ("Test1_RTV1");

    // Subtest 2: Update RTV values of both BasicVar (VIH, VOH). No updates needed to task/global transaction count
    test1.Tasks[ 2].Value = FloatM("0.9V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[ 3].Value = FloatM("2.1V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG, 0.0_V));
    CHECK(CheckVih(AllPG, 3.0_V));
    CHECK(CheckVol(AllPG-(PG3)-(P001+P002), 0.9_V));  // Note: New RTV value (0.9V) (for AllPG, except PG3 and P001+P002 as they retain newer Non-RTV vlaue)
    CHECK(CheckVoh(AllPG-(PG4)-(P063+P000), 2.1_V));  // Note: New RTV value (2.1V) (for AllPG, except PG4 and P063+P000 as they retain newer Non-RTV vlaue)
    CHECK(CheckVol(      (PG3)            , 1.0_V));  // Note: Non-RTV value (1.0V) survives as its overwrites by an earlier RTV new value (0.9V)
    CHECK(CheckVoh(      (PG4)            , 2.0_V));  // Note: Non-RTV value (2.0V) survives as its overwrites by an earlier RTV new value (2.1V)
    CHECK(CheckVol(            (P001+P002), 1.0_V));  // Note: Non-RTV value (1.0V) survives as its overwrites by an earlier RTV new value (0.9V)
    CHECK(CheckVoh(            (P063+P000), 2.0_V));  // Note: Non-RTV value (1.0V) survives as its overwrites by an earlier RTV new value (0.9V)
    CHECK(CheckRlv(AllPG, 680_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P003+P004), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V)); // Overwrite for PG6      , by index [11]
    CHECK(CheckVref(            (P003+P004), 1.7_V)); // Overwrite for P003+P004, by index [16]
    Breakpoint ("Test1_RTV2");

    // Subtest 3: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_RTV_REWRITE_BY_NONRTV_TEST

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_LEVELS_NONRTV_REWRITE_BY_RTV_TEST
// DeviceSetupNonRtvRewriteByRtvTest: Duplicate definition with mix of RTV and Non-RTV task NOT having issue (as RTV overwrite comes after non-RTV).
TEST(DeviceSetupNonRtvRewriteByRtvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 600;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                     taskEnum,        pins,            value,   rtv, tc      index 
        // ----------------------------, -----------, ----------------, -----, --      -----
        { UTL_DeviceSetupTaskEnum::Vil , "AllPG"    , FloatM(  "0.0V"), false, 1 },  // [ 0]
        { UTL_DeviceSetupTaskEnum::Vih , "AllPG"    , FloatM(  "3.0V"), false, 1 },  // [ 1]
        { UTL_DeviceSetupTaskEnum::Vol , "AllPG"    , FloatM(  "1.0V"), false, 1 },  // [ 2]
        { UTL_DeviceSetupTaskEnum::Voh , "AllPG"    , FloatM(  "2.0V"), false, 1 },  // [ 3]
        { UTL_DeviceSetupTaskEnum::Rlv , "AllPG"    , FloatM("680Ohm"), false, 1 },  // [ 4]
        { UTL_DeviceSetupTaskEnum::Vref, "AllPG"    , FloatM(  "1.5V"), false, 1 },  // [ 5]
        { UTL_DeviceSetupTaskEnum::Vil , "PG1"      , FloatM(  "0.0V"), false, 1 },  // [ 6]
        { UTL_DeviceSetupTaskEnum::Vih , "PG2"      , FloatM(  "3.0V"), false, 1 },  // [ 7]
        { UTL_DeviceSetupTaskEnum::Vol , "PG3"      , FloatM(  "1.1V"), false, 1 },  // [ 8] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Voh , "PG4"      , FloatM(  "1.9V"), false, 1 },  // [ 9] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Rlv , "PG5"      , FloatM("680Ohm"), false, 1 },  // [10]
        { UTL_DeviceSetupTaskEnum::Vref, "PG6"      , FloatM(  "1.6V"), true , 1 },  // [11] RunTimeVariant (RTV) cell overwrite (RTV overwrite comes after Non-RTV)
        { UTL_DeviceSetupTaskEnum::Vil , "PG7+PG8"  , FloatM(  "0.0V"), false, 1 },  // [12]
        { UTL_DeviceSetupTaskEnum::Vih , "PG7+PG8"  , FloatM(  "3.0V"), false, 1 },  // [13]
        { UTL_DeviceSetupTaskEnum::Vol , "P001+P002", FloatM(  "1.2V"), false, 1 },  // [14] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Voh , "P063+P000", FloatM(  "1.8V"), false, 1 },  // [15] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Vref, "P003+P004", FloatM(  "1.7V"), true , 1 }   // [16] RunTimeVariant (RTV) cell overwrite (RTV overwrite comes after Non-RTV)
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG, 0.0_V));
    CHECK(CheckVih(AllPG, 3.0_V));
    CHECK(CheckVol(AllPG-(PG3)-(P001+P002), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG4)-(P063+P000), 2.0_V));
    CHECK(CheckVol(      (PG3)            , 1.1_V));
    CHECK(CheckVoh(      (PG4)            , 1.9_V));
    CHECK(CheckVol(            (P001+P002), 1.2_V));
    CHECK(CheckVoh(            (P063+P000), 1.8_V));
    CHECK(CheckRlv(AllPG, 680_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P003+P004), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V));
    CHECK(CheckVref(            (P003+P004), 1.7_V));
    Breakpoint ("Test1_RTV1");

    // Subtest 2: Update RTV values of both BasicVar (VREF). No updates needed to task/global transaction count
    test1.Tasks[11].Value = FloatM("1.4V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[16].Value = FloatM("1.3V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG, 0.0_V));
    CHECK(CheckVih(AllPG, 3.0_V));
    CHECK(CheckVol(AllPG-(PG3)-(P001+P002), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG4)-(P063+P000), 2.0_V));
    CHECK(CheckVol(      (PG3)            , 1.1_V));
    CHECK(CheckVoh(      (PG4)            , 1.9_V));
    CHECK(CheckVol(            (P001+P002), 1.2_V));
    CHECK(CheckVoh(            (P063+P000), 1.8_V));
    CHECK(CheckRlv(AllPG, 680_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P003+P004), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.4_V)); // Overwrite by RTV at index [11]
    CHECK(CheckVref(            (P003+P004), 1.3_V)); // Overwrite vy RTV at index [16]
    Breakpoint ("Test1_RTV2");

    // Subtest 3: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_NONRTV_REWRITE_BY_RTV_TEST

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// DeviceSetupPinModeTest: Validate PinMode (DirveMode/CompareMode/LoadMode) be set correctly with all valid mode.
#if TEST_DEVICESETUP_PINMODE
TEST(DeviceSetupPinModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 650;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value                                        , rtv  , tc
        // ------------------------------------------, -----------, ---------------------------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG1"      , DSDriveModeM(DS_DriveMode::Pattern)          , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG1"      , DSCompareModeM(DS_CompareMode::Pattern)      , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG1"      , DSLoadModeM(DS_LoadMode::Off)                , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG2"      , DSDriveModeM(DS_DriveMode::Low)              , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG2"      , DSCompareModeM(DS_CompareMode::Mask)         , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG2"      , DSLoadModeM(DS_LoadMode::Off)                , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG3"      , DSDriveModeM(DS_DriveMode::High)             , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG3"      , DSCompareModeM(DS_CompareMode::Mask)         , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG3"      , DSLoadModeM(DS_LoadMode::Off)                , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG4"      , DSDriveModeM(DS_DriveMode::On)               , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG4"      , DSCompareModeM(DS_CompareMode::Mask)         , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG4"      , DSLoadModeM(DS_LoadMode::Off)                , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG5"      , DSDriveModeM(DS_DriveMode::Off)              , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG5"      , DSCompareModeM(DS_CompareMode::Pattern)      , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG5"      , DSLoadModeM(DS_LoadMode::VTT)                , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG6"      , DSDriveModeM(DS_DriveMode::Off)              , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG6"      , DSCompareModeM(DS_CompareMode::Pattern)      , false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode          , "PG6"      , DSLoadModeM(DS_LoadMode::Rload)              , false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Pattern   , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckCmpMode  (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (PG1, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode(PG2, DS_DriveMode::Low       , DIGITAL_DRV_MODE_LOW)); 
    CHECK(CheckCmpMode  (PG2, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (PG2, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode(PG3, DS_DriveMode::High      , DIGITAL_DRV_MODE_HIGH)); 
    CHECK(CheckCmpMode  (PG3, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (PG3, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode(PG4, DS_DriveMode::On        , DIGITAL_DRV_MODE_ON)); 
    CHECK(CheckCmpMode  (PG4, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (PG4, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveMode(PG5, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF)); 
    CHECK(CheckCmpMode  (PG5, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (PG5, DS_LoadMode::VTT        , DIGITAL_LD_MODE_VTT));
    CHECK(CheckDriveMode(PG6, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF)); 
    CHECK(CheckCmpMode  (PG6, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (PG6, DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));

    // Subtest 2: Create Test2 data for validating Non-Scalar value.
    DSDriveModeM DriveModeValue(DS_DriveMode::On);
    DriveModeValue[SITE_1] = DS_DriveMode::Pattern;

    DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
    CompareModeValue[SITE_1] = DS_CompareMode::Pattern;

    DSDriveStateM DriveStateValue(DS_DriveState::Low);
    DriveStateValue[SITE_1] = DS_DriveState::High;

    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::DriveMode         , "PG1"      , DriveModeValue  , false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode       , "PG1"      , CompareModeValue, false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState        , "PG1"      , DriveStateValue , false, 1 },
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

    // Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //TEST_DEVICESETUP_PINMODE

// ---------------------------------------------------------------------------

// DeviceSetupPinStateTest: Validate PinState be setup correctly. 
#if TEST_DEVICESETUP_PINSTATE
TEST(DeviceSetupPinStateTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 700;

    // Subtest 1: When PinDriveMode is DS_DriveMode::Pattern, DriveState can be set correctly.
    InputTaskData dataTest1[] = {
        //                           taskEnum,   pins,                                value,   rtv, tc
        // ----------------------------------, ------, ------------------------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG1",  DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG1",    DSDriveStateM(DS_DriveState::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG2",  DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG2",    DSDriveStateM(DS_DriveState::Low), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG3",  DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG3",   DSDriveStateM(DS_DriveState::High), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::Pattern , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(PG1, DS_DriveState::Off    , DIGITAL_DRV_STATE_OFF));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::Pattern , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(PG2, DS_DriveState::Low    , DIGITAL_DRV_STATE_LOW));
    CHECK(CheckDriveMode (PG3, DS_DriveMode::Pattern , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckDriveState(PG3, DS_DriveState::High   , DIGITAL_DRV_STATE_HIGH));

    // Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    // Subtest 2: When PinDriveMode is DS_DriveMode::On, DriveState can be set correctly.
    InputTaskData dataTest2[] = {
        //                           taskEnum,   pins,                                value,   rtv, tc
        // ----------------------------------, ------, ------------------------------------, -----, --
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG1",       DSDriveModeM(DS_DriveMode::On), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG1",    DSDriveStateM(DS_DriveState::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG2",       DSDriveModeM(DS_DriveMode::On), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG2",    DSDriveStateM(DS_DriveState::Low), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveMode,  "PG3",       DSDriveModeM(DS_DriveMode::On), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG3",   DSDriveStateM(DS_DriveState::High), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::On    , DIGITAL_DRV_MODE_ON));
    CHECK(CheckDriveState(PG1, DS_DriveState::Off  , DIGITAL_DRV_STATE_OFF));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::On    , DIGITAL_DRV_MODE_ON));
    CHECK(CheckDriveState(PG2, DS_DriveState::Low  , DIGITAL_DRV_STATE_LOW));
    CHECK(CheckDriveMode (PG3, DS_DriveMode::On    , DIGITAL_DRV_MODE_ON));
    CHECK(CheckDriveState(PG3, DS_DriveState::High , DIGITAL_DRV_STATE_HIGH));

    // Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //TEST_DEVICESETUP_PINSTATE

// ---------------------------------------------------------------------------

// DeviceSetupPinModeStateTest: Validate the combination of PinModes and PinStates to confirm that PinModes wins.
#if TEST_DEVICESETUP_PINMODESTATE
TEST(DeviceSetupPinModeStateTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 750;

    // Subtest 1: Test DriveState would be overwrite when DRIVEMODE is set to DS_DriveMode::Off
    InputTaskData dataTest1[] = {
        //                            taskEnum,   pins,                                   value,   rtv, tc
        // -----------------------------------, ------, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG1",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG1", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG1",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveState, "PG1",       DSDriveStateM(DS_DriveState::Low), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG2",         DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG2", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG2",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveState, "PG2",      DSDriveStateM(DS_DriveState::High), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG1, DS_DriveState::Off      , DIGITAL_DRV_STATE_OFF));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG2, DS_DriveState::Off      , DIGITAL_DRV_STATE_OFF));

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);


    // Subtest 2: Test DriveState would be overwrite when DRIVEMODE is set to DS_DriveMode::Low. 
    InputTaskData dataTest2[] = {
        //                            taskEnum,   pins,                                   value,   rtv, tc
        // -----------------------------------, ------, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG1",         DSDriveModeM(DS_DriveMode::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG1", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG1",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "PG1",       DSDriveStateM(DS_DriveState::Off), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG2",         DSDriveModeM(DS_DriveMode::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG2", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG2",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "PG2",      DSDriveStateM(DS_DriveState::High), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::Low       , DIGITAL_DRV_MODE_LOW));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG1, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::Low       , DIGITAL_DRV_MODE_LOW));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG2, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));

    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);


    // Subtest 3: Test DriveState would be overwrite when DRIVEMODE is set to DS_DriveMode::High.
    InputTaskData dataTest3[] = {
        //                            taskEnum,  pins,                                   value,   rtv, tc
        // -----------------------------------, -----, ---------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",        DSDriveModeM(DS_DriveMode::High), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",       DSDriveStateM(DS_DriveState::Off), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG2",        DSDriveModeM(DS_DriveMode::High), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2", DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",           DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG2",       DSDriveStateM(DS_DriveState::Low), false, 1 }
    };
    UTL_DeviceSetupStruct test3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3, sizeof(dataTest3)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::High       , DIGITAL_DRV_MODE_HIGH));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern  , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Off         , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG1, DS_DriveState::High      , DIGITAL_DRV_STATE_HIGH));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::High       , DIGITAL_DRV_MODE_HIGH));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern  , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::Off         , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG2, DS_DriveState::High      , DIGITAL_DRV_STATE_HIGH));

    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //TEST_DEVICESETUP_PINMODESTATE

// ---------------------------------------------------------------------------

// DeviceSetupPinModeStateMultiSite: Validate setting is correct in Multi-site cases.
#if TEST_DEVICESETUP_PINMODESTATE_MULTISITE
TEST(DeviceSetupPinModeStateMultiSite)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 800;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                            taskEnum,   pins,                                    value,   rtv, tc
        //  ----------------------------------, ------, ----------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode,  "PG1",      DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG1",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG1",            DSLoadModeM(DS_LoadMode::VTT), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState,  "PG1",        DSDriveStateM(DS_DriveState::Low), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);

    // Subtest 2: Create Test2 data (Prep), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        //                            taskEnum,  pins,                                    value,   rtv, tc
        //  ----------------------------------, -----, ----------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",          DSDriveModeM(DS_DriveMode::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",     DSCompareModeM(DS_CompareMode::Mask), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",            DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",       DSDriveStateM(DS_DriveState::High), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::Low    , DIGITAL_DRV_MODE_LOW));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Off     , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG1, DS_DriveState::Low   , DIGITAL_DRV_STATE_LOW));

    // Subtest 3: Execute Test1 data for reduced/subset site (SITE_2 only).
    //            Confirm hardware updated for SITE_2 with Test1 data.
    //            Confirm hardware NOT updated for SITE_1 and SITE3 (still have Test2 data).
    if ((ActiveSites.IsSiteEnabled(SITE_1) == true) && (ActiveSites.IsSiteEnabled(SITE_2) == true) && (ActiveSites.IsSiteEnabled(SITE_3) == true)) {
        Sites SavedSites = ActiveSites;
        // 3.1:  scope down to single site and update hardware using test1 (only site2 have test1 data)
        RunTime.SetActiveSites(SITE_2);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == false);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckDriveMode (PG1, DS_DriveMode::Pattern   , DIGITAL_DRV_MODE_PATTERN));
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::VTT        , DIGITAL_LD_MODE_VTT));
        CHECK(CheckDriveState(PG1, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));
        Breakpoint ("Test1_S2");

        // 3.2 switch to other sites to make sure they are NOT updated (site1, site3 still have test2 data)
        Sites s1s3;
        s1s3 += SITE_1;
        s1s3 += SITE_3;
        RunTime.SetActiveSites(s1s3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(CheckDriveMode (PG1, DS_DriveMode::Low    , DIGITAL_DRV_MODE_LOW));
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask , DIGITAL_CMP_MODE_MASK));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::Off     , DIGITAL_LD_MODE_OFF));
        CHECK(CheckDriveState(PG1, DS_DriveState::Low   , DIGITAL_DRV_STATE_LOW));
        Breakpoint ("Test2_S1S3");

        // 3.3: restore back Test1 context across original sites (all sites now have test1 data)
        RunTime.SetActiveSites(SavedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckDriveMode (PG1, DS_DriveMode::Pattern   , DIGITAL_DRV_MODE_PATTERN));
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::VTT        , DIGITAL_LD_MODE_VTT));
        CHECK(CheckDriveState(PG1, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));
        Breakpoint ("Test1_S1S2S3");
    }

    // Subtest 4: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //TEST_DEVICESETUP_PINMODESTATE_MULTISITE 

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_PINMODESTATE_RTV
// DeviceSetupPinModeStateRtvTaskTest: Validate RTV task values update handling.
TEST(DeviceSetupPinModeStateRtvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 850;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                            taskEnum,  pins,                                    value,    rtv, tc
        // -----------------------------------, -----, ----------------------------------------, ------, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",      DSDriveModeM(DS_DriveMode::Pattern),  true, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",  DSCompareModeM(DS_CompareMode::Pattern),  true, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",            DSLoadModeM(DS_LoadMode::VTT),  true, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",        DSDriveStateM(DS_DriveState::Low),  true, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG2",      DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",            DSLoadModeM(DS_LoadMode::VTT), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG2",        DSDriveStateM(DS_DriveState::Low), false, 1 }
    };

    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::Pattern   , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::VTT        , DIGITAL_LD_MODE_VTT));
    CHECK(CheckDriveState(PG1, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::Pattern   , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::VTT        , DIGITAL_LD_MODE_VTT));
    CHECK(CheckDriveState(PG2, DS_DriveState::Low      , DIGITAL_DRV_STATE_LOW));
    Breakpoint ("Test1_ALL");

    test1.Tasks[0].Value = DSDriveModeM(DS_DriveMode::On);// Updates to BasicVar without TransactionCount update
    test1.Tasks[1].Value = DSCompareModeM(DS_CompareMode::Mask);// Updates to BasicVar without TransactionCount update
    test1.Tasks[2].Value = DSLoadModeM(DS_LoadMode::Rload);// Updates to BasicVar without TransactionCount update
    test1.Tasks[3].Value = DSDriveStateM(DS_DriveState::High);// Updates to BasicVar without TransactionCount update

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1, DS_DriveMode::On       , DIGITAL_DRV_MODE_ON));
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask   , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Rload     , DIGITAL_LD_MODE_RLOAD));
    CHECK(CheckDriveState(PG1, DS_DriveState::High    , DIGITAL_DRV_STATE_HIGH));
    CHECK(CheckDriveMode (PG2, DS_DriveMode::Pattern  , DIGITAL_DRV_MODE_PATTERN));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern, DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::VTT       , DIGITAL_LD_MODE_VTT));
    CHECK(CheckDriveState(PG2, DS_DriveState::Low     , DIGITAL_DRV_STATE_LOW));
    Breakpoint ("Test1_RTV1");

    // test Non-Scalar rtv value
    DSDriveModeM DriveModeValue(DS_DriveMode::On);
    DriveModeValue[SITE_1] = DS_DriveMode::Pattern;
    test1.Tasks[0].Value = DriveModeValue;

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    Breakpoint ("Test1_RTV2");
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);


    subTestHeader("Create Test2 data for validating Non-Scalar RTV value");
    {
        DSDriveModeM DriveModeValue(DS_DriveMode::On);
        DriveModeValue[SITE_1] = DS_DriveMode::Pattern;

        DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
        CompareModeValue[SITE_1] = DS_CompareMode::Pattern;

        DSDriveStateM DriveStateValue(DS_DriveState::Low);
        DriveStateValue[SITE_1] = DS_DriveState::High;

        InputTaskData dataTest2[] = {
            //                            taskEnum,  pins,            value,   rtv, tc
            // -----------------------------------, -----, ----------------, -----, --
            {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",   DriveModeValue,  true, 1 },
            { UTL_DeviceSetupTaskEnum::CompareMode, "PG1", CompareModeValue,  true, 1 },
            {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",  DriveStateValue,  true, 1 },
        };
        UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

        Sites SavedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);
        CHECK(CheckDriveMode (PG1, DS_DriveMode::Pattern, DIGITAL_DRV_MODE_PATTERN));
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern, DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckDriveState(PG1, DS_DriveState::High, DIGITAL_DRV_STATE_HIGH));

        RunTime.SetActiveSites(SavedSites - SITE_1);
        CHECK(CheckDriveMode (PG1, DS_DriveMode::On, DIGITAL_DRV_MODE_ON));
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask, DIGITAL_CMP_MODE_MASK));
        CHECK(CheckDriveState(PG1, DS_DriveState::Low, DIGITAL_DRV_STATE_LOW));

        RunTime.SetActiveSites(SavedSites);

        // Clear Test data
        UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif // TEST_DEVICESETUP_PINMODESTATE_RTV

// ---------------------------------------------------------------------------

// DeviceSetupPinModeStateDulpicateTaskTest: Cover the handling of same values but different pins.
#if TEST_DEVICESETUP_PINMODESTATE_DUPLICATE
TEST(DeviceSetupPinModeStateDuplicateTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 900;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                            taskEnum,  pins,                                    value,   rtv, tc
        //  ----------------------------------, -----, ----------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",          DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",            DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",        DSDriveStateM(DS_DriveState::Low), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG2",          DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",            DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG2",        DSDriveStateM(DS_DriveState::Low), false, 1 }
    };

    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode (PG1+PG2, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode   (PG1+PG2, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1+PG2, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckDriveState(PG1+PG2, DS_DriveState::Off      , DIGITAL_DRV_STATE_OFF));
    Breakpoint ("Test1_ALL");

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_PINMODESTATE_DUPLICATE

// ---------------------------------------------------------------------------

// DeviceSetupPinModeStateNonScalarTest: Validate Non Scalar task values.
#if TEST_DEVICESETUP_PINMODESTATE_NONSCALAR
TEST(DeviceSetupPinModeStateNonScalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 950;
    if ((ActiveSites.IsSiteEnabled(SITE_1) == true) && (ActiveSites.IsSiteEnabled(SITE_2) == true) && (ActiveSites.IsSiteEnabled(SITE_3) == true)) {
        Sites SavedSites = ActiveSites;
        // Test: Create Non-Scalar value.
        DSDriveModeM DriveModeValue(DS_DriveMode::Pattern);
        DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
        DSLoadModeM LoadModeValue(DS_LoadMode::VTT);
        DSDriveStateM DriveStateValue(DS_DriveState::Low); 
        DriveModeValue[SITE_1] = DS_DriveMode::High;
        CompareModeValue[SITE_1] = DS_CompareMode::Pattern;
        LoadModeValue[SITE_1] = DS_LoadMode::Rload;
        DriveStateValue[SITE_1] = DS_DriveState::High;
        // Subtest 1: Create Test1 data (Prep).
        InputTaskData dataTest1[] = {
            //                            taskEnum,  pins,            value,   rtv, tc
            //     -------------------------------, -----,   --------------, -----, --
            {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",   DriveModeValue, false, 1 },
            { UTL_DeviceSetupTaskEnum::CompareMode, "PG1", CompareModeValue, false, 1 },
            {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",    LoadModeValue, false, 1 },
            {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",  DriveStateValue, false, 1 },
        };

        UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);

        RunTime.SetActiveSites(SITE_1);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == false);
        CHECK(CheckDriveMode  (    PG1,      DS_DriveMode::High,    DIGITAL_DRV_MODE_HIGH));
        CHECK(CheckCmpMode    (    PG1, DS_CompareMode::Pattern, DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckLoadMode   (    PG1,      DS_LoadMode::Rload,    DIGITAL_LD_MODE_RLOAD));
        CHECK(CheckDriveState (    PG1,     DS_DriveState::High,   DIGITAL_DRV_STATE_HIGH));
        RunTime.SetActiveSites(SITE_2+SITE_3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(CheckDriveMode  (    PG1, DS_DriveMode::Pattern, DIGITAL_DRV_MODE_PATTERN));
        CHECK(CheckCmpMode    (    PG1,  DS_CompareMode::Mask,    DIGITAL_CMP_MODE_MASK));
        CHECK(CheckLoadMode   (    PG1,      DS_LoadMode::VTT,      DIGITAL_LD_MODE_VTT));
        CHECK(CheckDriveState (    PG1,    DS_DriveState::Low,    DIGITAL_DRV_STATE_LOW));
        RunTime.SetActiveSites(SavedSites);
        Breakpoint ("Test1_ALL");

        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif //TEST_DEVICESETUP_PINMODESTATE_NONSCALAR

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_PATTERN
TEST(DeviceSetupPatternTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 1000;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins(AllPins);
    CHECK(setupObjects.Valid());

    TMResultM resultM;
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

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
    }
    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,           value,   rtv, tc
            // --------------------------------------, -----, ---------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Th0"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
    }
    {
        InputTaskData ExecutePattern[] = {
            //                               taskEnum,  pins,                 value,   rtv, tc
            // --------------------------------------, -----, ---------------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat0.Pat0"), false, 1 },
        };
        UTL_DeviceSetupStruct ExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, ExecutePattern, sizeof(ExecutePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), ExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        TMResultM resultM;
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
    }
    subTestHeader("KeepAlivePattern task");
    {
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum, pins,             value,   rtv, tc
            // ----------------------------------------, ----, -----------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "", StringS("PatKap"), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);


        DIGITAL.TestPattern(StringS("Pat0"));
        TIME.Wait(1.0);

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }
    {
        InputTaskData KeepAlivePattern[] = {
            //                                 taskEnum, pins,        value,   rtv, tc
            // ----------------------------------------, ----, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS(""), false, 1 },
        };
        UTL_DeviceSetupStruct KeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, KeepAlivePattern, sizeof(KeepAlivePattern)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), KeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DIGITAL.TestPattern(StringS("Pat0"));
        TIME.Wait(1.0);

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap == Pattern());
        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }

    subTestHeader("Multiple Pattern tasks");
    {
        InputTaskData PatternTask[] = {
            //                               taskEnum, pins,            value,   rtv, tc
            // --------------------------------------, ----, ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,   "",  StringS("Pat0"), false, 1 },
            { UTL_DeviceSetupTaskEnum::ExecutePattern,   "",  StringS("Pat1"), false, 1 },
        };
        UTL_DeviceSetupStruct PatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, PatternTask, sizeof(PatternTask)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), PatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    {
        InputTaskData PatternTask[] = {
            //                                 taskEnum, pins,             value,   rtv, tc
            // ----------------------------------------, ----, -----------------, -----, --
            {   UTL_DeviceSetupTaskEnum::ExecutePattern,   "",   StringS("Pat0"), false, 1 },
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "", StringS("PatKap"), false, 1 },
        };
        UTL_DeviceSetupStruct PatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, PatternTask, sizeof(PatternTask)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), PatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap == Pattern(""));
        DigitalPatternStatusM status(DIGITAL_PATTERN_KAP);
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ClearActiveKeepAlivePattern();
    }
    {
        InputTaskData PatternTask[] = {
            //                                 taskEnum, pins,             value,   rtv, tc
            // ----------------------------------------, ----, -----------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "", StringS("PatKap"), false, 1 },
            {   UTL_DeviceSetupTaskEnum::ExecutePattern,   "",   StringS("Pat0"), false, 1 },
        };
        UTL_DeviceSetupStruct PatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, PatternTask, sizeof(PatternTask)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), PatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap == Pattern("PatKap"));
        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);
    }

    subTestHeader("HaltPattern task");
    {
        InputTaskData HaltPatternTask[] = {
            //                            taskEnum, pins,             value,   rtv, tc
            // -----------------------------------, ----, -----------------, -----, --
            { UTL_DeviceSetupTaskEnum::HaltPattern,   "",       StringS(""), false, 1 },
        };
        UTL_DeviceSetupStruct PatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, HaltPatternTask, sizeof(HaltPatternTask)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), PatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);

        DigitalPatternStatusM status(DIGITAL_PATTERN_IDLE);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }

    ev_RunTime.Zap();
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
}
#endif //TEST_DEVICESETUP_PATTERN

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_DELAY
TEST(DeviceSetupDelayTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 1050;

    // test delay 0s
    {
        FloatS delay = 0_s;
        InputTaskData Delay[] = {
            //                      taskEnum, pins,   value,   rtv, tc
            // -----------------------------, ----, -------, -----, --
            { UTL_DeviceSetupTaskEnum::Delay,    "",  delay, false, 1 },
        };
        UTL_DeviceSetupStruct Delay_DeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, Delay, sizeof(Delay)/sizeof(InputTaskData));

        TIME.StartTimer();
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        FloatS ElapsedTime = TIME.StopTimer();
        CHECK(ElapsedTime >= delay);
    }

    // test delay 100ms
    {
        FloatS delay = 100_ms;
        InputTaskData Delay[] = {
            //                      taskEnum, pins,   value,   rtv, tc
            // -----------------------------, ----, -------, -----, --
            { UTL_DeviceSetupTaskEnum::Delay,   "",   delay, false, 1 },
        };
        UTL_DeviceSetupStruct Delay_DeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, Delay, sizeof(Delay)/sizeof(InputTaskData));

        TIME.StartTimer();
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        FloatS ElapsedTime = TIME.StopTimer();
        CHECK(ElapsedTime >= delay);
    }

    // test delay 200ms
    {
        FloatS delay = 200_ms;
        InputTaskData Delay[] = {
            //                      taskEnum, pins,   value,   rtv, tc
            // -----------------------------, ----, -------, -----, --
            { UTL_DeviceSetupTaskEnum::Delay,   "",   delay, false, 1 },
        };
        UTL_DeviceSetupStruct Delay_DeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, Delay, sizeof(Delay)/sizeof(InputTaskData));

        TIME.StartTimer();
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        FloatS ElapsedTime = TIME.StopTimer();
        CHECK(ElapsedTime >= delay);
    }

    // test delay 100ms+200ms
    {
        InputTaskData Delay[] = {
            //                      taskEnum, pins,          value,   rtv, tc
            // -----------------------------, ----, --------------, -----, --
            { UTL_DeviceSetupTaskEnum::Delay,   "", FloatS(100_ms), false, 1 },
            { UTL_DeviceSetupTaskEnum::Delay,   "", FloatS(200_ms), false, 1 },
        };
        UTL_DeviceSetupStruct Delay_DeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, Delay, sizeof(Delay)/sizeof(InputTaskData));

        TIME.StartTimer();
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        FloatS ElapsedTime = TIME.StopTimer();
        CHECK(ElapsedTime >= 300_ms);
    }

    // test delay task would wait for posted system delay to expire 
    {
        InputTaskData Delay[] = {
            //                      taskEnum, pins,         value,   rtv, tc
            // -----------------------------, ----, -------------, -----, --
            { UTL_DeviceSetupTaskEnum::Delay,   "", FloatS(30_ms), false, 1 },
        };
        UTL_DeviceSetupStruct Delay_DeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, Delay, sizeof(Delay)/sizeof(InputTaskData));

        FloatS ElapsedTime;
        TIME.StartTimer();
        delayMgr->QueueSystemDelay(500_ms);
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        ElapsedTime = TIME.StopTimer();
        UT_DEBUG::checkClose(ElapsedTime, FloatS(530_ms), 0.01);

        // DisableSystemDelays
        TIME.DisableSystemDelays();
        TIME.StartTimer();
        delayMgr->QueueSystemDelay(500_ms);
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        ElapsedTime = TIME.StopTimer();
        UT_DEBUG::checkClose(ElapsedTime, FloatS(30_ms), 0.01);

        // EnableSystemDelays
        TIME.EnableSystemDelays();
        TIME.StartTimer();
        delayMgr->QueueSystemDelay(500_ms);
        UTLGenerateDigitalDeviceSetupEvent(PinML(""), Delay_DeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE);
        ElapsedTime = TIME.StopTimer();
        UT_DEBUG::checkClose(ElapsedTime, FloatS(530_ms), 0.01);
    }
}
#endif //TEST_DEVICESETUP_DELAY

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_IOL_IOH
TEST(DeviceSetupIolIoh)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 1100;


    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                     taskEnum,   pins,            value,   rtv, tc
        // ----------------------------, ------, ----------------, -----, --
        {  UTL_DeviceSetupTaskEnum::Iol,  "PG1", FloatM(  "0.0A"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Ioh,  "PG1", FloatM(  "1uA"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Iol,  "PG1", FloatM(  "10.uA"), false, 1 },
        {  UTL_DeviceSetupTaskEnum::Ioh,  "PG1", FloatM(  "200A"), false, 1 },
    };

    // Verify there is no error which using IOL/IOH wutg GX1
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif /// TEST_DEVICESETUP_IOL_IOH

// ---------------------------------------------------------------------------

#if TEST_DEVICESETUP_SPR191248
// DeviceSetup_SPR191248: All RTV values with reduced pins per task as compared to property manager composite pins
TEST(DeviceSetup_SPR191248)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 1200;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                            taskEnum,          pins,                                         value,   rtv, tc
        // -----------------------------------, -------------, ---------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::DriveMode  , "AllPG"      , DSDriveModeM(DS_DriveMode::Pattern)          , false, 0 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "AllPG"      , DSCompareModeM(DS_CompareMode::Pattern)      , false, 0 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 0, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test1, UTL_DeviceSetupTaskAction::EXECUTE);

    InputTaskData dataTest2[] = {
        //                            taskEnum,          pins,                                         value,   rtv, tc
        // -----------------------------------, -------------, ---------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::Vil        , "AllPG-PG1"  , FloatM(  "0.0V")                             ,  true, 0 },  // [ 0]
        { UTL_DeviceSetupTaskEnum::Vih        , "AllPG-PG1"  , FloatM(  "Site(2.145V, 2.145V)")             ,  true, 0 },  // [ 1]
        { UTL_DeviceSetupTaskEnum::Vol        , "AllPG-PG1"  , FloatM(  "Site(0.858V, 0.858V)")             ,  true, 0 },  // [ 2]
        { UTL_DeviceSetupTaskEnum::Voh        , "AllPG-PG1"  , FloatM(  "Site(1.287V, 1.287V)")             ,  true, 0 },  // [ 3]
        { UTL_DeviceSetupTaskEnum::Vil        , "PG1"        , FloatM(  "0.0V")                             ,  true, 0 },  // [ 4]
        { UTL_DeviceSetupTaskEnum::Vih        , "PG1"        , FloatM(  "Site(1.250V, 1.250V)")             ,  true, 0 },  // [ 5]
        { UTL_DeviceSetupTaskEnum::Vol        , "PG1"        , FloatM(  "Site(0.500V, 0.500V)")             ,  true, 0 },  // [ 6]
        { UTL_DeviceSetupTaskEnum::Voh        , "PG1"        , FloatM(  "Site(0.750V, 0.750V)")             ,  true, 0 },  // [ 7]
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 0, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVil(AllPG-PG1, 0.0_V));
    CHECK(CheckVih(AllPG-PG1, 2.145_V));
    CHECK(CheckVol(AllPG-PG1, 0.858_V));
    CHECK(CheckVoh(AllPG-PG1, 1.287_V));
    CHECK(CheckVil(      PG1, 0.0_V));
    CHECK(CheckVih(      PG1, 1.25_V));
    CHECK(CheckVol(      PG1, 0.50_V));
    CHECK(CheckVoh(      PG1, 0.75_V));
    Breakpoint ("Test1_SPR191248");

    // Subtest 3: Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(AllPG, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_SPR191248

// ---------------------------------------------------------------------------
