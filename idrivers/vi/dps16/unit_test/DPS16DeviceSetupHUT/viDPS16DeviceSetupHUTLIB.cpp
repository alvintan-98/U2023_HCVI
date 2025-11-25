//-----------------------------------------------------------------------------
// VI viDPS16DeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Device Setup in the DPS16 driver.
// Requires a tester with at least 1 DPS16 board, in order to pass.
// The viDPS16DeviceSetupHUT.una file must be adjusted to match the DPS16 board in the
// particular tester.
//
// Since only one pin group to be gangged by 2 group, this is a 1 site program.
//
//   Diamondx        Unison           Resistor
//   Channels        Channels         Values
//   --------------------------------------------------------
//   {0,1}           {1,2}            50 Ohms (ganged by 2)
//   2               3                3.9M Ohms
//   4               5                22M Ohms
//   7               8                2 Ohms
//   8               9                499 Ohms
//   10              11               5.1K Ohms
//   12              13               510K Ohms
//   15              16               10 Ohms
//
//   Pins            Unison Channels
//   ----------------------------------
//   pin1            1
//   pin3            3
//   pin5            5
//
//   PinGroups   Pins
//   ----------------------------------
//   pgGang2     pin1
//   pgNonGang   pin3+pin5
//   pgAll       pin1+pin3+pin5
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLViSupport.h>
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include <limits>
#include "cosmlib/autolog/AutoLog.h"
#include "XDB/Phoenix/derived/registers/DPS16.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/TesterBusIf.h"
#include "DPS16.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "unit_test/UnitTestDebug.h"

#define ENABLE_CHANGE_VOLTAGE 0
#define ENABLE_CHANGE_CURRENT 0

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
// using namespace LTXC::PHX_DPS16::SEG1;
// using namespace LTXC::PHX_DPS16::SEG1::CPID;

// #define DEVICESETUP_SIMTRACE 1

#define TEST_LOADBOARDCHECK                          1
#define ENABLE_CalibrateResistors                    1
#define TEST_SETUPINFO                               1
#define TEST_DEVICESETUP_SETVOLTAGE_MV_TEST          1
#define TEST_DEVICESETUP_SETVOLTAGE_MI_TEST          1
#define TEST_DEVICESETUP_SETVOLTAGE_MVMI_GANG_TEST   1
#define TEST_DEVICESETUP_CHANGEVOLTAGE_TEST          1
#define TEST_DEVICESETUP_CHANGECLAMP_TEST            1
#define TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST      1
#define TEST_DEVICESETUP_REMOVE_SUPPLY_TEST          1

#define ARRAYSIZE(_ary) (sizeof(_ary) / sizeof(_ary[0]))

//-----------------------------------------------------------------------------
// constant values
//-----------------------------------------------------------------------------
const unsigned MAX_RESOURCES_PER_BOARD_DPS1(16);
const unsigned GANGED_CHANNELS_MAX(8);

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    constexpr double FORCEV_DEF(DPS16_VFORCE_MIN);
    constexpr double CLAMPI_MIN(0.0);
    constexpr double RESISTOR_GANG2_CH1(48.4437);
    constexpr double RESISTOR_NONGANG_CH3(3.9e6);
    constexpr double RESISTOR_NONGANG_CH5(22.0e6);
    constexpr double RESISTOR_NONGANG_CH8(2.0);
    constexpr double RESISTOR_NONGANG_CH9(491.3195);

    constexpr bool DisableModelDriverCalls = false; // set true to disable driver calls, used for UT debugging
    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    unsigned uniqueID = 0;

    // Global pin declaration
    PinML pin1("pin1"), pin9("pin9");
    PinML pinsAll("pgAll");

    //--------------------------------------------------------------------------------
    // This section is for resistors calibration
    //--------------------------------------------------------------------------------

    // these resistor values are calculated using the CalibrateResistors test and taking average of all
    // resistors of finger boards in the PPMU fixture.
    const double r_ch1_gang2(RESISTOR_GANG2_CH1); // ideal 50 Ohms
    const double r_ch9(RESISTOR_NONGANG_CH9);  // ideal 499 Ohms
    enum { ch1_gang2 = 0, ch9 = 1, sqaResSize = 2 };

    const char* sqaResPgs[sqaResSize] = { "pin1", "pin9" };
    // The resistor values calculated by dividing a forced voltage by a measured current in the CalibrateResistors test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[sqaResSize];
    FloatM1D resistorM1Ds[sqaResSize];
    bool resistorCalFail(false);
    const double percent(0.10);   // 10% of expected measured value
    const double measDelay(10e-6); // 10us
    const int _sample(10);

    // setenv DPS16_DEVICE_SETUP_HUT_DBG "CalibrateResistors ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("DPS16_DEVICE_SETUP_HUT_DBG"));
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

    double GetTolerance(const double expected) {
        return expected * 0.1; // 10% of expected value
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
        FloatM1D tolValueM1D(pins.GetNumPins(), GetTolerance(expValue));
        return UT_DEBUG::checkClose(pins, expValueM1D, actValueM1D, tolValueM1D);
    }

    bool CheckCurrentClamp(const UTL::PinML &pins, double expMax, double expMin)
    {
        const unsigned numPins(pins.GetNumPins());
        FloatM1D minClampM1D(VI.GetClampImin(pins));
        FloatM1D maxClampM1D(VI.GetClampImax(pins));
        FloatM1D minToleranceM1D(numPins, GetTolerance(expMin));
        FloatM1D maxToleranceM1D(numPins, GetTolerance(expMax));
        return UT_DEBUG::checkClose(pins, FloatM1D(numPins, expMax), maxClampM1D, minToleranceM1D) &&
               UT_DEBUG::checkClose(pins, FloatM1D(numPins, expMin), minClampM1D, maxToleranceM1D) ;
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
            VI.ForceV(pins, FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));

            CHECK_CLOSE(FORCEV_DEF, VI.GetForceV(pins), GetTolerance(FORCEV_DEF));
        } else if (!gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));

            CHECK_CLOSE(FORCEV_DEF, VI.GetForceV(pins), GetTolerance(FORCEV_DEF));
        } else if (gate && !mode) {
            VI.Initialize(pins);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, 0.0);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));

            CHECK_CLOSE(0.0, VI.GetForceV(pins), GetTolerance(0.0));
        } else if (gate && mode) {
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pins, VI_GATE_ON);
            VI.ForceV(pins, FORCEV_DEF);
            TIME.WaitForAllDelays(); // flush the system queue delay
            CHECK_EQUAL(VI_GATE_ON     , VI.GetGateState  (pins));
            CHECK_EQUAL(VI_TO_DUT      , VI.GetConnectPath(pins));
            CHECK_EQUAL(VI_FORCE_V     , VI.GetForceType  (pins));

            CHECK_CLOSE(FORCEV_DEF, VI.GetForceV(pins), GetTolerance(FORCEV_DEF));
        }

        if (task && sprintf(buf, "%s_PreCondition_State%d.end", task, state) ) {
            iter.getRegisterBus().tracerMark(buf);
        }
    }

    //--------------------------------------------------------------------------------
    // This section has the utility functions for the test tracing
    //--------------------------------------------------------------------------------

    //--------------------------------------------------------------------------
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
} // namespace

// ---------------------------------------------------------------------------

#if TEST_LOADBOARDCHECK
TEST(LoadBoardCheck)
{
    PrintTestName();
    // TestMsg tm();

    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture

    // initialize resistor values
    for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {

        // initiaize resistor default values
        FloatM1D resistorM1D(1);
        switch (resIdx) {
        case 0:
            resistorM1D = r_ch1_gang2;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 1:
            resistorM1D = r_ch9;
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

    const double resExpects[sqaResSize] = { r_ch1_gang2, r_ch9 };
    const double vForces   [sqaResSize] = { 4.0, 1.0 };
    const double vRanges   [sqaResSize] = { 6.0, 1.5 };
    const double miRanges  [sqaResSize] = { 0.01, 2.0 };

    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    IntS dlogMinorID = 1000;

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    VI.Force(pins, VI_FORCE_V, 0.0, DPS16_VFORCE_RANGE, DPS16_ICLAMP_MAX);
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
        VI.Force(resPins, VI_FORCE_V, 0.0, vRange, DPS16_ICLAMP_MAX);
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

        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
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
        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, iZeroRefM1D, utlVoidM1D);

        // Clamp/Force setup
        VI.Force(resPins, VI_FORCE_V, vForce, vRange, DPS16_ICLAMP_MAX);

        // start a voltage measure for vMeas on test point
        VI.StartMeasure(
            resPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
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
        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, unsignedResults);
        VI.ReadMeasureAverage(resPins, iMeasM1D, utlVoidM1D);

        if (isSim()) {
            vMeasM1D = vForce;
            iMeasM1D = vForce / resExpect;
            // make simulated value different from expect
            resistorM1D = (vMeasM1D - vZeroRefM1D) / (iMeasM1D - iZeroRefM1D) + 0.1;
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

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins("pgNonGang");
    const PinML testPins(namePins);

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltage task from state1 with 6.0V forceVRange");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePins, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(3.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double forceV(3.9);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(0.01);
        constexpr double clampImin(CLAMPI_MIN);
        constexpr double mvRangeVal(4.0);
        const PinML pins(namePins);
        const unsigned numPins(pins.GetNumPins());
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State1_preCon_begin");
        SetupPrecondition(pins, false, false, slotIter, "DUTSetVoltageMv_State1");
        __TraceMarker("DUTSetVoltageMv_State1_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State1_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State1_EXECUTE_end");

        // verify volage (use VI.Disconnect)
        FloatM2D expMvResultM2D(numPins, samples, forceV);
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D tolMvResultM2D(numPins, samples, GetTolerance(forceV));

        // Assume using the default values for sample rate and average count
        __TraceMarker("DUTSetVoltageMv_State1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMv_State1_SetTimeout_end");

        CHECK(CheckGateState  (pins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins, VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeVal);

        __TraceMarker("DUTSetVoltageMv_State1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State1_Wait_end");

        __TraceMarker("DUTSetVoltageMv_State1_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMv_State1_MeasureVSamples_end");

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(1.3) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(2.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double forceV(1.3);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(2.0);
        constexpr double clampImin(CLAMPI_MIN);
        constexpr double mvRangeVal(4.0);
        const PinML pins(namePins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State3_preCon_begin");
        SetupPrecondition(pins, false, true, slotIter, "DUTSetVoltageMv_State3");
        __TraceMarker("DUTSetVoltageMv_State3_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State3_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State3_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State3_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State3_EXECUTE_end");

        // verify

        FloatM2D actMvResultM2D(pins.GetNumPins(), samples, -1000.0);
        FloatM2D expMvResultM2D(pins.GetNumPins(), samples, forceV);
        FloatM2D tolMvResultM2D(pins.GetNumPins(), samples, GetTolerance(forceV));

        // Assume using the default values for sample rate and average count
        __TraceMarker("DUTSetVoltageMv_State3_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMv_State3_SetTimeout_end");

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeVal);

        __TraceMarker("DUTSetVoltageMv_State3_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State3_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State3_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMv_State3_MeasureVSamples_end");

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(4.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.2) , false, 1 },
        };

        constexpr double forceV(4.5);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(0.2);
        constexpr double clampImin(CLAMPI_MIN);
        constexpr double mvRangeVal(8.0);
        const PinML pins(namePins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State5_preCon_begin");
        SetupPrecondition(pins, true, false, slotIter, "DUTSetVoltageMv_State5");
        __TraceMarker("DUTSetVoltageMv_State5_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State5_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State5_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State5_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State5_EXECUTE_end");

        // verify
        FloatM2D actMvResultM2D(pins.GetNumPins(), samples, -1000.0);
        FloatM2D expMvResultM2D(pins.GetNumPins(), samples, forceV);
        FloatM2D tolMvResultM2D(pins.GetNumPins(), samples, GetTolerance(forceV));

        // Assume using the default values for sample rate and average count
        __TraceMarker("DUTSetVoltageMv_State5_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMv_State5_SetTimeout_end");

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeVal);

        __TraceMarker("DUTSetVoltageMv_State5_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State5_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State5_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMv_State5_MeasureVSamples_end");

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(5.5) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double forceV(5.5);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(0.2);
        constexpr double clampImin(CLAMPI_MIN);
        constexpr double mvRangeVal(8.0);
        const PinML pins(namePins);
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMv_State7_preCon_begin");
        SetupPrecondition(pins, true, true, slotIter, "DUTSetVoltageMv_State7");
        __TraceMarker("DUTSetVoltageMv_State7_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMv_State7_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMv_State7_PREP_end");

        __TraceMarker("DUTSetVoltageMv_State7_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMv_State7_EXECUTE_end");

        // verify
        FloatM2D actMvResultM2D(pins.GetNumPins(), samples, -1000.0);
        FloatM2D expMvResultM2D(pins.GetNumPins(), samples, forceV);
        FloatM2D tolMvResultM2D(pins.GetNumPins(), samples, GetTolerance(forceV));

        // Assume using the default values for sample rate and average count
        __TraceMarker("DUTSetVoltageMv_State7_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMv_State7_SetTimeout_end");

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeVal);

        __TraceMarker("DUTSetVoltageMv_State7_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMv_State7_Wait_end");
        __TraceMarker("DUTSetVoltageMv_State7_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTSetVoltageMv_State7_MeasureVSamples_end");

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins("pgNonGang");
    const PinML testPins(namePins);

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
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins, FloatM(3.9) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.01), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double forceV(3.9);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(0.01);
        constexpr double clampImin(CLAMPI_MIN);
        double resistorVal(resistorM1Ds[ch9][*ActiveSites.Begin()][0]);
        const double miExpectedVal(isSim() ? 0.0 : (forceV / resistorVal));
        const double miRangeVal(0.01);
        const double mvRangeVal(4.0);
        const PinML pins(namePins);
        const unsigned numPins(pins.GetNumPins());
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMi1_preCon_begin");
        SetupPrecondition(pins, false, false, slotIter, "DUTSetVoltageMi1");
        __TraceMarker("DUTSetVoltageMi1_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMi1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMi1_PREP_end");

        __TraceMarker("DUTSetVoltageMi1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMi1_EXECUTE_end");

        // verify
        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        const FloatM1D    miRangeM1D (numPins, miRangeVal);
        const UnsignedM1D samplesM1D (numPins, samples);
        const FloatM1D    intervalM1D(numPins, interval);
        const UnsignedM1D averageM1D (numPins, average);
        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, miExpectedVal);
        FloatM2D tolMiResultM2D(numPins, samples, GetTolerance(miExpectedVal));

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, VIMeasureModeM1D(numPins, VI_MEASURE_SAMPLES), miRangeM1D, samplesM1D, intervalM1D, averageM1D);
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
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, tolMiResultM2D));

        VI.Initialize(pins);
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

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePinsGang2("pgGang2"); // ganged by 2 pins
    const char* namePinsAll("pgGang2");
    const PinML testPins(namePinsAll);

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltage task with ganged pins");
    {
#if DUTSETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins         , value       , rtv  , tc
            // ------------------------------------------, -------------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , namePinsGang2, modeRemote  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePinsGang2, FloatM(4.4) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePinsGang2, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePinsGang2, FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePinsGang2, FloatM(0.01), false, 1 },
        };

        constexpr double forceVGang2(4.4);
        constexpr double forceVRangeGang2(6.0);
        constexpr double clampImaxGang2(0.2);
        constexpr double clampIminGang2(CLAMPI_MIN);
        double resistorGang2Val(resistorM1Ds[ch1_gang2][*ActiveSites.Begin()][0]);
        const double miExpectedGang2Val(isSim() ? 0.0 : (forceVGang2 / resistorGang2Val));
        const double mvRangeGang2Val(8.0);
        const double miRangeGang2Val(0.2);
        const PinML pins(namePinsAll);
        const unsigned numPins(pins.GetNumPins());
        FloatM1D expClampIminM1D(numPins, clampIminGang2 * 2);
        FloatM1D tolClampIminM1D(numPins, GetTolerance(clampIminGang2 * 2));

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTSetVoltageMvMiGang1_preCon_begin");
        SetupPrecondition(pins, false, false, slotIter, "DUTSetVoltageMvMiGang1");
        __TraceMarker("DUTSetVoltageMvMiGang1_preCon_end");

        // test
        __TraceMarker("DUTSetVoltageMvMiGang1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTSetVoltageMvMiGang1_PREP_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTSetVoltageMvMiGang1_EXECUTE_end");

        // verify
        CHECK(CheckGateState  (pins, VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins, VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins, VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMvMiGang1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMvMiGang1_SetTimeout_end");

        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, miExpectedGang2Val);
        FloatM2D tolMiResultM2D(numPins, samples, GetTolerance(miExpectedGang2Val));
        FloatM1D miRangeM1D(numPins, miRangeGang2Val);

        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, interval);
        const UnsignedM1D   averageM1D(numPins, average);

        __TraceMarker("DUTSetVoltageMvMiGang1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, averageM1D);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMvMiGang1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(numPins, 0);
        VI.ReadMeasureCount(pins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasures_begin");
        VI.ReadMeasureSamples(pins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMvMiGang1_ReadMeasures_end");
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, tolMiResultM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D expMvResultM2D(numPins, samples, forceVGang2);
        FloatM2D tolMvResultM2D(numPins, samples, GetTolerance(forceVGang2));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeGang2Val);

        __TraceMarker("DUTSetVoltageMvMiGang1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTSetVoltageMvMiGang1_Wait_end");
        __TraceMarker("DUTSetVoltageMvMiGang1_MeasureVSamples_begin");
#if ENABLE_CHANGE_VOLTAGE
        VI.MeasureVSamples(pins, actMvResultM2D, isSim() ? FloatM2D(numPins, samples, 0.0) : expMvResultM2D);
#else
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
#endif
        __TraceMarker("DUTSetVoltageMvMiGang1_MeasureVSamples_end");

        FloatM1D expForceVM1D     (numPins, forceVGang2);
        FloatM1D expForceVRangeM1D(numPins, forceVRangeGang2);
        FloatM1D expClampIMaxM1D  (numPins, clampImaxGang2);
        FloatM1D tolForceVM1D     (numPins, GetTolerance(forceVGang2));
        FloatM1D tolForceVRangeM1D(numPins, GetTolerance(forceVRangeGang2));
        FloatM1D tolClampIMaxM1D  (numPins, GetTolerance(clampImaxGang2));

        CHECK(checkClose(pins, expForceVM1D     , VI.GetForceV     (pins), tolForceVM1D));
        CHECK(checkClose(pins, expForceVRangeM1D, VI.GetForceVRange(pins), tolForceVRangeM1D));
        CHECK(checkClose(pins, expClampIMaxM1D  , VI.GetClampImax  (pins), tolClampIMaxM1D));
        CHECK(checkClose(pins, expClampIminM1D  , VI.GetClampImin  (pins), tolClampIminM1D));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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

    constexpr unsigned samples(10);
    constexpr unsigned average(1);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins("pgNonGang");
    const PinML testPins(namePins);

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("ChangeVoltage task inside 6.0V forceVRange");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , namePins, FloatM(5.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins, FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double forceV(5.0);
        constexpr double forceVRange(6.0);
        constexpr double clampImax(0.02);
        constexpr double clampImin(CLAMPI_MIN);
        double resistorVal(resistorM1Ds[ch9][*ActiveSites.Begin()][0]);
        const double miExpectedVal(isSim() ? 0.0 : (forceV / resistorVal));
        const double mvRangeVal(8.0);
        const double miRangeVal(0.02);
        const PinML pins(namePins);
        const unsigned numPins(pins.GetNumPins());
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTChangeVoltage1_preCon_begin");
        SetupPrecondition(pins, true, true, slotIter, "DUTChangeVoltage1");
        VI.ForceV(pins, 1.0);
        __TraceMarker("DUTChangeVoltage1_preCon_end");

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));
        CHECK(checkClose(pins,       1.0 , VI.GetForceV     (pins), GetTolerance(1.0       )));
        CHECK(checkClose(pins,       6.0 , VI.GetForceVRange(pins), GetTolerance(6.0       )));
        CHECK(checkClose(pins,       0.01, VI.GetClampImax  (pins), GetTolerance(0.01      )));
        CHECK(checkClose(pins, CLAMPI_MIN, VI.GetClampImin  (pins), GetTolerance(CLAMPI_MIN)));

        // test
        __TraceMarker("DUTChangeVoltage1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTChangeVoltage1_PREP_end");

        __TraceMarker("DUTChangeVoltage1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTChangeVoltage1_EXECUTE_end");

        // verify
        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, miExpectedVal);
        FloatM2D tolMiResultM2D(numPins, samples, GetTolerance(miExpectedVal));

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRangeVal, samples, interval, average);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMi1_StartMeasure_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_begin");
        UnsignedM1D actMiCountM1D(pins.GetNumPins(), 0);
        VI.ReadMeasureCount(pins, actMiCountM1D, samples);
        CHECK_EQUAL(samples, actMiCountM1D);
        __TraceMarker("DUTSetVoltageMi1_ReadMeasureCount_end");

        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_begin");
        VI.ReadMeasureSamples(pins, actMiResultM2D, expMiResultM2D);
        CHECK_EQUAL(false, VI.Wait(pins));
        __TraceMarker("DUTSetVoltageMi1_ReadMeasures_end");
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, tolMiResultM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D expMvResultM2D(numPins, samples, forceV);
        FloatM2D tolMvResultM2D(numPins, samples, GetTolerance(forceV));

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeVal);

        __TraceMarker("DUTChangeVoltage1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTChangeVoltage1_Wait_end");
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_end");

        CHECK(checkClose(pins, forceV     , VI.GetForceV     (pins), GetTolerance(forceV     )));
        CHECK(checkClose(pins, forceVRange, VI.GetForceVRange(pins), GetTolerance(forceVRange)));
        CHECK(checkClose(pins, clampImax  , VI.GetClampImax  (pins), GetTolerance(clampImax  )));
        CHECK(checkClose(pins, clampImin  , VI.GetClampImin  (pins), GetTolerance(clampImin  )));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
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

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins("pgNonGang");
    const PinML testPins(namePins);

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
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins, FloatM(1.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins, FloatM(0.01), false, 1 },
        };

        constexpr double clampImax(1.8);
        constexpr double clampImin(CLAMPI_MIN);
        const PinML pins(namePins);
        const unsigned numPins(pins.GetNumPins());
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTCurrentClamp1_preCon_begin");
        SetupPrecondition(pins, true, true, slotIter, "DUTCurrentClamp1");
        VI.ForceV(pins, 2.0);
        __TraceMarker("DUTCurrentClamp1_preCon_end");
        CHECK(checkClose(pins,       0.01, VI.GetClampImax  (pins), GetTolerance(0.01      )));
        CHECK(checkClose(pins, CLAMPI_MIN, VI.GetClampImin  (pins), GetTolerance(CLAMPI_MIN)));

        // test
        __TraceMarker("DUTCurrentClamp1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTCurrentClamp1_PREP_end");

        __TraceMarker("DUTCurrentClamp1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTCurrentClamp1_EXECUTE_end");

        // verify
        // Assume using the default values for sample rate and average count
        __TraceMarker("DUTCurrentClamp1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTCurrentClamp1_SetTimeout_end");

        __TraceMarker("DUTCurrentClamp1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTCurrentClamp1_Wait_end");

        CHECK(checkClose(pins, clampImax, VI.GetClampImax(pins), GetTolerance(clampImax)));
        CHECK(checkClose(pins, clampImin, VI.GetClampImin(pins), GetTolerance(clampImin)));

        VI.Initialize(pins);
    }
}
#endif // TEST_DEVICESETUP_CHANGECLAMP_TEST

#if TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST
TEST(VoltageNonscalarTest)
{
    using namespace UT_DEBUG;
    PrintTestName();
    // TestMsg tm();

    if (resistorCalFail) {
        std::cout << "Skipping VoltageNonscalarTest: Resistor calibration test failed" << std::endl;
        return;
    }

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins1("pgNonGang");
    const char* namePins2("pgGang2");
    const char* namePins12("pgNonGang+pgGang2");
    const PinML testPins(namePins12);

    utl_IPinML iTestPins(UTL_GetInternalPinML(testPins));
    LTXC::Core::HWContext hwc;
    Core::Resource rsrc(iTestPins.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotIter(rsrc);
    LTXC::Core::Register &reg(hwc.getRegister());

    UTL_DeviceSetupStruct setup;
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("Mix of SetVoltage/ChangeVoltage tasks");
    {
#if DEVICESETUP_SIMTRACE
        TIME.Wait(1);
#endif
        InputTaskData aryTest[] = {
            // taskEnum                                  , pins      , value       , rtv  , tc
            // ------------------------------------------, ----------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins1 , FloatM(5.8) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins1 , FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins1 , FloatM(0.02), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins1 , FloatM(0.01), false, 1 },
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , namePins2 , FloatM(2.0) , false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        , namePins2 , FloatM(2.0) , false, 1 },
#endif
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, namePins2 , FloatM(6.0) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , namePins2 , FloatM(0.2) , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , namePins2 , FloatM(0.01), false, 1 },
        };

        constexpr double forceV1(5.8);
        constexpr double forceV2(2.0);
        constexpr double forceVRange1(6.0);
        constexpr double forceVRange2(6.0);
        constexpr double clampImax1(0.02);
        constexpr double clampImax2(0.2);
        constexpr double clampImin1(CLAMPI_MIN);
        constexpr double clampImin2(CLAMPI_MIN);
        double resistor1Val(resistorM1Ds[ch9][*ActiveSites.Begin()][0]);
        double resistor2Val(resistorM1Ds[ch1_gang2][*ActiveSites.Begin()][0]);
        const double miExpected1Val(isSim() ? 0.0 : (forceV1 / resistor1Val));
        const double miExpected2Val(isSim() ? 0.0 : (forceV2 / resistor2Val));
        const double miRange1Val(0.02);
        const double miRange2Val(0.2);
        const double mvRange1Val(8.0);
        const double mvRange2Val(4.0);
        const PinML pins1(namePins1);
        const PinML pins2(namePins2);
        const PinML pins(namePins12);
        const unsigned numPins(pins.GetNumPins());

        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTVoltageNonscalar1_preCon_begin");
        SetupPrecondition(pins1, false, false, slotIter, "DUTVoltageNonscalar1");
        SetupPrecondition(pins2,  true,  true, slotIter, "DUTVoltageNonscalar1");
        VI.ForceV    (pins1, 1.2);
        VI.SetClampsI(pins1, 0.2, 0.0);
        VI.ForceV    (pins2, 1.0);
        VI.SetClampsI(pins2, 2.0, 0.0);
        __TraceMarker("DUTVoltageNonscalar1_preCon_end");
        CHECK(checkClose(pins1, 1.2       , VI.GetForceV     (pins1), GetTolerance(1.2       )));
        CHECK(checkClose(pins1, 6.0       , VI.GetForceVRange(pins1), GetTolerance(6.0       )));
        CHECK(checkClose(pins1, 0.2       , VI.GetClampImax  (pins1), GetTolerance(0.2       )));
        CHECK(checkClose(pins1, CLAMPI_MIN, VI.GetClampImin  (pins1), GetTolerance(CLAMPI_MIN)));
        CHECK(checkClose(pins2, 1.0       , VI.GetForceV     (pins2), GetTolerance(1.0       )));
        CHECK(checkClose(pins2, 6.0       , VI.GetForceVRange(pins2), GetTolerance(6.0       )));
        CHECK(checkClose(pins2, 2.0       , VI.GetClampImax  (pins2), GetTolerance(2.0       )));
        CHECK(checkClose(pins2, CLAMPI_MIN, VI.GetClampImin  (pins2), GetTolerance(CLAMPI_MIN)));

        // test
        __TraceMarker("DUTVoltageNonscalar1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTVoltageNonscalar1_PREP_end");

        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTVoltageNonscalar1_EXECUTE_end");

        // verify
        const double tolMvExpected1Val(GetTolerance(forceV1));
        const double tolMvExpected2Val(GetTolerance(forceV2));
        const double tolMiExpected1Val(GetTolerance(miExpected1Val));
        const double tolMiExpected2Val(GetTolerance(miExpected2Val));

        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_ON));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_TO_DUT));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        // pin1
        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, miExpected1Val);
        FloatM2D tolMiResultM2D(numPins, samples, tolMiExpected1Val);
        FloatM1D miRangeM1D(numPins, miRange1Val);
        expMiResultM2D.SetValue(1, FloatM1D(samples, miExpected2Val));
        tolMiResultM2D.SetValue(1, FloatM1D(samples, tolMiExpected2Val));
        miRangeM1D.SetValue(1, miRange2Val);

        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, interval);
        const UnsignedM1D   averageM1D(numPins, average);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, averageM1D);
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
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, tolMiResultM2D));

        // verify measured voltage (use VI.Disconnect)
        FloatM2D actMvResultM2D(numPins, samples, -1000.0);
        FloatM2D expMvResultM2D(numPins, samples, forceV1);
        FloatM2D tolMvResultM2D(numPins, samples, GetTolerance(forceV1));
        FloatM1D mvRangeM1D(numPins, mvRange1Val);
        expMvResultM2D.SetValue(1, FloatM1D(samples, forceV2));
        tolMvResultM2D.SetValue(1, FloatM1D(samples, GetTolerance(forceV2)));
        mvRangeM1D.SetValue(1, mvRange2Val);

        VI.Disconnect(pins);
        VI.SetMeasureSamples(pins, samples);
        VI.SetMeasureVRange (pins, mvRangeM1D);

        __TraceMarker("DUTChangeVoltage1_Wait_begin");
        TIME.Wait(settleTime);  // wait for the voltage & current to stabilize
        __TraceMarker("DUTChangeVoltage1_Wait_end");
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_begin");
        VI.MeasureVSamples(pins, actMvResultM2D, expMvResultM2D);
        __TraceMarker("DUTChangeVoltage1_MeasureVSamples_end");

        FloatM1D expForceVM1D     (numPins, forceV1);
        FloatM1D expForceVRangeM1D(numPins, forceVRange1);
        FloatM1D expClampIMaxM1D  (numPins, clampImax1);
        FloatM1D expClampIMinM1D  (numPins, clampImin1);
        FloatM1D tolForceVM1D     (numPins, GetTolerance(forceV1));
        FloatM1D tolForceVRangeM1D(numPins, GetTolerance(forceVRange1));
        FloatM1D tolClampIMaxM1D  (numPins, GetTolerance(clampImax1));
        FloatM1D tolClampIMinM1D  (numPins, GetTolerance(clampImin1));
        expForceVM1D     .SetValue(1, forceV2     );
        expForceVRangeM1D.SetValue(1, forceVRange2);
        expClampIMaxM1D  .SetValue(1, clampImax2  );
        expClampIMinM1D  .SetValue(1, clampImin2  );
        tolForceVM1D     .SetValue(1, GetTolerance(forceV2     ));
        tolForceVRangeM1D.SetValue(1, GetTolerance(forceVRange2));
        tolClampIMaxM1D  .SetValue(1, GetTolerance(clampImax2  ));
        tolClampIMinM1D  .SetValue(1, GetTolerance(clampImin2  ));

        CHECK(checkClose(pins, expForceVM1D     , VI.GetForceV     (pins), tolForceVM1D));
        CHECK(checkClose(pins, expForceVRangeM1D, VI.GetForceVRange(pins), tolForceVRangeM1D));
        CHECK(checkClose(pins, expClampIMaxM1D  , VI.GetClampImax  (pins), tolClampIMaxM1D));
        CHECK(checkClose(pins, expClampIMinM1D  , VI.GetClampImin  (pins), tolClampIMinM1D));
        CHECK(checkClose(pins, expMvResultM2D, actMvResultM2D, tolMvResultM2D));

        VI.Initialize(pins);
    }
}
#endif // TEST_DEVICESETUP_VOLTAGE_NONSCALAR_TEST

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

    constexpr unsigned samples(10);
    constexpr unsigned average(10);
    constexpr double interval(10.0e-6); // time interval between samples
    constexpr double settleTime(0.002);
    const char* namePins("pgNonGang");
    const PinML testPins(namePins);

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
            // taskEnum                                  , pins    , value       , rtv  , tc
            // ------------------------------------------, --------, ------------, -----, --
            { UTL_DeviceSetupTaskEnum::RemoveSupply      , namePins, UTL_VOID    , false, 1 },
        };

        constexpr double forceV(0.0);
        double resistorVal(resistorM1Ds[ch9][*ActiveSites.Begin()][0]);
        constexpr double miRangeVal(0.01);
        const double expMiResultVal(isSim() ? 0.0 : (forceV / resistorVal)); // expected no current
        const double tolMiResultVal(GetTolerance(0.01)); // use MIRange to be FSR (full-scale range)

        const PinML pins(namePins);
        const unsigned numPins(pins.GetNumPins());
        setup = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, aryTest, ARRAYSIZE(aryTest));

        // pre-condition
        __TraceMarker("DUTRemoveSupply1_preCon_begin");
        SetupPrecondition(pins,  true,  true, slotIter, "DUTRemoveSupply1");
        VI.ForceV    (pins, 0.5);
        VI.SetClampsI(pins, 0.01, 0.0);
        __TraceMarker("DUTRemoveSupply1_preCon_end");

        // test
        __TraceMarker("DUTRemoveSupply1_PREP_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::PREP);
        __TraceMarker("DUTRemoveSupply1_PREP_end");

        __TraceMarker("DUTRemoveSupply1_EXECUTE_begin");
        UTLGenerateViDeviceSetupEvent(pins, setup, UTL_DeviceSetupTaskAction::EXECUTE);
        __TraceMarker("DUTRemoveSupply1_EXECUTE_end");

        // verify
        CHECK(CheckGateState  (pins , VI_GATE_STATE::VI_GATE_OFF_LOZ));
        CHECK(CheckConnectMode(pins , VI_CONNECT_MODE::VI_MODE_REMOTE));
        CHECK(CheckConnectPath(pins , VI_CONNECT_PATH::VI_DISCONNECTED));
        CHECK(checkClose      (pins , 0.0, VI.GetForceV(pins), GetTolerance(0.0)));

        // verify measured current (use VI.Connect)
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_begin");
        VI.SetTimeout(2 * (samples * average * interval));
        __TraceMarker("DUTSetVoltageMi1_SetTimeout_end");

        // pin1
        FloatM2D actMiResultM2D(numPins, samples, -1000.0);
        FloatM2D expMiResultM2D(numPins, samples, expMiResultVal);
        FloatM2D tolMiResultM2D(numPins, samples, tolMiResultVal);

        const FloatM1D      miRangeM1D(numPins, miRangeVal);
        const VIMeasureModeM1D modeM1D(numPins, VI_MEASURE_SAMPLES);
        const UnsignedM1D   samplesM1D(numPins, samples);
        const FloatM1D     intervalM1D(numPins, interval);
        const UnsignedM1D   averageM1D(numPins, average);

        __TraceMarker("DUTSetVoltageMi1_StartMeasure_begin");
        VI.StartMeasure(pins, VI_MEASURE_I, modeM1D, miRangeM1D, samplesM1D, intervalM1D, averageM1D);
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
        CHECK(checkClose(pins, expMiResultM2D, actMiResultM2D, tolMiResultM2D));

        VI.Initialize(pins);
    }
}
#endif // TEST_DEVICESETUP_REMOVE_SUPPLY_TEST
