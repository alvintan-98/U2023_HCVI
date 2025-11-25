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
#include <iomanip>

#define TEST_LoadBoardCheck

//-----------------------------------------------------------------------------
namespace {
    const bool isPHX(!(LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix
    const bool isVTAP(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");

    //--------------------------------------------------------------------------
    // Test Constants
    //--------------------------------------------------------------------------
    unsigned int const numWaveformSamples(16);

    PinML const sysTrigOut1Pin("sysTrigOut1"); // Measure trigger - controls the measurement
    PinML const sysTrigOut2Pin("sysTrigOut2"); // Source trigger  - controls the waveform

    StringS const syncRefMeasureTrigger("syncRefMeasureTrigger");
    StringS const syncRefSourceTrigger("syncRefSourceTrigger");

    StringS const StartSyncBurst("StartSyncBurst");
    StringS const StepSyncBurst("StepSyncBurst");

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

    //----------------------------------------------------------------------------
    void DumpCapture(unsigned int line, FloatM2D const &expM2D, FloatM2D const &measM2D) 
    {
        int nSamples(expM2D.GetSize(1));
        int nPins   (expM2D.GetSize(2));

        std::streamsize savedPrecision = std::cout.precision();
        std::cout.precision(2);

        // Header for csv
        std::cout << "sample_num";
        for(int pin(0); pin<nPins; ++pin) {
            for ( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                std::cout << ", P" << pin << "_S" << *sitr << "_exp"
                          << ", P" << pin << "_S" << *sitr << "_meas"
                          << ", %error";
            }
        }
        std::cout << ", DumpCapture_line_" << line << std::endl;

        // Dump comma separated data
        for(int sample(0); sample < nSamples; ++sample) {
            std::cout << std::setw(3) << std::setfill('0') << sample;
            for(int pin(0); pin < nPins; ++pin) {
                for (SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr ) {
                    double exp(expM2D[pin][sample][*sitr]);
                    double meas(measM2D[pin][sample][*sitr]);
                    double err(100*(meas-exp)/exp);
                    std::cout << ", " << std::scientific << exp
                              << ", " << std::scientific << meas
                              << ", " << std::scientific << err;
                }
            }
            std::cout << ", DumpCapture_line_" << line << std::endl;
        }
        std::cout << std::fixed;
        std::cout.precision(savedPrecision);
   }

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
        std::cout << "-- DisplayEvents line " << line << std::endl;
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
    // This class is meant to replace triggers sent out from 
    // a digital pattern execution.
    class TriggerGenerator
    {
    public:
        TriggerGenerator(PinML const &trOut1, PinML const &trOut2, StringS const &syncRef1 = UTL_VOID, StringS const &syncRef2 = UTL_VOID) :
            trOut1(trOut1), trOut2(trOut2), isSyncRef1(syncRef1.Length() > 0), isSyncRef2(syncRef2.Length() > 0) {
            if (isSyncRef1) SYS.ConnectSyncRef(trOut1, syncRef1);
            if (isSyncRef2) SYS.ConnectSyncRef(trOut2, syncRef2);
            if (!IsDMD()) {   // Data sequencer not supported on DMD testers
                PinML PwrPin1("PwrPin1"); // need a real pin to create a HW data sequencer
                std::stringstream ss;
                ss << "Slot" << (*PwrPin1.Begin()).GetSlotNumber()[ActiveSites.Begin().GetValue()];
                LTXC::Core::Resource slotResource(ss.str());
                LTXC::Core::RegisterBus &regBus(slotResource.getInstrument().getRegisterBusByIndex(2));
                LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

                SEQ.SetTimeout(0.5);

                {
                    // Create data sequence to replace original PatternBurst2/StartSyncBurst
                    SEQ.BeginRecording("StartSyncBurst");

                    LTXC::Core::Register &reg(hwc.getRegister());
                    reg.setRegisterBus(regBus); // This will allocate the HW data sequencer

                    SEQ.Wait(5.0e-3); 
                    SYS.GenerateTrigger(trOut1); // trigger measure
                    SYS.GenerateTrigger(trOut2); // trigger source waveform
                    SEQ.Wait(1.0e-3); 
                    SEQ.EndRecording();
                }

                {
                    // Create data sequence to replace original PatternBurst3/StepSyncBurst
                    SEQ.BeginRecording("StepSyncBurst");

                    LTXC::Core::Register &reg(hwc.getRegister());
                    reg.setRegisterBus(regBus); // This will allocate the HW data sequencer

                    SEQ.Wait(1.0e-3); 
                    SYS.GenerateTrigger(trOut1); // trigger measure
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2); // trigger source waveform
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    SEQ.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    SEQ.Wait(0.5e-3); 
                    SEQ.EndRecording();
                }
            }
        }

        ~TriggerGenerator()
        {
            if (isSyncRef1) SYS.DisconnectSyncRef(trOut1);
            if (isSyncRef2) SYS.DisconnectSyncRef(trOut2);
            if(!IsDMD())
                SEQ.DeleteAll();
        }

        bool Run(const StringS &burstName)
        {
            bool timedOut(false);
            if(!IsDMD()) {
                SEQ.SetTimeout(1.0);
                SEQ.Start(burstName);
                timedOut = SEQ.Wait();
                SEQ.Stop();
            }
            else {
                if(burstName == "StartSyncBurst") {
                    // Send triggers to replace original PatternBurst2/StartSyncBurst
                    // 
                    TIME.Wait(5.0e-3); 
                    SYS.GenerateTrigger(trOut1); // trigger measure
                    SYS.GenerateTrigger(trOut2); // trigger source waveform
                    TIME.Wait(1.0e-3); 
                }
                else if(burstName == "StepSyncBurst") {
                    // Send triggers to replace original PatternBurst3/StepSyncBurst
                    TIME.Wait(1.0e-3); 
                    SYS.GenerateTrigger(trOut1); // trigger measure
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2); // trigger source waveform
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut1);
                    TIME.Wait(0.5e-3); 
                    SYS.GenerateTrigger(trOut2);
                    TIME.Wait(0.5e-3); 
                }
            }
            return timedOut;
        }
    private:
        PinML const trOut1, trOut2;
        bool const isSyncRef1, isSyncRef2;
    };
}

#ifdef TEST_LoadBoardCheck
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
  if ( isVTAP )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1706, 0, 100))); // SQA DxV fixture
  else if ( isPHX )
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1505, 0, 100))); // CCTest load board
}
#endif

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Ramp waveform
TEST(VFVMRampWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    ClearEvents();

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    // enum { trigTypeSize = 2 };
    // VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_START, VI_TRIGGER_STEP }; // See SPR170870

    enum { trigTypeSize = 1 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_START };

    PinML const pins("OddPwrPins");
    StringS const waveformName("RampWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[2][16] = {
          { 1.08257, 1.18864, 1.28544, 1.37921, 1.47015, 1.56808, 1.66186, 1.75752, 1.85205, 1.9464, 2.03696, 2.13811, 2.23056, 2.32528, 2.41338, 2.49922 },
          { 1.08257, 1.18864, 1.28544, 1.37921, 1.47015, 1.56808, 1.66186, 1.75752, 1.85205, 1.9464, 2.03696, 2.13811, 2.23056, 2.32528, 2.41338, 2.49922 } };
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    double const visExpectedAvg(1.67);
    double const visToleranceAvg(visExpectedAvg * 0.1); // 10% of expected value
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = visExpectedAvg;
    visExpectedAvgS1D[1] = visExpectedAvg;
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);
    
    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        ClearEvents();
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);
        VI.ClearMeasurements(pins);

        double const startLevel(1.0);
        double const stopLevel(2.5);
        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineRampWaveform(waveformName, pins, startLevel, stopLevel, numWaveformSamples);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate); // If waveformSampleRate == trigger rate it hides the problem. See SPR170870
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);

        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED ); // no-op but required per "use model"

        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        numWaveformSamples,
                        1./waveformSampleRate);
        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));

        CHECK_EQUAL(false, VI.Wait(pins));

        if(DebugTriggers()) {
            DisplayEventConfig(__LINE__);
            DisplayEvents(__LINE__);
        }

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            DumpCapture(__LINE__, visExpectedSampleM2D, resultsM2D);
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D); 
            // DisplayEvents(__LINE__);
            // UTL_DataSeqManager::getInstance().display();
            RunTime.Breakpoint("RampAfterStep", "RampAfterStep");
        } 
        else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);

            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("OddPwrPins");
    StringS const waveformName("TriangleWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[2][16] = {
        {1.0, 1.25, 1.5, 1.75, 2.0, 2.25, 2.5, 2.75, 3.0, 2.75, 2.5, 2.25, 2.0, 1.75, 1.5, 1.25},
        {1.0, 1.25, 1.5, 1.75, 2.0, 2.25, 2.5, 2.75, 3.0, 2.75, 2.5, 2.25, 2.0, 1.75, 1.5, 1.25}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 2.0;
    visExpectedAvgS1D[1] = 2.0;
    double const visToleranceAvg(2.0 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        CHECK_EQUAL( CONNECT_ON,  VI.GetSourceTriggerConnectState( pins, trigType));
        CHECK_EQUAL( CONNECT_ON,  VI.GetMeasureTriggerConnectState( pins, trigType));
        CHECK_EQUAL( syncRefSourceTrigger,  VI.GetSourceTriggerSyncRef( pins,  trigType));
        CHECK_EQUAL( syncRefMeasureTrigger, VI.GetMeasureTriggerSyncRef( pins,  trigType));

        double const startLevel(1.0);
        double const peakLevel(3.0);
        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, numWaveformSamples);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);

        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        numWaveformSamples,
                        1e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            TIME.Wait(0.03); // wait 30 msec
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.StartWaveform(pins);
            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            vmRange,
                            numWaveformSamples,
                            1e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            VI_MEASURE_SAMPLES,
                            vmRange,
                            numWaveformSamples,
                            100e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }
        else {
            VI.StartWaveform(pins);
            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                TIME.Wait(0.03); // wait 30 msec
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM1D resultsM1D;
                VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        CHECK_EQUAL( CONNECT_OFF,  VI.GetSourceTriggerConnectState( pins, trigType));
        CHECK_EQUAL( CONNECT_OFF,  VI.GetMeasureTriggerConnectState( pins, trigType));
        CHECK_EQUAL( "",  VI.GetSourceTriggerSyncRef( pins,  trigType));
        CHECK_EQUAL( "",  VI.GetMeasureTriggerSyncRef( pins,  trigType));

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveformWithOffset)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("OddPwrPins");
    StringS const waveformName("TriangleWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    const UnsignedM& Offset(5);
    const UnsignedM& Samples(10);

    // VIS expected sample results
    double const visExpectedSamples[2][10] = {
        {2.25, 2.5, 2.75, 3.0, 2.75, 2.5, 2.25, 2.0, 1.75, 1.5},
        {2.25, 2.5, 2.75, 3.0, 2.75, 2.5, 2.25, 2.0, 1.75, 1.5}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 2.325;
    visExpectedAvgS1D[1] = 2.325;
    double const visToleranceAvg(2.325 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const startLevel(1.0);
        double const peakLevel(3.0);
        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, numWaveformSamples);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins, Offset, Samples);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        Samples,
                        1e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(Samples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            TIME.Wait(0.03); // wait 30 msec
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(Samples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.SelectWaveform(waveformName, pins, Offset, Samples);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(Samples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            vmRange,
                            Samples,
                            1e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins, Offset, Samples);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            VI_MEASURE_SAMPLES,
                            vmRange,
                            Samples,
                            100e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(Samples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Sine waveform
TEST(VFVMSineWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_START, VI_TRIGGER_STEP }; // See SPR170870

    PinML const pins("OddPwrPins");
    StringS const waveformName("SineWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[2][16] = {
      {2.07138, 2.44629, 2.6619, 2.6854, 2.51321, 2.17155, 1.71242, 1.20573, 0.728616, 0.353714, 0.138099, 0.114598, 0.286787, 0.628453, 1.08758, 1.59427},
      {2.07138, 2.44629, 2.6619, 2.6854, 2.51321, 2.17155, 1.71242, 1.20573, 0.728616, 0.353714, 0.138099, 0.114598, 0.286787, 0.628453, 1.08758, 1.59427}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.2);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.4;
    visExpectedAvgS1D[1] = 1.4;
    double const visToleranceAvg(1.4 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID; 

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const amplitude(1.3);
        double const offset(1.4);
        double const phase(0.15);
        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineSineWaveform(waveformName,
                              pins,
                              amplitude,
                              offset,
                              waveformSampleRate/numWaveformSamples,
                              phase,
                              numWaveformSamples,
                              VI_FORCE_V);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        numWaveformSamples,
                        1.0/waveformSampleRate);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        TIME.Wait(0.03); // wait 30 msec
        if (trigType == VI_TRIGGER_STEP) {  
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            // DumpCapture(__LINE__, visExpectedSampleM2D, resultsM2D); // FIXME
            // CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D); // FIXME
        } 
        else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            // if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg); // FIXME
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
 
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("OddPwrPins");
    StringS const waveformName("ArbitraryWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[2][16] = {
      {0.5, 0.65625, 0.8125, 0.96875, 1.125, 1.28125, 1.4375, 1.59375, 1.75, 1.90625, 2.0625, 2.21875, 2.375, 2.53125, 2.6875, 2.84375},
      {0.5, 0.65625, 0.8125, 0.96875, 1.125, 1.28125, 1.4375, 1.59375, 1.75, 1.90625, 2.0625, 2.21875, 2.375, 2.53125, 2.6875, 2.84375}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.672;
    visExpectedAvgS1D[1] = 1.672;
    double const visToleranceAvg(1.672 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    FloatS1D dataS1D(numWaveformSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (unsigned int i = 0; i < numWaveformSamples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = 0.5 + i * (2.5/numWaveformSamples);
    }

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID; 

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineWaveform (waveformName, pins);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName, dataS1D);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        numWaveformSamples,
                        1e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));
        if (trigType == VI_TRIGGER_STEP) {  
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            vmRange,
                            numWaveformSamples,
                            1e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            VI_MEASURE_SAMPLES,
                            vmRange,
                            numWaveformSamples,
                            10e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 Source pins, 2 Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveformWithOffset)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("OddPwrPins");
    StringS const waveformName("ArbitraryWaveform");
    double const vmRange(6.0);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    const UnsignedM& Offset(5);
    const UnsignedM& Samples(10);

    // VIS expected sample results
    double const visExpectedSamples[2][10] = {
      {1.28125, 1.4375, 1.59375, 1.75, 1.90625, 2.0625, 2.21875, 2.375, 2.53125, 2.6875},
      {1.28125, 1.4375, 1.59375, 1.75, 1.90625, 2.0625, 2.21875, 2.375, 2.53125, 2.6875}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.969;
    visExpectedAvgS1D[1] = 1.969;
    double const visToleranceAvg(1.969 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    FloatS1D dataS1D(numWaveformSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (unsigned int i = 0; i < numWaveformSamples; ++i, ++dataS1DItr) {
        (*dataS1DItr) = 0.5 + i * (2.5/numWaveformSamples);
    }

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        FloatM1D utlVoidM1D(pins.GetNumPins());
        utlVoidM1D = UTL_VOID;
        FloatM2D utlVoidM2D(pins.GetNumPins());
        utlVoidM2D = UTL_VOID;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsI(pins, 0.1);
        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const waveformRange(6.0);
        double const waveformSampleRate(1000.0);
        VI.DefineWaveform (waveformName, pins);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName, dataS1D);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins, Offset, Samples);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_V,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        vmRange,
                        Samples,
                        1e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(Samples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(Samples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.SelectWaveform(waveformName, pins, Offset, Samples);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(Samples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            vmRange,
                            Samples,
                            1e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins, Offset, Samples);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_V,
                            VI_MEASURE_SAMPLES,
                            vmRange,
                            Samples,
                            10e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(Samples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(IFIMTriangleWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("EvenPwrPins");
    StringS const waveformName("TriangleWaveform");
    double const imRange(0.3e-6);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // visExpectedSamples values calculated as
    // (-ForcedValues) * 0.5
    // then resulting array (waveform) is rotated to the left by one sample
    double const visExpectedSamples[2][16] = {
      {60.0e-9, 70e-9, 80e-9, 90e-9, 100e-9, 110e-9, 120e-9, 130e-9, 120e-9, 110e-9, 100e-9, 90e-9, 80e-9, 70e-9, 60e-9, 50e-9},
      {60.0e-9, 70e-9, 80e-9, 90e-9, 100e-9, 110e-9, 120e-9, 130e-9, 120e-9, 110e-9, 100e-9, 90e-9, 80e-9, 70e-9, 60e-9, 50e-9}};
    double const visToleranceSamples[2][16] = {
      {6.0e-9, 7.0e-9, 8.0e-9, 9.0e-9, 10.0e-9, 11.0e-9, 12.0e-9, 13.0e-9, 12.0e-9, 11.0e-9, 10.0e-9, 9.0e-9, 8.0e-9, 7.0e-9, 6.0e-9, 5.0e-9},
      {6.0e-9, 7.0e-9, 8.0e-9, 9.0e-9, 10.0e-9, 11.0e-9, 12.0e-9, 13.0e-9, 12.0e-9, 11.0e-9, 10.0e-9, 9.0e-9, 8.0e-9, 7.0e-9, 6.0e-9, 5.0e-9}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visToleranceSamples);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 90e-9;
    visExpectedAvgS1D[1] = 90e-9;
    double const visToleranceAvg(90e-9 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsV(pins, 6.0, -6.0);
        VI.Force(pins, VI_FORCE_I, 0.1e-6, 0.3e-6, 6.0);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const startLevel(100e-9);
        double const peakLevel(260e-9);
        double const waveformRange(0.3e-6);
        double const waveformSampleRate(4000.0);
        VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, numWaveformSamples, VI_FORCE_I);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_I,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        imRange,
                        numWaveformSamples,
                        0.25e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            TIME.Wait(0.03); // wait 30 mSec
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);


            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_I,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            imRange,
                            numWaveformSamples,
                            0.25e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_I,
                            VI_MEASURE_SAMPLES,
                            imRange,
                            numWaveformSamples,
                            100e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_I, 0.0, 0.3e-6, 6);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

//----------------------------------------------------------------------------
// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(IFIMArbitraryWaveform)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START }; // See SPR170870

    PinML const pins("EvenPwrPins");
    StringS const waveformName("ArbitraryWaveform");
    double const imRange(0.3e-6);

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // visExpectedSamples values calculated as
    // (-ForcedValues) * 0.5
    // then resulting array (waveform) is rotated to the left by one sample
    double const visExpectedSamples[2][16] = {
      {55e-9, 60e-9, 65e-9, 70e-9, 75e-9, 80e-9, 85e-9, 90e-9, 95e-9, 100e-9, 105e-9, 110e-9, 115e-9, 120e-9, 125e-9, 50e-9},
      {55e-9, 60e-9, 65e-9, 70e-9, 75e-9, 80e-9, 85e-9, 90e-9, 95e-9, 100e-9, 105e-9, 110e-9, 115e-9, 120e-9, 125e-9, 50e-9}};
    double const visToleranceSamples[2][16] = {
      {5.5e-9, 6.0e-9, 6.5e-9, 7.0e-9, 7.5e-9, 8.0e-9, 8.5e-9, 9.0e-9, 9.5e-9, 10.0e-9, 10.5e-9, 11.0e-9, 11.5e-9, 12.0e-9, 12.5e-9, 5.0e-9},
      {5.5e-9, 6.0e-9, 6.5e-9, 7.0e-9, 7.5e-9, 8.0e-9, 8.5e-9, 9.0e-9, 9.5e-9, 10.0e-9, 10.5e-9, 11.0e-9, 11.5e-9, 12.0e-9, 12.5e-9, 5.0e-9}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visToleranceSamples);

    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 87.5e-9;
    visExpectedAvgS1D[1] = 87.5e-9;
    double const visToleranceAvg(87.5e-9 * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    FloatS1D dataS1D(numWaveformSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (unsigned int i = 0; i < numWaveformSamples; ++i, ++dataS1DItr) {
      (*dataS1DItr) = 100e-9 + i * 10e-9;
    }

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(0.002);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);
        std::cout << "trigType = " << ((trigType == VI_TRIGGER_STEP) ? "VI_TRIGGER_STEP" : "VI_TRIGGER_START") << std::endl;

        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsV(pins, 6.0, -6.0);
        VI.Force(pins, VI_FORCE_I, 0.1e-6, 0.3e-6, 6.0);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

        double const waveformRange(0.3e-6);
        double const waveformSampleRate(4000.0);
        VI.DefineWaveform (waveformName, pins, VI_FORCE_I);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName, dataS1D);

        VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED );
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.StartMeasure(pins,
                        VI_MEASURE_I,
                        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                        imRange,
                        numWaveformSamples,
                        0.25e-3);

        // Generate triggers with sync connected
        if (trigType == VI_TRIGGER_STEP)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
        else
            CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        } 
        else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            if(!IsSim()) CHECK_EQUAL(numWaveformSamples, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(pins, resultsM1D, utlVoidM1D);
            std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedAvgM1D << ", meas, " << resultsM1D << std::endl;
            if(!IsSim()) CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);

        if (trigType == VI_TRIGGER_STEP) {
            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);
            // Generate triggers with sync connected
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // start measure without sending the triggers
            VI.StartWaveform(pins);
            VI.StartMeasure(pins,
                            VI_MEASURE_I,
                            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
                            imRange,
                            numWaveformSamples,
                            0.25e-3);

            CHECK_EQUAL(true, VI.Wait(pins)); // should timeout.
            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << 0 << ", meas, " << UnsignedResults << std::endl;
                CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);

            // Disconnect destination sync triggers
            VI.DisconnectSourceTrigger(pins, trigType);
            VI.DisconnectMeasureTrigger(pins, trigType);

            // Re-connect destination sync triggers
            VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
            VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);

            VI.SelectWaveform(waveformName, pins);
            VI.PrepareWaveform();
            VI.StartWaveform(pins);

            // start measure
            VI.StartMeasure(pins,
                            VI_MEASURE_I,
                            VI_MEASURE_SAMPLES,
                            imRange,
                            numWaveformSamples,
                            10e-6);

            // Generate triggers with sync connected (after re-connecting sync triggers)
            CHECK_EQUAL(false, trigGen.Run(StepSyncBurst));
            CHECK_EQUAL(false, VI.Wait(pins));

            {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(numWaveformSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(pins, resultsM2D, utlVoidM2D);
                std::cout << "-- line, " << __LINE__ << ", exp, " << visExpectedSampleM2D << ", meas, " << resultsM2D << std::endl;
                if(!IsSim()) CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(pins);
            VI.StopWaveform(pins);
        }

        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_I, 0.0, 0.3e-6, 6);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);
        VI.DisconnectRipple(pins);

        VI.DeleteWaveform(waveformName);
    }
}

TEST(ForceVAfterWaveformStopped)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
 
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    PinML const pins("OddPwrPins");
    unsigned int const numPins(pins.GetNumPins());
    double const forceVRange(6.0);
    double const measVRange(forceVRange);
    double const measVTolerance(0.005 * measVRange); // that is 0.5% of measVRange
    double const waveformSampleRate(50000.0);
    double const measDelay(1.0 / waveformSampleRate);
    unsigned int const numWaveformSamples(200);
    double const vForce(0.300); // ForceV to 300mV
    double const waveformStartValue(0.5); // set waveform start to 500mV
    double const percent(0.10); // 10% of value
    FloatM1D const expectedResultM1D(numPins, vForce);
    FloatM1D const beforeForceExpectedResultM1D(numPins, waveformStartValue);
    double const measBeforeForceTol(percent * waveformStartValue);
    unsigned int const numMeasSamples(1);

    enum { waveformTypeSize = 4 };
    VI_WAVEFORM_TYPE waveformTypes[waveformTypeSize] = { VI_WAVEFORM_ARBITRARY, VI_WAVEFORM_SINE, VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE };
    StringS const waveformNames[waveformTypeSize]    = { "ArbitraryWaveform",   "SineWaveform",   "RameWaveform",   "TriangleWaveform"   };

    // Initialize
    VI.Initialize(pins);

    VI.InitializeMeasure(pins);
    VI.SetMeasureVRange(pins, measVRange);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2.0e-3); // 2 msec timeout

    // Test for each waveform type
    for (int waveformTypeIdx = 0; waveformTypeIdx < waveformTypeSize; ++waveformTypeIdx) {
        VI_WAVEFORM_TYPE const waveformType(waveformTypes[waveformTypeIdx]);
        StringS const waveformName(waveformNames[waveformTypeIdx]);

        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);
        TIME.Wait(1.0e-3);

        // To verify this fix, we need to force V to a value before generate waveform and force V to the same value after stop waveform
        // need to set up pin force range before load waveform
        VI.ForceV(pins, vForce, forceVRange);

        // Define and load waveform
        switch (waveformType) {
            case VI_WAVEFORM_ARBITRARY: {
                FloatS1D dataS1D(numWaveformSamples, 0.0);
		dataS1D[0] = waveformStartValue;
		for (unsigned int i = 1; i < numWaveformSamples; ++i) {
		    dataS1D[i] = 1.8;
		}
		VI.DefineWaveform(waveformName, pins, VI_FORCE_V);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceVRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName, dataS1D);
            }
            break;

            case VI_WAVEFORM_SINE: {
                double const amplitude(1.0);
		double const offset(waveformStartValue);
		double const phase(0.0);
		VI.DefineSineWaveform(waveformName, pins, amplitude, offset, waveformSampleRate/numWaveformSamples, phase, numWaveformSamples, VI_FORCE_V);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceVRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName);
            }
            break;

            case VI_WAVEFORM_RAMP: {
                double const startLevel(waveformStartValue);
		double const stopLevel(1.8);
		VI.DefineRampWaveform(waveformName, pins, startLevel, stopLevel, numWaveformSamples);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceVRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName);
            }
            break;

            case VI_WAVEFORM_TRIANGLE: {
                double const startLevel(waveformStartValue);
		double const peakLevel(1.8);
		VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, numWaveformSamples, VI_FORCE_V);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceVRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName);
            }
            break;
        }

        VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, syncRefMeasureTrigger);

        // Start waveform
        VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
        VI.StartWaveform(pins);

        // start measure
        VI.ClearMeasurements(pins);
        VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, measVRange, numMeasSamples, measDelay);

        // Generate triggers with sync connected
        CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
        CHECK_EQUAL(false, VI.Wait(pins));

        // Measure before forcing voltage and after waveform generation
	UnsignedM1D measCountM1D(numPins, 0);
	VI.ReadMeasureCount(pins, measCountM1D, measCountM1D);
	CHECK_EQUAL(numMeasSamples, measCountM1D);
        FloatM1D beforeForceResultsM1D(numPins, 0.0);
        VI.ReadMeasureAverage(pins, beforeForceResultsM1D, beforeForceResultsM1D);
        if(!IsSim()) CHECK_CLOSE(beforeForceExpectedResultM1D, beforeForceResultsM1D, measBeforeForceTol);

        // Cannot test re-forcing voltage that was programed before loading waveform because
        // VIS16/VI1x physical driver forces the offset voltage for Sine waveform during load waveform
        // or 0V for other waveforms during prepare waveform. This already changes the vforce caches.

        // Stop waveform
        VI.StopWaveform(pins); // dirty the force caches here
	// In StartWaveform, service layer function was called to setMGate to On but never set it to Off in StopWaveform. Only DisconnectRipple set it to Off
        VI.DisconnectRipple(pins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);

        // force V after stop the waveform and make sure the force value is actually set on hardware
        VI.ForceV(pins, vForce, forceVRange);
        TIME.Wait(1.0e-3);

        // Measure after forcing voltage
        FloatM1D afterForceResultsM1D(numPins, 0.0);
        VI.MeasureVAverage(pins, afterForceResultsM1D, afterForceResultsM1D);
        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedResultM1D << ", meas, " << afterForceResultsM1D << std::endl;
        if(!IsSim()) CHECK_CLOSE(expectedResultM1D, afterForceResultsM1D, measVTolerance);

	//
	VI.Force(pins, VI_FORCE_V, 0.0, 6.0, 0.2);
        TIME.Wait(1.0e-3);

        // Gate off and disconncect
        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);

        VI.DeleteWaveform(waveformName);
    }
}

TEST(ForceIAfterWaveformStopped)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);
 
    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    TriggerGenerator trigGen(sysTrigOut1Pin, sysTrigOut2Pin, syncRefMeasureTrigger, syncRefSourceTrigger);

    PinML const pins("EvenPwrPins");
    unsigned int const numPins(pins.GetNumPins());
    double const forceIRange(300.0e-9);
    double const measIRange(forceIRange);
    double const measITolerance(0.005 * measIRange); // that is 0.5% of measIRange
    double const waveformSampleRate(50000.0);
    double const measDelay(1.0 / waveformSampleRate);
    unsigned int const numWaveformSamples(200);
    double const iForce(30.0e-9); // ForceI to 30nA
    double const waveformStartValue(50.0e-9); // set waveform start to 50nA
    double const percent(0.10); // 10% of value
    // Due to a firmware bug in waveform generation, half of waveform data is generated
    // When fixing SPR170860/SPR183399, make sure to remove the waveformDataFactor.
    double const waveformDataFactor(0.5);
    FloatM1D const expectedResultM1D(numPins, iForce);
    FloatM1D beforeForceExpectedResultM1D(numPins, waveformStartValue);
    double measBeforeForceTol(percent * waveformStartValue);
    unsigned int const numMeasSamples(1);

    enum { waveformTypeSize = 4 };
    VI_WAVEFORM_TYPE waveformTypes[waveformTypeSize] = { VI_WAVEFORM_ARBITRARY, VI_WAVEFORM_SINE, VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE };
    StringS const waveformNames[waveformTypeSize]    = { "ArbitraryWaveform",   "SineWaveform",   "RameWaveform",   "TriangleWaveform"   };

    // Initialize
    VI.Initialize(pins);

    VI.InitializeMeasure(pins);
    VI.SetMeasureIRange(pins, measIRange);
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2.0e-3); // 2 msec timeout

    // Test for each waveform type
    for (int waveformTypeIdx = 0; waveformTypeIdx < waveformTypeSize; ++waveformTypeIdx) {
        VI_WAVEFORM_TYPE const waveformType(waveformTypes[waveformTypeIdx]);
        StringS const waveformName(waveformNames[waveformTypeIdx]);

	VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Gate(pins, VI_GATE_ON);
	TIME.Wait(1.0e-3);

	// To verify this fix, we need to force I to a value before generate waveform and force I to the same value after stop waveform
	// need to set up pin force range before load waveform
	VI.ForceI(pins, iForce, forceIRange);
    
	// Define and load waveform
	switch (waveformType) {
	    case VI_WAVEFORM_ARBITRARY: {
	        // It is an issue described in SPR170860: Arbitrary waveform forces only half of current
	        beforeForceExpectedResultM1D = waveformDataFactor * waveformStartValue;
                measBeforeForceTol = percent * waveformDataFactor * waveformStartValue;
	        FloatS1D dataS1D(numWaveformSamples, 0.0);
		dataS1D[0] = waveformStartValue;
		for (unsigned int i = 1; i < numWaveformSamples; ++i) {
		    dataS1D[i] = 200.0e-9;
		}
		VI.DefineWaveform(waveformName, pins, VI_FORCE_I);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceIRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName, dataS1D);
	    }
	    break;

	    case VI_WAVEFORM_SINE: {
	        beforeForceExpectedResultM1D = waveformStartValue;
                measBeforeForceTol = percent * waveformStartValue;
	        double const amplitude(150.0e-9);
		double const offset(waveformStartValue);
		double const phase(0.0);
		VI.DefineSineWaveform(waveformName, pins, amplitude, offset, waveformSampleRate/numWaveformSamples, phase, numWaveformSamples, VI_FORCE_I);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceIRange);
		VI.SetWaveformLoopCount(waveformName, 1);
	        VI.LoadWaveform(waveformName);
	    }
	    break;

	    case VI_WAVEFORM_RAMP: {
                // It is an issue described in SPR170860: Ramp waveform forces only half of current
	        beforeForceExpectedResultM1D = waveformDataFactor * waveformStartValue;
                measBeforeForceTol = percent * waveformDataFactor * waveformStartValue;
	        double const startLevel(waveformStartValue);
		double const stopLevel(200.0e-9);
		VI.DefineRampWaveform(waveformName, pins, startLevel, stopLevel, numWaveformSamples, VI_FORCE_I);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceIRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName);
	    }
	    break;

	    case VI_WAVEFORM_TRIANGLE: {
                // It is an issue described in SPR170860: Arbitrary waveform forces only half of current
                beforeForceExpectedResultM1D = waveformDataFactor * waveformStartValue;
                measBeforeForceTol = percent * waveformDataFactor * waveformStartValue;
	        double const startLevel(waveformStartValue);
		double const peakLevel(200.0e-9);
		VI.DefineTriangleWaveform(waveformName, pins, startLevel, peakLevel, numWaveformSamples, VI_FORCE_I);
		VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
		VI.SetWaveformRange(waveformName, forceIRange);
		VI.SetWaveformLoopCount(waveformName, 1);
		VI.LoadWaveform(waveformName);
	    }
	    break;
	}

	VI.ConnectSourceTrigger(pins, VI_TRIGGER_START, syncRefSourceTrigger);
	VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, syncRefMeasureTrigger);

	// Start waveform
	VI.ConnectRipple(pins, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
	VI.SelectWaveform(waveformName, pins);
	VI.PrepareWaveform();
	VI.StartWaveform(pins);

	// start measure
	VI.ClearMeasurements(pins);
	VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, measIRange, numMeasSamples, measDelay);

	// Generate triggers with sync connected
        CHECK_EQUAL(false, trigGen.Run(StartSyncBurst));
	CHECK_EQUAL(false, VI.Wait(pins));

	// Measure before forcing current and after waveform generation
	UnsignedM1D measCountM1D(numPins, 0);
	VI.ReadMeasureCount(pins, measCountM1D, measCountM1D);
	CHECK_EQUAL(numMeasSamples, measCountM1D);
	FloatM1D beforeForceResultsM1D(numPins, 0.0);
	VI.ReadMeasureAverage(pins, beforeForceResultsM1D, beforeForceResultsM1D);
	if(!IsSim()) CHECK_CLOSE(beforeForceExpectedResultM1D, beforeForceResultsM1D, measBeforeForceTol);

        // Cannot test re-forcing current that was programed before loading waveform because
        // VIS16/VI1x physical driver forces the offset current for Sine waveform during load waveform
        // or 0A for other waveforms during prepare waveform. This already changes the iforce caches.

	// Stop waveform
	VI.StopWaveform(pins); // dirty the force caches here
	// In StartWaveform, service layer function was called to setMGate to On but never set it to Off in StopWaveform. Only DisconnectRipple set it to Off
	VI.DisconnectRipple(pins);

	// Disconnect sync triggers
        VI.DisconnectSourceTrigger(pins, VI_TRIGGER_START);
        VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);

	// force I after stop the waveform and make sure the force value is actually set on hardware
	VI.ForceI(pins, iForce, forceIRange);
	TIME.Wait(1.0e-3);

	// Measure after forcing current
	FloatM1D afterForceResultsM1D(numPins, 0.0);
	VI.MeasureIAverage(pins, afterForceResultsM1D, afterForceResultsM1D);
        std::cout << "-- line, " << __LINE__ << ", exp, " << expectedResultM1D << ", meas, " << afterForceResultsM1D << std::endl;
	if(!IsSim()) CHECK_CLOSE(expectedResultM1D, afterForceResultsM1D, measITolerance);

	//
	VI.Force(pins, VI_FORCE_I, 0.0, 0.3e-6, 6);
        TIME.Wait(1.0e-3);

	// Gate off and disconncect
	VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
	VI.Disconnect(pins);

	VI.DeleteWaveform(waveformName);
    }
}

TEST(RampWaveform_170870)
{
    std::string testName(TestName(__PRETTY_FUNCTION__));
    TestMsg tm(testName);

    ClearEvents();

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    SYS.ConnectSyncRef(sysTrigOut1Pin, syncRefMeasureTrigger);
    SYS.ConnectSyncRef(sysTrigOut2Pin, syncRefSourceTrigger);

    enum { trigTypeSize = 1 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

    struct RampStepTriggerTest
    {
        VI_FORCE_TYPE forceType;
        double clamp;
        double range;
        unsigned int samples;
        double startLevel;
        double stopLevel;
        unsigned int triggerTimes;
    };

    RampStepTriggerTest tests[] = {
        // ForceType    Clamp   Range    Samples     StartLevel      StopLevel       TriggerTimes
        {  VI_FORCE_V,  0.1,    6.0,     16,         1.0,            1.75,           8},
        {  VI_FORCE_I,  6,      0.3e-6,  16,         100e-9,         130e-9,         8},
    };

    PinML const pins("EvenPwrPins");
    StringS const waveformName("RampWaveform");

    unsigned int const numPins(pins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(1);
    for (int i = 0; i < sizeof(tests)/sizeof(tests[0]); i++) {
        std::cout << "trigType = VI_TRIGGER_STEP, " << "Waveform range = " << tests[i].range << ", Step size = " << (tests[i].stopLevel - tests[i].startLevel) / tests[i].samples << std::endl;

        VI_TRIGGER_TYPE trigType = VI_TRIGGER_STEP;

        ClearEvents();
        VI.Gate(pins, VI_GATE_OFF_LOZ);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(pins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(pins, 2e32);
        VI.InitializeMeasure(pins);

        VI.SetClampsV(pins, 6.0, -6.0);
        VI.SetMeasureIRange(pins, 0.1);
        VI.Force(pins, tests[i].forceType, 0.1e-6, tests[i].range, tests[i].clamp);
        TIME.Wait(0.002); // wait 2 msec

        // Connect sync triggers
        VI.ConnectSourceTrigger(pins, trigType, syncRefSourceTrigger);
        VI.ConnectMeasureTrigger(pins, trigType,syncRefMeasureTrigger);
        VI.ClearMeasurements(pins);

        double const startLevel(tests[i].startLevel);
        double const stopLevel(tests[i].stopLevel);
        double const waveformRange(tests[i].range);
        double const waveformSampleRate(1000.0);
        double const stepSize((stopLevel - startLevel) / tests[i].samples);

        // VIS expected sample results
        FloatS2D visExpectedSamples(2, tests[i].samples, 0);
        double lastValue = 0;
        for (int j = 0; j < tests[i].samples; j++)
        {
            if (tests[i].forceType == VI_FORCE_V)
            {
                if (j < tests[i].triggerTimes + 1)
                {
                    lastValue = startLevel + stepSize * j;
                }
                
                visExpectedSamples[0][j] = lastValue;
                visExpectedSamples[1][j] = lastValue;
            }
            else
            {
                if (j < tests[i].triggerTimes + 1)
                {
                    lastValue = (stopLevel - stepSize * j) / 2;
                }
                
                visExpectedSamples[0][j] = lastValue;
                visExpectedSamples[1][j] = lastValue;
            }
        }

        FloatM2D const visExpectedSampleM2D(visExpectedSamples);
        FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);

        VI.DefineRampWaveform(waveformName, pins, startLevel, stopLevel, tests[i].samples, tests[i].forceType);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate); // If waveformSampleRate == trigger rate it hides the problem. See SPR170870
        VI.SetWaveformLoopCount(waveformName, 1);
        VI.LoadWaveform(waveformName);
        VI.SelectWaveform(waveformName, pins);
        VI.PrepareWaveform();
            
        // start measure
        VI.StartMeasure(pins,
                        tests[i].forceType == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I,
                        VI_MEASURE_SAMPLES,
                        tests[i].range,
                        tests[i].samples,
                        1.0/waveformSampleRate
                        );        
        VI.StartWaveform(pins);     
        TIME.Wait(0.002);        
        
        // Generate triggers with sync connected    
        for (int triggerTime = 0; triggerTime < tests[i].samples; triggerTime++)
        {
            SYS.GenerateTrigger(sysTrigOut1Pin); // trigger measure

            if (triggerTime < tests[i].triggerTimes)
            {
                SYS.GenerateTrigger(sysTrigOut2Pin); // trigger source waveform
            }

            TIME.Wait(0.001);
        }

        VI.Wait(pins);

        if(DebugTriggers()) {
            DisplayEventConfig(__LINE__);
            DisplayEvents(__LINE__);
        }

        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(tests[i].samples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(pins, resultsM2D, 0);
        CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        // DumpCapture(__LINE__, visExpectedSampleM2D, resultsM2D);
        VI.ClearMeasurements(pins);
        VI.StopWaveform(pins);
        // Disconnect all sync triggers
        VI.DisconnectSourceTrigger(pins, trigType);
        VI.DisconnectMeasureTrigger(pins, trigType);

        VI.Force(pins, VI_FORCE_V, 0.0, tests[i].range, 0.1);
        TIME.Wait(0.002);

        VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(pins);

        VI.DeleteWaveform(waveformName);
    }
    SYS.DisconnectSyncRef(sysTrigOut1Pin);
    SYS.DisconnectSyncRef(sysTrigOut2Pin);
}
