////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      viHdviSyncSSiteLIB.cpp
//
// Description:
//      Hardware unit test for testing HDVI SyncRef operations.
//
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "CSCHDVIRegDef.h"
#include <cmath>
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include <testerbus/manager/TesterBusIf.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  const double MAX_CURRENT(CSCHDVI::VIS_IRANGE_256mA);   // +256 mA
  const double MIN_CURRENT(-CSCHDVI::VIS_IRANGE_256mA);  // -256 mA
  const double MAX_VCLAMP(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VCLAMP(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_ICLAMP(CSCHDVI::VIS_IRANGE_256mA);    // +256 mA
  const double MIN_ICLAMP(-CSCHDVI::VIS_IRANGE_256mA);   // -256 mA
  const double tolerancePercent(0.15);

  unsigned int const trigSamples(16);

  // <add local helpers here>

  // ***************************************************************************** 

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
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


}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
}

// ***************************************************************************** 

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(VFVMRampWaveform)
{
    ClearEvents();
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { sourceSize = 2, trigTypeSize = 2, gangSize = 3, rangeSize = 3 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4};

    StringS const waveformName("RampWaveform");
    double const waveformRanges[rangeSize] = { 1.8, 1.8, 6.0 };
    double const vfRanges[rangeSize]       = { 1.8, 6.0, 1.8 };
    double const ifRange(MAX_CURRENT);
    double const vClamp(6.0);
    double const iClamp(MAX_CURRENT);

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1},
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1},
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);

    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    Breakpoint("before_SetDriveState");
    DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
    Breakpoint("after_SetDriveState");

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const sourcePins(sourcePinGroups[gangIdx]);
      PinML const measPins(measPinGroups[gangIdx]);
      PinML const allPins(sourcePins + measPins);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

      unsigned int const numPins(measPins.GetNumPins());
      FloatM1D utlVoidM1D(numPins);
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(numPins);
      utlVoidM2D = UTL_VOID;

      // VIS expected average results
      FloatS1D visExpectedAvgS1D(numPins);
      visExpectedAvgS1D[0] = 0.3;
      for (unsigned int j = 1; j < numPins; ++j)
        visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
      double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
      FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

      // PAS expected average results
      FloatS1D pasExpectedAvgS1D(numPins);
      pasExpectedAvgS1D[0] = 0.28; // this value depends on how long is the first and second triggers
      for (unsigned int j = 1; j < numPins; ++j)
        pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
      double const pasToleranceAvg(pasExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
      FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

      for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
        VI_SOURCE_TYPE const source(sources[sourceIdx]);
        if (source == VI_SOURCE_PAS && gangMultiplier > 1)
          continue;

        VI.SetSource(sourcePins, source);

        for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
          VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

          for (int rangeIdx(0); rangeIdx < rangeSize; ++rangeIdx) {
            double const vfRange(vfRanges[rangeIdx]);
            double const vmRange(vfRange);
            double const waveformRange(waveformRanges[rangeIdx]);

            VI.Gate(allPins, VI_GATE_OFF_LOZ);
            VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
            VI.Gate(allPins, VI_GATE_ON);

            VI.SetInvalidMeasureValue(measPins, 2e32);
            VI.InitializeMeasure(measPins);

            // rangeIdx = 0: waveform range (set by user) = 1.8V, pin range = 1.8V
            // rangeIdx = 1: waveform range (peak of waveform data) = 1.8V, pin range = 6V
            // rangeIdx = 2: waveform range (set by user) = 6V, pin range = 1.8V
            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp*gangMultiplier);

            VI.Force(measPins, VI_FORCE_I, 0.001, ifRange*gangMultiplier, vClamp);
            TIME.Wait(0.002); // wait 2 msec

            double startLevel(0.1);
            double stopLevel(1.6);
            if (source == VI_SOURCE_PAS) {
              startLevel = 0.1;
              stopLevel = 0.4;
            }
            unsigned int const waveformSamples(trigSamples);
            double const waveformSampleRate(10000.0);
            VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);

            // rangeIdx = 0: waveform range (set by user) = 1.8V, pin range = 1.8V, load waveform range = 1.8V
            // rangeIdx = 1: waveform range (peak of waveform data) = 1.8V, pin range = 6V, load waveform range = 6V
            // rangeIdx = 2: waveform range (set by user) = 6V, pin range = 1.8V, load waveform range = 6V
            if (rangeIdx != 1)
              VI.SetWaveformRange(waveformName, waveformRange);

            VI.LoadWaveform(waveformName);
            // SPR182286: test the HDVI idriver not to report error if sample rate is not set
            // in VIS source or the trigger is step.
            if (source == VI_SOURCE_PAS && trigType == VI_TRIGGER_START)
              VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

            // Connect sync triggers
            DIGITAL.ConnectSyncRefTrigger(
              "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectSyncRefTrigger(
              "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

            // rangeIdx = 0: waveform range (set by user) = 1.8V, pin range = 1.8V, load waveform range = 1.8V, prepare waveform = 1.8V
            // rangeIdx = 1: waveform range (peak of waveform data) = 1.8V, pin range = 6V, load waveform range = 6V, prepare waveform = 6V
            // rangeIdx = 2: waveform range (set by user) = 6V, pin range = 1.8V, load waveform range = 6V, set pin waveform range to 6V to match load waveform
            if (rangeIdx == 2) {
              // set pin (or hardware) range before prepare waveform to match the loaded waveform range
              VI.Force(sourcePins, VI_FORCE_V, 0.0, waveformRange, iClamp*gangMultiplier);
            }

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
              vmRange,
              (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
              10e-6);
            Breakpoint("Before_Burst");

            // Execute pattern with sync connected
            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);

            //LTXC::Core::TesterBusIf().displayEvents(std::cout); // use for debug sync purpose
            Breakpoint("After_Burst");

            CHECK_EQUAL(false, VI.Wait(measPins));

            if (trigType == VI_TRIGGER_STEP) {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
              else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
            } else {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(1, UnsignedResults);
              FloatM1D resultsM1D;
              VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
              if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
              else
                CHECK_CLOSE(pasExpectedAvgM1D, resultsM1D, pasToleranceAvg);
            }
            VI.ClearMeasurements(measPins);

            if (trigType == VI_TRIGGER_STEP) {

              // Re-execute pattern with sync connected
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              CHECK_EQUAL(false, VI.Wait(measPins));

              {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(trigSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                if (source == VI_SOURCE_VIS)
                  CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
                else
                  CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
              }
              VI.ClearMeasurements(measPins);

              // Since this is a negative test to test the time,
              // reduce the timeout to be faster
              VI.SetTimeout(0.1); // 100 mili sec timeout

              // Disconnect sync triggers
              VI.DisconnectSourceTrigger(sourcePins, trigType);
              VI.DisconnectMeasureTrigger(measPins, trigType);
              DIGITAL.DisconnectSyncRef("Sync1");
              DIGITAL.DisconnectSyncRef("Sync2");

              // Re-execute pattern without sync connected
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              CHECK_EQUAL(true, VI.Wait(measPins));

              {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(0, UnsignedResults);
              }
              VI.ClearMeasurements(measPins);

              // After done with a negative test, restore back the 2 second timeout
              VI.SetTimeout(2); // 2 sec timeout

              VI.StopWaveform(sourcePins);

              // Re-connect sync triggers
              DIGITAL.ConnectSyncRefTrigger(
                "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
              DIGITAL.ConnectSyncRefTrigger(
                "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
              VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
              VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

              VI.SelectWaveform(waveformName, sourcePins);
              VI.PrepareWaveform();
              VI.StartWaveform(sourcePins);

              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                VI_MEASURE_SAMPLES,
                vmRange,
                trigSamples,
                10e-6);

              // Execute pattern with sync connected (after re-connecting sync triggers)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              CHECK_EQUAL(false, VI.Wait(measPins));

              {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(trigSamples, UnsignedResults);
                FloatM2D resultsM2D;
                VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
                if (source == VI_SOURCE_VIS)
                  CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
                else
                  CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
              }
              VI.ClearMeasurements(measPins);
            }
            VI.StopWaveform(sourcePins);

            // Disconnect sync triggers
            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");
            DIGITAL.DisconnectSyncRef("Sync2");

            VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);

            VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
            VI.Disconnect(allPins);

            VI.DeleteWaveform(waveformName);
          }
        }
      }
      VI.SetSource(sourcePins, VI_SOURCE_VIS);
    }
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { sourceSize = 2, trigTypeSize = 2, gangSize = 3 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4};

    StringS const waveformName("TriangleWaveform");
    double const vfRange(1.8);
    double const ifRange(MAX_CURRENT);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClamp(MAX_CURRENT);
    double const waveformRange(1.8);

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1},
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1},
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);

    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const sourcePins(sourcePinGroups[gangIdx]);
      PinML const measPins(measPinGroups[gangIdx]);
      PinML const allPins(sourcePins + measPins);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

      unsigned int const numPins(measPins.GetNumPins());
      FloatM1D utlVoidM1D(numPins);
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(numPins);
      utlVoidM2D = UTL_VOID;

      // VIS expected average results
      FloatS1D visExpectedAvgS1D(numPins);
      visExpectedAvgS1D[0] = 0.475;
      for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
      double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
      FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

      // PAS expected average results
      FloatS1D pasExpectedAvgS1D(numPins);
      pasExpectedAvgS1D[0] = 0.3625;
      for (unsigned int j = 1; j < numPins; ++j)
        pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
      double const pasToleranceAvg(pasExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
      FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

      for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
        VI_SOURCE_TYPE const source(sources[sourceIdx]);
        if (source == VI_SOURCE_PAS && gangMultiplier > 1)
          continue;

        for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
          VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

          if (source == VI_SOURCE_PAS)
            VI.SetSource(sourcePins, VI_SOURCE_PAS);

          VI.Gate(allPins, VI_GATE_OFF_LOZ);
          VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Gate(allPins, VI_GATE_ON);

          VI.SetInvalidMeasureValue(measPins, 2e32);
          VI.InitializeMeasure(measPins);

          VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp*gangMultiplier);
          VI.Force(measPins, VI_FORCE_I, 0.001, ifRange*gangMultiplier, vClamp);
          TIME.Wait(0.002); // wait 2 msec

          double startLevel(0.1);
          double peakLevel(1.6);
          if (source == VI_SOURCE_PAS) {
            startLevel = 0.1;
            peakLevel = 0.4;
          }
          unsigned int const waveformSamples(trigSamples);
          double const waveformSampleRate(10000.0);
          VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, waveformSamples);
          VI.SetWaveformRange(waveformName, waveformRange);
          VI.LoadWaveform(waveformName);
          // SPR182286: test the HDVI idriver not to report error if sample rate is not set
          // in VIS source or the trigger is step.
          if (source == VI_SOURCE_PAS && trigType == VI_TRIGGER_START)
            VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

          // Connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          DIGITAL.ConnectSyncRefTrigger(
            "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
          VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
            vmRange,
            (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
            10e-6);

          // Execute pattern with sync connected
          if (trigType == VI_TRIGGER_STEP)
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          else
            DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
          } else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
            else
              CHECK_CLOSE(pasExpectedAvgM1D, resultsM1D, pasToleranceAvg);
          }
          VI.ClearMeasurements(measPins);

          if (trigType == VI_TRIGGER_STEP) {

            // Re-execute pattern with sync connected
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
              else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
            }
            VI.ClearMeasurements(measPins);

            // Since this is a negative test to test the time,
            // reduce the timeout to be faster
            VI.SetTimeout(0.1); // 100 mili sec timeout

            // Disconnect sync triggers
            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");
            DIGITAL.DisconnectSyncRef("Sync2");

            // Re-execute pattern without sync connected
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(true, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(measPins);

            // After done with a negative test, restore back the 2 second timeout
            VI.SetTimeout(2); // 2 sec timeout

            VI.StopWaveform(sourcePins);

            // Re-connect sync triggers
            DIGITAL.ConnectSyncRefTrigger(
              "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectSyncRefTrigger(
              "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              VI_MEASURE_SAMPLES,
              vmRange,
              trigSamples,
              10e-6);

            // Execute pattern with sync connected (after re-connecting sync triggers)
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
              else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
            }
            VI.ClearMeasurements(measPins);
          }
          VI.StopWaveform(sourcePins);

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");
          DIGITAL.DisconnectSyncRef("Sync2");

          VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);

          VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
          VI.Disconnect(allPins);

          VI.DeleteWaveform(waveformName);

          if (source == VI_SOURCE_PAS)
            VI.SetSource(sourcePins, VI_SOURCE_VIS);
        }
      }
    }
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
TEST(VFVMSineWaveform)
{
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { sourceSize = 2, trigTypeSize = 2 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("SineWaveform");
    double const vfRange(1.8);
    double const ifRange(MAX_CURRENT);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClamp(MAX_CURRENT);
    double const waveformRange(1.8);

    unsigned int const numPins(measPins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955},
      {1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955},
      {1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.20);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.54387;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.248355;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
      VI_SOURCE_TYPE const source(sources[sourceIdx]);
      for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID; 

        if (source == VI_SOURCE_PAS)
          VI.SetSource(sourcePins, VI_SOURCE_PAS);

        VI.Gate(allPins, VI_GATE_OFF_LOZ);
        VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(allPins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(measPins, 2e32);
        VI.InitializeMeasure(measPins);

        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);
        VI.Force(measPins, VI_FORCE_I, 0.001, ifRange, vClamp);
        TIME.Wait(0.002); // wait 2 msec

        double amplitude(0.8);
        double offset(0.9);
        if (source == VI_SOURCE_PAS) {
          amplitude = 0.1;
          offset = 0.3;
        }
        double const freq(1000);
        double const phase(0.15);
        unsigned int const waveformSamples(trigSamples);
        double const waveformSampleRate(10000.0);
        VI.DefineSineWaveform(
          waveformName,
          sourcePins,
          amplitude,
          offset,
          freq,
          phase,
          waveformSamples,
          VI_FORCE_V);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.LoadWaveform(waveformName);
        // SPR182286: test the HDVI idriver not to report error if sample rate is not set
        // in VIS source or the trigger is step.
        if (source == VI_SOURCE_PAS && trigType == VI_TRIGGER_START)
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

        // Connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
        VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
          vmRange,
          (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
          10e-6);

        // Execute pattern with sync connected
        if (trigType == VI_TRIGGER_STEP)
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        else
          DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        if (trigType == VI_TRIGGER_STEP) {  
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
          else
            CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
        } else {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(1, UnsignedResults);
          FloatM1D resultsM1D;
          VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
          else
            CHECK_CLOSE(pasExpectedAvgM1D, resultsM1D, pasToleranceAvg);
        }
        VI.ClearMeasurements(measPins);

        if (trigType == VI_TRIGGER_STEP) {

          // Re-execute pattern with sync connected
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
          }
          VI.ClearMeasurements(measPins);

          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");
          DIGITAL.DisconnectSyncRef("Sync2");

          // Re-execute pattern without sync connected
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(true, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(0, UnsignedResults);
          }
          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
          VI.SetTimeout(2); // 2 sec timeout

          VI.StopWaveform(sourcePins);

          // Re-connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          DIGITAL.ConnectSyncRefTrigger(
            "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
          VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            VI_MEASURE_SAMPLES,
            vmRange,
            trigSamples,
            10e-6);

          // Execute pattern with sync connected (after re-connecting sync triggers)"
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
          }
          VI.ClearMeasurements(measPins);
        }
        VI.StopWaveform(sourcePins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");
        DIGITAL.DisconnectSyncRef("Sync2");

        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);

        VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(allPins);

        VI.DeleteWaveform(waveformName);

        if (source == VI_SOURCE_PAS)
          VI.SetSource(sourcePins, VI_SOURCE_VIS);
      }
    }
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveform)
{
    // run on tester only
    if (isSim())
        return;
 
    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { sourceSize = 2, trigTypeSize = 2 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("ArbitraryWaveform");
    double const vfRange(1.8);
    double const ifRange(MAX_CURRENT);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClamp(MAX_CURRENT);
    double const waveformRange(1.8);

    unsigned int const numPins(measPins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1},
      {0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1},
      {0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.3125;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.26875;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
      VI_SOURCE_TYPE const source(sources[sourceIdx]);
      FloatS1D dataS1D(trigSamples);
      RWFloatS1DIter dataS1DItr(dataS1D.Begin());
      for (unsigned int i = 0; i < trigSamples; ++i, ++dataS1DItr) {
        if (source == VI_SOURCE_VIS)
          (*dataS1DItr) = 0.1 + i * (1.7/trigSamples);
        else
          (*dataS1DItr) = 0.1 + i * (0.3/trigSamples);
      }
      for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

        FloatM1D utlVoidM1D(measPins.GetNumPins());
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(measPins.GetNumPins());
        utlVoidM2D = UTL_VOID; 

        if (source == VI_SOURCE_PAS)
          VI.SetSource(sourcePins, VI_SOURCE_PAS);

        VI.Gate(allPins, VI_GATE_OFF_LOZ);
        VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Gate(allPins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(measPins, 2e32);
        VI.InitializeMeasure(measPins);

        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);
        VI.Force(measPins, VI_FORCE_I, 0.001, ifRange, vClamp);
        TIME.Wait(0.002); // wait 2 msec

        unsigned int const waveformSamples(trigSamples);
        double const waveformSampleRate(10000.0);
        VI.DefineWaveform (waveformName, sourcePins);
        VI.SetWaveformRange(waveformName, waveformRange);
        VI.LoadWaveform(waveformName, dataS1D);
        // SPR182286: test the HDVI idriver not to report error if sample rate is not set
        // in VIS source or the trigger is step.
        if (source == VI_SOURCE_PAS && trigType == VI_TRIGGER_START)
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

        // Connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
        VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
          vmRange,
          (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
          10e-6);

        // Execute pattern with sync connected
        if (trigType == VI_TRIGGER_STEP)
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        else
          DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        if (trigType == VI_TRIGGER_STEP) {  
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
          else
            CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
        } else {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(1, UnsignedResults);
          FloatM1D resultsM1D;
          VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
          else
            CHECK_CLOSE(pasExpectedAvgM1D, resultsM1D, pasToleranceAvg);
        }
        VI.ClearMeasurements(measPins);
      
        if (trigType == VI_TRIGGER_STEP) {

          // Re-execute pattern with sync connected
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
          }
          VI.ClearMeasurements(measPins);

          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");
          DIGITAL.DisconnectSyncRef("Sync2");

          // Re-execute pattern without sync connected
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(true, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(0, UnsignedResults);
          }
          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
          VI.SetTimeout(2); // 2 sec timeout

          VI.StopWaveform(sourcePins);

          // Re-connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          DIGITAL.ConnectSyncRefTrigger(
            "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
          VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            VI_MEASURE_SAMPLES,
            vmRange,
            trigSamples,
            10e-6);

          // Execute pattern with sync connected (after re-connecting sync triggers)
          DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D);
          }
          VI.ClearMeasurements(measPins);
        }
        VI.StopWaveform(sourcePins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");
        DIGITAL.DisconnectSyncRef("Sync2");

        VI.Force(sourcePins, VI_FORCE_V, 0.0, vfRange, iClamp);

        VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(allPins);

        VI.DeleteWaveform(waveformName);

        if (source == VI_SOURCE_PAS)
          VI.SetSource(sourcePins, VI_SOURCE_VIS);
      }
    }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(IFVMRampWaveform)
{
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { trigTypeSize = 2, gangSize = 3, pinSize = 3, rangeSize = 3 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    const unsigned int gangMultipliers[gangSize] = {1, 2, 4};
    const double resistors[gangSize] = {8, 4, 2};
    const double tolerancePercents[gangSize] = {0.10, 0.15, 0.20};
    const int rangeDividers[rangeSize] = {1,      2,      32  };
    const double ifRanges[rangeSize]   = {256e-3, 128e-3, 8e-3};
    const double vmRanges[rangeSize]   = {3.6,    1.8,    1.8 };

    StringS const waveformName("RampWaveform");
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const startLevelBase(0.200);
    double const stopLevelBase(0.250);

    // VIS expected sample results
    double const visExpectedSamples[pinSize][trigSamples] = {
      {0.203334, 0.206666, 0.210, 0.213334, 0.216666, 0.220, 0.223334, 0.226666, 0.230, 0.233334, 0.236666, 0.240, 0.243334, 0.246666, 0.250, 0.200},
      {0.203334, 0.206666, 0.210, 0.213334, 0.216666, 0.220, 0.223334, 0.226666, 0.230, 0.233334, 0.236666, 0.240, 0.243334, 0.246666, 0.250, 0.200},
      {0.203334, 0.206666, 0.210, 0.213334, 0.216666, 0.220, 0.223334, 0.226666, 0.230, 0.233334, 0.236666, 0.240, 0.243334, 0.246666, 0.250, 0.200}};

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int rangeIdx(0); rangeIdx < rangeSize; ++rangeIdx) {
      int const rangeDivider(rangeDividers[rangeIdx]);
      double const ifRange(ifRanges[rangeIdx]);
      double const vmRange(vmRanges[rangeIdx]);
      for (int gangIdx(0); gangIdx < gangSize; ++gangIdx) {
        PinML const sourcePins(sourcePinGroups[gangIdx]);
        PinML const measPins(measPinGroups[gangIdx]);
        PinML const allPins(sourcePins + measPins);
        unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
        double const resistor(resistors[gangIdx]);
        double const tolerancePercent(tolerancePercents[gangIdx]);

        unsigned int const numPins(measPins.GetNumPins());
        FloatM1D utlVoidM1D(numPins);
        utlVoidM1D = UTL_VOID; 
        FloatM2D utlVoidM2D(numPins);
        utlVoidM2D = UTL_VOID;

        // VIS expected sample results
        FloatM2D visExpectedSampleM2D(visExpectedSamples);
        visExpectedSampleM2D *= gangMultiplier * resistor / rangeDivider;
        FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);

        // VIS expected average results
        FloatS1D visExpectedAvgS1D(numPins);
        for (unsigned int j = 0; j < numPins; ++j)
          visExpectedAvgS1D[j] = gangMultiplier * visExpectedSamples[j][0] * resistor / rangeDivider;
        double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
        FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

        for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
          VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

          VI.Gate(allPins, VI_GATE_OFF_LOZ);
          VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_REMOTE);
          VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
          VI.Gate(allPins, VI_GATE_ON);

          VI.SetInvalidMeasureValue(measPins, 2e32);
          VI.InitializeMeasure(measPins);

          VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange * gangMultiplier, vClamp);
          VI.Force(measPins,   VI_FORCE_I, 0.0, ifRange * gangMultiplier, vClamp);
          TIME.Wait(0.002); // wait 2 msec

          double const startLevel(startLevelBase * gangMultiplier / rangeDivider);
          double const stopLevel(stopLevelBase * gangMultiplier / rangeDivider);
          unsigned int const waveformSamples(trigSamples);
          double const waveformSampleRate(10000.0);
          VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples, VI_FORCE_I);
          VI.SetWaveformRange(waveformName, ifRange * gangMultiplier);
          VI.LoadWaveform(waveformName);
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

          // Connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          DIGITAL.ConnectSyncRefTrigger(
            "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
          VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
            vmRange,
            (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
            10e-6);

          // Execute pattern with sync connected
          if (trigType == VI_TRIGGER_STEP)
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
          else
            DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
          CHECK_EQUAL(false, VI.Wait(measPins));

          if (trigType == VI_TRIGGER_STEP) {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
#if 0       // keep this code for debug purpose
            std::cout << "gangMultiplier=" << gangMultiplier
              << ", resistor=" << resistor
              << ", rangeDivider=" << rangeDivider << std::endl;
            for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
              for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                for (int samIdx(0); samIdx < trigSamples; ++samIdx) {
                  std::cout
                    << "iExpect[" << pinIdx << "][" << samIdx << "]="
                    << (visExpectedSamples[pinIdx][samIdx] * gangMultiplier / rangeDivider) << "A"
                    << ", vExpect[" << (*sItr) << "][" << pinIdx << "][" << samIdx << "]="
                    << visExpectedSampleM2D[*sItr][pinIdx][samIdx] << "V"
                    << ", vExpect[" << (*sItr) << "][" << pinIdx << "][" << samIdx << "]="
                    << resultsM2D[*sItr][pinIdx][samIdx] << "V"
                    << std::endl;
                }
                std::cout << std::endl;
              }
            }
#endif
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
          } else {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults);
            FloatM1D resultsM1D;
            VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
#if 0       // keep this code for debug purpose
            std::cout << "gangMultiplier=" << gangMultiplier
              << ", resistor=" << resistor
              << ", rangeDivider=" << rangeDivider << std::endl;
            for ( SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr ) {
              for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                std::cout
                  << "iExpect[" << pinIdx << "]="
                  << (visExpectedSamples[pinIdx][trigSamples-1] * gangMultiplier / rangeDivider) << "A"
                  << ", vExpect[" << (*sItr) << "][" << pinIdx << "]="
                  << visExpectedAvgM1D[*sItr][pinIdx] << "V"
                  << ", vExpect[" << (*sItr) << "][" << pinIdx << "]="
                  << resultsM1D[*sItr][pinIdx] << "V"
                  << std::endl;
              }
            }
#endif
            CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
          }
          VI.ClearMeasurements(measPins);

          if (trigType == VI_TRIGGER_STEP) {

            // Re-execute pattern with sync connected
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(measPins);

            // Since this is a negative test to test the time,
            // reduce the timeout to be faster
            VI.SetTimeout(0.1); // 100 mili sec timeout

            // Disconnect sync triggers
            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");
            DIGITAL.DisconnectSyncRef("Sync2");

            // Re-execute pattern without sync connected
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(true, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(measPins);

            // After done with a negative test, restore back the 2 second timeout
            VI.SetTimeout(2); // 2 sec timeout

            VI.StopWaveform(sourcePins);

            // Re-connect sync triggers
            DIGITAL.ConnectSyncRefTrigger(
              "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            DIGITAL.ConnectSyncRefTrigger(
              "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
            VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              VI_MEASURE_SAMPLES,
              vmRange,
              trigSamples,
              10e-6);

            // Execute pattern with sync connected (after re-connecting sync triggers)
            DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
            }
            VI.ClearMeasurements(measPins);
          }
          VI.StopWaveform(sourcePins);

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");
          DIGITAL.DisconnectSyncRef("Sync2");

          VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange * gangMultiplier, vClamp);
          TIME.Wait(0.002);

          VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
          VI.Disconnect(allPins);

          VI.DeleteWaveform(waveformName);
        }
      }
    }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(IFIMTriangleWaveform)
{
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("TriangleWaveform");
    double const vfRange(1.8);
    double const ifRange(0.128);
    double const imRange(0.128);
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const waveformRange(0.128);

    unsigned int const numPins(measPins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1},
      {0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1},
      {0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.103125;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
      VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

      VI.Gate(allPins, VI_GATE_OFF_LOZ);
      VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(allPins, VI_GATE_ON);

      VI.SetInvalidMeasureValue(measPins, 2e32);
      VI.InitializeMeasure(measPins);

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      VI.Force(measPins, VI_FORCE_V, 0.0001, vfRange, iClamp);
      TIME.Wait(0.002); // wait 2 msec

      double const startLevel(-0.100);
      double const peakLevel(-0.125);
      unsigned int const waveformSamples(trigSamples);
      double const waveformSampleRate(10000.0);
      VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, waveformSamples, VI_FORCE_I);
      VI.SetWaveformRange(waveformName, waveformRange);
      VI.LoadWaveform(waveformName);
      VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

      // Connect sync triggers
      DIGITAL.ConnectSyncRefTrigger(
        "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      DIGITAL.ConnectSyncRefTrigger(
        "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
      VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
        imRange,
        (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
        10e-6);

      // Execute pattern with sync connected
      if (trigType == VI_TRIGGER_STEP)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
      else
        DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
      CHECK_EQUAL(false, VI.Wait(measPins));

      if (trigType == VI_TRIGGER_STEP) {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
      } else {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        FloatM1D resultsM1D;
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {

        // Re-execute pattern with sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");
        DIGITAL.DisconnectSyncRef("Sync2");

        // Re-execute pattern without sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(true, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);
        }
        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
        VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_I,
          VI_MEASURE_SAMPLES,
          imRange,
          trigSamples,
          10e-6);

        // Execute pattern with sync connected (after re-connecting sync triggers)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");
      DIGITAL.DisconnectSyncRef("Sync2");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
TEST(IFIMSineWaveform)
{
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("SineWaveform");
    double const vfRange(1.8);
    double const ifRange(0.128);
    double const imRange(0.128);
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const waveformRange(0.128);

    unsigned int const numPins(measPins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736},
      {0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736},
      {0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.112911;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
      VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

      VI.Gate(allPins, VI_GATE_OFF_LOZ);
      VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(allPins, VI_GATE_ON);

      VI.SetInvalidMeasureValue(measPins, 2e32);
      VI.InitializeMeasure(measPins);

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      VI.Force(measPins, VI_FORCE_V, 0.0001, vfRange, iClamp);
      TIME.Wait(0.002); // wait 2 msec

      double const amplitude(0.025);
      double const offset(0.100);
      double const freq(1000);
      double const phase(0.15);
      unsigned int const waveformSamples(trigSamples);
      double const waveformSampleRate(10000.0);
      VI.DefineSineWaveform(
        waveformName,
        sourcePins,
        amplitude,
        offset,
        freq,
        phase,
        waveformSamples,
        VI_FORCE_I);
      VI.SetWaveformRange(waveformName, waveformRange);
      VI.LoadWaveform(waveformName);
      VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

      // Connect sync triggers
      DIGITAL.ConnectSyncRefTrigger(
        "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      DIGITAL.ConnectSyncRefTrigger(
        "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
      VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
        imRange,
        (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
        10e-6);

      // Execute pattern with sync connected
      if (trigType == VI_TRIGGER_STEP)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
      else
        DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
      CHECK_EQUAL(false, VI.Wait(measPins));

      if (trigType == VI_TRIGGER_STEP) {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
      } else {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        FloatM1D resultsM1D;
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, -(resultsM1D), visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {

        // Re-execute pattern with sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");
        DIGITAL.DisconnectSyncRef("Sync2");

        // Re-execute pattern without sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(true, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);
        }
        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
        VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_I,
          VI_MEASURE_SAMPLES,
          imRange,
          trigSamples,
          10e-6);

        // Execute pattern with sync connected (after re-connecting sync triggers)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");
      DIGITAL.DisconnectSyncRef("Sync2");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(IFIMArbitraryWaveform)
{
    // run on tester only
    if (isSim())
        return;

    StringS StartSyncBurst("PatternBurst2");
    StringS StepSyncBurst("PatternBurst3");

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    enum { trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("ArbitraryWaveform");
    double const vfRange(1.8);
    double const ifRange(0.128);
    double const imRange(0.128);
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const waveformRange(0.128);

    unsigned int const numPins(measPins.GetNumPins());
    FloatM1D utlVoidM1D(numPins);
    utlVoidM1D = UTL_VOID; 
    FloatM2D utlVoidM2D(numPins);
    utlVoidM2D = UTL_VOID;

    // VIS expected sample results
    double const visExpectedSamples[3][16] = {
      {0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1},
      {0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1},
      {0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.101688;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

    FloatS1D dataS1D(trigSamples);
    RWFloatS1DIter dataS1DItr(dataS1D.Begin());
    for (unsigned int i = 0; i < trigSamples; ++i, ++dataS1DItr) {
      (*dataS1DItr) = 0.1 + i * (0.027/trigSamples);
    }

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
      VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

      VI.Gate(allPins, VI_GATE_OFF_LOZ);
      VI.Connect(allPins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.Gate(allPins, VI_GATE_ON);

      VI.SetInvalidMeasureValue(measPins, 2e32);
      VI.InitializeMeasure(measPins);

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      VI.Force(measPins, VI_FORCE_V, 0.0001, vfRange, iClamp);
      TIME.Wait(0.002); // wait 2 msec

      unsigned int const waveformSamples(trigSamples);
      double const waveformSampleRate(10000.0);
      VI.DefineWaveform (waveformName, sourcePins, VI_FORCE_I);
      VI.SetWaveformRange(waveformName, waveformRange);
      VI.LoadWaveform(waveformName, dataS1D);
      VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

      // Connect sync triggers
      DIGITAL.ConnectSyncRefTrigger(
        "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      DIGITAL.ConnectSyncRefTrigger(
        "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
      VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        (trigType == VI_TRIGGER_STEP ? VI_MEASURE_SAMPLES : VI_MEASURE_AVERAGE),
        imRange,
        (trigType == VI_TRIGGER_STEP ? trigSamples : 1),
        10e-6);

      // Execute pattern with sync connected
      if (trigType == VI_TRIGGER_STEP)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
      else
        DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
      CHECK_EQUAL(false, VI.Wait(measPins));

      if (trigType == VI_TRIGGER_STEP) {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
      } else {
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        FloatM1D resultsM1D;
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, -(resultsM1D), visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {

        // Re-execute pattern with sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");
        DIGITAL.DisconnectSyncRef("Sync2");

        // Re-execute pattern without sync connected
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(true, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);
        }
        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefTrigger(
          "Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");
        VI.ConnectMeasureTrigger(measPins, trigType, "Sync2");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_I,
          VI_MEASURE_SAMPLES,
          imRange,
          trigSamples,
          10e-6);

        // Execute pattern with sync connected (after re-connecting sync triggers)
        DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
        CHECK_EQUAL(false, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -(resultsM2D), visToleranceSampleM2D);
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");
      DIGITAL.DisconnectSyncRef("Sync2");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
}

TEST(ForceVAfterWaveformStopped)
{
  if (isSim()) {
    return;
  }

  StringS StartSyncBurst("PatternBurst5");

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
  CHECK(setupObjects.Valid());

  PinML sourcePins("OddPwrPins");
  PinML measPins("EvenPwrPins");
  PinML pins("OddPwrPins+EvenPwrPins");
  int const numPins(measPins.GetNumPins());
  double const forceVRange(7.0);
  double const measVRange(forceVRange);
  double const measVTolerance(0.005 * measVRange); // that is 0.5% of measVRange
  double const waveformSampleRate(10000.0);
  unsigned int const numWaveformSamples(200);
  double const vForce(0.0);
  double const waveformStartValue(0.5);
  FloatM1D const expectedResultM1D(numPins, vForce);
  FloatM1D beforeForceExpectedResultM1D(numPins, waveformStartValue);
  double const measBeforeForceTol(0.10 * waveformStartValue);

  enum { waveformTypeSize = 4 };
  VI_WAVEFORM_TYPE waveformTypes[waveformTypeSize] = { VI_WAVEFORM_ARBITRARY, VI_WAVEFORM_SINE, VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE };
  StringS const waveformNames[waveformTypeSize]    = { "ArbitraryWaveform",   "SineWaveform",   "RameWaveform",   "TriangleWaveform"   };

  // Initialize
  VI.SetSource(sourcePins, VI_SOURCE_VIS);
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  VI.InitializeMeasure(measPins);
  VI.SetMeasureVRange(measPins, measVRange);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetTimeout(1.0);

  // connect digial pins
  DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

  // Test for each waveform type
  for (int waveformTypeIdx = 0; waveformTypeIdx < waveformTypeSize; ++waveformTypeIdx) {
    VI_WAVEFORM_TYPE const waveformType(waveformTypes[waveformTypeIdx]);
    StringS const waveformName(waveformNames[waveformTypeIdx]);

    VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(1.0e-3); // wait 1 msec

    // To verify this fix, we need to force 0V before generate waveform and force 0V after stop waveform
    // need to set up pin force range before load waveform
    VI.ForceV(sourcePins, vForce, forceVRange);
    
    // Define and load waveform
    switch (waveformType) {
      case VI_WAVEFORM_ARBITRARY: {
        FloatS1D dataS1D(numWaveformSamples, 0.0);
        for (unsigned int i = 0; i < numWaveformSamples; ++i) {
          dataS1D[i] = waveformStartValue;
        }
        VI.DefineWaveform(waveformName, sourcePins, VI_FORCE_V);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceVRange);
        VI.LoadWaveform(waveformName, dataS1D);
      }
      break;
      
      case VI_WAVEFORM_SINE: {
        double const amplitude(1.0);
        double const offset(waveformStartValue);
        double const phase(0.0);
        VI.DefineSineWaveform(waveformName, sourcePins, amplitude, offset, waveformSampleRate/numWaveformSamples, phase, numWaveformSamples, VI_FORCE_V);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceVRange);
        VI.LoadWaveform(waveformName);
      }
      break;
      
      case VI_WAVEFORM_RAMP: {
        double const startLevel(waveformStartValue);
        double const stopLevel(1.8);
        VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, numWaveformSamples);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceVRange);
        VI.LoadWaveform(waveformName);
      }
      break;
      
      case VI_WAVEFORM_TRIANGLE: {
        double const startLevel(waveformStartValue);
        double const peakLevel(1.8);
        VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, numWaveformSamples, VI_FORCE_V);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceVRange);
        VI.LoadWaveform(waveformName);
      }
      break;
    }

    // Connect sync triggers
    DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // source sync
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // measure sync
    VI.ConnectSourceTrigger(sourcePins, VI_TRIGGER_START, "Sync1");
    VI.ConnectMeasureTrigger(measPins, VI_TRIGGER_START, "Sync2");
    
    // Start waveform
    VI.SelectWaveform(waveformName, sourcePins);
    VI.PrepareWaveform();
    VI.StartWaveform(sourcePins);

    // start measure
    VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

    // execute pattern for the start trigger
    DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
    CHECK_EQUAL(false, VI.Wait(measPins));

    // Measure before forcing voltage and after waveform generation
    UnsignedM1D measCountM1D(numPins, 0);
    VI.ReadMeasureCount(measPins, measCountM1D, measCountM1D);
    CHECK_EQUAL(1, measCountM1D);
    FloatM1D beforeForceResultsM1D(numPins, 0);
    VI.ReadMeasureAverage(measPins, beforeForceResultsM1D, beforeForceResultsM1D);
    CHECK_CLOSE(beforeForceExpectedResultM1D, beforeForceResultsM1D, measBeforeForceTol);
    VI.ClearMeasurements(measPins);

    // read the measurement to get the expected result before re-forcing 0.5V
    FloatM1D expectResultEndWaveformM1D(numPins, 0.0);
    VI.MeasureVAverage(measPins, expectResultEndWaveformM1D, expectResultEndWaveformM1D);

    // re-force 0V after start the waveform. There should be no error since the force value
    // is not changed or the cache is not dirty before StopWaveform
    VI.ForceV(sourcePins, vForce, forceVRange);
    FloatM1D resultEndWaveformM1D(numPins, 0.0);
    double const measEndWaveformTol(0.05 * forceVRange); // 5% of forceVRange
    VI.MeasureVAverage(measPins, resultEndWaveformM1D, resultEndWaveformM1D);
    // keep for debug
    //std::cout << "Before StopWaveform: vExpect=" << expectResultEndWaveformM1D
    //  << ", vMeas=" << resultEndWaveformM1D << std::endl;
    CHECK_CLOSE(expectResultEndWaveformM1D, resultEndWaveformM1D, measEndWaveformTol);

    // Stop waveform
    VI.StopWaveform(sourcePins); // dirty the force caches here

    // force 0V after stop the waveform and make sure the force value is actually set on hardware
    VI.ForceV(sourcePins, vForce, forceVRange);
    TIME.Wait(10.0e-3);

    // Measure after forcing voltage
    FloatM1D afterForceResultsM1D(numPins, 0);
    VI.MeasureVAverage(measPins, afterForceResultsM1D, afterForceResultsM1D);
    // keep for debug
    //std::cout << "After StopWaveform: vExpect=" << expectedResultM1D
    //  << ", vMeas=" << afterForceResultsM1D << std::endl;
    CHECK_CLOSE(expectedResultM1D, afterForceResultsM1D, measVTolerance);

    // Disconnect sync triggers
    VI.DisconnectSourceTrigger(sourcePins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger(measPins, VI_TRIGGER_START);
    DIGITAL.DisconnectSyncRef("Sync1");
    DIGITAL.DisconnectSyncRef("Sync2");

    VI.Force(sourcePins, VI_FORCE_V, 0.0, 1.8, MAX_CURRENT);

    // Gate off and disconncect
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);

    VI.DeleteWaveform(waveformName);
  }
  
  VI.SetSource(sourcePins, VI_SOURCE_VIS);
}

TEST(ForceIAfterWaveformStopped)
{
  if (isSim()) {
    return;
  }

  StringS StartSyncBurst("PatternBurst5");

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("TestGroupSync__0", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
  CHECK(setupObjects.Valid());

  PinML sourcePins("OddPwrPins");
  PinML measPins("EvenPwrPins");
  PinML pins("OddPwrPins+EvenPwrPins");
  int const numPins(measPins.GetNumPins());
  double const forceIRange(128.0e-3); // 128mA range
  double const measIRange(forceIRange);
  double const measITolerance(0.01 * measIRange); // that is 1% of measIRange
  double const waveformSampleRate(10000.0);
  unsigned int const numWaveformSamples(200);
  double const iForce(0.0);
  double const waveformStartValue(100e-3);
  FloatM1D const expectedResultM1D(numPins, iForce);
  FloatM1D const beforeForceExpectedResultM1D(numPins, waveformStartValue);
  double const measBeforeForceTol(0.10 * waveformStartValue);

  enum { waveformTypeSize = 4 };
  VI_WAVEFORM_TYPE waveformTypes[waveformTypeSize] = { VI_WAVEFORM_ARBITRARY, VI_WAVEFORM_SINE, VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE };
  StringS const waveformNames[waveformTypeSize]    = { "ArbitraryWaveform",   "SineWaveform",   "RameWaveform",   "TriangleWaveform"   };
  
  // Initialize
  VI.SetSource(sourcePins, VI_SOURCE_VIS);
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  VI.InitializeMeasure(measPins);
  VI.SetMeasureIRange(measPins, measIRange);
  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.SetTimeout(1.0);

  // connect digial pins
  DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

  // Test for each waveform type
  for (int waveformTypeIdx = 0; waveformTypeIdx < waveformTypeSize; ++waveformTypeIdx) {
    VI_WAVEFORM_TYPE const waveformType(waveformTypes[waveformTypeIdx]);
    StringS const waveformName(waveformNames[waveformTypeIdx]);

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);
    TIME.Wait(1.0e-3); // wait 1 msec

    // To verify this fix, we need to force 0A before generate waveform and force 0A after stop waveform
    // need to set up pin force range before load waveform
    VI.ForceI(sourcePins, iForce, forceIRange);

    // Define and load waveform
    switch (waveformType) {
      case VI_WAVEFORM_ARBITRARY: {
        FloatS1D dataS1D(numWaveformSamples, 0.0);
        for (unsigned int i = 0; i < numWaveformSamples; ++i) {
          dataS1D[i] = waveformStartValue;
        }
        VI.DefineWaveform(waveformName, sourcePins, VI_FORCE_I);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceIRange);
        VI.LoadWaveform(waveformName, dataS1D);
      }
      break;
      
      case VI_WAVEFORM_SINE: {
        double const amplitude(0.02);
        double const offset(waveformStartValue);
        double const phase(0.0);
        VI.DefineSineWaveform(waveformName, sourcePins, amplitude, offset, waveformSampleRate/numWaveformSamples, phase, numWaveformSamples, VI_FORCE_I);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceIRange);
        VI.LoadWaveform(waveformName);
      }
      break;
      
      case VI_WAVEFORM_RAMP: {
        double const startLevel(waveformStartValue);
        double const stopLevel(0.1);
        VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, numWaveformSamples, VI_FORCE_I);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceIRange);
        VI.LoadWaveform(waveformName);
      }
      break;
      
      case VI_WAVEFORM_TRIANGLE: {
        double const startLevel(waveformStartValue);
        double const peakLevel(0.1);
        VI.DefineTriangleWaveform(waveformName, sourcePins, startLevel, peakLevel, numWaveformSamples, VI_FORCE_I);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);
        VI.SetWaveformRange(waveformName, forceIRange);
        VI.LoadWaveform(waveformName);
      }
      break;
    }

    // Connect sync triggers
    DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // source sync
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P31", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // measure sync
    VI.ConnectSourceTrigger(sourcePins, VI_TRIGGER_START, "Sync1");
    VI.ConnectMeasureTrigger(measPins, VI_TRIGGER_START, "Sync2");
    
    // Start waveform
    VI.SelectWaveform(waveformName, sourcePins);
    VI.PrepareWaveform();
    VI.StartWaveform(sourcePins);

    // start measure
    VI.StartMeasure(measPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

    // execute pattern for the start trigger
    DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
    CHECK_EQUAL(false, VI.Wait(measPins));

    // Measure before forcing current and after waveform generation
    UnsignedM1D measCountM1D(numPins, 0);
    VI.ReadMeasureCount(measPins, measCountM1D, measCountM1D);
    CHECK_EQUAL(1, measCountM1D);
    FloatM1D beforeForceResultsM1D(numPins, 0);
    VI.ReadMeasureAverage(measPins, beforeForceResultsM1D, beforeForceResultsM1D);
    CHECK_CLOSE(beforeForceExpectedResultM1D, -(beforeForceResultsM1D), measBeforeForceTol);
    VI.ClearMeasurements(measPins);

    // read the measurement to get the expected result before re-forcing 0.5V
    FloatM1D expectResultEndWaveformM1D(numPins, 0.0);
    VI.MeasureIAverage(measPins, expectResultEndWaveformM1D, expectResultEndWaveformM1D);

    // re-force 0A after start the waveform. There should be no error since the force value
    // is not changed or the cache is not dirty before StopWaveform
    VI.ForceI(sourcePins, iForce, forceIRange);
    FloatM1D resultEndWaveformM1D(numPins, 0.0);
    double const measEndWaveformTol(0.40 * forceIRange); // 40% of forceIRange
    VI.MeasureIAverage(measPins, resultEndWaveformM1D, resultEndWaveformM1D);
    // keep for debug
    //std::cout << "Before StopWaveform: iExpect=" << expectResultEndWaveformM1D
    //  << ", iMeas=" << resultEndWaveformM1D << std::endl;
    CHECK_CLOSE(expectResultEndWaveformM1D, resultEndWaveformM1D, measEndWaveformTol);

    // Stop waveform
    VI.StopWaveform(sourcePins); // dirty the force caches here

    // re-force 0A after stop the waveform and make sure the force value is actually set on hardware
    VI.ForceI(sourcePins, iForce, forceIRange);
    TIME.Wait(10.0e-3);

    // Measure after forcing current
    FloatM1D afterForceResultsM1D(numPins, 0);
    VI.MeasureIAverage(measPins, afterForceResultsM1D, afterForceResultsM1D);
    // keep for debug
    //std::cout << "After StopWaveform: iExpect=" << expectedResultM1D
    //  << ", iMeas=" << afterForceResultsM1D << std::endl;
    CHECK_CLOSE(expectedResultM1D, afterForceResultsM1D, measITolerance);

    // Disconnect sync triggers
    VI.DisconnectSourceTrigger(sourcePins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger(measPins, VI_TRIGGER_START);
    DIGITAL.DisconnectSyncRef("Sync1");
    DIGITAL.DisconnectSyncRef("Sync2");

    VI.Force(sourcePins, VI_FORCE_I, 0.0, 0.128, 6.0);
    TIME.Wait(2.0e-3);

    // Gate off and disconncect
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);

    VI.DeleteWaveform(waveformName);
  }
  
  VI.SetSource(sourcePins, VI_SOURCE_VIS);
}
