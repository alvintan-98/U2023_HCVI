/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the pd3x PinTypes.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "vi/pd3x/pd3xDriver.h"

#define ENABLE_Defaults                    1
#define ENABLE_Constraints                 1
#define ENABLE_Initialize                  1
#define ENABLE_Trigger                     1
#define ENABLE_Measure                     1
#define ENABLE_InvalidPinType              1
 
namespace {
    using namespace LTXC::PD3x;

    UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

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
    bool isSim()
    {
        static bool isSim =  LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    int isDebug() {
        static int debug = !!::getenv("PD3x_DEBUG");
        return debug;
    }
}; // namespace

//----------------------------------------------------------------------------
// Check the default compliance mode per slot.
TEST(GlobalInit)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    // default conditions

    // VIPinTypeA: vMin = -10V, vMax = -3V;       Slots: 3, 33
    // ExpectMode = 12p5V
    // pgA = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8"
    //
    // VIPinTypeB: vMin = 2V, vMax = 8V;          Slots: 4, 34
    // ExpectMode = 12p5V
    // pgB = "pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16"
    //
    // VIPinTypeD: vMin = -12.5V, vMax = 24.5V;   Slots: 2, 32
    // ExpectMode = 12p5V
    // pgD = "pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32"
    //
    // VIPinTypeE: vMin = -11.5V, no max;         Slots: 5, 35
    // ExpectMode = 12p5V
    // pgE = "pin33+pin34"
    //
    // VIPinTypeG: no min, vMax = 4V;             Slots: 7, 37
    // ExpectMode = 12p5V
    // pgG = "pin37+pin38"
    //
    // VIPinTypeI: no min, no max;                Slots: 9, 39
    // ExpectMode = 12p5V
    // pgI = "pin41+pin42"
    //
    // PwrPinTypeK: DigitalPin PinType;           Slots: 11, 41
    // ExpectMode = 12p5V (default)
    // Note: DigitalPin PinType is not supported in PD3x but no exception.
    //       Since it is not passed in the VI PinType interpreter, used VIPinTypeA for this pins
    // pgK = "pin45+pin46"
    //
    // VIPinTypeA: vMin = -10V, vMax = -3V;       Slots: 12, 42
    // VIPinTypeB: vMin = 2V, vMax = 8V;          Slots: 12, 42
    // ExpectMode = 12p5V
    // pgAB = "pin47+pin48"
    //
    // VIPinTypeA: vMin = -10V, vMax = -3V;       Slots: 14, 44
    // VIPinTypeC: vMin = 13V, vMax = 24V;        Slots: 14, 44
    // ExpectMode = 12p5V
    // pgAC = "pin51+pin52"
    //
    // VIPinTypeE: vMin = -11.5V, no max;         Slots: 15, 45
    // VIPinTypeC: vMin = 13V, vMax = 24V;        Slots: 15, 45
    // ExpectMode = 12p5V
    // pgEC = "pin53+pin54+pin55+pin56"
    //
    // pg12p5V = "pgA+pgB+pgD+pgE+pgG+pgI+pgK+pgAB+pgAC+pgEC"
    PinML pins12p5V("pg12p5V");

    // VIPinTypeC: vMin = 13V, vMax = 25V;        Slots: 18, 48
    // ExpectMode = 25V
    // pgC = "pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24"
    //
    // VIPinTypeF: vMin = 5V, no max;             Slots: 6, 36
    // ExpectMode = 25V
    // pgF = "pin35+pin36"
    //
    // VIPinTypeH: no min, vMax = 23V;            Slots: 8, 38
    // ExpectMode = 25V
    // pgH = "pin39+pin40"
    //
    // VIPinTypeJ: vMin = 2.5V, vMax = 25.5V;     Slots 10, 40
    // ExpectMode = 25V
    // Note: vMax is bigger than the max hardware contraint (25V)
    // pgJ = "pin43+pin44"
    //
    // VIPinTypeC: vMin = 13V, vMax = 24V;        Slots: 13, 43
    // VIPinTypeH: no min, vMax = 23V;            Slots: 13, 43
    // ExpectMode = 25V
    // pgCH = "pin49+pin50"
    //
    // VIPinTypeB: vMin = 2V, vMax = 8V;          Slots: 16, 46
    // VIPinTypeC: vMin = 13V, vMax = 24V;        Slots: 16, 46
    // ExpectMode = 25V
    // pgCH = "pin57+pin58+pin59+pin60"
    //
    // VIPinTypeB: vMin = 2V, vMax = 8V;          Slots: 17, 47
    // VIPinTypeC: vMin = 13V, vMax = 24V;        Slots: 17, 47
    // VIPinTypeG: no min, vMax = 4V;             Slots: 17, 47
    // VIPinTypeH: no min, vMax = 23V;            Slots: 17, 47
    // ExpectMode = 25V
    // pgBCGH = "pin61+pin62+pin63+pin64"
    //
    // pg25V = "pgC+pgF+pgH+pgJ+pgCH+pgBC+pgBCGH"
    PinML pins25V("pg25V");

    CHECK(pins12p5V.Valid());
    CHECK(pins25V.Valid());
    utl_IPinML ipins12p5V = UTL_GetInternalPinML(pins12p5V);
    utl_IPinML ipins25V = UTL_GetInternalPinML(pins25V);

    RuntimeManager &runtimeManager(RuntimeManager::Reference());

    ComplianceModeM1D cMode12p5V(ipins12p5V.GetNumPins());
    runtimeManager.getComplianceMode(ipins12p5V, cMode12p5V);

    // keep this code for debug
    if (isDebug()) {
        int const numPins(pins12p5V.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
            ComplianceModeS const s1Cpm(cMode12p5V[SITE_1][i]);
            ComplianceModeS const s2Cpm(cMode12p5V[SITE_2][i]);
            std::cout << "pinIdx=" << i
                << ", expect = " << COMPLIANCE_MODE_12p5V
                << ", S1 cpm = " << s1Cpm 
                << ", S2 cpm = " << s2Cpm
                << std::endl;
        }
    }
    CHECK_EQUAL(COMPLIANCE_MODE_12p5V, cMode12p5V);

    ComplianceModeM1D cMode25V(ipins25V.GetNumPins());
    runtimeManager.getComplianceMode(ipins25V, cMode25V);

    // keep this code for debug
    if (isDebug()) {
        int const numPins(pins25V.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
            ComplianceModeS const s1Cpm(cMode25V[SITE_1][i]);
            ComplianceModeS const s2Cpm(cMode25V[SITE_2][i]);
            std::cout << "pinIdx=" << i
                << ", expect = " << COMPLIANCE_MODE_25V
                << ", S1 cpm = " << s1Cpm 
                << ", S2 cpm = " << s2Cpm
                << std::endl;
        }
    }
    CHECK_EQUAL(COMPLIANCE_MODE_25V, cMode25V);
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
#if ENABLE_Defaults
TEST(Defaults)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    // test using pinlist
    PinML pins("pgAll");
    PinML pins12p5V("pg12p5V");
    PinML pins25V("pg25V");
    CHECK(pins.Valid());
    CHECK(pins12p5V.Valid());
    CHECK(pins25V.Valid());

    // loop twice: first loop for default program loading and second loop for PROGRAM_START
    UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    for (int cnt = 0; cnt < 3; ++cnt) {
        // Config
        CHECK_EQUAL(MAX_VOLTAGE_CPM_12p5V, VI.GetConfigV(pins12p5V));
        CHECK_EQUAL(MAX_VOLTAGE_CPM_25V, VI.GetConfigV(pins25V));
        CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
        CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

        // Connect
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
        CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
        CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

        // Trigger
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
        CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));

        // Clamp
        CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
        CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
        CHECK_EQUAL(MAX_VCLAMP_CPM_12p5V, VI.GetClampVmax(pins12p5V));
        CHECK_EQUAL(MIN_VCLAMP_CPM_12p5V, VI.GetClampVmin(pins12p5V));
        CHECK_EQUAL(MAX_VCLAMP_CPM_25V, VI.GetClampVmax(pins25V));
        CHECK_EQUAL(MIN_VCLAMP_CPM_25V, VI.GetClampVmin(pins25V));

        // Force
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
        CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, VI.GetForceVRange(pins12p5V));
        CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetForceVRange(pins25V));
        CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
        CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));

        // Measure
        CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
        CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins12p5V));
        CHECK_EQUAL(MAX_MV_RANGE_25V, VI.GetMeasureVRange(pins25V));
        CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
        CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
        CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
        CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
        CHECK_EQUAL(DEF_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
        CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
        CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
        CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

        // Misc
        CHECK_EQUAL(DEF_TIMEOUT, VI.GetTimeout());
        CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
        CHECK_EQUAL(DEF_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
        CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, VI.GetRailVmax(pins12p5V));
        CHECK_EQUAL(MIN_FV_RANGE_CPM_12p5V, VI.GetRailVmin(pins12p5V));
        CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetRailVmax(pins25V));
        CHECK_EQUAL(MIN_FV_RANGE_CPM_25V, VI.GetRailVmin(pins25V));
        CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));

        // test again after sot
        dvrMgr->ProcessEvent((!cnt) ? UTL_DRIVER_EVENT_PROGRAM_START : UTL_DRIVER_EVENT_END_OF_TEST);
    }
}
#endif

// Test the Constraints routines
// Test GetConstraints() APIs as boundary limits regression check
// It does not test boundary limits closeness nor functional boundaries
// CHECK_EQUAL() may be used as constraints are never rounded
#if ENABLE_Constraints
TEST(Constraints)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    // test using pinlist
    PinML pins("pgAll");
    PinML pins12p5V("pg12p5V");
    PinML pins25V("pg25V");
    CHECK(pins.Valid());
    CHECK(pins12p5V.Valid());
    CHECK(pins25V.Valid());

    FloatS1D fmin, fmax;
    UnsignedS1D umin, umax;

    // Config
    VI.GetConstraints(pins12p5V, VI_CONSTR_CONFIG_V, fmax, fmin);
    CHECK_EQUAL(MIN_VOLTAGE_CPM_12p5V, fmin);
    CHECK_EQUAL(MAX_VOLTAGE_CPM_12p5V, fmax);
    VI.GetConstraints(pins25V, VI_CONSTR_CONFIG_V, fmax, fmin);
    CHECK_EQUAL(MIN_VOLTAGE_CPM_25V, fmin);
    CHECK_EQUAL(MAX_VOLTAGE_CPM_25V, fmax);
    VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
    CHECK_EQUAL(MAX_FI_RANGE, fmax);
    CHECK_EQUAL(MIN_FI_RANGE, fmin);

    // Connect none

    // Clamps
    VI.GetConstraints(pins12p5V, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(MIN_VCLAMP_CPM_12p5V, fmin);
    CHECK_EQUAL(MAX_VCLAMP_CPM_12p5V, fmax);
    VI.GetConstraints(pins25V, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(MIN_VCLAMP_CPM_25V, fmin);
    CHECK_EQUAL(MAX_VCLAMP_CPM_25V, fmax);

    VI.GetConstraints(pins12p5V, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(MIN_VCLAMP_CPM_12p5V, fmin);
    CHECK_EQUAL(MAX_VCLAMP_CPM_12p5V, fmax);
    VI.GetConstraints(pins25V, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(MIN_VCLAMP_CPM_25V, fmin);
    CHECK_EQUAL(MAX_VCLAMP_CPM_25V, fmax);

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
    CHECK_EQUAL(MAX_ICLAMP_LO, fmin); // 0 A
    CHECK_EQUAL(MAX_ICLAMP_HI, fmax); // +4.096 mA

    VI.GetConstraints(pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
    CHECK_EQUAL(MIN_ICLAMP_LO, fmin); // -4.096 mA
    CHECK_EQUAL(MIN_ICLAMP_HI, fmax); // 0 A

    // Force
    // Force voltage range
    VI.GetConstraints(pins12p5V, VI_CONSTR_VFORCE, fmax, fmin);
    CHECK_EQUAL(MIN_FV_RANGE_CPM_12p5V, fmin);
    CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, fmax);
    VI.GetConstraints(pins25V, VI_CONSTR_VFORCE, fmax, fmin);
    CHECK_EQUAL(MIN_FV_RANGE_CPM_25V, fmin);
    CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, fmax);

    // Force current range
    VI.GetConstraints(pins, VI_CONSTR_IFORCE, fmax, fmin);
    CHECK_EQUAL(MIN_FI_RANGE, fmin);
    CHECK_EQUAL(MAX_FI_RANGE, fmax);

    // Measure
    VI.GetConstraints(pins12p5V, VI_CONSTR_VMEASURE, fmax, fmin);
    CHECK_EQUAL(MIN_MV_RANGE_12p5V, fmin);
    CHECK_EQUAL(MAX_MV_RANGE_12p5V, fmax);
    VI.GetConstraints(pins25V, VI_CONSTR_VMEASURE, fmax, fmin);
    CHECK_EQUAL(MIN_MV_RANGE_n2V, fmin);
    CHECK_EQUAL(MAX_MV_RANGE_25V, fmax);

    VI.GetConstraints(pins, VI_CONSTR_IMEASURE, fmax, fmin);
    CHECK_EQUAL(MIN_MI_RANGE, fmin);
    CHECK_EQUAL(MAX_MI_RANGE, fmax);

    VI.GetConstraints(pins, VI_CONSTR_MEASURE_SAMPLES, umax, umin);
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, umin);
    CHECK_EQUAL(MAX_MEASURE_SAMPLES, umax);

    VI.GetConstraints(pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
    CHECK_EQUAL(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, fmin);
    CHECK_EQUAL(MAX_MEASURE_SAMPLE_PERIOD, fmax);

    // Trigger
    VI.GetConstraints(pins, VI_CONSTR_MEASURE_TRIGGER_DELAY, fmax, fmin);
    CHECK_EQUAL(MIN_MEASURE_TRIGGER_DELAY, fmin);
    CHECK_EQUAL(MAX_MEASURE_TRIGGER_DELAY, fmax);

    // Ripple none
    // Ammeter and Load Compensation none
    // Waveform none
    // Miscellaneous none
}
#endif

#if ENABLE_Initialize
TEST(Initialize)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    PinML pins("pgAll");
    PinML pins12p5V("pg12p5V");
    PinML pins25V("pg25V");
    CHECK(pins.Valid());
    CHECK(pins12p5V.Valid());
    CHECK(pins25V.Valid());

    // change values per site/pin
    FloatM fvalueM(5.0);
    fvalueM[SITE_1] = 2.5;
    VI.SetConfig(pins, 10.0, 0.0);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
    VI.SetMeasureTriggerDelay(pins, 1e-6);
    VI.SetMeasureVRange(pins, 7.0);
    VI.SetClampsI(pins, 1e-3, -1e-3);
    VI.SetClampsV(pins, 8.0, -1.0);
    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ForceV(pins, 5.0, 6.0);
    VI.ForceI(pins, 1e-3, 2e-3);
    VI.SetMeasureSamples(pins, 20);
    VI.SetSamplesAverageCount(pins, 10);
    VI.SetMeasureDelay(pins, 10e-6);
    VI.SetInvalidMeasureValue(pins, -9999.9);
    VI.SetMeasureMethod(MEASURE_SERIAL);
    VI.SetRailsV(pins, 15.0, -1.5);
    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);

    VI.Initialize(pins);

    // Config
    CHECK_EQUAL(MAX_VOLTAGE_CPM_12p5V, VI.GetConfigV(pins12p5V));
    CHECK_EQUAL(MAX_VOLTAGE_CPM_25V, VI.GetConfigV(pins25V));
    CHECK_EQUAL(MAX_FI_RANGE, VI.GetConfigI(pins));
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));

    // Connect
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(pins));
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pins));

    // Trigger
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));
    CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));

    // Clamp
    CHECK_CLOSE(DEF_ICLAMP, VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-DEF_ICLAMP, VI.GetClampImin(pins), 1e-10);
    CHECK_EQUAL(MAX_VCLAMP_CPM_12p5V, VI.GetClampVmax(pins12p5V));
    CHECK_EQUAL(MIN_VCLAMP_CPM_12p5V, VI.GetClampVmin(pins12p5V));
    CHECK_EQUAL(MAX_VCLAMP_CPM_25V, VI.GetClampVmax(pins25V));
    CHECK_EQUAL(MIN_VCLAMP_CPM_25V, VI.GetClampVmin(pins25V));

    // Force
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(DEF_VOLTAGE, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, VI.GetForceVRange(pins12p5V));
    CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetForceVRange(pins25V));
    CHECK_EQUAL(DEF_CURRENT, VI.GetForceI(pins));
    CHECK_EQUAL(DEF_FI_RANGE, VI.GetForceIRange(pins));

    // Measure
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins12p5V));
    CHECK_EQUAL(MAX_MV_RANGE_25V, VI.GetMeasureVRange(pins25V));
    CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(DEF_FILTER_FREQUENCY, VI.GetMeasureFilterFrequency(pins));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

    // Misc
    CHECK_EQUAL(DEF_TIMEOUT, VI.GetTimeout());
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
    CHECK_EQUAL(DEF_DUTY_CYCLE_CREDIT, VI.ReadDutyCycleCredit(pins));
    CHECK_EQUAL(MAX_FV_RANGE_CPM_12p5V, VI.GetRailVmax(pins12p5V));
    CHECK_EQUAL(MIN_FV_RANGE_CPM_12p5V, VI.GetRailVmin(pins12p5V));
    CHECK_EQUAL(MAX_FV_RANGE_CPM_25V, VI.GetRailVmax(pins25V));
    CHECK_EQUAL(MIN_FV_RANGE_CPM_25V, VI.GetRailVmin(pins25V));
    CHECK_EQUAL(VI_ACCURACY_LOW, VI.GetAccuracy(pins));
}
#endif

#if ENABLE_Trigger
TEST(Trigger)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    CHECK(pins.Valid());

    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    std::vector<VI_TRIGGER_TYPE> const values{VI_TRIGGER_START, VI_TRIGGER_STEP};
    for (auto itr(values.begin()), iEnd(values.end()); itr != iEnd; ++itr) {
        VI.ConnectMeasureTrigger(pins, *itr, "Sync1");
        auto jtr(itr);
        if (++jtr == iEnd)
            jtr = values.begin();
        CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(pins, *itr));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
        CHECK_EQUAL("Sync1", VI.GetMeasureTriggerSyncRef(pins, *itr));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));

        VI.DisconnectMeasureTrigger(pins, *itr);
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *itr));
        CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, *jtr));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *itr));
        CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(pins, *jtr));
    }

    VI.SetMeasureTriggerDelay(pins, 1e-6);
    CHECK_EQUAL(1e-6, VI.GetMeasureTriggerDelay(pins));
    VI.SetMeasureTriggerDelay(pins, FloatS(UTL_VOID));
    CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));
}
#endif

#if ENABLE_Measure
TEST(Measure)
{
    TestMsg tm(__PRETTY_FUNCTION__);

    // run on simulator EUT only
    if (!isSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    PinML pins("pgAll");
    PinML pinsTrig("trigOut");
    PinML pins12p5V("pg12p5V");
    PinML pins25V("pg25V");
    CHECK(pins.Valid());
    CHECK(pinsTrig.Valid());
    CHECK(pins12p5V.Valid());
    CHECK(pins25V.Valid());

    UnsignedM1D ivalue(pins.GetNumPins(), 16);
    ivalue[SITE_1] = 32;
    // test SetMeasureSamples
    VI.SetMeasureSamples(pins, ivalue); // set per segment
    CHECK_EQUAL(ivalue, VI.GetMeasureSamples(pins));
    // test SetSamplesAverageCount
    VI.SetSamplesAverageCount(pins, ivalue); // set per segment
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    // test SetMeasureDelay
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
    VI.SetMeasureDelay(pins, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(MIN_MEASURE_SAMPLE_PERIOD_80_CHANNELS, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);

    FloatM1D fvalue(pins.GetNumPins(), 10e-6);
    fvalue[SITE_1] = 20e-6;
    VI.SetMeasureDelay(pins, fvalue); // set per segment
    CHECK_CLOSE(fvalue, VI.GetMeasureDelay(pins), 1e-10);
    VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY); // set per segment
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

    // measure current range
    VI.SetMeasureIRange(pins, 2e-6);
    CHECK_EQUAL(MI_RANGE_4uA, VI.GetMeasureIRange(pins));

    // measure voltage range

    // Set to high accuracy mode before using 6.25V range
    VI.SetAccuracy(pins, VI_ACCURACY_HIGH);

    VI.SetMeasureVRange(pins12p5V, 6.0);
    VI.SetMeasureVRange(pins25V, -1.5);
    CHECK_EQUAL(MV_RANGE_6p25V, VI.GetMeasureVRange(pins12p5V));
    CHECK_EQUAL(MV_RANGE_n2V, VI.GetMeasureVRange(pins25V));

    // test SetInvalidMeasureValue
    FloatM1D finvalid(pins.GetNumPins(), UTL_FAIL_VALUE);
    finvalid[SITE_1][0]= -9999.9;
    VI.SetInvalidMeasureValue(pins, finvalid);
    CHECK_CLOSE(finvalid, VI.GetInvalidMeasureValue(pins), 1e-10);

    // Testing Measure action following valid VI Measure models
    UnsignedM isamples(200); // hw sampling, sw avg
    isamples[SITE_1] = 10; // hw avg
    VI.SetMeasureSamples(pins, isamples);
    FloatM1D fresult1D(pins.GetNumPins(), -1.0); // initialize the results to -1.0 to start with
    VI.MeasureVAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(0.0, fresult1D);
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

    // retrieve 12 samples, with numsamples (SITE1 10, SITE2 200) from previous test
    FloatM2D fresult2D(pins.GetNumPins(), 12, -1.0);
    // invalid (-9999.9) is set for SITE_1 and pin index 0 only
    // sample (10) is set for SITE_1 and all pins
    // result pin size is set to 12
    // Expect Result:
    // pinIdx=0, sampleIdx=0, S1Val = 0, S2Val = 0
    // pinIdx=0, sampleIdx=1, S1Val = 0, S2Val = 0
    // ...
    // pinIdx=0, sampleIdx=9, S1Val = 0, S2Val = 0
    // pinIdx=0, sampleIdx=10, S1Val = -9999.9, S2Val = 0
    // pinIdx=0, sampleIdx=11, S1Val = -9999.9, S2Val = 0
    //
    // pinIdx=1, sampleIdx=0, S1Val = 0, S2Val = 0
    // pinIdx=1, sampleIdx=1, S1Val = 0, S2Val = 0
    // ...
    // pinIdx=1, sampleIdx=9, S1Val = 0, S2Val = 0
    // pinIdx=1, sampleIdx=10, S1Val = 3.40282e+38, S2Val = 0
    // pinIdx=1, sampleIdx=11, S1Val = 3.40282e+38, S2Val = 0
    //
    // pinIdx=2, sampleIdx=0, S1Val = 0, S2Val = 0
    // ...
    VI.MeasureVSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
    // pad expect values to be the sample as results
    FloatM2D fresult2Dexp(pins.GetNumPins(), 12, 0.0);
    FloatM fresultPadded(0.0);
    fresultPadded[SITE_1] = UTL_FAIL_VALUE; // SITE1 padded, SITE2 non-padded
    for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
        fresult2Dexp.SetValue(pdx, 10, fresultPadded);
        fresult2Dexp.SetValue(pdx, 11, fresultPadded);
    }
    fresultPadded[SITE_1] = finvalid[SITE_1][0]; // SITE1 padded, SITE2 non-padded
    fresult2Dexp.SetValue(0, 10, fresultPadded);
    fresult2Dexp.SetValue(0, 11, fresultPadded);
#if 0
    // keep this debug code
    {
        int const numPins(pins.GetNumPins());
        for (int i(0); i < numPins; ++i) {
            for (int j(0); j < 12; ++j) {
                double const s1Val(fresult2Dexp[SITE_1][i][j]);
                double const s2Val(fresult2Dexp[SITE_2][i][j]);
                std::cout << "pinIdx=" << i
                    << ", sampleIdx=" << j
                    << ", S1Val = " << s1Val 
                    << ", S2Val = " << s2Val
                    << std::endl;
            }
        }
    }
#endif
    CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
    CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));

    // StartMeasure average atomic no trigger
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
    // ReadMeasureCount
    UnsignedM1D iresult1D(pins.GetNumPins(), 0);
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(1, iresult1D);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(0.0, fresult1D);
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

    // StartMeasure samples atomic no trigger
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    // ReadMeasureCount
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(isamples, iresult1D);
    // ReadMeasureSamples
    VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);

    // triggers
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "Sync1");
    SYS.ConnectSyncRef(pinsTrig, "Sync1");
    // StartMeasure average trigger start"
    VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    FloatM fdelay(20e-6);
    fdelay[SITE_1] = 10e-6;
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MV_RANGE_12p5V, isamples, fdelay);
    SYS.GenerateTrigger(pinsTrig);
    // ReadMeasureCount
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(1, iresult1D);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(0.0, fresult1D);
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

    // StartMeasure samples trigger start
    VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_CLOSE(MAX_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, MV_RANGE_12p5V, isamples, fdelay);
    SYS.GenerateTrigger(pinsTrig);
    // ReadMeasureCount
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(isamples, iresult1D);
    // ReadMeasureSamples
    VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP, "Sync1");
    // StartMeasure average trigger step
    VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    VI.SetSamplesAverageCount(pins, MIN_MEASURE_SAMPLES_AVGCOUNT); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
    VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, MV_RANGE_12p5V, isamples, fdelay, ivalue[0]);
    for (int idx(0); idx < isamples[SITE_2]; ++idx)
        SYS.GenerateTrigger(pinsTrig);
    // ReadMeasureCount
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(1, iresult1D);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(0.0, fresult1D);
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

    // StartMeasure samples trigger step
    VI.SetMeasureSamples(pins, MIN_MEASURE_SAMPLES); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    VI.SetSamplesAverageCount(pins, MIN_MEASURE_SAMPLES_AVGCOUNT); // set per segment
    CHECK_EQUAL(MIN_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
    VI.SetMeasureDelay(pins, DEF_MEASURE_SAMPLE_PERIOD, MAX_MEASURE_MIN_DELAY);
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, MV_RANGE_12p5V, isamples, fdelay, ivalue[0]);
    for (int idx(0); idx < isamples[SITE_2]; ++idx)
        SYS.GenerateTrigger(pinsTrig);
    // ReadMeasureCount
    VI.ReadMeasureCount(pins, iresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(isamples, iresult1D);
    // ReadMeasureSamples
    VI.ReadMeasureSamples(pins, fresult2D, static_cast<FloatM>(UTL_VOID));
    CHECK_CLOSE(fresult2Dexp, fresult2D, 1e-10);
    // ReadMeasureAverage
    VI.ReadMeasureAverage(pins, fresult1D, static_cast<FloatM>(UTL_VOID));
    CHECK_EQUAL(VI_MEASURE_SAMPLES, VI.GetMeasureMode(pins));
    CHECK_EQUAL(isamples, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(ivalue, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(fdelay, VI.GetMeasureDelay(pins), 1e-10);

    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
    SYS.DisconnectSyncRef(pinsTrig);
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));

    // InitializeMeasure
    VI.InitializeMeasure(pins);
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    CHECK_EQUAL(MAX_MV_RANGE_12p5V, VI.GetMeasureVRange(pins12p5V));
    CHECK_EQUAL(MAX_MV_RANGE_25V, VI.GetMeasureVRange(pins25V));
    CHECK_EQUAL(DEF_MI_RANGE, VI.GetMeasureIRange(pins));
    CHECK_EQUAL(DEF_MEASURE_SAMPLES, VI.GetMeasureSamples(pins));
    CHECK_EQUAL(DEF_MEASURE_SAMPLES_AVGCOUNT, VI.GetSamplesAverageCount(pins));
    CHECK_CLOSE(DEF_MEASURE_SAMPLE_PERIOD, VI.GetMeasureDelay(pins), 1e-10);
    CHECK_CLOSE(DEF_MEASURE_MIN_DELAY, VI.GetMeasureDelay(pins, true), 1e-10);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
    CHECK_EQUAL(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins));
    CHECK_EQUAL(DEF_MEASURE_TRIGGER_DELAY, VI.GetMeasureTriggerDelay(pins));
}
#endif

#if ENABLE_InvalidPinType


TEST (InvalidPinTypes)

{
    std::string AdapterObjectName("bad_pin_types_lb");
    BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName.c_str());
    if (symb != NULL) {
        
        EV_CURTP -> SetActiveLoadboard(symb);
        std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
    }
}

#endif




