//-----------------------------------------------------------------------------
// Digital PD3xDeviceSetupEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTLDeviceSetupSupport.h"
#include <limits>
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "unit_test/UnitTestDebug.h"
#include "UNO_DeviceSetupEnums.h"
#include "UTL_ModelInterface.h"
#include "cosmlib/autolog/AutoLog.h"
#include "digital/pd3x_digital/pd3x_digital_levels.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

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
#define TEST_DEVICESETUP_PINMODESTATE_MULTISITE               1
#define TEST_DEVICESETUP_PINMODESTATE_RTV                     1
#define TEST_DEVICESETUP_PINMODESTATE_DUPLICATE               1
#define TEST_DEVICESETUP_PINMODESTATE_NONSCALAR               1
#define TEST_DEVICESETUP_PATTERN                              1
#define TEST_DEVICESETUP_DELAY                                0


#define invalidMeasure  -NAN

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    int UniqueId;

    UTL_DRIVER_MANAGER *dvrMgr   = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DELAY_MANAGER  *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

    // ---------------------------------------------------------------------------

#ifdef UNUSED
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

#ifdef UNUSED
    void TraceMarker(std::string const &traceMarker)
    {
      if (Core::TesterBus::TesterItf::isLoggingOn()) {
        Cosmos::AutoLog log;
        log << "PD3xTraceMark: " << traceMarker << std::endl;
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

    void UTLGenerateDigitalDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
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

    unsigned short convertVoltToHex(double voltage, double lsb, unsigned int regMask)
    {

        double regLsbInv(1/lsb);
        unsigned int hwVal(static_cast<int>(round( fabs(voltage) * regLsbInv) ));

        if (voltage < 0)
            hwVal = ~hwVal + 1;

        hwVal &= regMask;
        return hwVal;
    }

    bool CheckDriveMode(const UTL::PinML &pins, DS_DriveMode value, DIGITAL_DRV_MODE expect_value)
    {
        return UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetDriveMode(pins));
    }

    bool CheckCmpMode(const UTL::PinML &pins, DS_CompareMode value, DIGITAL_CMP_MODE expect_value)
    {
        unsigned int expect(0xf);
        switch (value) {
            case DS_CompareMode::Pattern: expect = 0; break;
            case DS_CompareMode::Mask:    expect = 1; break;
        }
        //cout << "CheckCmpMode(pins=" << pins << ", expect_value_=" << expect_value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PSR_MODE_STB", PD3::PSR_MODE_STB, PD3::PSR_MODE_STB_MASK, PD3::PSR_MODE_STB_MASK_OFFSET, expect) &&
               UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetCompareMode(pins));
    }

    bool CheckLoadMode(const UTL::PinML &pins, DS_LoadMode value, DIGITAL_LOAD_MODE expect_value)
    {
        unsigned int expect_PE_DUT_CONNECT_DCL_LOAD_value(0xF);
        switch (value) {
            case DS_LoadMode::Off:    expect_PE_DUT_CONNECT_DCL_LOAD_value = 0; break;
            case DS_LoadMode::Active: expect_PE_DUT_CONNECT_DCL_LOAD_value = 1; break;
            case DS_LoadMode::Rload:  expect_PE_DUT_CONNECT_DCL_LOAD_value = 2; break;
        }
        //cout << "CheckLoadMode(pins=" << pins << ", expect_value=" << expect_PE_DUT_CONNECT_DCL_LOAD_value << endl;
        return UT_DEBUG::checkRegister(pins, "PE_DUT_CONNECT", PD3::PE_DUT_CONNECT, PD3::PE_DUT_CONNECT_DCL_LOAD, PD3::PE_DUT_CONNECT_DCL_LOAD_OFFSET, expect_PE_DUT_CONNECT_DCL_LOAD_value) &&
               UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetLoadMode(pins));
    }

    bool CheckDriveState(const UTL::PinML &pins, DS_DriveState value, DIGITAL_DRV_STATE expect_value)
    {
        // DriveState can only validate Cache, the register should be verified on hardware
        //cout << "CheckDriveState(pins=" << pins << ", expect_value=" << expect_value << endl;
        return UT_DEBUG::checkEqual(pins, expect_value, DIGITAL.GetDriveState(pins));
    }

    bool CheckVol(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, PE_CMP_VOL_REF_VAL_LSB, PE_CMP_VOL_REF_VAL);
        //cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_CMP_VOL_REF", PE_CMP_VOL_REF, PE_CMP_VOL_REF_VAL, PE_CMP_VOL_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVol(pins), 0.01);
    }

    bool CheckVol(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VolValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, PE_CMP_VOL_REF_VAL_LSB, PE_CMP_VOL_REF_VAL);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVol(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "PE_CMP_VOL_REF", PE_CMP_VOL_REF, PE_CMP_VOL_REF_VAL, PE_CMP_VOL_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VolValues, DIGITAL.GetVol(pins), 0.01);
    }

    bool CheckVoh(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, PE_CMP_VOH_REF_VAL_LSB, PE_CMP_VOH_REF_VAL);
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_CMP_VOH_REF", PE_CMP_VOH_REF, PE_CMP_VOH_REF_VAL, PE_CMP_VOH_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVoh(pins), 0.01);
    }

    bool CheckVoh(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VohValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, PE_CMP_VOH_REF_VAL_LSB, PE_CMP_VOH_REF_VAL);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "PE_CMP_VOH_REF", PE_CMP_VOH_REF, PE_CMP_VOH_REF_VAL, PE_CMP_VOH_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VohValues, DIGITAL.GetVoh(pins), 0.01);
    }

    inline double promoteIValue(double iValue)
    {
        double actualIValue(iValue);
        double const absIValue(fabs(iValue));
        if (absIValue < DEF_CURRENT) {
            if (iValue >= 0.0)
                actualIValue = DEF_CURRENT;
            else
                actualIValue = -DEF_CURRENT;
        }
        return actualIValue; 
    }

    unsigned int ConvertDouble2Hex(double val, double lsb)
    {
        double regLsbInv(1/lsb);
        return static_cast<unsigned int>(static_cast<int>(round( fabs(promoteIValue(val)) * regLsbInv) ));
    }

    bool CheckIol(const UTL::PinML &pins, double value)
    {
        int expect = ConvertDouble2Hex(value, PE_ISOURCE_REF_VAL_LSB);
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_ISOURCE_REF", PE_ISOURCE_REF, PE_ISOURCE_REF_VAL, PE_ISOURCE_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetIol(pins), 0.01);
    }

    bool CheckIol(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VohValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = ConvertDouble2Hex(_value, PE_ISOURCE_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "PE_ISOURCE_REF", PE_ISOURCE_REF, PE_ISOURCE_REF_VAL, PE_ISOURCE_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VohValues, DIGITAL.GetIol(pins), 0.01);
    }

    bool CheckIoh(const UTL::PinML &pins, double value)
    {
        int expect = ConvertDouble2Hex(value, PE_ISINK_REF_VAL_LSB);
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_ISINK_REF", PE_ISINK_REF, PE_ISINK_REF_VAL, PE_ISINK_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetIoh(pins), 0.01);
    }

    bool CheckIoh(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VohValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = ConvertDouble2Hex(_value, PE_ISINK_REF_VAL_LSB);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVoh(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "PE_ISINK_REF", PE_ISINK_REF, PE_ISINK_REF_VAL, PE_ISINK_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VohValues, DIGITAL.GetIoh(pins), 0.01);
    }

    bool CheckRlv(const UTL::PinML &pins, double value)
    {
        static const int RESISTOR_LOAD_COUNT = 5;
        struct RlvRes
        {
            double rlv;
            unsigned int res_bits;
        };

        const RlvRes rlv_res[RESISTOR_LOAD_COUNT] = {
            {    50.0,   0x4},    
            {   350.0,   0x3},
            {  3000.0,   0x2},
            { 27000.0,   0x1},
            {252000.0,   0x0},
        };

        int expect(rlv_res[RESISTOR_LOAD_COUNT-1].res_bits);
        for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
            if (value <=  rlv_res[i].rlv + std::numeric_limits<double>::epsilon()) {
                expect = rlv_res[i].res_bits;
                break;
            }
        }

        //cout << "CheckRlv(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_RLOAD", PE_RLOAD, PE_RLOAD_VAL, PE_RLOAD_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetRlv(pins), 0.01);
    }

    bool CheckRlv(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D RlvValues(pins.GetNumPins(), value);

        static const int RESISTOR_LOAD_COUNT = 5;
        struct RlvRes
        {
            double rlv;
            unsigned int res_bits;
        };

        
        const RlvRes rlv_res[RESISTOR_LOAD_COUNT] = {
            {    50.0,   0x4},    
            {   350.0,   0x3},
            {  3000.0,   0x2},
            { 27000.0,   0x1},
            {252000.0,   0x0},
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
        return UT_DEBUG::checkRegister(pins, "PE_RLOAD", PE_RLOAD, PE_RLOAD_VAL, PE_RLOAD_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, RlvValues, DIGITAL.GetRlv(pins), 0.01);
    }

    bool CheckVref(const UTL::PinML &pins, double value)
    {
        int expect = convertVoltToHex(value, PE_VREF_REF_VAL_LSB, PE_VREF_REF_VAL);
        //cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expect << endl;
        return UT_DEBUG::checkRegister(pins, "PE_VREF_REF", PE_VREF_REF, PE_VREF_REF_VAL, PE_VREF_REF_VAL_OFFSET, expect) &&
                UT_DEBUG::checkClose(pins, value, DIGITAL.GetVref(pins), 0.01);
    }

    bool CheckVref(const UTL::PinML &pins, FloatM value)
    {
        UnsignedM1D expectValues(pins.GetNumPins());
        FloatM1D VrefValues(pins.GetNumPins(), value);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            double _value = value[*siteItr];
            int expect = convertVoltToHex(_value, PE_VREF_REF_VAL_LSB, PE_VREF_REF_VAL);
            expectValues[*siteItr] = expect;
        }
        //cout << "CheckVref(pins=" << pins << ", value=" << value << ", expect=" << expectValues << endl;
        return UT_DEBUG::checkRegister(pins, "PE_VREF_REF", PE_VREF_REF, PE_VREF_REF_VAL, PE_VREF_REF_VAL_OFFSET, expectValues)&& 
                UT_DEBUG::checkClose(pins, VrefValues, DIGITAL.GetVref(pins), 0.01);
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
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , IntM(  "1")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , IntM(  "2")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , IntM( "1"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , IntM("-1"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , IntM("680")     , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , IntM(  "1")     , false, 1 }
    };

    FillDeviceSetupTask(setup, dataTest, sizeof(dataTest)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, setup, UTL_DeviceSetupTaskAction::PREP));

    subTestHeader("No-op task.");
    {
        InputTaskData dataTest1[] = {
            // taskEnum                                  , pins       , value            , rtv  , tc
            // ------------------------------------------, -----------, ---------------- , -----, ---
            { UTL_DeviceSetupTaskEnum::Vil               , "PG1"      , FloatM(   "1.0V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::Vih               , "PG1"      , FloatM(   "2.0V"), false, 1 }
        };
        UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    }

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

    // Create invalid DriveMode data
    subTestHeader("Invalid PD3x DriveMode value.");
    InputTaskData invalidDriveMode[] = {
        //                          taskEnum,  pins,                               value,   rtv, tc
        // ---------------------------------, -----, -----------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::DriveMode, "PG1", static_cast<DSDriveModeM>(99)      , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode, "PG1", static_cast<DSDriveModeM>(-1)      , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode, "PG1", DSDriveModeM(DS_DriveMode::Low)    , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode, "PG1", DSDriveModeM(DS_DriveMode::High)   , false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveMode, "PG1", DSDriveModeM(DS_DriveMode::On)     , false, 1 },
    };
    UTL_DeviceSetupStruct invalidDriveModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidDriveMode, sizeof(invalidDriveMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidDriveModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid LoadMode data
    subTestHeader("Invalid PD3x LoadMode value.");
    InputTaskData invalidLoadMode[] = {
        //                         taskEnum,  pins,                         value,   rtv, tc
        // --------------------------------, -----, -----------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::LoadMode, "PG1",  static_cast<DSLoadModeM>(99), false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode, "PG1",  static_cast<DSLoadModeM>(-1), false, 1 },
        { UTL_DeviceSetupTaskEnum::LoadMode, "PG1", DSLoadModeM(DS_LoadMode::VTT), false, 1 },
    };
    UTL_DeviceSetupStruct invalidLoadModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidLoadMode, sizeof(invalidLoadMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidLoadModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid CompareMode data
    subTestHeader("Invalid PD3x CompareMode value.");
    InputTaskData invalidCompareMode[] = {
        //                            taskEnum,  pins,                            value,   rtv, tc
        // -----------------------------------, -----, --------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1", static_cast<DSCompareModeM>( 99), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",  static_cast<DSCompareModeM>(-1), false, 1 },
    };
    UTL_DeviceSetupStruct invalidCompareModeDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidCompareMode, sizeof(invalidCompareMode)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidCompareModeDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid DriveState data
    subTestHeader("Invalid PD3x DriveState value.");
    InputTaskData invalidDriveState[] = {
        //                           taskEnum,  pins,                              value,   rtv, tc
        // ----------------------------------, -----, ----------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::DriveState, "PG1",    static_cast<DSDriveStateM>( 99), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState, "PG1",     static_cast<DSDriveStateM>(-1), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState, "PG1",  DSDriveStateM(DS_DriveState::Low), false, 1 },
        { UTL_DeviceSetupTaskEnum::DriveState, "PG1", DSDriveStateM(DS_DriveState::High), false, 1 },
    };
    UTL_DeviceSetupStruct invalidDriveStateDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidDriveState, sizeof(invalidDriveState)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PG1, invalidDriveStateDeviceSetup, UTL_DeviceSetupTaskAction::PREP));

    // Create invalid Pattern data
    subTestHeader("Invalid PD3x ExecutePattern/KeepAlivePattern value with Pattern not setup correctly.");
    InputTaskData invalidExecutePattern[] = {
        //                               taskEnum,  pins,                   value,   rtv, tc
        // --------------------------------------, -----, -----------------------, -----, --
        { UTL_DeviceSetupTaskEnum::ExecutePattern,    "", StringS("Pat_NotExist"), false, 1 },
    };
    UTL_DeviceSetupStruct invalidExecutePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidExecutePattern, sizeof(invalidExecutePattern)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    InputTaskData invalidKeepAlivePattern[] = {
        //                                 taskEnum,  pins,                      value,   rtv, tc
        // ----------------------------------------, -----, --------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::KeepAlivePattern,    "", StringS("PatKap_NotExist"), false, 1 },
    };
    UTL_DeviceSetupStruct invalidKeepAlivePatternDeviceSetup = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, invalidKeepAlivePattern, sizeof(invalidKeepAlivePattern)/sizeof(InputTaskData));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidKeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));

    // Pattern setup correctly
    subTestHeader("Invalid PD3x ExecutePattern/KeepAlivePattern value with Pattern setup correctly");
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins(AllPins);
    CHECK(setupObjects.Valid());

    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""),   invalidExecutePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
    NEGATIVE(UTLGenerateDigitalDeviceSetupEvent(PinML(""), invalidKeepAlivePatternDeviceSetup, UTL_DeviceSetupTaskAction::EXECUTE));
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
        // taskEnum                                  , pins       , value            , rtv  , tc
        // ------------------------------------------, -----------, ---------------- , -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(   "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(   "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM( "-1.5mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("3000Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(   "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);

    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.5_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 3: Create Test2 data (Prep), Dump Test2 data (Dump), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "0.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM( "1.4mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM("-1.4mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.0V"), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 0.5_V));
    CHECK(CheckVoh(PG1, 1.5_V));
    CHECK(CheckIol(PG1, 1.4_mA));
    CHECK(CheckIoh(PG1, -1.4_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.0_V));
    Breakpoint ("Test2_ALL");

    // Subtest 4: Execute Test1 again
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.5_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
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
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM( "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM("-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);

    // Subtest 2: Create Test2 data (Prep), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.2V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.2V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM( "1.5mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM("-1.5mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.2_V));
    CHECK(CheckVoh(PG1, 2.2_V));
    CHECK(CheckIol(PG1, 1.5_mA));
    CHECK(CheckIoh(PG1, -1.5_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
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
        CHECK(CheckVol(PG1, 1.0_V));
        CHECK(CheckVoh(PG1, 2.0_V));
        CHECK(CheckIol(PG1, 1.3_mA));
        CHECK(CheckIoh(PG1, -1.3_mA));
        CHECK(CheckRlv(PG1, 350_Ohm));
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
        CHECK(CheckVol(PG1, 1.2_V));
        CHECK(CheckVoh(PG1, 2.2_V));
        CHECK(CheckIol(PG1, 1.5_mA));
        CHECK(CheckIoh(PG1, -1.5_mA));
        CHECK(CheckRlv(PG1, 350_Ohm));
        CHECK(CheckVref(PG1, 1.5_V));
        Breakpoint ("Test2_S1S3");

        // 3.3: restore back Test1 context across original sites (all sites now have test1 data)
        RunTime.SetActiveSites(SavedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckVol(PG1, 1.0_V));
        CHECK(CheckVoh(PG1, 2.0_V));
        CHECK(CheckIol(PG1, 1.3_mA));
        CHECK(CheckIoh(PG1, -1.3_mA));
        CHECK(CheckRlv(PG1, 350_Ohm));
        CHECK(CheckVref(PG1, 1.5_V));
        Breakpoint ("Test1_S1S2S3");
    }

    // Subtest 4: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_EXECUTE_TEST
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
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM( "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM("-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Update global transaction count and transaction count for one of the level (VIH)
    test1.Tasks[1].Value = FloatM("2.2V");   // Updates to BasicVar with TransactionCount update
    test1.Tasks[1].TransactionCount++;
    test1.Tasks[2].Value = FloatM("3000Ohm");   // Updates to BasicVar without TransactionCount update does no-action
    // test1.Tasks[3].TransactionCount++;
    test1.GlobalTransactionCount++;
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.2_V));  // New value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm)); // Old value, No updates as TransactionCount was not bumped
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_NewVIH");

    // Subtest 4: Update task transaction count for one of the level (VOH), but no global transaction count update (results in no-action)
    test1.Tasks[1].Value = FloatM("1.6V");   // Updates to BasicVar with TransactionCount update
    test1.Tasks[1].TransactionCount++;
    // test1.GlobalTransactionCount++;       // No updates to globacl transaction count, results in no-action
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.2_V));   // Old value, No updates as global transaction count was not bumped
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm)); 
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_SameGTC_NoAction");

    // Subtest 5: Update global transaction count and PREP will pick VOH updates
    test1.GlobalTransactionCount++;  // Updates to globacl transaction count, results in VOH updates to happen
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 1.6_V));   // New VOH value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm)); 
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
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(   "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(   "2.0V"), true , 1 },  // RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM( "-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("3000Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(   "1.5V"), true , 1 }  // RunTimeVariant (RTV) cell
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Update RTV values of both BasicVar (VOH, VREF). No updates needed to task/global transaction count
    test1.Tasks[1].Value = FloatM("2.5V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[5].Value = FloatM("1.8V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.5_V));  // New RTV value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 1.8_V));  // New RTV value
    Breakpoint ("Test1_RTV1");

    // Subtest 3: Update RTV values of single BasicVar (VOH). No updates needed to task/global transaction count
    test1.Tasks[1].Value = FloatM("1.6V");   // Updates to BasicVar with TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 1.6_V));  // New RTV value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 1.8_V));  // Last RTV value

    Breakpoint ("Test1_RTV2");

    // Subtest 4: Update RTV values of both BasicVar (VOH, VREF). No updates needed to task/global transaction count
    test1.Tasks[1].Value = FloatM("3.0V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[5].Value = FloatM("2.0V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 3.0_V));  // New RTV value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 2.0_V));  // New RTV value
    Breakpoint ("Test1_RTV3");

    // Subtest 5: Update RTV values of none of the BasicVar. No updates needed to task/global transaction count
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 3.0_V));  // Last RTV value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, 2.0_V));  // Last RTV value
    Breakpoint ("Test1_RTV4");

    // Subtest 6: Update RTV values of both BasicVar (VIH, VOH) to Non-Scalar values. No updates needed to task/global transaction count
    FloatM VohValue("3.0V");
    VohValue[SITE_1] = 2.99;
    FloatM VrefValue("2.0V");
    VrefValue[SITE_1] = 1.99;
    test1.Tasks[1].Value = VohValue;   // Updates to BasicVar without TransactionCount update
    test1.Tasks[5].Value = VrefValue;// Updates to BasicVar without TransactionCount update

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, VohValue));  // New RTV value
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 3000_Ohm));
    CHECK(CheckVref(PG1, VrefValue));  // New RTV value
    Breakpoint ("Test1_RTV5");

    // Subtest 7: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    subTestHeader("Create Test data for validating Non-Scalar RTV value");
    {
        FloatM VohValue("3.0V");
        VohValue[SITE_1] = 2.99;
        FloatM VrefValue("2.0V");
        VrefValue[SITE_1] = 1.99;

        InputTaskData dataTest[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , VohValue        , true , 1 },
            { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , VrefValue       , true , 1 },
        };
        UTL_DeviceSetupStruct test = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest, sizeof(dataTest)/sizeof(InputTaskData));
        UTLGenerateDigitalDeviceSetupEvent(PG1, test, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(CheckVoh(PG1, VohValue));
        CHECK(CheckVref(PG1, VrefValue));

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
        { UTL_DeviceSetupTaskEnum::Vol, "P000", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P000", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P000", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P000", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P000", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P000", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P001", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P001", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P001", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P001", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P001", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P001", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P002", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P002", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P002", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P002", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P002", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P002", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P003", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P003", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P003", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P003", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P003", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P003", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P004", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P004", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P004", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P004", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P004", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P004", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P005", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P005", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P005", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P005", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P005", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P005", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P006", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P006", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P006", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P006", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P006", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P006", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P007", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P007", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P007", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P007", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P007", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P007", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P008", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P008", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P008", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P008", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P008", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P008", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P009", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P009", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P009", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P009", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P009", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P009", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P010", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P010", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P010", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P010", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P010", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P010", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P011", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P011", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P011", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P011", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P011", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P011", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P012", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P012", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P012", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P012", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P012", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P012", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P013", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P013", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P013", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P013", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P013", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P013", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P014", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P014", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P014", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P014", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P014", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P014", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P015", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P015", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P015", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P015", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P015", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P015", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P016", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P016", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P016", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P016", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P016", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P016", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P017", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P017", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P017", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P017", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P017", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P017", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P018", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P018", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P018", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P018", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P018", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P018", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P019", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P019", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P019", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P019", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P019", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P019", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P020", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P020", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P020", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P020", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P020", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P020", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P021", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P021", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P021", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P021", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P021", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P021", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P022", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P022", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P022", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P022", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P022", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P022", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P023", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P023", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P023", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P023", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P023", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P023", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P024", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P024", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P024", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P024", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P024", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P024", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P025", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P025", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P025", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P025", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P025", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P025", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P026", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P026", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P026", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P026", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P026", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P026", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P027", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P027", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P027", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P027", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P027", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P027", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P028", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P028", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P028", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P028", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P028", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P028", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P029", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P029", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P029", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P029", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P029", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P029", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P030", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P030", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P030", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P030", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P030", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P030", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P031", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P031", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P031", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P031", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P031", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P031", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P032", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P032", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P032", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P032", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P032", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P032", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P033", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P033", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P033", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P033", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P033", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P033", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P034", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P034", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P034", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P034", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P034", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P034", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P035", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P035", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P035", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P035", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P035", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P035", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P036", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P036", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P036", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P036", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P036", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P036", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P037", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P037", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P037", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P037", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P037", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P037", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P038", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P038", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P038", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P038", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P038", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P038", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P039", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P039", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P039", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P039", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P039", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P039", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P040", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P040", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P040", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P040", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P040", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P040", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P041", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P041", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P041", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P041", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P041", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P041", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P042", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P042", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P042", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P042", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P042", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P042", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P043", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P043", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P043", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P043", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P043", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P043", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P044", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P044", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P044", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P044", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P044", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P044", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P045", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P045", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P045", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P045", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P045", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P045", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P046", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P046", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P046", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P046", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P046", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P046", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P047", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P047", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P047", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P047", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P047", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P047", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P048", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P048", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P048", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P048", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P048", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P048", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P049", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P049", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P049", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P049", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P049", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P049", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P050", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P050", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P050", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P050", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P050", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P050", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P051", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P051", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P051", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P051", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P051", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P051", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P052", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P052", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P052", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P052", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P052", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P052", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P053", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P053", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P053", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P053", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P053", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P053", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P054", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P054", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P054", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P054", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P054", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P054", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P055", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P055", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P055", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P055", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P055", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P055", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P056", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P056", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P056", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P056", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P056", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P056", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P057", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P057", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P057", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P057", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P057", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P057", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P058", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P058", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P058", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P058", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P058", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P058", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P059", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P059", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P059", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P059", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P059", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P059", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P060", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P060", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P060", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P060", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P060", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P060", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P061", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P061", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P061", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P061", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P061", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P061", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P062", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P062", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P062", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P062", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P062", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P062", FloatM("1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol, "P063", FloatM("1.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Voh, "P063", FloatM("2.0V"), false, 1 }, { UTL_DeviceSetupTaskEnum::Iol, "P063", FloatM("1.3mA"), false, 1 }, { UTL_DeviceSetupTaskEnum::Ioh, "P063", FloatM("-1.3mA"), false, 1 },  { UTL_DeviceSetupTaskEnum::Rlv, "P063", FloatM("350Ohm"), false, 1 }, { UTL_DeviceSetupTaskEnum::Vref, "P063", FloatM("1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");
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
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(  "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM( "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM("-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM("350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(  "1.5V"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test1_ALL");

    // Subtest 3: Create Test2 data (Prep), Dump Test2 data (Dump), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM("1.2V")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM("2.2V")  , false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1, 1.2_V)); // New value from test2
    CHECK(CheckVoh(PG1, 2.2_V)); // New value from test2
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
    Breakpoint ("Test2_VIL_VIH");

    // Subtest 4: Create Test3 data (Prep), Dump Test3 data (Dump), Execute Test3 data (Execute), Verify HW by reading back
    InputTaskData dataTest3[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "P001"     , FloatM("1.4V")  , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "P002"     , FloatM("2.4V")  , false, 1 }
    };
    UTL_DeviceSetupStruct test3 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3, sizeof(dataTest3)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(    P001, 1.4_V));  // New value from test3
    CHECK(CheckVol(PG1-P001, 1.2_V));  // New value from test2
    CHECK(CheckVoh(    P002, 2.4_V));  // New value from test3
    CHECK(CheckVoh(PG1-P002, 2.2_V));  // New value from test2
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));     // Old value from test1
    CHECK(CheckVref(PG1, 1.5_V));      // Old value from test1
    Breakpoint ("Test3_P1VIL_P2VIH");

    // Subtest 5: Clear Test1, Test2 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test3, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_PARTIAL_TASKS_TEST

#if TEST_DEVICESETUP_LEVELS_NON_SCALAR_TEST
// DeviceSetupNonScalarTest: Some values different per pins, some values same across pins
TEST(DeviceSetupNonScalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 450;

    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        // taskEnum                                  , pins       , value            , rtv  , tc
        // ------------------------------------------, -----------, ---------------- , -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(   "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , FloatM(   "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , FloatM( "-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , FloatM(  "50Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , FloatM(   "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG2"      , FloatM(   "1.0V"), false, 1 }, 
        { UTL_DeviceSetupTaskEnum::Voh               , "PG2"      , FloatM(   "2.0V"), false, 1 }, 
        { UTL_DeviceSetupTaskEnum::Iol               , "PG2"      , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG2"      , FloatM( "-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG2"      , FloatM( "350Ohm"), false, 1 }, // Different value as PG1 
        { UTL_DeviceSetupTaskEnum::Vref              , "PG2"      , FloatM(   "1.6V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG3"      , FloatM(   "1.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG3"      , FloatM(   "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Iol               , "PG3"      , FloatM(  "1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG3"      , FloatM( "-1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG3"      , FloatM("3000Ohm"), false, 1 }, // Different value as PG1 
        { UTL_DeviceSetupTaskEnum::Vref              , "PG3"      , FloatM(   "1.7V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG4"      , FloatM(   "1.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG4"      , FloatM(   "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Iol               , "PG4"      , FloatM(  "1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG4"      , FloatM( "-1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG4"      , FloatM( "27KOhm"), false, 1 }, // Different value as PG1 
        { UTL_DeviceSetupTaskEnum::Vref              , "PG4"      , FloatM(   "1.8V"), false, 1 }, // Different value as PG1
        { UTL_DeviceSetupTaskEnum::Vol               , "PG5"      , FloatM(   "1.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Voh               , "PG5"      , FloatM(   "2.0V"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Iol               , "PG5"      , FloatM(  "1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG5"      , FloatM( "-1.3mA"), false, 1 }, // Same      value as PG1
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM("252KOhm"), false, 1 }, // Different value as PG1 
        { UTL_DeviceSetupTaskEnum::Vref              , "PG5"      , FloatM(   "1.9V"), false, 1 }, // Different value as PG1 
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(PG1+PG2+PG3+PG4+PG5, 1.0_V));
    CHECK(CheckVoh(PG1+PG2+PG3+PG4+PG5, 2.0_V));
    CHECK(CheckIol(PG1+PG2+PG3+PG4+PG5, 1.3_mA));
    CHECK(CheckIoh(PG1+PG2+PG3+PG4+PG5, -1.3_mA));
    CHECK(CheckRlv(PG1                , 50_Ohm));
    CHECK(CheckRlv(    PG2            , 350_Ohm));
    CHECK(CheckRlv(        PG3        , 3000_Ohm));
    CHECK(CheckRlv(            PG4    , 27_KOhm));
    CHECK(CheckRlv(                PG5, 252_KOhm));
    CHECK(CheckVref(PG1                , 1.5_V));
    CHECK(CheckVref(    PG2            , 1.6_V));
    CHECK(CheckVref(        PG3        , 1.7_V));
    CHECK(CheckVref(            PG4    , 1.8_V));
    CHECK(CheckVref(                PG5, 1.9_V));
    Breakpoint ("Test1_ALL");

    // Subtest 2: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    // Subtest 3: Create Test2 data for Non-Scalar updating cache.
    FloatM VolValue("0.0V");
    VolValue[SITE_1] = 0.01;

    FloatM VohValue("3.0V");
    VohValue[SITE_1] = 2.99;

    FloatM IolValue("1.4mA");
    IolValue[SITE_1] = .00012;

    FloatM IohValue("-1.4mA");
    IohValue[SITE_1] = -.00012;

    FloatM RlvValue("350Ohm");
    RlvValue[SITE_1] = (3000);

    FloatM VrefValue("1.5V");
    VrefValue[SITE_1] = 1.49;

    InputTaskData dataTest2[] = {
        // taskEnum                                  , pins       , value           , rtv  , tc
        // ------------------------------------------, -----------, ----------------, -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , VolValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG1"      , VohValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG1"      , IolValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG1"      , IohValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG1"      , RlvValue        , false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG1"      , VrefValue       , false, 1 },
    };

    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

    CHECK(CheckVol(PG1,  VolValue));
    CHECK(CheckVoh(PG1,  VohValue));
    CHECK(CheckIol(PG1,  IolValue));
    CHECK(CheckIoh(PG1,  IohValue));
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
        // taskEnum                                  , pins       , value           ,  rtv  , tc
        // ------------------------------------------, -----------, ----------------,  -----, ---
        { UTL_DeviceSetupTaskEnum::Vol               , "AllPG"    , FloatM(  "1.0V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "AllPG"    , FloatM(  "2.0V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "AllPG"    , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "AllPG"    , FloatM( "-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "AllPG"    , FloatM( "350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "AllPG"    , FloatM(   "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(   "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG2"      , FloatM(   "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "PG3"      , FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG4"      , FloatM( "-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM( "350Ohm"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vref              , "PG6"      , FloatM(   "1.5V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Vol               , "PG7+PG8"  , FloatM(   "1.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Voh               , "PG7+PG8"  , FloatM(   "2.0V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Iol               , "P001+P002", FloatM(  "1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::Ioh               , "P063+P000", FloatM( "-1.3mA"), false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);   
    CHECK(CheckVol(PG1, 1.0_V));
    CHECK(CheckVoh(PG1, 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckRlv(PG1, 350_Ohm));
    CHECK(CheckVref(PG1, 1.5_V));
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
        { UTL_DeviceSetupTaskEnum::Vol               , "AllPG"    , FloatM(  "1.0V"), true , 1 },  // [ 0] RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Voh               , "AllPG"    , FloatM(  "2.0V"), true , 1 },  // [ 1] RunTimeVariant (RTV) cell
        { UTL_DeviceSetupTaskEnum::Iol               , "AllPG"    , FloatM( "1.3mA"), false, 1 },  // [ 2]
        { UTL_DeviceSetupTaskEnum::Ioh               , "AllPG"    , FloatM("-1.3mA"), false, 1 },  // [ 3]
        { UTL_DeviceSetupTaskEnum::Rlv               , "AllPG"    , FloatM("350Ohm"), false, 1 },  // [ 4]
        { UTL_DeviceSetupTaskEnum::Vref              , "AllPG"    , FloatM(  "1.5V"), false, 1 },  // [ 5]
        { UTL_DeviceSetupTaskEnum::Vol               , "PG1"      , FloatM(  "1.0V"), false, 1 },  // [ 6] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Voh               , "PG2"      , FloatM(  "2.0V"), false, 1 },  // [ 7] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Iol               , "PG3"      , FloatM( "1.3mA"), false, 1 },  // [ 8]
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG4"      , FloatM("-1.3mA"), false, 1 },  // [ 9]
        { UTL_DeviceSetupTaskEnum::Rlv               , "PG5"      , FloatM("350Ohm"), false, 1 },  // [10]
        { UTL_DeviceSetupTaskEnum::Vref              , "PG6"      , FloatM(  "1.6V"), false, 1 },  // [11]
        { UTL_DeviceSetupTaskEnum::Vol               , "P016+P017", FloatM(  "1.0V"), false, 1 },  // [12] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Voh               , "P063+P018", FloatM(  "2.0V"), false, 1 },  // [13] Non-RTV overwrite (Problem, since Non-RTV overwrite comes after RTV)
        { UTL_DeviceSetupTaskEnum::Iol               , "PG7+PG8"  , FloatM( "1.3mA"), false, 1 },  // [14]
        { UTL_DeviceSetupTaskEnum::Ioh               , "PG7+PG8"  , FloatM("-1.3mA"), false, 1 },  // [15]
        { UTL_DeviceSetupTaskEnum::Vref              , "P019+P020", FloatM(  "1.7V"), false, 1 }   // [16]
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(AllPG-(PG1)-(P016+P017), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG2)-(P063+P018), 2.0_V));
    CHECK(CheckIol(PG1, 1.3_mA));
    CHECK(CheckIoh(PG1, -1.3_mA));
    CHECK(CheckVol(      (PG1)            , 1.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVoh(      (PG2)            , 2.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVol(            (P016+P017), 1.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckVoh(            (P063+P018), 2.0_V));  // Passes as long as RTV values are same as original const value
    CHECK(CheckRlv(AllPG, 350_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P019+P020), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V)); // Overwrite for PG6      , by index [11]
    CHECK(CheckVref(            (P019+P020), 1.7_V)); // Overwrite for P003+P004, by index [16]
    Breakpoint ("Test1_RTV1");

    // Subtest 2: Update RTV values of both BasicVar (VOL, VOH). No updates needed to task/global transaction count
    test1.Tasks[ 0].Value = FloatM("0.9V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[ 1].Value = FloatM("2.1V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(AllPG-(PG1)-(P016+P017), 0.9_V));  // Note: New RTV value (0.9_V) (for AllPG, except PG3 and P001+P002 as they retain newer Non-RTV vlaue)
    CHECK(CheckVoh(AllPG-(PG2)-(P063+P018), 2.1_V));  // Note: New RTV value (2.1_V) (for AllPG, except PG4 and P063+P000 as they retain newer Non-RTV vlaue)
    CHECK(CheckVol(      (PG1)            , 1.0_V));  // Note: Non-RTV value (1.0_V) survives as its overwrites by an earlier RTV new value (0.9_V)
    CHECK(CheckVoh(      (PG2)            , 2.0_V));  // Note: Non-RTV value (2.0_V) survives as its overwrites by an earlier RTV new value (2.1_V)
    CHECK(CheckVol(            (P016+P017), 1.0_V));  // Note: Non-RTV value (1.0_V) survives as its overwrites by an earlier RTV new value (0.9_V)
    CHECK(CheckVoh(            (P063+P018), 2.0_V));  // Note: Non-RTV value (1.0_V) survives as its overwrites by an earlier RTV new value (0.9_V)
    CHECK(CheckRlv(AllPG, 350_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P019+P020), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V)); // Overwrite for PG6      , by index [11]
    CHECK(CheckVref(            (P019+P020), 1.7_V)); // Overwrite for P003+P004, by index [16]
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
        { UTL_DeviceSetupTaskEnum::Vol , "AllPG"    , FloatM(  "1.0V"), false, 1 },  // [ 0]
        { UTL_DeviceSetupTaskEnum::Voh , "AllPG"    , FloatM(  "2.0V"), false, 1 },  // [ 1]
        { UTL_DeviceSetupTaskEnum::Iol , "AllPG"    , FloatM( "1.3mA"), false, 1 },  // [ 2]
        { UTL_DeviceSetupTaskEnum::Ioh , "AllPG"    , FloatM("-1.3mA"), false, 1 },  // [ 3]
        { UTL_DeviceSetupTaskEnum::Rlv , "AllPG"    , FloatM("350Ohm"), false, 1 },  // [ 4]
        { UTL_DeviceSetupTaskEnum::Vref, "AllPG"    , FloatM(  "1.5V"), false, 1 },  // [ 5]
        { UTL_DeviceSetupTaskEnum::Vol , "PG1"      , FloatM(  "1.1V"), false, 1 },  // [ 6] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Voh , "PG2"      , FloatM(  "1.9V"), false, 1 },  // [ 7] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Iol , "PG3"      , FloatM( "1.3mA"), false, 1 },  // [ 8]
        { UTL_DeviceSetupTaskEnum::Ioh , "PG4"      , FloatM("-1.3mA"), false, 1 },  // [ 9]
        { UTL_DeviceSetupTaskEnum::Rlv , "PG5"      , FloatM("350Ohm"), false, 1 },  // [10]
        { UTL_DeviceSetupTaskEnum::Vref, "PG6"      , FloatM(  "1.6V"), true , 1 },  // [11] RunTimeVariant (RTV) cell overwrite (RTV overwrite comes after Non-RTV)
        { UTL_DeviceSetupTaskEnum::Vol , "P016+P017", FloatM(  "1.2V"), false, 1 },  // [12] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Voh , "P063+P018", FloatM(  "1.8V"), false, 1 },  // [13] Non-RTV overwrite
        { UTL_DeviceSetupTaskEnum::Iol , "PG7+PG8"  , FloatM( "1.3mA"), false, 1 },  // [14]
        { UTL_DeviceSetupTaskEnum::Ioh , "PG7+PG8"  , FloatM("-1.3mA"), false, 1 },  // [15]
        { UTL_DeviceSetupTaskEnum::Vref, "P019+P020", FloatM(  "1.7V"), true , 1 }   // [16] RunTimeVariant (RTV) cell overwrite (RTV overwrite comes after Non-RTV)
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(AllPG-(PG1)-(P016+P017), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG2)-(P063+P018), 2.0_V));
    CHECK(CheckIol(AllPG, 1.3_mA));
    CHECK(CheckIoh(AllPG, -1.3_mA));
    CHECK(CheckVol(      (PG1)            , 1.1_V));
    CHECK(CheckVoh(      (PG2)            , 1.9_V));
    CHECK(CheckVol(            (P016+P017), 1.2_V));
    CHECK(CheckVoh(            (P063+P018), 1.8_V));
    CHECK(CheckRlv(AllPG, 350_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P019+P020), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.6_V));
    CHECK(CheckVref(            (P019+P020), 1.7_V));
    Breakpoint ("Test1_RTV1");

    // Subtest 2: Update RTV values of both BasicVar (VREF). No updates needed to task/global transaction count
    test1.Tasks[11].Value = FloatM("1.4V");   // Updates to BasicVar without TransactionCount update
    test1.Tasks[16].Value = FloatM("1.3V");   // Updates to BasicVar without TransactionCount update
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckVol(AllPG-(PG1)-(P016+P017), 1.0_V));
    CHECK(CheckVoh(AllPG-(PG2)-(P063+P018), 2.0_V));
    CHECK(CheckVol(      (PG1)            , 1.1_V));
    CHECK(CheckVoh(      (PG2)            , 1.9_V));
    CHECK(CheckVol(            (P016+P017), 1.2_V));
    CHECK(CheckVoh(            (P063+P018), 1.8_V));
    CHECK(CheckRlv(AllPG, 350_Ohm));
    CHECK(CheckVref(AllPG-(PG6)-(P019+P020), 1.5_V));
    CHECK(CheckVref(      (PG6)            , 1.4_V)); // Overwrite by RTV at index [11]
    CHECK(CheckVref(            (P019+P020), 1.3_V)); // Overwrite vy RTV at index [16]
    Breakpoint ("Test1_RTV2"); 

    // Subtest 3: Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif // TEST_DEVICESETUP_LEVELS_NONRTV_REWRITE_BY_RTV_TEST

// ---------------------------------------------------------------------------

// DeviceSetupPinModeTest: Validate PinMode (DriveMode/CompareMode/LoadMode) be set correctly with all valid mode.
#if TEST_DEVICESETUP_PINMODE
TEST(DeviceSetupPinModeTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 650;

    subTestHeader("Testing DeviceSetup with DriveMode Pattern.");
    InputTaskData dataTest0[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",            DSDriveModeM(DS_DriveMode::Pattern), false, 1 },
    };
    UTL_DeviceSetupStruct test0 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest0, sizeof(dataTest0)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test0, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test0, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test0, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));

    // Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test0, UTL_DeviceSetupTaskAction::CLEAR);

    subTestHeader("Testing DeviceSetup with different Pins/PinMode task.");
    // Subtest 1: Create Test1 data (Prep).
    InputTaskData dataTest1[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",            DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",    DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",       DSCompareModeM(DS_CompareMode::Mask), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",              DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",            DSLoadModeM(DS_LoadMode::Rload), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG3",           DSLoadModeM(DS_LoadMode::Active), false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode  (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckCmpMode  (PG2, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (PG1, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    CHECK(CheckLoadMode (PG2, DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    CHECK(CheckLoadMode (PG3, DS_LoadMode::Active     , DIGITAL_LD_MODE_ACTIVE_LOAD));

    // Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    // ---------------------------------------------------------------------------

    subTestHeader("Testing DeviceSetup using same pins, but with different PinMode task.");
    InputTaskData dataTest21[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1",            DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",    DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",              DSLoadModeM(DS_LoadMode::Off), false, 1 },
    };
    UTL_DeviceSetupStruct test21 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest21, sizeof(dataTest21)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test21, UTL_DeviceSetupTaskAction::PREP);

    InputTaskData dataTest22[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",       DSCompareModeM(DS_CompareMode::Mask), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",            DSLoadModeM(DS_LoadMode::Rload), false, 1 },
    };
    UTL_DeviceSetupStruct test22 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest22, sizeof(dataTest22)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test22, UTL_DeviceSetupTaskAction::PREP);

    InputTaskData dataTest23[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",           DSLoadModeM(DS_LoadMode::Active), false, 1 },
    };
    UTL_DeviceSetupStruct test23 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest23, sizeof(dataTest23)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test23, UTL_DeviceSetupTaskAction::PREP);

    UTLGenerateDigitalDeviceSetupEvent(PG1, test21, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode  (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (PG1, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test22, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));    // no change as test22 does not change it
    CHECK(CheckCmpMode  (PG1, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (PG1, DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test23, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));    // no change as test23 does not change it
    CHECK(CheckCmpMode  (PG1, DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));   // no change as test23 does not change it
    CHECK(CheckLoadMode (PG1, DS_LoadMode::Active     , DIGITAL_LD_MODE_ACTIVE_LOAD));

    // Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test21, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test22, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test23, UTL_DeviceSetupTaskAction::CLEAR);

    // ---------------------------------------------------------------------------

    subTestHeader("Testing multiple DeviceSetup using subset pins, along with different PinMode task.");

    InputTaskData dataTest31[] = {
        //                            taskEnum,          pins,                                      value,   rtv, tc
        //  ----------------------------------, -------------, ------------------------------------------, -----, --
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG1+PG2+PG3",            DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1+PG2+PG3",    DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1+PG2+PG3",              DSLoadModeM(DS_LoadMode::Off), false, 1 },
    };
    UTL_DeviceSetupStruct test31 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest31, sizeof(dataTest31)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test31, UTL_DeviceSetupTaskAction::PREP);

    InputTaskData dataTest32[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",       DSCompareModeM(DS_CompareMode::Mask), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",            DSLoadModeM(DS_LoadMode::Rload), false, 1 },
    };
    UTL_DeviceSetupStruct test32 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest32, sizeof(dataTest32)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test32, UTL_DeviceSetupTaskAction::PREP);

    InputTaskData dataTest33[] = {
        //                            taskEnum,  pins,                                      value,   rtv, tc
        //  ----------------------------------, -----, ------------------------------------------, -----, --
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG3",           DSLoadModeM(DS_LoadMode::Active), false, 1 },
    };
    UTL_DeviceSetupStruct test33 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest33, sizeof(dataTest33)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test33, UTL_DeviceSetupTaskAction::PREP);

    UTLGenerateDigitalDeviceSetupEvent(PG1, test31, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1+PG2+PG3, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));
    CHECK(CheckCmpMode  (PG1+PG2+PG3, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (PG1+PG2+PG3, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test32, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1+PG2+PG3, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));      // no change from previous state
    CHECK(CheckCmpMode  (    PG2    , DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckCmpMode  (PG1    +PG3, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));  // no change from previous state
    CHECK(CheckLoadMode (    PG2    , DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    CHECK(CheckLoadMode (PG1    +PG3, DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));       // no change from previous state
    UTLGenerateDigitalDeviceSetupEvent(PG1, test33, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveMode(PG1+PG2+PG3, DS_DriveMode::Off       , DIGITAL_DRV_MODE_OFF));      // no change from previous state
    CHECK(CheckCmpMode  (    PG2    , DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));     // no change from previous state
    CHECK(CheckCmpMode  (PG1    +PG3, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));  // no change from previous state
    CHECK(CheckLoadMode (PG1        , DS_LoadMode::Off        , DIGITAL_LD_MODE_OFF));       // no change from previous state
    CHECK(CheckLoadMode (    PG2    , DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));     // no change from previous state
    CHECK(CheckLoadMode (        PG3, DS_LoadMode::Active     , DIGITAL_LD_MODE_ACTIVE_LOAD));

    // Clear Test data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test31, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test32, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test33, UTL_DeviceSetupTaskAction::CLEAR);

}
#endif //TEST_DEVICESETUP_PINMODE

// ---------------------------------------------------------------------------

// DeviceSetupPinStateTest: Validate DriveState.
#if TEST_DEVICESETUP_PINSTATE
TEST(DeviceSetupPinStateTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    UniqueId = 700;

    // Subtest 1: Only DriveState Off is supported for PD3x.
    InputTaskData dataTest1[] = {
        //                           taskEnum,   pins,                                value,   rtv, tc
        // ----------------------------------, ------, ------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::DriveState,  "PG1",    DSDriveStateM(DS_DriveState::Off), false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckDriveState(PG1, DS_DriveState::Off    , DIGITAL_DRV_STATE_OFF));

    // Clear Test1 data
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif //TEST_DEVICESETUP_PINSTATE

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
        //                            taskEnum,   pins,                                             value,   rtv, tc
        //     -------------------------------, ------, -------------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode,  "PG1",           DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode,  "PG1",                  DSLoadModeM(DS_LoadMode::Active), false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);

    // Subtest 2: Create Test2 data (Prep), Execute Test2 data (Execute), Verify HW by reading back
    InputTaskData dataTest2[] = {
        //                            taskEnum,  pins,                                              value,   rtv, tc
        //     -------------------------------, -----, --------------------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",               DSCompareModeM(DS_CompareMode::Mask), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",                    DSLoadModeM(DS_LoadMode::Rload), false, 1 },
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Rload   , DIGITAL_LD_MODE_RLOAD));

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
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::Active     , DIGITAL_LD_MODE_ACTIVE_LOAD));
        Breakpoint ("Test1_S2");

        // 3.2 switch to other sites to make sure they are NOT updated (site1, site3 still have test2 data)
        Sites s1s3;
        s1s3 += SITE_1;
        s1s3 += SITE_3;
        RunTime.SetActiveSites(s1s3);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask , DIGITAL_CMP_MODE_MASK));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::Rload   , DIGITAL_LD_MODE_RLOAD));
        Breakpoint ("Test2_S1S3");

        // 3.3: restore back Test1 context across original sites (all sites now have test1 data)
        RunTime.SetActiveSites(SavedSites);
        CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
        CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
        UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
        CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
        CHECK(CheckLoadMode  (PG1, DS_LoadMode::Active     , DIGITAL_LD_MODE_ACTIVE_LOAD));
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
        //                            taskEnum,  pins,                                    value,   rtv, tc
        // -----------------------------------, -----, ----------------------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG1",  DSCompareModeM(DS_CompareMode::Pattern),  true, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG1",          DSLoadModeM(DS_LoadMode::Rload),  true, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",          DSLoadModeM(DS_LoadMode::Rload), false, 1 },
    };

    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::DUMP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    Breakpoint ("Test1_ALL");

    test1.Tasks[0].Value = DSCompareModeM(DS_CompareMode::Mask);// Updates to BasicVar without TransactionCount update
    test1.Tasks[1].Value = DSLoadModeM(DS_LoadMode::Active);// Updates to BasicVar without TransactionCount update

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask   , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode  (PG1, DS_LoadMode::Active    , DIGITAL_LD_MODE_ACTIVE_LOAD));
    CHECK(CheckCmpMode   (PG2, DS_CompareMode::Pattern, DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode  (PG2, DS_LoadMode::Rload     , DIGITAL_LD_MODE_RLOAD));
    Breakpoint ("Test1_RTV1");

    // test Non-Scalar rtv value
    DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
    CompareModeValue[SITE_1] = DS_CompareMode::Pattern;
    test1.Tasks[0].Value = CompareModeValue;

    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);
    Breakpoint ("Test1_RTV2");
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::CLEAR);

    subTestHeader("Create Test2 data for validating Non-Scalar RTV value");
    {
        if ((ActiveSites.IsSiteEnabled(SITE_1) == true) && (ActiveSites.IsSiteEnabled(SITE_2) == true) && (ActiveSites.IsSiteEnabled(SITE_3) == true)) {
            DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
            CompareModeValue[SITE_1] = DS_CompareMode::Pattern;

            DSLoadModeM LoadModeValue(DS_LoadMode::Off);
            LoadModeValue[SITE_1] = DS_LoadMode::Rload;

            InputTaskData dataTest2[] = {
                //                              taskEnum,  pins,            value,   rtv, tc
                //  ------------------------------------, -----, ----------------, -----, --
                {   UTL_DeviceSetupTaskEnum::CompareMode, "PG1", CompareModeValue,  true, 1 },
                {      UTL_DeviceSetupTaskEnum::LoadMode, "PG1",    LoadModeValue,  true, 1 },
            };
            UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));
            UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::PREP);
            UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::EXECUTE);

            Sites SavedSites = ActiveSites;
            RunTime.SetActiveSites(SITE_1);
            CHECK(CheckCmpMode   (PG1, DS_CompareMode::Pattern, DIGITAL_CMP_MODE_PATTERN));
            CHECK(CheckLoadMode  (PG1, DS_LoadMode::Rload, DIGITAL_LD_MODE_RLOAD));

            RunTime.SetActiveSites(SavedSites - SITE_1);
            CHECK(CheckCmpMode   (PG1, DS_CompareMode::Mask, DIGITAL_CMP_MODE_MASK));
            CHECK(CheckLoadMode  (PG1,     DS_LoadMode::Off,   DIGITAL_LD_MODE_OFF));

            RunTime.SetActiveSites(SavedSites);
            // Clear Test data
            UTLGenerateDigitalDeviceSetupEvent(PG1, test2, UTL_DeviceSetupTaskAction::CLEAR);
        }
    }
}
#endif // TEST_DEVICESETUP_PINMODESTATE_RTV

// ---------------------------------------------------------------------------

// DeviceSetupPinModeStateDuplicateTaskTest: Cover the handling of same values but different task/pins.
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
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG1",        DSDriveStateM(DS_DriveState::Off), false, 1 },
        {   UTL_DeviceSetupTaskEnum::DriveMode, "PG2",          DSDriveModeM(DS_DriveMode::Off), false, 1 },
        { UTL_DeviceSetupTaskEnum::CompareMode, "PG2",  DSCompareModeM(DS_CompareMode::Pattern), false, 1 },
        {    UTL_DeviceSetupTaskEnum::LoadMode, "PG2",            DSLoadModeM(DS_LoadMode::Off), false, 1 },
        {  UTL_DeviceSetupTaskEnum::DriveState, "PG2",        DSDriveStateM(DS_DriveState::Off), false, 1 }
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

    subTestHeader("Testing DeviceSetup with non-scalar testing.");

    if ((ActiveSites.IsSiteEnabled(SITE_1) == true) && (ActiveSites.IsSiteEnabled(SITE_2) == true) && (ActiveSites.IsSiteEnabled(SITE_3) == true)) {
        Sites SavedSites = ActiveSites;

    // Test: Create Non-Scalar value.
    DSCompareModeM CompareModeValue(DS_CompareMode::Mask);
    DSLoadModeM LoadModeValue(DS_LoadMode::Rload);
    CompareModeValue[SITE_1] = DS_CompareMode::Pattern;
    LoadModeValue[SITE_1] = DS_LoadMode::Active;

    InputTaskData dataTest1[] = {
        //                              taskEnum,  pins,            value,   rtv, tc
        //  ------------------------------------, -----, ----------------, -----, --
        {   UTL_DeviceSetupTaskEnum::CompareMode, "PG1", CompareModeValue, false, 1 },
        {      UTL_DeviceSetupTaskEnum::LoadMode, "PG1",    LoadModeValue, false, 1 },
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(++UniqueId, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateDigitalDeviceSetupEvent(PG1, test1, UTL_DeviceSetupTaskAction::EXECUTE);

    RunTime.SetActiveSites(SITE_1);
    CHECK(ActiveSites.IsSiteEnabled(SITE_1) == true);
    CHECK(ActiveSites.IsSiteEnabled(SITE_2) == false);
    CHECK(ActiveSites.IsSiteEnabled(SITE_3) == false);
    CHECK(CheckCmpMode  (    PG1    , DS_CompareMode::Pattern    , DIGITAL_CMP_MODE_PATTERN));
    CHECK(CheckLoadMode (    PG1    , DS_LoadMode::Active        , DIGITAL_LD_MODE_ACTIVE_LOAD));
    RunTime.SetActiveSites(SITE_2+SITE_3);
    CHECK(ActiveSites.IsSiteEnabled(SITE_1) == false);
    CHECK(ActiveSites.IsSiteEnabled(SITE_2) == true);
    CHECK(ActiveSites.IsSiteEnabled(SITE_3) == true);
    CHECK(CheckCmpMode  (    PG1    , DS_CompareMode::Mask    , DIGITAL_CMP_MODE_MASK));
    CHECK(CheckLoadMode (    PG1    , DS_LoadMode::Rload      , DIGITAL_LD_MODE_RLOAD));
    RunTime.SetActiveSites(SavedSites);

    // Clear Test data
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
            //                                 taskEnum, pins,              value,   rtv, tc
            // ----------------------------------------, ----, ------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS("PatKap"), false, 1 },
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
            //                                 taskEnum,  pins,        value,   rtv, tc
            // ----------------------------------------, -----, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,    "",  StringS(""), false, 1 },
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
            //                               taskEnum,  pins,            value,   rtv, tc
            // --------------------------------------, -----, ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat0"), false, 1 },
            { UTL_DeviceSetupTaskEnum::ExecutePattern,    "",  StringS("Pat1"), false, 1 },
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
            //                                 taskEnum, pins,              value,   rtv, tc
            // ----------------------------------------, ----, ------------------, -----, --
            { UTL_DeviceSetupTaskEnum::KeepAlivePattern,   "",  StringS("PatKap"), false, 1 },
            { UTL_DeviceSetupTaskEnum::ExecutePattern,     "",    StringS("Pat0"), false, 1 },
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








