//-----------------------------------------------------------------------------
// Gx1PpmuDeviceSetupHUTLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/UTLDeviceSetupSupport.h"
#include "UNO_DeviceSetupEnums.h"
#include "unit_test/UnitTestDebug.h"
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter

#define ENABLE_CHANGE_VOLTAGE_CURRENT 0

using namespace LTXC::UT_DEBUG;

#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof(_arr[0]))

namespace {
    constexpr int MAX_LOOPS(3);
    constexpr int MAX_INNER_LOOPS(2);
    constexpr double DEFAULT_VOLTAGE(0.0);
    constexpr double DEFAULT_CURRENT(0.0);
    constexpr double DEFAULT_ICLAMP(0.0);
    constexpr double DEFAULT_VCLAMP(0.0);
    constexpr double MAX_VRANGE(5.6);
    constexpr double MAX_IRANGE(50.0e-3);
    constexpr double MAX_ICLAMP(75e-3);
    constexpr double MIN_ICLAMP(0.0);
    constexpr double MAX_VCLAMP(5.8);
    constexpr double MIN_VCLAMP(0.0);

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
    bool DisableModelDriverCalls = false;

    void UTLGenerateViDeviceSetupEvent(const PinML& pins, UTL_DeviceSetupStruct& deviceSetup, const UTL_DeviceSetupTaskAction& newAction)
    {
        static bool DoNotExecute = false;
        static UTL_PROPERTY_MANAGER *PMan = NULL;
        if (DoNotExecute)
            return;                         // previously did not find drivers installed as needed
        if ( PMan == NULL ) {
            PMan = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("gx1_ppmu");//UTL_GetSelfSufficientPropertyManager ("gx1_ppmu", UTL_DRIVER::UTL_DRIVER_MODEL_LEVELS);
            if (PMan == NULL) {
                std::cout << "Can't find property manager.\n";
                DoNotExecute = true;
                return;
            } // if (PMan == NULL)
        } // if ( PMan == NULL )
        if (DisableModelDriverCalls)
            return;
        deviceSetup.Action = newAction;
        PMan -> WriteProperty (VI_PR_DEVICE_SETUP, pins, deviceSetup);
    }

    struct InputTaskData {
        const UTL_DeviceSetupTaskEnum taskEnum;
        const char* pins;
        const BasicVar& value;
        const bool rtvFlag;
        const int tc;
    };

    UTL_DeviceSetupStruct BuildDeviceSetupStruct(int uId, int gTC, InputTaskData* data, int numData)
    {
        UTL_DeviceSetupStruct setup;
        setup.UniqueID = uId;
        setup.Action = UTL_DeviceSetupTaskAction::PREP;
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

    void setupPreCondition(const PinML& pins, const VI_CONNECT_PATH path, const VI_CONNECT_MODE mode, const VI_FORCE_TYPE type, const double forceValue)
    {
        if (VI_DISCONNECTED == path) {
            VI.Disconnect(pins);
        }
        else {
            VI.Connect(pins, VI_TO_DUT, mode);
        }

        if (VI_FORCE_V == type) {
            VI.ForceV(pins, forceValue);
        }
        else {
            VI.ForceI(pins, forceValue);
        }
        IMPORT_UT_CONTEXT();
        CHECK_EQUAL(path      , VI.GetConnectPath(pins));
        CHECK_EQUAL(type      , VI.GetForceType  (pins));
        CHECK_EQUAL(mode      , VI.GetConnectMode(pins));
        CHECK_CLOSE(forceValue, VI_FORCE_V == type ? VI.GetForceV(pins) : VI.GetForceI(pins), 1e-9);
    }

    const PinML PG750k("PG750k"), PG56k2("PG56k2"), PG4k7("PG4k7"), PG324("PG324");
    const PinML AllPG("PG750k+PG56k2+PG4k7+PG324");
    const DSSupplyConnectModeM REMOTE_MODE(DS_SupplyConnectMode::Remote);
    const DSSupplyConnectModeM LOCAL_MODE(DS_SupplyConnectMode::Local);
    const double ACCURACY(0.09);
    const double FI_RANGE_RESOLUTION_200UA(2e-6 * 2);
    uint64_t uniqueId(0);

    bool isFirstRun(true);

    //--------------------------------------------------------------------------------
    // This section is for resistors calibration
    //--------------------------------------------------------------------------------

    // these resistor values are calculated using the CalibrateResistors test and taking average of all
    // resistors of finger boards in the PPMU fixture.
    const double r_750k(750.826e3); // ideal 750k Ohms
    const double r_56k2(56.15e3);   // ideal 56k2 Ohms
    const double r_4k7(4.705e3);    // ideal 4k7 Ohms
    const double r_324(321.44);     // ideal 324 Ohms

    enum { r750k = 0, r56k2 = 1, r4k7 = 2, r324 = 3, sqaResSize = 4 };

    const char* sqaResPgs[sqaResSize] = { "PG750k", "PG56k2", "PG4k7", "PG324" };
    // The resistor values calculated by dividing a forced voltage by a measured current in the CalibrateResistors test.
    // They can be used for the actual resistor values (per site and per channel) in other tests.
    FloatM1D expectResistorM1Ds[sqaResSize];
    FloatM1D resistorM1Ds[sqaResSize];
    bool resistorCalFail(false);
    const double percent(0.10);   // 10% of expected measured value
    const double measDelay(10e-6); // 10us
    const int _sample(10);

    // setenv GX1PPMU_DEVICE_SETUP_HUT_DBG "CalibrateResistors ..."
    std::set<std::string> const & getDbgEnv() {
        static char * dbgEnvStr(::getenv("GX1PPMU_DEVICE_SETUP_HUT_DBG"));
        std::istringstream ss(dbgEnvStr != NULL ? std::string(dbgEnvStr) : std::string(""));
        std::string token;
        static std::set<std::string> dbgEnvSet;
        while(std::getline(ss, token, ' ')) {
            dbgEnvSet.insert(token);
        }
        return dbgEnvSet;
    }
}

TEST(LoadBoardCheck)
{
    PrintTestName();

    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture

    // initialize resistor values
    for (int resIdx = 0; resIdx < sqaResSize; ++resIdx) {

        // initiaize resistor default values
        PinML pins(sqaResPgs[resIdx]);
        FloatM1D resistorM1D(pins.GetNumPins());
        switch (resIdx) {
        case 0:
            resistorM1D = r_750k;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 1:
            resistorM1D = r_56k2;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 2:
            resistorM1D = r_4k7;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        case 3:
            resistorM1D = r_324;
            expectResistorM1Ds[resIdx] = resistorM1D;
            resistorM1Ds[resIdx] = resistorM1D;
            break;
        default:
            break;
        }
    }
}

TEST(CalibrateResistors)
{
    PrintTestName();

    bool const isDebug(getDbgEnv().count(std::string("CalibrateResistors")));

    OpVar opVar(OpVar::Find("EnaCalibrateResistors"));
    OpVar enableAll(OpVar::Find("EnableAll"));
    if (opVar.Valid() && (opVar.GetContent().GetBoolValue() == false && enableAll.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping CalibrateResistors" << endl;
        return;
    }

    const PinML pins(AllPG);
#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().enableLog();
#endif

    TMResultM testResult(TM_PASS);
    TMResultM localResult(TM_PASS);

    const double resExpects[sqaResSize] = { r_750k, r_56k2, r_4k7, r_324};
    const double vForces   [sqaResSize] = { 5.6, 5.6, 5.6, 5.6 };
    const double vRanges   [sqaResSize] = { 5.6, 5.6, 5.6, 5.6 };
    const double miRanges  [sqaResSize] = { 2.0e-5, 2.0e-4, 2.0e-3, 5.0e-2 }; // 20uA, 200uA, 2mA, 50mA

    DatalogFilterS savedDlogFilter(TestProg.GetDatalogFilter());
    if (savedDlogFilter == DATALOG_FILTER_OFF) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    }

    IntS dlogMinorID = 1000;

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VRANGE, MAX_ICLAMP);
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
        VI.Connect(resPins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Force(resPins, VI_FORCE_V, 0.0, vRange, MAX_ICLAMP);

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
        CHECK_EQUAL(10, unsignedResults);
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
        CHECK_EQUAL(10, unsignedResults);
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
        CHECK_EQUAL(10, unsignedResults);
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
        CHECK_EQUAL(10, unsignedResults);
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
        VI.Disconnect(resPins);

        dlogMinorID += 10;
    }

    if (isDebug)
        std::cout << std::endl;

    VI.Disconnect(pins);

    if (testResult != TM_PASS)
        resistorCalFail = true;
    TestProg.SetDatalogFilter(savedDlogFilter);


#if SIM_TRACE_DBG
    LTXC::Core::TesterBusIf().disableLog();
#endif
} // end of TEST(CalibrateResistors)

TEST(SetupInfo)
{
    PrintTestName();

    displayPins("AllPins");
}

TEST(DeviceSetupSetVoltageMvMiTest)
{
    PrintTestName();

    uniqueId = 0;

    subTestHeader("State transition from state#5 to state#7");
    {
        InputTaskData testData1[] = {
            // taskEnum                                  , pins                       , value         , rtv  ,  tc
            // ------------------------------------------, ---------------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG750k+PG56k2+PG4k7+PG324", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG750k+PG56k2+PG4k7+PG324", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG750k+PG56k2+PG4k7+PG324", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PinML("PG750k+PG56k2+PG4k7+PG324"), VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_FORCE_V   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6          , VI.GetForceV(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 5.8          , VI.GetForceVRange(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 75e-3        , VI.GetClampImax(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, -75e-3       , VI.GetClampImin(AllPG), 1e-9));

        FloatM1D measVResult;
        VI.InitializeMeasure(AllPG);
        VI.MeasureVAverage(AllPG, measVResult, 1.6);
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6, measVResult, 1e-1));

        FloatM1D measIPG750k, measIPG56k2, measIPG4k7, measIPG324;
        VI.MeasureIAverage(PG4k7,  measIPG4k7 , 0.3404e-3);
        VI.MeasureIAverage(PG324,  measIPG324 , 4.938e-3);

        VI.SetMeasureIRange(PG750k+PG56k2, 200_uA);
        VI.MeasureIAverage(PG750k, measIPG750k, 0.002e-3);
        VI.MeasureIAverage(PG56k2, measIPG56k2, 0.0284e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, 0.002e-3 , measIPG750k, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG56k2, 0.0284e-3, measIPG56k2, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG4k7,  0.3404e-3, measIPG4k7 , 1e-4));
        CHECK(UT_DEBUG::checkClose(PG324,  4.938e-3 , measIPG324 , 1e-3));

        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#6 to state#7");
    {
        InputTaskData testData1[] = {
            // taskEnum                                  , pins                       , value         , rtv  ,  tc
            // ------------------------------------------, ---------------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG750k+PG56k2+PG4k7+PG324", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG750k+PG56k2+PG4k7+PG324", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG750k+PG56k2+PG4k7+PG324", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PinML("PG750k+PG56k2+PG4k7+PG324"), VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_FORCE_V   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6          , VI.GetForceV(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 5.8          , VI.GetForceVRange(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 75e-3        , VI.GetClampImax(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, -75e-3       , VI.GetClampImin(AllPG), 1e-9));

        FloatM1D measVResult;
        VI.InitializeMeasure(AllPG);
        VI.MeasureVAverage(AllPG, measVResult, 1.6);
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6, measVResult, 1e-1));

        FloatM1D measIPG750k, measIPG56k2, measIPG4k7, measIPG324;
        VI.MeasureIAverage(PG4k7,  measIPG4k7 , 0.3404e-3);
        VI.MeasureIAverage(PG324,  measIPG324 , 4.938e-3);

        VI.SetMeasureIRange(PG750k+PG56k2, 200_uA);
        VI.MeasureIAverage(PG750k, measIPG750k, 0.002e-3);
        VI.MeasureIAverage(PG56k2, measIPG56k2, 0.0284e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, 0.002e-3 , measIPG750k, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG56k2, 0.0284e-3, measIPG56k2, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG4k7,  0.3404e-3, measIPG4k7 , 1e-4));
        CHECK(UT_DEBUG::checkClose(PG324,  4.938e-3 , measIPG324 , 1e-3));

        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }

    subTestHeader("State transition from state#8 to state#7");
    {
        InputTaskData testData1[] = {
            // taskEnum                                  , pins                       , value         , rtv  ,  tc
            // ------------------------------------------, ---------------------------, --------------, -----, ---
            { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG750k+PG56k2+PG4k7+PG324", FloatM(1.6)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG750k+PG56k2+PG4k7+PG324", FloatM(3.9)   , false,   1 },
            { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(75_mA)  , false,   1 },
            { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG4k7+PG324+PG750k+PG56k2", FloatM(-75_mA) , false,   1 },
            { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG750k+PG56k2+PG4k7+PG324", LOCAL_MODE    , false,   1 },
        };

        setupPreCondition(PinML("PG750k+PG56k2+PG4k7+PG324"), VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_FORCE_V   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG, VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6          , VI.GetForceV(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 5.8          , VI.GetForceVRange(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, 75e-3        , VI.GetClampImax(AllPG), 1e-9));
        CHECK(UT_DEBUG::checkClose(AllPG, -75e-3       , VI.GetClampImin(AllPG), 1e-9));

        FloatM1D measVResult;
        VI.InitializeMeasure(AllPG);
        VI.MeasureVAverage(AllPG, measVResult, 1.6);
        CHECK(UT_DEBUG::checkClose(AllPG, 1.6, measVResult, 1e-1));

        FloatM1D measIPG750k, measIPG56k2, measIPG4k7, measIPG324;
        VI.MeasureIAverage(PG4k7,  measIPG4k7 , 0.3404e-3);
        VI.MeasureIAverage(PG324,  measIPG324 , 4.938e-3);

        VI.SetMeasureIRange(PG750k+PG56k2, 200_uA);
        VI.MeasureIAverage(PG750k, measIPG750k, 0.002e-3);
        VI.MeasureIAverage(PG56k2, measIPG56k2, 0.0284e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, 0.002e-3 , measIPG750k, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG56k2, 0.0284e-3, measIPG56k2, 1e-6));
        CHECK(UT_DEBUG::checkClose(PG4k7,  0.3404e-3, measIPG4k7 , 1e-4));
        CHECK(UT_DEBUG::checkClose(PG324,  4.938e-3 , measIPG324 , 1e-3));

        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    }
}
#if ENABLE_CHANGE_VOLTAGE_CURRENT
TEST(DeviceSetupChangeVoltageMvMiTest)
{
    PrintTestName();

    uniqueId = 100;
    const double vForce(5.66);
    const double resistorVal_750k(resistorM1Ds[r750k][*ActiveSites.Begin()][0]);
    const double resistorVal_56k2(resistorM1Ds[r56k2][*ActiveSites.Begin()][0]);
    const double resistorVal_4k7 (resistorM1Ds[r4k7][*ActiveSites.Begin()][0]);
    const double resistorVal_324 (resistorM1Ds[r324][*ActiveSites.Begin()][0]);

    InputTaskData testData1[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::ChangeVoltage     , "PG750k+PG56k2+PG4k7+PG324", FloatM(vForce), false,  1 },
    };

    InputTaskData testData2[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "PG750k+PG56k2+PG4k7+PG324" , FloatM(15_mA)  , false,  1 },
    };

    setupPreCondition(PinML("PG750k+PG56k2+PG4k7+PG324"), VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 1.2);

    // Test
    UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(AllPG, VI_TO_DUT    , VI.GetConnectPath(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG, VI_FORCE_V   , VI.GetForceType(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG, VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
    CHECK(UT_DEBUG::checkClose(AllPG, vForce       , VI.GetForceV(AllPG), 1e-9));
    CHECK(UT_DEBUG::checkClose(AllPG, 5.8          , VI.GetForceVRange(AllPG), 1e-9));

    FloatM1D measVResult;
    VI.InitializeMeasure(AllPG);
    VI.MeasureVAverage(AllPG, measVResult, vForce);
    CHECK(UT_DEBUG::checkClose(AllPG, vForce, measVResult, vForce * ACCURACY));

    FloatM1D measIPG750k, measIPG56k2, measIPG4k7, measIPG324;
    VI.SetSamplesAverageCount(AllPG, 16);
    VI.SetMeasureIRange(PG4k7, 2_mA);
    VI.SetMeasureIRange(PG750k+PG56k2, 200_uA);
    VI.MeasureIAverage(PG4k7,  measIPG4k7 , vForce / resistorVal_4k7);
    VI.MeasureIAverage(PG324,  measIPG324 , vForce / resistorVal_324);
    VI.MeasureIAverage(PG750k, measIPG750k, vForce / resistorVal_750k);
    VI.MeasureIAverage(PG56k2, measIPG56k2, vForce / resistorVal_56k2);
    CHECK(UT_DEBUG::checkClose(PG750k, vForce / resistorVal_750k , measIPG750k, vForce / resistorVal_750k * ACCURACY + FI_RANGE_RESOLUTION_200UA));
    CHECK(UT_DEBUG::checkClose(PG56k2, vForce / resistorVal_56k2, measIPG56k2, vForce / resistorVal_56k2 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG4k7,  vForce / resistorVal_4k7 , measIPG4k7 , vForce / resistorVal_4k7 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG324,  vForce / resistorVal_324, measIPG324 , vForce / resistorVal_324 * ACCURACY));

    // Test
    UTL_DeviceSetupStruct testData2Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData2, ARRAY_SIZE(testData2));
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    FloatM1D measIPG324WithHalfClamp;
    VI.MeasureIAverage(PG324, measIPG324WithHalfClamp, 4e-3);
    CHECK(UT_DEBUG::checkClose(PG324, 4e-3, measIPG324WithHalfClamp, 4e-3 * ACCURACY));

    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif
TEST(DeviceSetupSetCurrentMvMiTest)
{
    PrintTestName();

    const double IFORCE_750k(7.45e-6);
    const double IFORCE_56k2(50e-6);
    const double resistorVal_750k(resistorM1Ds[r750k][*ActiveSites.Begin()][0]);
    const double resistorVal_56k2(resistorM1Ds[r56k2][*ActiveSites.Begin()][0]);
    const double VEXPECTED_750k(resistorVal_750k * IFORCE_750k);
    const double VEXPECTED_56k2(resistorVal_56k2 * IFORCE_56k2);
    uniqueId = 200;

    InputTaskData testData1[] = {
        // taskEnum                                  , pins                       , value              , rtv  ,  tc
        // ------------------------------------------, ---------------------------, -------------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG4k7+PG324"              , FloatM(300_uA)      , false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG750k"                   , FloatM(IFORCE_750k), false,   1 },
        { UTL_DeviceSetupTaskEnum::SetCurrent        , "PG56k2"                   , FloatM(IFORCE_56k2), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG4k7+PG324"              , FloatM(2_mA)        , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG750k+PG56k2"            , FloatM(200_uA)      , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(3_V)         , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(0_V)         , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG750k+PG56k2+PG4k7+PG324", LOCAL_MODE         , false,   1 },
    };
    UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);

    subTestHeader("State transition from state#5 to state#8");
    {
        setupPreCondition(AllPG, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_FORCE_I   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 300e-6       , VI.GetForceI(PG4k7+PG324), 300e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 2e-3         , VI.GetForceIRange(PG4k7+PG324), 2e-3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k       , IFORCE_750k  , VI.GetForceI(PG750k), IFORCE_750k * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG56k2       , IFORCE_56k2  , VI.GetForceI(PG56k2), IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k+PG56k2, 200e-6       , VI.GetForceIRange(PG750k+PG56k2), 200e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 3            , VI.GetClampVmax(AllPG), 3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 0            , VI.GetClampVmin(AllPG), 0 * ACCURACY));

        FloatM1D measI750k, measI56k2, measI4k7And324;
        VI.InitializeMeasure(AllPG);
        VI.SetMeasureIRange(PG750k+PG56k2, 200e-6);
        VI.SetMeasureIRange(PG4k7+PG324, 2_mA);
        VI.MeasureIAverage(PG750k, measI750k, IFORCE_750k);
        VI.MeasureIAverage(PG56k2, measI56k2, IFORCE_56k2);
        VI.MeasureIAverage(PG4k7+PG324, measI4k7And324, 300e-6);
        CHECK(UT_DEBUG::checkClose(PG750k, IFORCE_750k, measI750k, IFORCE_750k * ACCURACY + FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, IFORCE_56k2, measI56k2, IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324, 300e-6, measI4k7And324, 300e-6 * ACCURACY));

        FloatM1D measVPG750k, measVPG56k2, measVPG4k7, measVPG324;
        VI.MeasureVAverage(PG750k, measVPG750k, VEXPECTED_750k);
        VI.MeasureVAverage(PG56k2, measVPG56k2, VEXPECTED_56k2);
        VI.MeasureVAverage(PG4k7,  measVPG4k7 , 1.41);
        VI.MeasureVAverage(PG324,  measVPG324 , 97.2e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, VEXPECTED_750k, measVPG750k, VEXPECTED_750k * ACCURACY + resistorVal_750k * FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, VEXPECTED_56k2, measVPG56k2, VEXPECTED_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7,  1.41   , measVPG4k7 , 1.41 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG324,  97.2e-3, measVPG324 , 97.2e-3 * ACCURACY));
    }

    subTestHeader("State transition from state#6 to state#8");
    {
        setupPreCondition(AllPG, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 0);

        // Test
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_FORCE_I   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 300e-6       , VI.GetForceI(PG4k7+PG324), 300e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 2e-3         , VI.GetForceIRange(PG4k7+PG324), 2e-3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k       , IFORCE_750k  , VI.GetForceI(PG750k), IFORCE_750k * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG56k2       , IFORCE_56k2  , VI.GetForceI(PG56k2), IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k+PG56k2, 200e-6       , VI.GetForceIRange(PG750k+PG56k2), 200e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 3            , VI.GetClampVmax(AllPG), 3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 0            , VI.GetClampVmin(AllPG), 0 * ACCURACY));

        FloatM1D measI750k, measI56k2, measI4k7And324;
        VI.InitializeMeasure(AllPG);
        VI.SetMeasureIRange(PG750k+PG56k2, 200e-6);
        VI.MeasureIAverage(PG750k, measI750k, IFORCE_750k);
        VI.MeasureIAverage(PG56k2, measI56k2, IFORCE_56k2);
        VI.SetMeasureIRange(PG4k7+PG324, 2_mA);
        VI.MeasureIAverage(PG4k7+PG324, measI4k7And324, 300e-6);
        CHECK(UT_DEBUG::checkClose(PG750k, IFORCE_750k, measI750k, IFORCE_750k * ACCURACY + FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, IFORCE_56k2, measI56k2, IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324, 300e-6, measI4k7And324, 300e-6 * ACCURACY));

        FloatM1D measVPG750k, measVPG56k2, measVPG4k7, measVPG324;
        VI.MeasureVAverage(PG750k, measVPG750k, VEXPECTED_750k);
        VI.MeasureVAverage(PG56k2, measVPG56k2, VEXPECTED_56k2);
        VI.MeasureVAverage(PG4k7,  measVPG4k7 , 1.41);
        VI.MeasureVAverage(PG324,  measVPG324 , 97.2e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, VEXPECTED_750k, measVPG750k, VEXPECTED_750k * ACCURACY + resistorVal_750k * FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, VEXPECTED_56k2, measVPG56k2, VEXPECTED_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7,  1.41   , measVPG4k7 , 1.41 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG324,  97.2e-3, measVPG324 , 97.2e-3 * ACCURACY));
    }

    subTestHeader("State transition from state#7 to state#8");
    {
        setupPreCondition(AllPG, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_V, 0);

        // Test
        UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

        // Verify
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_TO_DUT    , VI.GetConnectPath(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_FORCE_I   , VI.GetForceType(AllPG)));
        CHECK(UT_DEBUG::checkEqual(AllPG        , VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 300e-6       , VI.GetForceI(PG4k7+PG324), 300e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , 2e-3         , VI.GetForceIRange(PG4k7+PG324), 2e-3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k       , IFORCE_750k  , VI.GetForceI(PG750k), IFORCE_750k * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG56k2       , IFORCE_56k2  , VI.GetForceI(PG56k2), IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG750k+PG56k2, 200e-6       , VI.GetForceIRange(PG750k+PG56k2), 200e-6 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 3            , VI.GetClampVmax(AllPG), 3 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(AllPG        , 0            , VI.GetClampVmin(AllPG), 0 * ACCURACY));

        FloatM1D measI750k, measI56k2, measI4k7And324;
        VI.InitializeMeasure(AllPG);
        VI.SetMeasureIRange(PG750k+PG56k2, 200e-6);
        VI.MeasureIAverage(PG750k, measI750k, IFORCE_750k);
        VI.MeasureIAverage(PG56k2, measI56k2, IFORCE_56k2);
        VI.SetMeasureIRange(PG4k7+PG324, 2_mA);
        VI.MeasureIAverage(PG4k7+PG324, measI4k7And324, 300e-6);
        CHECK(UT_DEBUG::checkClose(PG750k, IFORCE_750k, measI750k, IFORCE_750k * ACCURACY + FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, IFORCE_56k2, measI56k2, IFORCE_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7+PG324, 300e-6, measI4k7And324, 300e-6 * ACCURACY));

        FloatM1D measVPG750k, measVPG56k2, measVPG4k7, measVPG324;
        VI.MeasureVAverage(PG750k, measVPG750k, VEXPECTED_750k);
        VI.MeasureVAverage(PG56k2, measVPG56k2, VEXPECTED_56k2);
        VI.MeasureVAverage(PG4k7,  measVPG4k7 , 1.41);
        VI.MeasureVAverage(PG324,  measVPG324 , 97.2e-3);
        CHECK(UT_DEBUG::checkClose(PG750k, VEXPECTED_750k, measVPG750k, VEXPECTED_750k * ACCURACY + resistorVal_750k * FI_RANGE_RESOLUTION_200UA));
        CHECK(UT_DEBUG::checkClose(PG56k2, VEXPECTED_56k2, measVPG56k2, VEXPECTED_56k2 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG4k7,  1.41   , measVPG4k7 , 1.41 * ACCURACY));
        CHECK(UT_DEBUG::checkClose(PG324,  97.2e-3, measVPG324 , 97.2e-3 * ACCURACY));
    }

    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
}

#if ENABLE_CHANGE_VOLTAGE_CURRENT
TEST(DeviceSetupChangeCurrentMvMiTest)
{
    PrintTestName();

    uniqueId = 300;
    double iForce(190e-6);
    double iF56k2(50e-6);
    double iF750k(7.45e-6);
    const double resistorVal_750k(resistorM1Ds[r750k][*ActiveSites.Begin()][0]);
    const double resistorVal_56k2(resistorM1Ds[r56k2][*ActiveSites.Begin()][0]);
    const double resistorVal_4k7 (resistorM1Ds[r4k7][*ActiveSites.Begin()][0]);
    const double resistorVal_324 (resistorM1Ds[r324][*ActiveSites.Begin()][0]);

    InputTaskData testData1[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(5.8_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(0)V)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PG4k7+PG324"              , FloatM(iForce), false,   1 },
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PG750k"                   , FloatM(iF750k), false,   1 },
        { UTL_DeviceSetupTaskEnum::ChangeCurrent     , "PG56k2"                   , FloatM(iF56k2), false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "PG4k7+PG324+PG750k+PG56k2", FloatM(200e-6), false,   1 }
    };

    InputTaskData testData2[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(3.0_V) , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage , "PG4k7+PG324+PG750k+PG56k2", FloatM(0_V)   , false,   1 },
    };

    setupPreCondition(AllPG, VI_TO_DUT, VI_MODE_LOCAL, VI_FORCE_I, 300e-6);

    // Test
    UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_TO_DUT    , VI.GetConnectPath(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_FORCE_I   , VI.GetForceType(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_MODE_LOCAL, VI.GetConnectMode(AllPG)));
    CHECK(UT_DEBUG::checkClose(PG4k7+PG324  , iForce       , VI.GetForceI(PG4k7+PG324), iForce * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG750k       , iF750k       , VI.GetForceI(PG750k), iF750k * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG56k2       , iF56k2       , VI.GetForceI(PG56k2), iF56k2 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(AllPG        , 5.8          , VI.GetClampVmax(AllPG), 3 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(AllPG        , 0            , VI.GetClampVmin(AllPG), 0 * ACCURACY));

    FloatM1D measIResult, measI750k, measI56k2;
    VI.InitializeMeasure(AllPG);
    VI.SetMeasureIRange(AllPG, 200e-6);
    VI.SetSamplesAverageCount(AllPG, 16);
    VI.MeasureIAverage(PG4k7+PG324, measIResult, iForce);
    VI.MeasureIAverage(PG750k, measI750k, iF750k);
    VI.MeasureIAverage(PG56k2, measI56k2, iF56k2);
    CHECK(UT_DEBUG::checkClose(PG4k7+PG324, iForce, measIResult, iForce * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG56k2     , iF56k2, measI56k2  , iF56k2 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG750k     , iF750k, measI750k  , iF750k * ACCURACY + FI_RANGE_RESOLUTION_200UA));

    FloatM1D measVPG750k, measVPG56k2, measVPG4k7, measVPG324;
    VI.MeasureVAverage(PG750k, measVPG750k, iF750k * resistorVal_750k);
    VI.MeasureVAverage(PG56k2, measVPG56k2, iF56k2 * resistorVal_56k2 );
    VI.MeasureVAverage(PG4k7,  measVPG4k7 , iForce * resistorVal_4k7);
    VI.MeasureVAverage(PG324,  measVPG324 , iForce * resistorVal_324);
    CHECK(UT_DEBUG::checkClose(PG750k, iF750k * resistorVal_750k , measVPG750k, iF750k * resistorVal_750k * ACCURACY + FI_RANGE_RESOLUTION_200UA * resistorVal_750k));
    CHECK(UT_DEBUG::checkClose(PG56k2, iF56k2 * resistorVal_56k2 , measVPG56k2, iF56k2 * resistorVal_56k2 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG4k7,  iForce * resistorVal_4k7  , measVPG4k7 , iForce * resistorVal_4k7 * ACCURACY));
    CHECK(UT_DEBUG::checkClose(PG324,  iForce * resistorVal_324  , measVPG324 , iForce * resistorVal_324 * ACCURACY));

    // Test
    UTL_DeviceSetupStruct testData2Setup(BuildDeviceSetupStruct(uniqueId++, 1, testData2, ARRAY_SIZE(testData2)));
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    //Verify
    FloatM1D measVPG750kWithFullClamp;
    VI.MeasureVAverage(PG750k, measVPG750kWithFullClamp,  3.0);
    CHECK(UT_DEBUG::checkClose(PG750k, 3.0, measVPG750kWithFullClamp, 3.0 * ACCURACY + FI_RANGE_RESOLUTION_200UA * resistorVal_750k));

    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}
#endif
TEST(DeviceSetupRemoveSupplyTest)
{
    PrintTestName();

    const double IFORCE_750k(7.45e-6);
    const double resistorVal_750k(resistorM1Ds[r750k][*ActiveSites.Begin()][0]);
    const double resistorVal_56k2(resistorM1Ds[r56k2][*ActiveSites.Begin()][0]);
    const double VEXPECTED_750k(resistorVal_750k * IFORCE_750k);
    const double VEXPECTED_56k2(resistorVal_56k2 * IFORCE_750k);
    uniqueId = 400;

    InputTaskData testData1[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::RemoveSupply      , "PG4k7+PG324+PG750k+PG56k2", FloatM(300_uA) , false,   1 },
    };

    setupPreCondition(PG750k, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 1.6);
    setupPreCondition(PG56k2, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_I, 300e-6);
    setupPreCondition(PG4k7 , VI_TO_DUT      , VI_MODE_LOCAL, VI_FORCE_I, 300e-6);
    setupPreCondition(PG324 , VI_TO_DUT      , VI_MODE_LOCAL, VI_FORCE_V, 1.6);

    // Test
    UTL_DeviceSetupStruct testData1Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData1, ARRAY_SIZE(testData1));
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Verify
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_DISCONNECTED, VI.GetConnectPath(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_FORCE_V     , VI.GetForceType(AllPG)));
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_MODE_LOCAL  , VI.GetConnectMode(AllPG)));

    FloatM1D measVResult;
    VI.MeasureVAverage(AllPG, measVResult, 0);
    CHECK(UT_DEBUG::checkClose(AllPG, 0, measVResult, 10e-2));

    // Use SetVoltage to cause the Connect to happen 
    InputTaskData testData2[] = {
        // taskEnum                                  , pins                       , value         , rtv  ,  tc
        // ------------------------------------------, ---------------------------, --------------, -----, ---
        { UTL_DeviceSetupTaskEnum::SetVoltage        , "PG750k+PG56k2+PG4k7+PG324", FloatM(0)     , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "PG750k+PG56k2+PG4k7+PG324", FloatM(3.9)   , false,   1 },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent , "PG750k+PG56k2+PG4k7+PG324", FloatM(75_mA)  , false,   1 },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent , "PG750k+PG56k2+PG4k7+PG324", FloatM(-75_mA) , false,   1 },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode , "PG750k+PG56k2+PG4k7+PG324", LOCAL_MODE    , false,   1 },
    };

    // Test
    UTL_DeviceSetupStruct testData2Setup = BuildDeviceSetupStruct(uniqueId++, 1, testData2, ARRAY_SIZE(testData1));
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::PREP);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::EXECUTE);

    // Disconnect the VI
    setupPreCondition(AllPG, VI_DISCONNECTED, VI_MODE_LOCAL, VI_FORCE_V, 0);
    CHECK(UT_DEBUG::checkEqual(AllPG        , VI_DISCONNECTED, VI.GetConnectPath(AllPG)));

    UTLGenerateViDeviceSetupEvent(AllPG, testData1Setup, UTL_DeviceSetupTaskAction::CLEAR);
    UTLGenerateViDeviceSetupEvent(AllPG, testData2Setup, UTL_DeviceSetupTaskAction::CLEAR);
}

