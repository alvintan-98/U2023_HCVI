/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the Device Setup in the HDVI driver.
// Requires a tester with at least 1 hdvi board, in order to pass.
// The viHDVIDeviceSetupHUT.una file must be adjusted to match the HdVI board in the
// particular tester.
//
// This is a 2 site program.
//
//   Diamond     Unison       Resistor
//   Channels    Channels     Values
//   ----------------------------------
//   0-1         1-2          1 M Ohms
//   2-3         3-4          1 M Ohms, 0.1 uF
//   4-7         5-8          40 Ohms
//   8-11        9-12         392 Ohms
//   12-15       13-16        3920 Ohms
//   16-19       17-20        8 Ohms (ganged by 2)
//   20-23       21-24        8 Ohms (ganged by 2)
//   24-31       25-32        4 Ohms (ganged by 4)
//   32-39       33-40        4 Ohms (ganged by 4)
//   40-55       41-56        2 Ohms (ganged by 8)
//   56-71       57-72        2 Ohms (ganged by 8)
//
//   Pins        Unison Channels
//   ----------------------------------
//   Pin1        1, 3
//   Pin2        2, 4
//   Pin3        5, 7
//   Pin4        6, 8
//   Pin5        9, 11
//   Pin6        10, 12
//   Pin7        13, 15
//   Pin8        14, 16
//   Pin9        17, 21
//   Pin10       19, 23
//   Pin11       25, 33
//   Pin12       29, 37
//   Pin13       41, 57
//   Pin14       49, 65
//
//   PinGroups   Pins
//   ----------------------------------
//   Odd1        Pin1, Pin3
//   Even1       Pin2, Pin4
//   All1        Pin1, Pin2, Pin3, Pin4
//   Odd2        Pin5, Pin7
//   Even2       Pin6, Pin8
//   All2        Pin5, Pin6, Pin7, Pin8
//   Odd3        Pin7
//   Even3       Pin8
//   All3        Pin7, Pin8
//   Odd4        Pin1
//   Even4       Pin2
//   All4        Pin1, Pin2
//   Odd5        Pin3
//   Even5       Pin4
//   All5        Pin3, Pin4
//   GangBy2     Pin9,  Pin10
//   GangBy4     Pin11, Pin12
//   GangBy8     Pin13, Pin14
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "CSCHDVIRegDef.h"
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

using namespace LTXC;
using namespace UT_DEBUG;

#define ENABLE_CHANGE_VOLTAGE_CURRENT    0

#define ENABLE_CalibrateResistors        1
#define ENABLE_SetVoltageMvMiNonGang     1
#define ENABLE_ChangeVoltageMvMiNonGang  1
#define ENABLE_SetCurrentMiMvNonGang     1
#define ENABLE_ChangeCurrentMiMvNonGang  1
#define ENABLE_AllowedLevelsNonGang      1
#define ENABLE_MixVoltageCurrentNonGang  1
#define ENABLE_MixVoltageCurrentGang     1
#define ENABLE_RemoveSupply              1

#define ENABLE_DBG    0
#define TEST_TIME     0
#define SIM_TRACE_DBG 0

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    const int maxLoops(1);
    const int maxInnerLoops(1);
    const double percent(0.10);   // 10% of expected measured value
    const int _sample(10);
    const double measDelay(10e-6); // 10us
    const double res1_2(40.0);    // 40 Ohms
    const double res3_4(392.0);   // 392 Ohms
    const double res5_6(3920.0);  // 3920 Ohms
    const double resGangBy2(8.0); // 8 Ohms
    const double resGangBy4(4.0); // 4 Ohms
    const double resGangBy8(2.0); // 2 Ohms

    const double vZeroTol(20e-3); // 20mV tolerance near 0V
    const double iZeroTol(20e-6); // 20uA tolerance near 0A

    // these resistor values are calculated using the CalibrateResistors test and taking average of all
    // resistors of 2 finger boards in the Osprey and CCTest loadboards
    const double r40(40.002);
    const double r392(391.072125);
    const double r3920(3926.875);
    const double r8(7.9846875);
    const double r4(4.00125);
    const double r2(2.0033125);

    //     pin1_2,       pin3_4,        pin5_6,         pin7_8,      pin9_10,     pin11_12
    enum { res40Idx = 0, res392Idx = 1, res3920Idx = 2, res8Idx = 3, res4Idx = 4, res2Idx = 5, sqaResSize = 6 };

    const char* sqaResPgs[sqaResSize] = { "pgRes40", "pgRes392", "pgRes3920", "pgRes8", "pgRes4", "pgRes2" };

    // The resistor values calculated by dividing a forced voltage by a measured current in the CalibrateResistors test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[sqaResSize];
    FloatM1D resistorM1Ds[sqaResSize];
    bool resistorCalFail(false);

    // setenv HDVI_DEVICE_SETUP_HUT_DBG "CalibrateResistors ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("HDVI_DEVICE_SETUP_HUT_DBG"));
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

    const double MAX_VOLTAGE(CSCHDVI::VIS_VRANGE_7V);      // +7.0 V
    const double MIN_VOLTAGE(-CSCHDVI::VIS_VRANGE_7V);     // -7.0 V
    const double MAX_VOLTAGE_PAS(CSCHDVI::PAS_VRANGE_6V);  // +6.0 V
    const double MIN_VOLTAGE_PAS(-CSCHDVI::PAS_VRANGE_6V); // -6.0 V
    const double MAX_CURRENT(CSCHDVI::VIS_IRANGE_256mA);   // +256 mA
    const double MIN_CURRENT(-CSCHDVI::VIS_IRANGE_256mA);  // -256 mA
    const double MAX_IRANGE(CSCHDVI::VIS_IRANGE_256mA);    // max current range for none ganged mode
    const double MIN_IRANGE(-CSCHDVI::VIS_IRANGE_256mA);   // mix current range for none ganged mode
    const double MAX_VRANGE(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
    const double MIN_VRANGE(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
    const double MAX_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V);   // +6.0 V
    const double MIN_VRANGE_PAS(-CSCHDVI::PAS_VRANGE_6V);  // -6.0 V
    const double MAX_VCLAMP(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
    const double MIN_VCLAMP(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
    const double MAX_ICLAMP(CSCHDVI::VIS_IRANGE_256mA);    // +256 mA
    const double MIN_ICLAMP(-CSCHDVI::VIS_IRANGE_256mA);   // -256 mA
    const double DEFAULT_VCLAMP(CSCHDVI::VIS_VRANGE_7V);   // +7.0 V
    const double DEFAULT_ICLAMP(CSCHDVI::DEFAULT_USR_ICLAMP_VALUE_SRC); // 200 mA
    const double DEFAULT_VOLTAGE(0.0);
    const double DEFAULT_CURRENT(0.0);
    const double MAX_INIT(0.0);
    const double MIN_INIT(0.0);
    const double DEFAULT_VRANGE(CSCHDVI::VIS_VRANGE_7V);     // 7.0 V
    const double DEFAULT_VRANGE_PAS(CSCHDVI::PAS_VRANGE_6V); // 6.0 V
    const double DEFAULT_IRANGE(CSCHDVI::VIS_IRANGE_256mA);  // 256 mA
    const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
    const double DEFAULT_FILTER_FREQUENCY(0.0);              // TBD: need to figure out the value
    const double MEASURE_DELAY(5e-6); // delay between raw samples is 5 us
    const unsigned int MAX_MEASURE_AVG_SAMPLES(CSCHDVI::MAX_AVG_COUNT); // max average sample count: 32768
    const unsigned int MAX_MEASURE_SAMPLES(CSCHDVI::VIS_CAPTURE_SIZE);  // max capture memory: 1024
    const unsigned int MIN_MEASURE_SAMPLES(1); // min average sample count
    const unsigned int DEFAULT_MEASURE_SAMPLES(1); // default average sample count

    const unsigned int MIN_WAVEFORM_SIZE_VIS(1);
    const unsigned int MAX_WAVEFORM_SIZE_VIS(CSCHDVI::VIS_WAVEFORM_SIZE);
    const unsigned int MIN_WAVEFORM_SIZE_PAS(1);
    const unsigned int MAX_WAVEFORM_SIZE_PAS(CSCHDVI::PAS_WAVEFORM_SIZE);
    const unsigned int MIN_WAVEFORM_LOOP_COUNT(0);
    const unsigned int MAX_WAVEFORM_LOOP_COUNT(1);
    const double       MIN_SAMPLE_RATE_PAS(CSCHDVI::PAS_MIN_FREQUENCY);
    const double       MAX_SAMPLE_RATE_PAS(CSCHDVI::PAS_MAX_FREQUENCY);
    const int          INVALID_SYNCREF_LINE(-1);
    const double       CLOAD_50uF(50.0e-6); // 50 uF
    const double       CLOAD_1uF(1.0e-6);   // 1 uF
    const double       CLOAD_20nF(20.0e-9); // 20 nF
    const double       DEFAULT_CLOAD(CLOAD_20nF); // for CSC::DMD::COMP_NORMAL
    const VI_COMPENSATION_TYPE DEFAULT_COMP_TYPE(VI_COMP_MIN_SETTLING_TIME); // for CSC::DMD::SLEW_NORMAL
    const double       DEFAULT_TIMEOUT(1.0);
    const double       DEFAULT_DUTY_CYCLE_CREDIT(1.0);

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
#ifdef UNUSED_CODE
    void __TraceMarker(const StringS & traceMarker)
    {
        if (TesterBus::TesterItf::isLoggingOn()) {
            Cosmos::AutoLog log;
            log << "TraceMark: " << traceMarker << std::endl;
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
}

// must be first and cannot be turned off from enable flag
TEST(LoadBoardCheck)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    //setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey

    // initialize resistor values
    for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {
        const PinML resPins(sqaResPgs[resIdx]);

        // initiaize resistor default values
        FloatM1D resistorM1D(resPins.GetNumPins());
        switch (resIdx) {
        case 0:
            resistorM1D = r40; // 40 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 1:
            resistorM1D = r392; // 392 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 2:
            resistorM1D = r3920; // 3920 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 3:
            resistorM1D = r8; // 8 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 4:
            resistorM1D = r4; // 4 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 5:
            resistorM1D = r2; // 2 Ohms
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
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
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CalibrateResistors" << endl;
        return;
    }

    const PinML pins("pinsAll");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    TMResultM testResult(TM_PASS);
    TMResultM localResult(TM_PASS);

    const double resExpects[sqaResSize] = {    r40,   r392, r3920,     r8,     r4,     r2  };
    const double vForces   [sqaResSize] = {    3.5,    6.0,   7.0,    1.0,    0.5,   0.25  };
    const double vRanges   [sqaResSize] = {    3.6,    7.0,   7.0,    1.8,    1.8,    1.8  };
    const double miRanges  [sqaResSize] = { 128e-3, 128e-3,  8e-3, 128e-3, 128e-3, 128e-3  };

    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    IntS dlogMinorID = 1000;

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    VI.Force(pins, VI_FORCE_V, 0.0, DEFAULT_VRANGE, MAX_ICLAMP);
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
        VI.Force(resPins, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);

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

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // SetVoltageMvMiNonGangState1a
    // ----------------------------
    {
        const PinML pin3("pin3");
        const PinML pin4("pin4");
        const PinML pins("pin3+pin4");

        const double vForce(0.045);
        const double fvRange(1.8);
        const double iClampMax(10e-3);
        const double iClampMin(-10e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange(1.8);
        const double miRange(125e-6);
        const int numPins(pins.GetNumPins());
        const FloatM1D utlVoid(numPins, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect(numPins);
        miExpect = mvExpect / resistorM1Ds[res392Idx];
        FloatM1D vMeas;
        FloatM1D iMeas;

        InputTaskData dataTest01[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4", VIConnectModeM(VI_MODE_LOCAL), false, 1 }
        };
        UTL_DeviceSetupStruct test01 = BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, dataTest01, sizeof(dataTest01)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest10[] = {
            // taskEnum                                  , pins                 , value           , rtv  ,  tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4"          , FloatM("0.045V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4"          , FloatM("1.8V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4+pin5+pin6", FloatM("10mA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test10 = BuildDeviceSetupStruct(10, UTL_DeviceSetupTaskAction::PREP, 1, dataTest10, sizeof(dataTest10)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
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
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pins, iMeas, utlVoid);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas = miExpect;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState1b
    // ----------------------------
    {
        const PinML pin5("pin5");
        const PinML pin6("pin6");
        const PinML pins("pin5+pin6");

        const double vForce(0.45);
        const double fvRange(1.8);
        const double iClampMax(10e-3);
        const double iClampMin(-10e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(1.8);
        const double miRange(125e-6);
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect(numPins);
        miExpect = mvExpect / resistorM1Ds[res3920Idx];
        FloatM1D vMeas;
        FloatM1D iMeas;

        InputTaskData dataTest11[] = {
            // taskEnum                                  , pins       , value          , rtv  , tc
            // ------------------------------------------, -----------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin5+pin6", FloatM("0.45V"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5+pin6", FloatM("0.45V"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin5+pin6", FloatM("-10mA"),  false, 1 },
        };
        UTL_DeviceSetupStruct test11 = BuildDeviceSetupStruct(11, UTL_DeviceSetupTaskAction::PREP, 1, dataTest11, sizeof(dataTest11)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState1b_preCon");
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

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pins, iMeas, utlVoid);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas = miExpect;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState1c
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double vForce3_4(0.045);
        const double vForce5_6(0.45);
        const double fvRange(1.8);
        const double iClampMax(10e-3);
        const double iClampMin(-10e-3);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5_6(VI_MODE_REMOTE);
        const double mvRange(1.8);
        const double miRange(125e-6);
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double mvExpect3_4(vForce3_4);
        const double mvExpect5_6(vForce5_6);
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx];
        FloatM1D miExpect5_6(numPins5_6);
        miExpect5_6 = mvExpect5_6 / resistorM1Ds[res3920Idx];
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;

        InputTaskData dataTest12[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4+pin5+pin6", FloatM("0.045V"), true,  1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5+pin6"          , FloatM("0.45V"),  true,  1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin5+pin6"          , FloatM("0.45V"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4"          , FloatM("1.8V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4+pin5+pin6", FloatM("10mA"),   false, 1 },
        };
        UTL_DeviceSetupStruct test12 = BuildDeviceSetupStruct(12, UTL_DeviceSetupTaskAction::PREP, 1, dataTest12, sizeof(dataTest12)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pin5_6, connectMode5_6, VI.GetConnectMode(pin5_6)));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vForce5_6, VI.GetForceV(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            if (isSim()) {
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState1c: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState2
    // ----------------------------
    {
        const PinML pin3("pin3");
        const PinML pin4("pin4");
        const PinML pin5("pin5");
        const PinML pin6("pin6");
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5_6("pin4+pin5+pin6");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double vForce3_4(0.34);
        const double vForce5_6(3.4);
        const double fvRange3_4(1.8); // promote from vForce
        const double fvRange5_6(3.6);
        const double iClampMax3_4(12e-3);
        const double iClampMax5_6(15e-3);
        const double iClampMin3_4(-18e-3);
        const double iClampMin5_6(-20e-3);
        const VI_CONNECT_MODE connectMode3(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode4_5_6(VI_MODE_REMOTE);
        const double mvRange(3.6);
        const double miRange(1e-3);
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const FloatM1D mvExpect3_4(numPins3_4, vForce3_4);
        const FloatM1D mvExpect5_6(numPins5_6, vForce5_6);
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // 867.3uA
        FloatM1D miExpect5_6(numPins5_6);
        miExpect5_6 = mvExpect5_6 / resistorM1Ds[res3920Idx]; // 867.3uA
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;

        InputTaskData dataTest20[] = {
            // taskEnum                                  , pins       , value                         , rtv  , tc
            // ------------------------------------------, -----------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin5+pin6", FloatM("3.4V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin5+pin6", FloatM("3.6V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin5+pin6", FloatM("15mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin5+pin6", FloatM("-20mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin4+pin5", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test20 = BuildDeviceSetupStruct(20, UTL_DeviceSetupTaskAction::PREP, 1, dataTest20, sizeof(dataTest20)/sizeof(InputTaskData));

        InputTaskData dataTest21[] = {
            // taskEnum                                  , pins       , value          , rtv  , tc
            // ------------------------------------------, -----------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4", FloatM("0.34V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4", FloatM("0.34V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4", FloatM("12mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin3+pin4", FloatM("-18mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test21 = BuildDeviceSetupStruct(21, UTL_DeviceSetupTaskAction::PREP, 1, dataTest21, sizeof(dataTest21)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pin3, connectMode3, VI.GetConnectMode(pin3)));
            CHECK(UT_DEBUG::checkEqual(pin4_5_6, connectMode4_5_6, VI.GetConnectMode(pin4_5_6)));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vForce5_6, VI.GetForceV(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, fvRange5_6, VI.GetForceVRange(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iClampMax5_6, VI.GetClampImax(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iClampMin5_6, VI.GetClampImin(pin5_6), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            if (isSim()) {
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState2: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState3a
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double vForce(3.0);
        const double fvRange(3.6); // promote from vForce
        const double iClampMax(10e-3);
        const double iClampMin3_4(-15e-3);
        const double iClampMin5_6(-10e-3); // default from negavtive value of iClampMax
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange(3.6);
        const double miRange(8e-3);
        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 7.65mA
        FloatM1D miExpect5_6(numPins5_6);
        miExpect5_6 = mvExpect / resistorM1Ds[res3920Idx]; // 765.3uA
        FloatM1D vMeas;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;

        InputTaskData dataTest30a[] = {
            // taskEnum                                  , pins                 , value                        , rtv  , tc
            // ------------------------------------------, ---------------------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4+pin5+pin6", FloatM("3.0V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4+pin5+pin6", FloatM("3.0V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4+pin5+pin6", FloatM("10mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin3+pin4"          , FloatM("-15mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4+pin5+pin6", VIConnectModeM(VI_MODE_LOCAL), false, 1 },
        };
        UTL_DeviceSetupStruct test30a = BuildDeviceSetupStruct(30, UTL_DeviceSetupTaskAction::PREP, 1, dataTest30a, sizeof(dataTest30a)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iClampMin5_6, VI.GetClampImin(pin5_6), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState3b
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5("pin4+pin5");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        FloatM setVoltageM(3.0);   // per site value but both sites have the same value
        setVoltageM[SITE_2] = 3.0;

        const double vForce(3.0);
        const double fvRange(3.6); // promote from vForce
        const double iClampMax(10e-3);
        const double iClampMin3_6(-10e-3); // default to a negative  of iClampMax
        const double iClampMin4_5(-15e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(3.6);
        const double miRange(8e-3);
        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 7.65mA
        FloatM1D miExpect5_6(numPins5_6);
        miExpect5_6 = mvExpect / resistorM1Ds[res3920Idx]; // 765.3uA
        FloatM1D vMeas;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;

        InputTaskData dataTest31b[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4+pin5+pin6", setVoltageM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4+pin5+pin6", setVoltageM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4+pin5+pin6", FloatM("10mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin4+pin5"          , FloatM("-15mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4+pin5+pin6", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test31b = BuildDeviceSetupStruct(31, UTL_DeviceSetupTaskAction::PREP, 1, dataTest31b, sizeof(dataTest31b)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkClose(pin3_6, iClampMin3_6, VI.GetClampImin(pin3_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin4_5, iClampMin4_5, VI.GetClampImin(pin4_5), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState3b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState4
    // ----------------------------
    {
        const PinML pin4("pin4");
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5("pin4+pin5");
        const PinML pin5_6("pin5+pin6");
        const PinML pin3_5_6("pin3+pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        FloatM setVoltageM(2.5);   // different per site values: 2.5V for site1 and 3.1V for site2
        setVoltageM[SITE_2] = 3.1;
        FloatM maxAllowedCurrentM(21e-3);
        maxAllowedCurrentM[SITE_2] = 19e-3;

        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D vForceM1D(numPins, 2.5);
        vForceM1D[SITE_2] = 3.1;
        const double fvRange(3.6); // promote from vForce
        FloatM1D iClampMaxM1D(numPins, 21e-3);
        iClampMaxM1D[SITE_2] = 19e-3;
        const double iClampMin4_5(-17e-3);
        FloatM1D iClampMinM1D3_6(pin3_6.GetNumPins(), -21e-3);
        iClampMinM1D3_6[SITE_2] = -19e-3;
        const VI_CONNECT_MODE connectMode3_5_6(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode4(VI_MODE_REMOTE);
        const double mvRange(3.6);
        const double miRange(8e-3);
        FloatM1D mvExpectM1D(numPins, 2.5); // 4 pins
        mvExpectM1D[SITE_2] = 3.1;
        FloatM1D mvExpectM1D3_4(numPins3_4, 2.5); // 2 pins
        mvExpectM1D3_4[SITE_2] = 3.1;
        FloatM1D miExpectM1D3_4(numPins3_4);
        miExpectM1D3_4 = mvExpectM1D3_4 / resistorM1Ds[res392Idx]; // 6.4mA for site1, 7.9mA for site2
        FloatM1D mvExpectM1D5_6(numPins5_6, 2.5); // 2 pins
        mvExpectM1D5_6[SITE_2] = 3.1;
        FloatM1D miExpectM1D5_6(numPins5_6);
        miExpectM1D5_6 = mvExpectM1D5_6 / resistorM1Ds[res3920Idx]; // 637.8uA for site1, 790.8uA for site2

        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        FloatM1D vMeasM1D;
        FloatM1D iMeasM1D3_4;
        FloatM1D iMeasM1D5_6;

        InputTaskData dataTest02[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3"     , VIConnectModeM(VI_MODE_LOCAL), false, 1 }
        };
        UTL_DeviceSetupStruct test02 = BuildDeviceSetupStruct(2, UTL_DeviceSetupTaskAction::PREP, 1, dataTest02, sizeof(dataTest02)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest40[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4+pin5+pin6", setVoltageM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4+pin5+pin6", setVoltageM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4+pin5+pin6", maxAllowedCurrentM            , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin4+pin5"          , FloatM("-17mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin5+pin6"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test40 = BuildDeviceSetupStruct(40, UTL_DeviceSetupTaskAction::PREP, 1, dataTest40, sizeof(dataTest40)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pin3_5_6, connectMode3_5_6, VI.GetConnectMode(pin3_5_6)));
            CHECK(UT_DEBUG::checkEqual(pin4, connectMode4, VI.GetConnectMode(pin4)));
            CHECK(UT_DEBUG::checkClose(pins, vForceM1D, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMaxM1D, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_6, iClampMinM1D3_6, VI.GetClampImin(pin3_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin4_5, iClampMin4_5, VI.GetClampImin(pin4_5), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeasM1D, utlVoid);
            VI.MeasureIAverage(pin3_4, iMeasM1D3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeasM1D5_6, utlVoid5_6);
            if (isSim()) {
                vMeasM1D = mvExpectM1D;
                iMeasM1D3_4 = miExpectM1D3_4;
                iMeasM1D5_6 = miExpectM1D5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpectM1D, vMeasM1D, percent * mvExpectM1D));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpectM1D3_4, iMeasM1D3_4, percent * miExpectM1D3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpectM1D5_6, iMeasM1D5_6, percent * miExpectM1D5_6));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState4: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState5
    // ----------------------------
    {
        const PinML pin4("pin4");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_2_3("pin1+pin2+pin3");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(4.0);
        const double vForce3_4(6.0);
        const double fvRange(7.0);
        const double iClampMax1_2(210e-3);
        const double iClampMax3_4(20e-3);
        const double iClampMin1_2(-210e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-20e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode1_2_3(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode4(VI_MODE_REMOTE);
        const double mvRange(7.0);
        const double miRange(128e-3);
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // 100mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // 15.3mA
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest50[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2+pin3+pin4", FloatM("4.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("210mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4"          , FloatM("20mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4"          , FloatM("6.0V")                , false, 1 },
        };
        UTL_DeviceSetupStruct test50 = BuildDeviceSetupStruct(50, UTL_DeviceSetupTaskAction::PREP, 1, dataTest50, sizeof(dataTest50)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pin1_2_3, connectMode1_2_3, VI.GetConnectMode(pin1_2_3)));
            CHECK(UT_DEBUG::checkEqual(pin4, connectMode4, VI.GetConnectMode(pin4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState5: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState6
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(6.5);
        const double fvRange(7.0);
        const double iClampMax1_2(210e-3);
        const double iClampMax3_4(20e-3);
        const double iClampMin1_2(-210e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-20e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode1_2(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_REMOTE);
        const double mvRange(7.0);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 162.5mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx];; // 16.6mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest60[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2"          , FloatM("5.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("210mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4"          , FloatM("20mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4"          , VIConnectModeM(VI_MODE_REMOTE), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2+pin3+pin4", FloatM("6.5V")                , false, 1 },
        };
        UTL_DeviceSetupStruct test60 = BuildDeviceSetupStruct(60, UTL_DeviceSetupTaskAction::PREP, 1, dataTest60, sizeof(dataTest60)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState6: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState6_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceI(pins, 20e-3); // preconditioning to 20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 20e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, connectMode1_2, VI.GetConnectMode(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState6: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState7a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(7.0);
        const double fvRange(7.0);
        const double iClampMax1_2(210e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-210e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(7.0);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 162.5mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 16.6mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest70[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("210mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4"          , FloatM("25mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test70 = BuildDeviceSetupStruct(70, UTL_DeviceSetupTaskAction::PREP, 1, dataTest70, sizeof(dataTest70)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState7a_preCon");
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState7b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(-3.0);
        const double vForce3_4(-6.0);
        const double fvRange1_2(3.6);
        const double fvRange3_4(7.0);
        const double iClampMax1_2(100e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-100e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange1_2(3.6);
        const double mvRange3_4(7.0);
        const double miRange(128e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // 75mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // 15.3mA
        FloatM1D miTol1_2(numPins1_2);
        miTol1_2 = percent * (fabs(mvExpect1_2) / resistorM1Ds[res40Idx]);
        FloatM1D miTol3_4(numPins3_4);
        miTol3_4 = percent * (fabs(mvExpect3_4) / resistorM1Ds[res392Idx]);
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest71[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2"          , FloatM("-3.0V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2"          , FloatM("-3.0V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4"          , FloatM("-6.0V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("100mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4"          , FloatM("25mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test71 = BuildDeviceSetupStruct(71, UTL_DeviceSetupTaskAction::PREP, 1, dataTest71, sizeof(dataTest71)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * fabs(mvExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * fabs(mvExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, miTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, miTol3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState8a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(6.5);
        const double fvRange(7.0);
        const double iClampMax1_2(210e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-210e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(7.0);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 162.5mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 16.6mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest80[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2+pin3+pin4", FloatM("6.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("210mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4"          , FloatM("25mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test80 = BuildDeviceSetupStruct(80, UTL_DeviceSetupTaskAction::PREP, 1, dataTest80, sizeof(dataTest80)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 20e-3); // preconditioning to 20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 20e-3, VI.GetForceI(pins), 1e-9));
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
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetVoltageMvMiNonGangState8b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(-3.6);
        const double vForce3_4(-6.4);
        const double fvRange1_2(3.6);
        const double fvRange3_4(7.0);
        const double iClampMax1_2(100e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-100e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange1_2(3.6);
        const double mvRange3_4(7.0);
        const double miRange(128e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // -90mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // -16.3mA
        FloatM1D miTol1_2(numPins1_2);
        miTol1_2 = percent * (fabs(mvExpect1_2) / resistorM1Ds[res40Idx]);
        FloatM1D miTol3_4(numPins3_4);
        miTol3_4 = percent * (fabs(mvExpect3_4) / resistorM1Ds[res392Idx]);
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest03[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2", VIConnectModeM(VI_MODE_LOCAL), false, 1 }
        };
        UTL_DeviceSetupStruct test03 = BuildDeviceSetupStruct(3, UTL_DeviceSetupTaskAction::PREP, 1, dataTest03, sizeof(dataTest03)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test03, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest81[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2", FloatM("-3.6V")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM("-3.6V")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin3+pin4", FloatM("-6.4V")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3+pin4", FloatM("-6.4V")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2", FloatM("-100mA")             , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin3+pin4", FloatM("-25mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4", VIConnectModeM(VI_MODE_LOCAL), false, 1 }
        };
        UTL_DeviceSetupStruct test81 = BuildDeviceSetupStruct(81, UTL_DeviceSetupTaskAction::PREP, 1, dataTest81, sizeof(dataTest81)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetVoltageMvMiNonGangState8b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, -20e-3); // preconditioning to -20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, -20e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * fabs(mvExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * fabs(mvExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, miTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, miTol3_4));
        }
        if (isDebug)
            std::cout << "SetVoltageMvMiNonGangState8b: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //----------------------------------

    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(SetVoltageMvMiNonGang)
#endif

#if ENABLE_CHANGE_VOLTAGE_CURRENT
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

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // ChangeVoltageMvMiNonGangState7a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(6.8);
        const double fvRange(7.0);
        const double iClampMax1_2(210e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-210e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(7.0);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 170mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 17.3mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest100[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test100 = BuildDeviceSetupStruct(100, UTL_DeviceSetupTaskAction::PREP, 1, dataTest100, sizeof(dataTest100)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test100, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest110[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("6.8V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("7.0V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2",           FloatM("210mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin3+pin4",           FloatM("25mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test110 = BuildDeviceSetupStruct(110, UTL_DeviceSetupTaskAction::PREP, 1, dataTest110, sizeof(dataTest110)/sizeof(InputTaskData));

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
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ChangeVoltageMvMiNonGangState7b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(-3.4);
        const double vForce3_4(-6.6);
        const double fvRange1_2(7.0);
        const double fvRange3_4(7.0);
        const double iClampMax(200e-3);  // default clamp after initialize
        const double iClampMin(-200e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange1_2(3.6);
        const double mvRange3_4(7.0);
        const double miRange(128e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // -85mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // -16.8mA
        FloatM1D miTol1_2(numPins1_2);
        miTol1_2 = percent * (fabs(mvExpect1_2) / resistorM1Ds[res40Idx]);
        FloatM1D miTol3_4(numPins3_4);
        miTol3_4 = percent * (fabs(mvExpect3_4) / resistorM1Ds[res392Idx]);
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest111[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2"          , FloatM("-3.4V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin3+pin4"          , FloatM("-6.6V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test111 = BuildDeviceSetupStruct(111, UTL_DeviceSetupTaskAction::PREP, 1, dataTest111, sizeof(dataTest111)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 6.0); // preconditioning to 6V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 6.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));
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
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * fabs(mvExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * fabs(mvExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, miTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, miTol3_4));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ChangeVoltageMvMiNonGangState7c
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());

        const double vForce(3.5);
        const double fvRange(3.6);
        const double iClampMax1_2(100e-3);
        const double iClampMax3_4(25e-3);
        const double iClampMin1_2(-100e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin3_4(-25e-3);  // default to a negative value of of MaxAllowedCurrent
        VIConnectPathM1D connectPathM1D(numPins, VI_TO_DUT);
        VIConnectModeM1D connectModeM1D(numPins, VI_MODE_REMOTE);
        connectModeM1D[SITE_1][0] = VI_MODE_LOCAL;
        connectModeM1D[SITE_1][1] = VI_MODE_LOCAL;
        connectModeM1D[SITE_2][0] = VI_MODE_LOCAL;
        connectModeM1D[SITE_2][1] = VI_MODE_LOCAL;
        const double mvRange(3.6);
        const double miRange(128e-3);
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 87.5mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 8.9mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest112[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("3.5V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3+pin4", FloatM("3.6V")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2"          , FloatM("-100mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin3+pin4"          , FloatM("-25mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test112 = BuildDeviceSetupStruct(112, UTL_DeviceSetupTaskAction::PREP, 1, dataTest112, sizeof(dataTest112)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, connectPathM1D, connectModeM1D);
            VI.ForceV(pins, 2.0); // preconditioning to 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7c: end" << std::endl;
    }

    // ----------------------------
    // ChangeVoltageMvMiNonGangState7d
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());

        const double vForce(-3.5);
        const double fvRange(7.0);
        const double iClampMax(200e-3);  // default clamp after initialize
        const double iClampMin(-200e-3);
        VIConnectPathM1D connectPathM1D(numPins, VI_TO_DUT);
        VIConnectModeM1D connectModeM1D(numPins, VI_MODE_LOCAL);
        connectModeM1D[SITE_1][0] = VI_MODE_REMOTE;
        connectModeM1D[SITE_1][1] = VI_MODE_REMOTE;
        connectModeM1D[SITE_2][0] = VI_MODE_REMOTE;
        connectModeM1D[SITE_2][1] = VI_MODE_REMOTE;
        const double mvRange(3.6);
        const double miRange(128e-3);
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // -85mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // -16.8mA
        FloatM1D miTol1_2(numPins1_2);
        miTol1_2 = percent * (fabs(mvExpect) / resistorM1Ds[res40Idx]);
        FloatM1D miTol3_4(numPins3_4);
        miTol3_4 = percent * (fabs(mvExpect) / resistorM1Ds[res392Idx]);
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest113[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("-3.5V"), false, 1 },
        };
        UTL_DeviceSetupStruct test113 = BuildDeviceSetupStruct(113, UTL_DeviceSetupTaskAction::PREP, 1, dataTest113, sizeof(dataTest113)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeVoltageMvMiNonGangState7d_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, connectPathM1D, connectModeM1D);
            VI.ForceV(pins, 6.0); // preconditioning to 6V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 6.0, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * fabs(mvExpect)));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, miTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, miTol3_4));
        }
        if (isDebug)
            std::cout << "ChangeVoltageMvMiNonGangState7d: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------

    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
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

    // ----------------------------
    // SetCurrentMiMvNonGangState1a
    // ----------------------------
    {
        const PinML pin3("pin3");
        const PinML pin4("pin4");
        const PinML pins("pin3+pin4");

        const double iForce(7.5e-3);
        const double fiRange(8e-3);
        const double vClampMax(5.0);
        const double vClampMin(-5.0);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(8e-3);
        const double mvRange(3.6);
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect(numPins);
        mvExpect = miExpect * resistorM1Ds[res392Idx];
        FloatM1D iMeas;
        FloatM1D vMeas;

        InputTaskData dataTest200[] = {
            // taskEnum                                  , pins       , value                         , rtv  , tc
            // ------------------------------------------, -----------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin5+pin6", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test200 = BuildDeviceSetupStruct(200, UTL_DeviceSetupTaskAction::PREP, 1, dataTest200, sizeof(dataTest200)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test200, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest210[] = {
            // taskEnum                                  , pins       , value          , rtv  , tc
            // ------------------------------------------, -----------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4", FloatM("7.5mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4", FloatM("8mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4", FloatM("5V")   , false, 1 },
        };
        UTL_DeviceSetupStruct test210 = BuildDeviceSetupStruct(210, UTL_DeviceSetupTaskAction::PREP, 1, dataTest210, sizeof(dataTest210)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pins, vMeas, utlVoid);
            if (isSim()) {
                iMeas = miExpect;
                vMeas = mvExpect;

            }
            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
        }
        if (isDebug)
            std::cout << "DUTApplCurrentMiMvNonGangState1a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState1b
    // ----------------------------
    {
        const PinML pin5("pin5");
        const PinML pin6("pin6");
        const PinML pins("pin5+pin6");

        const double iForce(900e-6);
        const double fiRange(8e-3);
        const double vClampMax(4.0);
        const double vClampMin(-4.0);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(3.6);
        const int numPins(pins.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect(numPins);
        mvExpect = miExpect * resistorM1Ds[res3920Idx];
        FloatM1D iMeas;
        FloatM1D vMeas;

        InputTaskData dataTest211[] = {
            // taskEnum                                  , pins       , value          , rtv  , tc
            // ------------------------------------------, -----------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin5+pin6", FloatM("900uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin5+pin6", FloatM("900uA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin5+pin6", FloatM("-4V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test211 = BuildDeviceSetupStruct(211, UTL_DeviceSetupTaskAction::PREP, 1, dataTest211, sizeof(dataTest211)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pins, vMeas, utlVoid);
            if (isSim()) {
                iMeas = miExpect;
                vMeas = mvExpect;
            }
            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState1c
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double iForce3_4(7.5e-3);
        const double iForce5_6(900e-6);
        const double fiRange(8e-3);
        const double vClampMax(4.0);
        const double vClampMin(-4.0);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode5_6(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(3.6);
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double miExpect3_4(iForce3_4);
        const double miExpect5_6(iForce5_6);
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx];
        FloatM1D mvExpect5_6(numPins5_6);
        mvExpect5_6 = miExpect5_6 * resistorM1Ds[res3920Idx];
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;

        InputTaskData dataTest212[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4+pin5+pin6", FloatM("900uA"), true , 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4+pin5+pin6", FloatM("900uA"), true , 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4"          , FloatM("7.5mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4"          , FloatM("8mA")  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4+pin5+pin6", FloatM("4V")   , false, 1 },
        };
        UTL_DeviceSetupStruct test212 = BuildDeviceSetupStruct(212, UTL_DeviceSetupTaskAction::PREP, 1, dataTest212, sizeof(dataTest212)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState1c_preCon");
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
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pin5_6, connectMode5_6, VI.GetConnectMode(pin5_6)));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iForce5_6, VI.GetForceI(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            if (isSim()) {
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
            }
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState1c: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState2
    // ----------------------------
    {
        const PinML pin3("pin3");
        const PinML pin4("pin4");
        const PinML pin5("pin5");
        const PinML pin6("pin6");
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5_6("pin4+pin5+pin6");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double iForce3_4(7.9e-3);
        const double iForce5_6(1e-3);
        const double fiRange(8e-3);
        const double vClampMax3_4(6.5);
        const double vClampMax5_6(7.0);
        const double vClampMin3_4(-6.5);
        const double vClampMin5_6(-7.0);
        const VI_CONNECT_MODE connectMode3(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode4_5_6(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(3.6);
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double miExpect3_4(iForce3_4);
        const double miExpect5_6(iForce5_6);
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // 5.88V
        FloatM1D mvExpect5_6(numPins5_6);
        mvExpect5_6 = miExpect5_6 * resistorM1Ds[res3920Idx]; // 6.66V
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;

        InputTaskData dataTest220[] = {
            // taskEnum                                  , pins       , value                         , rtv  , tc
            // ------------------------------------------, -----------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin5+pin6", FloatM("1mA")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin5+pin6", FloatM("8mA")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin5+pin6", FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin5+pin6", FloatM("-7V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin4+pin5", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test220 = BuildDeviceSetupStruct(220, UTL_DeviceSetupTaskAction::PREP, 1, dataTest220, sizeof(dataTest220)/sizeof(InputTaskData));

        InputTaskData dataTest221[] = {
            // taskEnum                                  , pins       , value          , rtv  , tc
            // ------------------------------------------, -----------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4", FloatM("7.9mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4", FloatM("7.9mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4", FloatM("6.5V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4", FloatM("-6.5V"), false, 1 },
        };
        UTL_DeviceSetupStruct test221 = BuildDeviceSetupStruct(221, UTL_DeviceSetupTaskAction::PREP, 1, dataTest221, sizeof(dataTest221)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pin3, connectMode3, VI.GetConnectMode(pin3)));
            CHECK(UT_DEBUG::checkEqual(pin4_5_6, connectMode4_5_6, VI.GetConnectMode(pin4_5_6)));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iForce5_6, VI.GetForceI(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vClampMax5_6, VI.GetClampVmax(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vClampMin5_6, VI.GetClampVmin(pin5_6), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            if (isSim()) {
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
            }
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState2: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState3a
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        const double iForce(1.7e-3);
        const double fiRange(8e-3); // promote from iForce
        const double vClampMax(7.0);
        const double vClampMin3_4(-6.8);
        const double vClampMin5_6(-7.0); // default from iClampMax
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 0.67V
        FloatM1D mvExpect5_6(numPins5_6);
        mvExpect5_6 = miExpect * resistorM1Ds[res3920Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;

        InputTaskData dataTest230a[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4+pin5+pin6", FloatM("1.7mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4+pin5+pin6", FloatM("1.7mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4+pin5+pin6", FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4",           FloatM("-6.8V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4+pin5+pin6", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test230a = BuildDeviceSetupStruct(230, UTL_DeviceSetupTaskAction::PREP, 1, dataTest230a, sizeof(dataTest230a)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vClampMin5_6, VI.GetClampVmin(pin5_6), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            if (isSim()) {
                iMeas = miExpect;
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState3b
    // ----------------------------
    {
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5("pin4+pin5");
        const PinML pin5_6("pin5+pin6");
        const PinML pins("pin3+pin4+pin5+pin6");

        FloatM setCurrentM(1.72e-3);   // per site value but both sites have the same value
        setCurrentM[SITE_2] = 1.72e-3;

        const double iForce(1.72e-3);
        const double fiRange(8e-3); // promote from vForce
        const double vClampMax(7.0);
        const double vClampMin3_6(-7.0); // default to a negative  of vClampMax
        const double vClampMin4_5(-6.9);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(8e-3);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 0.67V
        FloatM1D mvExpect5_6(numPins5_6);
        mvExpect5_6 = miExpect * resistorM1Ds[res3920Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;

        InputTaskData dataTest231b[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4+pin5+pin6", setCurrentM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4+pin5+pin6", setCurrentM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4+pin5+pin6", FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin4+pin5"          , FloatM("-6.9V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4+pin5+pin6", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test231b = BuildDeviceSetupStruct(231, UTL_DeviceSetupTaskAction::PREP, 1, dataTest231b, sizeof(dataTest231b)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_6, vClampMin3_6, VI.GetClampVmin(pin3_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin4_5, vClampMin4_5, VI.GetClampVmin(pin4_5), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);
            if (isSim()) {
                iMeas = miExpect;
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState3b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState4
    // ----------------------------
    {
        const PinML pin6("pin6");
        const PinML pin3_4("pin3+pin4");
        const PinML pin3_6("pin3+pin6");
        const PinML pin4_5("pin4+pin5");
        const PinML pin5_6("pin5+pin6");
        const PinML pin3_4_5("pin3+pin4+pin5");
        const PinML pins("pin3+pin4+pin5+pin6");

        FloatM setCurrentM(638e-6);   // different per site values: 638uA for site1 and 790uA for site2
        setCurrentM[SITE_2] = 790e-6;
        FloatM minAllowedVoltageM(-4.0);
        minAllowedVoltageM[SITE_2] = -5.0;

        const int numPins(pins.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D iForceM1D(numPins, 638e-6);
        iForceM1D[SITE_2] = 790e-6;
        const double fiRange(8e-3); // promote from iForce
        const double vClampMax4_5(4.5);
        FloatM1D vClampMaxM1D3_6(pin3_6.GetNumPins(), 4.0);
        vClampMaxM1D3_6[SITE_2] = 5.0;
        FloatM1D vClampMinM1D(numPins, -4.0);
        vClampMinM1D[SITE_2] = -5.0;
        const VI_CONNECT_MODE connectMode3_4_5(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode6(VI_MODE_REMOTE);
        const double miRange(8e-3);
        const double mvRange(3.6);
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        FloatM1D miExpectM1D(numPins, 638e-6); // 4 pins
        miExpectM1D[SITE_2] = 790e-6;
        FloatM1D miExpectM1D3_4(numPins3_4, 638e-6); // 2 pins
        miExpectM1D3_4[SITE_2] = 790e-6;
        FloatM1D mvExpectM1D3_4(numPins3_4);
        mvExpectM1D3_4 = miExpectM1D3_4 * resistorM1Ds[res392Idx]; // 0.25V for site1, 0.31V for site2
        FloatM1D miExpectM1D5_6(numPins5_6, 638e-6); // 2 pins
        miExpectM1D5_6[SITE_2] = 790e-6;
        FloatM1D mvExpectM1D5_6(numPins5_6);
        mvExpectM1D5_6 = miExpectM1D5_6 * resistorM1Ds[res3920Idx]; // 2.5V for site1, 3.1V for site2
        FloatM1D iMeasM1D;
        FloatM1D vMeasM1D3_4;
        FloatM1D vMeasM1D5_6;

        InputTaskData dataTest202[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3"     , VIConnectModeM(VI_MODE_LOCAL), false, 1 }
        };
        UTL_DeviceSetupStruct test202 = BuildDeviceSetupStruct(202, UTL_DeviceSetupTaskAction::PREP, 1, dataTest202, sizeof(dataTest202)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test202, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest240[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4+pin5+pin6", setCurrentM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4+pin5+pin6", setCurrentM                   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin4+pin5"          , FloatM("4.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4+pin5+pin6", minAllowedVoltageM            , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin4+pin5"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test240 = BuildDeviceSetupStruct(240, UTL_DeviceSetupTaskAction::PREP, 1, dataTest240, sizeof(dataTest240)/sizeof(InputTaskData));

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
            CHECK(UT_DEBUG::checkEqual(pin3_4_5, connectMode3_4_5, VI.GetConnectMode(pin3_4_5)));
            CHECK(UT_DEBUG::checkEqual(pin6, connectMode6, VI.GetConnectMode(pin6)));
            CHECK(UT_DEBUG::checkClose(pins, iForceM1D, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_6, vClampMaxM1D3_6, VI.GetClampVmax(pin3_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin4_5, vClampMax4_5, VI.GetClampVmax(pin4_5), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMinM1D, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeasM1D, utlVoid);
            VI.MeasureVAverage(pin3_4, vMeasM1D3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeasM1D5_6, utlVoid5_6);
            if (isSim()) {
                iMeasM1D = miExpectM1D;
                vMeasM1D3_4 = mvExpectM1D3_4;
                vMeasM1D5_6 = mvExpectM1D5_6;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpectM1D, iMeasM1D, percent * miExpectM1D));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpectM1D3_4, vMeasM1D3_4, percent * mvExpectM1D3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpectM1D5_6, vMeasM1D5_6, percent * mvExpectM1D5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState4: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState5
    // ----------------------------
    {
        const PinML pin4("pin4");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_2_3("pin1+pin2+pin3");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(100e-3);
        const double iForce3_4(15.3e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(6.0);
        const double vClampMax3_4(6.5);
        const double vClampMin1_2(-vClampMax1_2); // default to a negative value of of MaxAllowedVoltage
        const double vClampMin3_4(-vClampMax3_4); // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode1_2(VI_MODE_REMOTE);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // 4V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // 6V
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest250[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2+pin3+pin4", FloatM("15.3mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("6V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("6.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2"          , VIConnectModeM(VI_MODE_REMOTE), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"          , FloatM("100mA")               , false, 1 },
        };
        UTL_DeviceSetupStruct test250 = BuildDeviceSetupStruct(250, UTL_DeviceSetupTaskAction::PREP, 1, dataTest250, sizeof(dataTest250)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState5: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState5_preCon");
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, connectMode1_2, VI.GetConnectMode(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState5: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState6
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(16.5e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(6.0);
        const double vClampMax3_4(7.0);
        const double vClampMin1_2(-6.0);  // default to a negative value of of MaxAllowedCurrent
        const double vClampMin3_4(-7.0);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 162.5mA
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 16.6mA
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest260[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"          , FloatM("125mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("6V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4"          , VIConnectModeM(VI_MODE_REMOTE), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2+pin3+pin4", FloatM("16.5mA")              , false, 1 },
        };
        UTL_DeviceSetupStruct test260 = BuildDeviceSetupStruct(260, UTL_DeviceSetupTaskAction::PREP, 1, dataTest260, sizeof(dataTest260)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState6: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState6_preCon");
#endif
            VI.Initialize(pins);
            VI.Disconnect(pins);
            VI.ForceI(pins, 20e-3); // preconditioning to 20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 20e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState6: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState7a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(17e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(2.0);
        const double vClampMax3_4(7.0);
        const double vClampMin1_2(-2.0); // default to a negative value of of MaxAllowedCurrent
        const double vClampMin3_4(-7.0); // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.68V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest270[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2+pin3+pin4", FloatM("17mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("2V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test270 = BuildDeviceSetupStruct(270, UTL_DeviceSetupTaskAction::PREP, 1, dataTest270, sizeof(dataTest270)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7a_preCon");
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState7b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(-75e-3);
        const double iForce3_4(-15.3e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(4.0);
        const double vClampMax3_4(7.0);
        const double vClampMin1_2(-4.0);  // default to a negative value of of MaxAllowedCurrent
        const double vClampMin3_4(-7.0);  // defualt to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(128e-3);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // -3V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // -6V
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect1_2) * resistorM1Ds[res40Idx]);
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect3_4) * resistorM1Ds[res392Idx]);
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest271[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"          , FloatM("-75mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2"          , FloatM("-75mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4"          , FloatM("-15.3mA")             , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4"          , FloatM("-15.3mA")             , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("4V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test271 = BuildDeviceSetupStruct(271, UTL_DeviceSetupTaskAction::PREP, 1, dataTest271, sizeof(dataTest271)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState7b_preCon");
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * fabs(miExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * fabs(miExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
        }
        if (isDebug)
            std::cout << "DUTSetCurrentMvMiNonGangState7b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState8a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(17e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(2.0);
        const double vClampMax3_4(7.0);
        const double vClampMin1_2(-2.0);  // default to a negative value of of MaxAllowedCurrent
        const double vClampMin3_4(-7.0);  // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.68V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest280[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2+pin3+pin4", FloatM("17mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("2V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test280 = BuildDeviceSetupStruct(280, UTL_DeviceSetupTaskAction::PREP, 1, dataTest280, sizeof(dataTest280)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 20e-3); // preconditioning to 20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 20e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentMiMvNonGangState8b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(-90e-3);
        const double iForce3_4(-16.3e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(5.0);  // default to a negative value of of MinAllowedCurrent
        const double vClampMax3_4(7.0);  // default to a negative value of of MinAllowedCurrent
        const double vClampMin1_2(-5.0);
        const double vClampMin3_4(-7.0);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // -3.6V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // -6.4V
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect1_2) * resistorM1Ds[res40Idx]);
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect3_4) * resistorM1Ds[res392Idx]);
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest203[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test203 = BuildDeviceSetupStruct(203, UTL_DeviceSetupTaskAction::PREP, 1, dataTest203, sizeof(dataTest203)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test203, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest281[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"          , FloatM("-90mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4"          , FloatM("-16.3mA")             , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2"          , FloatM("-5V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4"          , FloatM("-7V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test281 = BuildDeviceSetupStruct(281, UTL_DeviceSetupTaskAction::PREP, 1, dataTest281, sizeof(dataTest281)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentMiMvNonGangState8b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, -20e-3); // preconditioning to -20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, -20e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * fabs(miExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * fabs(miExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
        }
        if (isDebug)
            std::cout << "SetCurrentMiMvNonGangState8b: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //----------------------------------

    VI.Force(pinsNonGang, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(SetCurrentMiMvNonGang)
#endif

#if ENABLE_CHANGE_VOLTAGE_CURRENT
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

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // ChangeCurrentMiMvNonGangState8a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(17e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(2.0);
        const double vClampMax3_4(7.0);
        const double vClampMin1_2(-2.0); // default to a negative value of of MaxAllowedVoltage
        const double vClampMin3_4(-7.0); // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.68V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest300[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test300 = BuildDeviceSetupStruct(300, UTL_DeviceSetupTaskAction::PREP, 1, dataTest300, sizeof(dataTest300)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test300, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest310[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("17mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("2V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("7V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 },
        };
        UTL_DeviceSetupStruct test310 = BuildDeviceSetupStruct(310, UTL_DeviceSetupTaskAction::PREP, 1, dataTest310, sizeof(dataTest310)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 10e-3); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ChangeCurrentMiMvNonGangState8b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(-85e-3);
        const double iForce3_4(-16.8e-3);
        const double fiRange(128e-3);
        const double vClampMax(7.0);  // default clamp after initialize
        const double vClampMin(-7.0);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // -3.4V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // -6.6V
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect1_2) * resistorM1Ds[res40Idx]);
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect3_4) * resistorM1Ds[res392Idx]);
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest311[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2"          , FloatM("-85mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin3+pin4"          , FloatM("-16.8mA")             , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 },
        };
        UTL_DeviceSetupStruct test311 = BuildDeviceSetupStruct(311, UTL_DeviceSetupTaskAction::PREP, 1, dataTest311, sizeof(dataTest311)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 5e-3, fiRange); // preconditioning to 5mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 5e-3, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pins, miRange);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * fabs(miExpect1_2)));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * fabs(miExpect3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ChangeCurrentMiMvNonGangState8c
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());

        const double iForce(17e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(1.5);  // default to a negative value of of MinAllowedCurrent
        const double vClampMax3_4(7.0);  // default to a negative value of of MinAllowedCurrent
        const double vClampMin1_2(-1.5);
        const double vClampMin3_4(-7.0);
        VIConnectPathM1D connectPathM1D(numPins, VI_TO_DUT);
        VIConnectModeM1D connectModeM1D(numPins, VI_MODE_REMOTE);
        connectModeM1D[SITE_1][0] = VI_MODE_LOCAL;
        connectModeM1D[SITE_1][1] = VI_MODE_LOCAL;
        connectModeM1D[SITE_2][0] = VI_MODE_LOCAL;
        connectModeM1D[SITE_2][1] = VI_MODE_LOCAL;
        const double miRange(fiRange);
        const double mvRange(7.0);
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.68V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 6.7V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest312[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("17mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4", FloatM("128mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2"          , FloatM("-1.5V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4"          , FloatM("-7V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test312 = BuildDeviceSetupStruct(312, UTL_DeviceSetupTaskAction::PREP, 1, dataTest312, sizeof(dataTest312)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, connectPathM1D, connectModeM1D);
            VI.ForceI(pins, 10e-3); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8c: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ChangeCurrentMiMvNonGangState8d
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());

        const double iForce(-16.5e-3);
        const double fiRange(128e-3);
        const double vClampMax(7.0);  // default clamp after initialize
        const double vClampMin(-7.0);
        VIConnectPathM1D connectPathM1D(numPins, VI_TO_DUT);
        VIConnectModeM1D connectModeM1D(numPins, VI_MODE_LOCAL);
        connectModeM1D[SITE_1][0] = VI_MODE_REMOTE;
        connectModeM1D[SITE_1][1] = VI_MODE_REMOTE;
        connectModeM1D[SITE_2][0] = VI_MODE_REMOTE;
        connectModeM1D[SITE_2][1] = VI_MODE_REMOTE;
        const double miRange(fiRange);
        const double mvRange(7.0);
        const double percentMi(0.12); // 12% for the mi tolerance
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // -0.66V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // -6.5V
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect) * resistorM1Ds[res40Idx]);
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect) * resistorM1Ds[res392Idx]);
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest313[] = {
            // taskEnum                                  , pins                 , value            , rtv  , tc
            // ------------------------------------------, ---------------------, -----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("-16.5mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test313 = BuildDeviceSetupStruct(313, UTL_DeviceSetupTaskAction::PREP, 1, dataTest313, sizeof(dataTest313)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ChangeCurrentMiMvNonGangState8d_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, connectPathM1D, connectModeM1D);
            VI.ForceI(pins, 6e-3, fiRange); // preconditioning to 6mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 6e-3, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectModeM1D, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percentMi * fabs(miExpect)));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
        }
        if (isDebug)
            std::cout << "ChangeCurrentMiMvNonGangState8d: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------

    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(ChangeCurrentMiMvNonGang)
#endif
#endif

#if ENABLE_CHANGE_VOLTAGE_CURRENT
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

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // MaxAllowedCurrentNonGangState7a
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(5.0);
        const double fvRange(7.0);
        const double iClampMax(165e-3);
        const double iClampMin(-165e-3); // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(fvRange);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 125mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 12.8mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest400[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test400 = BuildDeviceSetupStruct(400, UTL_DeviceSetupTaskAction::PREP, 1, dataTest400, sizeof(dataTest400)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test400, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest410[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2+pin3+pin4", FloatM("165mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test410 = BuildDeviceSetupStruct(410, UTL_DeviceSetupTaskAction::PREP, 1, dataTest410, sizeof(dataTest410)/sizeof(InputTaskData));

        InputTaskData dataTest411[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("5V")   , false, 1 },
        };
        UTL_DeviceSetupStruct test411 = BuildDeviceSetupStruct(411, UTL_DeviceSetupTaskAction::PREP, 1, dataTest411, sizeof(dataTest411)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7a: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7a_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 0.2, fvRange); // preconditioning to 0.2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7a: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedCurrentNonGangState7b
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(-6.0);
        const double fvRange(7.0);
        const double iClampMax(170e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMin(-170e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(fvRange);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 150mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 15.3mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest412[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2+pin3+pin4", FloatM("-170mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test412 = BuildDeviceSetupStruct(412, UTL_DeviceSetupTaskAction::PREP, 1, dataTest412, sizeof(dataTest412)/sizeof(InputTaskData));

        InputTaskData dataTest413[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("-6V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test413 = BuildDeviceSetupStruct(413, UTL_DeviceSetupTaskAction::PREP, 1, dataTest413, sizeof(dataTest413)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7b: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7b_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 0.2, fvRange); // preconditioning to 0.2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7b: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedCurrentNonGangState7c
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(6.8);
        const double fvRange(7.0);
        const double iClampMax1_2(220e-3);
        const double iClampMax3_4(210e-3);   // defaulting to a negative value of MinAllowedCurrent
        const double iClampMin(-210e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(fvRange);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 170mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 17.3mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest416[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2+pin3+pin4", FloatM("-210mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("220mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test416 = BuildDeviceSetupStruct(416, UTL_DeviceSetupTaskAction::PREP, 1, dataTest416, sizeof(dataTest416)/sizeof(InputTaskData));

        InputTaskData dataTest417[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("6.8V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test417 = BuildDeviceSetupStruct(417, UTL_DeviceSetupTaskAction::PREP, 1, dataTest417, sizeof(dataTest417)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7c: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7c_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 0.2, fvRange); // preconditioning to 0.2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7c: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedCurrentNonGangState7d
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce(6.0);
        const double fvRange(7.0);
        const double iClampMax(205e-3);
        const double iClampMin1_2(-190e-3);
        const double iClampMin3_4(-205e-3);   // defaulting to a negative value of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange(fvRange);
        const double miRange(256e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx]; // 150mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx]; // 15.3mA
        FloatM1D vMeas;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest418[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2+pin3+pin4", FloatM("205mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2"          , FloatM("-190mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test418 = BuildDeviceSetupStruct(418, UTL_DeviceSetupTaskAction::PREP, 1, dataTest418, sizeof(dataTest418)/sizeof(InputTaskData));

        InputTaskData dataTest419[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin2+pin3+pin4", FloatM("6V")    , false, 1 },
        };
        UTL_DeviceSetupStruct test419 = BuildDeviceSetupStruct(419, UTL_DeviceSetupTaskAction::PREP, 1, dataTest419, sizeof(dataTest419)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7d: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7d_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceV(pins, 0.2, fvRange); // preconditioning to 0.2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, vForce, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pins, vMeas, utlVoid);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas = mvExpect;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7d: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedCurrentNonGangState7e
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(5.0);
        const double fvRange1_2(7.0);
        const double iForce3_4(14e-3);
        const double fiRange3_4(128e-3);
        const double iClampMax1_2(175e-3);
        const double iClampMin1_2(-170e-3);
        const double vClampMax3_4(6.5);
        const double vClampMin3_4(-6.5);  // defaulting to a negative value of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double mvRange1_2(fvRange1_2);
        const double miRange1_2(128e-3);
        const double mvRange3_4(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miRange3_4(fiRange3_4);
        const double mvExpect1_2(vForce1_2);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // 125mA
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // 5.5V
        FloatM1D vMeas1_2;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas3_4;

        InputTaskData dataTest420[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2"          , FloatM("5V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2"          , FloatM("7V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("175mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin2"          , FloatM("-170mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("6.5V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test420 = BuildDeviceSetupStruct(420, UTL_DeviceSetupTaskAction::PREP, 1, dataTest420, sizeof(dataTest420)/sizeof(InputTaskData));
        InputTaskData dataTest421[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin3+pin4"          , FloatM("14mA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test421 = BuildDeviceSetupStruct(421, UTL_DeviceSetupTaskAction::PREP, 1, dataTest421, sizeof(dataTest421)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7e: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedCurrentNonGangState7e_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pin1_2, VI_FORCE_V, 0.2, 1.8, 10e-3); // preconditioning to 0.2V and iclamp of 10mA
            VI.Force(pin3_4, VI_FORCE_I, 2e-3, fiRange3_4, 2.0); // preconditioning to 2mA and vclamp of 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, 0.2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, 2e-3, VI.GetForceI(pin3_4), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fiRange3_4, VI.GetForceIRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);
            VI.SetMeasureIRange(pin1_2, miRange1_2);
            VI.SetMeasureIRange(pin3_4, miRange3_4);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedCurrentNonGangState7e: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedVoltageNonGangState7f
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(15e-3);
        const double fiRange(128e-3);
        const double vClampMax(6.5);
        const double vClampMin(-6.5); // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode(VI_MODE_REMOTE);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.6V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 5.9V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest401[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test401 = BuildDeviceSetupStruct(401, UTL_DeviceSetupTaskAction::PREP, 1, dataTest401, sizeof(dataTest401)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test401, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest422[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("6.5V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test422 = BuildDeviceSetupStruct(422, UTL_DeviceSetupTaskAction::PREP, 1, dataTest422, sizeof(dataTest422)/sizeof(InputTaskData));

        InputTaskData dataTest423[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("15mA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test423 = BuildDeviceSetupStruct(423, UTL_DeviceSetupTaskAction::PREP, 1, dataTest423, sizeof(dataTest423)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7f: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7f_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.ForceI(pins, 10e-3, fiRange); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7f: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedVoltageNonGangState7g
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(-14e-3);
        const double fiRange(128e-3);
        const double vClampMax(6); // default to a negative value of of MinAllowedVoltage
        const double vClampMin(-6);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.56V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 5.5V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest424[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("-6V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test424 = BuildDeviceSetupStruct(424, UTL_DeviceSetupTaskAction::PREP, 1, dataTest424, sizeof(dataTest424)/sizeof(InputTaskData));

        InputTaskData dataTest425[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("-14mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test425 = BuildDeviceSetupStruct(425, UTL_DeviceSetupTaskAction::PREP, 1, dataTest425, sizeof(dataTest425)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7g: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7g_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 10e-3, fiRange); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            TIME.Wait(0.001); // 1ms settling for FI
            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7g: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedVoltageNonGangState7h
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(-15e-3);
        const double fiRange(128e-3);
        const double vClampMax1_2(3.0);
        const double vClampMax3_4(6.9); // default to a negative value of of MinAllowedVoltage
        const double vClampMin(-6.9);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const double percentMi(0.12); // 12% for the mi tolerance
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // -0.6V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // -5.9V
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect) * resistorM1Ds[res40Idx]);
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect) * resistorM1Ds[res392Idx]);
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest426[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("-6.9V"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2"          , FloatM("3V")   , false, 1 },
        };
        UTL_DeviceSetupStruct test426 = BuildDeviceSetupStruct(426, UTL_DeviceSetupTaskAction::PREP, 1, dataTest426, sizeof(dataTest426)/sizeof(InputTaskData));

        InputTaskData dataTest427[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("-15mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test427 = BuildDeviceSetupStruct(427, UTL_DeviceSetupTaskAction::PREP, 1, dataTest427, sizeof(dataTest427)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7h: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7h_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 10e-3, fiRange); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percentMi * fabs(miExpect)));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7h: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedVoltageNonGangState7i
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce(13e-3);
        const double fiRange(128e-3);
        const double vClampMax(6.0);
        const double vClampMin1_2(-3.0);
        const double vClampMin3_4(-6.0); // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange(fiRange);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect(iForce);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect * resistorM1Ds[res40Idx]; // 0.52V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect * resistorM1Ds[res392Idx]; // 5V
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest428[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("6V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2"          , FloatM("-3V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test428 = BuildDeviceSetupStruct(428, UTL_DeviceSetupTaskAction::PREP, 1, dataTest428, sizeof(dataTest428)/sizeof(InputTaskData));

        InputTaskData dataTest429[] = {
            // taskEnum                                  , pins                 , value          , rtv  , tc
            // ------------------------------------------, ---------------------, ---------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2+pin3+pin4", FloatM("13mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test429 = BuildDeviceSetupStruct(429, UTL_DeviceSetupTaskAction::PREP, 1, dataTest429, sizeof(dataTest429)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7i: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("MaxAllowedVoltageNonGangState7i_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceI(pins, 10e-3, fiRange); // preconditioning to 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pins, iForce, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fiRange, VI.GetForceIRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureIAverage(pins, iMeas, utlVoid);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas = miExpect;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pins, miExpect, iMeas, percent * miExpect));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "MaxAllowedVoltageNonGangState7i: end" << std::endl << std::endl;
    }

    // ----------------------------
    // MaxAllowedCurrentOddEvenNonGangState7j
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin4("pin4");
        const PinML pin1_3("pin1+pin3");
        const PinML pin2_4("pin2+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        InputTaskData dataTest430[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin3", FloatM("3.1V")               , false, 1 },

            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin2+pin4", FloatM("3.2V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin2+pin4", VIConnectModeM(VI_MODE_LOCAL), false, 1 },
        };
        UTL_DeviceSetupStruct test430 = BuildDeviceSetupStruct(430, UTL_DeviceSetupTaskAction::PREP, 1, dataTest430, sizeof(dataTest430)/sizeof(InputTaskData));

        InputTaskData dataTest431[] = {
            // taskEnum                                  , pins       , value                        , rtv  , tc
            // ------------------------------------------, -----------, -----------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin1+pin3", FloatM("3.7V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin3", FloatM("3.7V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin3", FloatM("150mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin1+pin3", FloatM("-150mA")             , false, 1 },

            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin2+pin4", FloatM("1.2V")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin2+pin4", FloatM("1.3V")               , false, 1 },
        };
        UTL_DeviceSetupStruct test431 = BuildDeviceSetupStruct(431, UTL_DeviceSetupTaskAction::PREP, 1, dataTest431, sizeof(dataTest431)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "MaxAllowedCurrentOddEvenNonGangState7j: begin" << std::endl << std::endl;

        // pre-conditioning setup
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(pins, VI_FORCE_V, 0V, 7V, 256mA);
        VI.Gate(pins, VI_GATE_ON);
        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkClose(pins, 0, VI.GetForceV(pins), 1e-9));
        CHECK(UT_DEBUG::checkClose(pins, 256mA, VI.GetClampImax(pins), 1e-9));
        CHECK(UT_DEBUG::checkClose(pins, -256mA, VI.GetClampImin(pins), 1e-9));

        // Test dataTest430
        UTLGenerateViDeviceSetupEvent(pins, test430, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pins, test430, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT,  VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V,  VI.GetForceType(pins)));
        // SupplyConnectMode only works with Apply task
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL,  VI.GetConnectMode(pins)));

        CHECK(UT_DEBUG::checkClose(pin1_3,   3.1V, VI.GetForceV(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3,   7.0V, VI.GetForceVRange(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3,  256mA, VI.GetClampImax(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3, -256mA, VI.GetClampImin(pin1_3), 1e-9));

        CHECK(UT_DEBUG::checkClose(pin2_4,   3.2V, VI.GetForceV(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4,   7.0V, VI.GetForceVRange(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4,  256mA, VI.GetClampImax(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4, -256mA, VI.GetClampImin(pin2_4), 1e-9));

        // Test dataTest431
        UTLGenerateViDeviceSetupEvent(pins, test431, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(pins, test431, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(pins,     VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins,    VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));

        CHECK(UT_DEBUG::checkClose(pin1_3,   3.7V, VI.GetForceV(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3,     7V, VI.GetForceVRange(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3,  150mA, VI.GetClampImax(pin1_3), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin1_3, -150mA, VI.GetClampImin(pin1_3), 1e-9));

        CHECK(UT_DEBUG::checkClose(pin2_4,   1.2V, VI.GetForceV(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4,   1.8V, VI.GetForceVRange(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4,  256mA, VI.GetClampImax(pin2_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin2_4, -256mA, VI.GetClampImin(pin2_4), 1e-9));

        const double mvRange1_3(7.0);
        const double mvRange2_4(1.8);
        const double miRange(128mA);
        const double mvExpect1_3(3.7);
        const double mvExpect2_4(1.2);
        const double miExpect1(mvExpect1_3 / res1_2);
        const double miExpect2(mvExpect2_4 / res1_2);
        const double miExpect3(mvExpect1_3 / res3_4);
        const double miExpect4(mvExpect2_4 / res3_4);

        const int numPins(pin1.GetNumPins()); // same for other individual pins
        const int numPins1_3(pin1_3.GetNumPins());
        const int numPins2_4(pin1_3.GetNumPins());
        FloatM1D utlVoid(numPins, UTL_VOID);
        FloatM1D utlVoid1_3(numPins1_3, UTL_VOID);
        FloatM1D utlVoid2_4(numPins2_4, UTL_VOID);
        FloatM1D vMeas1_3;
        FloatM1D vMeas2_4;
        FloatM1D iMeas1;
        FloatM1D iMeas2;
        FloatM1D iMeas3;
        FloatM1D iMeas4;

        VI.SetMeasureSamples(pins, _sample);
        VI.SetMeasureVRange(pin1_3, mvRange1_3);
        VI.SetMeasureVRange(pin2_4, mvRange2_4);
        VI.SetMeasureIRange(pins, miRange);

        VI.MeasureVAverage(pin1_3, vMeas1_3, utlVoid1_3);
        VI.MeasureVAverage(pin2_4, vMeas2_4, utlVoid2_4);
        VI.MeasureIAverage(pin1, iMeas1, utlVoid);
        VI.MeasureIAverage(pin2, iMeas2, utlVoid);
        VI.MeasureIAverage(pin3, iMeas3, utlVoid);
        VI.MeasureIAverage(pin4, iMeas4, utlVoid);
        if (isSim()) {
            vMeas1_3 = mvExpect1_3;
            vMeas2_4 = mvExpect2_4;
            iMeas1 = miExpect1;
            iMeas2 = miExpect2;
            iMeas3 = miExpect3;
            iMeas4 = miExpect4;
        }

        CHECK(UT_DEBUG::checkClose(pin1_3, mvExpect1_3, vMeas1_3, percent * mvExpect1_3));
        CHECK(UT_DEBUG::checkClose(pin2_4, mvExpect2_4, vMeas2_4, percent * mvExpect2_4));
        CHECK(UT_DEBUG::checkClose(pin1, miExpect1, iMeas1, percent * miExpect1));
        CHECK(UT_DEBUG::checkClose(pin2, miExpect2, iMeas2, percent * miExpect2));
        CHECK(UT_DEBUG::checkClose(pin3, miExpect3, iMeas3, percent * miExpect3));
        CHECK(UT_DEBUG::checkClose(pin4, miExpect4, iMeas4, percent * miExpect4));

        if (isDebug)
            std::cout << "MaxAllowedCurrentOddEvenNonGangState7j: end" << std::endl << std::endl;
    }

    //----------------------------------
    // clean-up
    //---------------------------------

    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(AllowedLevelsNonGang)
#endif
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

    const PinML pinsNonGang("pinsNonGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

#if ENABLE_CHANGE_VOLTAGE_CURRENT
    // ----------------------------
    // ApplyAndChangeVoltageNonGang
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(0.5);
        const double vForce3_4(5.0);
        const double fvRange1_2(1.8);
        const double fvRange3_4(7.0);
        const double iClampMax(50e-3);
        const double iClampMin(-50e-3); // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode1_2(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_REMOTE);
        const double mvRange1_2(1.8);
        const double mvRange3_4(7.0);
        const double miRange(128e-3);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // 12.5mA
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // 12.8mA
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest500[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test500 = BuildDeviceSetupStruct(500, UTL_DeviceSetupTaskAction::PREP, 1, dataTest500, sizeof(dataTest500)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test500, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest510[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2"          , FloatM("0.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2+pin3+pin4", FloatM("50mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin3+pin4"          , FloatM("5V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2"          , VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test510 = BuildDeviceSetupStruct(510, UTL_DeviceSetupTaskAction::PREP, 1, dataTest510, sizeof(dataTest510)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 0.2, 7.0, 10e-3); // preconditioning to 0.2V and iclamp of 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -10e-3, VI.GetClampImin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, connectMode1_2, VI.GetConnectMode(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMax, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, iClampMin, VI.GetClampImin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);
            VI.SetMeasureIRange(pins, miRange);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ApplyAndChangeCurrentNonGang
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(-160e-3);
        const double iForce3_4(-16e-3);
        const double fiRange1_2(256e-3);
        const double fiRange3_4(128e-3);
        const double vClampMax(7.0);  // default to a negative value of of MinAllowedVoltage
        const double vClampMin(-7.0);
        const VI_CONNECT_MODE connectMode1_2(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode3_4(VI_MODE_REMOTE); // changeCurrent does not change the connect mode
        const double miRange1_2(fiRange1_2);
        const double miRange3_4(fiRange3_4);
        const double mvRange(7.0);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // 6.4V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 *  resistorM1Ds[res392Idx]; // 6.3V
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest511[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2",           FloatM("-160mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("-7V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin3+pin4",           FloatM("-16mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin3+pin4",           VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test511 = BuildDeviceSetupStruct(511, UTL_DeviceSetupTaskAction::PREP, 1, dataTest511, sizeof(dataTest511)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeCurrentNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_I, 1e-3, fiRange3_4, 2V); // preconditioning to 1mA and vclamp of 2V
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1e-3, VI.GetForceI(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, connectMode1_2, VI.GetConnectMode(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, connectMode3_4, VI.GetConnectMode(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fiRange1_2, VI.GetForceIRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fiRange3_4, VI.GetForceIRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMax, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, vClampMin, VI.GetClampVmin(pins), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pin1_2, miRange1_2);
            VI.SetMeasureIRange(pin3_4, miRange3_4);
            VI.SetMeasureVRange(pins, mvRange);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeCurrentNonGang: end" << std::endl << std::endl;
    }
#endif
    // ----------------------------
    // SetVoltageAndCurrentNonGang
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double vForce1_2(0.5);
        const double iForce3_4(15e-3);
        const double fvRange1_2(1.8);
        const double fiRange3_4(128e-3);
        const double iClampMax1_2(50e-3);
        const double iClampMin1_2(-50e-3); // default to a negative value of of MaxAllowedCurrent
        const double vClampMax3_4(6.5);
        const double vClampMin3_4(-6.5);   // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double mvRange1_2(fvRange1_2);
        const double miRange3_4(fiRange3_4);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double mvExpect1_2(vForce1_2);
        const double miExpect3_4(iForce3_4);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect1_2 / resistorM1Ds[res40Idx]; // 12.5mA
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // 5.9V
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;

        InputTaskData dataTest512[] = {
            // taskEnum                                  , pins                 , value                         , rtv  , tc
            // ------------------------------------------, ---------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin1+pin2"          , FloatM("0.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2"          , FloatM("0.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin1+pin2"          , FloatM("50mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4"          , FloatM("15mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin3+pin4"          , FloatM("15mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin3+pin4"          , FloatM("6.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4", VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test512 = BuildDeviceSetupStruct(512, UTL_DeviceSetupTaskAction::PREP, 1, dataTest512, sizeof(dataTest512)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 0.2, 1.8, 10e-3); // preconditioning to 0.2V and iclamp of 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -10e-3, VI.GetClampImin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, vForce1_2, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fvRange1_2, VI.GetForceVRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fiRange3_4, VI.GetForceIRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMax1_2, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, iClampMin1_2, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMax3_4, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureIRange(pin3_4, miRange3_4);

            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            if (isSim()) {
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    }

#if ENABLE_CHANGE_VOLTAGE_CURRENT
    // ----------------------------
    // SetVoltageAndCurrentNonGang
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4");

        const double iForce1_2(-160e-3);
        const double vForce3_4(-5.5);
        const double fiRange1_2(256e-3);
        const double fvRange3_4(7.0);
        const double vClampMax1_2(7.0);   // default to a negative value of of MinAllowedVoltage
        const double vClampMin1_2(-7.0);
        const double iClampMax3_4(50e-3); // default to a negative value of of MinAllowedCurrent
        const double iClampMin3_4(-50e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange1_2(fiRange1_2);
        const double mvRange1_2(7.0);
        const double miRange3_4(128e-3);
        const double mvRange3_4(fvRange3_4);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double mvExpect3_4(vForce3_4);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // -6.4V
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect3_4 / resistorM1Ds[res392Idx]; // -14mA
        FloatM1D mvTol1_2(numPins1_2);
        mvTol1_2 = percent * (fabs(miExpect1_2) * resistorM1Ds[res40Idx]);
        FloatM1D miTol3_4(numPins3_4);
        miTol3_4 = percent * (fabs(mvExpect3_4) / resistorM1Ds[res392Idx]);
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;

        InputTaskData dataTest513[] = {
            // taskEnum                                  , pins       , value           , rtv  , tc
            // ------------------------------------------, -----------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin1+pin2", FloatM("-160mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2", FloatM("-7V")   , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin3+pin4", FloatM("-5.5V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin3+pin4", FloatM("-50mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test513 = BuildDeviceSetupStruct(513, UTL_DeviceSetupTaskAction::PREP, 1, dataTest513, sizeof(dataTest513)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(pin1_2, VI_FORCE_I, 2e-3, fiRange1_2, 1.0); // preconditioning to 2mA and vclamp of 1V
            VI.Force(pin3_4, VI_FORCE_V, 0.2, fvRange3_4, 10e-3); // preconditioning to 0.2V and iclamp of 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_I, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_V, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkClose(pin1_2, 2e-3, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, 0.2, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, 1.0, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, -1.0, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, 10e-3, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, -10e-3, VI.GetClampImin(pin3_4), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_I, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_V, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vForce3_4, VI.GetForceV(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, fiRange1_2, VI.GetForceIRange(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, fvRange3_4, VI.GetForceVRange(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMax1_2, VI.GetClampVmax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMax3_4, VI.GetClampImax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iClampMin3_4, VI.GetClampImin(pin3_4), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pin1_2, miRange1_2);
            VI.SetMeasureVRange(pin1_2, mvRange1_2);
            VI.SetMeasureIRange(pin3_4, miRange3_4);
            VI.SetMeasureVRange(pin3_4, mvRange3_4);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, mvTol1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, miTol3_4));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageNonGang: end" << std::endl << std::endl;
    }

    // ----------------------------
    // SetCurrentChangeVoltageAndCurrentNonGang
    // ----------------------------
    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pin5_6("pin5+pin6");
        const PinML pin1_2_3_4("pin1+pin2+pin3+pin4");
        const PinML pins("pin1+pin2+pin3+pin4+pin5+pin6");

        const double iForce1_2(120e-3);
        const double iForce3_4(-15e-3);
        const double vForce5_6(3.4);
        const double fiRange1_2_3_4(128e-3);
        const double fvRange5_6(3.6);
        const double vClampMax1_2_3_4(6.0);
        const double vClampMin1_2(-6.0);
        const double vClampMin3_4(-6.5);
        const double iClampMax5_6(40e-3);
        const double iClampMin5_6(-40e-3);
        const VI_CONNECT_MODE connectMode(VI_MODE_LOCAL);
        const double miRange1_2_3_4(fiRange1_2_3_4);
        const double miRange5_6(1e-3);
        const double mvRange1_2_3_4(7.0);
        const double mvRange5_6(fvRange5_6);
        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins5_6(pin5_6.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid5_6(numPins5_6, UTL_VOID);
        const double miExpect1_2(iForce1_2);
        const double miExpect3_4(iForce3_4);
        const double mvExpect5_6(vForce5_6);
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx]; // 4.8V
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx]; // -5.9V
        FloatM1D miExpect5_6(numPins5_6);
        miExpect5_6 = mvExpect5_6 / resistorM1Ds[res3920Idx]; // 867uA
        FloatM1D mvTol3_4(numPins3_4);
        mvTol3_4 = percent * (fabs(miExpect3_4) * resistorM1Ds[res392Idx]); // -5.9V
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D iMeas5_6;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D vMeas5_6;

        InputTaskData dataTest501[] = {
            // taskEnum                                  , pins                           , value                         , rtv  , tc
            // ------------------------------------------, -------------------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4+pin5+pin6", VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test501 = BuildDeviceSetupStruct(501, UTL_DeviceSetupTaskAction::PREP, 1, dataTest501, sizeof(dataTest501)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test501, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest514[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"          , FloatM("120mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2"          , FloatM("128mA") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2+pin3+pin4", FloatM("6V")    , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin3+pin4"          , FloatM("-6.5V") , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin5+pin6"          , FloatM("40mA")  , false, 1 },
        };
        UTL_DeviceSetupStruct test514 = BuildDeviceSetupStruct(514, UTL_DeviceSetupTaskAction::PREP, 1, dataTest514, sizeof(dataTest514)/sizeof(InputTaskData));

        InputTaskData dataTest515[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin5+pin6"          , FloatM("3.4V")  , false, 1 },
        };
        UTL_DeviceSetupStruct test515 = BuildDeviceSetupStruct(515, UTL_DeviceSetupTaskAction::PREP, 1, dataTest515, sizeof(dataTest515)/sizeof(InputTaskData));

        InputTaskData dataTest516[] = {
            // taskEnum                                  , pins                 , value           , rtv  , tc
            // ------------------------------------------, ---------------------, ----------------, -----, ---
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin3+pin4"          , FloatM("-15mA") , false, 1 },
        };
        UTL_DeviceSetupStruct test516 = BuildDeviceSetupStruct(516, UTL_DeviceSetupTaskAction::PREP, 1, dataTest516, sizeof(dataTest516)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "SetCurrentChangeVoltageAndCurrentNonGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("SetCurrentChangeVoltageAndCurrentNonGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Force(pin1_2, VI_FORCE_V, 1.0, 1.8, 10e-3); // preconditioning to 1V with iclamp of 10mA
            VI.Force(pin3_4, VI_FORCE_I, 2e-3, fiRange1_2_3_4, 1.0); // preconditioning to 2mA with vclmap of 1V
            VI.Force(pin5_6, VI_FORCE_V, 2.0, fvRange5_6, 20e-3); // preconditioning to 2V with iclamp of 20mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pin1_2, VI_FORCE_V, VI.GetForceType(pin1_2)));
            CHECK(UT_DEBUG::checkEqual(pin3_4, VI_FORCE_I, VI.GetForceType(pin3_4)));
            CHECK(UT_DEBUG::checkEqual(pin5_6, VI_FORCE_V, VI.GetForceType(pin5_6)));
            CHECK(UT_DEBUG::checkClose(pin1_2, 1.0, VI.GetForceV(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, 2e-3, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, 2.0, VI.GetForceV(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, 10e-3, VI.GetClampImax(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, -10e-3, VI.GetClampImin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, 1.0, VI.GetClampVmax(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, -1.0, VI.GetClampVmin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, 20e-3, VI.GetClampImax(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, -20e-3, VI.GetClampImin(pin5_6), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin1_2_3_4, VI_FORCE_I, VI.GetForceType(pin1_2_3_4)));
            CHECK(UT_DEBUG::checkEqual(pin5_6, VI_FORCE_V, VI.GetForceType(pin5_6)));
            CHECK(UT_DEBUG::checkEqual(pins, connectMode, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, vForce5_6, VI.GetForceV(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2_3_4, fiRange1_2_3_4, VI.GetForceIRange(pin1_2_3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, fvRange5_6, VI.GetForceVRange(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2_3_4, vClampMax1_2_3_4, VI.GetClampVmax(pin1_2_3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin1_2, vClampMin1_2, VI.GetClampVmin(pin1_2), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin3_4, vClampMin3_4, VI.GetClampVmin(pin3_4), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iClampMax5_6, VI.GetClampImax(pin5_6), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin5_6, iClampMin5_6, VI.GetClampImin(pin5_6), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureIRange(pin1_2_3_4, miRange1_2_3_4);
            VI.SetMeasureIRange(pin5_6, miRange5_6);
            VI.SetMeasureVRange(pin1_2_3_4, mvRange1_2_3_4);
            VI.SetMeasureVRange(pin5_6, mvRange5_6);

            VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
            VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
            VI.MeasureIAverage(pin5_6, iMeas5_6, utlVoid5_6);
            VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
            VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
            VI.MeasureVAverage(pin5_6, vMeas5_6, utlVoid5_6);

            if (isSim()) {
                iMeas1_2 = miExpect1_2;
                iMeas3_4 = miExpect3_4;
                iMeas5_6 = miExpect5_6;
                vMeas1_2 = mvExpect1_2;
                vMeas3_4 = mvExpect3_4;
                vMeas5_6 = mvExpect5_6;
            }

            CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, mvTol3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, mvExpect5_6, vMeas5_6, percent * mvExpect5_6));
            CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
            CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
            CHECK(UT_DEBUG::checkClose(pin5_6, miExpect5_6, iMeas5_6, percent * miExpect5_6));
        }
        if (isDebug)
            std::cout << "SetCurrentChangeVoltageAndCurrentNonGang: end" << std::endl << std::endl;
    }
#endif
    //----------------------------------
    // clean-up
    //---------------------------------

    VI.Force(pinsNonGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pinsNonGang);
    VI.Gate(pinsNonGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(MixVoltageCurrentNonGang)
#endif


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

    const PinML pinsGang("pinsGang");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

#if ENABLE_CHANGE_VOLTAGE_CURRENT
    // ----------------------------
    // ApplyAndChangeVoltageGang
    // ----------------------------
    {
        const PinML pin7_8("pin7+pin8");
        const PinML pin9_10("pin9+pin10");
        const PinML pin11_12("pin11+pin12");
        const PinML pin7_8_9_10("pin7+pin8+pin9+pin10");
        const PinML pins("pin7+pin8+pin9+pin10+pin11+pin12");

        const double vForce7_8_9_10(3.0);
        const double vForce11_12(3.5);
        const double fvRange(3.6);
        const double iClampMax7_8(400e-3);
        const double iClampMin7_8(-400e-3); // default to a negative value of of MaxAllowedCurrent
        const double iClampMax9_10(800e-3);  // default to a negative value of of MinAllowedCurrent
        const double iClampMin9_10(-800e-3);
        const double iClampMax11_12(2.0);
        const double iClampMin11_12(-2.0); // default to a negative value of of MaxAllowedCurrent
        const VI_CONNECT_MODE connectMode7_8_9_10(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode11_12(VI_MODE_REMOTE);
        const double mvRange(fvRange);
        const double miRange7_8(512e-3);
        const double miRange9_10(1.024);
        const double miRange11_12(2.048);
        const int numPins(pins.GetNumPins());
        const int numPins7_8(pin7_8.GetNumPins());
        const int numPins9_10(pin9_10.GetNumPins());
        const int numPins11_12(pin11_12.GetNumPins());
        const int numPins7_8_9_10(pin7_8_9_10.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid7_8(numPins7_8, UTL_VOID);
        FloatM1D utlVoid9_10(numPins9_10, UTL_VOID);
        FloatM1D utlVoid11_12(numPins11_12, UTL_VOID);
        FloatM1D utlVoid7_8_9_10(numPins7_8_9_10, UTL_VOID);
        const double mvExpect7_8_9_10(vForce7_8_9_10);
        const double mvExpect11_12(vForce11_12);
        FloatM1D miExpect7_8(numPins7_8);
        miExpect7_8 = mvExpect7_8_9_10 / resistorM1Ds[res8Idx];  // 375mA
        FloatM1D miExpect9_10(numPins9_10);
        miExpect9_10 = mvExpect7_8_9_10 / resistorM1Ds[res4Idx]; // 750mA
        FloatM1D miExpect11_12(numPins11_12);
        miExpect11_12 = mvExpect11_12 / resistorM1Ds[res2Idx];   // 750mA
        FloatM1D vMeas7_8_9_10;
        FloatM1D vMeas11_12;
        FloatM1D iMeas7_8;
        FloatM1D iMeas9_10;
        FloatM1D iMeas11_12;

        InputTaskData dataTest600[] = {
            // taskEnum                                  , pins                              , value                         , rtv  , tc
            // ------------------------------------------, ----------------------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin7+pin8+pin9+pin10+pin11+pin12", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test600 = BuildDeviceSetupStruct(600, UTL_DeviceSetupTaskAction::PREP, 1, dataTest600, sizeof(dataTest600)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test600, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest610[] = {
            // taskEnum                                  , pins                              , value                         , rtv  , tc
            // ------------------------------------------, ----------------------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "pin7+pin8+pin9+pin10"            , FloatM("3V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin7+pin8"                       , FloatM("400mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "pin9+pin10"                      , FloatM("-800mA")              , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "pin11+pin12"                     , FloatM("2A")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "pin11+pin12"                     , FloatM("3.5V")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin7+pin8+pin9+pin10"            , VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test610 = BuildDeviceSetupStruct(610, UTL_DeviceSetupTaskAction::PREP, 1, dataTest610, sizeof(dataTest610)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeVoltageGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeVoltageGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins, VI_FORCE_V, 0.2, fvRange, 10e-3); // preconditioning to 0.2V and iclamp of 10mA
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 0.2, VI.GetForceV(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 10e-3, VI.GetClampImax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -10e-3, VI.GetClampImin(pins), 1e-9));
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
            CHECK(UT_DEBUG::checkEqual(pin7_8_9_10, connectMode7_8_9_10, VI.GetConnectMode(pin7_8_9_10)));
            CHECK(UT_DEBUG::checkEqual(pin11_12, connectMode11_12, VI.GetConnectMode(pin11_12)));
            CHECK(UT_DEBUG::checkClose(pin7_8_9_10, vForce7_8_9_10, VI.GetForceV(pin7_8_9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, vForce11_12, VI.GetForceV(pin11_12), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, fvRange, VI.GetForceVRange(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin7_8, iClampMax7_8, VI.GetClampImax(pin7_8), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin7_8, iClampMin7_8, VI.GetClampImin(pin7_8), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin9_10, iClampMax9_10, VI.GetClampImax(pin9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin9_10, iClampMin9_10, VI.GetClampImin(pin9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, iClampMax11_12, VI.GetClampImax(pin11_12), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, iClampMin11_12, VI.GetClampImin(pin11_12), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pin7_8, miRange7_8);
            VI.SetMeasureIRange(pin9_10, miRange9_10);
            VI.SetMeasureIRange(pin11_12, miRange11_12);

            VI.MeasureVAverage(pin7_8_9_10, vMeas7_8_9_10, utlVoid7_8_9_10);
            VI.MeasureVAverage(pin11_12, vMeas11_12, utlVoid11_12);
            VI.MeasureIAverage(pin7_8, iMeas7_8, utlVoid7_8);
            VI.MeasureIAverage(pin9_10, iMeas9_10, utlVoid9_10);
            VI.MeasureIAverage(pin11_12, iMeas11_12, utlVoid11_12);
            if (isSim()) {
                vMeas7_8_9_10 = mvExpect7_8_9_10;
                vMeas11_12 = mvExpect11_12;
                iMeas7_8 = miExpect7_8;
                iMeas9_10 = miExpect9_10;
                iMeas11_12 = miExpect11_12;
            }

            CHECK(UT_DEBUG::checkClose(pin7_8_9_10, mvExpect7_8_9_10, vMeas7_8_9_10, percent * mvExpect7_8_9_10));
            CHECK(UT_DEBUG::checkClose(pin11_12, mvExpect11_12, vMeas11_12, percent * mvExpect11_12));
            CHECK(UT_DEBUG::checkClose(pin7_8, miExpect7_8, iMeas7_8, percent * miExpect7_8));
            CHECK(UT_DEBUG::checkClose(pin9_10, miExpect9_10, iMeas9_10, percent * miExpect9_10));
            CHECK(UT_DEBUG::checkClose(pin11_12, miExpect11_12, iMeas11_12, percent * miExpect11_12));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeVoltageGang: end" << std::endl << std::endl;
    }

    // ----------------------------
    // ApplyAndChangeCurrentGang
    // ----------------------------
    {
        const PinML pin7_8("pin7+pin8");
        const PinML pin9_10("pin9+pin10");
        const PinML pin11_12("pin11+pin12");
        const PinML pin7_8_9_10("pin7+pin8+pin9+pin10");
        const PinML pins("pin7+pin8+pin9+pin10+pin11+pin12");

        const double iForce7_8_9_10(375e-3);
        const double iForce11_12(1.75);
        const double fiRange7_8_9_10(512e-3);
        const double fiRange11_12(2.048);
        const double vClampMax7_8(4.0);
        const double vClampMin7_8(-4.0); // default to a negative value of of MaxAllowedVoltage
        const double vClampMax9_10(3.0);  // default to a negative value of of MinAllowedVoltage
        const double vClampMin9_10(-3.0);
        const double vClampMax11_12(5.0);
        const double vClampMin11_12(-5.0); // default to a negative value of of MaxAllowedVoltage
        const VI_CONNECT_MODE connectMode7_8_9_10(VI_MODE_LOCAL);
        const VI_CONNECT_MODE connectMode11_12(VI_MODE_REMOTE);
        const double miRange7_8_9_10(fiRange7_8_9_10);
        const double miRange11_12(fiRange11_12);
        const double mvRange(3.6);
        const int numPins(pins.GetNumPins());
        const int numPins7_8(pin7_8.GetNumPins());
        const int numPins9_10(pin9_10.GetNumPins());
        const int numPins11_12(pin11_12.GetNumPins());
        const int numPins7_8_9_10(pin7_8_9_10.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid7_8(numPins7_8, UTL_VOID);
        FloatM1D utlVoid9_10(numPins9_10, UTL_VOID);
        FloatM1D utlVoid11_12(numPins11_12, UTL_VOID);
        FloatM1D utlVoid7_8_9_10(numPins7_8_9_10, UTL_VOID);
        const double miExpect7_8_9_10(iForce7_8_9_10);
        const double miExpect11_12(iForce11_12);
        FloatM1D mvExpect7_8(numPins7_8);
        mvExpect7_8 = miExpect7_8_9_10 * resistorM1Ds[res8Idx];  // 3V
        FloatM1D mvExpect9_10(numPins9_10);
        mvExpect9_10 = miExpect7_8_9_10 * resistorM1Ds[res4Idx]; // 1.5V
        FloatM1D mvExpect11_12(numPins11_12);
        mvExpect11_12 = miExpect11_12 * resistorM1Ds[res2Idx];   // 3.5V
        FloatM1D iMeas7_8_9_10;
        FloatM1D iMeas11_12;
        FloatM1D vMeas7_8;
        FloatM1D vMeas9_10;
        FloatM1D vMeas11_12;

        InputTaskData dataTest611[] = {
            // taskEnum                                  , pins                  , value                         , rtv  , tc
            // ------------------------------------------, ----------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin7+pin8+pin9+pin10", FloatM("375mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin7+pin8+pin9+pin10", FloatM("512mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin7+pin8"           , FloatM("4V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin9+pin10"          , FloatM("-3V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin11+pin12"         , FloatM("5V")                  , false, 1 },
            { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "pin11+pin12"         , FloatM("1.75A")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin11+pin12"         , VIConnectModeM(VI_MODE_LOCAL) , false, 1 }
        };
        UTL_DeviceSetupStruct test611 = BuildDeviceSetupStruct(611, UTL_DeviceSetupTaskAction::PREP, 1, dataTest611, sizeof(dataTest611)/sizeof(InputTaskData));

        if (isDebug)
            std::cout << "ApplyAndChangeCurrentGang: begin" << std::endl;

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentGang_preCon");
#endif
            VI.Initialize(pins);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Force(pins - PinML("pin11+pin12"), VI_FORCE_I, 1e-3, 8e-3, 2.0); // preconditioning to 1mA and iclamp of 2V
            VI.Force(PinML("pin11+pin12"), VI_FORCE_I, 1e-3, fiRange11_12, 2.0);
            VI.Gate(pins, VI_GATE_ON);
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkClose(pins, 1e-3, VI.GetForceI(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, 2.0, VI.GetClampVmax(pins), 1e-9));
            CHECK(UT_DEBUG::checkClose(pins, -2.0, VI.GetClampVmin(pins), 1e-9));
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentGang_start");
#endif
            {
#if TEST_TIME
                Profiler p("ApplyAndChangeCurrentGang_prev");
#endif
                UTLGenerateViDeviceSetupEvent(pins, test611, UTL_DeviceSetupTaskAction::PREP);
            }
            if (isDebug)
                UTLGenerateViDeviceSetupEvent(pins, test611, UTL_DeviceSetupTaskAction::DUMP);
            for (int j(0); j < maxInnerLoops; ++j) {
#if TEST_TIME
                Profiler p("ApplyAndChangeCurrentGang");
#endif
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeCurrentGang_driver");
#endif
                    UTLGenerateViDeviceSetupEvent(pins, test611, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
#if TEST_TIME
                    Profiler p("ApplyAndChangeCurrentGang_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
#endif
                }
            }
#if ENABLE_DBG
            __TraceMarker("ApplyAndChangeCurrentGang_end");
#endif
            // post-conditioning check
            CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
            CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
            CHECK(UT_DEBUG::checkEqual(pin7_8_9_10, connectMode7_8_9_10, VI.GetConnectMode(pin7_8_9_10)));
            CHECK(UT_DEBUG::checkEqual(pin11_12, connectMode11_12, VI.GetConnectMode(pin11_12)));
            CHECK(UT_DEBUG::checkClose(pin7_8_9_10, iForce7_8_9_10, VI.GetForceI(pin7_8_9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, iForce11_12, VI.GetForceI(pin11_12), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin7_8_9_10, fiRange7_8_9_10, VI.GetForceIRange(pin7_8_9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, fiRange11_12, VI.GetForceIRange(pin11_12), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin7_8, vClampMax7_8, VI.GetClampVmax(pin7_8), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin7_8, vClampMin7_8, VI.GetClampVmin(pin7_8), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin9_10, vClampMax9_10, VI.GetClampVmax(pin9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin9_10, vClampMin9_10, VI.GetClampVmin(pin9_10), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, vClampMax11_12, VI.GetClampVmax(pin11_12), 1e-9));
            CHECK(UT_DEBUG::checkClose(pin11_12, vClampMin11_12, VI.GetClampVmin(pin11_12), 1e-9));

            VI.SetMeasureSamples(pins, _sample);
            VI.SetMeasureVRange(pins, mvRange);
            VI.SetMeasureIRange(pin7_8_9_10, miRange7_8_9_10);
            VI.SetMeasureIRange(pin11_12, miRange11_12);

            VI.MeasureIAverage(pin7_8_9_10, iMeas7_8_9_10, utlVoid7_8_9_10);
            VI.MeasureIAverage(pin11_12, iMeas11_12, utlVoid11_12);
            VI.MeasureVAverage(pin7_8, vMeas7_8, utlVoid7_8);
            VI.MeasureVAverage(pin9_10, vMeas9_10, utlVoid9_10);
            VI.MeasureVAverage(pin11_12, vMeas11_12, utlVoid11_12);
            if (isSim()) {
                iMeas7_8_9_10 = miExpect7_8_9_10;
                iMeas11_12 = miExpect11_12;
                vMeas7_8 = mvExpect7_8;
                vMeas9_10 = mvExpect9_10;
                vMeas11_12 = mvExpect11_12;
            }

            CHECK(UT_DEBUG::checkClose(pin7_8_9_10, miExpect7_8_9_10, iMeas7_8_9_10, percent * miExpect7_8_9_10));
            CHECK(UT_DEBUG::checkClose(pin11_12, miExpect11_12, iMeas11_12, percent * miExpect11_12));
            CHECK(UT_DEBUG::checkClose(pin7_8, mvExpect7_8, vMeas7_8, percent * mvExpect7_8));
            CHECK(UT_DEBUG::checkClose(pin9_10, mvExpect9_10, vMeas9_10, percent * mvExpect9_10));
            CHECK(UT_DEBUG::checkClose(pin11_12, mvExpect11_12, vMeas11_12, percent * mvExpect11_12));
        }
        if (isDebug)
            std::cout << "ApplyAndChangeCurrentGang: end" << std::endl << std::endl;
    }
#endif
    //----------------------------------
    // clean-up
    //---------------------------------

    VI.Force(pinsGang, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pinsGang);
    VI.Gate(pinsGang, VI_GATE_OFF_LOZ);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(MixVoltageCurrentGang)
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

    const PinML pins("pinsAll");
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    {
        const PinML pin1_2("pin1+pin2");
        const PinML pin3_4("pin3+pin4");
        const PinML pin7_8("pin7+pin8");
        const PinML pins("pin1+pin2+pin3+pin4+pin7+pin8");

        double vForce(4.0);
        double fvRange(7.0);
        double mvRange(7.0);
        double miRange(256e-3);
        double miRange1_2(128e-3);
        double miRange3_4(128e-3);
        double miRange7_8(512e-3);

        const int numPins(pins.GetNumPins());
        const int numPins1_2(pin1_2.GetNumPins());
        const int numPins3_4(pin3_4.GetNumPins());
        const int numPins7_8(pin7_8.GetNumPins());
        FloatM1D utlVoid(numPins);
        FloatM1D utlVoid1_2(numPins1_2, UTL_VOID);
        FloatM1D utlVoid3_4(numPins3_4, UTL_VOID);
        FloatM1D utlVoid7_8(numPins7_8, UTL_VOID);
        double mvExpect(vForce);
        FloatM1D miExpect1_2(numPins1_2);
        miExpect1_2 = mvExpect / resistorM1Ds[res40Idx];
        FloatM1D miExpect3_4(numPins3_4);
        miExpect3_4 = mvExpect / resistorM1Ds[res392Idx];
        FloatM1D miExpect7_8(numPins7_8);
        miExpect7_8 = mvExpect / resistorM1Ds[res8Idx];

        FloatM1D vMeas;
        FloatM1D iMeas;
        FloatM1D vMeas1_2;
        FloatM1D vMeas3_4;
        FloatM1D vMeas7_8;
        FloatM1D iMeas1_2;
        FloatM1D iMeas3_4;
        FloatM1D iMeas7_8;

        InputTaskData dataTest710[] = {
            // taskEnum                                  , pins                           , value   , rtv  , tc
            // ------------------------------------------, -------------------------------, --------, -----, ---
            { UTL_DeviceSetupTaskEnum::RemoveSupply      , "pin1+pin2+pin3+pin4+pin7+pin8", UTL_VOID, false, 1 }
        };
        UTL_DeviceSetupStruct test710 = BuildDeviceSetupStruct(710, UTL_DeviceSetupTaskAction::PREP, 1, dataTest710, sizeof(dataTest710)/sizeof(InputTaskData));

        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, 4.0); // preconditioning to 4V
        VI.Gate(pins, VI_GATE_ON);
        VI.SetMeasureSamples(pins, _sample);
        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkClose(pins, 4.0, VI.GetForceV(pins), 1e-9));

        VI.SetMeasureVRange(pins, mvRange);
        VI.SetMeasureIRange(pin1_2, miRange1_2);
        VI.SetMeasureIRange(pin3_4, miRange3_4);
        VI.SetMeasureIRange(pin7_8, miRange7_8);

        VI.MeasureVAverage(pins, vMeas, utlVoid);
        VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
        VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
        VI.MeasureIAverage(pin7_8, iMeas7_8, utlVoid7_8);
        if (isSim()) {
            vMeas = mvExpect;
            iMeas1_2 = miExpect1_2;
            iMeas3_4 = miExpect3_4;
            iMeas7_8 = miExpect7_8;
        }

        CHECK(UT_DEBUG::checkClose(pins, mvExpect, vMeas, percent * mvExpect));
        CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
        CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        CHECK(UT_DEBUG::checkClose(pin7_8, miExpect7_8, iMeas7_8, percent * miExpect7_8));

        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::PREP);
        // remove supply
        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));

        mvRange = 1.8;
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
            // taskEnum                                  , pins                           , value                         , rtv  , tc
            // ------------------------------------------, -------------------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "pin1+pin2+pin3+pin4+pin7+pin8", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test700 = BuildDeviceSetupStruct(700, UTL_DeviceSetupTaskAction::PREP, 1, dataTest700, sizeof(dataTest700)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::PREP);
        if (isDebug)
            UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::DUMP);
        UTLGenerateViDeviceSetupEvent(pins, test700, UTL_DeviceSetupTaskAction::EXECUTE);

        InputTaskData dataTest720[] = {
            // taskEnum                                  , pins                           , value                         , rtv  , tc
            // ------------------------------------------, -------------------------------, ------------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin1+pin2"                    , FloatM("50mA")                , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin3+pin4"                    , FloatM("5.1mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "pin7+pin8"                    , FloatM("250mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pin1+pin2+pin3+pin4+pin7+pin8", FloatM("256mA")               , false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "pin1+pin2+pin3+pin4+pin7+pin8", FloatM("-3V")                 , false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "pin1+pin2+pin3+pin4"          , FloatM("4V")                  , false, 1 },
        };
        UTL_DeviceSetupStruct test720 = BuildDeviceSetupStruct(720, UTL_DeviceSetupTaskAction::PREP, 1, dataTest720, sizeof(dataTest720)/sizeof(InputTaskData));
        UTLGenerateViDeviceSetupEvent(pins, test720, UTL_DeviceSetupTaskAction::PREP);
        // apply current
        UTLGenerateViDeviceSetupEvent(pins, test720, UTL_DeviceSetupTaskAction::EXECUTE);

        double iForce1_2(50e-3);
        double iForce3_4(5.1e-3);
        double iForce7_8(250e-3);
        mvRange = 3.6;
        miExpect1_2 = iForce1_2;
        miExpect3_4 = iForce3_4;
        miExpect7_8 = iForce7_8;
        FloatM1D mvExpect1_2(numPins1_2);
        mvExpect1_2 = miExpect1_2 * resistorM1Ds[res40Idx];
        FloatM1D mvExpect3_4(numPins3_4);
        mvExpect3_4 = miExpect3_4 * resistorM1Ds[res392Idx];
        FloatM1D mvExpect7_8(numPins7_8);
        mvExpect7_8 = miExpect7_8 * resistorM1Ds[res8Idx];

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_ON, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_TO_DUT, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_REMOTE, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_I, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkClose(pin1_2, iForce1_2, VI.GetForceI(pin1_2), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin3_4, iForce3_4, VI.GetForceI(pin3_4), 1e-9));
        CHECK(UT_DEBUG::checkClose(pin7_8, iForce7_8, VI.GetForceI(pin7_8), 1e-9));

        VI.SetMeasureVRange(pins, mvRange);
        VI.SetMeasureIRange(pins, miRange);

        VI.MeasureVAverage(pin1_2, vMeas1_2, utlVoid1_2);
        VI.MeasureVAverage(pin3_4, vMeas3_4, utlVoid3_4);
        VI.MeasureVAverage(pin7_8, vMeas7_8, utlVoid7_8);
        VI.MeasureIAverage(pin1_2, iMeas1_2, utlVoid1_2);
        VI.MeasureIAverage(pin3_4, iMeas3_4, utlVoid3_4);
        VI.MeasureIAverage(pin7_8, iMeas7_8, utlVoid7_8);
        if (isSim()) {
            vMeas1_2 = mvExpect1_2;
            vMeas3_4 = mvExpect3_4;
            vMeas7_8 = mvExpect7_8;
            iMeas1_2 = miExpect1_2;
            iMeas3_4 = miExpect3_4;
            iMeas7_8 = miExpect7_8;
        }

        CHECK(UT_DEBUG::checkClose(pin1_2, mvExpect1_2, vMeas1_2, percent * mvExpect1_2));
        CHECK(UT_DEBUG::checkClose(pin3_4, mvExpect3_4, vMeas3_4, percent * mvExpect3_4));
        CHECK(UT_DEBUG::checkClose(pin7_8, mvExpect7_8, vMeas7_8, percent * mvExpect7_8));
        CHECK(UT_DEBUG::checkClose(pin1_2, miExpect1_2, iMeas1_2, percent * miExpect1_2));
        CHECK(UT_DEBUG::checkClose(pin3_4, miExpect3_4, iMeas3_4, percent * miExpect3_4));
        CHECK(UT_DEBUG::checkClose(pin7_8, miExpect7_8, iMeas7_8, percent * miExpect7_8));

        // remove supply
        UTLGenerateViDeviceSetupEvent(pins, test710, UTL_DeviceSetupTaskAction::EXECUTE);

        CHECK(UT_DEBUG::checkEqual(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_DISCONNECTED, VI.GetConnectPath(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_FORCE_V, VI.GetForceType(pins)));
        CHECK(UT_DEBUG::checkEqual(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins)));
        CHECK(UT_DEBUG::checkClose(pins, DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9));

        mvRange = 1.8;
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
