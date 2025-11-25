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
// The viHDVIDeviceSetupTestTime.una file must be adjusted to match the HdVI board in the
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

using namespace LTXC;

#define ENABLE_APISetVoltage               1   // use for test time comparison against DeviceSetup
#define ENABLE_APISetCurrent               1   // use for test time comparison against Devicesetup
#define ENABLE_DeviceSetVoltage            1   // use for test time comparison against API 
#define ENABLE_DeviceSetCurrent            1   // use for test time comparison against API

#define ENABLE_DBG                   0

const int maxLoops(5);
const int maxInnerLoops(2);

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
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

    //------------------------------------------------------------------------------
#ifdef UNUSED_CODE
    bool isSim()
    {
        static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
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
            //PMan = dvrMgr->GetPropertyManager("hdvi");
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

#if ENABLE_APISetVoltage
TEST(APISetVoltage)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    const PinML pins("pins");
    utl_IPinML iPin(UTL_GetInternalPinML(pins));
    Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotItr(rsrc);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // APISetVoltageFromState1
    // ----------------------------
    double vForce(0.4);
    double vRange(1.8);
    double iClampMax(1e-3);
    double iClampMin(-1e-3); // not used

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState1_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState1: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState1_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState1");
            {
                Profiler p("APISetVoltageFromState1_driver");
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState1_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState1_end");
        std::cout << "APISetVoltageFromState1: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState2
    // ----------------------------
    vForce = 0.5;
    vRange = 3.6;
    iClampMax = 1.3e-3;
    iClampMin = -1.3e-3;
    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState2_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState2: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState2_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState2");
            {
                Profiler p("APISetVoltageFromState2_driver");
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState2_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState2_end");
        std::cout << "APISetVoltageFromState2: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState3a
    // ----------------------------
    vForce = 0.3;
    vRange = 7.0;
    iClampMax = 1.1e-3;
    iClampMin = -1.1e-3;
    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3a_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState3a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3a_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState3a");
            {
                Profiler p("APISetVoltageFromState3a_driver");
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState3a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3a_end");
        std::cout << "APISetVoltageFromState3a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState3b
    // ----------------------------
    vForce = 0.5;
    vRange = 3.6;
    iClampMax = 1.3e-3;
    iClampMin = -1.3e-3;
    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3b_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState3b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3b_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState3b");
            {
                Profiler p("APISetVoltageFromState3b_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState3b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState3b_end");
        std::cout << "APISetVoltageFromState3b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState4
    // ----------------------------
    vForce = 0.15;
    vRange = 3.6;
    iClampMax = DEFAULT_ICLAMP;  // 200mA,  clamp is not set, same as previous value (default from Initialize)
    iClampMin = -DEFAULT_ICLAMP; // -200mA, clamp is not set, same as previous value (default from Initialize)
    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState4_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState4: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState4_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState4");
            {
                Profiler p("APISetVoltageFromState4_driver");
                //VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax);
                VI.ForceV(pins, vForce, vRange); 
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState4_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState4_end");
        std::cout << "APISetVoltageFromState4: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState5
    // ----------------------------
    vForce = 0.25;
    vRange = 1.8;
    iClampMax = 1.5e-3;
    iClampMin = -1.5e-3;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState5_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 0.5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(0.5, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState5: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState5_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState5");
            {
                Profiler p("APISetVoltageFromState5_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_V, vForce, vForce, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState5_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState5_end");
        std::cout << "APISetVoltageFromState5: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState6
    // ----------------------------
    vForce = 0.35;
    vRange = 7.0;
    iClampMax = 1e-3;
    iClampMin = -1e-3;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState6_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 1e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(1e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState6: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState6_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState6");
            {
                Profiler p("APISetVoltageFromState6_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState6_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState6_end");
        std::cout << "APISetVoltageFromState6: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState7a
    // ----------------------------
    vForce = 0.27;
    vRange = 3.6;
    iClampMax = 1.4e-3;
    iClampMin = -1.4e-3;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7a_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        //VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState7a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7a_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState7a");
            {
                Profiler p("APISetVoltageFromState7a_driver");
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
            }
            {
                Profiler p("APISetVoltageFromState7a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7a_end");
        std::cout << "APISetVoltageFromState7a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState7b
    // ----------------------------
    vForce = 0.27;
    vRange = 3.6;
    iClampMax = 1.4e-3;
    iClampMin = -1.4e-3;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7b_preCon");
#endif
        VI.Initialize(pins);
        //VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState7b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7b_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState7b");
            {
                Profiler p("APISetVoltageFromState7b_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax, iClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetVoltageFromState7b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7b_end");
        std::cout << "APISetVoltageFromState7b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState8
    // ----------------------------
    vForce = 0.37;
    vRange = 1.8;
    iClampMax = 1.4e-3;  // will set iClampMax in preconditioning
    iClampMin = -1.4e-3; // will set iClampMin in preconditioning

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState8_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetClampsI(pins, iClampMax, iClampMin);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetVoltageFromState8: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState8_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetVoltageFromState8");
            {
                Profiler p("APISetVoltageFromState8_driver");
                VI.Force(pins, VI_FORCE_V, vForce, vRange, iClampMax);
            }
            {
                Profiler p("APISetVoltageFromState8_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetVoltageFromState8_end");
        std::cout << "APISetVoltageFromState8: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // APISetVoltageFromState7c
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin1_2("pin1+pin2");

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7c_preCon");
#endif
            VI.Initialize(pin1_2);
            VI.Connect(pin1_2, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pin1_2, VI_GATE_ON);
            VI.ForceV(pin1_2, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2), 1e-9);
            VI.SetClampsI(pin1_2, 1.8e-3, -1.6e-3);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "APISetVoltageFromState7c: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7c_start");
#endif
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("APISetVoltageFromState7c");
                {
                    Profiler p("APISetVoltageFromState7c_driver");
                    VI.Force(pin1_2, VI_FORCE_V, 1.0, 3.6, 1.0e-3, -1.2e-3);
                    TIME.WaitForAllDelays(); // flush the delay to settly the first force before continue to the second force
                    VI.Force(pin1, VI_FORCE_V, 2.0, 3.6, 1.0e-3, -1.2e-3);
                }
                {
                    Profiler p("APISetVoltageFromState7c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7c_end");
            std::cout << "APISetVoltageFromState7c: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2));
            CHECK_CLOSE(2.0, VI.GetForceV(pin1), 1e-9);
            CHECK_CLOSE(1.0, VI.GetForceV(pin2), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2), 1e-9);
            CHECK_CLOSE(1.0e-3, VI.GetClampImax(pin1_2), 1e-9);
            CHECK_CLOSE(-1.2e-3, VI.GetClampImin(pin1_2), 1e-9);
        }
    }

    // ----------------------------
    // APISetVoltageFromState7d
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_3("pin1+pin3");
        const PinML pin1_2_3("pin1+pin2+pin3");

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7d_preCon");
#endif
            VI.Initialize(pin1_2_3);
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            VI.SetClampsI(pin1_2_3, 1.8e-3, -1.6e-3);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "APISetVoltageFromState7d: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7d_start");
#endif
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("APISetVoltageFromState7d");
                {
                    Profiler p("APISetVoltageFromState7d_driver");
                    VI.Force(pin1_2, VI_FORCE_V, 1.0, 3.6, 1.4e-3, -1.4e-3);
                    TIME.WaitForAllDelays(); // flush the delay to settly the first force before continue to the second force
                    VI.Force(pin1_3, VI_FORCE_V, 2.0, 7.0, 1.4e-3, -1.4e-3);
                }
                {
                    Profiler p("APISetVoltageFromState7d_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7d_end");
            std::cout << "APISetVoltageFromState7d: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(2.0, VI.GetForceV(pin1), 1e-9);
            CHECK_CLOSE(1.0, VI.GetForceV(pin2), 1e-9);
            CHECK_CLOSE(2.0, VI.GetForceV(pin3), 1e-9);
            CHECK_CLOSE(7.0, VI.GetForceVRange(pin1), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin2), 1e-9);
            CHECK_CLOSE(7.0, VI.GetForceVRange(pin3), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin1_2_3), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin1_2_3), 1e-9);
        }
    }

    // ----------------------------
    // APISetVoltageFromState7e
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_3("pin1+pin3");
        const PinML pin1_2_3("pin1+pin2+pin3");

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7e_preCon");
#endif
            VI.Initialize(pin1_2_3);
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            VI.SetClampsI(pin1_2_3, 1.8e-3, -1.6e-3);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "APISetVoltageFromState7e: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7e_start");
#endif
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("APISetVoltageFromState7e");
                {
                    Profiler p("APISetVoltageFromState7e_driver");
                    VI.Force(pin1_2_3, VI_FORCE_V, 1.0, 3.6, 1.4e-3, -1.4e-3);
                }
                {
                    Profiler p("APISetVoltageFromState7e_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7e_end");
            std::cout << "APISetVoltageFromState7e: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(1.0, VI.GetForceV(pin1_2_3), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2_3), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin1_2_3), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin1_2_3), 1e-9);
        }
    }

    // ----------------------------
    // APISetVoltageFromState7f
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_2_3("pin1+pin2+pin3");

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7f_preCon");
#endif
            VI.Initialize(pin1_2_3);
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            VI.SetClampsI(pin1_2_3, 1.8e-3, -1.6e-3);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "APISetVoltageFromState7f: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7f_start");
#endif
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("APISetVoltageFromState7f");
                {
                    Profiler p("APISetVoltageFromState7f_driver");
                    VI.Force(pin1_2, VI_FORCE_V, 1.0, 3.6, 1.4e-3, -1.4e-3);
                    VI.Force(pin3, VI_FORCE_V, 2.0, 3.6, 1.4e-3, -1.4e-3);
                }
                {
                    Profiler p("APISetVoltageFromState7f_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("APISetVoltageFromState7f_end");
            std::cout << "APISetVoltageFromState7f: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(1.0, VI.GetForceV(pin1_2), 1e-9);
            CHECK_CLOSE(2.0, VI.GetForceV(pin3), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2_3), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin1_2_3), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin1_2_3), 1e-9);
        }
    }

    //----------------------------------
    // clean-up
    //----------------------------------

    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
#endif

#if ENABLE_APISetCurrent
TEST(APISetCurrent)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    const PinML pins("pins");
    utl_IPinML iPin(UTL_GetInternalPinML(pins));
    Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotItr(rsrc);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // APISetCurrentFromState1
    // ----------------------------

    double iForce(1e-5);
    double iRange(8e-3);
    double vClampMax(1.0);
    double vClampMin(-1.0);

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState1_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState1: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState1_start");
#endif
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState1");
            {
                Profiler p("APISetCurrentFromState1_driver");
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax/*, vClampMin*/);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState1_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState1_end");
        std::cout << "APISetCurrentFromState1: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState2
    // ----------------------------

    iForce = 1.2e-3;
    iRange = 128e-3;
    vClampMax = 1.1;
    vClampMin = -1.1;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState2_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState2: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState2_start");
#endif
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState2");
            {
                Profiler p("APISetCurrentFromState2_driver");
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState2_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState2_end");
        std::cout << "APISetCurrentFromState2: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState3
    // ----------------------------

    iForce = 1.2e-3;
    iRange = 256e-3;
    vClampMax = DEFAULT_VCLAMP;  // 7V
    vClampMin = -DEFAULT_VCLAMP; // -7V

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState3_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState3: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState3_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState3");
            {
                Profiler p("APISetCurrentFromState3_driver");
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState3_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState3_end");
        std::cout << "APISetCurrentFromState3: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState4
    // ----------------------------

    iForce = 1.4e-3;
    iRange = 128e-3;
    vClampMax = 2.0;
    vClampMin = -1.2;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState4_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState4: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState4_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState4");
            {
                Profiler p("APISetCurrentFromState4_driver");
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState4_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState4_end");
        std::cout << "APISetCurrentFromState4: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState5
    // ----------------------------

    iForce = 1.1e-3;
    iRange = 8e-3; // use iForce for iRange but it will be promoted to 8mA
    vClampMax = 1.2;
    vClampMin = -0.9;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState5_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 0.5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(0.5, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState5: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState5_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState5");
            {
                Profiler p("APISetCurrentFromState5_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_I, iForce, iForce, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState5_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState5_end");
        std::cout << "APISetCurrentFromState5: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState6
    // ----------------------------

    iForce = 1.7e-3;
    iRange = 128e-3;
    vClampMax = 2.1;
    vClampMin = -3.1;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState6_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 1e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(1e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState6: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState6_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState6");
            {
                Profiler p("APISetCurrentFromState6_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                 Profiler p("APISetCurrentFromState6_queue");
                 TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState6_end");
        std::cout << "APISetCurrentFromState6: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState7
    // ----------------------------

    iForce = 1.9e-3;
    iRange = 256e-3;
    vClampMax = 1.8;
    vClampMin = -1.0;

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState7_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState7: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState7_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState7");
            {
                Profiler p("APISetCurrentFromState7_driver");
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
            }
            {
                Profiler p("APISetCurrentFromState7_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState7_end");
        std::cout << "APISetCurrentFromState7: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState8a
    // ----------------------------

    iForce = 1.4e-3;
    iRange = 8e-3; // iRange is set to iForce and promoted to 8mA
    vClampMax = DEFAULT_VCLAMP;  // 7V
    vClampMin = -DEFAULT_VCLAMP; // -7V

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8a_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState8a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8a_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState8a");
            {
                Profiler p("APISetCurrentFromState8a_driver");
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax);
            }
            {
                Profiler p("APISetCurrentFromState8a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8a_end");
        std::cout << "APISetCurrentFromState8a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // APISetCurrentFromState8b
    // ----------------------------

    iForce = 1.4e-3;
    iRange = 8e-3; // iRange is set to iForce and promoted to 8mA
    vClampMax = DEFAULT_VCLAMP;  // 7V
    vClampMin = -DEFAULT_VCLAMP; // -7V

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8b_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "APISetCurrentFromState8b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8b_start");
#endif
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("APISetCurrentFromState8b");
            {
                Profiler p("APISetCurrentFromState8b_driver");
                VI.Gate(pins, VI_GATE_OFF_LOZ);
                TIME.WaitForAllDelays(); // make sure the Force 0V in gate off is settle before connect
                VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.Force(pins, VI_FORCE_I, iForce, iRange, vClampMax, vClampMin);
                VI.Gate(pins, VI_GATE_ON);
            }
            {
                Profiler p("APISetCurrentFromState8b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("APISetCurrentFromState8b_end");
        std::cout << "APISetCurrentFromState8b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    //----------------------------------
    // clean-up
    //----------------------------------

    VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
#endif

#if ENABLE_DeviceSetVoltage
TEST(DeviceSetVoltage)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    const PinML pins("pins");
    utl_IPinML iPin(UTL_GetInternalPinML(pins));
    Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotItr(rsrc);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // DeviceSetVoltageFromState1
    // ----------------------------
    double vForce(0.4);
    double vRange(1.8);
    double iClampMax(1e-3);
    double iClampMin(-1e-3); // not used

    InputTaskData dataTest01[] = {
        // task (enum)                               pins,   value,                         rtv,   tc
        // ----------------------------------------, ------, -----------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_LOCAL), false, 1 }

    };
    UTL_DeviceSetupStruct test01 = BuildDeviceSetupStruct(1, UTL_DeviceSetupTaskAction::PREP, 1, dataTest01, sizeof(dataTest01)/sizeof(InputTaskData));
    UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pins, test01, UTL_DeviceSetupTaskAction::EXECUTE);

    InputTaskData dataTest1[] = {
        // task (enum)                               pins,   value,          rtv,   tc
        // ----------------------------------------, ------, --------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.4V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("1.8V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1mA"),  false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1mA"), false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(10, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState1_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState1: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState1_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState1_prev");
            UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState1");
            {
                Profiler p("DeviceSetVoltageFromState1_driver");
                UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState1_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState1_end");
        std::cout << "DeviceSetVoltageFromState1: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState2
    // ----------------------------
    vForce = 0.5;
    vRange = 3.6;
    iClampMax = 1.3e-3;
    iClampMin = -1.3e-3;
    InputTaskData dataTest2[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.5V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.3mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.3mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(20, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState2_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState2: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState2_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState2_prev");
            UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState2");
            {
                Profiler p("DeviceSetVoltageFromState2_driver");
                UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState2_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState2_end");
        std::cout << "DeviceSetVoltageFromState2: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    InputTaskData dataTest02[] = {
        // task (enum)                               pins,   value,                         rtv,   tc
        // ----------------------------------------, ------, -----------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_LOCAL), false, 1 }
    };
    UTL_DeviceSetupStruct test02 = BuildDeviceSetupStruct(2, UTL_DeviceSetupTaskAction::PREP, 1, dataTest02, sizeof(dataTest02)/sizeof(InputTaskData));
    UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pins, test02, UTL_DeviceSetupTaskAction::EXECUTE);

    // ----------------------------
    // DeviceSetVoltageFromState3a
    // ----------------------------
    vForce = 0.3;
    vRange = 7.0;
    iClampMax = 1.1e-3;
    iClampMin = -1.1e-3;
    InputTaskData dataTest3a[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.3V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("7.0V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.1mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.1mA"), false, 1 },
    };
    UTL_DeviceSetupStruct test3a = BuildDeviceSetupStruct(30, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3a, sizeof(dataTest3a)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3a_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState3a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3a_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState3a_prev");
            UTLGenerateViDeviceSetupEvent(pins, test3a, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test3a, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState3a");
            {
                Profiler p("DeviceSetVoltageFromState3a_driver");
                UTLGenerateViDeviceSetupEvent(pins, test3a, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState3a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
           }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3a_end");
        std::cout << "DeviceSetVoltageFromState3a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState3b
    // ----------------------------
    vForce = 0.5;
    vRange = 3.6;
    iClampMax = 1.3e-3;
    iClampMin = -1.3e-3;
    InputTaskData dataTest3b[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.5V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.3mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.3mA"), false, 1 },
    };
    UTL_DeviceSetupStruct test3b = BuildDeviceSetupStruct(31, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3b, sizeof(dataTest3b)/sizeof(InputTaskData));
 
    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3b_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState3b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3b_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState3b_prev");
            UTLGenerateViDeviceSetupEvent(pins, test3b, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test3b, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState3b");
            {
                Profiler p("DeviceSetVoltageFromState3b_driver");
                UTLGenerateViDeviceSetupEvent(pins, test3b, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState3b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState3b_end");
        std::cout << "DeviceSetVoltageFromState3b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState4
    // ----------------------------
    vForce = 0.15;
    vRange = 3.6;
    iClampMax = 1.3e-3;  // 1.3mA was set by previous test
    iClampMin = -1.3e-3; // -1.3mA was set by previous test
    InputTaskData dataTest4[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.15V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.3mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.3mA"), false, 1 }
    };
    UTL_DeviceSetupStruct test4 = BuildDeviceSetupStruct(40, UTL_DeviceSetupTaskAction::PREP, 1, dataTest4, sizeof(dataTest4)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState4_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState4: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState4_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState4_prev");
            UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState4");
            {
                Profiler p("DeviceSetVoltageFromState4_driver");
                UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState4_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState4_end");
        std::cout << "DeviceSetVoltageFromState4: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState5
    // ----------------------------
    vForce = 0.25;
    vRange = 1.8;
    iClampMax = 1.5e-3;
    iClampMin = -1.5e-3;
    InputTaskData dataTest5[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.25V"),  false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("1.8V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.5mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.5mA"), false, 1 },
    };
    UTL_DeviceSetupStruct test5 = BuildDeviceSetupStruct(50, UTL_DeviceSetupTaskAction::PREP, 1, dataTest5, sizeof(dataTest5)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState5_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 0.5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(0.5, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState5: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState5_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState5_prev");
            UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState5");
            {
                Profiler p("DeviceSetVoltageFromState5_driver");
                UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState5_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState5_end");
        std::cout << "DeviceSetVoltageFromState5: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState6
    // ----------------------------
    vForce = 0.35;
    vRange = 7.0;
    iClampMax = 1e-3;
    iClampMin = -1e-3;
    InputTaskData dataTest6[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.35V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("7.0V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1mA"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
    };
    UTL_DeviceSetupStruct test6 = BuildDeviceSetupStruct(60, UTL_DeviceSetupTaskAction::PREP, 1, dataTest6, sizeof(dataTest6)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState6_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 1e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(1e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState6: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState6_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState6_prev");
            UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::DUMP);
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState6");
            {
                Profiler p("DeviceSetVoltageFromState6_driver");
                UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState6_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState6_end");
        std::cout << "DeviceSetVoltageFromState6: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState7a
    // ----------------------------
    vForce = 0.27;
    vRange = 3.6;
    iClampMax = 1.4e-3;
    iClampMin = -1.4e-3;
    InputTaskData dataTest7a[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.27V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.4mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.4mA"), false, 1 }
    };
    UTL_DeviceSetupStruct test7a = BuildDeviceSetupStruct(70, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7a, sizeof(dataTest7a)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7a_preCon");
#endif
        VI.Initialize(pins);
        // TODO
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        //VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState7a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7a_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState7a_prev");
            UTLGenerateViDeviceSetupEvent(pins, test7a, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test7a, UTL_DeviceSetupTaskAction::DUMP);
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState7a");
            {
                Profiler p("DeviceSetVoltageFromState7a_driver");
                UTLGenerateViDeviceSetupEvent(pins, test7a, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState7a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7a_end");
        std::cout << "DeviceSetVoltageFromState7a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState7b
    // ----------------------------
    vForce = 0.35;
    vRange = 3.6;
    iClampMax = 1.4e-3;
    iClampMin = -1.4e-3;
    InputTaskData dataTest7b[] = {
        // task (enum)                               pins,   value,            rtv,   tc
        // ----------------------------------------, ------, ----------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.35V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.4mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.4mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
    };
    UTL_DeviceSetupStruct test7b = BuildDeviceSetupStruct(71, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7b, sizeof(dataTest7b)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7b_preCon");
#endif
        VI.Initialize(pins);
        // TODO
        //VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState7b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7b_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState7b_prev");
            UTLGenerateViDeviceSetupEvent(pins, test7b, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test7b, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState7b");
            {
                Profiler p("DeviceSetVoltageFromState7b_driver");
                UTLGenerateViDeviceSetupEvent(pins, test7b, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState7b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7b_end");
        std::cout << "DeviceSetVoltageFromState7b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState8
    // ----------------------------
    vForce = 0.37;
    vRange = 1.8;
    iClampMax = 1.4e-3;
    iClampMin = -1.4e-3;
    InputTaskData dataTest8[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetVoltage,         "pins", FloatM("0.37V"),  false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pins", FloatM("3.6V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pins", FloatM("1.4mA"),    false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pins", FloatM("-1.4mA"),   false, 1 }
    };
    UTL_DeviceSetupStruct test8 = BuildDeviceSetupStruct(80, UTL_DeviceSetupTaskAction::PREP, 1, dataTest8, sizeof(dataTest8)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState8_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.SetClampsI(pins, iClampMax, iClampMin);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetVoltageFromState8: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState8_start");
#endif
        {
            Profiler p("DeviceSetVoltageFromState8_prev");
            UTLGenerateViDeviceSetupEvent(pins, test8, UTL_DeviceSetupTaskAction::PREP);
        }
        //UTLGenerateViDeviceSetupEvent(pins, test8, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetVoltageFromState8");
            {
                Profiler p("DeviceSetVoltageFromState8_driver");
                UTLGenerateViDeviceSetupEvent(pins, test8, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetVoltageFromState8_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState8_end");
        std::cout << "DeviceSetVoltageFromState8: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(vForce, VI.GetForceV(pins), 1e-9);
        CHECK_CLOSE(vRange, VI.GetForceVRange(pins), 1e-9);
        CHECK_CLOSE(iClampMax, VI.GetClampImax(pins), 1e-9);
        CHECK_CLOSE(iClampMin, VI.GetClampImin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetVoltageFromState7c
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin1_2("pin1+pin2");

        InputTaskData dataTest7c[] = {
            // task (enum)                               pins,        value,            rtv,   tc
            // ----------------------------------------, ------,      ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin2", FloatM("1.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM("3.6V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin2", FloatM("1.0mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin2", FloatM("-1.2mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1",      FloatM("2.0V"),   false, 1 }
        };
        UTL_DeviceSetupStruct test7c = BuildDeviceSetupStruct(73, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7c, sizeof(dataTest7c)/sizeof(InputTaskData));

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7c_preCon");
#endif
            VI.Initialize(pin1_2);
            // TODO
            VI.Connect(pin1_2, VI_TO_DUT, VI_MODE_REMOTE);
            //VI.Connect(pin1_2, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(pin1_2, VI_GATE_ON);
            VI.ForceV(pin1_2, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2));
            //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1_2));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2), 1e-9);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "DeviceSetVoltageFromState7c: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7c_start");
#endif
            {
                Profiler p("DeviceSetVoltageFromState7c_prev");
                UTLGenerateViDeviceSetupEvent(pin1_2, test7c, UTL_DeviceSetupTaskAction::PREP);
            }
            //UTLGenerateViDeviceSetupEvent(pin1_2, test7c, UTL_DeviceSetupTaskAction::DUMP);
            TIME.WaitForAllDelays(); // flush the system queue delay
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("DeviceSetVoltageFromState7c");
                {
                    Profiler p("DeviceSetVoltageFromState7c_driver");
                    UTLGenerateViDeviceSetupEvent(pin1_2, test7c, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
                    Profiler p("DeviceSetVoltageFromState7c_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7c_end");
            std::cout << "DeviceSetVoltageFromState7c: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2));
            CHECK_CLOSE(2.0, VI.GetForceV(pin1), 1e-9);
            CHECK_CLOSE(1.0, VI.GetForceV(pin2), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2), 1e-9);
            CHECK_CLOSE(1.0e-3, VI.GetClampImax(pin1_2), 1e-9);
            CHECK_CLOSE(-1.2e-3, VI.GetClampImin(pin1_2), 1e-9);
        }
    }

    // ----------------------------
    // DeviceSetVoltageFromState7d
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2_3("pin1+pin2+pin3");

        InputTaskData dataTest7d[] = {
            // task (enum)                               pins,             value,            rtv,   tc
            // ----------------------------------------, ------,           ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin2",      FloatM("1.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2",      FloatM("3.6V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin2+pin3", FloatM("1.4mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin2+pin3", FloatM("-1.4mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin3",      FloatM("2.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin3",      FloatM("7V"),     false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin3",      FloatM("1.6mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin3",      FloatM("-1.6mA"), false, 1 },
        };
        UTL_DeviceSetupStruct test7d = BuildDeviceSetupStruct(75, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7d, sizeof(dataTest7d)/sizeof(InputTaskData));

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7d_preCon");
#endif
            VI.Initialize(pin1_2_3);
            // TODO
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            //VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "DeviceSetVoltageFromState7d: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7d_start");
#endif
            {
                Profiler p("DeviceSetVoltageFromState7d_prev");
                UTLGenerateViDeviceSetupEvent(pin1_2_3, test7d, UTL_DeviceSetupTaskAction::PREP);
            }
            //UTLGenerateViDeviceSetupEvent(pin1_2_3, test7d, UTL_DeviceSetupTaskAction::DUMP);
            TIME.WaitForAllDelays(); // flush the system queue delay
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("DeviceSetVoltageFromState7d");
                {
                    Profiler p("DeviceSetVoltageFromState7d_driver");
                    UTLGenerateViDeviceSetupEvent(pin1_2_3, test7d, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
                    Profiler p("DeviceSetVoltageFromState7d_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7d_end");
            std::cout << "DeviceSetVoltageFromState7d: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(2.0, VI.GetForceV(pin1), 1e-9);
            CHECK_CLOSE(1.0, VI.GetForceV(pin2), 1e-9);
            CHECK_CLOSE(2.0, VI.GetForceV(pin3), 1e-9);
            CHECK_CLOSE(7.0, VI.GetForceVRange(pin1), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin2), 1e-9);
            CHECK_CLOSE(7.0, VI.GetForceVRange(pin3), 1e-9);
            CHECK_CLOSE(1.6e-3, VI.GetClampImax(pin1), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin2), 1e-9);
            CHECK_CLOSE(1.6e-3, VI.GetClampImax(pin3), 1e-9);
            CHECK_CLOSE(-1.6e-3, VI.GetClampImin(pin1), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin2), 1e-9);
            CHECK_CLOSE(-1.6e-3, VI.GetClampImin(pin3), 1e-9);
        }
    }

    // ----------------------------
    // DeviceSetVoltageFromState7e
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2_3("pin1+pin2+pin3");

        InputTaskData dataTest7e[] = {
            // task (enum)                               pins,             value,            rtv,   tc
            // ----------------------------------------, ------,           ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin2+pin3", FloatM("1.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2+pin3", FloatM("3.6V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin2+pin3", FloatM("1.4mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin2+pin3", FloatM("-1.4mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pin1+pin2+pin3", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test7e = BuildDeviceSetupStruct(76, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7e, sizeof(dataTest7e)/sizeof(InputTaskData));

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7e_preCon");
#endif
            VI.Initialize(pin1_2_3);
            // TODO
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            //VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "DeviceSetVoltageFromState7e: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7e_start");
#endif
            {
                Profiler p("DeviceSetVoltageFromState7e_prev");
                UTLGenerateViDeviceSetupEvent(pin1_2_3, test7e, UTL_DeviceSetupTaskAction::PREP);
            }
            //UTLGenerateViDeviceSetupEvent(pin1_2_3, test7e, UTL_DeviceSetupTaskAction::DUMP);
            TIME.WaitForAllDelays(); // flush the system queue delay
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("DeviceSetVoltageFromState7e");
                {
                    Profiler p("DeviceSetVoltageFromState7e_driver");
                    UTLGenerateViDeviceSetupEvent(pin1_2_3, test7e, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
                    Profiler p("DeviceSetVoltageFromState7e_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7e_end");
            std::cout << "DeviceSetVoltageFromState7e: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(1.0, VI.GetForceV(pin1_2_3), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2_3), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin1_2_3), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin1_2_3), 1e-9);
        }
    }

    // ----------------------------
    // DeviceSetVoltageFromState7f
    // ----------------------------
    {
        const PinML pin1("pin1");
        const PinML pin2("pin2");
        const PinML pin3("pin3");
        const PinML pin1_2("pin1+pin2");
        const PinML pin1_2_3("pin1+pin2+pin3");

        InputTaskData dataTest7f[] = {
            // task (enum)                               pins,             value,            rtv,   tc
            // ----------------------------------------, ------,           ----------------, -----, --
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin1+pin2", FloatM("1.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin1+pin2", FloatM("3.6V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin1+pin2", FloatM("1.4mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin1+pin2", FloatM("-1.4mA"), false, 1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage,         "pin3",      FloatM("2.0V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "pin3",      FloatM("3.6V"),   false, 1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent,  "pin3",      FloatM("1.4mA"),  false, 1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent,  "pin3",      FloatM("-1.4mA"), false, 1 },

            { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pin1+pin2+pin3", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
        };
        UTL_DeviceSetupStruct test7f = BuildDeviceSetupStruct(77, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7f, sizeof(dataTest7f)/sizeof(InputTaskData));

        for (int i(0); i < maxLoops; ++i) {
            // pre-conditioning setup
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7f_preCon");
#endif
            VI.Initialize(pin1_2_3);
            // TODO
            VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_REMOTE);
            //VI.Connect(pin1_2_3, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(pin1_2_3, VI_GATE_ON);
            VI.ForceV(pin1_2_3, DEFAULT_VOLTAGE);
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            //CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pin1_2_3), 1e-9);
            TIME.WaitForAllDelays(); // flush the system queue delay
            // start state transitioning
#if ENABLE_DBG
            std::cout << "DeviceSetVoltageFromState7f: begin" << std::endl;
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7f_start");
#endif
            {
                Profiler p("DeviceSetVoltageFromState7f_prev");
                UTLGenerateViDeviceSetupEvent(pin1_2_3, test7f, UTL_DeviceSetupTaskAction::PREP);
            }
            //UTLGenerateViDeviceSetupEvent(pin1_2_3, test7f, UTL_DeviceSetupTaskAction::DUMP);
            TIME.WaitForAllDelays(); // flush the system queue delay
            for (int j(0); j < maxInnerLoops; ++j) {
                Profiler p("DeviceSetVoltageFromState7f");
                {
                    Profiler p("DeviceSetVoltageFromState7f_driver");
                    UTLGenerateViDeviceSetupEvent(pin1_2_3, test7f, UTL_DeviceSetupTaskAction::EXECUTE);
                }
                {
                    Profiler p("DeviceSetVoltageFromState7f_queue");
                    TIME.WaitForAllDelays(); // flush the system queue delay
                }
            }
#if ENABLE_DBG
            slotItr.getRegisterBus().tracerMark("DeviceSetVoltageFromState7f_end");
            std::cout << "DeviceSetVoltageFromState7f: end" << std::endl << std::endl;
#endif
            // post-conditioning check
            CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pin1_2_3));
            CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_2_3));
            CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pin1_2_3));
            CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pin1_2_3));
            CHECK_CLOSE(1.0, VI.GetForceV(pin1_2), 1e-9);
            CHECK_CLOSE(2.0, VI.GetForceV(pin3), 1e-9);
            CHECK_CLOSE(3.6, VI.GetForceVRange(pin1_2_3), 1e-9);
            CHECK_CLOSE(1.4e-3, VI.GetClampImax(pin1_2_3), 1e-9);
            CHECK_CLOSE(-1.4e-3, VI.GetClampImin(pin1_2_3), 1e-9);
        }
    }


    //----------------------------------
    // clean-up
    //----------------------------------

    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
#endif

#if ENABLE_DeviceSetCurrent
TEST(DeviceSetCurrent)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    const PinML pins("pins");
    utl_IPinML iPin(UTL_GetInternalPinML(pins));
    Core::Resource rsrc(iPin.GetFilteredTesterBusResource());
    Core::SlotRsrcIter slotItr(rsrc);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    // ----------------------------
    // DeviceSetCurrentFromState1
    // ----------------------------

    double iForce(1e-5);
    double iRange(8e-3);
    double vClampMax(1.0);
    double vClampMin(-1.0);

    InputTaskData dataTest05[] = {
        // task (enum)                               pins,   value,                         rtv,   tc
        // ----------------------------------------, ------, -----------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_LOCAL), false, 1 }

    };
    UTL_DeviceSetupStruct test05 = BuildDeviceSetupStruct(100, UTL_DeviceSetupTaskAction::PREP, 1, dataTest05, sizeof(dataTest05)/sizeof(InputTaskData));
    UTLGenerateViDeviceSetupEvent(pins, test05, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pins, test05, UTL_DeviceSetupTaskAction::EXECUTE);

    InputTaskData dataTest1[] = {
        // task (enum)                               pins,   value,          rtv,   tc
        // ----------------------------------------, ------, -------------,  -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,        "pins", FloatM("10uA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("8mA"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1V"),   false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1V"),  false, 1 }
    };
    UTL_DeviceSetupStruct test1 = BuildDeviceSetupStruct(110, UTL_DeviceSetupTaskAction::PREP, 1, dataTest1, sizeof(dataTest1)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState1_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState1: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState1_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::DUMP);
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState1");
            {
                Profiler p("DeviceSetCurrentFromState1_driver");
                UTLGenerateViDeviceSetupEvent(pins, test1, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState1_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState1_end");
        std::cout << "DeviceSetCurrentFromState1: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState2
    // ----------------------------

    iForce = 1.2e-3;
    iRange = 128e-3;
    vClampMax = 1.1;
    vClampMin = -1.1;
    InputTaskData dataTest2[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.2mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("128mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.1V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1.1V"), false, 1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
    };
    UTL_DeviceSetupStruct test2 = BuildDeviceSetupStruct(120, UTL_DeviceSetupTaskAction::PREP, 1, dataTest2, sizeof(dataTest2)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState2_preCon");
#endif
        VI.Initialize(pins);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState2: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState2_state");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::DUMP);
        TIME.WaitForAllDelays(); // flush the system queue delay
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState2");
            {
                Profiler p("DeviceSetCurrentFromState2_driver");
                UTLGenerateViDeviceSetupEvent(pins, test2, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState2_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState2_end");
        std::cout << "DeviceSetCurrentFromState2: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    InputTaskData dataTest06[] = {
        // task (enum)                               pins,   value,                         rtv,   tc
        // ----------------------------------------, ------, -----------------------------, -----, --
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_LOCAL), false, 1 }
    };
    UTL_DeviceSetupStruct test06 = BuildDeviceSetupStruct(101, UTL_DeviceSetupTaskAction::PREP, 1, dataTest06, sizeof(dataTest06)/sizeof(InputTaskData));
    UTLGenerateViDeviceSetupEvent(pins, test06, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(pins, test06, UTL_DeviceSetupTaskAction::EXECUTE);

    // ----------------------------
    // DeviceSetCurrentFromState3
    // ----------------------------

    iForce = 1.2e-3;
    iRange = 256e-3;
    vClampMax = 1.1; // 1.1V was previously set
    vClampMin = -1.1; // -1.1V was prevously set
    InputTaskData dataTest3[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.2mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("256mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.1V"),  false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1.1V"),  false, 1 }
    };
    UTL_DeviceSetupStruct test3 = BuildDeviceSetupStruct(130, UTL_DeviceSetupTaskAction::PREP, 1, dataTest3, sizeof(dataTest3)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState3_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState3: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState3_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test3, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test3, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState3");
            {
                Profiler p("DeviceSetCurrentFromState3_driver");
                UTLGenerateViDeviceSetupEvent(pins, test3, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState3_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState3_end");
        std::cout << "DeviceSetCurrentFromState3: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState4
    // ----------------------------

    iForce = 1.4e-3;
    iRange = 128e-3;
    vClampMax = 2.0;
    vClampMin = -1.2;
    InputTaskData dataTest4[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.4mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("128mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("2V"),    false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1.2V"), false, 1 }
    };
    UTL_DeviceSetupStruct test4 = BuildDeviceSetupStruct(140, UTL_DeviceSetupTaskAction::PREP, 1, dataTest4, sizeof(dataTest4)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState4_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.ForceI(pins, DEFAULT_CURRENT);
        CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState4: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState4_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState4");
            {
                Profiler p("DeviceSetCurrentFromState4_driver");
                UTLGenerateViDeviceSetupEvent(pins, test4, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState4_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState4_end");
        std::cout << "DeviceSetCurrentFromState4: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState5
    // ----------------------------

    iForce = 1.1e-3;
    iRange = 8e-3; // use iForce for iRange but it will be promoted to 8mA
    vClampMax = 1.2;
    vClampMin = -0.9;
    InputTaskData dataTest5[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.1mA"), false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("8mA"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.2V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-0.9V"), false, 1 }
    };
    UTL_DeviceSetupStruct test5 = BuildDeviceSetupStruct(150, UTL_DeviceSetupTaskAction::PREP, 1, dataTest5, sizeof(dataTest5)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState5_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, 0.5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(0.5, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState5: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState5_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState5");
            {
                Profiler p("DeviceSetCurrentFromState5_driver");
                UTLGenerateViDeviceSetupEvent(pins, test5, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState5_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState5_end");
        std::cout << "DeviceSetCurrentFromState5: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState6
    // ----------------------------

    iForce = 1.7e-3;
    iRange = 128e-3;
    vClampMax = 2.1;
    vClampMin = -3.1;
    InputTaskData dataTest6[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.7mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("128mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("2.1V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-3.1V"), false, 1 }
    };
    UTL_DeviceSetupStruct test6 = BuildDeviceSetupStruct(160, UTL_DeviceSetupTaskAction::PREP, 1, dataTest6, sizeof(dataTest6)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState6_preCon");
#endif
        VI.Initialize(pins);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 1e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(1e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState6: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState6_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState6");
            {
                Profiler p("DeviceSetCurrentFromState6_driver");
                UTLGenerateViDeviceSetupEvent(pins, test6, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState6_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState6_end");
        std::cout << "DeviceSetCurrentFromState6: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState7
    // ----------------------------

    iForce = 1.9e-3;
    iRange = 256e-3;
    vClampMax = 1.8;
    vClampMin = -1.0;
    InputTaskData dataTest7[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.9mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("256mA"), false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.8V"),  false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1.0V"), false, 1 }
    };
    UTL_DeviceSetupStruct test7 = BuildDeviceSetupStruct(170, UTL_DeviceSetupTaskAction::PREP, 1, dataTest7, sizeof(dataTest7)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState7_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceV(pins, DEFAULT_VOLTAGE);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_CLOSE(DEFAULT_VOLTAGE, VI.GetForceV(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState7: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState7_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test7, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test7, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState7");
            {
                Profiler p("DeviceSetCurrentFromState7_driver");
                UTLGenerateViDeviceSetupEvent(pins, test7, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState7_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState7_end");
        std::cout << "DeviceSetCurrentFromState7: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState8a
    // ----------------------------

    iForce = 1.4e-3;
    iRange = 8e-3; // iRange is set to iForce and promoted to 8mA
    vClampMax = 1.8;
    vClampMin = -1.0;
    InputTaskData dataTest8a[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.4mA"), false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("8mA"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.8V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1V"),    false, 1 },
    };
    UTL_DeviceSetupStruct test8a = BuildDeviceSetupStruct(180, UTL_DeviceSetupTaskAction::PREP, 1, dataTest8a, sizeof(dataTest8a)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8a_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState8a: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8a_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test8a, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test8a, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState8a");
            {
                Profiler p("DeviceSetCurrentFromState8a_driver");
                UTLGenerateViDeviceSetupEvent(pins, test8a, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState8a_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8a_end");
        std::cout << "DeviceSetCurrentFromState8a: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    // ----------------------------
    // DeviceSetCurrentFromState8b
    // ----------------------------

    iForce = 1.1e-3;
    iRange = 8e-3; // iRange is set to iForce and promoted to 8mA
    vClampMax = 1.8;
    vClampMin = -1.0;
    InputTaskData dataTest8b[] = {
        // task (enum)                               pins,   value,           rtv,   tc
        // ----------------------------------------, ------, ---------------, -----, --
        { UTL_DeviceSetupTaskEnum::SetCurrent,         "pins", FloatM("1.1mA"), false, 1 },
        //{ UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "pins", FloatM("8mA"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage,  "pins", FloatM("1.8V"),   false, 1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage,  "pins", FloatM("-1V"),    false, 1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode,  "pins", VIConnectModeM(VI_MODE_REMOTE), false, 1 }
    };
    UTL_DeviceSetupStruct test8b = BuildDeviceSetupStruct(185, UTL_DeviceSetupTaskAction::PREP, 1, dataTest8b, sizeof(dataTest8b)/sizeof(InputTaskData));

    for (int i(0); i < maxLoops; ++i) {
        // pre-conditioning setup
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8b_preCon");
#endif
        VI.Initialize(pins);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);
        VI.ForceI(pins, 2e-5);
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(2e-5, VI.GetForceI(pins), 1e-9);
        TIME.WaitForAllDelays(); // flush the system queue delay
        // start state transitioning
#if ENABLE_DBG
        std::cout << "DeviceSetCurrentFromState8b: begin" << std::endl;
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8b_start");
#endif
        UTLGenerateViDeviceSetupEvent(pins, test8b, UTL_DeviceSetupTaskAction::PREP);
        //UTLGenerateViDeviceSetupEvent(pins, test8b, UTL_DeviceSetupTaskAction::DUMP);
        for (int j(0); j < maxInnerLoops; ++j) {
            Profiler p("DeviceSetCurrentFromState8b");
            {
                Profiler p("DeviceSetCurrentFromState8b_driver");
                UTLGenerateViDeviceSetupEvent(pins, test8b, UTL_DeviceSetupTaskAction::EXECUTE);
            }
            {
                Profiler p("DeviceSetCurrentFromState8b_queue");
                TIME.WaitForAllDelays(); // flush the system queue delay
            }
        }
#if ENABLE_DBG
        slotItr.getRegisterBus().tracerMark("DeviceSetCurrentFromState8b_end");
        std::cout << "DeviceSetCurrentFromState8b: end" << std::endl << std::endl;
#endif
        // post-conditioning check
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
        CHECK_CLOSE(iForce, VI.GetForceI(pins), 1e-9);
        CHECK_CLOSE(iRange, VI.GetForceIRange(pins), 1e-9);
        CHECK_CLOSE(vClampMax, VI.GetClampVmax(pins), 1e-9);
        CHECK_CLOSE(vClampMin, VI.GetClampVmin(pins), 1e-9);
    }

    //----------------------------------
    // clean-up
    //----------------------------------
 
    VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ);
#if ENABLE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
#endif

