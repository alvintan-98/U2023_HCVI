/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the Device Setup in the VI1x driver.
// Requires a tester with at least 1 VI1x board, in order to pass.
// The viVI1xDeviceSetupHUT.una file must be adjusted to match the VI1x board in the
// particular tester.
//
// This is a 1 site program.
//
//  Diamond     Unison       Resistor
//  Channels    Channels     Values(A ports)
//  ----------------------------------
//  0, 1           1, 2         50 Ohms (2 channels are tied together for ganged by 2)
//  2              3         3.92M Ohms
//  3              4
//  4              5           22M Ohms
//  5              6
//  6              7
//  7              8             2 Ohms
//  8              9           500 Ohms
//  9             10
//  10            11            5K Ohms
//  11            12
//  12            13          511K Ohms
//  13            14
//  14            15            1M Ohms
//  15            16            10 Ohms
//
//  Pins        Unison Channels
//  ----------------------------------
//  pin1        1
//  pin3        3
//  pin5        5
//  pin8        8
//  pin9        9
//  pin11       11
//  pin13       13
//  pin15       15
//  pin16       16
//
//  PinGroups     Pins
//  ----------------------------------
//  pgRes50G2     pin1
//  pgRes3P92M    pin3
//  pgRes22M      pin5
//  pgRes2        pin8
//  pgRes500      pin9
//  pgRes5K       pin11
//  pgRes511K     pin13
//  pgRes1M       pin15
//  pgRes10       pin16
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <cmath>
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include <iomanip>
#include <numeric>
#include <algorithm>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "dev/UTLDeviceSetupSupport.h"
#include "unit_test/UnitTestDebug.h"
#include "cosmlib/autolog/AutoLog.h"
#include "UNO_DeviceSetupEnums.h"

using namespace LTXC;
using namespace UT_DEBUG;

#define ENABLE_CHANGE_VOLTAGE 0
#define ENABLE_CHANGE_CURRENT 0

#define ENABLE_CalibrateResistors        1
#define ENABLE_SetVoltageMvMiNonGang     1
#define ENABLE_ChangeVoltageMvMiNonGang  1
#define ENABLE_SetCurrentMiMvNonGang     1
#define ENABLE_ChangeCurrentMiMvNonGang  1
#define ENABLE_AllowedLevelsNonGang      1
#define ENABLE_MixVoltageCurrentNonGang  1
#define ENABLE_MixVoltageCurrentGang     1
#define ENABLE_RemoveSupply              1

#define ENABLE_DBG    1
#define TEST_TIME     0
#define SIM_TRACE_DBG 0

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    const int maxLoops(1);
    const int maxInnerLoops(1);
    const double percent(0.1);     // 10% of expected measured value
    const int _sample(10);
    const double measDelay(10e-6); // 10us
    const double r50G2(50.0);    // 50 Ohms (ganged by 2)
    const double r3P92M(3.92e6); // 3.92M Ohms
    const double r22M(22.0e6);   // 22M Ohms
    const double r2(2.0);        // 2 Ohms
    const double r500(500.0);    // 500 Ohms
    const double r5K(5.0e3);     // 5K Ohms
    const double r511K(511.0e3); // 511K Ohms
    const double r1M(1.0e6);     // 1M Ohms
    const double r10(10.0);      // 10 Ohms

    const double vZeroTol(20e-3); // 20mV tolerance near 0V
    const double iZeroTol(20e-6); // 20uA tolerance near 0A

    enum PinResistor { // pin resistor
        R50G2  = 0, // pin50 (ganged by 2)
        R3P92M = 1, // pins3P92M
        R22M   = 2, // pins22M
        R2     = 3, // pin2
        R500   = 4, // pin500
        R5K    = 5, // pin5K
        R511K  = 6, // pin511K
        R1M    = 7, // pin1M
        R10    = 8, // pin10
        NumRes,
    };

    const char* namePins[] = {
        "pgRes50G2",
        "pgRes3P92M",
        "pgRes22M",
        "pgRes2",
        "pgRes500",
        "pgRes5K",
        "pgRes511K",
        "pgRes1M",
        "pgRes10",
    };

    constexpr unsigned sizeNamePins(sizeof(namePins) / sizeof(namePins[0]));
    const DSSupplyConnectModeM modeRemote(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM modeLocal (DS_SupplyConnectMode::Local);
    const PinML pins50G2   ("pgRes50G2");  // 50 Ohms (ganged by 2)
    const PinML pins3P92M  ("pgRes3P92M"); // 3.92M Ohms
    const PinML pins22M    ("pgRes22M");   // 22M Ohms
    const PinML pins2      ("pgRes2");     // 2 Ohms
    const PinML pins500    ("pgRes500");   // 500 Ohms
    const PinML pins5K     ("pgRes5K");    // 5K Ohms
    const PinML pins511K   ("pgRes511K");  // 511K Ohms
    const PinML pins1M     ("pgRes1M");    // 1M Ohms
    const PinML pins10     ("pgRes10");    // 10 Ohms
    const PinML pinsNonGang("pinsNonGang"); // all defined non-ganged pins
    const PinML pinsGang   ("pinsGang");    // all defined ganged pins
    const PinML pinsAll    ("pinsAll");     // all defined pins (both non-ganged and ganged pins)
    unsigned uniqueID = 0;

    // The resistor values calculated by dividing a forced voltage by a measured current in the CalibrateResistors test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[sizeNamePins];
    FloatM1D resistorM1Ds[sizeNamePins];
    bool resistorCalFail(false);

    // setenv VI1X_DEVICE_SETUP_HUT_DBG "CalibrateResistors ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("VI1X_DEVICE_SETUP_HUT_DBG"));
        std::istringstream ss(dbgEnvStr != NULL ? std::string(dbgEnvStr) : std::string(""));
        std::string token;
        static std::set<std::string> dbgEnvSet;
        while(std::getline(ss, token, ' ')) {
            dbgEnvSet.insert(token);
        }
        return dbgEnvSet;
    }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    bool isPHX = (!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix

    const double MAX_VOLTAGE(60);               // +60.0 V
    const double MIN_VOLTAGE(-60);              // -60.0 V
    const double MAX_CURRENT(300.0e-3);         // +300 mA
    const double MIN_CURRENT(-300.0e-3);        // -300 mA
    const double MAX_IRANGE(MAX_CURRENT);       // max current range for none ganged mode
    const double MIN_IRANGE(-MAX_CURRENT);      // mix current range for none ganged mode
    const double MAX_VRANGE(MAX_VOLTAGE);       // +60.0 V
    const double MIN_VRANGE(-MAX_VOLTAGE);      // -60.0 V
    const double MAX_VCLAMP(MAX_VOLTAGE);       // +60.0 V
    const double MIN_VCLAMP(-MAX_VOLTAGE);      // -60.0 V
    const double MAX_ICLAMP(MAX_CURRENT);       // +300 mA
    const double MIN_ICLAMP(-MAX_CURRENT);      // -300 mA
    const double MAX_ICLAMP_60(100.0e-3);       // +100 mA with 60V FV Range
    const double MIN_ICLAMP_60(-100.0e-3);      // -100 mA with 60V FV Range
    const double DEFAULT_VCLAMP(MAX_VOLTAGE);   // +60.0 V
    const double DEFAULT_ICLAMP(MAX_CURRENT);   // 300 mA
    const double DEFAULT_VOLTAGE(0.0);
    const double DEFAULT_CURRENT(0.0);
    const double MAX_INIT(0.0);
    const double MIN_INIT(0.0);
    const double DEFAULT_VRANGE(20.0);          // 20.0 V
    const double DEFAULT_IRANGE(MAX_IRANGE);    // 300 mA
    const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
    const double vClampMax(MAX_VOLTAGE);
    const double vClampMin(MIN_VOLTAGE);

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
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "Elapsed time = " << LTXC::Cosmos::CpuTickTime().time(startTime) << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    void __TraceMarker(const StringS & traceMarker)
    {
        if (TesterBus::TesterItf::isLoggingOn()) {
            Cosmos::AutoLog log;
            log << "TraceMark: " << traceMarker << std::endl;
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

#ifdef UNUSED_CODE
    void dumpMVSamples(const char *name, const unsigned samples, const double mvRange, const double mvDelay = 100.0e-6) {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        const PinML pins(name);
        if (!pins.Valid()) {
            fprintf(stdout, "[debug] dumpMVSamples(), invalid pins: %s\n", name);
            return;
        }
        const unsigned numPins(pins.GetNumPins());

        VI.StartMeasure(
            pins,
            VI_MEASURE_V,
            VI_MEASURE_SAMPLES,
            mvRange,
            samples,
            mvDelay);

        FloatM2D actValuesM2D(numPins, samples, 200.0);
        VI.ReadMeasureSamples(pins, actValuesM2D, 200.0);

        fprintf(stdout, "\n[debug] ----\n");
        fprintf(stdout, "[debug] pins: %s\n", name);
        std::cout << "[debug] mvRange: " << mvRange << "\n";

        FloatS2DRef actValuesS2D(actValuesM2D[SITE_1]);
        FloatS1DRef actValuesS1D(actValuesS2D[0]);
        double *ptrValue = nullptr;
        double *ptrEnd = nullptr;
        actValuesS1D.GetPointers(ptrValue, ptrEnd);
        unsigned i = 0;
        while (ptrValue < ptrEnd) {
            fprintf(stdout, "[debug] actValuesM2D[0][%3d]: %.*f\n", i, DECIMAL_DIG, ptrValue[0]);
            ++ptrValue;
            ++i;
        }
        fprintf(stdout, "[debug] ----\n");
    }

    void dumpMISamples(const char *name, const unsigned samples, const double miRange, const double miDelay = 100.0e-6) {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        const PinML pins(name);
        if (!pins.Valid()) {
            fprintf(stdout, "[debug] dumpMISamples(), invalid pins: %s\n", name);
            return;
        }
        const unsigned numPins(pins.GetNumPins());

        VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            VI_MEASURE_SAMPLES,
            miRange,
            samples,
            miDelay);

        FloatM2D actValuesM2D(numPins, samples, 200.0);
        VI.ReadMeasureSamples(pins, actValuesM2D, 200.0);

        fprintf(stdout, "\n[debug] ----\n");
        fprintf(stdout, "[debug] pins: %s\n", name);
        std::cout << "[debug] miRange: " << miRange << "\n";

        FloatS2DRef actValuesS2D(actValuesM2D[SITE_1]);
        FloatS1DRef actValuesS1D(actValuesS2D[0]);
        double *ptrValue = nullptr;
        double *ptrEnd = nullptr;
        actValuesS1D.GetPointers(ptrValue, ptrEnd);
        unsigned i = 0;
        while (ptrValue < ptrEnd) {
            fprintf(stdout, "[debug] actValuesM2D[0][%3d]: %.*f\n", i, DECIMAL_DIG, ptrValue[0]);
            ++ptrValue;
            ++i;
        }
        fprintf(stdout, "[debug] ----\n");
    }
#endif
}

// must be first and cannot be turned off from enable flag
TEST(LoadBoardCheck)
{
    TestMsg tm(__PRETTY_FUNCTION__);
#if 0
    if (isSim()) {
        cout << endl << endl << "Simulator detected, skipping LoadBoardCheck" << endl;
        return;
    }
#endif
    //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // DxV Fixture

    // initialize resistor values
    for (int resIdx = 0; resIdx < sizeNamePins; ++resIdx) {
        const PinML resPins(namePins[resIdx]);

        // initiaize resistor default values
        FloatM1D initM1D(resPins.GetNumPins());
        switch (resIdx) {
        case PinResistor::R50G2 :
            initM1D = r50G2; // 50 Ohms (ganged by 2)
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R3P92M :
            initM1D = r3P92M; // 3.92M Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R22M :
            initM1D = r22M; // 22M Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R2 :
            initM1D = r2; // 2 Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R500 :
            initM1D = r500; // 500 Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R5K :
            initM1D = r5K; // 5K Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R511K :
            initM1D = r511K; // 511K Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R1M :
            initM1D = r1M; // 1M Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        case PinResistor::R10 :
            initM1D = r10; // 10 Ohms
            expectResistorM1Ds[resIdx] = initM1D;
            resistorM1Ds[resIdx] = initM1D;
            break;
        default:
            break;
        }
    }
}

#if ENABLE_CalibrateResistors
TEST(CalibrateResistors)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("CalibrateResistors")));

    OpVar opVar(OpVar::Find("EnaCalibrateResistors"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (isSim() or (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false))) {
        cout << endl << endl << "Skipping CalibrateResistors" << endl;
        return;
    }

    const PinML & pins(pinsAll);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    TMResultM testResult(TM_PASS);
    TMResultM localResult(TM_PASS);

    struct TestCase {
        const PinML & pins;
        double expResVal;
        double vForceVal;
        double vRangeVal;
        double miRangeVal;
    } const testCases[] = {
        //     pins, expResVal, vForceVal, vRangeVal, miRangeVal
        // -------------------------------------------------------
        {  pins50G2 ,    r50G2 ,      1.0 ,       2.0,    30.0e-3 }, // 20mA
        {  pins3P92M,    r3P92M,      3.92,       6.0,     3.0e-6 }, // 1uA
        {  pins22M  ,    r22M  ,      4.4 ,       6.0,   300.0e-9 }, // 200nA
        {  pins2    ,    r2    ,      0.5 ,       2.0,   300.0e-3 }, // 250mA
        {  pins500  ,    r500  ,      5.0 ,       6.0,     30.0e-3 }, // 10mA
        {  pins5K   ,    r5K   ,      0.5 ,       2.0,   300.0e-6 }, // 100uA
        {  pins511K ,    r511K ,     0.511 ,      2.0,   3.0e-6 }, // 1uA
        {  pins1M   ,    r1M   ,      1.0 ,       2.0,     3.0e-6 }, // 1uA
        {  pins10   ,    r10   ,      1.0 ,       2.0,   300.0e-3 }, // 1mA
    };

    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    displayPins(pinsAll);
    VERBOSE(std::cout << "VI.GetForceV()       : " << VI.GetForceV       (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetForceVRange()  : " << VI.GetForceVRange  (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetClampImax()    : " << VI.GetClampImax    (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetClampImin()    : " << VI.GetClampImin    (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetConfigI()      : " << VI.GetConfigI      (pinsAll) << "\n");
    VERBOSE(std::cout << "VI.GetMeasureVRange(): " << VI.GetMeasureVRange(pinsAll) << "\n");

    IntS dlogMinorID = 1000;
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.Force(pins, VI_FORCE_V, 0.0, DEFAULT_VRANGE, MAX_ICLAMP);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(pins);

    for (unsigned resIdx = 0; resIdx < sizeNamePins; ++resIdx) {
        const TestCase & test(testCases[resIdx]);
        const PinML & resPins(test.pins);
        utl_IPinML  resIPins(UTL_GetInternalPinML(resPins));
        int const numPins(resPins.GetNumPins());
        const double resExpect(test.expResVal);
        const double vForce (test.vForceVal);
        const double vRange (test.vRangeVal);
        const double miRange(test.miRangeVal);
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
        VI.Force(resPins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);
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
        CHECK_EQUAL(_sample, unsignedResults);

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
        CHECK_EQUAL(_sample, unsignedResults);
        VI.ReadMeasureAverage(resPins, iZeroRefM1D, utlVoidM1D);

        // Clamp/Force setup
        VI.Force(resPins, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);
        TIME.Wait(0.01);

        // dumpMVSamples(resPins, 200, miRange);

        // start a current measure iMeas on test point
        VI.StartMeasure(
            resPins,
            VI_MEASURE_I,
            VI_MEASURE_AVERAGE,
            miRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
        CHECK_EQUAL(_sample, unsignedResults);
        VI.ReadMeasureAverage(resPins, iMeasM1D, utlVoidM1D);

        // start a voltage measure for vMeas on test point
        VI.StartMeasure(
            resPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vRange,
            _sample,
            measDelay);
        CHECK_EQUAL(false, VI.Wait(resPins));

        // read measure count and average
        VI.ReadMeasureCount(resPins, unsignedResults, utlVoidM1D);
        CHECK_EQUAL(_sample, unsignedResults);
        VI.ReadMeasureAverage(resPins, vMeasM1D, utlVoidM1D);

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
                        << ", Res="   << resistorM1Ds[site][i] << " Ohms";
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

#if ENABLE_SetVoltageMvMiNonGang
TEST(SetVoltageMvMiNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("SetVoltageMvMiNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping SetVoltageMvMiNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaSetVoltageMvMiNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping SetVoltageMvMiNonGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetVoltageMvMiNonGangState1a");
    {
        const PinML pins(pins5K);

        const double vForce(1.2);
        const double fvRange(2.0);
        const double iClampMax(300.0e-6);
        const double iClampMin(-300.0e-6);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange(2.0);
        const double miRange(300.0e-6);
        const int numPins5K (pins5K.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        const int numPins   (pins.GetNumPins());
        const FloatM1D utlVoid(numPins, UTL_VOID);
        const double mvExpect5K(vForce);
        FloatM1D miExpect5K(numPins5K);
        FloatM1D vMeas;
        FloatM1D iMeas;
        miExpect5K  = mvExpect5K / resistorM1Ds[PinResistor::R5K];

        InputTaskData dataTest01[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes5K"  , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test01 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest01, sizeof(dataTest01)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest10[] = {
            // taskEnum                                  , pins              , value           , rtv  , tc
            // ------------------------------------------, ------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes5K"         , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes5K"         , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes5K+pgRes22M", FloatM("300uA") , false, 1 },
        };
        UTL_DeviceSetupStruct test10 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest10, sizeof(dataTest10)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1a_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V     , VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test10, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test10, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test10, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON , VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT  , VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V , VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce     , VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange    , VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax  , VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin  , VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins5K, _sample);
            VI.SetMeasureVRange(pins5K, mvRange);
            VI.SetMeasureIRange(pins5K, miRange);
            TIME.WaitForAllDelays();

            VI.MeasureVAverage(pins5K, vMeas, utlVoid);
            VI.MeasureIAverage(pins5K, iMeas, utlVoid);
            if (isSim()) {
                vMeas = mvExpect5K;
                iMeas = miExpect5K;
            }

            CHECK(UT_DEBUG::checkClose(pins5K, mvExpect5K, vMeas, percent * mvExpect5K));
            CHECK(UT_DEBUG::checkClose(pins5K, miExpect5K, iMeas, percent * miExpect5K));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1a: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState1b");
    {
        const PinML pins("pgRes2");

        const double vForce(0.5);
        const double fvRange(2.0);
        const double iClampMax(300.0e-3);
        const double iClampMin(-300.0e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(2.0);
        const double miRange(300.0e-3);
        const int numPins2(pins2.GetNumPins());
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        const double mvExpect2(vForce);
        FloatM1D miExpect2(numPins2);
        miExpect2 = mvExpect2 / resistorM1Ds[PinResistor::R2];
        FloatM1D vMeas;
        FloatM1D iMeas;

        InputTaskData dataTest11[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes2"   , FloatM("0.5V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes2"   , FloatM("0.5V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes2"   , FloatM("-300mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test11 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest11, sizeof(dataTest11)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1b_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            TIME.Wait(0.01);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test11, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test11, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test11, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins2, _sample);
            VI.SetMeasureVRange(pins2, mvRange);
            VI.SetMeasureIRange(pins2, miRange);

            // dumpMVSamples("pgRes2", 200, mvRange);
            // dumpMISamples("pgRes2", 200, miRange);
            TIME.Wait(4.0e-3);

            VI.MeasureIAverage(pins2, iMeas, utlVoid);
            VI.MeasureVAverage(pins2, vMeas, utlVoid);
            if (isSim()) {
                vMeas = mvExpect2;
                iMeas = miExpect2;
            }

            CHECK(UT_DEBUG::checkClose(pins2, mvExpect2, vMeas, percent * mvExpect2));
            CHECK(UT_DEBUG::checkClose(pins2, miExpect2, iMeas, percent * miExpect2));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1b: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState1c");
    {
        const PinML pins("pgRes500+pgRes5K");

        const double vForce500(1.2);
        const double vForce5K(12.0);
        const double fvRange(2.0);
        const double iClampMax(3.0e-3);
        const double iClampMin(-3.0e-3);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K(VI_MODE_REMOTE);
        const double mvRange500(2.0);
        const double mvRange5K(20.0);
        const double miRange(3.0e-3);
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K, UTL_VOID);
        const double mvExpect500(vForce500);
        const double mvExpect5K (vForce5K);
        FloatM1D miExpect500(numPins500);
        miExpect500 = mvExpect500 / resistorM1Ds[PinResistor::R500];
        FloatM1D miExpect5K(numPins5K);
        miExpect5K = mvExpect5K / resistorM1Ds[PinResistor::R5K];
        FloatM1D vMeas500;
        FloatM1D vMeas5K;
        FloatM1D iMeas500;
        FloatM1D iMeas5K;

        InputTaskData dataTest01[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500" , modeLocal       , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes5K"  , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test01 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest01, sizeof(dataTest01)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest12[] = {
            // taskEnum                                  , pins              , value           , rtv  , tc
            // ------------------------------------------, ------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes500"        , FloatM("1.2V")  , true , 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes5K"         , FloatM("12V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes500"        , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes5K"         , FloatM("12.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500+pgRes5K", FloatM("3mA")   , false, 1 },
        };
        UTL_DeviceSetupStruct test12 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest12, sizeof(dataTest12)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1c_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1c_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1c_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test12, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test12, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState1c");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1c_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test12, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState1c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1c_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500, VI.GetForceV(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vForce5K , VI.GetForceV(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, mvRange500, VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , mvRange5K , VI.GetForceVRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins500, vMeas500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeas5K , utlVoid5K );
            VI.MeasureIAverage(pins500, iMeas500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeas5K , utlVoid5K );
            if (isSim()) {
                vMeas500 = mvExpect500;
                vMeas5K  = mvExpect5K;
                iMeas500 = miExpect500;
                iMeas5K  = miExpect5K;
            }

            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeas500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeas5K , percent * mvExpect5K));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeas500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeas5K , percent * miExpect5K));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1c: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState2");
    {
        const PinML pins("pgRes22M+pgRes3P92M");

        const double vForce22M   (44.0);
        const double vForce3P92M (0.98);
        const double fvRange22M  (60.0); // promote from vForce
        const double fvRange3P92M(2.0);
        const double iClampMax22M  (3.0e-6);
        const double iClampMax3P92M(300.0e-9);
        const double iClampMin22M  (-3.0e-6);
        const double iClampMin3P92M(-300.0e-9);
        const VI_CONNECT_MODE connectMode22M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_REMOTE);
        const double mvRange22M  (60.0);
        const double mvRange3P92M(2.0);
        const double miRange22M  (3.0e-6);
        const double miRange3P92M(300.0e-9);
        const int numPins22M  (pins22M.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        FloatM1D utlVoid22M  (numPins22M  , UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        const FloatM1D mvExpect22M  (numPins22M  , vForce22M  );
        const FloatM1D mvExpect3P92M(numPins3P92M, vForce3P92M);
        FloatM1D miExpect22M(numPins22M);
        miExpect22M = mvExpect22M / resistorM1Ds[PinResistor::R22M]; // 2uA
        FloatM1D miExpect3P92M(numPins3P92M);
        miExpect3P92M = mvExpect3P92M / resistorM1Ds[PinResistor::R3P92M]; // 250nA
        FloatM1D vMeas22M;
        FloatM1D vMeas3P92M;
        FloatM1D iMeas22M;
        FloatM1D iMeas3P92M;

        InputTaskData dataTest01[] = {
            // taskEnum                                  , pins         , value           , rtv  , tc
            // ------------------------------------------, -------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes22M"   , modeLocal       , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M" , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test01 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest01, sizeof(dataTest01)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest20[] = {
            // taskEnum                                  , pins                 , value            , rtv  , tc
            // ------------------------------------------, ---------------------, -----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M"         , FloatM("0.98V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M"         , FloatM("2.0V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes22M+pgRes3P92M", FloatM("300nA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes22M+pgRes3P92M", FloatM("-300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M"         , modeRemote       , false, 1 },
        };
        UTL_DeviceSetupStruct test20 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest20, sizeof(dataTest20)/sizeof(InputTaskData));

        InputTaskData dataTest21[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes22M" , FloatM("44.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes22M" , FloatM("60.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes22M" , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes22M" , FloatM("-3uA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test21 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest21, sizeof(dataTest21)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState2: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState2_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceI(pins, DEFAULT_CURRENT);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState2_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState2_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test20, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test21, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test20, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState2");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState2_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test20, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test21, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState2_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState2_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON          , VI.GetGateState  (pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT           , VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V          , VI.GetForceType  (pins)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M )));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkClose(pins22M  , vForce22M       , VI.GetForceV     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vForce3P92M     , VI.GetForceV     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fvRange22M      , VI.GetForceVRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fvRange3P92M    , VI.GetForceVRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMax22M    , VI.GetClampImax  (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMax3P92M  , VI.GetClampImax  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M    , VI.GetClampImin  (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M  , VI.GetClampImin  (pins3P92M), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins22M  , mvRange22M  );
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureIRange(pins22M  , miRange22M  );
            VI.SetMeasureIRange(pins3P92M, miRange3P92M);
            TIME.Wait(3.0e-3);

            VI.MeasureVAverage(pins22M  , vMeas22M  , utlVoid22M  );
            VI.MeasureVAverage(pins3P92M, vMeas3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M  , iMeas22M  , utlVoid22M  );
            VI.MeasureIAverage(pins3P92M, iMeas3P92M, utlVoid3P92M);

            if (isSim()) {
                vMeas22M   = mvExpect22M  ;
                vMeas3P92M = mvExpect3P92M;
                iMeas22M   = miExpect22M  ;
                iMeas3P92M = miExpect3P92M;
            }

            CHECK(UT_DEBUG::checkClose(pins22M  , mvExpect22M  , vMeas22M  , percent * mvExpect22M  ));
            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeas3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M  , miExpect22M  , iMeas22M  , percent * miExpect22M  ));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeas3P92M, percent * miExpect3P92M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState2: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState3a");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const double vForce(0.98);
        const double fvRange(2.0); // promote from vForce
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9); // default from negavtive value of iClampMax
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange(2.0);
        const double miRange(300.0e-9);
        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect3P92M(numPins3P92M);
        miExpect3P92M = mvExpect / resistorM1Ds[PinResistor::R3P92M]; // 250nA
        FloatM1D miExpect22M(numPins22M);
        miExpect22M = mvExpect / resistorM1Ds[PinResistor::R22M]; // 44.55nA
        FloatM1D vMeas;
        FloatM1D iMeas3P92M;
        FloatM1D iMeas22M;

        InputTaskData dataTest30a[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M+pgRes22M", FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M+pgRes22M", FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes3P92M+pgRes22M", FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes3P92M"         , FloatM("-300nA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M+pgRes22M", modeLocal       , false, 1 },
        };
        UTL_DeviceSetupStruct test30a = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest30a, sizeof(dataTest30a)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 1.0); // preconditioning to 1V
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState3a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test30a, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test30a, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState3a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState3a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test30a, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState3a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M, VI.GetClampImin(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M, iClampMin22M, VI.GetClampImin(pins22M), 1e-9));

            TIME.Wait(3.0e-3); // posted delay for measure
            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pins3P92M, iMeas3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeas22M, utlVoid22M);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas3P92M = miExpect3P92M;
                iMeas22M = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeas3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeas22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3a: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState3b");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const double vForce(0.98);
        const double fvRange(2.0); // promote from vForce
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9); // default to a negative  of iClampMax
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(2.0);
        const double miRange(300.0e-9);
        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect3P92M(numPins3P92M);
        miExpect3P92M = mvExpect / resistorM1Ds[PinResistor::R3P92M]; // 250nA
        FloatM1D miExpect22M(numPins22M);
        miExpect22M = mvExpect / resistorM1Ds[PinResistor::R22M]; // 44.55nA
        FloatM1D vMeas;
        FloatM1D iMeas3P92M;
        FloatM1D iMeas22M;
        FloatM setVoltageM(0.98);

        InputTaskData dataTest31b[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage,        "pgRes3P92M+pgRes22M", setVoltageM      , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage,"pgRes3P92M+pgRes22M", setVoltageM      , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "pgRes3P92M+pgRes22M", FloatM("300nA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "pgRes3P92M"         , FloatM("-300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "pgRes3P92M+pgRes22M", modeRemote       , false, 1 },
        };
        UTL_DeviceSetupStruct test31b = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest31b, sizeof(dataTest31b)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 1.0); // preconditioning to 1V
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState3b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test31b, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test31b, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState3b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState3b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test31b, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState3b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState3b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M, VI.GetClampImin(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M  , VI.GetClampImin(pins22M)  , 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pins3P92M, iMeas3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeas22M, utlVoid22M);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas3P92M = miExpect3P92M;
                iMeas22M = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeas3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeas22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3b: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState4");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        const double vForce3P92M(0.98);
        const double vForce22M(4.4);
        const double fvRange3P92M(2.0);
        const double fvRange22M(6.0);
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode22M(VI_MODE_LOCAL);
        const double mvRange3P92M(2.0);
        const double mvRange22M(6.0);
        const double miRange(300.0e-9);
        const double mvExpect3P92M(0.98);
        const double mvExpect22M(4.4);
        const double miExpect3P92M(250.0e-9);
        const double miExpect22M(200.0e-9);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        FloatM1D vMeasM1D3P92M;
        FloatM1D vMeasM1D22M;
        FloatM1D iMeasM1D3P92M;
        FloatM1D iMeasM1D22M;

        InputTaskData dataTest02[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M"         , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test02 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest02, sizeof(dataTest02)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest40[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M"         , FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M"         , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes22M"           , FloatM("4.4V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes22M"           , FloatM("6.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes3P92M+pgRes22M", FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes3P92M+pgRes22M", FloatM("-300nA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes22M"           , modeLocal       , false, 1 },
        };
        UTL_DeviceSetupStruct test40 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest40, sizeof(dataTest40)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState4: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState4_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 1e-3); // preconditioning to 1mA
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay

            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState4_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState4_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test40, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test40, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState4");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState4_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test40, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState4_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState4_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M  )));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vForce3P92M     , VI.GetForceV     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vForce22M       , VI.GetForceV     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fvRange3P92M    , VI.GetForceVRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fvRange22M      , VI.GetForceVRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins     , iClampMax       , VI.GetClampImax  (pins     ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M  , VI.GetClampImin  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M    , VI.GetClampImin  (pins22M  ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureVRange(pins22M, mvRange22M);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins3P92M, vMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureVAverage(pins22M, vMeasM1D22M, utlVoid22M);
            VI.MeasureIAverage(pins3P92M, iMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeasM1D22M, utlVoid22M);
            if (isSim()) {
                vMeasM1D3P92M = mvExpect3P92M;
                vMeasM1D22M   = mvExpect22M;
                iMeasM1D3P92M = miExpect3P92M;
                iMeasM1D22M   = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeasM1D3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, mvExpect22M, vMeasM1D22M, percent * mvExpect22M));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeasM1D3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeasM1D22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState4: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState5");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        const double vForce3P92M(0.98);
        const double vForce22M(1.76);
        const double fvRange3P92M(2.0);
        const double fvRange22M(2.0);
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_LOCAL); // derived from prev test
        const VI_CONNECT_MODE connectMode22M(VI_MODE_LOCAL);
        const double mvRange3P92M(2.0);
        const double mvRange22M(2.0);
        const double miRange(300.0e-9);
        const double mvExpect3P92M(0.98);
        const double mvExpect22M(1.76);
        const double miExpect3P92M(250.0e-9);
        const double miExpect22M(80.0e-9);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        FloatM1D vMeasM1D3P92M;
        FloatM1D vMeasM1D22M;
        FloatM1D iMeasM1D3P92M;
        FloatM1D iMeasM1D22M;

        InputTaskData dataTest50[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M+pgRes22M", FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M+pgRes22M", FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes3P92M"         , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes22M"           , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes22M"           , modeLocal       , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes22M"           , FloatM("1.76V") , false, 1 },
        };
        UTL_DeviceSetupStruct test50 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest50, sizeof(dataTest50)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState5: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState5_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState5_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState5_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test50, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test50, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState5");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState5_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test50, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState5_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState5_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M  )));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vForce3P92M     , VI.GetForceV     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vForce22M       , VI.GetForceV     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fvRange3P92M    , VI.GetForceVRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fvRange22M      , VI.GetForceVRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins     , iClampMax       , VI.GetClampImax  (pins     ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M  , VI.GetClampImin  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M    , VI.GetClampImin  (pins22M  ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureVRange(pins22M, mvRange22M);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins3P92M, vMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureVAverage(pins22M, vMeasM1D22M, utlVoid22M);
            VI.MeasureIAverage(pins3P92M, iMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeasM1D22M, utlVoid22M);
            if (isSim()) {
                vMeasM1D3P92M = mvExpect3P92M;
                vMeasM1D22M   = mvExpect22M;
                iMeasM1D3P92M = miExpect3P92M;
                iMeasM1D22M   = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeasM1D3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, mvExpect22M, vMeasM1D22M, percent * mvExpect22M));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeasM1D3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeasM1D22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState5: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState6");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        const double vForce3P92M(0.98);
        const double vForce22M(1.76);
        const double fvRange3P92M(2.0);
        const double fvRange22M(2.0);
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_LOCAL); // derived from prev test
        const VI_CONNECT_MODE connectMode22M(VI_MODE_LOCAL);
        const double mvRange3P92M(2.0);
        const double mvRange22M(2.0);
        const double miRange(300.0e-9);
        const double mvExpect3P92M(0.98);
        const double mvExpect22M(1.76);
        const double miExpect3P92M(250.0e-9);
        const double miExpect22M(80.0e-9);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        FloatM1D vMeasM1D3P92M;
        FloatM1D vMeasM1D22M;
        FloatM1D iMeasM1D3P92M;
        FloatM1D iMeasM1D22M;

        InputTaskData dataTest60[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M+pgRes22M", FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M+pgRes22M", FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes3P92M"         , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes22M"           , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes22M"           , modeLocal       , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes22M"           , FloatM("1.76V") , false, 1 },
        };
        UTL_DeviceSetupStruct test60 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest60, sizeof(dataTest60)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState6: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState6_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceI(pins, 2.0e-3); // preconditioning to 2mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState6_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState6_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test60, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test60, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState6");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState6_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test60, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState6_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState6_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M  )));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vForce3P92M     , VI.GetForceV     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vForce22M       , VI.GetForceV     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fvRange3P92M    , VI.GetForceVRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fvRange22M      , VI.GetForceVRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins     , iClampMax       , VI.GetClampImax  (pins     ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M  , VI.GetClampImin  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M    , VI.GetClampImin  (pins22M  ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureVRange(pins22M, mvRange22M);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins3P92M, vMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureVAverage(pins22M, vMeasM1D22M, utlVoid22M);
            VI.MeasureIAverage(pins3P92M, iMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeasM1D22M, utlVoid22M);
            if (isSim()) {
                vMeasM1D3P92M = mvExpect3P92M;
                vMeasM1D22M   = mvExpect22M;
                iMeasM1D3P92M = miExpect3P92M;
                iMeasM1D22M   = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeasM1D3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, mvExpect22M, vMeasM1D22M, percent * mvExpect22M));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeasM1D3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeasM1D22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState6: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState7a");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M(pins22M.GetNumPins());
        const double vForce3P92M(0.98);
        const double vForce22M(0.98);
        const double fvRange3P92M(2.0);
        const double fvRange22M(2.0);
        const double iClampMax(300.0e-9);
        const double iClampMin3P92M(-300.0e-9);
        const double iClampMin22M(-300.0e-9);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode22M(VI_MODE_REMOTE);
        const double mvRange3P92M(2.0);
        const double mvRange22M(2.0);
        const double miRange(300.0e-9);
        const double mvExpect3P92M(0.98);
        const double mvExpect22M(0.98);
        const double miExpect3P92M(250.0e-9);
        const double miExpect22M(44.55e-9);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M(numPins22M, UTL_VOID);
        FloatM1D vMeasM1D3P92M;
        FloatM1D vMeasM1D22M;
        FloatM1D iMeasM1D3P92M;
        FloatM1D iMeasM1D22M;

        InputTaskData dataTest70[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes3P92M+pgRes22M", FloatM("0.98V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes3P92M+pgRes22M", FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes3P92M"         , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes22M"           , FloatM("300nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M+pgRes22M", modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test70 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest70, sizeof(dataTest70)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.5); // preconditioning to 1.5V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState7a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test70, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test70, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState7a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState7a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test70, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState7a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M  )));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vForce3P92M     , VI.GetForceV     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vForce22M       , VI.GetForceV     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fvRange3P92M    , VI.GetForceVRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fvRange22M      , VI.GetForceVRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins     , iClampMax       , VI.GetClampImax  (pins     ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iClampMin3P92M  , VI.GetClampImin  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iClampMin22M    , VI.GetClampImin  (pins22M  ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureVRange(pins22M, mvRange22M);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins3P92M, vMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureVAverage(pins22M, vMeasM1D22M, utlVoid22M);
            VI.MeasureIAverage(pins3P92M, iMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M, iMeasM1D22M, utlVoid22M);
            if (isSim()) {
                vMeasM1D3P92M = mvExpect3P92M;
                vMeasM1D22M   = mvExpect22M;
                iMeasM1D3P92M = miExpect3P92M;
                iMeasM1D22M   = miExpect22M;
            }

            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeasM1D3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, mvExpect22M, vMeasM1D22M, percent * mvExpect22M));
            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeasM1D3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M, miExpect22M, iMeasM1D22M, percent * miExpect22M));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7a: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState7b");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10(pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10(-0.25);
        const double vForce500(-9.0);
        const double fvRange10(-2.0);
        const double fvRange500(-20.0);
        const double iClampMax10(30.0e-3);
        const double iClampMax500(30.0e-3);
        const double iClampMin10(-30.0e-3);
        const double iClampMin500(-30.0e-3);
        const VI_CONNECT_MODE connectMode10(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double mvRange10(2.0);
        const double mvRange500(20.0);
        const double miRange10(30.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10(-0.25);
        const double mvExpect500(-9.0);
        const double miExpect10(-25.0e-3);
        const double miExpect500(-18.0e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10(numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest71[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes10"            , FloatM("-0.25V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes10"            , FloatM("-2.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes500"           , FloatM("-9.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes500"           , FloatM("-20.0V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes10"            , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500"           , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test71 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest71, sizeof(dataTest71)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 4.0); // preconditioning to 4V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 4.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState7b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test71, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test71, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState7b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState7b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test71, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState7b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);
            TIME.Wait(3.0e-3);

            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState8a");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10(pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10(0.25);
        const double vForce500(0.25);
        const double fvRange10(2.0);
        const double fvRange500(2.0);
        const double iClampMax10(30.0e-3);
        const double iClampMax500(3.0e-3);
        const double iClampMin10(-30.0e-3);
        const double iClampMin500(-3.0e-3);
        const VI_CONNECT_MODE connectMode10(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double mvRange10(2.0);
        const double mvRange500(2.0);
        const double miRange10(30.0e-3);
        const double miRange500(3.0e-3);
        const double mvExpect10(0.25);
        const double mvExpect500(0.25);
        const double miExpect10(25.0e-3);
        const double miExpect500(500.0e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10(numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest80[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes10+pgRes500"   , FloatM("0.25V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes10+pgRes500"   , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes10"            , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500"           , FloatM("3mA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test80 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest80, sizeof(dataTest80)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 3.0e-3); // preconditioning to 3mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 3.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState8a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test80, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test80, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState8a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState8a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test80, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState8a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8a_end");
#endif
            TIME.Wait(3.0e-3); // posted delay for force

            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);

            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8a: end" << std::endl << std::endl;
    }

    subTestHeader("SetVoltageMvMiNonGangState8b");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10(pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10(1.5);
        const double vForce500(9.0);
        const double fvRange10(2.0);
        const double fvRange500(20.0);
        const double iClampMax10(300.0e-3);
        const double iClampMax500(30.0e-3);
        const double iClampMin10(-300.0e-3);
        const double iClampMin500(-30.0e-3);
        const VI_CONNECT_MODE connectMode10(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double mvRange10(2.0);
        const double mvRange500(20.0);
        const double miRange10(300.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10(1.5);
        const double mvExpect500(9.0);
        const double miExpect10(150.0e-3);
        const double miExpect500(18.0e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10(numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest03[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test03 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest03, sizeof(dataTest03)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest81[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes10"            , FloatM("1.5V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes10"            , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes500"           , FloatM("9.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes500"           , FloatM("20.0V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes10"            , FloatM("-300mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes500"           , FloatM("-30mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test81 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest81, sizeof(dataTest81)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 3.0e-3); // preconditioning to 3mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 3.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState8b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test81, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test81, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetVoltageMvMiNonGangState8b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState8b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test81, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetVoltageMvMiNonGangState8b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);

            TIME.Wait(0.0); // Add a bit to the settling time to let force fully transition from 3mA to 1.5V. This prevents intermittent failures on the next measurement.

            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8b: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //----------------------------------
    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(SetVoltageMvMiNonGang)
#endif

#if ENABLE_CHANGE_VOLTAGE
#if ENABLE_ChangeVoltageMvMiNonGang
TEST(ChangeVoltageMvMiNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("ChangeVoltageMvMiNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping ChangeVoltageMvMiNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaChangeVoltageMvMiNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ChangeVoltageMvMiNonGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("ChangeVoltageMvMiNonGangState7a");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10(pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10(1.2);
        const double vForce500(1.2);
        const double fvRange10(2.0);
        const double fvRange500(2.0);
        const double iClampMax10(300.0e-3);
        const double iClampMax500(30.0e-3);
        const double iClampMin10(-300.0e-3);
        const double iClampMin500(-30.0e-3);
        const VI_CONNECT_MODE connectMode10(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double mvRange10(2.0);
        const double mvRange500(2.0);
        const double miRange10(300.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10(1.2);
        const double mvExpect500(1.2);
        const double miExpect10(120.0e-3);
        const double miExpect500(2.4e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10(numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest100[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test100 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest100, sizeof(dataTest100)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest110[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes10+pgRes500"   , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes10+pgRes500"   , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes10"            , FloatM("300mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500"           , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test110 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest110, sizeof(dataTest110)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7a_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test110, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test110, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7a");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test110, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7a_end");
#endif
            TIME.Wait(3.0e-3); // posted delay for force

            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10);
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10);
            VI.SetMeasureIRange(pins500, miRange500);

            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7a: end" << std::endl << std::endl;
    }

    subTestHeader("ChangeVoltageMvMiNonGangState7b");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10 (pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10 (-1.2);
        const double vForce500(-1.8);
        const double fvRange10 (2.0);
        const double fvRange500(2.0);
        const double iClampMax10 (300.0e-3);
        const double iClampMax500(300.0e-3);
        const double iClampMin10 (-300.0e-3);
        const double iClampMin500(-300.0e-3);
        const VI_CONNECT_MODE connectMode10 (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double mvRange10 (-2.0);
        const double mvRange500(-2.0);
        const double miRange10 (300.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10 (-1.2);
        const double mvExpect500(-1.8);
        const double miExpect10 (-120.0e-3);
        const double miExpect500(-3.6e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10 (numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest111[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes10"            , FloatM("-1.2V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes500"           , FloatM("-1.8V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10+pgRes500"   , modeLocal       , false, 1 },
        };
        UTL_DeviceSetupStruct test111 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest111, sizeof(dataTest111)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins,  300.0e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -300.0e-3, VI.GetClampImin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7b_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test111, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test111, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7b");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test111, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7b_end");
#endif
            TIME.Wait(3.0e-3); // posted delay for force

            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);
            TIME.Wait(1.0e-3);

            // swap MV/MI ordering
            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    subTestHeader("ChangeVoltageMvMiNonGangState7c");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10 (pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10 (1.2);
        const double vForce500(1.2);
        const double fvRange10 (2.0);
        const double fvRange500(2.0);
        const double iClampMax10 (300.0e-3);
        const double iClampMax500(30.0e-3);
        const double iClampMin10 (-300.0e-3);
        const double iClampMin500(-30.0e-3);
        const VI_CONNECT_MODE connectMode10 (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL);
        const double mvRange10 (2.0);
        const double mvRange500(2.0);
        const double miRange10 (300.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10 (1.2);
        const double mvExpect500(1.2);
        const double miExpect10 (120.0e-3);
        const double miExpect500(2.4e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10 (numPins10, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest112[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes10+pgRes500"   , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes10+pgRes500"   , FloatM("2.0V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes10"            , FloatM("-300mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes500"           , FloatM("-30mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test112 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest112, sizeof(dataTest112)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins10 , VI_TO_DUT, connectMode10 );
            VI.Connect(pins500, VI_TO_DUT, connectMode500);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7c_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7c_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test112, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test112, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7c");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7c_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test112, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7c_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7c: end" << std::endl;
    }

    subTestHeader("ChangeVoltageMvMiNonGangState7d");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10 (pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double vForce10 (-1.2);
        const double vForce500(-1.2);
        const double fvRange10 (2.0);
        const double fvRange500(2.0);
        const double iClampMax10 (300.0e-3);
        const double iClampMax500(300.0e-3);
        const double iClampMin10 (-300.0e-3);
        const double iClampMin500(-300.0e-3);
        const VI_CONNECT_MODE connectMode10 (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL );
        const double mvRange10 (2.0);
        const double mvRange500(2.0);
        const double miRange10 (300.0e-3);
        const double miRange500(30.0e-3);
        const double mvExpect10 (-1.2);
        const double mvExpect500(-1.2);
        const double miExpect10 (-120.0e-3);
        const double miExpect500(-2.4e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10 (numPins10 , UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10 ;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10 ;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest113[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes10+pgRes500"   , FloatM("-1.2V") , false, 1 },
        };
        UTL_DeviceSetupStruct test113 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest113, sizeof(dataTest113)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7d_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins10 , VI_TO_DUT, connectMode10 );
            VI.Connect(pins500, VI_TO_DUT, connectMode500);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);

            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7d_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7d_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test113, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test113, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeVoltageMvMiNonGangState7d");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7d_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test113, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeVoltageMvMiNonGangState7d_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7d_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , vForce10      , VI.GetForceV     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fvRange10     , VI.GetForceVRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMax10   , VI.GetClampImax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , iClampMin10   , VI.GetClampImin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            if (isSim()) {
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7d: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------
    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(ChangeVoltageMvMiNonGang)
#endif
#endif

#if ENABLE_SetCurrentMiMvNonGang
TEST(SetCurrentMiMvNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("SetCurrentMiMvNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping SetCurrentMiMvNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaSetCurrentMiMvNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping SetCurrentMiMvNonGang" << endl;
        return;
    }

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("SetCurrentMiMvNonGangState1a");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest200[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M"            , modeLocal       , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes511K"          , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test200 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest200, sizeof(dataTest200)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest210[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3.0uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2.0V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test210 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest210, sizeof(dataTest210)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1a_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test210, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test210, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test210, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "DUTApplCurrentMiMvNonGangState1a: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState1b");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest211[] = {
            // taskEnum                                  , pins                 , value            , rtv  , tc
            // ------------------------------------------, ---------------------, -----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.5uA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M"            , FloatM("1.5e-06"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes511K"          , FloatM("3.0e-06"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("-2.0V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test211 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest211, sizeof(dataTest211)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1b_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test211, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test211, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test211, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1b: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState1c");
    {
        const PinML pins("pgRes10+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins10 (pins10.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const double iForce10 (150.0e-3);
        const double iForce500(2.0e-3);
        const double fiRange10 (300.0e-3);
        const double fiRange500(3.0e-3);
        const double vClampMax10 (2.0);
        const double vClampMax500(2.0);
        const double vClampMin10 (-2.0);
        const double vClampMin500(-2.0);
        const VI_CONNECT_MODE connectMode10 (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const double miRange10 (300.0e-3);
        const double miRange500(3.0e-3);
        const double mvRange10 (2.0);
        const double mvRange500(2.0);
        const double miExpect10 (150.0e-3);
        const double miExpect500(2.0e-3);
        const double mvExpect10 (1.5);
        const double mvExpect500(1.0);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid10 (numPins10 , UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D vMeasM1D10;
        FloatM1D vMeasM1D500;
        FloatM1D iMeasM1D10;
        FloatM1D iMeasM1D500;

        InputTaskData dataTest200[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes10"            , modeRemote      , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500"           , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test200 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest200, sizeof(dataTest200)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest212[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes10"            , FloatM("150mA") , true , 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes500"           , FloatM("2mA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes10"            , FloatM("300mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500"           , FloatM("3.0mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes10+pgRes500"   , FloatM("2V")    , false, 1 },
        };
        UTL_DeviceSetupStruct test212 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest212, sizeof(dataTest212)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1c_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceV(pins, DEFAULT_VOLTAGE);
            VI.Connect(pins, VI_DISCONNECTED, VI_MODE_LOCAL);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1c_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1c_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test212, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test212, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState1c");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1c_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test212, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState1c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1c_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins10 , connectMode10 , VI.GetConnectMode(pins10 )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkClose(pins10 , iForce10      , VI.GetForceI     (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , fiRange10     , VI.GetForceIRange(pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , vClampMax10   , VI.GetClampVmax  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins10 , vClampMin10   , VI.GetClampVmin  (pins10 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins10 , miRange10 );
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureVRange(pins10 , mvRange10 );
            VI.SetMeasureVRange(pins500, mvRange500);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins10 , iMeasM1D10 , utlVoid10 );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins10 , vMeasM1D10 , utlVoid10 );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            if (isSim()) {
                iMeasM1D10  = miExpect10 ;
                iMeasM1D500 = miExpect500;
                vMeasM1D10  = mvExpect10 ;
                vMeasM1D500 = mvExpect500;
            }

            CHECK(UT_DEBUG::checkClose(pins10 , miExpect10 , iMeasM1D10 , percent * miExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins10 , mvExpect10 , vMeasM1D10 , percent * mvExpect10 ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1c: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState2");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.2e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest220[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes511K"          , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes511K"          , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M"            , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test220 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest220, sizeof(dataTest220)/sizeof(InputTaskData));

        InputTaskData dataTest221[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M"            , FloatM("1.2uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M"            , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M"            , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M"            , FloatM("-2V")   , false, 1 },
        };
        UTL_DeviceSetupStruct test221 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest221, sizeof(dataTest221)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState2: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState2_preCon");
#endif
            VI.Initialize(pins);
            VI.ForceI(pins, DEFAULT_CURRENT);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState2_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState2_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test220, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test221, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test220, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState2");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState2_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test220, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test221, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState2_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState2_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState2: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState3a");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest230a[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M"            , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test230a = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest230a, sizeof(dataTest230a)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 1.0); // preconditioning to 1V
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState3a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test230a, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test230a, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState3a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState3a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test230a, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState3a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3a: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState3b");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest231b[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3.0uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M"            , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test231b = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest231b, sizeof(dataTest231b)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 1.0); // preconditioning to 1V
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState3b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test231b, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test231b, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState3b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState3b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test231b, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState3b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState3b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3b: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState4");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest202[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3"               , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test202 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest202, sizeof(dataTest202)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest240[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3.0uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M"            , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test240 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest240, sizeof(dataTest240)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState4: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState4_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 20e-3); // preconditioning to 20mA
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 20e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState4_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState4_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test240, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test240, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState4");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState4_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test240, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState4_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState4_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState4: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState5");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.8e-6);
        const double iForce511K (2.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.8e-6);
        const double miExpect511K(2.5e-6);
        const double mvExpect1M  (1.8);
        const double mvExpect511K(1.28);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest250[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("2.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3.0uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M"            , FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M"            , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes511K"          , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M"            , modeRemote      , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M"            , FloatM("1.8uA") , false, 1 },
        };
        UTL_DeviceSetupStruct test250 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest250, sizeof(dataTest250)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState5: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState5_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceV(pins, 1.0); // preconditioning to 1V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState5_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState5_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test250, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test250, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState5");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState5_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test250, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState5_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState5_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState5: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState6");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.2e-6);
        const double iForce511K (1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (6.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(1.2e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(0.6132);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest260[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M"            , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("2.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes511K"          , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M"            , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M"            ,  modeRemote     , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M+pgRes511K"  , FloatM("1.2uA") , false, 1 },
        };
        UTL_DeviceSetupStruct test260 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest260, sizeof(dataTest260)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState6: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState6_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceI(pins, 200.0e-3); // preconditioning to 200mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 200.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState6_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState6_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test260, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test260, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState6");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState6_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test260, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState6_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState6_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState6: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState7a");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double iForce500(10.0e-3);
        const double iForce5K (10.0e-3);
        const double fiRange500(30.0e-3);
        const double fiRange5K (30.0e-3);
        const double vClampMax500(6.0);
        const double vClampMax5K (60.0);
        const double vClampMin500(-6.0);
        const double vClampMin5K (-60.0);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_REMOTE);
        const double miRange500(30.0e-3);
        const double miRange5K (30.0e-3);
        const double mvRange500(6.0);
        const double mvRange5K (60.0);
        const double miExpect500(10.0e-3);
        const double miExpect5K (10.0e-3);
        const double mvExpect500(5.0);
        const double mvExpect5K (50.0);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K, UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K;

        InputTaskData dataTest270[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes500+pgRes5K"   , FloatM("10mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500+pgRes5K"   , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes500"           , FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes5K"            , FloatM("60V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500+pgRes5K"   , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test270 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest270, sizeof(dataTest270)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.5); // preconditioning to 1.5V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState7a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test270, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test270, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState7a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState7a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test270, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState7a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iForce5K      , VI.GetForceI     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fiRange5K     , VI.GetForceIRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMax5K   , VI.GetClampVmax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMin5K   , VI.GetClampVmin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            if (isSim()) {
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7a: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState7b");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double iForce500(-10.0e-3);
        const double iForce5K (-2.4e-3);
        const double fiRange500(-30.0e-3);
        const double fiRange5K (-3.0e-3);
        const double vClampMax500(6.0);
        const double vClampMax5K (20.0);
        const double vClampMin500(-6.0);
        const double vClampMin5K (-20.0);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_LOCAL);
        const double miRange500(30.0e-3);
        const double miRange5K (3.0e-3);
        const double mvRange500(6.0);
        const double mvRange5K (20.0);
        const double miExpect500(-10.0e-3);
        const double miExpect5K (-2.4e-3);
        const double mvExpect500(-5.0);
        const double mvExpect5K (-12.0);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K, UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K;

        InputTaskData dataTest271[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes500"           , FloatM("-10mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500"           , FloatM("-20mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes5K"            , FloatM("-2.4mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes5K"            , FloatM("-3.0mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes500"           , FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes5K"            , FloatM("20V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500+pgRes5K"   , modeLocal       , false, 1 },
        };
        UTL_DeviceSetupStruct test271 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest271, sizeof(dataTest271)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.5); // preconditioning to 1.5V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState7b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test271, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test271, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState7b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState7b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test271, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState7b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iForce5K      , VI.GetForceI     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fiRange5K     , VI.GetForceIRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMax5K   , VI.GetClampVmax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMin5K   , VI.GetClampVmin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            if (isSim()) {
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
        }
        if (isDebug)
            std::cout << "DUTSetCurrentMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState8a");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double iForce500(10.0e-3);
        const double iForce5K (10.0e-3);
        const double fiRange500(30.0e-3);
        const double fiRange5K (30.0e-3);
        const double vClampMax500(6.0);
        const double vClampMax5K (60.0);
        const double vClampMin500(-6.0);
        const double vClampMin5K (-60.0);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_REMOTE);
        const double miRange500(30.0e-3);
        const double miRange5K (30.0e-3);
        const double mvRange500(6.0);
        const double mvRange5K (60.0);
        const double miExpect500(10.0e-3);
        const double miExpect5K (10.0e-3);
        const double mvExpect500(5.0);
        const double mvExpect5K (50.0);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K, UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K;

        InputTaskData dataTest280[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes500+pgRes5K"   , FloatM("10mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500+pgRes5K"   , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes500"           , FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes5K"            , FloatM("60V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500+pgRes5K"   , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test280 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest280, sizeof(dataTest280)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 200.0e-3); // preconditioning to 200mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 200.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("DUTSetCurrentMvMiNonGangState8a_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState8a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test280, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test280, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState8a");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState8a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test280, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState8a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iForce5K      , VI.GetForceI     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fiRange5K     , VI.GetForceIRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMax5K   , VI.GetClampVmax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMin5K   , VI.GetClampVmin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            if (isSim()) {
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8a: end" << std::endl << std::endl;
    }

    subTestHeader("SetCurrentMiMvNonGangState8b");
    {
        const PinML pins("pgRes3P92M+pgRes22M");

        const int numPins(pins.GetNumPins());
        const int numPins3P92M(pins3P92M.GetNumPins());
        const int numPins22M  (pins22M.GetNumPins());
        const double iForce3P92M(-200.0e-9);
        const double iForce22M  (-50.0e-9);
        const double fiRange3P92M(-300.0e-9);
        const double fiRange22M  (-300.0e-9);
        const double vClampMax3P92M(2.0);
        const double vClampMax22M  (2.0);
        const double vClampMin3P92M(-2.0);
        const double vClampMin22M  (-2.0);
        const VI_CONNECT_MODE connectMode3P92M(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode22M  (VI_MODE_LOCAL);
        const double miRange3P92M(300.0e-9);
        const double miRange22M  (300.0e-9);
        const double mvRange3P92M(2.0);
        const double mvRange22M  (2.0);
        const double miExpect3P92M(-200.0e-9);
        const double miExpect22M  (-50.0e-9);
        const double mvExpect3P92M(-0.784);
        const double mvExpect22M  (-1.1);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3P92M(numPins3P92M, UTL_VOID);
        FloatM1D utlVoid22M  (numPins22M  , UTL_VOID);
        FloatM1D iMeasM1D3P92M;
        FloatM1D iMeasM1D22M  ;
        FloatM1D vMeasM1D3P92M;
        FloatM1D vMeasM1D22M  ;

        InputTaskData dataTest203[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes3P92M+pgRes22M", modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test203 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest203, sizeof(dataTest203)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest281[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes3P92M"         , FloatM("-200nA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes22M"           , FloatM("-50nA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes3P92M"         , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes22M"           , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes22M"           , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test281 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest281, sizeof(dataTest281)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, -100.0e-9); // preconditioning to -100nA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, -100.0e-9, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8b_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState8b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test281, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test281, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentMiMvNonGangState8b");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState8b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test281, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentMiMvNonGangState8b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins3P92M, connectMode3P92M, VI.GetConnectMode(pins3P92M)));
            CHECK(UT_DEBUG::checkEqual(pins22M  , connectMode22M  , VI.GetConnectMode(pins22M  )));
            CHECK(UT_DEBUG::checkClose(pins3P92M, iForce3P92M     , VI.GetForceI     (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , iForce22M       , VI.GetForceI     (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, fiRange3P92M    , VI.GetForceIRange(pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , fiRange22M      , VI.GetForceIRange(pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vClampMax3P92M  , VI.GetClampVmax  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vClampMax22M    , VI.GetClampVmax  (pins22M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins3P92M, vClampMin3P92M  , VI.GetClampVmin  (pins3P92M), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins22M  , vClampMin22M    , VI.GetClampVmin  (pins22M  ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins3P92M, miRange3P92M);
            VI.SetMeasureIRange(pins22M  , miRange22M  );
            VI.SetMeasureVRange(pins3P92M, mvRange3P92M);
            VI.SetMeasureVRange(pins22M  , mvRange22M  );
            TIME.Wait(8.0e-3); // posted delay for measure

            VI.MeasureIAverage(pins3P92M, iMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureIAverage(pins22M  , iMeasM1D22M  , utlVoid22M  );
            VI.MeasureVAverage(pins3P92M, vMeasM1D3P92M, utlVoid3P92M);
            VI.MeasureVAverage(pins22M  , vMeasM1D22M  , utlVoid22M  );
            if (isSim()) {
                iMeasM1D3P92M = miExpect3P92M;
                iMeasM1D22M   = miExpect22M  ;
                vMeasM1D3P92M = mvExpect3P92M;
                vMeasM1D22M   = mvExpect22M  ;
            }

            CHECK(UT_DEBUG::checkClose(pins3P92M, miExpect3P92M, iMeasM1D3P92M, percent * miExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M  , miExpect22M  , iMeasM1D22M  , percent * miExpect22M  ));
            CHECK(UT_DEBUG::checkClose(pins3P92M, mvExpect3P92M, vMeasM1D3P92M, percent * mvExpect3P92M));
            CHECK(UT_DEBUG::checkClose(pins22M  , mvExpect22M  , vMeasM1D22M  , percent * mvExpect22M  ));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8b: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //----------------------------------
    VI.Force(pinsNonGang, VI_FORCE_I, 0.0, 3.0e-3, MAX_VCLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(SetCurrentMiMvNonGang)
#endif


#if ENABLE_CHANGE_CURRENT
#if ENABLE_ChangeCurrentMiMvNonGang
TEST(ChangeCurrentMiMvNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("ChangeCurrentMiMvNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping ChangeCurrentMiMvNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaChangeCurrentMiMvNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping ChangeCurrentMiMvNonGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("ChangeCurrentMiMvNonGangState8a");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.5e-6);
        const double iForce511K (1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.5e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest300[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test300 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest300, sizeof(dataTest300)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest310[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("1.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes1M+pgRes511K"  , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 },
        };
        UTL_DeviceSetupStruct test310 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest310, sizeof(dataTest310)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 10.0e-3); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10.0e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8a_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test310, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test310, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8a");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test310, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8a: end" << std::endl << std::endl;
    }

    subTestHeader("ChangeCurrentMiMvNonGangState8b");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.5e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.5e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest311[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M"            , FloatM("-1.2uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes511K"          , FloatM("-1.5uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeLocal       , false, 1 },
        };
        UTL_DeviceSetupStruct test311 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest311, sizeof(dataTest311)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8b_preCon");
#endif
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 1.0e-6); // preconditioning to 1uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0e-6, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins,  2.0, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -2.0, VI.GetClampVmin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8b_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test311, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test311, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8b");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test311, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8b: end" << std::endl << std::endl;
    }

    subTestHeader("ChangeCurrentMiMvNonGangState8c");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double iForce500(10.0e-3);
        const double iForce5K (10.0e-3);
        const double fiRange500(30.0e-3);
        const double fiRange5K (30.0e-3);
        const double vClampMax500(6.0);
        const double vClampMax5K (60.0);
        const double vClampMin500(-6.0);
        const double vClampMin5K (-60.0);
        const VI_CONNECT_MODE connectMode500(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_LOCAL);
        const double miRange500(30.0e-3);
        const double miRange5K (30.0e-3);
        const double mvRange500(6.0);
        const double mvRange5K (60.0);
        const double miExpect500(10.0e-3);
        const double miExpect5K (10.0e-3);
        const double mvExpect500(5.0);
        const double mvExpect5K (50.0);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K, UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K;

        InputTaskData dataTest312[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes500+pgRes5K"   , FloatM("10mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500+pgRes5K"   , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes500"           , FloatM("-6V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes5K"            , FloatM("-60V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test312 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest312, sizeof(dataTest312)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins500, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Connect(pins5K , VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 10e-3); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, VI_MODE_REMOTE, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , VI_MODE_LOCAL , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8c_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8c_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test312, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test312, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8c");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8c_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test312, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8c_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iForce5K      , VI.GetForceI     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fiRange5K     , VI.GetForceIRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMax5K   , VI.GetClampVmax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMin5K   , VI.GetClampVmin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );

            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            if (isSim()) {
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8c: end" << std::endl << std::endl;
    }

    subTestHeader("ChangeCurrentMiMvNonGangState8d");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (2.0);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_LOCAL);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.2e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.61);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest313[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("-1.2uA"), false, 1 },
        };
        UTL_DeviceSetupStruct test313 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest313, sizeof(dataTest313)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8d_preCon");
#endif
            // VI.Initialize(pins);
            VI.Connect(pins1M  , VI_TO_DUT, connectMode1M  );
            VI.Connect(pins511K, VI_TO_DUT, connectMode511K);
            VI.ForceI(pins, 1.5e-6); // preconditioning to 1.5uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5e-6, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins,  2.0, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -2.0, VI.GetClampVmin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8d_start");
#endif
            {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8d_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test313, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test313, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ChangeCurrentMiMvNonGangState8d");
#endif
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8d_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test313, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ChangeCurrentMiMvNonGangState8d_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8d_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8d: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------
    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(ChangeCurrentMiMvNonGang)
#endif
#endif

#if ENABLE_AllowedLevelsNonGang
TEST(AllowedLevelsNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("AllowedLevelsNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping AllowedLevelsNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaAllowedLevelsNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping AllowedLevelsNonGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("MaxAllowedCurrentNonGangState7a");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double vForce1M   (1.2);
        const double vForce511K (1.2);
        const double fvRange1M  (2.0);
        const double fvRange511K(2.0);
        const double iClampMax1M  (3.0e-6);
        const double iClampMax511K(3.0e-6);
        const double iClampMin1M  (-3.0e-6);
        const double iClampMin511K(-3.0e-6);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(1.2);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(2.35e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest400[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test400 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest400, sizeof(dataTest400)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest410[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("3uA")   , false, 1 },
        };
        UTL_DeviceSetupStruct test410 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest410, sizeof(dataTest410)/sizeof(InputTaskData));

        InputTaskData dataTest411[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
#if ENABLE_CHANGE_VOLTAGE //QQQ take out whole test?
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes1M+pgRes511K"  , FloatM("1.2V")  , false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("3uA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes1M+pgRes511K"  , FloatM("1.2V")  , false, 1 },
#endif
        };
        UTL_DeviceSetupStruct test411 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest411, sizeof(dataTest411)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.0); // preconditioning to 1.0V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7a_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7a_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test410, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test411, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test410, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test411, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7a");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7a_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test410, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test411, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7a_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7a_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);

            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7a: end" << std::endl << std::endl;
    }
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("MaxAllowedCurrentNonGangState7b");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double vForce1M   (-1.2);
        const double vForce511K (-1.2);
        const double fvRange1M  (2.0);
        const double fvRange511K(2.0);
        const double iClampMax1M  (3.0e-6);
        const double iClampMax511K(3.0e-6);
        const double iClampMin1M  (-3.0e-6);
        const double iClampMin511K(-3.0e-6);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-1.2);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-2.35e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest412[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("-3uA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test412 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest412, sizeof(dataTest412)/sizeof(InputTaskData));

        InputTaskData dataTest413[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes1M+pgRes511K"  , FloatM("-1.2V") , false, 1 },
        };
        UTL_DeviceSetupStruct test413 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest413, sizeof(dataTest413)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.0); // preconditioning to 1.0V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7b_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7b_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test412, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test413, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test412, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test413, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7b");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7b_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test412, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test413, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7b_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7b_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);

            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7b: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("MaxAllowedCurrentNonGangState7c");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double vForce1M   (1.2);
        const double vForce511K (1.2);
        const double fvRange1M  (2.0);
        const double fvRange511K(2.0);
        const double iClampMax1M  (2.5e-6);
        const double iClampMax511K(3.0e-6);
        const double iClampMin1M  (-3.0e-6);
        const double iClampMin511K(-3.0e-6);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(1.2);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(2.35e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest416[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("-3uA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M"            , FloatM("2.5uA") , false, 1 },
        };
        UTL_DeviceSetupStruct test416 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest416, sizeof(dataTest416)/sizeof(InputTaskData));

        InputTaskData dataTest417[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes1M+pgRes511K"  , FloatM("1.2V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test417 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest417, sizeof(dataTest417)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.5); // preconditioning to 1.5V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7c_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7c_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test416, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test417, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test416, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test417, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7c");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7c_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test416, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test417, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7c_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);

            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7c: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_VOLTAGE
    subTestHeader("MaxAllowedCurrentNonGangState7d");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double vForce1M   (1.2);
        const double vForce511K (1.2);
        const double fvRange1M  (2.0);
        const double fvRange511K(2.0);
        const double iClampMax1M  (2.5e-6);
        const double iClampMax511K(2.5e-6);
        const double iClampMin1M  (-2.0e-6);
        const double iClampMin511K(-2.5e-6);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(1.2);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(2.35e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest418[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("2.5uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes1M"            , FloatM("-2uA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test418 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest418, sizeof(dataTest418)/sizeof(InputTaskData));

        InputTaskData dataTest419[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes1M+pgRes511K"  , FloatM("1.2V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test419 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest419, sizeof(dataTest419)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7d_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 1.0); // preconditioning to 1.0V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7d_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7d_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test418, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test419, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test418, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test419, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7d");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7d_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test418, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test419, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7d_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7d_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);

            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7d: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("MaxAllowedCurrentNonGangState7e");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const VI_FORCE_TYPE forceType1M  (VI_FORCE_V);
        const VI_FORCE_TYPE forceType511K(VI_FORCE_I);
        const double vForce1M   (1.5);
        const double iForce511K (1.0e-6);
        const double fvRange1M  (2.0);
        const double fiRange511K(3.0e-6);
        const double iClampMax1M  (300.0e-6);
        const double vClampMax511K(2.0);    // FI skips vClamp
        const double iClampMin1M  (-250.0e-6); // FV ignores iClamp
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (1.5);
        const double mvExpect511K(0.511);
        const double miExpect1M  (1.5e-6);
        const double miExpect511K(1.0e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest420[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes1M"            , FloatM("1.5V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M"            , FloatM("300uA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes1M"            , FloatM("-250uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("2V")    , false, 1 },
        };
        UTL_DeviceSetupStruct test420 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest420, sizeof(dataTest420)/sizeof(InputTaskData));
        InputTaskData dataTest421[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes511K"          , FloatM("1uA")   , false, 1 },
        };
        UTL_DeviceSetupStruct test421 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest421, sizeof(dataTest421)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7e: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7e_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins1M  , VI_FORCE_V, 1.2, 2.0, 3.0e-6); // preconditioning to 1.2V and iclamp of 3uA
            VI.Force(pins511K, VI_FORCE_I, 2.0e-6, 3.0e-6, 2.0); // preconditioning to 100uA and vclamp of 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , VI_FORCE_V, VI.GetForceType(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, VI_FORCE_I, VI.GetForceType(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , 1.2       , VI.GetForceV(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, 2.0e-6    , VI.GetForceI(pins511K), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7e_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7e_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test420, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test421, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test420, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test421, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedCurrentNonGangState7e");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7e_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test420, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test421, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedCurrentNonGangState7e_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7e_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , VI_FORCE_V, VI.GetForceType(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, VI_FORCE_I, VI.GetForceType(pins511K)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            TIME.Wait(3.0e-3); // posted delay for measure

            // swap MV/MI ordering
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7e: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("MaxAllowedCurrentNonGangState7f");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (1.2e-6);
        const double iForce511K (1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (1.8);
        const double vClampMax511K(1.8);
        const double vClampMin1M  (-1.8);
        const double vClampMin511K(-1.8);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(1.2e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(0.61);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest401[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test401 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest401, sizeof(dataTest401)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest422[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("1.8V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test422 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest422, sizeof(dataTest422)/sizeof(InputTaskData));

        InputTaskData dataTest423[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("1.2uA") , false, 1 },
        };
        UTL_DeviceSetupStruct test423 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest423, sizeof(dataTest423)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7f: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7f_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 1.5e-6); // preconditioning to 1.5uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.5e-6, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7f_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7f_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test422, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test423, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test422, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test423, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7f");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7f_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test422, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test423, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7f_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7f_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7f: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("MaxAllowedCurrentNonGangState7g");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (1.8);
        const double vClampMax511K(1.8);
        const double vClampMin1M  (-1.8);
        const double vClampMin511K(-1.8);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_LOCAL);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.2e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.61);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest424[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("-1.8V") , false, 1 },
        };
        UTL_DeviceSetupStruct test424 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest424, sizeof(dataTest424)/sizeof(InputTaskData));

        InputTaskData dataTest425[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("-1.2uA"), false, 1 },
        };
        UTL_DeviceSetupStruct test425 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest425, sizeof(dataTest425)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7g: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7g_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 1.0e-6); // preconditioning to 1uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0e-6, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7g_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7g_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test424, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test425, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test424, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test425, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7g");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7g_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test424, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test425, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7g_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7g_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7g: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("MaxAllowedCurrentNonGangState7h");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (1.8);
        const double vClampMax511K(2.0);
        const double vClampMin1M  (-2.0);
        const double vClampMin511K(-2.0);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_LOCAL);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.2e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.61);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest426[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("-2V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M"            , FloatM("1.8V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test426 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest426, sizeof(dataTest426)/sizeof(InputTaskData));

        InputTaskData dataTest427[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("-1.2uA"), false, 1 },
        };
        UTL_DeviceSetupStruct test427 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest427, sizeof(dataTest427)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7h: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7h_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 1.0e-6); // preconditioning to 1uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0e-6, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7h_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7h_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test426, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test427, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test426, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test427, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7h");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7h_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test426, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test427, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7h_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7h_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7h: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT
    subTestHeader("MaxAllowedCurrentNonGangState7i");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.2e-6);
        const double fiRange1M  (3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (1.8);
        const double vClampMax511K(1.8);
        const double vClampMin1M  (-1.5);
        const double vClampMin511K(-1.8);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_LOCAL);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.2e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.61);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest428[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("1.8V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M"            , FloatM("-1.5V") , false, 1 },
        };
        UTL_DeviceSetupStruct test428 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest428, sizeof(dataTest428)/sizeof(InputTaskData));

        InputTaskData dataTest429[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes1M+pgRes511K"  , FloatM("-1.2uA"), false, 1 },
        };
        UTL_DeviceSetupStruct test429 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest429, sizeof(dataTest429)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7i: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7i_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 1.0e-6); // preconditioning to 1uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0e-6, VI.GetForceI(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7i_start");
#endif
            {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7i_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test428, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test429, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test428, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test429, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("MaxAllowedVoltageNonGangState7i");
#endif
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7i_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test428, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test429, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("MaxAllowedVoltageNonGangState7i_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7i_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7i: end" << std::endl << std::endl;
    }
#endif
    //----------------------------------
    // clean-up
    //---------------------------------
    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(AllowedLevelsNonGang)
#endif

#if ENABLE_MixVoltageCurrentNonGang
TEST(MixVoltageCurrentNonGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("MixVoltageCurrentNonGang")));
    if (resistorCalFail) {
        std::cout << "Skipping MixVoltageCurrentNonGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaMixVoltageCurrentNonGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping MixVoltageCurrentNonGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    subTestHeader("ApplyAndChangeVoltageNonGang");
    do {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double vForce1M   (1.2);
        const double vForce511K (0.8);
        const double fvRange1M  (2.0);
        const double fvRange511K(2.0);
        const double iClampMax1M  (3.0e-6);
        const double iClampMax511K(3.0e-6);
        const double iClampMin1M  (-3.0e-6);
        const double iClampMin511K(-3.0e-6);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvExpect1M  (1.2);
        const double mvExpect511K(0.8);
        const double miExpect1M  (1.2e-6);
        const double miExpect511K(1.57e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest500[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M+pgRes511K"  , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test500 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest500, sizeof(dataTest500)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest510[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes1M"            , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes1M+pgRes511K"  , FloatM("3uA")   , false, 1 },
#if ENABLE_CHANGE_VOLTAGE
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes511K"          , FloatM("0.8V")  , false, 1 },
#else
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes511K"          , FloatM("0.8V")  , false, 1 },
#endif
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes1M"            , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test510 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest510, sizeof(dataTest510)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;
        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 3.0e-6); // preconditioning to 1V and iclamp of 3uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 3.0e-6, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -3.0e-6, VI.GetClampImin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test510, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test510, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test510, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , vForce1M       , VI.GetForceV     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fvRange1M      , VI.GetForceVRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMax1M    , VI.GetClampImax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , iClampMin1M    , VI.GetClampImin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);

            if (isSim()) {
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    } while(0);

#if ENABLE_CHANGE_CURRENT
    subTestHeader("ApplyAndChangeCurrentNonGang");
    {
        const PinML pins("pgRes1M+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins1M  (pins1M.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce1M   (-1.2e-6);
        const double iForce511K (-1.5e-6);
        const double fiRange1M  (-3.0e-6);
        const double fiRange511K(3.0e-6);
        const double vClampMax1M  (1.8);
        const double vClampMax511K(1.8);
        const double vClampMin1M  (-1.8);
        const double vClampMin511K(-1.8);
        const VI_CONNECT_MODE connectMode1M  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_REMOTE);
        const double miRange1M  (3.0e-6);
        const double miRange511K(3.0e-6);
        const double mvRange1M  (2.0);
        const double mvRange511K(2.0);
        const double miExpect1M  (-1.2e-6);
        const double miExpect511K(-1.5e-6);
        const double mvExpect1M  (-1.2);
        const double mvExpect511K(-0.77);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1M  (numPins1M  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D iMeasM1D1M  ;
        FloatM1D iMeasM1D511K;
        FloatM1D vMeasM1D1M  ;
        FloatM1D vMeasM1D511K;

        InputTaskData dataTest511[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes1M"            , FloatM("-1.2uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes1M+pgRes511K"  , FloatM("-1.8V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes511K"          , FloatM("-1.5uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes511K"          , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test511 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest511, sizeof(dataTest511)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeCurrentNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_I, 1.0e-6, 3.0e-6, 2V); // preconditioning to 1mA and vclamp of 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0e-6, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -2.0, VI.GetClampVmin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentNonGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeCurrentNonGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test511, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test511, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeCurrentNonGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeCurrentNonGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test511, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeCurrentNonGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentNonGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));

            CHECK(UT_DEBUG::checkEqual(pins1M  , connectMode1M  , VI.GetConnectMode(pins1M  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins1M  , iForce1M       , VI.GetForceI     (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iForce511K     , VI.GetForceI     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , fiRange1M      , VI.GetForceIRange(pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fiRange511K    , VI.GetForceIRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMax1M    , VI.GetClampVmax  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMax511K  , VI.GetClampVmax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins1M  , vClampMin1M    , VI.GetClampVmin  (pins1M  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vClampMin511K  , VI.GetClampVmin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins1M  , miRange1M  );
            VI.SetMeasureIRange(pins511K, miRange511K);
            VI.SetMeasureVRange(pins1M  , mvRange1M  );
            VI.SetMeasureVRange(pins511K, mvRange511K);

            VI.MeasureIAverage(pins1M  , iMeasM1D1M  , utlVoid1M  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            VI.MeasureVAverage(pins1M  , vMeasM1D1M  , utlVoid1M  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            if (isSim()) {
                iMeasM1D1M   = miExpect1M  ;
                iMeasM1D511K = miExpect511K;
                vMeasM1D1M   = mvExpect1M  ;
                vMeasM1D511K = mvExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins1M  , miExpect1M  , iMeasM1D1M  , percent * miExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
            CHECK(UT_DEBUG::checkClose(pins1M  , mvExpect1M  , vMeasM1D1M  , percent * mvExpect1M  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeCurrentNonGang: end" << std::endl << std::endl;
    }
#endif
    subTestHeader("SetVoltageAndCurrentNonGang");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double vForce500(5.0);
        const double iForce5K (2.4e-3);
        const double fvRange500(6.0);
        const double fiRange5K (3.0e-3);
        const double iClampMax500(25.0e-3);
        const double vClampMax5K (20.0);
        const double iClampMin500(-25.0e-3);
        const double vClampMin5K (-20.0);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_LOCAL);
        const double mvRange500(6.0);
        const double mvRange5K (20.0);
        const double miRange500(30.0e-3);
        const double miRange5K (3.0e-3);
        const double mvExpect500(5.0);
        const double mvExpect5K (12.0);
        const double miExpect500(10.0e-3);
        const double miExpect5K (2.4e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K , UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K ;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K ;

        InputTaskData dataTest512[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes500"           , FloatM("5V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pgRes500"           , FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500"           , FloatM("25mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes5K"            , FloatM("2.4mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes5K"            , FloatM("3.0mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes5K"            , FloatM("20V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500+pgRes5K"   , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test512 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest512, sizeof(dataTest512)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 30.0e-3); // preconditioning to 1V and iclamp of 30mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 30.0e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -30.0e-3, VI.GetClampImin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test512, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test512, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test512, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, VI_FORCE_V, VI.GetForceType(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , VI_FORCE_I, VI.GetForceType(pins5K )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, vForce500     , VI.GetForceV     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iForce5K      , VI.GetForceI     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fvRange500    , VI.GetForceVRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fiRange5K     , VI.GetForceIRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMax500  , VI.GetClampImax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMax5K   , VI.GetClampVmax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, iClampMin500  , VI.GetClampImin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vClampMin5K   , VI.GetClampVmin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            if (isSim()) {
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    }
#if ENABLE_CHANGE_CURRENT
    subTestHeader("SetVoltageAndCurrentNonGang");
    {
        const PinML pins("pgRes500+pgRes5K");

        const int numPins(pins.GetNumPins());
        const int numPins500(pins500.GetNumPins());
        const int numPins5K (pins5K.GetNumPins());
        const double iForce500(-8.0e-3);
        const double vForce5K (-1.2);
        const double fiRange500(30.0e-3);
        const double fvRange5K (2.0);
        const double vClampMax500(5.0);
        const double iClampMax5K (250.0e-6);
        const double vClampMin500(-5.0);
        const double iClampMin5K (-250.0e-6);
        const VI_CONNECT_MODE connectMode500(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K (VI_MODE_LOCAL);
        const double mvRange500(6.0);
        const double mvRange5K (2.0);
        const double miRange500(30.0e-3);
        const double miRange5K (300.0e-6);
        const double mvExpect500(-4.0);
        const double mvExpect5K (-1.2);
        const double miExpect500(-8.0e-3);
        const double miExpect5K (-240.0e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500(numPins500, UTL_VOID);
        FloatM1D utlVoid5K (numPins5K , UTL_VOID);
        FloatM1D vMeasM1D500;
        FloatM1D vMeasM1D5K ;
        FloatM1D iMeasM1D500;
        FloatM1D iMeasM1D5K ;

        InputTaskData dataTest513[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes500"           , FloatM("-8mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes500"           , FloatM("-5V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes5K"            , FloatM("-1.2V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes5K"            , FloatM("-250uA"), false, 1 },
        };
        UTL_DeviceSetupStruct test513 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest513, sizeof(dataTest513)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(pins500, VI_FORCE_I, 10.0e-3, 30.0e-3, 6.0); // preconditioning to 2mA and vclamp of 1V
            VI.Force(pins5K , VI_FORCE_V, 1.0, 2.0, 300.0e-6); // preconditioning to 1.0V and iclamp of 300uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, VI_FORCE_I, VI.GetForceType(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , VI_FORCE_V, VI.GetForceType(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, 10.0e-3   , VI.GetForceI(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , 1.0       , VI.GetForceV(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, 6.0       , VI.GetClampVmax(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, -6.0      , VI.GetClampVmin(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , 300.0e-6  , VI.GetClampImax(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , -300.0e-6 , VI.GetClampImin(pins5K ), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test513, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test513, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageNonGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test513, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageNonGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500, VI_FORCE_I, VI.GetForceType(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , VI_FORCE_V, VI.GetForceType(pins5K )));
            CHECK(UT_DEBUG::checkEqual(pins500, connectMode500, VI.GetConnectMode(pins500)));
            CHECK(UT_DEBUG::checkEqual(pins5K , connectMode5K , VI.GetConnectMode(pins5K )));
            CHECK(UT_DEBUG::checkClose(pins500, iForce500     , VI.GetForceI     (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , vForce5K      , VI.GetForceV     (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, fiRange500    , VI.GetForceIRange(pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , fvRange5K     , VI.GetForceVRange(pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMax500  , VI.GetClampVmax  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iClampMax5K   , VI.GetClampImax  (pins5K ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500, vClampMin500  , VI.GetClampVmin  (pins500), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K , iClampMin5K   , VI.GetClampImin  (pins5K ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins500, mvRange500);
            VI.SetMeasureVRange(pins5K , mvRange5K );
            VI.SetMeasureIRange(pins500, miRange500);
            VI.SetMeasureIRange(pins5K , miRange5K );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureVAverage(pins500, vMeasM1D500, utlVoid500);
            VI.MeasureVAverage(pins5K , vMeasM1D5K , utlVoid5K );
            VI.MeasureIAverage(pins500, iMeasM1D500, utlVoid500);
            VI.MeasureIAverage(pins5K , iMeasM1D5K , utlVoid5K );
            if (isSim()) {
                vMeasM1D500 = mvExpect500;
                vMeasM1D5K  = mvExpect5K ;
                iMeasM1D500 = miExpect500;
                iMeasM1D5K  = miExpect5K ;
            }

            CHECK(UT_DEBUG::checkClose(pins500, mvExpect500, vMeasM1D500, percent * mvExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , mvExpect5K , vMeasM1D5K , percent * mvExpect5K ));
            CHECK(UT_DEBUG::checkClose(pins500, miExpect500, iMeasM1D500, percent * miExpect500));
            CHECK(UT_DEBUG::checkClose(pins5K , miExpect5K , iMeasM1D5K , percent * miExpect5K ));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    }
#endif
#if ENABLE_CHANGE_CURRENT and ENABLE_CHANGE_VOLTAGE
    subTestHeader("SetCurrentChangeVoltageAndCurrentNonGang");
    {
        const PinML pins("pgRes500+pgRes5K+pgRes511K");

        const int numPins(pins.GetNumPins());
        const int numPins500 (pins500.GetNumPins());
        const int numPins5K  (pins5K.GetNumPins());
        const int numPins511K(pins511K.GetNumPins());
        const double iForce500 (24.0e-3);
        const double iForce5K  (2.4e-3);
        const double vForce511K(0.511);
        const double fiRange500 (30.0e-3);
        const double fiRange5K  (3.0e-3);
        const double fvRange511K(2.0);
        const double vClampMax500 (15.0);
        const double vClampMax5K  (15.0);
        const double iClampMax511K(3.0e-6);
        const double vClampMin500 (-15.0);
        const double vClampMin5K  (-12.0);
        const double iClampMin511K(-3.0e-6);
        const VI_CONNECT_MODE connectMode500 (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode511K(VI_MODE_LOCAL);
        const double mvRange500 (20.0);
        const double mvRange5K  (20.0);
        const double mvRange511K(2.0);
        const double miRange500 (30.0e-3);
        const double miRange5K  (3.0e-3);
        const double miRange511K(3.0e-6);
        const double mvExpect500 (12.0);
        const double mvExpect5K  (12.0);
        const double mvExpect511K(0.511);
        const double miExpect500 (24.0e-3);
        const double miExpect5K  (2.4e-3);
        const double miExpect511K(1.0e-6);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid500 (numPins500 , UTL_VOID);
        FloatM1D utlVoid5K  (numPins5K  , UTL_VOID);
        FloatM1D utlVoid511K(numPins511K, UTL_VOID);
        FloatM1D vMeasM1D500 ;
        FloatM1D vMeasM1D5K  ;
        FloatM1D vMeasM1D511K;
        FloatM1D iMeasM1D500 ;
        FloatM1D iMeasM1D5K  ;
        FloatM1D iMeasM1D511K;

        InputTaskData dataTest501[] = {
            // taskEnum                                  , pins                        , value           , rtv  , tc
            // ------------------------------------------, ----------------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes500+pgRes5K+pgRes511K", modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test501 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest501, sizeof(dataTest501)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest514[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes500"           , FloatM("24mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes500"           , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes500+pgRes5K"   , FloatM("15V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes5K"            , FloatM("-12V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes511K"          , FloatM("3uA")   , false, 1 },
        };
        UTL_DeviceSetupStruct test514 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest514, sizeof(dataTest514)/sizeof(InputTaskData));

        InputTaskData dataTest515[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes511K"          , FloatM("0.511V"), false, 1 },
        };
        UTL_DeviceSetupStruct test515 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest515, sizeof(dataTest515)/sizeof(InputTaskData));

        InputTaskData dataTest516[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pgRes5K"            , FloatM("2.4mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test516 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest516, sizeof(dataTest516)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentChangeVoltageAndCurrentNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentChangeVoltageAndCurrentNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(pins500 , VI_FORCE_V, 1.0   , 2.0   , 25.0e-3); // preconditioning to 1V with iclamp of 25mA
            VI.Force(pins5K  , VI_FORCE_I, 1.5e-3, 3.0e-3, 20.0   ); // preconditioning to 1.5mA with vclmap of 20V
            VI.Force(pins511K, VI_FORCE_V, 1.0   , 2.0   , 3.0e-6 ); // preconditioning to 1V with iclamp of 3uA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500 , VI_FORCE_V, VI.GetForceType(pins500 )));
            CHECK(UT_DEBUG::checkEqual(pins5K  , VI_FORCE_I, VI.GetForceType(pins5K  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, VI_FORCE_V, VI.GetForceType(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins500 , 1.0       , VI.GetForceV(pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , 1.5e-3    , VI.GetForceI(pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, 1.0       , VI.GetForceV(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , 25.0e-3   , VI.GetClampImax(pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , 20.0      , VI.GetClampVmax(pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, 3.0e-6    , VI.GetClampImax(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , -25.0e-3  , VI.GetClampImin(pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , -20.0     , VI.GetClampVmin(pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, -3.0e-6   , VI.GetClampImin(pins511K), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("SetCurrentChangeVoltageAndCurrentNonGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("SetCurrentChangeVoltageAndCurrentNonGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test514, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test515, UTL_DeviceSetupTaskAction::PREP);
                UTLGenerateViDeviceSetupEvent(pins, test516, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug) {
                UTLGenerateViDeviceSetupEvent(pins, test514, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test515, UTL_DeviceSetupTaskAction::DUMP);
                UTLGenerateViDeviceSetupEvent(pins, test516, UTL_DeviceSetupTaskAction::DUMP);
            }
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("SetCurrentChangeVoltageAndCurrentNonGang");
#endif
                {
#if TEST_TIME
                    Profiler p("SetCurrentChangeVoltageAndCurrentNonGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test514, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test515, UTL_DeviceSetupTaskAction::EXECUTE);
                    UTLGenerateViDeviceSetupEvent(pins, test516, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("SetCurrentChangeVoltageAndCurrentNonGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("SetCurrentChangeVoltageAndCurrentNonGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins500 , VI_FORCE_I, VI.GetForceType(pins500 )));
            CHECK(UT_DEBUG::checkEqual(pins5K  , VI_FORCE_I, VI.GetForceType(pins5K  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, VI_FORCE_V, VI.GetForceType(pins511K)));
            CHECK(UT_DEBUG::checkEqual(pins500 , connectMode500 , VI.GetConnectMode(pins500 )));
            CHECK(UT_DEBUG::checkEqual(pins5K  , connectMode5K  , VI.GetConnectMode(pins5K  )));
            CHECK(UT_DEBUG::checkEqual(pins511K, connectMode511K, VI.GetConnectMode(pins511K)));
            CHECK(UT_DEBUG::checkClose(pins500 , iForce500      , VI.GetForceI     (pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , iForce5K       , VI.GetForceI     (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, vForce511K     , VI.GetForceV     (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , fiRange500     , VI.GetForceIRange(pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , fiRange5K      , VI.GetForceIRange(pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, fvRange511K    , VI.GetForceVRange(pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , vClampMax500   , VI.GetClampVmax  (pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , vClampMax5K    , VI.GetClampVmax  (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMax511K  , VI.GetClampImax  (pins511K), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , vClampMin500   , VI.GetClampVmin  (pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , vClampMin5K    , VI.GetClampVmin  (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins511K, iClampMin511K  , VI.GetClampImin  (pins511K), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins500 , mvRange500 );
            VI.SetMeasureVRange(pins5K  , mvRange5K  );
            VI.SetMeasureVRange(pins511K, mvRange511K);
            VI.SetMeasureIRange(pins500 , miRange500 );
            VI.SetMeasureIRange(pins5K  , miRange5K  );
            VI.SetMeasureIRange(pins511K, miRange511K);

            VI.MeasureVAverage(pins500 , vMeasM1D500 , utlVoid500 );
            VI.MeasureVAverage(pins5K  , vMeasM1D5K  , utlVoid5K  );
            VI.MeasureVAverage(pins511K, vMeasM1D511K, utlVoid511K);
            VI.MeasureIAverage(pins500 , iMeasM1D500 , utlVoid500 );
            VI.MeasureIAverage(pins5K  , iMeasM1D5K  , utlVoid5K  );
            VI.MeasureIAverage(pins511K, iMeasM1D511K, utlVoid511K);
            if (isSim()) {
                vMeasM1D500  = mvExpect500 ;
                vMeasM1D5K   = mvExpect5K  ;
                vMeasM1D511K = mvExpect511K;
                iMeasM1D500  = miExpect500 ;
                iMeasM1D5K   = miExpect5K  ;
                iMeasM1D511K = miExpect511K;
            }

            CHECK(UT_DEBUG::checkClose(pins500 , mvExpect500 , vMeasM1D500 , percent * mvExpect500 ));
            CHECK(UT_DEBUG::checkClose(pins5K  , mvExpect5K  , vMeasM1D5K  , percent * mvExpect5K  ));
            CHECK(UT_DEBUG::checkClose(pins511K, mvExpect511K, vMeasM1D511K, percent * mvExpect511K));
            CHECK(UT_DEBUG::checkClose(pins500 , miExpect500 , iMeasM1D500 , percent * miExpect500 ));
            CHECK(UT_DEBUG::checkClose(pins5K  , miExpect5K  , iMeasM1D5K  , percent * miExpect5K  ));
            CHECK(UT_DEBUG::checkClose(pins511K, miExpect511K, iMeasM1D511K, percent * miExpect511K));
        }
        if (isDebug)
            std::cout << "SetCurrentChangeVoltageAndCurrentNonGang: end" << std::endl << std::endl;
    }
#endif
    //----------------------------------
    // clean-up
    //---------------------------------
    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(MixVoltageCurrentNonGang)
#endif

#if ENABLE_CHANGE_VOLTAGE
#if ENABLE_MixVoltageCurrentGang
TEST(MixVoltageCurrentGang)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("MixVoltageCurrentGang")));
    if (resistorCalFail) {
        std::cout << "Skipping MixVoltageCurrentGang: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaMixVoltageCurrentGang"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping MixVoltageCurrentGang" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;
    subTestHeader("ApplyAndChangeVoltageGang");
    {
        const PinML pins("pgRes50G2+pgRes5K+pgRes500");

        const int numPins(pins.GetNumPins());
        const int numPins50G2(pins50G2.GetNumPins());
        const int numPins5K  (pins5K.GetNumPins());
        const int numPins500 (pins500.GetNumPins());
        const double vForce50G2(1.2);
        const double vForce5K  (1.2);
        const double vForce500 (1.2);
        const double fvRange50G2(2.0);
        const double fvRange5K  (2.0);
        const double fvRange500 (2.0);
        const double iClampMax50G2(30.0e-3);
        const double iClampMax5K  (280.0e-6);
        const double iClampMax500 (3.0e-3);
        const double iClampMin50G2(-30.0e-3);
        const double iClampMin5K  (-280.0e-6);
        const double iClampMin500 (-3.0e-3);
        const VI_CONNECT_MODE connectMode50G2(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5K  (VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode500 (VI_MODE_REMOTE);
        const double mvRange50G2(2.0);
        const double mvRange5K  (2.0);
        const double mvRange500 (2.0);
        const double miRange50G2(30.0e-3);
        const double miRange5K  (300.0e-6);
        const double miRange500 (3.0e-3);
        const double mvExpect50G2(1.2);
        const double mvExpect5K  (1.2);
        const double mvExpect500 (1.2);
        const double miExpect50G2(24.0e-3);
        const double miExpect5K  (240.0e-6);
        const double miExpect500 (2.4e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid50G2(numPins50G2, UTL_VOID);
        FloatM1D utlVoid5K  (numPins5K  , UTL_VOID);
        FloatM1D utlVoid500 (numPins500 , UTL_VOID);
        FloatM1D vMeasM1D50G2;
        FloatM1D vMeasM1D5K  ;
        FloatM1D vMeasM1D500 ;
        FloatM1D iMeasM1D50G2;
        FloatM1D iMeasM1D5K  ;
        FloatM1D iMeasM1D500 ;

        InputTaskData dataTest600[] = {
            // taskEnum                                  , pins                        , value           , rtv  , tc
            // ------------------------------------------, ----------------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes50G2+pgRes5K+pgRes500", modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test600 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest600, sizeof(dataTest600)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest610[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pgRes50G2+pgRes5K"  , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes50G2"          , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pgRes5K"            , FloatM("-280uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pgRes500"           , FloatM("3mA")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pgRes500"           , FloatM("1.2V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes50G2+pgRes5K"  , modeLocal       , false, 1 }
        };
        UTL_DeviceSetupStruct test610 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest610, sizeof(dataTest610)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 1.0, 2.0, 25.0e-3); // preconditioning to 1V and iclamp of 25mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 25.0e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -25.0e-3, VI.GetClampImin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test610, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test610, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeVoltageGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test610, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeVoltageGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins50G2, connectMode50G2, VI.GetConnectMode(pins50G2)));
            CHECK(UT_DEBUG::checkEqual(pins5K  , connectMode5K  , VI.GetConnectMode(pins5K  )));
            CHECK(UT_DEBUG::checkEqual(pins500 , connectMode500 , VI.GetConnectMode(pins500 )));

            CHECK(UT_DEBUG::checkClose(pins50G2, vForce50G2     , VI.GetForceV     (pins50G2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , vForce5K       , VI.GetForceV     (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , vForce500      , VI.GetForceV     (pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins50G2, fvRange50G2    , VI.GetForceVRange(pins50G2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , fvRange5K      , VI.GetForceVRange(pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , fvRange500     , VI.GetForceVRange(pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins50G2, iClampMax50G2  , VI.GetClampImax  (pins50G2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , iClampMax5K    , VI.GetClampImax  (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , iClampMax500   , VI.GetClampImax  (pins500 ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins50G2, iClampMin50G2  , VI.GetClampImin  (pins50G2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins5K  , iClampMin5K    , VI.GetClampImin  (pins5K  ), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins500 , iClampMin500   , VI.GetClampImin  (pins500 ), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins50G2, mvRange50G2);
            VI.SetMeasureVRange(pins5K  , mvRange5K  );
            VI.SetMeasureVRange(pins500 , mvRange500 );
            VI.SetMeasureIRange(pins50G2, miRange50G2);
            VI.SetMeasureIRange(pins5K  , miRange5K  );
            VI.SetMeasureIRange(pins500 , miRange500 );
            TIME.Wait(3.0e-3); // posted delay for measure

            VI.MeasureVAverage(pins50G2, vMeasM1D50G2, utlVoid50G2);
            VI.MeasureVAverage(pins5K  , vMeasM1D5K  , utlVoid5K  );
            VI.MeasureVAverage(pins500 , vMeasM1D500 , utlVoid500 );
            VI.MeasureIAverage(pins50G2, iMeasM1D50G2, utlVoid50G2);
            VI.MeasureIAverage(pins5K  , iMeasM1D5K  , utlVoid5K  );
            VI.MeasureIAverage(pins500 , iMeasM1D500 , utlVoid500 );
            if (isSim()) {
                vMeasM1D50G2 = mvExpect50G2;
                vMeasM1D5K   = mvExpect5K  ;
                vMeasM1D500  = mvExpect500 ;
                iMeasM1D50G2 = miExpect50G2;
                iMeasM1D5K   = miExpect5K  ;
                iMeasM1D500  = miExpect500 ;
            }

            CHECK(UT_DEBUG::checkClose(pins50G2, mvExpect50G2, vMeasM1D50G2, percent * mvExpect50G2));
            CHECK(UT_DEBUG::checkClose(pins5K  , mvExpect5K  , vMeasM1D5K  , percent * mvExpect5K  ));
            CHECK(UT_DEBUG::checkClose(pins500 , mvExpect500 , vMeasM1D500 , percent * mvExpect500 ));
            CHECK(UT_DEBUG::checkClose(pins50G2, miExpect50G2, iMeasM1D50G2, percent * miExpect50G2));
            CHECK(UT_DEBUG::checkClose(pins5K  , miExpect5K  , iMeasM1D5K  , percent * miExpect5K  ));
            CHECK(UT_DEBUG::checkClose(pins500 , miExpect500 , iMeasM1D500 , percent * miExpect500 ));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageGang: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------
    const PinML & pins(pinsAll);
    VI.Force(pins, VI_FORCE_V, 0.0, 20.0, MAX_ICLAMP);
    VI.Disconnect(pinsGang);
    VI.Gate(pinsGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(MixVoltageCurrentGang)
#endif
#endif

#if ENABLE_RemoveSupply
TEST(RemoveSupply)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    bool const isDebug(getDbgEnv().count(std::string("RemoveSupply")));
    if (resistorCalFail) {
        std::cout << "Skipping RemoveSupply: Resistor calibration test failed" << std::endl;
        return;
    }

    OpVar opVar(OpVar::Find("EnaRemoveSupply"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping RemoveSupply" << endl;
        return;
    }

#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif
    uniqueID = ((uniqueID / 100) + 1) * 100;

    {
        const PinML pins("pgRes50G2+pgRes10");

        const int numPins(pins.GetNumPins());
        const int numPins50G2(pins50G2.GetNumPins());
        const int numPins10  (pins10.GetNumPins());
        const double vForce50G2(0.0);
        const double vForce10  (0.0);
        const double fvRange50G2(2.0);
        const double fvRange10  (2.0);
        const double iClampMax50G2(300.0e-3);
        const double iClampMax10  (300.0e-3);
        const double iClampMin50G2(-300.0e-3);
        const double iClampMin10  (-300.0e-3);
        const VI_CONNECT_MODE connectMode50G2(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode50  (VI_MODE_REMOTE);
        const double mvRange50G2(2.0);
        const double mvRange10  (2.0);
        const double miRange50G2(30.0e-3);
        const double miRange10  (30.0e-3);
        const double mvExpect50G2(0.25);
        const double mvExpect10  (0.25);
        const double miExpect50G2(5.0e-3);
        const double miExpect10  (25.0e-3);

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid50G2(numPins50G2, UTL_VOID);
        FloatM1D utlVoid10  (numPins10  , UTL_VOID);
        FloatM1D vMeas;
        FloatM1D vMeasM1D50G2;
        FloatM1D vMeasM1D10  ;
        FloatM1D iMeas;
        FloatM1D iMeasM1D50G2;
        FloatM1D iMeasM1D10  ;
        double mvRange(20.0);
        double miRange(300.0e-3);
        double mvExpect(0.0);
        double miExpect(0.0);

        InputTaskData dataTest710[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::RemoveSupply      , "pgRes50G2+pgRes10"  , UTL_VOID        , false, 1 }
        };
        UTL_DeviceSetupStruct test710 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest710, sizeof(dataTest710)/sizeof(InputTaskData));

        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, 0.25); // preconditioning to 0.25V
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureSamples(pins, _sample);
        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkClose(pins, 0.25, VI.GetForceV(pins), 1e-9));

        VI.SetMeasureVRange(pins50G2, mvRange50G2);
        VI.SetMeasureVRange(pins10  , mvRange10  );
        VI.SetMeasureIRange(pins50G2, miRange50G2);
        VI.SetMeasureIRange(pins10  , miRange10  );
        TIME.Wait(3.0e-3);

        VI.MeasureVAverage(pins50G2, vMeasM1D50G2, utlVoid50G2);
        VI.MeasureVAverage(pins10  , vMeasM1D10  , utlVoid10  );
        VI.MeasureIAverage(pins50G2, iMeasM1D50G2, utlVoid50G2);
        VI.MeasureIAverage(pins10  , iMeasM1D10  , utlVoid10  );
        if (isSim()) {
            vMeasM1D50G2 = mvExpect50G2;
            vMeasM1D10   = mvExpect10  ;
            iMeasM1D50G2 = miExpect50G2;
            iMeasM1D10   = miExpect10  ;
        }

        CHECK(UT_DEBUG::checkClose(pins50G2, mvExpect50G2, vMeasM1D50G2, percent * mvExpect50G2));
        CHECK(UT_DEBUG::checkClose(pins10  , mvExpect10  , vMeasM1D10  , percent * mvExpect10  ));
        CHECK(UT_DEBUG::checkClose(pins50G2, miExpect50G2, iMeasM1D50G2, percent * miExpect50G2));
        CHECK(UT_DEBUG::checkClose(pins10  , miExpect10  , iMeasM1D10  , percent * miExpect10  ));

        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::PREP);
        // remove supply
        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));

        mvRange = 2.0;
        mvExpect = 0.0;

        VI.SetMeasureVRange(pins, mvRange);
        VI.SetMeasureIRange(pins, miRange);

        VI.MeasureVAverage(pins, vMeas, utlVoid);
        VI.MeasureIAverage(pins, iMeas, utlVoid);
        if (isSim()) {
            vMeas = mvExpect;
        }
        CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, vZeroTol));

        InputTaskData dataTest700[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pgRes50G2+pgRes10"  , modeRemote      , false, 1 }
        };
        UTL_DeviceSetupStruct test700 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest700, sizeof(dataTest700)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest720[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes50G2"          , FloatM("5.5mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pgRes10"            , FloatM("25mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pgRes50G2+pgRes10"  , FloatM("30mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pgRes50G2+pgRes10"  , FloatM("2V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pgRes50G2"          , FloatM("-1.5V") , false, 1 },
        };
        UTL_DeviceSetupStruct test720 = BuildDeviceSetupStruct(++uniqueID, UTL_DeviceSetupTaskAction::PREP, 1, dataTest720, sizeof(dataTest720)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test720, UTL_DeviceSetupTaskAction::PREP);
        // apply current
        UTLGenerateViDeviceSetupEvent(pins, test720, UTL_DeviceSetupTaskAction::EXECUTE);

        const double iForce50G2(5.5e-3);
        const double iForce10  (25.0e-3);
        const double fiRange50G2(30.0e-3);
        const double fiRange10  (30.0e-3);
        const double vClampMax50G2(2.0);
        const double vClampMax10  (2.0);
        const double vClampMin50G2(-1.5);
        const double vClampMin10  (-2.0);
        const double mv2ndRange50G2(2.0);
        const double mv2ndRange10  (2.0);
        const double mi2ndRange50G2(30.0e-3);
        const double mi2ndRange10  (30.0e-3);
        const double mv2ndExpect50G2(0.275);
        const double mv2ndExpect10  (0.25);
        const double mi2ndExpect50G2(5.5e-3);
        const double mi2ndExpect10  (25.0e-3);

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON    , VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT     , VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I    , VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkClose(pins50G2, iForce50G2, VI.GetForceI(pins50G2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pins10  , iForce10  , VI.GetForceI(pins10  ), 1e-9));

        VI.SetMeasureVRange(pins50G2, mv2ndRange50G2);
        VI.SetMeasureVRange(pins10  , mv2ndRange10  );
        VI.SetMeasureIRange(pins50G2, mi2ndRange50G2);
        VI.SetMeasureIRange(pins10  , mi2ndRange10  );

        VI.MeasureVAverage(pins50G2, vMeasM1D50G2, utlVoid50G2);
        VI.MeasureVAverage(pins10  , vMeasM1D10  , utlVoid10  );
        VI.MeasureIAverage(pins50G2, iMeasM1D50G2, utlVoid50G2);
        VI.MeasureIAverage(pins10  , iMeasM1D10  , utlVoid10  );
        if (isSim()) {
            vMeasM1D50G2 = mv2ndExpect50G2;
            vMeasM1D10   = mv2ndExpect10  ;
            iMeasM1D50G2 = mi2ndExpect50G2;
            iMeasM1D10   = mi2ndExpect10  ;
        }

        CHECK(UT_DEBUG::checkClose(pins50G2, vMeasM1D50G2, vMeasM1D50G2, percent * mv2ndExpect50G2));
        CHECK(UT_DEBUG::checkClose(pins10  , vMeasM1D10  , vMeasM1D10  , percent * mv2ndExpect10  ));
        CHECK(UT_DEBUG::checkClose(pins50G2, iMeasM1D50G2, iMeasM1D50G2, percent * mi2ndExpect50G2));
        CHECK(UT_DEBUG::checkClose(pins10  , iMeasM1D10  , iMeasM1D10  , percent * mi2ndExpect10  ));

        // remove supply
        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));

        mvRange = 2.0;
        mvExpect = 0.0;

        VI.SetMeasureVRange(pins, mvRange);
        VI.SetMeasureIRange(pins, miRange);

        VI.MeasureVAverage(pins, vMeas, utlVoid);
        VI.MeasureIAverage(pins, iMeas, utlVoid);
        if (isSim()) {
            vMeas = mvExpect;
        }
        CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, vZeroTol));
    }
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(RemoveSupply)
#endif
