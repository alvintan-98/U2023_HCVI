/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/
// This unit tests all the functionality of the pd3x vi driver.
// HUT requires a tester with at least 1 PD3x board.

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "support_lib/pd3x/cal_support/SPIutil.h"
#include "vi/pd3x/pd3xDriver.h"
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/instrument_generic/generic/Instrument.h"         // LTXC::Core::Resource::Instrument
#include "dev/UTLDeviceSetupSupport.h"
#include "unit_test/UnitTestDebug.h"

using namespace LTXC;
using namespace LTXC::PD3x;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;
using namespace UTL;
using namespace UT_DEBUG;

#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof(_arr[0]))

#define TEST_SETUPINFO                         1
#define TEST_CalResistors_12p5V                1
#define TEST_SETVOLTAGE                        1
#define TEST_SETCURRENT                        1
#define TEST_SETVOLTAGE_SETCURRENT             1
#define TEST_REMOVESUPPLY                      1

namespace {
    // ---------------------------------------------------------------------------
    using namespace LTXC::PD3x;

    double defaultIClamp(2e-3);
    double defaultVoltage(0.0);
    double defaultCurrent(1.5e-3);
    double defaultMaxVClamp(12.5);
    double defaultMinVClamp(-12.5);

    bool DisableModelDriverCalls = false;

    uint64_t uniqueId(0);

    PinML AllPins("AllPins");
    PinML PG_12p5V("PG_12p5V");
    PinML PG300_12p5V("PG300_12p5V");
    PinML PG3K_12p5V("PG3K_12p5V");
    PinML PG30K_12p5V("PG30K_12p5V");
    PinML PG300K_12p5V("PG300K_12p5V");

    // these resistor values are calculated using the CalResistors test and taking average of all resistors of 5 SQA jigs.
    const double r300(300.3757832);
    const double r3K(2985.781);
    const double r30K(30015.011);
    const double r300K(300579.595);

    // initialize resource and instrument existent status
    const Core::Resource pd3xRsrc("PD3x");
    bool isPd3x(false);
    bool resistorCalFail(false);

    // MV_err=5mV (spec is 1mV)
    double const mvErr(5e-3);
    // FV_err=12mV (spec is 4mV)
    double const fvErr(24e-3);
    // FI_err=35uA (spec is 4uA), pass at 33uA and fail at 32uA with 84% guardband
    double const fiErr(35e-6);

    double getMiErr(double miRange)
    {
        double miErr(0.0);
        if (miRange <= MI_RANGE_4uA)
            miErr = 20e-9;
        else if (miRange <= MI_RANGE_40uA)
            miErr = 200e-9;
        else if (miRange <= MI_RANGE_400uA)
            miErr = 2000e-9;
        else if (miRange <= MI_RANGE_4mA)
            miErr = 10e-6;
        return miErr;
    }

    // percent used to calcuate tolerance or resolution from expected value or current measure range
    const double percent(0.10);

    enum { cpmSize = 1, sqaResSize = 4, methodSize = 2, modeSize = 2, trigSize = 2 };
    const ComplianceModeS cpms[cpmSize] = {COMPLIANCE_MODE_12p5V};
    enum { cpmIdx12p5V = 0};
    const char* sqaResPgs[sqaResSize] = { "PG300_12p5V", "PG3K_12p5V", "PG30K_12p5V", "PG300K_12p5V" };

    // The voltage values measured at forcing 0V in the Loadboard test.
    // They can be used as reference voltages (per site and per channel) in other tests.
    FloatM1D vZeroRefM1Ds[cpmSize][sqaResSize];
    // The current values measured at forcing 0V in the Loadboard test.
    // They can be used as reference current (per site and per channel) in other tests.
    FloatM1D iZeroRefM1Ds[cpmSize][sqaResSize];
    // The resistor values calculated by dividing a forced voltage by a measured current in the Loadboard test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[cpmSize][sqaResSize];
    FloatM1D resistorM1Ds[cpmSize][sqaResSize];

    void LocalBreakpoint (const char* BPName)
    {
        if (RunTime.BreakpointActive(BPName)) {
            StringS UserStr = "At Breakpoint: ";
            UserStr += BPName;
            RunTime.Breakpoint(BPName, UserStr);
        }
    }

    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("PD3x_HUT_DBG"));
        std::istringstream ss(dbgEnvStr != NULL ? std::string(dbgEnvStr) : std::string(""));
        std::string token;
        static std::set<std::string> dbgEnvSet;
        while(std::getline(ss, token, ' ')) {
            dbgEnvSet.insert(token);
        }
        return dbgEnvSet;
    }

    // ---------------------------------------------------------------------------
    // This routine will find the specified PropertyManager and then check if it has SelfSufficient
    // physical drivers connected to it. If not, the routine will return a NULL pointer.
    UTL_PROPERTY_MANAGER* UTL_GetSelfSufficientPropertyManager(const char *generic_driver_name, UTL_DRIVER::UTL_DRIVER_MODEL model)
    {
        if (generic_driver_name != NULL)
        {
            static UTL_DRIVER_MANAGER *DM = NULL;
            if (DM == NULL)
                DM = UTL_DRIVER_MANAGER::GetDriverManager();
            if (DM != NULL)
            {
                UTL_PROPERTY_MANAGER *PM = DM->GetPropertyManager(generic_driver_name);
                if (PM != NULL)
                {                                   // check that there are valid self sufficient physical drivers
                    int ndrivers = DM->GetDriversNum();
                    for (int ii = 0; ii < ndrivers; ii++)
                    {
                        UTL_DRIVER *drv = DM->GetDriver(ii);
                        if ((drv != NULL) && ((drv->GetDriverType() == UTL_DRIVER_TYPE_PHYSICAL) ||
                                              (drv->GetDriverType() == UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)))
                        {
                            const char *drv_gen = drv->GetGenericName();
                            if ((drv_gen != NULL) && (strcmp(drv_gen, generic_driver_name) == 0))
                            {
                                if (drv->ModelSupported(model))
                                    return PM;
                            }
                        }
                    }
                }
            }
        }
        return NULL;
    }

    void UTLGenerateViDeviceSetupEvent(const PinML &pins, UTL_DeviceSetupStruct &deviceSetup, const UTL_DeviceSetupTaskAction &newAction)
    {
        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if (PMan == NULL)
        {
            PMan = UTL_GetSelfSufficientPropertyManager(VI_NAME, UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL)
            {
                DoNotExecute = true;
                return;
            }    // if (PMan == NULL)
        }    // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan->WriteProperty(VI_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char* pins;
        const BasicVar& value;
        const bool rtvFlag;
        const int tc;
    };

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, UTL_DeviceSetupTaskAction act, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = act;
        setup.GlobalTransactionCount = gTC;

        UTL_DeviceSetupTask task;
        for (int ii = 0; ii < numData; ++ii) {
            task.CxtInfo = "CxtInfo NotDefined";
            task.TaskEnum = data[ii].taskEnum;
            task.Pins = PinML(data[ii].pins);
            task.Value = data[ii].value;
            task.RtvFlag = data[ii].rtvFlag;
            task.TransactionCount = data[ii].tc;

            setup.Tasks.push_back(task);
        }
        return (setup);
    }

    void setViState(const PinML &pins, VI_CONNECT_PATH path, VI_CONNECT_MODE mode, VI_FORCE_TYPE forceType, double forceValue, double forceRange, double clampMax, double clampMin)
    {
        VI.Initialize(pins);
        if (path == VI_DISCONNECTED)
            VI.Disconnect(pins);
        else
            VI.Connect(pins, path, mode);
        VI.Force(pins, forceType, forceValue, forceRange, clampMax, clampMin);
        TIME.Wait(0.0);    // flush the system queue delay
    }

    // Test loadboard: force voltage and measure current to test each resistor
    void DoCalResistors(int cpmIdx)
    {
        isPd3x = pd3xRsrc.any();
        std::string adapterName("");
        if (!isPd3x) {
            std::cout << "No PD3x instrument exists." << std::endl;
            return;
        }

        bool const isDebug(getDbgEnv().count(std::string("CalResistors")));
        if (!isPd3x) {
            std::cout << "Skipping CalResistors: no PD3x instrument exists." << std::endl;
            return;
        }

        OpVar opVar(OpVar::Find("EnaCalResistors"));
        OpVar enableAll(OpVar::Find("EnableAll"));
        if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
            cout << endl << endl << "Skipping CalResistors" << endl;
            return;
        }

        enum { pinSize = 16 };
        const char * pinNames[pinSize] = {
            "Pin300_12p5V_1",          "Pin300_12p5V_2",          "Pin300_12p5V_3",          "Pin300_12p5V_4",          "Pin3K_12p5V_1",           "Pin3K_12p5V_2",           "Pin3K_12p5V_3",           "Pin3K_12p5V_4",
            "Pin30K_12p5V_1",          "Pin30K_12p5V_2",          "Pin30K_12p5V_3",          "Pin30K_12p5V_4",          "Pin300K_12p5V_1",         "Pin300K_12p5V_2",         "Pin300K_12p5V_3",        "Pin300K_12p5V_4"          };
        const char * chans   [pinSize] = {
            "3,33,37",   "83,113,117",   "163,193,197",    "261,270,277",    "4,34,38", "84,114,118", "164,194,198","262,274,278","5,35,39","85,115,119",
            "165, 195, 199","263,275,279","6,36,40","86,116,120","166,196,200","264,276,280"};
        const double resVals [pinSize] = {
            r300, r300, r300, r300, r3K, r3K, r3K, r3K, r30K, r30K, r30K, r30K, r300K, r300K, r300K, r300K};
        const double vForces[cpmSize][pinSize] =
            {1.0, 1.0, 1.0, 1.0, 6.0, 6.0, 6.0, 6.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0};
        const double miRanges[cpmSize][pinSize] = {
            {
                4e-3, 4e-3,  4e-3,  4e-3,  4e-3,  4e-3,  4e-3,  4e-3, 400e-6, 400e-6, 400e-6, 400e-6, 40e-6, 40e-6, 40e-6, 40e-6}};
        const char * resNames[pinSize] = {
            "300", "300", "300", "300", "3K", "3K" "3K", "3K", "30K", "30K", "30K", "30K", "300K", "300K", "300K", "300K"         };
        const double vRanges      [cpmSize] = {  12.5};
        const double vClampsMax   [cpmSize] = {  12.5};
        const double vClampsMin   [cpmSize] = { -12.5};
        const int sample = 512;
        const double measDelay(10e-6);

        const ComplianceModeS cpm(cpms[cpmIdx]);
        const double vRange(vRanges[cpmIdx]);
        const double vClampMax(vClampsMax[cpmIdx]);
        const double vClampMin(vClampsMin[cpmIdx]);

        resistorCalFail = false;

        IMPORT_UT_CONTEXT();
        {
            PinML pins("AllPins");
            CHECK(pins.Valid());
            utl_IPinML iPins = UTL_GetInternalPinML(pins);

            VI.SetTimeout(1.0); // 1 sec

            // I. Validate each resistor on the loadboard

            Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
            rsrc &= pd3xRsrc;
            if (isDebug && rsrc.any()) {
                VI.SetMeasureMethod(MEASURE_SERIAL);

                VI.Force(pins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);
                VI.Disconnect(pins);

                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

                // test using pinlist
                for (int pinIdx = 0; pinIdx < pinSize; ++pinIdx) {
                    PinML const pin(pinNames[pinIdx]);
                    utl_IPinML iPin = UTL_GetInternalPinML(pin);
                    double const vForce(vForces[cpmIdx][pinIdx]);
                    double const miRange(miRanges[cpmIdx][pinIdx]);
                    double const resVal(resVals[pinIdx]);
                    double vrefTolerance(fvErr + mvErr);
                    double irefTolerance(vrefTolerance/resVal + getMiErr(miRange));
                    double resTolerance(percent * resVal);

                    // read measure count and average
                    int const numPins(1);
                    FloatM1D utlVoidM1D(numPins, UTL_VOID);
                    FloatM1D vMeasM1D(numPins, 0.0);
                    FloatM1D iMeasM1D(numPins, 0.0);
                    FloatM1D vRefM1D(numPins, 0.0);
                    FloatM1D iRefM1D(numPins, 0.0);
                    UnsignedM1D unsignedResults;
                    FloatM1D vrefExpectM1D(numPins, 0.0);
                    FloatM1D irefExpectM1D(numPins, 0.0);
                    FloatM1D vExpectM1D(numPins, isSim() ? 0.0 : vForce);
                    FloatM1D iExpectM1D(numPins, isSim() ? 0.0 : vForce/resVal);
                    FloatM1D resExpectM1D(numPins, isSim() ? 0.0 : resVal);
                    FloatM1D resMeasM1D(numPins, isSim() ? 0.0 : resVal);

                    // force 0V to measure the vRef and iRef
                    VI.Force(pin, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);

                    VI.StartMeasure(
                                    pin,
                                    VI_MEASURE_V,
                                    VI_MEASURE_AVERAGE,
                                    vRange,
                                    sample,
                                    measDelay);
                    CHECK_EQUAL(false, VI.Wait(pin));
                    //Breakpoint("CalResistors: after start measure V at 0V");

                    VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(pin, vRefM1D, utlVoidM1D);

                    // start measure
                    VI.StartMeasure(
                                    pin,
                                    VI_MEASURE_I,
                                    VI_MEASURE_AVERAGE,
                                    miRange,
                                    sample,
                                    measDelay);
                    CHECK_EQUAL(false, VI.Wait(pin));
                    LocalBreakpoint("CalResistors: after start measure I at 0V");

                    // read measure count and average
                    VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(pin, iRefM1D, utlVoidM1D);

                    std::cout << "CalResistors:"
                              << " pin="           << pinNames[pinIdx]
                              << ", cpm="          << (cpm == COMPLIANCE_MODE_12p5V ? "12p5V" : "25V")
                              << ", chans="        << chans[pinIdx]
                              << ", vForce="       << vForce
                              << "V, ResName="     << resNames[pinIdx]
                              << ", ResVal="       << resVal
                              << " Ohms, fvRange=" << vRange
                              << "V, miRange="     << miRange
                              << "A"
                              << std::endl;

                    VERBOSE_CHECK_CLOSE(pin, vrefExpectM1D, vRefM1D, vrefTolerance);
                    VERBOSE_CHECK_CLOSE(pin, irefExpectM1D, iRefM1D, irefTolerance);

                    // Clamp/Force setup
                    VI.Force(pin, VI_FORCE_V, vForce, vRange, MAX_ICLAMP);

                    LocalBreakpoint("CalResistors: after force voltage");

                    VI.StartMeasure(
                                    pin,
                                    VI_MEASURE_V,
                                    VI_MEASURE_AVERAGE,
                                    vRange,
                                    sample,
                                    measDelay);
                    CHECK_EQUAL(false, VI.Wait(pin));
                    LocalBreakpoint("CalResistors: after start measure V");

                    VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(pin, vMeasM1D, utlVoidM1D);

                    // start measure
                    VI.StartMeasure(
                                    pin,
                                    VI_MEASURE_I,
                                    VI_MEASURE_AVERAGE,
                                    miRange,
                                    sample,
                                    measDelay);
                    CHECK_EQUAL(false, VI.Wait(pin));
                    LocalBreakpoint("CalResistors: after start measure I");

                    // read measure count and average
                    VI.ReadMeasureCount(pin, unsignedResults, utlVoidM1D);
                    CHECK_EQUAL(1, unsignedResults);
                    VI.ReadMeasureAverage(pin, iMeasM1D, utlVoidM1D);

                    VERBOSE_CHECK_CLOSE(pin, vExpectM1D, vMeasM1D, percent * vExpectM1D);
                    VERBOSE_CHECK_CLOSE(pin, iExpectM1D, iMeasM1D, percent * iExpectM1D);

                    if (!isSim())
                        resMeasM1D = (vMeasM1D - vRefM1D) / (iMeasM1D - iRefM1D);
                    VERBOSE_CHECK_CLOSE(pin, resExpectM1D, resMeasM1D, resTolerance);

                    VI.ForceV(pin, 0.0);
                }
                std::cout << std::endl;
                VI.Disconnect(pins);
            }
        }
    }
}

#if TEST_SETUPINFO
// SetupInfo: AdapterBoard, Loadboard and other common setup information
TEST(SetupInfo)
{
    PrintTestName();
    uniqueId = 0;

    displayPins(AllPins);
}
#endif // TEST_SETUPINFO

// Test loadboard: force voltage and measure current to test each resistor
#if TEST_CalResistors_12p5V
TEST(CalResistors_12p5V)
{
    PrintTestName();
    DoCalResistors(cpmIdx12p5V);
}
#endif

#if TEST_SETVOLTAGE

TEST(DeviceSetupSetVoltageMvMiTest)
{
    OpVar opVar(OpVar::Find("EnableSetVoltageMvMiTest"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping DeviceSetupSetVoltageMvMiTest" << endl;
        return;
    }

    PrintTestName();
    uniqueId = 100;
    int numPins(PG_12p5V.GetNumPins());
    int subNumPins(numPins/4);

    double maxExpectedVoltage(12.5);
    double maxIClamp(2e-3);
    double vForceTest300(0.15);
    double vForceTest3K(-0.6);
    double vForceTest30K(3.0);
    double vForceTest300K(-1.35);

    subTestHeader("State transition from state#1 to state#3");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V" , FloatM(vForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG3K_12p5V"  , FloatM(vForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V" , FloatM(vForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300K_12p5V", FloatM(vForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V"    , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V"    , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V"    , FloatM(-maxIClamp)        , false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300,     VI.GetForceV(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K,     VI.GetForceV(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K,     VI.GetForceV(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedVoltage,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClamp,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClamp, VI.GetClampImin(PG_12p5V), 1e-9);

        FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
        VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
        VI.MeasureVAverage(PG30K_12p5V, measVResult30K, vForceTest30K);
        VI.MeasureVAverage(PG300K_12p5V, measVResult300K, vForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, measVResult300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K, measVResult30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K, measVResult300K, 1e-1);

        FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;
        VI.SetMeasureIRange(PG300_12p5V+PG3K_12p5V, 2.7e-3);
        VI.SetMeasureIRange(PG30K_12p5V, 1e-3);
        VI.SetMeasureIRange(PG300K_12p5V,  85e-6);
        VI.MeasureIAverage(PG300_12p5V,  measIPG300 , 0.5e-3);
        VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
        VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , 0.1e-3);
        VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , 0.45e-3);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.5e-3, measIPG300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, 0.1e-3, measIPG30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, 0.45e-3, measIPG300K, 1e-1);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#2 to state#3");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V" , FloatM(vForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG3K_12p5V"  , FloatM(vForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V" , FloatM(vForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300K_12p5V", FloatM(vForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V"    , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V"    , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V"    , FloatM(-maxIClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300,     VI.GetForceV(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K,     VI.GetForceV(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K,     VI.GetForceV(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedVoltage,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClamp,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClamp, VI.GetClampImin(PG_12p5V), 1e-9);

        FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
        VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
        VI.MeasureVAverage(PG30K_12p5V, measVResult30K, vForceTest30K);
        VI.MeasureVAverage(PG300K_12p5V, measVResult300K, vForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, measVResult300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K, measVResult30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K, measVResult300K, 1e-1);

        FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;
        VI.SetMeasureIRange(PG300_12p5V+PG3K_12p5V, 2.7e-3);
        VI.SetMeasureIRange(PG30K_12p5V, 1e-3);
        VI.SetMeasureIRange(PG300K_12p5V,  85e-6);
        VI.MeasureIAverage(PG300_12p5V,  measIPG300 , 0.5e-3);
        VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
        VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , 0.1e-3);
        VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , 0.45e-3);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.5e-3, measIPG300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, 0.1e-3, measIPG30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, 0.45e-3, measIPG300K, 1e-1);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#3 to state#3");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V" , FloatM(vForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG3K_12p5V"  , FloatM(vForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V" , FloatM(vForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300K_12p5V", FloatM(vForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V"    , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V"    , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V"    , FloatM(-maxIClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300,     VI.GetForceV(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K,     VI.GetForceV(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K,     VI.GetForceV(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedVoltage,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClamp,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClamp, VI.GetClampImin(PG_12p5V), 1e-9);

        FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
        VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
        VI.MeasureVAverage(PG30K_12p5V, measVResult30K, vForceTest30K);
        VI.MeasureVAverage(PG300K_12p5V, measVResult300K, vForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, measVResult300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K, measVResult30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K, measVResult300K, 1e-1);

        FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;
        VI.SetMeasureIRange(PG300_12p5V+PG3K_12p5V, 2.7e-3);
        VI.SetMeasureIRange(PG30K_12p5V, 1e-3);
        VI.SetMeasureIRange(PG300K_12p5V,  85e-6);
        VI.MeasureIAverage(PG300_12p5V,  measIPG300 , 0.5e-3);
        VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
        VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , 0.1e-3);
        VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , 0.45e-3);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.5e-3, measIPG300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, 0.1e-3, measIPG30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, 0.45e-3, measIPG300K, 1e-1);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#4 to state#3");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V" , FloatM(vForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG3K_12p5V"  , FloatM(vForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V" , FloatM(vForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300K_12p5V", FloatM(vForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG_12p5V"    , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG_12p5V"    , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG_12p5V"    , FloatM(-maxIClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_V,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300,     VI.GetForceV(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K,     VI.GetForceV(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K,     VI.GetForceV(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedVoltage,    VI.GetForceVRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxIClamp,  VI.GetClampImax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxIClamp, VI.GetClampImin(PG_12p5V), 1e-9);

        FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
        VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
        VI.MeasureVAverage(PG30K_12p5V, measVResult30K, vForceTest30K);
        VI.MeasureVAverage(PG300K_12p5V, measVResult300K, vForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, measVResult300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K, measVResult30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, vForceTest300K, measVResult300K, 1e-1);

        FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;
        VI.SetMeasureIRange(PG300_12p5V+PG3K_12p5V, 2.7e-3);
        VI.SetMeasureIRange(PG30K_12p5V, 1e-3);
        VI.SetMeasureIRange(PG300K_12p5V,  85e-6);
        VI.MeasureIAverage(PG300_12p5V,  measIPG300 , 0.5e-3);
        VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
        VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , 0.1e-3);
        VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , 0.45e-3);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.5e-3, measIPG300, 1e-1);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, 0.1e-3, measIPG30K, 1e-1);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, 0.45e-3, measIPG300K, 1e-1);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif

#if TEST_SETCURRENT

TEST(DeviceSetupSetCurrentMvMiTest)
{
    OpVar opVar(OpVar::Find("EnableSetCurrentMvMiTest"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping DeviceSetupSetCurrentMvMiTest" << endl;
        return;
    }

    PrintTestName();
    uniqueId = 200;
    int numPins(PG_12p5V.GetNumPins());
    int subNumPins(numPins/4);

    double maxExpectedCurrent(4e-3);
    double maxVClamp(12.5);
    double iForceTest300(0.5e-3);
    double iForceTest3K(-0.2e-3);
    double iForceTest30K(-0.367e-3);
    double iForceTest300K(-0.032e-3);

    subTestHeader("State transition from state#1 to state#4");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V" , FloatM(iForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG3K_12p5V"  , FloatM(iForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V" , FloatM(iForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300K_12p5V", FloatM(iForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V"    , FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V"    , FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V"    , FloatM(-maxVClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300,     VI.GetForceI(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K,     VI.GetForceI(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K,     VI.GetForceI(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K,     VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClamp,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClamp, VI.GetClampVmin(PG_12p5V), 1e-9);

        FloatM1D measIResult300, measIResult3K, measIResult30K, measIResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureIAverage(PG300_12p5V, measIResult300, iForceTest300);
        VI.MeasureIAverage(PG3K_12p5V, measIResult3K, iForceTest3K);
        VI.MeasureIAverage(PG30K_12p5V, measIResult30K, iForceTest30K);
        VI.MeasureIAverage(PG300K_12p5V, measIResult300K, iForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, measIResult300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K, measIResult3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K, measIResult30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIResult300K, 1.0);

        FloatM1D measVPG300, measVPG3K, measVPG30K, measVPG300K;
        VI.SetMeasureVRange(PG_12p5V, 11.5);
        VI.MeasureVAverage(PG300_12p5V,  measVPG300 , 0.15);
        VI.MeasureVAverage(PG3K_12p5V,  measVPG3K , -0.6);
        VI.MeasureVAverage(PG30K_12p5V,  measVPG30K , -11.0);
        VI.MeasureVAverage(PG300K_12p5V,  measVPG300K , -9.6);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.15, measVPG300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.6, measVPG3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -11.0, measVPG30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVPG300K, 1.0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#2 to state#4");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V" , FloatM(iForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG3K_12p5V"  , FloatM(iForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V" , FloatM(iForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300K_12p5V", FloatM(iForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V"    , FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V"    , FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V"    , FloatM(-maxVClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300,     VI.GetForceI(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K,     VI.GetForceI(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K,     VI.GetForceI(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K,     VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClamp,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClamp, VI.GetClampVmin(PG_12p5V), 1e-9);

        FloatM1D measIResult300, measIResult3K, measIResult30K, measIResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureIAverage(PG300_12p5V, measIResult300, iForceTest300);
        VI.MeasureIAverage(PG3K_12p5V, measIResult3K, iForceTest3K);
        VI.MeasureIAverage(PG30K_12p5V, measIResult30K, iForceTest30K);
        VI.MeasureIAverage(PG300K_12p5V, measIResult300K, iForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, measIResult300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K, measIResult3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K, measIResult30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIResult300K, 1.0);

        FloatM1D measVPG300, measVPG3K, measVPG30K, measVPG300K;
        VI.SetMeasureVRange(PG_12p5V, 11.5);
        VI.MeasureVAverage(PG300_12p5V,  measVPG300 , 0.15);
        VI.MeasureVAverage(PG3K_12p5V,  measVPG3K , -0.6);
        VI.MeasureVAverage(PG30K_12p5V,  measVPG30K , -11.0);
        VI.MeasureVAverage(PG300K_12p5V,  measVPG300K , -9.6);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.15, measVPG300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.6, measVPG3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -11.0, measVPG30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVPG300K, 1.0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#3 to state#4");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V" , FloatM(iForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG3K_12p5V"  , FloatM(iForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V" , FloatM(iForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300K_12p5V", FloatM(iForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V"    , FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V"    , FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V"    , FloatM(-maxVClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300,     VI.GetForceI(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K,     VI.GetForceI(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K,     VI.GetForceI(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K,     VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClamp,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClamp, VI.GetClampVmin(PG_12p5V), 1e-9);

        FloatM1D measIResult300, measIResult3K, measIResult30K, measIResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        VI.MeasureIAverage(PG300_12p5V, measIResult300, iForceTest300);
        VI.MeasureIAverage(PG3K_12p5V, measIResult3K, iForceTest3K);
        VI.MeasureIAverage(PG30K_12p5V, measIResult30K, iForceTest30K);
        VI.MeasureIAverage(PG300K_12p5V, measIResult300K, iForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, measIResult300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K, measIResult3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K, measIResult30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIResult300K, 1.0);

        FloatM1D measVPG300, measVPG3K, measVPG30K, measVPG300K;
        VI.SetMeasureVRange(PG_12p5V, 11.5);
        VI.MeasureVAverage(PG300_12p5V,  measVPG300 , 0.15);
        VI.MeasureVAverage(PG3K_12p5V,  measVPG3K , -0.6);
        VI.MeasureVAverage(PG30K_12p5V,  measVPG30K , -11.0);
        VI.MeasureVAverage(PG300K_12p5V,  measVPG300K , -9.6);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.15, measVPG300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.6, measVPG3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -11.0, measVPG30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVPG300K, 1.0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#4 to state#4");
    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V" , FloatM(iForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG3K_12p5V"  , FloatM(iForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V" , FloatM(iForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300K_12p5V", FloatM(iForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG_12p5V"    , FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG_12p5V"    , FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG_12p5V"    , FloatM(-maxVClamp)        , false,   1 },
        };

        setViState(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5);
        UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG_12p5V));
        VERBOSE_CHECK_EQUAL(PG_12p5V, VI_FORCE_I,      VI.GetForceType(PG_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300,     VI.GetForceI(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K,     VI.GetForceI(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K,     VI.GetForceI(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K,     VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, maxVClamp,  VI.GetClampVmax(PG_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -maxVClamp, VI.GetClampVmin(PG_12p5V), 1e-9);

        FloatM1D measIResult300, measIResult3K, measIResult30K, measIResult300K;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);

        //check force values
        VI.MeasureIAverage(PG300_12p5V, measIResult300, iForceTest300);
        VI.MeasureIAverage(PG3K_12p5V, measIResult3K, iForceTest3K);
        VI.MeasureIAverage(PG30K_12p5V, measIResult30K, iForceTest30K);
        VI.MeasureIAverage(PG300K_12p5V, measIResult300K, iForceTest300K);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, measIResult300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, iForceTest3K, measIResult3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K, measIResult30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIResult300K, 1.0);

        FloatM1D measVPG300, measVPG3K, measVPG30K, measVPG300K;
        VI.SetMeasureVRange(PG_12p5V, 11.5);
        VI.MeasureVAverage(PG300_12p5V,  measVPG300 , 0.15);
        VI.MeasureVAverage(PG3K_12p5V,  measVPG3K , -0.6);
        VI.MeasureVAverage(PG30K_12p5V,  measVPG30K , -11.0);
        VI.MeasureVAverage(PG300K_12p5V,  measVPG300K , -9.6);

        VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.15, measVPG300, 1.0);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.6, measVPG3K, 1.0);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -11.0, measVPG30K, 1.0);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVPG300K, 1.0);

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif

#if TEST_SETVOLTAGE_SETCURRENT
TEST(DeviceSetupSetVoltageSetCurrent)
{
    OpVar opVar(OpVar::Find("EnableSetVoltageSetCurrentTest"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping DeviceSetupSetVoltageMvMiTest" << endl;
        return;
    }

    PrintTestName();
    uniqueId = 300;
    int numPins(PG_12p5V.GetNumPins());
    int subNumPins(numPins/4);

    double maxExpectedVoltage(12);
    double maxIClamp(1.8e-3);
    double vForceTest300(0.15);
    double vForceTest3K(-0.6);
    double vForceTest30K(3.0);
    double vForceTest300K(-1.35);

    double maxExpectedCurrent(4e-3);
    double maxVClamp(11.5);
    double iForceTest300(0.5e-3);
    double iForceTest3K(-0.2e-3);
    double iForceTest30K(-0.367e-3);
    double iForceTest300K(-0.032e-3);

    {
        InputTaskData testData[] = {
            // taskEnum                                  , pins                      , value                     , rtv  ,  tc
            // ------------------------------------------, --------------------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG300_12p5V"             , FloatM(vForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG3K_12p5V"              , FloatM(vForceTest3K)      , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG300_12p5V+PG3K_12p5V"  , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG300_12p5V+PG3K_12p5V"  , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG300_12p5V+PG3K_12p5V"  , FloatM(-maxIClamp)        , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG30K_12p5V"             , FloatM(iForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300K_12p5V"            , FloatM(iForceTest300K)    , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG30K_12p5V+PG300K_12p5V", FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG30K_12p5V+PG300K_12p5V", FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG30K_12p5V+PG300K_12p5V", FloatM(-maxVClamp)        , false,   1 },
        };

        VI.Initialize(PG_12p5V);
        UTL_DeviceSetupStruct setup1(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300_12p5V));
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300_12p5V));
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_FORCE_V,    VI.GetForceType(PG300_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, VI.GetForceV(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, 12.5,    VI.GetForceVRange(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, maxIClamp,  VI.GetClampImax(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, -maxIClamp, VI.GetClampImin(PG300_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG3K_12p5V));
        VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG3K_12p5V));
        VERBOSE_CHECK_EQUAL(PG3K_12p5V,   VI_FORCE_V, VI.GetForceType(PG3K_12p5V));
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, 12.5,    VI.GetForceVRange(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, maxIClamp,  VI.GetClampImax(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -maxIClamp, VI.GetClampImin(PG3K_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG30K_12p5V));
        VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG30K_12p5V));
        VERBOSE_CHECK_EQUAL(PG30K_12p5V,   VI_FORCE_I, VI.GetForceType(PG30K_12p5V));
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K,     VI.GetForceI(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, maxVClamp,  VI.GetClampVmax(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -maxVClamp, VI.GetClampVmin(PG30K_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300K_12p5V));
        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300K_12p5V));
        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_FORCE_I,    VI.GetForceType(PG300K_12p5V));
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxVClamp,  VI.GetClampVmax(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -maxVClamp, VI.GetClampVmin(PG300K_12p5V), 1e-9);

        {
            FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
            FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;

            VI.InitializeMeasure(PG_12p5V);
            VI.SetMeasureSamples(PG_12p5V, 10);

            //Check force values
            VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
            VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
            VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , iForceTest30K);
            VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , iForceTest300K);

            VERBOSE_CHECK_CLOSE(PG300_12p5V, vForceTest300, measVResult300, 1e-1);
            VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG30K_12p5V, iForceTest30K, measIPG30K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIPG300K, 1e-1);

            VI.SetMeasureIRange(PG300_12p5V+PG3K_12p5V, 2.7e-3);
            VI.MeasureIAverage(PG300_12p5V,  measIPG300 , 0.5e-3);
            VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
            VI.MeasureVAverage(PG30K_12p5V, measVResult30K, -11.0);
            VI.MeasureVAverage(PG300K_12p5V, measVResult300K, -9.6);

            VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.5e-3, measIPG300, 1e-1);
            VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG30K_12p5V, -11.0, measVResult30K, 1);
            VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVResult300K, 1);
        }
        subTestHeader("Switch PG300_12p5V to SetCurrent and PG30K_12p5V to SetVoltage.");
        InputTaskData testData2[] = {
            // taskEnum                                  , pins          , value                     , rtv  ,  tc
            // ------------------------------------------, --------------, --------------------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG300_12p5V" , FloatM(iForceTest300)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG300_12p5V" , FloatM(maxExpectedCurrent), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG300_12p5V" , FloatM(maxVClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG300_12p5V" , FloatM(-maxVClamp)        , false,   1 },
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG30K_12p5V" , FloatM(vForceTest30K)     , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG30K_12p5V" , FloatM(maxExpectedVoltage), false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG30K_12p5V" , FloatM(maxIClamp)         , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG30K_12p5V" , FloatM(-maxIClamp)        , false,   1 },
        };

        UTL_DeviceSetupStruct setup2(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData2, ARRAY_SIZE(testData2)));
        UTLGenerateViDeviceSetupEvent(PG300_12p5V+PG30K_12p5V, setup2, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(PG300_12p5V+PG30K_12p5V, setup2, UTL_DeviceSetupTaskAction::EXECUTE);

        //check property caches
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300_12p5V));
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300_12p5V));
        VERBOSE_CHECK_EQUAL(PG300_12p5V, VI_FORCE_I,    VI.GetForceType(PG300_12p5V));
        VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, VI.GetForceI(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, maxVClamp,  VI.GetClampVmax(PG300_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300_12p5V, -maxVClamp, VI.GetClampVmin(PG300_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG3K_12p5V));
        VERBOSE_CHECK_EQUAL(PG3K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG3K_12p5V));
        VERBOSE_CHECK_EQUAL(PG3K_12p5V,   VI_FORCE_V, VI.GetForceType(PG3K_12p5V));
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K,     VI.GetForceV(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, 12.5,    VI.GetForceVRange(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, maxIClamp,  VI.GetClampImax(PG3K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG3K_12p5V, -maxIClamp, VI.GetClampImin(PG3K_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG30K_12p5V));
        VERBOSE_CHECK_EQUAL(PG30K_12p5V, VI_TO_DUT,       VI.GetConnectPath(PG30K_12p5V));
        VERBOSE_CHECK_EQUAL(PG30K_12p5V,   VI_FORCE_V, VI.GetForceType(PG30K_12p5V));
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K,     VI.GetForceV(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, 12.5,    VI.GetForceVRange(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, maxIClamp,  VI.GetClampImax(PG30K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG30K_12p5V, -maxIClamp, VI.GetClampImin(PG30K_12p5V), 1e-9);

        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_MODE_LOCAL, VI.GetConnectMode(PG300K_12p5V));
        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_TO_DUT,     VI.GetConnectPath(PG300K_12p5V));
        VERBOSE_CHECK_EQUAL(PG300K_12p5V, VI_FORCE_I,    VI.GetForceType(PG300K_12p5V));
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, VI.GetForceI(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxExpectedCurrent,    VI.GetForceIRange(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, maxVClamp,  VI.GetClampVmax(PG300K_12p5V), 1e-9);
        VERBOSE_CHECK_CLOSE(PG300K_12p5V, -maxVClamp, VI.GetClampVmin(PG300K_12p5V), 1e-9);

        {
            FloatM1D measVResult300, measVResult3K, measVResult30K, measVResult300K;
            FloatM1D measIPG300, measIPG3K, measIPG30K, measIPG300K;

            VI.InitializeMeasure(PG_12p5V);
            VI.SetMeasureSamples(PG_12p5V, 10);

            //check force values
            VI.MeasureIAverage(PG300_12p5V,  measIPG300 , iForceTest300);
            VI.MeasureVAverage(PG3K_12p5V, measVResult3K, vForceTest3K);
            VI.MeasureVAverage(PG30K_12p5V, measVResult30K, vForceTest30K);
            VI.MeasureIAverage(PG300K_12p5V,  measIPG300K , iForceTest300K);

            VERBOSE_CHECK_CLOSE(PG300_12p5V, iForceTest300, measIPG300, 1e-1);
            VERBOSE_CHECK_CLOSE(PG3K_12p5V, vForceTest3K, measVResult3K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG30K_12p5V, vForceTest30K, measVResult30K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG300K_12p5V, iForceTest300K, measIPG300K, 1e-1);

            //check measurements
            VI.SetMeasureIRange(PG3K_12p5V, 2.7e-3);
            VI.SetMeasureIRange(PG30K_12p5V, 1e-3);

            VI.MeasureVAverage(PG300_12p5V, measVResult300, vForceTest300);
            VI.MeasureIAverage(PG3K_12p5V,  measIPG3K , -0.2e-3);
            VI.MeasureIAverage(PG30K_12p5V,  measIPG30K , 0.5e-3);
            VI.MeasureVAverage(PG300K_12p5V, measVResult300K, -9.6);

            VERBOSE_CHECK_CLOSE(PG300_12p5V, 0.15, measVResult300, 1);
            VERBOSE_CHECK_CLOSE(PG3K_12p5V, -0.2e-3, measIPG3K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG30K_12p5V, 0.1e-3, measIPG30K, 1e-1);
            VERBOSE_CHECK_CLOSE(PG300K_12p5V, -9.6, measVResult300K, 1);

        }

        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup1, UTL_DeviceSetupTaskAction::CLEAR);
        UTLGenerateViDeviceSetupEvent(PG_12p5V, setup2, UTL_DeviceSetupTaskAction::CLEAR);
    }

}
#endif

#if TEST_REMOVESUPPLY
TEST(DeviceSetupRemoveSupply)
{
    PrintTestName();
    uniqueId = 400;

    DIGITAL.SetVol(PG_12p5V, 0.0_V);
    DIGITAL.SetVoh(PG_12p5V, 0.4_V);
    DIGITAL.SetIohIol(PG_12p5V, -2_mA, 2_mA, 0.2_V);
    DIGITAL.SetIohIol(PG3K_12p5V, -2_mA, 2_mA, -0.1_V);
    DIGITAL.SetIohIol(PG30K_12p5V, -2_mA, 2_mA, 1_V);
    DIGITAL.SetLoadMode(PG_12p5V,DIGITAL_LD_MODE_ACTIVE_LOAD);
    DIGITAL.Connect(PG_12p5V, DIGITAL_DCL_TO_DUT);

    VI.ForceV(PG_12p5V, 0.0);
    VI.Connect(PG_12p5V, VI_TO_DUT, VI_MODE_LOCAL);

    DigitalCmpStateM1D cmpState(PG_12p5V.GetNumPins());
    DigitalCmpStateM1D expState(PG_12p5V.GetNumPins());

    VI.ForceV(PG_12p5V, 0.5_V);
    expState = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(PG_12p5V, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG_12p5V, DIGITAL_CMP_STATE_HIGH, cmpState);
    {
        FloatM1D measVResult;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);
        VI.MeasureVAverage(PG_12p5V, measVResult,  0.5);
        VERBOSE_CHECK_CLOSE(PG_12p5V,  0.5, measVResult, 1e-1);
    }

    VI.ForceV(PG_12p5V, -0.5_V);
    expState = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(PG_12p5V, cmpState, expState);
    VERBOSE_CHECK_EQUAL(PG_12p5V, DIGITAL_CMP_STATE_LOW, cmpState);
    {
        FloatM1D measVResult;
        VI.InitializeMeasure(PG_12p5V);
        VI.SetMeasureSamples(PG_12p5V, 10);
        VI.MeasureVAverage(PG_12p5V, measVResult, -0.5);
        VERBOSE_CHECK_CLOSE(PG_12p5V, -0.5, measVResult, 1e-1);
    }

    InputTaskData testData[] = {
        // taskEnum                                  , pins          , value                     , rtv  ,  tc
        // ------------------------------------------, --------------, --------------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply      , "PG_12p5V"    , UTL_VOID                  , false,   1 },
    };

    setViState(PG300_12p5V , VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3); //state#1
    setViState(PG3K_12p5V  , VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5); //state#2
    setViState(PG30K_12p5V , VI_TO_DUT      , VI_MODE_LOCAL, VI_FORCE_V, 0, 12.5, 2e-3, -2e-3); //state#3
    setViState(PG300K_12p5V, VI_TO_DUT      , VI_MODE_LOCAL, VI_FORCE_I, 0, 4e-3, 12.5, -12.5); //state#4

    UTL_DeviceSetupStruct setup(BuildDeviceSetupStruct(uniqueId++, UTL_DeviceSetupTaskAction::PREP, 1, testData, ARRAY_SIZE(testData)));
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::EXECUTE);

    DigitalCmpStateM1D cmpState1(PG300_12p5V.GetNumPins());
    DigitalCmpStateM1D expState1(PG300_12p5V.GetNumPins());

    //PPMU disconnected and digital drivers re-engaged
    expState1 = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(PG300_12p5V, cmpState1, expState1);
    VERBOSE_CHECK_EQUAL(PG300_12p5V, DIGITAL_CMP_STATE_FLOAT, cmpState1);
    expState1 = DIGITAL_CMP_STATE_LOW;
    DIGITAL.ReadCompareState(PG3K_12p5V, cmpState1, expState1);
    VERBOSE_CHECK_EQUAL(PG3K_12p5V, DIGITAL_CMP_STATE_LOW, cmpState1);
    expState1 = DIGITAL_CMP_STATE_HIGH;
    DIGITAL.ReadCompareState(PG30K_12p5V, cmpState1, expState1);
    VERBOSE_CHECK_EQUAL(PG30K_12p5V, DIGITAL_CMP_STATE_HIGH, cmpState1);
    expState1 = DIGITAL_CMP_STATE_FLOAT;
    DIGITAL.ReadCompareState(PG300K_12p5V, cmpState1, expState1);
    VERBOSE_CHECK_EQUAL(PG300K_12p5V, DIGITAL_CMP_STATE_FLOAT, cmpState1);

    VI.Disconnect(PG_12p5V);
    DIGITAL.Disconnect(PG_12p5V, DIGITAL_DCL_TO_DUT);
    UTLGenerateViDeviceSetupEvent(PG_12p5V, setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif

