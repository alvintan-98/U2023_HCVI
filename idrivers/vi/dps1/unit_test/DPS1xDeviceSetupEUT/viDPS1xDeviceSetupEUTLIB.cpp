//-----------------------------------------------------------------------------
// VI viDPS1xDeviceSetupEUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLViSupport.h>
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include <limits>
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/UnitTestDebug.h"

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_DPS1::SEG1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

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

//-----------------------------------------------------------------------------
// constant values
//-----------------------------------------------------------------------------
const unsigned MAX_RESOURCES_PER_BOARD_DPS1(16);
const unsigned GANGED_CHANNELS_MAX(8);
const double PI(4.0 * atan(1.0));
const double DPS1_DOUBLE_LSB(1e-12); // tolerance for double value (16 digits)
const double DPS1_CLAMPI_SINK_MIN(-0.6); // -100mA (+ -500mA if FV < FSense)
const double DPS16_CLAMPI_SINK_MIN(-0.1);
const double DPS1_CLAMPI_SINK_MAX(0.0);
const double DPS1_CLAMPI_SINK_DEF(DPS1_CLAMPI_SINK_MIN);
const double DPS16_CLAMPI_SINK_DEF(DPS16_CLAMPI_SINK_MIN);
const double DPS1_CLAMPI_SRC_MIN(0.0); // sw min
const double DPS1_CLAMPI_SRC_DEF(10.0e-3);  // 10mA
const double DPS1_CLAMPI_SRC_MAX_USER(8.0);
const double DPS16_CLAMPI_SRC_MAX_USER(2.0);
const double DPS1_CONFIGI_MAX(DPS1_CLAMPI_SRC_MAX_USER * GANGED_CHANNELS_MAX);
const double DPS16_CONFIGI_MAX(DPS16_CLAMPI_SRC_MAX_USER * GANGED_CHANNELS_MAX);
const double DPS1_CLAMPV_DEF(0.0); // No VClamps but support needed by pintype (as noop)
const double DPS1_FORCEV_MIN(0.0);
const double DPS1_FORCEV_MAX_LI(6.0); // low current mode
const double DPS1_FORCEV_MAX_HI(1.5); // high current mode
const double DPS1_FORCEV_MAX(DPS1_FORCEV_MAX_LI); // validate against LI only
const double DPS1_FORCEV_DEF(DPS1_FORCEV_MIN);
const double DPS1_MEASURE_VRANGE_MIN(0.0);
const double DPS1_MEASURE_VRANGE_4V(4.0);
const double DPS1_MEASURE_VRANGE_MAX(8.0);
const double DPS1_MEASURE_VRANGE_DEF(DPS1_MEASURE_VRANGE_MAX);
const double DPS1_MEASURE_IRANGE_MIN(0.0);
const double DPS1_MEASURE_IRANGE_MAX(8.0);
const double DPS16_MEASURE_IRANGE_MAX(2.0);
const double DPS1_MEASURE_IRANGE_DEF(DPS16_MEASURE_IRANGE_MAX);
const unsigned DPS1_MEASURE_AVGCOUNT_MIN(1);
const unsigned DPS1_MEASURE_AVGCOUNT_MAX(256);
const unsigned DPS1_MEASURE_SAMPLES_MIN(1);
const unsigned DPS1_MEASURE_SAMPLES_MAX(4096);
const double DPS1_WAIT_ADC_READY_TIME(4.0e-6); // Amount of time firmware requires to rearm after the start of the last reading
const double DPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6); // OK hardcode because it's multiple of LSB
const double DPS16_MEASURE_SAMPLE_PERIOD_MIN(10.0e-6); // OK hardcode because it's multiple of LSB
const double DPS1_MEASURE_SAMPLE_PERIOD_MAX(2.047e-3); // OK hardcode because it's multiple of LSB
const double DPS16_MEASURE_SAMPLE_PERIOD_MAX(0.1e-3); // OK hardcode because it's multiple of LSB
const double DPS1_MEASURE_SAMPLE_PERIOD_DEF(DPS1_MEASURE_SAMPLE_PERIOD_MIN);
const double DPS16_MEASURE_SAMPLE_PERIOD_DEF(DPS16_MEASURE_SAMPLE_PERIOD_MIN);
const double DPS1_MEASURE_TRIGGER_DELAY_MIN(0.0);
const double DPS1_MEASURE_TRIGGER_DELAY_MAX(0.0);
const double DPS1_FILTER_CAP(390.0e-12);
const double DPS1_ADC_NYQUIST_FREQ(250.0e3);  // any requested filter freq above this is effectively a bypass condition
const double DPS1_BYPASS_FILTER_Fco(1.0/(2.0 * PI * 1.03e3 * DPS1_FILTER_CAP));  // R=1.03K =(1.3K // 6.19K // 24.9K)
const double DPS1_FAST_FILTER_Fco(1.0/(2.0 * PI * 1.24e3 * DPS1_FILTER_CAP));    // R=1.24K =(1.3K // 24.9K)
const double DPS1_MED_FILTER_Fco(1.0/(2.0 * PI * 4.97e3 * DPS1_FILTER_CAP));     // R=4.97K =(6.19K // 24.9K)
const double DPS1_SLOW_FILTER_Fco(1.0/(2.0 * PI * 24.9e3 * DPS1_FILTER_CAP));    // R=(24.9K)
const double DPS1_MEASURE_FILTER_FREQ_TOLERANCE(1.0e-10);
const double DPS1_MEASURE_FILTER_FREQ_MIN(0.0);  // The minimum valid filter frequency value that the user can request
const double DPS1_MEASURE_FILTER_FREQ_MAX(DBL_MAX);  // The maximum valid filter frequency value that the user can request
const double DPS1_MEASURE_MAX_BANDWIDTH(DPS1_ADC_NYQUIST_FREQ);
const double DPS1_MEASURE_FILTER_FREQ_DEF(DPS1_BYPASS_FILTER_Fco);  // The default filter frequency value (ref. VI.Initialize)

const double HH_VCLOAD_MIN(0.0);
const double DPS1_VCLOAD_MAX(100.0e-6);
const double DPS16_VCLOAD_MAX(10.0e-6);
const double HH_VCLOAD_DEF(HH_VCLOAD_MIN);

const double DPS1_TIMEOUT_MIN(0.0);
const double DPS1_TIMEOUT_MAX(120.0); // no max, comply with all other idrivers
const double DPS1_TIMEOUT_DEF(1.0); // default 1s in UTL

const double DPS1_KELVIN_ALARM_THRESHOLD_MIN(0.0);
const double DPS1_KELVIN_ALARM_THRESHOLD_MAX(0.288);
const double DPS1_KELVIN_ALARM_THRESHOLD_DEF(DPS1_KELVIN_ALARM_THRESHOLD_MAX);

#ifdef DPS1_USE_XDB_POWER_FACTORS
const double DPS1_DAC_V_REF_6V_LSB  (LTXC::PHX_DPS1::SEG1::HHOG::DAC_V_REF_VAL_LSB);
const double DPS1_DAC_I_REF_LSB     (LTXC::PHX_DPS1::SEG1::HHOG::DAC_I_REF_VAL_LSB);  // This is also applicable to DAC_I_ADJ
const double DPS1_VOH_VAL_LSB       (LTXC::PHX_DPS1::SEG1::HHOG::VOH_VAL_LSB);
const double DPS1_PRES_8A_VAL_LSB   (LTXC::PHX_DPS1::SEG1::HHOG::PRES_8A_VAL_LSB);
const double DPS1_PRES_2A_VAL_LSB   (LTXC::PHX_DPS1::SEG1::HHOG::PRES_2A_VAL_LSB);
const double DPS1_PRES_LT2A_VAL_LSB (LTXC::PHX_DPS1::SEG1::HHOG::PRES_LT2A_VAL_LSB);
const unsigned DPS1_DAC_I_ADJ_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::DAC_I_ADJ_VAL_RESET);
const unsigned DPS1_VOH_VAL_RESET        (LTXC::PHX_DPS1::SEG1::HHOG::VOH_VAL_RESET);
const unsigned DPS1_PRES_8A_VAL_RESET    (LTXC::PHX_DPS1::SEG1::HHOG::PRES_8A_VAL_RESET);
const unsigned DPS1_PRES_2A_VAL_RESET    (LTXC::PHX_DPS1::SEG1::HHOG::PRES_2A_VAL_RESET);
const unsigned DPS1_PRES_LT2A_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::PRES_LT2A_VAL_RESET);
const unsigned DPS1_PWR_LIMIT_VAL_RESET  (LTXC::PHX_DPS1::SEG1::HHOG::PWR_LIMIT_PWR_LIMIT_RESET);
#else
const double DPS1_DAC_V_REF_6V_LSB  (93.0e-6);
const double DPS1_DAC_I_REF_LSB     (122.0722e-6);  // This is also applicable to DAC_I_ADJ
const double DPS1_VOH_VAL_LSB       (DPS1_DAC_V_REF_6V_LSB);
const double DPS1_PRES_8A_VAL_LSB   (DPS1_DAC_V_REF_6V_LSB);
const double DPS1_PRES_2A_VAL_LSB   (DPS1_DAC_V_REF_6V_LSB);
const double DPS1_PRES_LT2A_VAL_LSB (DPS1_DAC_V_REF_6V_LSB);
const unsigned DPS1_DAC_I_ADJ_VAL_RESET  (0x05C3);
const unsigned DPS1_VOH_VAL_RESET        (0x1F81);
const unsigned DPS1_PRES_8A_VAL_RESET    (0x0143);
const unsigned DPS1_PRES_2A_VAL_RESET    (0x0576);
const unsigned DPS1_PRES_LT2A_VAL_RESET  (0x2FE2);
const unsigned DPS1_PWR_LIMIT_VAL_RESET  (0x39828DFC);
#endif
const double DPS1_DAC_V_REF_1P5V_LSB(DPS1_DAC_V_REF_6V_LSB / 4.0);
const double DPS1_IQ(DPS1_DAC_I_REF_LSB * DPS1_DAC_I_ADJ_VAL_RESET);
const double DPS1_VOH(DPS1_VOH_VAL_LSB * DPS1_VOH_VAL_RESET);
const double DPS1_PRES_8A(DPS1_PRES_8A_VAL_LSB * DPS1_PRES_8A_VAL_RESET);
const double DPS1_PRES_2A(DPS1_PRES_2A_VAL_LSB * DPS1_PRES_2A_VAL_RESET);
const double DPS1_PRES_LT2A(DPS1_PRES_LT2A_VAL_LSB * DPS1_PRES_LT2A_VAL_RESET);
const double DPS1_POWER_LSB(DPS1_DAC_I_REF_LSB * DPS1_DAC_V_REF_6V_LSB * 16);  // Number of Watts per LSB
const double DPS1_POWER_LIMIT(DPS1_POWER_LSB * DPS1_PWR_LIMIT_VAL_RESET);


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    enum { VRANGE_6V = 0, VRANGE_1P5V = 1};
    const double lsb1P5V = 23.25e-6;
    const double lsb6V   = DAC_V_REF_VAL_LSB;
    constexpr double vTolerance(LTXC::PHX_DPS1::SEG1::HHOG::DAC_V_REF_VAL_LSB);
    constexpr double iTolerance(LTXC::PHX_DPS1::SEG1::HHOG::DAC_I_REF_VAL_LSB);
    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    unsigned uniqueID = 0;

    // Global pin declaration
    PinML pin1("pin1"), pin2("pin2")  , pin3("pin3")  , pin4("pin4")  , pin5("pin5")  , pin6("pin6")  , pin7("pin7")  , pin8("pin8");
    PinML pin9("pin9"), pin10("pin10"), pin11("pin11"), pin12("pin12"), pin13("pin13"), pin14("pin14"), pin15("pin15"), pin16("pin16");
    PinML oddPins("pgOdd");
    PinML evenPins("pgEven");
    PinML testPins("pgTest");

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
        const UTL::BasicVar &value;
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

        UTL_DeviceSetupTask task;
        for (int ii = 0; ii < numData; ++ii) {
            task.TaskEnum = data[ii].taskEnum;
            task.Pins     = UTL::PinML(data[ii].pins);
            task.Value    = data[ii].value;
            task.RtvFlag  = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;
            task.CxtInfo  = std::string("CxtInfo NotDefined");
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

#ifdef UNUSED_CODE
    bool CheckForceVoltage(const UTL::PinML &pins, double expValue)
    {
        FloatM1D actValueM1D(VI.GetForceV(pins));
        FloatM1D expValueM1D(pins.GetNumPins(), expValue);
        return UT_DEBUG::checkClose(pins, expValueM1D, actValueM1D, FloatM1D(pins.GetNumPins(), lsb1P5V));
    }

    bool CheckVoltageRange(const UTL::PinML &pins, unsigned expValue)
    {
        return UT_DEBUG::checkRegister(pins, "DAC_CSR", DAC_CSR, DAC_CSR_DAC_RNG, DAC_CSR_DAC_RNG_OFFSET, expValue);
    }

    bool CheckCurrentClamp(const UTL::PinML &pins, double expMax, double expMin)
    {
        const unsigned numPins(pins.GetNumPins());
        FloatM1D minClampM1D(VI.GetClampImin(pins));
        FloatM1D maxClampM1D(VI.GetClampImax(pins));
        return UT_DEBUG::checkClose(pins, FloatM1D(numPins, expMax), maxClampM1D, DAC_I_REF_VAL_LSB) && 
               UT_DEBUG::checkClose(pins, FloatM1D(numPins, expMin), minClampM1D, DAC_I_REF_VAL_LSB) ;
    }
#endif

    // to setup pre-condition for VI test
    // pre-condition:
    // gate : false -> VI_GATE_OFF_LOZ
    //        true  -> VI_GATE_ON
    // mode : false -> VI_DISCONNECTED
    //        true  -> VI_TO_DUT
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
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        } else if (!gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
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
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
            TIME.Wait(0.0); // flush the system queue delay
        }

        if (task && sprintf(buf, "%s_PreCondition_State%d.end", task, state) ) {
            iter.getRegisterBus().tracerMark(buf);
        }
    }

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
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("Invalid unison variable type of levels.");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,   value,   rtv, tc
            // ---------------------------------------, ---------, -------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", IntM(1), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", IntM(2), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", IntM(2), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", IntM(1), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
        setup.Tasks.clear();
    }

    subTestHeader("Unsupported task.");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::Vol               ,  "pgTest", IntM(1)     , false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetCurrent       ,  "pgTest", FloatM(0.02), false, 1 },
        };
        InputTaskData aryTest4[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent,  "pgTest", FloatM(0.2) , false, 1 },
        };

        InputTaskData aryTest5[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage ,  "pgTest", FloatM(1.5) , false, 1 },
        };

        InputTaskData aryTest6[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage ,  "pgTest", FloatM(0.0) , false, 1 },
        };

        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest1, ARRAYSIZE(aryTest1));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        // test
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest2, ARRAYSIZE(aryTest2));
        // verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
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

        setup.Tasks.clear();
    }

    subTestHeader("Unsupported task action");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,      value,   rtv, tc
            // ------------------------------------------, ---------, ----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest", modeRemote, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, static_cast<UTL_DeviceSetupTaskAction>(-1)));
        setup.Tasks.clear();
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
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("invalid SupplyConnectMode task value");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,     value,   rtv, tc
            // ---------------------------------------, ---------, ---------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest", modeLocal, false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // test & verify
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
    }

    subTestHeader("SetVoltage task without Max/MinAllowedCurrent tasks");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,       value,   rtv, tc
            // ------------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(0.7), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, VI_GATE_OFF_LOZ, VI_DISCONNECTED, 1.0, 1.5, 0.2, 0.01);
        // test & verify
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }
    VI.Initialize(testPins);
}
#endif // TEST_NEGATIVE_BOUNDARY_TEST

#if TEST_DEVICESETUP_TASK_FUNCTION_TEST
TEST(DeviceSetupTaskFunctionTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    // QQQ This subtest contains errors
    subTestHeader("SupplyConnectMode task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest",  modeRemote, false, 1 },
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
            { UTL_DeviceSetupTaskEnum::RemoveSupply      ,  "pgTest",    UTL_VOID, false, 1 },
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
        CHECK(checkClose(testPins, 0.0,  VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5,  VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, DPS1_CLAMPI_SRC_DEF, VI.GetClampImax(testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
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
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.1) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5) , false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state3");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.3), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.2), false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state5");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(3.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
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
        CHECK(checkClose(testPins, 6.0 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
    }

    subTestHeader("SetVoltage task from state7");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(5.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(5.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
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
        CHECK(checkClose(testPins, 6.0 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_TASK_FUNCTION_TEST

#if TEST_DEVICESETUP_ACTION_TEST
TEST(DeviceSetupActionTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup1;
    UTL_DeviceSetupStruct setup2;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("DeviceSetupActionTest");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest",  modeRemote , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(0.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest",  FloatM(0.5), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, 0.5 , VI.GetForceV     (testPins), vTolerance));
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::CLEAR);
//        UTLGenerateViDeviceSetupEvent(testPins, setup1, UTL_DeviceSetupTaskAction::DUMP);
//        UTLGenerateViDeviceSetupEvent(testPins, setup2, UTL_DeviceSetupTaskAction::DUMP);
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_ACTION_TEST

#if TEST_DEVICESETUP_UPDATE_VALUE_OF_TASK_TEST
TEST(DeviceSetupUpdateValueOfTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("DeviceSetup contains SetVoltage task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest", modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(0.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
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
        CHECK(checkClose(testPins, 6.0 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
        // test
        setup.Tasks[0].Value = modeRemote;
        setup.Tasks[1].Value = FloatM(1.0);
        setup.Tasks[2].Value = FloatM(1.5);
        setup.Tasks[3].Value = FloatM(0.2);
        setup.Tasks[4].Value = FloatM(0.2);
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
        CHECK(checkClose(testPins, 1.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_UPDATE_VALUE_OF_TASK_TEST

#if TEST_DEVICESETUP_MULTIPLE_TASKS_TEST
TEST(DeviceSetupMultipleTasksTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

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
        CHECK(checkClose(oddPins ,  1.5, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  0.2, VI.GetClampImax  (oddPins), iTolerance));
        CHECK(checkClose(oddPins , -0.6, VI.GetClampImin  (oddPins), iTolerance));
        CHECK(checkClose(evenPins,  1.0, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  1.5, VI.GetForceVRange(evenPins), vTolerance));
        CHECK(checkClose(evenPins,  0.2, VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(evenPins, -0.6, VI.GetClampImin  (evenPins), iTolerance));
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
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupMultipleTasksTest3");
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
        CHECK(checkClose(oddPins ,  1.5, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  0.2, VI.GetClampImax  (oddPins), iTolerance));
        CHECK(checkClose(oddPins , -0.6, VI.GetClampImin  (oddPins), iTolerance));
        CHECK(checkClose(evenPins,  4.5, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  6.0, VI.GetForceVRange(evenPins), vTolerance));
        CHECK(checkClose(evenPins, 0.02, VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(evenPins, -0.6, VI.GetClampImin  (evenPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_MULTIPLE_TASKS_TEST

#if TEST_DEVICESETUP_RTV_TASK_TEST
TEST(DeviceSetupRtvTaskTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("DeviceSetup evaluate RTV value only in EXECUTE");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5),  false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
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
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgEven", FloatM(0.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgEven", FloatM(1.5),  false, 1 },
        };

        const PinML otherPins(testPins - evenPins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupRtvTaskTest3");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(evenPins , 0.5 , VI.GetForceV     (evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 1.5 , VI.GetForceVRange(evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 0.02, VI.GetClampImax  (evenPins ), iTolerance));
        CHECK(checkClose(evenPins , -0.6, VI.GetClampImin  (evenPins ), iTolerance));
        CHECK(checkClose(otherPins, 1.2 , VI.GetForceV     (otherPins), vTolerance));
        CHECK(checkClose(otherPins, 1.5 , VI.GetForceVRange(otherPins), vTolerance));
        CHECK(checkClose(otherPins, 0.02, VI.GetClampImax  (otherPins), iTolerance));
        CHECK(checkClose(otherPins, -0.6, VI.GetClampImin  (otherPins), iTolerance));
        // test
        setup.Tasks[0].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(evenPins , 0.5 , VI.GetForceV     (evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 1.5 , VI.GetForceVRange(evenPins ), vTolerance));
        CHECK(checkClose(evenPins , 0.02, VI.GetClampImax  (evenPins ), iTolerance));
        CHECK(checkClose(evenPins , -0.6, VI.GetClampImin  (evenPins ), iTolerance));
        CHECK(checkClose(otherPins, 0.7 , VI.GetForceV     (otherPins), vTolerance));
        CHECK(checkClose(otherPins, 1.5 , VI.GetForceVRange(otherPins), vTolerance));
        CHECK(checkClose(otherPins, 0.02, VI.GetClampImax  (otherPins), iTolerance));
        CHECK(checkClose(otherPins, -0.6, VI.GetClampImin  (otherPins), iTolerance));
    }

    VI.Initialize(testPins);
}
#endif // TEST_DEVICESETUP_RTV_TASK_TEST

#if TEST_DEVICESETUP_SELECTED_SITE_TEST
TEST(DeviceSetupSelectedSiteTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup1;
    UTL_DeviceSetupStruct setup2;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("DeviceSetup apply task value of active site");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5),  false, 1 },
        };

        InputTaskData aryTest2[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(0.8) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5),  false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
        RunTime.SetActiveSites(SITE_2);
        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 0.8 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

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

    const unsigned numPins(testPins.GetNumPins());
    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("DeviceSetupActionTest with uniqueID 9999");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest",  modeRemote , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(0.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
        };

        setup = BuildDeviceSetupStruct(9999, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        SetupPrecondition(testPins, false, false, slotIter, "DeviceSetupActionTest2");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
        //UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::DUMP);
    }

    // QQQ This subtest contains errors
    subTestHeader("NegativeTest: Invalid variable type detected in SupplyConnect task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,       value,   rtv, tc
            // ---------------------------------------, ---------, -----------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pgTest", FloatM(1.1), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        //Invalid variable type detected
        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP));
//        NEGATIVE(UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE));
    }

    subTestHeader("SetVoltage task without MaxAlloweCurrent task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                            ,      pins,        value,   rtv, tc
            // ---------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(3.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(8.0), false, 1 },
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
        CHECK(checkClose(testPins, 6.0 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 8.0 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("MaxAllowedCurrent Task only");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.2) , false, 1 },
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
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "MinAllowedCurrent1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MaxAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgEven", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));
        // pre-condition
        SetupPrecondition(testPins, true, true, slotIter, "Clamp1");
        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(evenPins, 0.2 , VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("IClamp test with partial pins in MinAllowedCurrent task");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.2) , false, 1 },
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
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("DeviceSetup scalar value in multiple SetVoltage tasks");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgOdd" , FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgOdd" , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgOdd" , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgOdd" , FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgEven", FloatM(1.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgEven", FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgEven", FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgEven", FloatM(0.01), false, 1 },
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
        CHECK(checkClose(oddPins ,  1.5, VI.GetForceVRange(oddPins), vTolerance));
        CHECK(checkClose(oddPins ,  0.2, VI.GetClampImax  (oddPins), iTolerance));
        CHECK(checkClose(oddPins , -0.6, VI.GetClampImin  (oddPins), iTolerance));
        CHECK(checkClose(evenPins,  1.0, VI.GetForceV     (evenPins), vTolerance));
        CHECK(checkClose(evenPins,  1.5, VI.GetForceVRange(evenPins), vTolerance));
        CHECK(checkClose(evenPins,  0.2, VI.GetClampImax  (evenPins), iTolerance));
        CHECK(checkClose(evenPins, -0.6, VI.GetClampImin  (evenPins), iTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("Non-RTV overwrite RTV task");
    {
        InputTaskData aryTest1[] = {
            // task (enum)                                  pins,                  value,            rtv,   tc
            // ----------------------------------------,    ------,                ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin3+pin4+pin5+pin6", FloatM("0.045V"), true,  1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin5+pin6",           FloatM("0.45V"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4",           FloatM("1.8V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin3+pin4+pin5+pin6", FloatM("10mA"),   false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest1, ARRAYSIZE(aryTest1));

        // test
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // verify
        CHECK(checkClose(PinML("pin3+pin4") , 0.045 , VI.GetForceV     (PinML("pin3+pin4")), vTolerance));
        CHECK(checkClose(PinML("pin5+pin6") , 0.45 , VI.GetForceV     (PinML("pin5+pin6")), vTolerance));

        // update rtv and non-rtv value
        setup.Tasks[0].Value = FloatM(0.7);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        setup.Tasks[1].Value = FloatM(0.8);
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        // verify
        CHECK(checkClose(PinML("pin3+pin4") , 0.7 , VI.GetForceV     (PinML("pin3+pin4")), vTolerance));
        CHECK(checkClose(PinML("pin5+pin6") , 0.45 , VI.GetForceV     (PinML("pin5+pin6")), vTolerance));

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("DeviceSetup evaluate RTV value only in EXECUTE part2");
    {
        InputTaskData aryTest[] = {
            // task (enum)                               ,      pins,        value,   rtv, tc
            // ------------------------------------------, ---------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgOdd" , modeRemote  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgEven", modeRemote  ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", FloatM(1.2) ,  true, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5), false, 1 },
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
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.02, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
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
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode ,  "pgTest", ConnectModeValue, false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        ,  "pgTest", VForceValue,  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent ,  "pgTest", IClampMax, false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent ,  "pgTest", IClampMin, false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,  "pgTest", FloatM(1.5), false, 1 },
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
        CHECK(UT_DEBUG::checkClose(testPins,  -0.6, VI.GetClampImin(testPins), 1e-9));

        // Verify Other Sites
        RunTime.SetActiveSites(storedSites-SITE_1);
        CHECK(UT_DEBUG::checkEqual(testPins,      VI_TO_DUT, VI.GetConnectPath(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins,     VI_FORCE_V, VI.GetForceType(testPins)));
        CHECK(UT_DEBUG::checkEqual(testPins, VI_MODE_REMOTE, VI.GetConnectMode(testPins)));
        CHECK(UT_DEBUG::checkClose(testPins,            1.2, VI.GetForceV(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,           0.02, VI.GetClampImax(testPins), 1e-9));
        CHECK(UT_DEBUG::checkClose(testPins,  -0.6, VI.GetClampImin(testPins), 1e-9));

        RunTime.SetActiveSites(storedSites);

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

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

        // Clean up
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#endif //TEST_GCOV_IMPROVE_TEST
