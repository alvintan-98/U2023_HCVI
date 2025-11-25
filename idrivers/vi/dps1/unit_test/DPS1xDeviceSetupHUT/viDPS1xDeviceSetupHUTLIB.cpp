//-----------------------------------------------------------------------------
// VI viDPS1xDeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Device Setup in the DPS1x driver.
// Requires a tester with at least 1 DPS1x board, in order to pass.
// The viDPS1xDeviceSetupHUT.una file must be adjusted to match the DPS1x board in the
// particular tester.
//
// This is a 2 site program.
//
//   Diamond         Unison           Resistor
//   Channels        Channels         Values
//   --------------------------------------------------------
//   0               1                30K Ohms
//   1               2                0.5 Ohms
//   {2,3}           {3,4}            5   Ohms (ganged by 2)
//   {4,5,6,7}       {5,6,7,8}        5   Ohms (ganged by 4)
//   8               9                30K Ohms
//   9               10               0.5 Ohms
//   {10,11}         {11,12}          5   Ohms (ganged by 2)
//   {12,13,14,15}   {13,14,15,16}    5   Ohms (ganged by 4)
//
//   Pins            Unison Channels
//   ----------------------------------
//   pin1            1, 9
//   pin2            2, 10
//   pin3            3, 11
//   pin5            5, 13
//
//   PinGroups   Pins
//   ----------------------------------
//   pgNonGang   pin1+pin2
//   pgGang2     pin3
//   pgGang4     pin5
//   pgAll       pin1+pin2+pin3+pin5
//   pgDps1      pin1+pin2+pin3+pin5
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLViSupport.h>
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include <limits>
#include "cosmlib/autolog/AutoLog.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/UnitTestDebug.h"

#define ENABLE_CHANGE_VOLTAGE 0
#define ENABLE_CHANGE_CURRENT 0

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_DPS1::SEG1;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

// #define DEVICESETUP_SIMTRACE 1

#define TEST_LOADBOARDCHECK                          1
#define ENABLE_CalibrateResistors                    1
#define TEST_SETUPINFO                               1
#define TEST_DEVICESETUP_SETVOLTAGE_MV_TEST          1
#define TEST_DEVICESETUP_SETVOLTAGE_MI_TEST          1
#define TEST_DEVICESETUP_SETVOLTAGE_MVMI_GANG_TEST   1
#define TEST_DEVICESETUP_CHANGEVOLTAGE_TEST          0
#define TEST_DEVICESETUP_CHANGECLAMP_TEST            1
#define TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST      1
#define TEST_DEVICESETUP_VOLTAGE_NONSCALAR_GANG_TEST 1
#define TEST_DEVICESETUP_REMOVE_SUPPLY_TEST          1
#define TEST_DEVICESETUP_STABILITY_TEST              1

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
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    unsigned uniqueID = 0;

    // Global pin declaration
    PinML pin1("pin1"), pin2("pin2"), pin3("pin3"), pin5("pin5");
    PinML PinNonGang("pgNonGang");
    PinML PinGang2("pgGang2");
    PinML PinGang4("pgGang4");
    PinML pinsAll(pin1+pin2+pin3+pin5);

    //--------------------------------------------------------------------------------
    // This section is for resistors calibration
    //--------------------------------------------------------------------------------

    // these resistor values are calculated using the CalibrateResistors test and taking average of all
    // resistors of 2 finger boards in the Osprey and CCTest loadboards
    const double r_ch1(29128.36667); // ideal 30K Ohms
    const double r_ch2(0.4881936);   // ideal 0.5 Ohms
    const double r_gang2(4.887988);  // ideal 5 Ohms
    const double r_gang4(4.933595);  // ideal 5 Ohms
    enum { ch1 = 0, ch2 = 1, gang2= 2, gang4= 3, sqaResSize = 4 };

    const char* sqaResPgs[sqaResSize] = { "pin1", "pin2", "pin3", "pin5"};
    // The resistor values calculated by dividing a forced voltage by a measured current in the CalibrateResistors test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[sqaResSize];
    FloatM1D resistorM1Ds[sqaResSize];
    bool resistorCalFail(false);
    const double percent(0.10);   // 10% of expected measured value
    const double measDelay(10e-6); // 10us
    const int _sample(10);

    // setenv DPS1_DEVICE_SETUP_HUT_DBG "CalibrateResistors ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("DPS1_DEVICE_SETUP_HUT_DBG"));
        std::istringstream ss(dbgEnvStr != NULL ? std::string(dbgEnvStr) : std::string(""));
        std::string token;
        static std::set<std::string> dbgEnvSet;
        while(std::getline(ss, token, ' ')) {
            dbgEnvSet.insert(token);
        }
        return dbgEnvSet;
    }

    //--------------------------------------------------------------------------

#ifdef UNUSED_CODE
    UTL_PROPERTY_MANAGER* GetVIPropertyManager()
    {
        static UTL_PROPERTY_MANAGER* VIPropMgr = NULL;
        if (VIPropMgr == NULL) {
            VIPropMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("vi");
        }
        return (VIPropMgr);
    }
#endif

    void __TraceMarker(const StringS &traceMarker)
    {
        if (TesterBus::TesterItf::isLoggingOn()) {
            Cosmos::AutoLog log;
            log << "TraceMark: " << traceMarker << std::endl;
        }
    }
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

#ifdef UNUSED_CODE
    void SetDeviceSetupTask(UTL_DeviceSetupTask &task, UTL_DeviceSetupTaskEnum eVal, const char *pg, const UTL::BasicVar &value, bool rtvFlag, uint64_t tc, const char *cxt) {
        task.TaskEnum = eVal;
        task.Pins     = UTL::PinML(pg);
        task.Value    = value;
        task.RtvFlag  = rtvFlag;
        task.TransactionCount = tc;
        task.CxtInfo  = std::string(cxt);
    }
#endif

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

    void RunInitialize(const PinML &pins) {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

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
#endif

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
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
        } else if (!gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
        } else if (gate && !mode) {
            VI.Initialize(pins);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, 0.0);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(0.0            , VI.GetForceV     (pins), vTolerance);
        } else if (gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, DPS1_FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));
            CHECK_CLOSE(DPS1_FORCEV_DEF, VI.GetForceV     (pins), vTolerance);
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
        TIME.WaitForAllDelays(); // flush the system queue delay
        CHECK_EQUAL(gate      , VI.GetGateState  (pins));
        CHECK_EQUAL(path      , VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType  (pins));
        CHECK_CLOSE(forceV    , VI.GetForceV     (pins), vTolerance);
        return true;
    }




    const std::string GetDeviceSetupEnumName(UTL_DeviceSetupTaskEnum eValue) {
        switch (eValue) {
        // Levels task
        case UTL_DeviceSetupTaskEnum::Vil : return "Vil";
        case UTL_DeviceSetupTaskEnum::Vih : return "Vih";
        case UTL_DeviceSetupTaskEnum::Vol : return "Vol";
        case UTL_DeviceSetupTaskEnum::Voh : return "Voh";
        case UTL_DeviceSetupTaskEnum::Rlv : return "Rlv";
        case UTL_DeviceSetupTaskEnum::Vref : return "Vref";
        // Modes & States task
        case UTL_DeviceSetupTaskEnum::DriveMode   : return "DriveMode";
        case UTL_DeviceSetupTaskEnum::CompareMode : return "CompareMode";
        case UTL_DeviceSetupTaskEnum::LoadMode    : return "LoadMode";
        case UTL_DeviceSetupTaskEnum::DriveState  : return "DriveState";
        // Modes & States task
        case UTL_DeviceSetupTaskEnum::KeepAlivePattern : return "KeepAlivePattern";
        case UTL_DeviceSetupTaskEnum::ExecutePattern   : return "ExecutePattern";
        // ForceV tasks
        case UTL_DeviceSetupTaskEnum::SetVoltage         : return "SetVoltage";
#if ENABLE_CHANGE_VOLTAGE
        case UTL_DeviceSetupTaskEnum::ChangeVoltage      : return "ChangeVoltage";
#endif
        case UTL_DeviceSetupTaskEnum::MaxExpectedVoltage : return "MaxExpectedVoltage";
        case UTL_DeviceSetupTaskEnum::MaxAllowedCurrent  : return "MaxAllowedCurrent";
        case UTL_DeviceSetupTaskEnum::MinAllowedCurrent  : return "MinAllowedCurrent";
        // ForceI tasks
        case UTL_DeviceSetupTaskEnum::SetCurrent         : return "SetCurrent";
#if ENABLE_CHANGE_CURRENT
        case UTL_DeviceSetupTaskEnum::ChangeCurrent      : return "ChangeCurrent";
#endif
        case UTL_DeviceSetupTaskEnum::MaxExpectedCurrent : return "MaxExpectedCurrent";
        case UTL_DeviceSetupTaskEnum::MaxAllowedVoltage  : return "MaxAllowedVoltage";
        case UTL_DeviceSetupTaskEnum::MinAllowedVoltage  : return "MinAllowedVoltage";
        // Connect tasks
        case UTL_DeviceSetupTaskEnum::SupplyConnectMode : return "SupplyConnectMode";
        case UTL_DeviceSetupTaskEnum::RemoveSupply      : return "RemoveSupply";
        // Miscellaneous
        case UTL_DeviceSetupTaskEnum::CBit  : return "CBit";
        case UTL_DeviceSetupTaskEnum::Delay : return "Delay";
        }
        char buf[128];
        sprintf(buf, "<invalid value: %d>", +eValue);
        return buf;
    }
#endif

    //--------------------------------------------------------------------------------
    // This section has the utility functions for the test tracing
    //--------------------------------------------------------------------------------

    std::string TestName(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;
        return prettyFunction.substr(begin, end);
    }

    //--------------------------------------------------------------------------
    class TestMsg
    {
    private:
        const std::string _test;
        const LTXC::Cosmos::CpuTickTime startTime;

    public:
        TestMsg(const std::string &prettyFunction) : _test(TestName(prettyFunction)) {
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    void RunMeasureIAverage(
        const PinML &pins,
        const double forceV,          // forceV
        const double forceVRange,     // forceVRange
        const double iClamp,          // current clamp
        const double miVal,           // expected measured current
        const double miRange,         // MIRange
        const double miRangeDelay,    // extra delay for VI.MeasureIRange()
        const unsigned averageCount,  // average count
        const unsigned samplesCount,  // samples count
        const char *traceName = nullptr) // simTrace tracemark name
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        constexpr double forceDelay = 1.0e-3; // extra delay after VI.Force()
        constexpr double tolerance = 0.1;     // 10% tolerance
        constexpr double dummy = 200.0;       // dummy value for initialization
        const unsigned numPins(pins.GetNumPins());

        auto addTraceMark = [&] (const char *prefix, const char *suffix) -> void {
            if (traceName) {
                char buf[128];
                sprintf(buf, "%s_%s.%s", prefix, traceName, suffix);
                __TraceMarker(buf);
            }
        };

        // Power Up Force Voltage Mode
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Force(pins, VI_FORCE_V, forceV, forceVRange, iClamp);
        TIME.Wait(forceDelay);
        VI.Gate(pins, VI_GATE_ON);

        const FloatM1D expValueM1D(numPins, miVal);
        FloatM1D actValueM1D(numPins, dummy);

        addTraceMark("SetMeasureIRange", "begin");
        VI.SetMeasureIRange(pins, miRange);
        if (miRangeDelay != 0) {
            TIME.Wait(miRangeDelay);
        }
        addTraceMark("SetMeasureIRange", "end");

        VI.SetSamplesAverageCount(pins, averageCount);
        VI.SetMeasureSamples     (pins, samplesCount);

        addTraceMark("MeasureIAverage", "begin");
        VI.MeasureIAverage(pins, actValueM1D, expValueM1D);
        addTraceMark("MeasureIAverage", "end");

        CHECK(checkClose(pins, forceV , VI.GetForceV(pins)       , tolerance * forceV ));
        CHECK(checkClose(pins, miRange, VI.GetMeasureIRange(pins), tolerance * miRange));
        CHECK(checkClose(pins, expValueM1D, actValueM1D, tolerance * expValueM1D));

        // Power Down
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }

    void RunMeasureISamples(
        const PinML &pins,
        const double forceV,       // forceV
        const double forceVRange,  // forceVRange
        const double iClamp,       // current clamp
        const double miVal,        // expected measured current
        const double miRange,      // MIRange
        const double miRangeDelay, // extra delay for VI.MeasureIRange()
        const unsigned count,      // samples count
        const char *traceName = nullptr) // simTrace tracemark name
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        constexpr double forceDelay = 1.0e-3; // extra delay after VI.Force()
        constexpr double tolerance = 0.1;     // 10% tolerance
        constexpr double dummy = 200.0;       // dummy value for initialization
        const unsigned numPins(pins.GetNumPins());

        auto addTraceMark = [&] (const char *prefix, const char *suffix) -> void {
            if (traceName) {
                char buf[128];
                sprintf(buf, "%s_%s.%s", prefix, traceName, suffix);
                __TraceMarker(buf);
            }
        };

        // Power Up Force Voltage Mode
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Force(pins, VI_FORCE_V, forceV, forceVRange, iClamp);
        TIME.Wait(forceDelay);
        VI.Gate(pins, VI_GATE_ON);

        const FloatM2D expValueM2D(numPins, count, miVal);
        FloatM2D actValueM2D(numPins, count, dummy);

        addTraceMark("SetMeasureIRange", "begin");
        VI.SetMeasureIRange(pins, miRange);
        if (miRangeDelay != 0) {
            TIME.Wait(miRangeDelay);
        }
        addTraceMark("SetMeasureIRange", "end");

        VI.SetMeasureSamples(pins, count);

        addTraceMark("MeasureISamples", "begin");
        VI.MeasureISamples(pins, actValueM2D, expValueM2D);
        addTraceMark("MeasureISamples", "end");

        CHECK(checkClose(pins, forceV , VI.GetForceV(pins)       , tolerance * forceV ));
        CHECK(checkClose(pins, miRange, VI.GetMeasureIRange(pins), tolerance * miRange));
        CHECK(checkClose(pins, expValueM2D, actValueM2D, tolerance * expValueM2D));

        // Power Down
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Disconnect(pins);
    }
} // namespace

// ---------------------------------------------------------------------------

#if TEST_LOADBOARDCHECK
TEST(LoadBoardCheck)
{
    PrintTestName();
    // TestMsg tm();
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture

    // initialize resistor values
    for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {

        // initiaize resistor default values
        FloatM1D resistorM1D(1);
        switch (resIdx) {
        case 0:
            resistorM1D = r_ch1;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 1:
            resistorM1D = r_ch2;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 2:
            resistorM1D = r_gang2;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 3:
            resistorM1D = r_gang4;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        default:
            break;
        }
    }
}
#endif

#if ENABLE_CalibrateResistors
TEST(CalibrateResistors)
{
    PrintTestName();
    // TestMsg tm();

    bool const isDebug(getDbgEnv().count(std::string("CalibrateResistors")));

    OpVar opVar(OpVar::Find("EnaCalibrateResistors"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CalibrateResistors" << endl;
        return;
    }

    const PinML pins(pinsAll);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    TMResultM testResult(TM_PASS);
    TMResultM localResult(TM_PASS);

    const double resExpects[sqaResSize] = { r_ch1, r_ch2, r_gang2, r_gang4 };
    const double vForces   [sqaResSize] = { 4.0, 1.0, 0.7, 1.4 };
    const double vRanges   [sqaResSize] = { 4.0, 1.0, 0.7, 1.4 };
    const double miRanges  [sqaResSize] = { 0.01, 2.0, 0.2, 2.0 };

    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    IntS dlogMinorID = 1000;

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    VI.Force(pins, VI_FORCE_V, 0.0, DPS1_FORCEV_MAX_LI, DPS1_CLAMPI_SRC_MAX_USER);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
        PinML const & resPins(sqaResPgs[resIdx]);
        utl_IPinML resIPins(UTL_GetInternalPinML(resPins));
        int const numPins(resPins.GetNumPins());
        double const vForce(vForces[resIdx]);
        double const vRange(vRanges[resIdx]);
        double const miRange(miRanges[resIdx]);
        double const resExpect(resExpects[resIdx]);
        FloatM1D const resToleranceM1D(numPins, percent * resExpect);
        FloatM1D const & expectResistorM1D(expectResistorM1Ds[resIdx]);
        FloatM1D loLimitResM1D(expectResistorM1D - resToleranceM1D);
        FloatM1D hiLimitResM1D(expectResistorM1D + resToleranceM1D);
        FloatM1D vZeroRefM1D(numPins);
        FloatM1D iZeroRefM1D(numPins);
        FloatM1D & resistorM1D(resistorM1Ds[resIdx]);

        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID;
        UnsignedM1D unsignedResults;
        FloatM1D vMeasM1D;
        FloatM1D iMeasM1D;

        // force 0V for reference vZeroRef and iZeroRef
        VI.Connect(resPins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Force(resPins, VI_FORCE_V, 0.0, vRange, DPS1_CLAMPI_SRC_MAX_USER);
        VI.Gate(resPins, VI_GATE_ON);

        // start a voltage measure for vZeroRef
        VI.StartMeasure(
            resPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        VI.ReadMeasureCount(resPins, unsignedResults, FloatM1D(resPins.GetNumPins(),1));
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, vZeroRefM1D, utlVoidM1D);

        // start a current measure for iZeroRef
        VI.StartMeasure(
            resPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        // read measure count and average
        VI.ReadMeasureCount(resPins, unsignedResults, FloatM1D(resPins.GetNumPins(),1));
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, iZeroRefM1D, utlVoidM1D);

        // Clamp/Force setup
        VI.Force(resPins, VI_FORCE_V, vForce, vRange, DPS1_CLAMPI_SRC_MAX_USER);

        // start a voltage measure for vMeas on test point
        VI.StartMeasure(
            resPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        VI.ReadMeasureCount(resPins, unsignedResults, FloatM1D(resPins.GetNumPins(),1));
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, vMeasM1D, utlVoidM1D);

        // start a current measure iMeas on test point
        VI.StartMeasure(
            resPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        // read measure count and average
        VI.ReadMeasureCount(resPins, unsignedResults, FloatM1D(resPins.GetNumPins(),1));
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, iMeasM1D, utlVoidM1D);

        if (isSim()) {
            vMeasM1D = vForce;
            iMeasM1D = vForce / resExpect;
            // make simulated value different from expect
            resistorM1D = (vMeasM1D - vZeroRefM1D) / (iMeasM1D - iZeroRefM1D) + 0.01;
        } else {
            resistorM1D = (vMeasM1D - vZeroRefM1D) / (iMeasM1D - iZeroRefM1D);
        }
        if (isDebug)
        {
            std::cout << "CalibrateResistors:"
                << " expect=" << resExpect << " Ohms"
                << std::endl;
            int numPins(resPins.GetNumPins());
            for (int i = 0; i < numPins; ++i) {
                std::cout << "pin=" << resPins[i];
                for(SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                    SITE const site(*sItr);
                    std::cout << ", site=" << site
                        << ", vMeas=" << vMeasM1D[site][i]    << "V"
                        << ", vRef="  << vZeroRefM1D[site][i] << "V"
                        << ", iMeas=" << iMeasM1D[site][i]    << "A"
                        << ", iRef="  << iZeroRefM1D[site][i] << "A"
                        << ", Res="   << resistorM1D[site][i] << " Ohms";
                }
                std::cout << std::endl;
            }
        }

        localResult = DLOG.Value(resPins, resistorM1D, loLimitResM1D, hiLimitResM1D, "Ohms", "resistor value", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, false);
        if ((localResult != TM_PASS) || (savedDlogFilter != DATALOG_FILTER_OFF))
            DLOG.Value(resPins, resistorM1D, loLimitResM1D, hiLimitResM1D, "Ohms", "resistor value", UTL_VOID, UTL_VOID, dlogMinorID, ER_PASS, true);
        testResult = DLOG.AccumulateResults(testResult, localResult);

        VERBOSE_CHECK(checkClose(resPins, expectResistorM1D, resistorM1D, resToleranceM1D));

        VI.Force(resPins, VI_FORCE_V, 0.0, vRange, 1e-3);
        VI.Gate(resPins, VI_GATE_OFF_LOZ);
        VI.Disconnect(resPins);

        dlogMinorID += 10;
    }

    if (isDebug)
        std::cout << std::endl;

    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    if (testResult != TM_PASS)
        resistorCalFail = true;
    TestProg.SetDatalogFilter(savedDlogFilter);


#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(CalibrateResistors)
#endif

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    StringS activeAdapterboard = TestProgram::GetActiveAdapterboard().GetName();
    VERBOSE(std::cout << "ActiveAdapterboard   : " << activeAdapterboard << "\n");

    VIConfigModeM1D configModeM1D(VI.GetConfigMode(pinsAll));
    VERBOSE(std::cout << "VI.GetConfigMode     : " << configModeM1D << "\n");

    displayPins(pinsAll);
    VERBOSE(std::cout << "VI.GetForceV()       : " << VI.GetForceV       (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetForceVRange()  : " << VI.GetForceVRange  (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetClampImax()    : " << VI.GetClampImax    (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetClampImin()    : " << VI.GetClampImin    (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetConfigI()      : " << VI.GetConfigI      (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetMeasureVRange(): " << VI.GetMeasureVRange(pinsAll) << "\n");
}
#endif // TEST_SETUPINFO

#if TEST_DEVICESETUP_SETVOLTAGE_MV_TEST
TEST(SetVoltageMvTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins("pin1");
    const PinML testPins(namePins);
    const unsigned numPins(testPins.GetNumPins());
    const unsigned samples(10);
    const unsigned average(1);
    const unsigned interval(4.0e-6); // time interval between samples

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltage task from state1 with 1.5V forceVRange");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(0.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        const double forceV(0.9);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State1_preCon_begin");
        SetupPrecondition(testPins, false, false, slotIter, "DUTSetVoltageMv_State1");
        __TraceMarker("DUTSetVoltageMv_State1_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State1_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State1_EXECUTE_end");

        // verify volage (use VI.Disconnect)
        FloatM2D expMvResultM2D(numPins, samples, forceV);
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);

        // Assume using the default values for sample rate and average count
        const unsigned mvAverage(1);
        const double finterval(4.0e-6);
        const double settleTime(0.002);
        const double vTolerance(0.25);
        __TraceMarker("DUTSetVoltageMv_State1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * mvAverage * finterval));
        __TraceMarker("DUTSetVoltageMv_State1_SetTimeout_end");

        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 4.0);

        __TraceMarker("DUTSetVoltageMv_State1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State1_Wait_end");

        __TraceMarker("DUTSetVoltageMv_State1_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMv_State1_MeasureVSamples_end");

        CHECK(checkClose(testPins, forceV, VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins,   1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins,   0.01, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,  -0.6 , VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expMvResultM2D, actMvResultM2D, vTolerance));

        VI.Initialize(testPins);
    }

    subTestHeader("SetVoltage task from state3 without MaxExpectedVoltage");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(4.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(4.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State3_preCon_begin");
        SetupPrecondition(testPins, false, true, slotIter, "DUTSetVoltageMv_State3");
        __TraceMarker("DUTSetVoltageMv_State3_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State3_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State3_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State3_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State3_EXECUTE_end");

        // verify
        FloatM2D actResultM2D(numPins, samples, -1000.0);
        FloatM2D expResultM2D(numPins, samples, 4.2);

        // Assume using the default values for sample rate and average count
        const double finterval(4.0e-6);
        const double settleTime(0.002);
        const double vTolerance(0.25);
        __TraceMarker("DUTSetVoltageMv_State3_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * finterval));
        __TraceMarker("DUTSetVoltageMv_State3_SetTimeout_end");

        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 8.0);

        __TraceMarker("DUTSetVoltageMv_State3_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State3_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State3_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actResultM2D, expResultM2D);
        __TraceMarker("DUTSetVoltageMv_State3_MeasureVSamples_end");

        CHECK(checkClose(testPins,  4.2, VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins,  6.0, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins,  2.0, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, -0.6, VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expResultM2D, actResultM2D, vTolerance));

        VI.Initialize(testPins);
    }

    subTestHeader("SetVoltage task from state5 without MinAllowedCurrent");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(0.45), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.2) , false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State5_preCon_begin");
        SetupPrecondition(testPins, true, false, slotIter, "DUTSetVoltageMv_State5");
        __TraceMarker("DUTSetVoltageMv_State5_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State5_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State5_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State5_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State5_EXECUTE_end");

        // verify
        FloatM2D actResultM2D(numPins, samples, -1000.0);
        FloatM2D expResultM2D(numPins, samples, 0.45);

        // Assume using the default values for sample rate and average count
        const double finterval(4.0e-6);
        const double settleTime(0.002);
        const double vTolerance(0.25);
        __TraceMarker("DUTSetVoltageMv_State5_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * finterval));
        __TraceMarker("DUTSetVoltageMv_State5_SetTimeout_end");

        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 8.0);

        __TraceMarker("DUTSetVoltageMv_State5_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State5_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State5_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actResultM2D, expResultM2D);
        __TraceMarker("DUTSetVoltageMv_State5_MeasureVSamples_end");

        CHECK(checkClose(testPins, 0.45, VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,-0.6 , VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expResultM2D, actResultM2D, vTolerance));

        VI.Initialize(testPins);
    }

    subTestHeader("SetVoltage task from state7 with MaxAllowedCurrent and MinAllowedCurrent");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State7_preCon_begin");
        SetupPrecondition(testPins, true, true, slotIter, "DUTSetVoltageMv_State7");
        __TraceMarker("DUTSetVoltageMv_State7_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State7_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State7_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State7_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State7_EXECUTE_end");

        // verify
        FloatM2D actResultM2D(numPins, samples, -1000.0);
        FloatM2D expResultM2D(numPins, samples, 0.2);

        // Assume using the default values for sample rate and average count
        const double finterval(4.0e-6);
        const double settleTime(0.002);
        const double vTolerance(0.25);
        __TraceMarker("DUTSetVoltageMv_State7_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * finterval));
        __TraceMarker("DUTSetVoltageMv_State7_SetTimeout_end");

        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 8.0);

        __TraceMarker("DUTSetVoltageMv_State7_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State7_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State7_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actResultM2D, expResultM2D);
        __TraceMarker("DUTSetVoltageMv_State7_MeasureVSamples_end");

        CHECK(checkClose(testPins, 0.2 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,-0.6 , VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expResultM2D, actResultM2D, vTolerance));

        VI.Initialize(testPins);
    }
}
#endif // TEST_DEVICESETUP_SETVOLTAGE_MV_TEST

#if TEST_DEVICESETUP_SETVOLTAGE_MI_TEST
TEST(SetVoltageMiTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping SetVoltageMiTest: Resistor calibration test failed" << std::endl;
        return;
    }

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins("pin2");
    const PinML testPins(namePins);
    const unsigned numPins(testPins.GetNumPins());
    const double toleranceRate(0.1); // 10% tolerance for measured data

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltage task with MI test");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(0.08), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        const double forceV(0.08);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMi1_preCon_begin");
        SetupPrecondition(testPins, false, false, slotIter, "DUTSetVoltageMi1");
        __TraceMarker("DUTSetVoltageMi1_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMi1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMi1_PREP_end");

        __TraceMarker("DUTSetVoltageMi1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMi1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistorVal(resistorM1Ds[ch2][*ActiveSites.Begin()][0]);
        const double miRangeVal(0.2);
        const double miExpectedVal(forceV / resistorVal);
        const double mvTolerance(toleranceRate * forceV);
        const double miTolerance(toleranceRate * miExpectedVal);

        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, forceV, VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins,   1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins,   0.2 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,  -0.6 , VI.GetClampImin  (testPins), iTolerance));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, isSim() ? 0.0 : miExpectedVal);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRangeVal, samples, intervalVal, miAverage);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(testPins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(testPins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(testPins, expMiResultM2D, actMiResultM2D, miTolerance));

        VI.Initialize(testPins);
    }
}
#endif // TEST_DEVICESETUP_SETVOLTAGE_MI_TEST

#if TEST_DEVICESETUP_SETVOLTAGE_MVMI_GANG_TEST
TEST(SetVoltageMvMiGangTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping SetVoltageMvMiGangTest: Resistor calibration test failed" << std::endl;
        return;
    }

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePinsGang2("pin3"); // ganged by 2 pins
    const char* namePinsGang4("pin5"); // ganged by 4 pins
    const char* namePinsAll("pin3+pin5");
    const PinML testPinsGang2(namePinsGang2);
    const PinML testPinsGang4(namePinsGang4);
    const PinML testPinsAll(namePinsAll);
    const unsigned numPinsGang2(testPinsGang2.GetNumPins());
    const unsigned numPinsGang4(testPinsGang4.GetNumPins());
    const unsigned numPinsAll  (testPinsAll.GetNumPins());
    const unsigned samples(10);
    const unsigned average(1);
    const unsigned interval(4.0e-6); // time interval between samples
    const double toleranceRate(0.10); // 10% tolerance for measured data

    utl_IPinML iTestPinsAll(UTL_GetInternalPinML(testPinsAll));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPinsAll.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltage task with mix ganged pins");
    {
#if DUTSETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins           , value       , rtv  , tc
            // ------------------------------------------, ---------------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePinsAll    , modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePinsGang2  , FloatM(0.7) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePinsGang2  , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePinsGang2  , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePinsGang2  , FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePinsGang4  , FloatM(1.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePinsGang4  , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePinsGang4  , FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePinsGang4  , FloatM(0.01), false, 1 },
        };

        const double forceVGang2(0.7);
        const double forceVGang4(1.2);
        const double forceVRangeGang2(1.5);
        const double forceVRangeGang4(1.5);
        const double clampImaxGang2(0.2);
        const double clampImaxGang4(2.0);
        const double clampImin(-0.6);
        FloatM1D expClampIminM1D(numPinsAll, clampImin * 2);
        expClampIminM1D.SetValue(1, clampImin * 4);

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMvMiGang1_preCon_begin");
        SetupPrecondition(testPinsAll, false, false, slotIter, "DUTSetVoltageMvMiGang1");
        __TraceMarker("DUTSetVoltageMvMiGang1_preCon_end");
#if 0
        // confirm gangging status by register value
        utl_IPinML iPins3(UTL_GetInternalPinML(pins3));
        reg.setResource(iPins3.Begin()->GetTesterBusResourceItem());
        std::cout << "[debug] GANG_CFG_SET: " << std::hex << reg.read(LTXC::PHX_DPS1::SEG1::HHOG::GANG_CFG_SET) << std::dec << std::endl;
#endif
        // test
        __TraceMarker("DUTSetVoltageMvMiGang1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPinsAll, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMvMiGang1_PREP_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPinsAll, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMvMiGang1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistorGang2Val(resistorM1Ds[gang2][*ActiveSites.Begin()][0]);
        const double resistorGang4Val(resistorM1Ds[gang4][*ActiveSites.Begin()][0]);
        const double miRangeGang2Val(0.2);
        const double miRangeGang4Val(2.0);
        const double miExpectedGang2Val(forceVGang2 / resistorGang2Val);
        const double miExpectedGang4Val(forceVGang4 / resistorGang4Val);
        const double mvToleranceGang2(forceVGang2 * toleranceRate);
        const double mvToleranceGang4(forceVGang4 * toleranceRate);
        const double miToleranceGang2(miExpectedGang2Val * toleranceRate);
        const double miToleranceGang4(miExpectedGang4Val * toleranceRate);

        CHECK(CheckGateState  (testPinsAll, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPinsAll , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPinsAll , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMvMiGang1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMvMiGang1_SetTimeout_end");

        FloatM2D actMiResultM2D(numPinsAll, samples, -1000.0);
        FloatM2D expMiResultM2D(numPinsAll, samples, isSim() ? 0.0 : miExpectedGang2Val);
        expMiResultM2D.SetValue(1, FloatM1D(samples, isSim() ? 0.0 : miExpectedGang4Val));

        FloatM2D miToleranceM2D(numPinsAll, samples, miToleranceGang2);
        miToleranceM2D.SetValue(1, FloatM1D(samples, miToleranceGang4));

        FloatM1D miRangeM1D(numPinsAll, miRangeGang2Val);
        miRangeM1D.SetValue(1, miRangeGang4Val);

        const VIMeasureModeM1D modeM1D(numPinsAll, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPinsAll, samples);
        const FloatM1D     intervalM1D(numPinsAll, intervalVal);
        const UnsignedM1D miAverageM1D(numPinsAll, miAverage);

        __TraceMarker("DUTSetVoltageMvMiGang1_StartMeasure_begin");
        VI.StartMeasure(testPinsAll, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, miAverageM1D);
        CHECK_EQUAL(false, VI.Wait(testPinsAll));
        __TraceMarker("DUTSetVoltageMvMiGang1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPinsAll, 0);
        VI.ReadMeasureCount(testPinsAll, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasures_begin");
        VI.ReadMeasureSamples(testPinsAll, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(testPinsAll));
        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasures_end");
        CHECK(checkClose(testPinsAll, expMiResultM2D, actMiResultM2D, miToleranceM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPinsAll, samples, -1000.0);
        FloatM2D expMvResultM2D(numPinsAll, samples, forceVGang2);
        expMvResultM2D.SetValue(1, FloatM1D(samples, forceVGang4));

        FloatM2D mvToleranceM2D(numPinsAll, samples, mvToleranceGang2);
        mvToleranceM2D.SetValue(1, FloatM1D(samples, mvToleranceGang4));

        VI.Disconnect(testPinsAll);
        VI.SetMeasureSamples(testPinsAll, samples);
        VI.SetMeasureVRange (testPinsAll, 8.0);

        __TraceMarker("DUTSetVoltageMvMiGang1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMvMiGang1_Wait_end");
        __TraceMarker("DUTSetVoltageMvMiGang1_MeasureVSamples_begin");
        VI.MeasureVSamples(testPinsAll, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMvMiGang1_MeasureVSamples_end");

        FloatM1D forceVM1D(numPinsAll, forceVGang2);
        forceVM1D.SetValue(1, forceVGang4);
        FloatM1D forceVRangeM1D(numPinsAll, forceVRangeGang2);
        forceVRangeM1D.SetValue(1, forceVRangeGang4);
        FloatM1D clampIMaxM1D(numPinsAll, clampImaxGang2);
        clampIMaxM1D.SetValue(1, clampImaxGang4);

        CHECK(checkClose(testPinsAll, forceVM1D      , VI.GetForceV     (testPinsAll), vTolerance));
        CHECK(checkClose(testPinsAll, forceVRangeM1D , VI.GetForceVRange(testPinsAll), vTolerance));
        CHECK(checkClose(testPinsAll, clampIMaxM1D   , VI.GetClampImax  (testPinsAll), iTolerance));
        CHECK(checkClose(testPinsAll, expClampIminM1D, VI.GetClampImin  (testPinsAll), iTolerance));
        CHECK(checkClose(testPinsAll, expMvResultM2D , actMvResultM2D         , mvToleranceM2D));

        VI.Initialize(testPinsAll);
    }
}
#endif // TEST_DUTSETUP_SETVOLTAGE_MVMI_GANG_TEST

#if ENABLE_CHANGE_VOLTAGE
#if TEST_DEVICESETUP_CHANGEVOLTAGE_TEST
TEST(ChangeVoltageTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping ChangeVoltageTest: Resistor calibration test failed" << std::endl;
        return;
    }

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins("pin2");
    const PinML testPins(namePins);
    const unsigned numPins(testPins.GetNumPins());
    const double toleranceRate(0.10); // 10% tolerance for measured data

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("ChangeVoltage task inside 1.5V forceVRange");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , namePins, FloatM(0.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        const double forceV(0.9);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTChangeVoltage1_preCon_begin");
        SetupPrecondition(testPins, true, true, slotIter, "DUTChangeVoltage1");
        VI.ForceV(testPins, 1.0);
        __TraceMarker("DUTChangeVoltage1_preCon_end");

        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(testPins, 1.0 , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, 1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, 0.01, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,-0.6 , VI.GetClampImin  (testPins), iTolerance));

        // test
        __TraceMarker("DUTChangeVoltage1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTChangeVoltage1_PREP_end");

        __TraceMarker("DUTChangeVoltage1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTChangeVoltage1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistorVal(resistorM1Ds[ch2][*ActiveSites.Begin()][0]);
        const double miRangeVal(2.0);
        const double miExpectedVal(forceV / resistorVal);
        const double mvTolerance(forceV * toleranceRate);
        const double miTolerance(miExpectedVal * toleranceRate);

        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, isSim() ? 0.0 : miExpectedVal);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRangeVal, samples, intervalVal, miAverage);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(testPins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(testPins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(testPins, expMiResultM2D, actMiResultM2D, miTolerance));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actResultM2D(numPins, samples, -1000.0);
        FloatM2D expResultM2D(numPins, samples, forceV);

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 8.0);

        __TraceMarker("DUTChangeVoltage1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTChangeVoltage1_Wait_end");
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actResultM2D, expResultM2D);
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_end");

        CHECK(checkClose(testPins, forceV, VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins,   1.5 , VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins,   2.0 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,  -0.6 , VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expResultM2D, actResultM2D, mvTolerance));

        VI.Initialize(testPins);
    }
}

#endif // TEST_DEVICESETUP_CHANGEVOLTAGE_TEST
#endif

#if TEST_DEVICESETUP_CHANGECLAMP_TEST
TEST(ChangeClampTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins("pin1");
    const PinML testPins(namePins);
    const unsigned numPins(testPins.GetNumPins());
    const unsigned samples(10);
    const unsigned average(1);
    const unsigned interval(4.0e-6); // time interval between samples

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("Clamp updating");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTCurrentClamp1_preCon_begin");
        SetupPrecondition(testPins, true, true, slotIter, "DUTCurrentClamp1");
        __TraceMarker("DUTCurrentClamp1_preCon_end");
        CHECK(checkClose(testPins, 0.01, VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,-0.6 , VI.GetClampImin  (testPins), iTolerance));

        // test
        __TraceMarker("DUTCurrentClamp1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTCurrentClamp1_PREP_end");

        __TraceMarker("DUTCurrentClamp1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTCurrentClamp1_EXECUTE_end");

        // verify
        // Assume using the default values for sample rate and average count
        const double finterval(4.0e-6);
        const double settleTime(0.002);
        const double vTolerance(0.25);
        __TraceMarker("DUTCurrentClamp1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * finterval));
        __TraceMarker("DUTCurrentClamp1_SetTimeout_end");

        __TraceMarker("DUTCurrentClamp1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTCurrentClamp1_Wait_end");

        CHECK(checkClose(testPins, 2.0 , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins,-0.6 , VI.GetClampImin  (testPins), iTolerance));

        VI.Initialize(testPins);
    }
}
#endif // TEST_DEVICESETUP_CHANGECLAMP_TEST

#if TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST
TEST(VoltageNonscalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins1("pin1");
    const char* namePins2("pin2");
    const char* namePins12("pin1+pin2");
    const PinML testPins(namePins12);
    const unsigned samples(10);
    const double toleranceRate(0.10); // 10% tolerance for measured data

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("Mix of SetVoltage/SetVoltage tasks");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins      , value       , rtv  , tc
            // ------------------------------------------, ----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins1 , FloatM(4.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins1 , FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins1 , FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins1 , FloatM(0.01), false, 1 },
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , namePins2 , FloatM(0.7) , false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins2 , FloatM(0.7) , false, 1 },
#endif
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins2 , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins2 , FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins2 , FloatM(0.01), false, 1 },
        };

        const double forceV1(4.5);
        const double forceV2(0.7);
        const PinML pins1(namePins1);
        const PinML pins2(namePins2);
        const unsigned numPins(testPins.GetNumPins());

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTVoltageNonscalar1_preCon_begin");
        SetupPrecondition(pins1, false, false, slotIter, "DUTVoltageNonscalar1");
        SetupPrecondition(pins2, false, false, slotIter, "DUTVoltageNonscalar1");
        VI.ForceV    (pins1, 4.0);
        VI.SetClampsI(pins1, 0.2, 0.0);
        VI.ForceV    (pins2, 1.0);
        VI.SetClampsI(pins2, 2.0, 0.0);
        __TraceMarker("DUTVoltageNonscalar1_preCon_end");
        CHECK(checkClose(pins1, 4.0 , VI.GetForceV     (pins1), iTolerance));
        CHECK(checkClose(pins1, 6.0 , VI.GetForceVRange(pins1), iTolerance));
        CHECK(checkClose(pins1, 0.2 , VI.GetClampImax  (pins1), iTolerance));
        CHECK(checkClose(pins1,-0.6 , VI.GetClampImin  (pins1), iTolerance));
        CHECK(checkClose(pins2, 1.0 , VI.GetForceV     (pins2), iTolerance));
        CHECK(checkClose(pins2, 1.5 , VI.GetForceVRange(pins2), iTolerance));
        CHECK(checkClose(pins2, 2.0 , VI.GetClampImax  (pins2), iTolerance));
        CHECK(checkClose(pins2,-0.6 , VI.GetClampImin  (pins2), iTolerance));

        // test
        __TraceMarker("DUTVoltageNonscalar1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTVoltageNonscalar1_PREP_end");

        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistor1Val(30.0e3);
        const double resistor2Val(0.5);
        const double miRange1Val(0.01);
        const double miRange2Val(2.0);
        const double miExpected1Val(forceV1 / resistor1Val);
        const double miExpected2Val(forceV2 / resistor2Val);
        const double mvTolerance1(forceV1 * toleranceRate);
        const double mvTolerance2(forceV2 * toleranceRate);
        const double miTolerance1(miExpected1Val * toleranceRate);
        const double miTolerance2(miExpected2Val * toleranceRate);

        CHECK(CheckGateState  (testPins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(testPins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        // pin1
        FloatM2D actMiResult1M2D(numPins, samples, -1000.0);
        FloatM2D expMiResult1M2D(numPins, samples, isSim() ? 0.0 : miExpected1Val);
        expMiResult1M2D.SetValue(1, FloatM1D(samples, isSim() ? 0.0 : miExpected2Val));

        FloatM2D miToleranceM2D(numPins, samples, miTolerance1);
        miToleranceM2D.SetValue(1, FloatM1D(samples, miTolerance2));

        FloatM1D miRangeM1D(numPins, miRange1Val);
        miRangeM1D.SetValue(1, miRange2Val);

        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, intervalVal);
        const UnsignedM1D miAverageM1D(numPins, miAverage);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(testPins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, miAverageM1D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(testPins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(testPins, actMiResult1M2D, expMiResult1M2D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(testPins, expMiResult1M2D, actMiResult1M2D, miToleranceM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D expMvResultM2D(numPins, samples, forceV1);
        expMvResultM2D.SetValue(1, FloatM1D(samples, forceV2));

        FloatM2D mvToleranceM2D(numPins, samples, mvTolerance1);
        mvToleranceM2D.SetValue(1, FloatM1D(samples, mvTolerance2));

        VI.Disconnect(testPins);
        VI.SetMeasureSamples(testPins, samples);
        VI.SetMeasureVRange (testPins, 8.0);

        __TraceMarker("DUTChangeVoltage1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTChangeVoltage1_Wait_end");
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_begin");
        VI.MeasureVSamples(testPins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_end");

        FloatM1D forceVM1D(numPins, forceV1);
        forceVM1D.SetValue(1, forceV2);
        FloatM1D forceVRangeM1D(numPins, 6.0);
        forceVRangeM1D.SetValue(1, 1.5);
        FloatM1D clampIMaxM1D(numPins, 0.01);
        clampIMaxM1D.SetValue(1, 2.0);
        FloatM1D clampIMinM1D(numPins, -0.6);

        CHECK(checkClose(testPins, forceVM1D     , VI.GetForceV     (testPins), vTolerance));
        CHECK(checkClose(testPins, forceVRangeM1D, VI.GetForceVRange(testPins), vTolerance));
        CHECK(checkClose(testPins, clampIMaxM1D  , VI.GetClampImax  (testPins), iTolerance));
        CHECK(checkClose(testPins, clampIMinM1D  , VI.GetClampImin  (testPins), iTolerance));
        CHECK(checkClose(testPins, expMvResultM2D, actMvResultM2D         , mvToleranceM2D));

        VI.Initialize(testPins);
    }
}
#endif // TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST

#if TEST_DEVICESETUP_VOLTAGE_NONSCALAR_GANG_TEST
TEST(VoltageNonscalarGangTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping VoltageNonscalarGangTest: Resistor calibration test failed" << std::endl;
        return;
    }

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePinsGang2("pin3");
    const char* namePinsGang4("pin5");
    const char* namePinsAll("pin3+pin5");
    const PinML testPinsGang2(namePinsGang2);
    const PinML testPinsGang4(namePinsGang4);
    const PinML pins(namePinsAll);
    const unsigned samples(10);
    const double toleranceRate(0.10); // 10% tolerance for measured data

    utl_IPinML iTestPinsAll(UTL_GetInternalPinML(pins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPinsAll.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("Mix of SetVoltage/SetVoltage tasks with ganged pins");
    {
#if DUTSETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins          , value       , rtv  , tc
            // ------------------------------------------, --------------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePinsGang2 , FloatM(0.7) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePinsGang2 , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePinsGang2 , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePinsGang2 , FloatM(0.01), false, 1 },
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , namePinsGang4 , FloatM(1.4) , false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePinsGang4 , FloatM(1.4) , false, 1 },
#endif
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePinsGang4 , FloatM(1.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePinsGang4 , FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePinsGang4 , FloatM(0.01), false, 1 },
        };

        const double forceVGang2(0.7);
        const double forceVGang4(1.4);
        const double forceVRangeGang2(1.5);
        const double forceVRangeGang4(1.5);
        const double clampImaxGang2(0.2);
        const double clampImaxGang4(2.0);
        const double clampImin(-0.6);
        const unsigned numPins(pins.GetNumPins());
        FloatM1D clampIMinM1D(numPins, clampImin * 2);
        clampIMinM1D.SetValue(1, clampImin * 4);

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTVoltageNonscalar1_preCon_begin");
        SetupPrecondition(testPinsGang2, false, false, slotIter, "DUTVoltageNonscalar1");
        SetupPrecondition(testPinsGang4, false, false, slotIter, "DUTVoltageNonscalar1");
        VI.ForceV    (pins, 1.0);
        VI.SetClampsI(testPinsGang2, 0.01 * 2, 0.01);
        VI.SetClampsI(testPinsGang4, 0.01 * 4, 0.01);
        __TraceMarker("DUTVoltageNonscalar1_preCon_end");
        CHECK(checkClose(testPinsGang2, 1.0 , VI.GetForceV     (testPinsGang2), iTolerance));
        CHECK(checkClose(testPinsGang2, 1.5 , VI.GetForceVRange(testPinsGang2), iTolerance));
        CHECK(checkClose(testPinsGang2, 0.02, VI.GetClampImax  (testPinsGang2), iTolerance));
        CHECK(checkClose(testPinsGang2,-1.2 , VI.GetClampImin  (testPinsGang2), iTolerance));
        CHECK(checkClose(testPinsGang4, 1.0 , VI.GetForceV     (testPinsGang4), iTolerance));
        CHECK(checkClose(testPinsGang4, 1.5 , VI.GetForceVRange(testPinsGang4), iTolerance));
        CHECK(checkClose(testPinsGang4, 0.04, VI.GetClampImax  (testPinsGang4), iTolerance));
        CHECK(checkClose(testPinsGang4,-2.4 , VI.GetClampImin  (testPinsGang4), iTolerance));

        // test
        __TraceMarker("DUTVoltageNonscalar1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTVoltageNonscalar1_PREP_end");

        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistorGang2Val(resistorM1Ds[gang2][*ActiveSites.Begin()][0]);
        const double resistorGang4Val(resistorM1Ds[gang4][*ActiveSites.Begin()][0]);
        const double miRangeGang2Val(0.2);
        const double miRangeGang4Val(2.0);
        const double miExpectedGang2Val(forceVGang2 / resistorGang2Val);
        const double miExpectedGang4Val(forceVGang4 / resistorGang4Val);
        const double mvToleranceGang2(forceVGang2 * toleranceRate);
        const double mvToleranceGang4(forceVGang4 * toleranceRate);
        const double miToleranceGang2(miExpectedGang2Val * toleranceRate);
        const double miToleranceGang4(miExpectedGang4Val * toleranceRate);

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        // pin1
        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, isSim() ? 0.0 : miExpectedGang2Val);
        expMiResultM2D.SetValue(1, FloatM1D(samples, isSim() ? 0.0 : miExpectedGang4Val));

        FloatM2D miToleranceM2D(numPins, samples, miToleranceGang2);
        miToleranceM2D.SetValue(1, FloatM1D(samples, miToleranceGang4));

        FloatM1D miRangeM1D(numPins, miRangeGang2Val);
        miRangeM1D.SetValue(1, miRangeGang4Val);

        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, intervalVal);
        const UnsignedM1D miAverageM1D(numPins, miAverage);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, miAverageM1D);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(pins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(pins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, miToleranceM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D expMvResultM2D(numPins, samples, forceVGang2);
        expMvResultM2D.SetValue(1, FloatM1D(samples, forceVGang4));

        FloatM2D mvToleranceM2D(numPins, samples, mvToleranceGang2);
        mvToleranceM2D.SetValue(1, FloatM1D(samples, mvToleranceGang4));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, 8.0);

        __TraceMarker("DUTChangeVoltage1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTChangeVoltage1_Wait_end");
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_end");

        FloatM1D forceVM1D(numPins, forceVGang2);
        forceVM1D.SetValue(1, forceVGang4);
        FloatM1D forceVRangeM1D(numPins, forceVRangeGang2);
        forceVRangeM1D.SetValue(1, forceVRangeGang4);
        FloatM1D clampIMaxM1D(numPins, clampImaxGang2);
        clampIMaxM1D.SetValue(1, clampImaxGang4);

        CHECK(checkClose(pins, forceVM1D     , VI.GetForceV     (pins), vTolerance));
        CHECK(checkClose(pins, forceVRangeM1D, VI.GetForceVRange(pins), vTolerance));
        CHECK(checkClose(pins, clampIMaxM1D  , VI.GetClampImax  (pins), iTolerance));
        CHECK(checkClose(pins, clampIMinM1D  , VI.GetClampImin  (pins), iTolerance));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D         , mvToleranceM2D));

        VI.Initialize(pins);
    }
}
#endif // TEST_DUTSETUP_VOLTAGE_NONSCALAR_GANG_TEST

#if TEST_DEVICESETUP_REMOVE_SUPPLY_TEST
TEST(RemoveSupplyTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping RemoveSupplyTest: Resistor calibration test failed" << std::endl;
        return;
    }

    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const char* namePins("pin1");
    const PinML testPins(namePins);
    const unsigned numPins(testPins.GetNumPins());
    const unsigned samples(10);
    const unsigned average(1);
    const unsigned interval(4.0e-6); // time interval between samples
    const double toleranceRate(0.10); // 10% tolerance for measured data

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("RemoveSupply task from state7");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins      , value       , rtv  , tc
            // ------------------------------------------, ----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      , namePins  , UTL_VOID    , false, 1 },
        };

        const double forceV(0.0);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTRemoveSupply1_preCon_begin");
        SetupPrecondition(testPins,  true,  true, slotIter, "DUTRemoveSupply1");
        VI.ForceV    (testPins, 0.5);
        VI.SetClampsI(testPins, 0.2, 0.0);
        __TraceMarker("DUTRemoveSupply1_preCon_end");

        // test
        __TraceMarker("DUTRemoveSupply1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTRemoveSupply1_PREP_end");

        __TraceMarker("DUTRemoveSupply1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(testPins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTRemoveSupply1_EXECUTE_end");

        // verify
        const unsigned samples(10);
        const unsigned miAverage(10);
        const double intervalVal(4.0e-6);
        const double settleTime(0.002);
        const double resistorVal(resistorM1Ds[ch1][*ActiveSites.Begin()][0]);
        const double miRangeVal(0.01);
        const double miExpectedVal(forceV / resistorVal);

        CHECK(CheckGateState  (testPins, VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(testPins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(testPins, VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(checkClose      (testPins, 0.0, VI.GetForceV(testPins), vTolerance));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * miAverage * intervalVal));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        // pin1
        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, isSim() ? 0.0 : miExpectedVal);

        const FloatM2D  miToleranceM2D(numPins, samples, iTolerance);
        const FloatM1D      miRangeM1D(numPins, miRangeVal);
        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, intervalVal);
        const UnsignedM1D miAverageM1D(numPins, miAverage);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(testPins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, miAverageM1D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(testPins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(testPins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(testPins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(testPins, expMiResultM2D, actMiResultM2D, miToleranceM2D));

        VI.Initialize(testPins);
    }
}
#endif // TEST_DEVICESETUP_REMOVE_SUPPLY_TEST

#if TEST_DEVICESETUP_STABILITY_TEST
TEST(StabilityTest)
{
    using namespace UT_DEBUG;
    PrintTestName();

    const bool enableSamples(false); // true: use VI.MeasureISamples(), false: use VI.MeasureIAverage()
    const double &forceDelay(0.001);
    const double &extraDelay(0.0);
    const unsigned samplesCount(200);
    const PinML pins1("pin1"); // 30K Ohm
    const PinML pins2("pin2"); // 0.5 Ohm

    subTestHeader("MIRange_8A");
    {
        // FV=1.5V, RLoad=0.5 Ohm, ExpMI = 7A, MIRange = 8A
        std::cout << "[debug] FV=1.4V, RLoad=0.5 Ohm, ExpMI = 2.8A, MIRange = 8A, extraDelay=" << extraDelay << "\n";
        if (enableSamples) {
            RunMeasureISamples(pins2, 1.4, 1.5, 2.8, 2.8, 8.0, extraDelay, samplesCount, "8A");
        } else {
            RunMeasureIAverage(pins2, 1.4, 1.5, 2.8, 2.8, 8.0, extraDelay, 1, 5, "8A");
        }
    }

    subTestHeader("MIRange_2A");
    {
        // FV=0.9V, RLoad=0.5 Ohm, ExpMI = 1.8A, MIRange = 2A
        std::cout << "[debug] FV=0.9V, RLoad=0.5 Ohm, ExpMI = 1.8A, MIRange = 2A, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins2, 0.9, 1.5, 1.8, 1.8, 2.0, extraDelay, samplesCount, "2A");
        } else {
            RunMeasureIAverage(pins2, 0.9, 1.5, 1.8, 1.8, 2.0, extraDelay, 1, 5, "2A");
        }
    }

    subTestHeader("MIRange_200mA");
    {
        // FV=90 mV, RLoad=0.5 Ohm, ExpMI = 180 mA, MIRange = 200mA
        std::cout << "[debug] FV=90 mV, RLoad=0.5 Ohm, ExpMI = 180 mA, MIRange = 200mA, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins2, 90e-3, 1.5, 180e-3, 180e-3, 200e-3, extraDelay, samplesCount, "200mA");
        } else {
            RunMeasureIAverage(pins2, 90e-3, 1.5, 180e-3, 180e-3, 200e-3, extraDelay, 1, 5, "200mA");
        }
    }

    subTestHeader("MIRange_20mA");
    {
        // FV=9 mV, RLoad=0.5 Ohm, ExpMI = 18 mA, MIRange = 20mA
        std::cout << "[debug] FV=9 mV, RLoad=0.5 Ohm, ExpMI = 18 mA, MIRange = 20mA, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins2, 9e-3, 1.5, 18e-3, 18e-3, 20e-3, extraDelay, samplesCount, "20mA");
        } else {
            RunMeasureIAverage(pins2, 9e-3, 1.5, 18e-3, 18e-3, 20e-3, extraDelay, 1, 5, "20mA");
        }
    }

    // skip MIRange=2mA to keep the same with DPS1x FUT behavior
    subTestHeader("MIRange_2mA");
    if (0) {
        // FV=1 mV, RLoad=0.5 Ohm, ExpMI = 2 mA, MIRange = 2mA
        std::cout << "[debug] FV=1 mV, RLoad=0.5 Ohm, ExpMI = 2 mA, MIRange = 2mA, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins2, 1e-3, 1.5, 2.6e-3, 2e-3, 2e-3, extraDelay, samplesCount, "2mA");
        } else {
            RunMeasureIAverage(pins2, 1e-3, 1.5, 2.6e-3, 2e-3, 2e-3, extraDelay, 1, 5, "2mA");
        }
    }

    subTestHeader("MIRange_200uA");
    {
        // FV=5V, RLoad=30K Ohm, ExpMI = 167uA, MIRange = 200uA
        std::cout << "[debug] FV=5V, RLoad=30K Ohm, ExpMI = 167uA, MIRange = 200uA, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins1, 5.0, 6.0, 210e-6, 167e-6, 200e-6, extraDelay, samplesCount, "200uA");
        } else {
            RunMeasureIAverage(pins1, 5.0, 6.0, 210e-6, 167e-6, 200e-6, extraDelay, 1, 5, "200uA");
        }
    }

    subTestHeader("MIRange_20uA");
    {
        // FV=0.5V, RLoad=30K Ohm, ExpMI = 16.7uA, MIRange = 20uA
        std::cout << "[debug] FV=0.5V, RLoad=30K Ohm, ExpMI = 16.7uA, MIRange = 20uA, extraDelay=" << extraDelay << "\n";

        if (enableSamples) {
            RunMeasureISamples(pins1, 0.5, 1.5, 21e-6, 16.7e-6, 20e-6, extraDelay, samplesCount, "20uA");
        } else {
            RunMeasureIAverage(pins1, 0.5, 1.5, 21e-6, 16.7e-6, 20e-6, extraDelay, 1, 5, "20uA");
        }
    }
}
#endif // TEST_DEVICESETUP_STABILITY_TEST
