////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2018
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"

//-----------------------------------------------------------------------------
namespace {
    const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix
    const bool isVTAP(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");

    //--------------------------------------------------------------------------
    // Test Constants
    //--------------------------------------------------------------------------
    const double MAX_CURRENT(0.3);   // +300 mA
    const double MAX_ICLAMP(0.3);    // +300 mA

    unsigned int const trigSamples(4);

    PinML const sysTrigOutPin("sysTrigOut12");
    PinML const sysTrigInPin("sysTrigIn12");
    StringS const SyncDataSeq("SyncDataSeq");
    StringS const SyncCpuGen("SyncCpuGen");

    BoolM1D boolM1DFalse(sysTrigInPin.GetNumPins(), false);
    BoolM1D boolM1DTrue(sysTrigInPin.GetNumPins(), true);

    //--------------------------------------------------------------------------
    // Test Helpers
    //--------------------------------------------------------------------------

    //--------------------------------------------------------------------------
    bool IsSim() {
        static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
        return isSim;
    }

    //--------------------------------------------------------------------------
    bool IsDMD()
    {
        static bool isDMD = LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("DMD") == false;
        return isDMD;
    }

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
    public:
        TestMsg(const std::string &test) : _test(test) {
            std::cout << "-----------------------------" << std::endl;
            std::cout << "Entering TEST(" << _test << ")" << std::endl;
        }

        ~TestMsg() {
            std::cout << "Exiting  TEST(" << _test << ")" << std::endl;
            std::cout << "-----------------------------" << std::endl;
        }
    };

    //--------------------------------------------------------------------------
    bool DebugTriggers()
    {
        static bool debugTriggers(getenv("DEBUG_TRIGGERS") != NULL);
        return debugTriggers;
    }

    //--------------------------------------------------------------------------
    void DisplayEventConfig(int line)
    {
        std::cout << "-- DisplayEventConfig line " << line << std::endl;
        LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
    }

    //--------------------------------------------------------------------------
    void DisplayEvents(int line)
    {
        std::cout << "-- displayEvents line " << line << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //----------------------------------------------------------------------------
    class KillCout
    {
    public:
        KillCout() { std::cout.setstate(std::ios_base::badbit); }
        ~KillCout() { std::cout.clear(); }
    };

    //----------------------------------------------------------------------------
    void ClearEvents()
    {
        KillCout kc;
        LTXC::Core::TesterBusIf().displayEvents(std::cout);
    }

    //----------------------------------------------------------------------------
    void Breakpoint (const char* BPName, StringS const BurstName)
    {
        if (RunTime.BreakpointActive(BPName)) { 
            StringS UserStr = "At Breakpoint: "; 
            UserStr += BPName; 
            UserStr += " for Burst ";
            UserStr += BurstName; 
            RunTime.Breakpoint(BPName, UserStr); 
        }
    }

    //----------------------------------------------------------------------------
    // This class is meant to replace triggers sent out from 
    // a digital pattern execution.
    class TriggerGenerator
    {
    public:
        TriggerGenerator(PinML const &trOut, PinML const &trIn, StringS const &syncRef = UTL_VOID) :
            trOut(trOut), isSyncRef(syncRef.Length() > 0) {
            if (isSyncRef) {
                SYS.ConnectSyncRef(trOut, syncRef);
                SYS.ConnectSyncRef(trIn, syncRef);
            }
            if (!IsDMD()) {   // Data sequencer not supported on DMD testers
                PinML pin1("pin1"); // need a real pin to create a HW data sequencer
                std::stringstream ss;
                ss << "Slot" << (*pin1.Begin()).GetSlotNumber()[ActiveSites.Begin().GetValue()];
                LTXC::Core::Resource slotResource(ss.str());
                LTXC::Core::RegisterBus &regBus(slotResource.getInstrument().getRegisterBusByIndex(2));
                LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

                // Create data sequence with same timing as original PatternBurst1
                SEQ.SetTimeout(0.5);

                {
                    SEQ.BeginRecording(StringS("PatternBurst1"));

                    LTXC::Core::Register &reg(hwc.getRegister());
                    reg.setRegisterBus(regBus); // This will allocate the HW data sequencer

                    SEQ.Wait(2.5e-3); 
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(1.0e-3); 
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(1.0e-3); 
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(1.0e-3); 
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(1.0e-3); 
                    SEQ.EndRecording();
                }

                {
                    SEQ.BeginRecording(StringS("PatternBurstWithQuickSecondAndFourthTriggers"));

                    LTXC::Core::Register &reg(hwc.getRegister());
                    reg.setRegisterBus(regBus); // This will allocate the HW data sequencer

                    SEQ.Wait(10.0e-3); // delay before first trigger
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(0.2e-3);  // 2nd trigger occurs during 1st data acquisition and is ignored
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(20.0e-3); // 3rd trigger occurs after first acquisition has completed
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(0.2e-3);  // 4th trigger occurs during 2nd data acquisition and is ignored
                    SYS.GenerateTrigger(trOut);
                    SEQ.Wait(10.0e-3); // delay after last trigger
                    SEQ.EndRecording();
                }
            }
        }

        ~TriggerGenerator()
        {
            if (isSyncRef) {
                SYS.DisconnectSyncRef(trOut);
                SYS.DisconnectSyncRef(trIn);
            }
            if (!IsDMD())
                SEQ.DeleteAll();
        }

        bool Run(const StringS &burstName) {
            bool timedOut(false);
            if (!IsDMD()) {   // Data sequencer not supported on DMD testers
                SEQ.SetTimeout(1.0);
                SEQ.Start(StringS(burstName));
                timedOut = SEQ.Wait();
                SEQ.Stop();
            }
            else if(burstName == "PatternBurst1") {
                TIME.Wait(2.5e-3);
                SYS.GenerateTrigger(trOut);
                TIME.Wait(1.0e-3);
                SYS.GenerateTrigger(trOut);
                TIME.Wait(1.0e-3);
                SYS.GenerateTrigger(trOut);
                TIME.Wait(1.0e-3);
                SYS.GenerateTrigger(trOut);
                TIME.Wait(1.0e-3);
            }
            else if(burstName == "PatternBurstWithQuickSecondAndFourthTriggers") {
                TIME.Wait(10.0e-3); // delay before first trigger
                SYS.GenerateTrigger(trOut);
                TIME.Wait(0.2e-3);  // 2nd trigger occurs during 1st data acquisition and is ignored
                SYS.GenerateTrigger(trOut);
                TIME.Wait(20.0e-3); // 3rd trigger occurs after first acquisition has completed
                SYS.GenerateTrigger(trOut);
                TIME.Wait(0.2e-3);  // 4th trigger occurs during 2nd data acquisition and is ignored
                SYS.GenerateTrigger(trOut);
                TIME.Wait(10.0e-3); // delay after last trigger
            }
            return timedOut;
        }
    private:
        PinML const trOut, trIn;
        bool const isSyncRef;
    };
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
}

//----------------------------------------------------------------------------
// Test the Measure Rountines: force voltage and measure voltage with Sync trigger
TEST(VFVMSyncTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    ClearEvents();

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq"); // For NormEv triggers (SPR188966)
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
    StringS BurstName("PatternBurst1");

    double patternPeriod = 0.1e-6;
    enum { vforceSize = 4, measMethodSize = 2, trigTypeSize = 2};
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 14.0 };
    double vfRanges[vforceSize] =       { 2.0, 2.0, 6.0, 20.0 };
    double vmRanges[vforceSize] =       { 2.0, 2.0, 6.0, 20.0 };
    VI_MEASURE_MODE measModes[vforceSize] = {
        VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[vforceSize] = { 1, 1, 5, 5 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(0.002);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < 2; ++gangIdx) {
        PinML const measPins(gangIdx == 0 ? "pinGroupEven1" : "pinGroupGangBy2");
        unsigned int const gangMultiplier(gangIdx == 0 ? 1 : 2);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Gate(measPins, VI_GATE_OFF_LOZ);
        VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);

        VI.Gate(measPins, VI_GATE_ON);

        VI.InitializeMeasure(measPins);

        double invalidMeasureValue(9999);
        VI.SetInvalidMeasureValue(measPins, invalidMeasureValue);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
            MEASURE_METHOD const measMethod(measMethods[methodIdx]);
            VI.SetMeasureMethod(measMethod);

            for (int trigIdx = 0; trigIdx < trigTypeSize; ++trigIdx) {
                VI_TRIGGER_TYPE trigType = trigTypes[trigIdx];
                for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                    double const &vForce(vForces[forceIdx]);
                    double const &vfRange(vfRanges[forceIdx]);
                    double const &vmRange(vmRanges[forceIdx]);
                    unsigned int const samples(measSamples[forceIdx]);
                    int numSamples(trigType == VI_TRIGGER_START ? samples : trigSamples);

                    VI_MEASURE_MODE const measMode(measModes[forceIdx]);
                    double const expectedVal(IsSim() ? 0.0 : vForce);
                    double const resolutionVal(expectedVal * 0.1); // 10% of expected value

                    UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), numSamples);

                    // Clamp/Force setup
                    VI.Force(measPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP * gangMultiplier);
                    VI.SetMeasureIRange(measPins, MAX_ICLAMP * gangMultiplier);
                    TIME.Wait(0.002);

                    // Connect sync triggers
                    VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                    SYS.ClearTrigger(sysTrigInPin);
                    CHECK_EQUAL(false, SYS.ReadTriggerState(sysTrigInPin, boolM1DFalse));

                    VI.SetSamplesAverageCount(measPins, 1);

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode,
                                    vmRange,
                                    numSamples,
                                    10e-6);

                    // Generate triggers with sync connected
                    CHECK_EQUAL(false, trigGen.Run(BurstName));
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    if(DebugTriggers()) {
                        DisplayEventConfig(__LINE__);
                        DisplayEvents(__LINE__);
                    }

                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                            CHECK_CLOSE(expectedVal, Results , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                        }
                    }

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode,
                                    vmRange,
                                    numSamples,
                                    10e-6);

                    // Generate triggers with sync connected
                    CHECK_EQUAL(false, trigGen.Run(BurstName));
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                            CHECK_CLOSE(expectedVal, Results , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                        }
                    }

                    VI.ClearMeasurements(measPins);
                    // start measure without sending the triggers
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode,
                                    vmRange,
                                    numSamples,
                                    10e-6);

                    if (!IsDMD())
                    {
                    LTXC::Cosmos::CpuTickTime startTime; // Check the elapsed time to timeout
                    CHECK_EQUAL(!IsSim(), VI.Wait(measPins));
                    double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
                    std::cout << "-- line, " << __LINE__ << ", elapsedTime, " << elapsedTime << ", VI.GetTimeout() " << VI.GetTimeout() << std::endl;
                    if(!IsSim())
                        CHECK(VI.GetTimeout() < elapsedTime);
                    }
                    {
                        UnsignedM1D UnsignedResults;
                        int exp(IsSim() ? numSamples : 0);
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(exp, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        LTXC::Cosmos::CpuTickTime startTime; // Check the elapsed time to timeout
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
                        std::cout << "-- line, " << __LINE__ << ", elapsedTime, " << elapsedTime << ", VI.GetTimeout() " << VI.GetTimeout() << std::endl;
                        if(!IsSim()) {
                        if(!IsDMD()) {
                            CHECK(VI.GetTimeout() < elapsedTime);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << invalidMeasureValue << ", meas, " << M2DResults << std::endl;
                                CHECK_CLOSE(invalidMeasureValue, M2DResults , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << invalidMeasureValue << ", meas, " << M2DResults[SITE_1] << std::endl;
                                CHECK_CLOSE(invalidMeasureValue, M2DResults[SITE_1] , resolutionVal);
                            }
                        }
                        }
                        else {
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << M2DResults << std::endl;
                                CHECK_CLOSE(0, M2DResults , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << M2DResults[SITE_1] << std::endl;
                                CHECK_CLOSE(0, M2DResults[SITE_1] , resolutionVal);
                            }
                        }
                    } 
                    else {
                        FloatM1D Results;
                        LTXC::Cosmos::CpuTickTime startTime; // Check the elapsed time to timeout
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
                        std::cout << "-- line, " << __LINE__ << ", elapsedTime, " << elapsedTime << ", VI.GetTimeout() " << VI.GetTimeout() << std::endl;
                        if(!IsSim()) {
                        if(!IsDMD()) {
                            CHECK(VI.GetTimeout() < elapsedTime);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << invalidMeasureValue << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(invalidMeasureValue, Results , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << invalidMeasureValue << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(invalidMeasureValue, Results[SITE_1] , resolutionVal);
                            }
                        }
                        }
                        else {
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(0, Results , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(0, Results[SITE_1] , resolutionVal);
                            }
                        }
                    }

                    // Disconnect sync triggers
                    VI.DisconnectMeasureTrigger(measPins, trigType);

                    // Reconnect sync triggers
                    VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                    double samplesAverageDelay = 10e-6;
                    unsigned int samplesAverageCount = static_cast<unsigned int>(static_cast<int>(((0.8 * patternPeriod*10000) / samplesAverageDelay)));

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode,
                                    vmRange,
                                    numSamples,
                                    samplesAverageDelay,
                                    samplesAverageCount);

                    // Generate triggers with sync connected (after re-connecting sync triggers)
                    CHECK_EQUAL(false, trigGen.Run(BurstName));
                    CHECK_EQUAL(false, VI.Wait(measPins)); // should see all triggers
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(measPins));
                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                            CHECK_CLOSE(expectedVal, Results , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                        }
                    }

                    samplesAverageDelay = 10e-6;
                    double longAcquisitionTime = 10e-3;
                    samplesAverageCount = static_cast<unsigned int>(static_cast<int>(longAcquisitionTime/ samplesAverageDelay));

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode,
                                    vmRange,
                                    numSamples,
                                    samplesAverageDelay,
                                    samplesAverageCount);

                    // Generate triggers with sync connected (after re-connecting sync triggers)
                    CHECK_EQUAL(false, trigGen.Run(StringS("PatternBurstWithQuickSecondAndFourthTriggers")));
                    if(trigType == VI_TRIGGER_STEP)
                        CHECK_EQUAL(!IsSim(), VI.Wait(measPins)); // should miss the 2nd and 4th trigger and timeout
                    else
                        CHECK_EQUAL(false, VI.Wait(measPins));

                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(measPins));

                    {
                        UnsignedM1D UnsignedResults;
                        int exp(trigType == VI_TRIGGER_START ? samples : trigSamples/2);
                        UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), exp);
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(exp, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (trigType == VI_TRIGGER_STEP)
                            M2DResults.Resize(measPins.GetNumPins(), trigSamples/2);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            if(trigType == VI_TRIGGER_STEP) { // should miss the 2nd and 4th trigger
                                double exp(IsSim() ? 0 : invalidMeasureValue);
                                std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(exp, Results , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(expectedVal, Results , resolutionVal);
                            }
                        }
                        else {
                            if(trigType == VI_TRIGGER_STEP) { // should miss the 2nd and 4th trigger
                                double exp(IsSim() ? 0 : invalidMeasureValue);
                                std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(exp, Results[SITE_1] , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                            }
                        }
                    }

                    samplesAverageDelay = 5e-6;
                    samplesAverageCount = static_cast<unsigned int>(static_cast<int>(((0.9 * patternPeriod*10000) / samplesAverageDelay)));

                    VI.SetSamplesAverageCount(measPins, samplesAverageCount);
                    CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(measPins));
                    VI.SetMeasureDelay(measPins, samplesAverageDelay);

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode);

                    // Generate triggers with sync connected (after re-connecting sync triggers)
                    CHECK_EQUAL(false, trigGen.Run(BurstName));
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                            CHECK_CLOSE(expectedVal, Results , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                        }
                    }

                    samplesAverageDelay = 10e-6;
                    samplesAverageCount = static_cast<unsigned int>(static_cast<int>(longAcquisitionTime/ samplesAverageDelay));

                    VI.SetSamplesAverageCount(measPins, samplesAverageCount);
                    CHECK_EQUAL(samplesAverageCount, VI.GetSamplesAverageCount(measPins));
                    VI.SetMeasureDelay(measPins, samplesAverageDelay);

                    VI.ClearMeasurements(measPins);
                    // start measure
                    VI.StartMeasure(measPins,
                                    VI_MEASURE_V,
                                    measMode);

                    // Generate triggers with sync connected (after re-connecting sync triggers)
                    CHECK_EQUAL(false, trigGen.Run(StringS("PatternBurstWithQuickSecondAndFourthTriggers")));
                    if (!IsDMD()) {
                        if(trigType == VI_TRIGGER_STEP)
                            CHECK_EQUAL(!IsSim(), VI.Wait(measPins)); // should miss the 2nd and 4th trigger and timeout
                        else
                            CHECK_EQUAL(false, VI.Wait(measPins));
                    }
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    {
                        UnsignedM1D UnsignedResults;
                        int exp(trigType == VI_TRIGGER_START ? samples : trigSamples/2);
                        UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), exp);
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(exp, UnsignedResults);
                    }
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        if (trigType == VI_TRIGGER_STEP)
                            M2DResults.Resize(measPins.GetNumPins(), trigSamples/2);
                        if (gangIdx == 0) {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                        }
                        else {
                            std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                            CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                        }
                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        if (gangIdx == 0) {
                            if(trigType == VI_TRIGGER_STEP) { // should miss the 2nd and 4th trigger
                                double exp(IsSim() ? 0 : invalidMeasureValue);
                                std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(exp, Results , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(expectedVal, Results , resolutionVal);
                            }
                        }
                        else {
                            if(trigType == VI_TRIGGER_STEP) { // should miss the 2nd and 4th trigger
                                double exp(IsSim() ? 0 : invalidMeasureValue);
                                std::cout << "-- line, " << __LINE__ << ", exp, " << exp << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(exp, Results[SITE_1] , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                            }
                        }
                    }
                    VI.ClearMeasurements(measPins);

                    //----------------------------------------------------------
                    // The  VI measure models spreadsheet has rows for 
                    //   VI.MeasureVSamples
                    //   VI.MeasureISamples
                    //   VI.MeasureVAverage
                    //   VI.MeasureIAverage
                    //
                    // and the "trigger" column for those APIs is "N/A."
                    // - See http://pdeng.ltx.com/projects/UTL/Worksheets/VIMeasureModels.xls
                    //
                    // These APIs are not in the spreadsheet but the same behavior is implied:
                    //   VI.MeasureVdiffSamples
                    //   VI.MeasureVdiffAverage
                    //
                    // For some instruments, e.g. VI16/VI16B, the VI.Measure* APIs work correctly even after 
                    // calling VI.ConnectMeasureTrigger and before calling VI.DisconnectMeasureTrigger.
                    //
                    // This instrument fails for that scenario even though there was an untested attempt to make it work.
                    // - See VI*_PR_MEASURE_SETUP::measureAvgSamples and VI*_PR_MEASURE_SETUP::measureAvgSamplesDiff;
                    //
                    // A decision was made to not fix the behavior for this instrument and
                    // the user documentation states the following for these APIs:
                    //
                    //   "Do NOT use this API with triggers. Use StartMeasure(), ReadMeasureSamples(), and ReadMeasureAverage() instead."
                    //
                    // The tests below illustrate this behavior and the CHECK macros are intentionally disabled.
                    // Re-enable the macros if the behavior changes.
                    //----------------------------------------------------------

                    // Force a slightly different voltage
                    double vForceNew1 = vForce*0.8;
                    double const expectedValNew1(IsSim() ? 0.0 : vForceNew1);
                    double const resolutionValNew1(expectedValNew1 * 0.1); // 10% of expected value
                    VI.Force(measPins, VI_FORCE_V, vForceNew1, vfRange, MAX_ICLAMP * gangMultiplier);
                    TIME.Wait(0.002);

                    VI.SetMeasureSamples (measPins,123);
                    VI.SetSamplesAverageCount (measPins, 1);
                    VI.SetMeasureVRange (measPins, vfRange);

                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D measResultM2DNew1;
                        VI.MeasureVSamples(measPins, measResultM2DNew1, utlVoidM2D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedValNew1 << ", meas, " << measResultM2DNew1 << std::endl;
                        // CHECK_CLOSE(expectedValNew1, measResultM2DNew1 , resolutionValNew1); // FAILS = 9999
                    } 
                    else {
                        FloatM1D measResultM1DNew1;
                        VI.MeasureVAverage(measPins, measResultM1DNew1, utlVoidM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedValNew1 << ", meas, " << measResultM1DNew1 << std::endl;
                        // CHECK_CLOSE(expectedValNew1, measResultM1DNew1, resolutionValNew1); // FAILS = wrong voltage
                    }
                    VI.ClearMeasurements(measPins);

                    VI.DisconnectMeasureTrigger(measPins, trigType);

                    // Try again after disconnecting SyncRef.

                    // Force a slightly different voltage
                    double vForceNew2 = vForceNew1*0.8;
                    double const expectedValNew2(IsSim() ? 0.0 : vForceNew2);
                    double const resolutionValNew2(expectedValNew2 * 0.1); // 10% of expected value
                    VI.Force(measPins, VI_FORCE_V, vForceNew2, vfRange, MAX_ICLAMP * gangMultiplier);
                    TIME.Wait(0.002);

                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D measResultM2DNew2;
                        VI.MeasureVSamples(measPins, measResultM2DNew2, utlVoidM2D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedValNew2 << ", meas, " << measResultM2DNew2 << std::endl;
                        CHECK_CLOSE(expectedValNew2, measResultM2DNew2 , resolutionValNew2); // PASSES
                    } 
                    else {
                        FloatM1D measResultM1DNew2;
                        VI.MeasureVAverage(measPins, measResultM1DNew2, utlVoidM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedValNew2 << ", meas, " << measResultM1DNew2 << std::endl;
                        CHECK_CLOSE(expectedValNew2, measResultM1DNew2, resolutionValNew2); // PASSES
                    }
                    VI.ClearMeasurements(measPins);
                }
            }
        }
        VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(measPins);
    }
}

//----------------------------------------------------------------------------
// Test the Measure Rountines: force voltage and measure diff voltage with Sync trigger
// Note: since odd and even channels are connected together on the loadboard,
//       the measured diff voltage is zero.
TEST(VFVMDiffSyncTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
    StringS BurstName("PatternBurst1");

    enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
    double vForces[vforceSize]  =       { 1.2, 3.1, 14.5 };
    double vfRanges[vforceSize] =       { 2.0, 6.0, 20.0 };
    double vmRanges[vforceSize] =       { 2.0, 6.0, 20.0 };
    double vmDiffRanges[vforceSize] =   { 2.0, 2.0, 2.0 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 2, 4 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    VI.SetTimeout(0.002);

    // test using pinlist
    PinML measPins("pinGroupOdd1");
    PinML refPins("pinGroupEven1");
    PinML allPins("pinGroupAll1");

    FloatM1D utlVoidM1D(allPins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(allPins.GetNumPins());
    utlVoidM2D = UTL_VOID;

    // Inialize to enforce the current measure type to test the fix in StartMeasureDiff
    VI.Initialize(allPins);

    VI.Gate(allPins, VI_GATE_OFF_LOZ);
    VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.Gate(allPins, VI_GATE_ON);

    VI.InitializeMeasure(allPins);

    double const expectedVal(0.5);
    double const resolutionVal(0.1); // 10% of the expected value
    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        VI.SetMeasureMethod(measMethods[methodIdx]);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
            // Clamp/Force setup
            // Use the same voltage since the loop back connection (odd-even) on loadboard
            VI.Force(measPins, VI_FORCE_V, vForces[forceIdx] + 0.5, vfRanges[forceIdx], MAX_CURRENT);
            VI.SetMeasureIRange(measPins, MAX_CURRENT);
            VI.Force(refPins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_CURRENT);
            VI.SetMeasureIRange(refPins, MAX_CURRENT);
            TIME.Wait(0.002);

            for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
                VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);

                for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {

                    int numSamples(trigType == VI_TRIGGER_START ? measSamples[sampleIdx] : trigSamples);
                    UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), numSamples);

                    VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                    VI.ClearMeasurements(measPins);
                    // start measure diff
                    VI.StartMeasureDiff(measPins,
                                        refPins,
                                        VI_MEASURE_V,
                                        measModes[modeIdx],
                                        vmDiffRanges[forceIdx],
                                        numSamples,
                                        10e-6);

                    CHECK_EQUAL(false, trigGen.Run(BurstName));
                    CHECK_EQUAL(false, VI.Wait(measPins));
                    CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                    SYS.ClearTrigger(sysTrigInPin);

                    UnsignedM1D UnsignedResults;
                    VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                    std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                    CHECK_EQUAL(numSamples, UnsignedResults);
                    if (measMode == VI_MEASURE_SAMPLES) {
                        FloatM2D M2DResults;
                        VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                        if(!IsSim()) CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);

                    } 
                    else {
                        FloatM1D Results;
                        VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                        if(!IsSim()) CHECK_CLOSE(expectedVal, Results , resolutionVal);
                    }
                    VI.ClearMeasurements(measPins);

                    VI.DisconnectMeasureTrigger(measPins, trigType);
                }
            }
        }
    }
    VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(allPins);
}

//----------------------------------------------------------------------------
// Test the Measure Rountines: force voltage and measure current with Sync trigger
TEST(VFIMSyncTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    ClearEvents();

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
    StringS BurstName("PatternBurst1");

    enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
    double vForces[vforceSize]  =           { 1.0,    10.0   };
    double vfRanges[vforceSize] =           { 2.0,    20.0   }; // use the same range for non-gang and gang
    double vGangForces[vforceSize]  =       { 1.8,    18.0   };

    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    VI.SetTimeout(0.002);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < 2; ++gangIdx) {
        PinML const measPins(gangIdx == 0 ? "pinGroupOdd1" : "pinGroupGangBy2");
        unsigned int const gangMultiplier(gangIdx == 0 ? 1 : 2);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(measPins, VI_GATE_ON);

        VI.InitializeMeasure(measPins);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
                // Clamp/Force setup
                FloatM1D vForceM1D     (measPins.GetNumPins());
                FloatM1D iLoadM1D      (measPins.GetNumPins());
                FloatM1D iClampsM1D    (measPins.GetNumPins());
                FloatM1D iExpectedM1D  (measPins.GetNumPins());
                FloatM1D iResolutionM1D(measPins.GetNumPins());

                double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
                vForceM1D = vForce;
                if (gangIdx == 0) {
                    iLoadM1D[SITE_1][0] =   3.9e6; // pin1
                    iLoadM1D[SITE_2][0] =  22.0e6; // pin1
                    iLoadM1D[SITE_1][1] =   5.0e3; // pin3
                    iLoadM1D[SITE_2][1] = 510.0e3; // pin3
                }
                else
                    iLoadM1D = 50.0;

                if (IsSim())
                    iExpectedM1D = 0.0;
                else
                    iExpectedM1D =  vForceM1D / iLoadM1D;
                iResolutionM1D = vForceM1D / iLoadM1D * 0.1;
                iClampsM1D = vForceM1D / iLoadM1D * 1.1;

                VI.SetClampsI(measPins, iClampsM1D);
                VI.ForceV(measPins, vForce, vfRanges[forceIdx]);
                // Extend waiting period for Phoenix D2P adaptor
                TIME.Wait(0.002 * 11);

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);

                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                        int numSamples(trigType == VI_TRIGGER_START ? measSamples[sampleIdx] : trigSamples);
                        FloatM2D iExpectedM2D(measPins.GetNumPins(), numSamples);
                        FloatM2D iResolutionM2D(measPins.GetNumPins(), numSamples);
                        for (int pIdx = 0; pIdx < measPins.GetNumPins(); pIdx++) {
                            iExpectedM2D.SetValue(pIdx, FloatM1D(numSamples, iExpectedM1D[pIdx]));
                            iResolutionM2D.SetValue(pIdx, FloatM1D(numSamples, iResolutionM1D[pIdx]));
                        }
                        UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), numSamples);

                        VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                        VIMeasureModeM1D measModeM1D(measPins.GetNumPins(), measMode);
                        UnsignedM1D      samplesM1D (measPins.GetNumPins(), numSamples);
                        FloatM1D         delayM1D(measPins.GetNumPins(), 10e-6);
                        
                        VI.ClearMeasurements(measPins);
                        // start measure
                        VI.StartMeasure(measPins,
                                        VI_MEASURE_I,
                                        measModeM1D,
                                        iClampsM1D,
                                        samplesM1D,
                                        delayM1D);

                        TIME.Wait(2e-3);
                        Breakpoint("BeforeBurst", BurstName);

                        CHECK_EQUAL(false, trigGen.Run(BurstName));
                        CHECK_EQUAL(false, VI.Wait(measPins));
                        CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                        SYS.ClearTrigger(sysTrigInPin);

                        if(DebugTriggers()) {
                            DisplayEventConfig(__LINE__);
                            DisplayEvents(__LINE__);
                        }
                        Breakpoint("AfterBurst", BurstName);

                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                        if (measMode == VI_MEASURE_SAMPLES) {
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM2D << ", meas, " << M2DResults << std::endl;
                                CHECK_CLOSE(iExpectedM2D, M2DResults , iResolutionM2D);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM2D[SITE_1] << ", meas, " << M2DResults[SITE_1] << std::endl;
                                CHECK_CLOSE(iExpectedM2D[SITE_1], M2DResults[SITE_1] , iResolutionM2D[SITE_1]);
                            }
                        } 
                        else {
                            FloatM1D Results;
                            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM1D << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(iExpectedM1D, Results , iResolutionM1D);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM1D[SITE_1] << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(iExpectedM1D[SITE_1], Results[SITE_1] , iResolutionM1D[SITE_1]);
                            }
                        }
                        VI.ClearMeasurements(measPins);

                        VI.DisconnectMeasureTrigger(measPins, trigType);
                    }
                }
            }
        }
        VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(measPins);
    }
}

//----------------------------------------------------------------------------
// Test the Measure Rountines: force current and measure current with Sync trigger
TEST(IFIMSyncTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
    StringS BurstName("PatternBurst1");

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
    double vClamps[iforceSize]  =       { 1.4, 5.0, 10.0 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    VI.SetTimeout(0.002); // 2 msec

    // test using pinlist
    for (int gangIdx = 0; gangIdx < 2; ++gangIdx) {
        PinML const measPins(gangIdx == 0 ? "pinGroupOdd1" : "pinGroupGangBy2");
        unsigned int const gangMultiplier(gangIdx == 0 ? 1 : 2);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(measPins, VI_GATE_ON);

        VI.InitializeMeasure(measPins);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
                FloatM1D iForceM1D     (measPins.GetNumPins());
                FloatM1D iLoadM1D      (measPins.GetNumPins());
                FloatM1D iExpectedM1D  (measPins.GetNumPins());
                FloatM1D iResolutionM1D(measPins.GetNumPins());
                FloatM1D vClampsM1D    (measPins.GetNumPins(), vClamps[forceIdx]);
                if (gangIdx == 0) {
                    iLoadM1D[SITE_1][0] =   3.9e6; // pin1
                    iLoadM1D[SITE_2][0] =  22.0e6; // pin1
                    iLoadM1D[SITE_1][1] =   5.0e3; // pin3
                    iLoadM1D[SITE_2][1] = 510.0e3; // pin3
                }
                else
                    iLoadM1D = 50.0;

                iForceM1D = vClampsM1D / iLoadM1D;
                iResolutionM1D = iForceM1D * 0.1;
                if (IsSim())
                    iExpectedM1D = 0.0;
                else {
                    iExpectedM1D = iForceM1D;
                    if (gangIdx == 0) {
                        for (int nSite = 0; nSite < 2; nSite++) {
                            for (int nPin = 0; nPin < 2; nPin++) {
                                SITE site = (nSite == 0) ? SITE_1 : SITE_2;
                                if ((iForceM1D[site][nPin] > 3.0e-6) && (iForceM1D[site][nPin] < 25.0e-6))
                                    iResolutionM1D[site][nPin] = iForceM1D[site][nPin] * 0.2;
                                else
                                    iResolutionM1D[site][nPin] = iForceM1D[site][nPin] * 0.1;
                            }
                        }
                    }
                }

                // Clamp/Force setup
                double clamp = vClamps[forceIdx] * 1.1;
                VI.SetClampsV(measPins, clamp, -clamp);
                VI.ForceI(measPins, iForceM1D, iForceM1D);
                TIME.Wait(0.01);

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);

                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                        int numSamples(trigType == VI_TRIGGER_START ? measSamples[sampleIdx] : trigSamples);
                        FloatM2D iExpectedM2D(measPins.GetNumPins(), numSamples);
                        FloatM2D iResolutionM2D(measPins.GetNumPins(), numSamples);
                        for (int pIdx = 0; pIdx < measPins.GetNumPins(); pIdx++) {
                            iExpectedM2D.SetValue(pIdx, FloatM1D(numSamples, iExpectedM1D[pIdx]));
                            iResolutionM2D.SetValue(pIdx, FloatM1D(numSamples, iResolutionM1D[pIdx]));
                        }
                        UnsignedM1D SimMeasCountM1D(measPins.GetNumPins(), numSamples);

                        VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                        VIMeasureModeM1D measModeM1D(measPins.GetNumPins(), measMode);
                        UnsignedM1D      samplesM1D (measPins.GetNumPins(), numSamples);
                        FloatM1D         delayM1D(measPins.GetNumPins(), 10e-6);

                        VI.ClearMeasurements(measPins);
                        // start measure
                        VI.StartMeasure(measPins,
                                        VI_MEASURE_I,
                                        measModeM1D,
                                        iForceM1D,
                                        samplesM1D,
                                        delayM1D);

                        CHECK_EQUAL(false, trigGen.Run(BurstName));
                        CHECK_EQUAL(false, VI.Wait(measPins));
                        CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                        SYS.ClearTrigger(sysTrigInPin);

                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, SimMeasCountM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                        if (measMode == VI_MEASURE_SAMPLES) {
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM2D << ", meas, " << M2DResults << std::endl;
                                CHECK_CLOSE(iExpectedM2D, M2DResults , iResolutionM2D);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM2D[SITE_1] << ", meas, " << M2DResults[SITE_1] << std::endl;
                                CHECK_CLOSE(iExpectedM2D[SITE_1], M2DResults[SITE_1] , iResolutionM2D[SITE_1]);
                            }
                        } 
                        else {
                            FloatM1D Results;
                            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM1D << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(iExpectedM1D, Results , iResolutionM1D);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << iExpectedM1D[SITE_1] << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(iExpectedM1D[SITE_1], Results[SITE_1] , iResolutionM1D[SITE_1]);
                            }
                        }
                        VI.ClearMeasurements(measPins);

                        VI.DisconnectMeasureTrigger(measPins, trigType);
                    }
                }
            }
        }
        VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(measPins);
    }
}

//----------------------------------------------------------------------------
// Test the Measure Rountines: force current and measure voltage with Sync trigger
TEST(IFVMSyncTrigger)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
    StringS BurstName("PatternBurst1");

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
    double vClamps[iforceSize]  =       { 1.8, 5.0, 18.0 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    VI.SetTimeout(0.002); // 2 msec

    // test using pinlist
    for (int gangIdx = 0; gangIdx < 2; ++gangIdx) {
        PinML const measPins(gangIdx == 0 ? "pinGroupOdd1" : "pinGroupGangBy2");
        unsigned int const gangMultiplier(gangIdx == 0 ? 1 : 2);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(measPins, VI_GATE_ON);

        VI.InitializeMeasure(measPins);
        VI.SetClampsI(measPins, MAX_CURRENT * gangMultiplier);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
            VI.SetMeasureMethod(measMethods[methodIdx]);
            CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

            for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
                FloatM1D vClampsM1D    (measPins.GetNumPins(), vClamps[forceIdx]);
                FloatM1D iForceM1D     (measPins.GetNumPins());
                FloatM1D iLoadM1D      (measPins.GetNumPins());
                double const expectedVal(IsSim() ? 0.0 : vClamps[forceIdx] / 2); // resistor based non-gang/gang
                double const resolutionVal(vClamps[forceIdx] * 0.05); // 10% of expected value
                if (gangIdx == 0) {
                    iLoadM1D[SITE_1][0] =   3.9e6; // pin1
                    iLoadM1D[SITE_2][0] =  22.0e6; // pin1
                    iLoadM1D[SITE_1][1] =   5.0e3; // pin3
                    iLoadM1D[SITE_2][1] = 510.0e3; // pin3
                }
                else
                    iLoadM1D = 50.0;

                iForceM1D = vClampsM1D / iLoadM1D / 2;

                // Clamp/Force setup
                double clamp = vClamps[forceIdx] * 1.1;
                VI.SetClampsV(measPins, clamp, -clamp);
                VI.ForceI(measPins, iForceM1D, iForceM1D);
                // Extend waiting period for Phoenix D2P adaptor
                TIME.Wait(0.001 * 15);

                for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
                    VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                    VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);

                    for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {

                        int numSamples(trigType == VI_TRIGGER_START ? measSamples[sampleIdx] : trigSamples);
                        VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                        VIMeasureModeM1D measModeM1D(measPins.GetNumPins(), measMode);
                        UnsignedM1D      samplesM1D (measPins.GetNumPins(), numSamples);
                        FloatM1D         delayM1D(measPins.GetNumPins(), 10e-6);

                        VI.ClearMeasurements(measPins);
                        // start measure
                        VI.StartMeasure(measPins,
                                        VI_MEASURE_V,
                                        measModeM1D,
                                        vClampsM1D,
                                        samplesM1D,
                                        delayM1D);

                        CHECK_EQUAL(false, trigGen.Run(BurstName));
                        CHECK_EQUAL(false, VI.Wait(measPins));
                        CHECK_EQUAL(true, SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue)); // verify that at least one trigger was sent 
                        SYS.ClearTrigger(sysTrigInPin);

                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(measPins, UnsignedResults, samplesM1D);
                        std::cout << "-- line, " << __LINE__ << ", exp, " << numSamples << ", meas, " << UnsignedResults << std::endl;
                        CHECK_EQUAL(numSamples, UnsignedResults);
                        if (measMode == VI_MEASURE_SAMPLES) {
                            FloatM2D M2DResults;
                            VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults << std::endl;
                                CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << M2DResults[SITE_1] << std::endl;
                                CHECK_CLOSE(expectedVal, M2DResults[SITE_1] , resolutionVal);
                            }
                        } 
                        else {
                            FloatM1D Results;
                            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                            if (gangIdx == 0) {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results << std::endl;
                                CHECK_CLOSE(expectedVal, Results , resolutionVal);
                            }
                            else {
                                std::cout << "-- line, " << __LINE__ << ", exp, " << expectedVal << ", meas, " << Results[SITE_1] << std::endl;
                                CHECK_CLOSE(expectedVal, Results[SITE_1] , resolutionVal);
                            }
                        }
                        VI.ClearMeasurements(measPins);

                        VI.DisconnectMeasureTrigger(measPins, trigType);
                    }
                }
            }
        }
        VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(measPins);
    }
}

TEST(Timeout)
{
    if (!isPHX) return;

    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    ClearEvents();

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTableDataSeq");
    CHECK(setupObjects.Valid());

    StringS BurstName("PatternBurst1");

    enum { iforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
    double vClamps[iforceSize] = { 1.4, 5.0 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    int measSamples[measSampleSize] = { 1, 4 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

    double timeOut(0.001);
    VI.SetTimeout(timeOut);

    // Conditionally send triggers per site
    for(unsigned int sendTrigger = 0; sendTrigger <= 3; ++sendTrigger) {

        // test using pinlist
        for (int gangIdx = 0; gangIdx < 2; ++gangIdx) {
            PinML const measPins(gangIdx == 0 ? "pinGroupOdd1" : "pinGroupGangBy2");
            unsigned int const gangMultiplier(gangIdx == 0 ? 1 : 2);

            VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.Gate(measPins, VI_GATE_ON);

            VI.InitializeMeasure(measPins);

            double invalidMeasureValue(9999);
            VI.SetInvalidMeasureValue(measPins, invalidMeasureValue);

            for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
                VI.SetMeasureMethod(measMethods[methodIdx]);

                for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
                    FloatM1D iForceM1D     (measPins.GetNumPins());
                    FloatM1D iExpectedM1D  (measPins.GetNumPins());
                    FloatM1D iToleranceM1D (measPins.GetNumPins());
                    FloatM1D vClampsM1D    (measPins.GetNumPins(), vClamps[forceIdx]);
                    FloatM1D iLoadM1D      (measPins.GetNumPins());
                    if (gangIdx == 0) {
                        iLoadM1D[SITE_1][0] =   3.9e6; // pin1
                        iLoadM1D[SITE_2][0] =  22.0e6; // pin1
                        iLoadM1D[SITE_1][1] =   5.0e3; // pin3
                        iLoadM1D[SITE_2][1] = 510.0e3; // pin3
                    }
                    else {
                        iLoadM1D = 50.0; // pin5 load is on Site 1 only
                    }

                    iForceM1D = vClampsM1D / iLoadM1D;
                    iExpectedM1D  = iForceM1D;
                    iToleranceM1D = iForceM1D * 0.2;

                    // Clamp/Force setup
                    double clamp = vClamps[forceIdx] * 1.1;
                    VI.SetClampsV(measPins, clamp, -clamp);
                    VI.ForceI(measPins, iForceM1D, iForceM1D);
                    TIME.Wait(0.01);

                    for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
                        VI_MEASURE_MODE const measMode(measModes[modeIdx]);
                        VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);

                        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                            int numSamples(trigType == VI_TRIGGER_START ? measSamples[sampleIdx] : trigSamples);

                            VI.ConnectMeasureTrigger(measPins, trigType, SyncDataSeq);

                            VIMeasureModeM1D measModeM1D(measPins.GetNumPins(), measMode);
                            UnsignedM1D      samplesM1D (measPins.GetNumPins(), numSamples);
                            FloatM1D         delayM1D(measPins.GetNumPins(), 10e-6);

                            VI.ClearMeasurements(measPins);
                            // start measure
                            VI.StartMeasure(measPins,
                                            VI_MEASURE_I,
                                            measModeM1D,
                                            iForceM1D,
                                            samplesM1D,
                                            delayM1D);

                            // Initialize expected to the "no-trigger" value
                            BoolM1D     expTimedOutM1D             (measPins.GetNumPins(), true);
                            UnsignedM1D expReadMeasureCountM1D     (measPins.GetNumPins(), 0);
                            FloatM1D    expReadMeasureAverageM1D   (measPins.GetNumPins(), invalidMeasureValue);
                            FloatM1D    expReadMeasureAverageTolM1D(measPins.GetNumPins(), invalidMeasureValue*0.1);

                            FloatM2D    expReadMeasureSamplesM2D   (measPins.GetNumPins(), numSamples);
                            FloatM2D    expReadMeasureSamplesTolM2D(measPins.GetNumPins(), numSamples);
                            for (int idx = 0; idx < measPins.GetNumPins(); ++idx) {
                                expReadMeasureSamplesM2D.SetValue   (idx, FloatM1D(numSamples, invalidMeasureValue));
                                expReadMeasureSamplesTolM2D.SetValue(idx, FloatM1D(numSamples, invalidMeasureValue*0.1));
                            }

                            Sites savedSites = ActiveSites;

                            // Conditionally reduce the number of active sites if on the tester
                            switch (sendTrigger) {
                            case (0) :
                                break; // handled below  // SITE_1 and SITE_2 should both time out
                            case (1) :
                                RunTime.SetActiveSites(SITE_1); // Only SITE_2 should time out
                                break;
                            case (2) :
                                RunTime.SetActiveSites(SITE_2); // Only SITE_1 should time out
                                break;
                            case (3) :
                                RunTime.SetActiveSites(savedSites); // SITE_1 and SITE_2 should NOT time out
                                break;
                            }

                            if(sendTrigger != 0) {
                                TriggerGenerator trigGen(sysTrigOutPin, sysTrigInPin, SyncDataSeq);
                                // Initialize expected to the "has-trigger" value for active sites.
                                expTimedOutM1D = false;
                                expReadMeasureCountM1D = numSamples;
                                expReadMeasureAverageM1D    = iExpectedM1D;
                                expReadMeasureAverageTolM1D = iExpectedM1D*0.1;

                                for (int idx = 0; idx < measPins.GetNumPins(); ++idx) {
                                    expReadMeasureSamplesM2D.SetValue   (idx, FloatM1D(numSamples, iExpectedM1D[idx]));
                                    expReadMeasureSamplesTolM2D.SetValue(idx, FloatM1D(numSamples, iExpectedM1D[idx]*0.1));
                                }
                                // Send trigger with conditionally reduced sites
                                CHECK_EQUAL(false, trigGen.Run(BurstName));

                                BoolM1D triggerState = SYS.ReadTriggerState(sysTrigInPin, boolM1DTrue);
                                // std::cout << "triggerState " << triggerState << std::endl;

                                // See SPR172384 "SYS.ReadTriggerState() fails with reduced active sites on DMD tester"
                                bool doCheckTriggerState ((!IsDMD()) || (sendTrigger == 3));
                                if(doCheckTriggerState)
                                    CHECK_EQUAL(true, triggerState); // verify that at least one trigger was sent 
                                SYS.ClearTrigger(sysTrigInPin);
                            }

                            // Restore to all sites
                            RunTime.SetActiveSites(savedSites);

                            if(IsSim())
                                expTimedOutM1D = false; // VI.Wait() never times out in sim

                            // Test VI.Wait
                            LTXC::Cosmos::CpuTickTime startTime;
                            BoolM1D actTimedOutM1D = VI.Wait(measPins);
                            double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);

                            // std::cout << "--------------------------------------------------------------------------------" 
                            //           << std::endl
                            //           << "TEST(Timeout)"
                            //           << ", sendTrigger " << sendTrigger
                            //           << ", gangIdx " << gangIdx
                            //           << ", gangMultiplier " << gangMultiplier
                            //           << ", measPins " << measPins
                            //           << ", methodIdx " << methodIdx 
                            //           << ", measMethod " << measMethods[methodIdx]
                            //           << ", forceIdx " << forceIdx
                            //           << ", modeIdx " << modeIdx
                            //           << ", measMode " << measMode
                            //           << ", trigType " << trigType
                            //           << ", sampleIdx " << sampleIdx
                            //           << ", numSamples " << numSamples
                            //           << std::scientific
                            //           << ", timeOut " << timeOut 
                            //           << ", VI.Wait elapsedTime "<< elapsedTime 
                            //           << std::fixed
                            //           << std::endl;

                            if(DebugTriggers()) {
                                DisplayEvents(__LINE__);
                            }

                            if (gangIdx == 0)
                                CHECK_EQUAL(expTimedOutM1D, actTimedOutM1D);
                            else
                                CHECK_EQUAL(expTimedOutM1D[SITE_1], actTimedOutM1D[SITE_1]);

                            // Test VI.ReadMeasureCount
                            UnsignedM1D actReadMeasureCount;
                            VI.ReadMeasureCount(measPins, actReadMeasureCount, expReadMeasureCountM1D);
                            if (gangIdx == 0)
                                CHECK_EQUAL(expReadMeasureCountM1D, actReadMeasureCount);
                            else
                                CHECK_EQUAL(expReadMeasureCountM1D[SITE_1], actReadMeasureCount[SITE_1]);

                            // Test VI.ReadMeasureSamples and VI.ReadMeasureAverage
                            if (measMode == VI_MEASURE_SAMPLES) {
                                FloatM2D actReadMeasureSamplesM2D;
                                VI.ReadMeasureSamples(measPins, actReadMeasureSamplesM2D, expReadMeasureSamplesM2D);
                                if (gangIdx == 0)
                                    CHECK_CLOSE(expReadMeasureSamplesM2D, actReadMeasureSamplesM2D, expReadMeasureSamplesTolM2D);
                                else
                                    CHECK_CLOSE(expReadMeasureSamplesM2D[SITE_1], actReadMeasureSamplesM2D[SITE_1], expReadMeasureSamplesTolM2D[SITE_1]);
                            } 
                            else {
                                FloatM1D actReadMeasureAverageM1D;
                                VI.ReadMeasureAverage(measPins, actReadMeasureAverageM1D, expReadMeasureAverageM1D);
                                if (gangIdx == 0)
                                    CHECK_CLOSE(expReadMeasureAverageM1D, actReadMeasureAverageM1D, expReadMeasureAverageTolM1D);
                                else
                                    CHECK_CLOSE(expReadMeasureAverageM1D[SITE_1], actReadMeasureAverageM1D[SITE_1], expReadMeasureAverageTolM1D[SITE_1]);
                            }

                            VI.ClearMeasurements(measPins);
                            VI.DisconnectMeasureTrigger(measPins, trigType);
                        }
                    }
                }
            }
            VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(measPins);
        }
    }
}

// SPR171041: This test is used to read all possible conditions that generate invalid measurements and test the timeout combinations.
TEST(SPR_171041)
{
    if (!isPHX || IsSim())
        return;
      
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
        
#define ENABLE_SIM_TRACE_SPR171041 0
#if ENABLE_SIM_TRACE_SPR171041
    LTXC::Core::TesterBusIf().enableLog();
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    LTXC::Core::Register& reg(hwc.getRegister());
    StringS slot = "";
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr){
        slot += "Slot" + PinM("pin1").GetSlotNumber()[SITE(*siteItr)]; // if pin is on multiple slots, ex. rsrc("Slot12+Slot13")
        slot += "+";
    }
    slot = slot.Substring(0, slot.Length() - 1); // remove last "+"
    LTXC::Core::Resource rsrc(slot);
    reg.setResource(rsrc);
    LTXC::Core::RegisterBus &rbus(rsrc.getRegisterBus());
    rbus.tracerMark("Begin SPR_171041"); // inserts a string into the trace file
#endif
        
    UnitTestSetupObjects setupObjects("SyncTableCpuGen"); // For CpuGen triggers (SPR188966)
    CHECK(setupObjects.Valid());
    
    // Test constants
    PinML pin1("pin1");
    FloatS timeoutVal(0.2);
    double initForceVal(0.1);    
    double invalidMeasVal(999);
    enum { trigTypeSize = 2 };
    VITriggerTypeS trigTypes[trigTypeSize] = { VI_TRIGGER_START, VI_TRIGGER_STEP };
    
    // Test setup for entire test
    VI.SetTimeout(timeoutVal);
    
    // Test variables
    int iAvgCount(16); // for SetMeasureAverage
    int iSamples(16);  // for SetMeasureSamples
    FloatM1D utlVoidM1D(pin1.GetNumPins()); // for ReadMeasureAverage
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(pin1.GetNumPins()); // for ReadMeasureSamples
    utlVoidM2D = UTL_VOID;
    double measTol = 0.01; // derived from experimental measurements on D10 and DMDx
      
    // Test setup for this sub test
    VI.Gate   (pin1, VI_GATE_OFF_LOZ);
    VI.Connect(pin1, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate   (pin1, VI_GATE_ON);
      
#if 0
    // See SPR183472 "HDVI & VIS16 VI.ReadMeasureAverage() without prior calling VI.StarMeasure() behavior is not correct"
    // Remove this code block after that SPR is resolved
    // use for debugging (condition "1 == connectTrig && 0 == startMeas && 1 == sendTrig")
    {
        FloatM1D measVal_1_M1D, measVal_2_M1D;

        // We expect this case to measure the VI.Force value because we DO call VI.StartMeasure()
        // (condition "1 == connectTrig && 1 == startMeas && 1 == sendTrig")
        VI.InitializeMeasure(pin1);
        VI.SetInvalidMeasureValue(pin1, invalidMeasVal);
        VI.SetMeasureVRange(pin1, 1.8);
        SYS.ConnectSyncRef(sysTrigOutPin, SyncCpuGen);
        VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_START, SyncCpuGen);
        VI.ClearMeasurements(pin1);
        VI.Force(pin1, VI_FORCE_V, 0.5, 1.8, 0.1);
        TIME.Wait(0.01);
        VI.StartMeasure(pin1, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.8, 16, 0.01);
        SYS.GenerateTrigger(sysTrigOutPin);
        VI.Wait(pin1);
        VI.ReadMeasureAverage(pin1, measVal_1_M1D, utlVoidM1D); // measure value is 0.8
        std::cout << "force 0.5V and with measurement, measure results: " << measVal_1_M1D << std::endl;
      
        VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
        SYS.DisconnectSyncRef(sysTrigOutPin);

        // We expect this case to NOT measure the VI.Force value because we DO NOT call VI.StartMeasure()
        // (condition "1 == connectTrig && 0 == startMeas && 1 == sendTrig")
        VI.InitializeMeasure(pin1);
        VI.SetInvalidMeasureValue(pin1, invalidMeasVal);
        VI.SetMeasureVRange(pin1, 1.8);
        SYS.ConnectSyncRef(sysTrigOutPin, SyncCpuGen);
        VI.ConnectMeasureTrigger(pin1, VI_TRIGGER_START, SyncCpuGen);
        VI.ClearMeasurements(pin1);
        VI.Force(pin1, VI_FORCE_V, 0.8, 1.8, 0.1);
        TIME.Wait(0.01);
        SYS.GenerateTrigger(sysTrigOutPin);
        VI.Wait(pin1);
        VI.ReadMeasureAverage(pin1, measVal_2_M1D, utlVoidM1D); // measure value is 0.8
        std::cout << "force 0.8V and without measurement, measure results: " << measVal_2_M1D << std::endl;
      
        VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
        SYS.DisconnectSyncRef(sysTrigOutPin);
    }
#endif

    VI.ForceV(pin1, 0.0);
    TIME.Wait(0.01);

    int testCount(0);
    for (int trigTypeIndex = 0; trigTypeIndex < trigTypeSize; ++trigTypeIndex) {
        VITriggerTypeS trigType = trigTypes[trigTypeIndex];
        VIMeasureModeM measMode = trigType == VI_TRIGGER_START ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES;
        
        for (int connectTrig = 0; connectTrig <= 1; ++connectTrig) {
            for (int startMeas = 0; startMeas <= 1; ++startMeas) {
                for (int sendTrig = 0; sendTrig <= 1; ++sendTrig) {
                    ++testCount;

                    // Initialize for each test
                    VI.InitializeMeasure(pin1);
                    VI.SetInvalidMeasureValue(pin1, invalidMeasVal);
                    VI.SetMeasureVRange(pin1, 1.8);            

                    // There is no API to just change the measure mode
                    // Perform StartMeasure to set it
                    VI.StartMeasure(pin1, VI_MEASURE_V, measMode, 1.8, 1, 1e-3);
                    VI.Wait(pin1);

                    if (measMode == VI_MEASURE_AVERAGE)
                        VI.SetSamplesAverageCount(pin1, iAvgCount); // for ReadMeasureAverage
                    else // VI_MEASURE_SAMPLES
                        VI.SetMeasureSamples(pin1, iSamples); // for ReadMeasureSamples
            
                    // Define expected results              
                    double forceVal = testCount*initForceVal; // create a unique force value per test
                    bool shouldTimeOut(false);
                    FloatM expMeas;
                    if      (0 == connectTrig && 0 == startMeas && 0 == sendTrig) {
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (0 == connectTrig && 0 == startMeas && 1 == sendTrig) {
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (0 == connectTrig && 1 == startMeas && 0 == sendTrig) {
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else if (0 == connectTrig && 1 == startMeas && 1 == sendTrig) {
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else if (1 == connectTrig && 0 == startMeas && 0 == sendTrig) {
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (1 == connectTrig && 0 == startMeas && 1 == sendTrig) {
                        shouldTimeOut = false;
                        expMeas = invalidMeasVal; // See SPR183472
                    }
                    else if (1 == connectTrig && 1 == startMeas && 0 == sendTrig) {
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (1 == connectTrig && 1 == startMeas && 1 == sendTrig) {
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else {
                        CHECK(false); // should never be reached
                    }
            
                    //force new value
                    VI.Force(pin1, VI_FORCE_V, forceVal, 1.8, 0.2);
                    TIME.Wait(0.01);

                    VI.ClearMeasurements(pin1); // clear measurement FIFO
                    SYS.ConnectSyncRef(sysTrigOutPin, SyncCpuGen);
              
                    if (connectTrig) {
                        VI.ConnectMeasureTrigger(pin1, trigType, SyncCpuGen);
                    }
              
                    if (startMeas) {
                        VI.StartMeasure(pin1, VI_MEASURE_V, measMode, 1.8, iSamples, 1e-3);
                    }
              
                    if (sendTrig) {
                        if (trigType == VI_TRIGGER_START) {
                            SYS.GenerateTrigger(sysTrigOutPin);
                        }
                        else { // VI_TRIGGER_STEP
                            for (int i = 0; i < iSamples; ++i) {
                              SYS.GenerateTrigger(sysTrigOutPin);
                              TIME.Wait(0.02); // must be insert at least 2ms between the triggers, otherwise timeout always occurs
                            }
                        }
                    }
              
                    // Check for timed out and whether it waited the time-out amount of time
                    TIME.StartTimer();
                    BoolM1D timedOutM1D = VI.Wait(pin1);
                    FloatS elapsedTime = TIME.StopTimer();
              
                    // Perform the measurement
                    FloatM1D measValM1D;
                    FloatM2D measValM2D;
                    if (measMode == VI_MEASURE_AVERAGE){
                      VI.ReadMeasureAverage(pin1, measValM1D, utlVoidM1D);
                    }
                    else{ // VI_MEASURE_SAMPLES
                      VI.ReadMeasureSamples(pin1, measValM2D, utlVoidM2D);
                    }
              
#if ENABLE_SIM_TRACE_SPR171041
                    std::ostringstream msg;
                    msg       << "testCount, " << testCount
                              << ", trigType, " << trigType
                              << ", measMode, " << measMode
                              << ", connectTrig, " << connectTrig
                              << ", startMeas, " << startMeas
                              << ", sendTrig, " << sendTrig
                              << ", shouldTimeOut, " << shouldTimeOut
                              << ", timedOutM1D, " << timedOutM1D
                              << ", elapsedTime, " << elapsedTime
                              << ", forceVal, " << forceVal
                              << ", expMeas, " << expMeas
                              << ", measVal, " << ((measMode == VI_MEASURE_AVERAGE) ? measValM1D : measValM2D)
                              << std::endl;
                    std::cout << msg.str();

                    rbus.tracerMark(msg.str());
#endif
                    // Check results
                    CHECK_EQUAL(shouldTimeOut, timedOutM1D);
                    CHECK_EQUAL(shouldTimeOut, elapsedTime >= timeoutVal);
            
                    if ((1 == connectTrig && 0 == startMeas && 1 == sendTrig) == false) {
                    // See SPR183472 "HDVI & VIS16 VI.ReadMeasureAverage() without prior calling VI.StarMeasure() behavior is not correct"
                    // The problem is that we measure forceVal even though VI.StartMeasure was not called.
                    // Bypass the CHECK for this case.Remove the by-pass after that SPR is resolved

                        if (measMode == VI_MEASURE_AVERAGE) {
                            CHECK_CLOSE(expMeas, measValM1D, measTol);
                        }
                        else { // VI_MEASURE_SAMPLES
                            CHECK_CLOSE(expMeas, measValM2D, measTol);
                        }
                    }

                    // Cleanup
                    VI.DisconnectMeasureTrigger(pin1, trigType);
                    SYS.DisconnectSyncRef(sysTrigOutPin);
                }
            }
        }
    }
    VI.ForceV(pin1, 0.0);
    
#if ENABLE_SIM_TRACE_SPR171041
    rbus.tracerMark("End SPR_171041");
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
