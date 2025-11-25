////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      viHdviSyncSSiteSDpinLIB.cpp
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
#include "testerbus/manager/TesterBusIf.h"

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
}

// ***************************************************************************** 

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(VFVMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { sourceSize = 2, trigTypeSize = 1, gangSize = 3, waveSize = 16 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4};

    StringS const waveformName("RampWaveform");
    double const vfRange(1.8);
    double const ifRange(MAX_CURRENT);
    double const vmRange(1.8);
    double const vClamp(6.0);
    double const iClamp(MAX_CURRENT);
    double const waveformRange(1.8);

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0,1.1,1.2,1.3,1.4,1.5,1.6,0.1};

    // PAS expected sample results
    double const pasExpectedSamples[waveSize]= {0.1,0.12,0.14,0.16,0.18,0.2,0.22,0.24,0.26,0.28,0.3,0.32,0.34,0.36,0.38,0.4,};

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
      FloatM1D resultsM1D;
      UnsignedM1D UnsignedResults;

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
          double stopLevel(1.6);
          if (source == VI_SOURCE_PAS) {
            startLevel = 0.1;
            stopLevel = 0.4;
          }
          unsigned int const waveformSamples(trigSamples);
          double const waveformSampleRate(10000.0);
          VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
          VI.SetWaveformRange(waveformName, waveformRange);
          VI.LoadWaveform(waveformName);
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

          // Connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vmRange,
            1,
            10e-6);

          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
          std::cout << "Before trigger - Results: " << resultsM1D 
            << ", source " << (source == VI_SOURCE_VIS ? "VIS" : "PAS") 
            << ", gang = " << gangMultiplier << std::endl;
#endif
          if (source == VI_SOURCE_PAS && gangMultiplier <= 1)
            CHECK_CLOSE(startLevel, resultsM1D, startLevel*tolerancePercent);
          else
            CHECK_CLOSE(0.1, resultsM1D, 0.02); // loosen the limit until SPR147829 is fixed
          
          for (int i = 0; i < waveSize; i++) {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }
          VI.ClearMeasurements(measPins);

          // Re-trigger with sync connected
          for (int i = 0; i < waveSize; i++)
          {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }

          VI.ClearMeasurements(measPins);

          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");

          // Re-trigger without sync connected
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

          CHECK_EQUAL(true, VI.Wait(measPins));

          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);

          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
          VI.SetTimeout(2); // 2 sec timeout

          VI.StopWaveform(sourcePins);

          // Re-connect sync triggers
          DIGITAL.ConnectSyncRefTrigger(
            "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // trigger with sync connected (after re-connecting sync triggers)
          for (int i = 0; i < waveSize; i++)
          {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }
          VI.ClearMeasurements(measPins);
          VI.StopWaveform(sourcePins);

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");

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
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { sourceSize = 2, trigTypeSize = 1, gangSize = 3, waveSize = 16 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };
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
    double const visExpectedSamples[waveSize] = {0.2875,0.475,0.6625,0.85,1.0375,1.225,1.4125,1.6,1.4125,1.225,1.0375,0.85,0.6625,0.475,0.2875,0.1};

    // PAS expected sample results
    double const pasExpectedSamples[waveSize] = {0.1,0.1375,0.175,0.2125,0.25,0.2875,0.325,0.3625,0.4,0.3625,0.325,0.2875,0.25,0.2125,0.175,0.1375};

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
      FloatM1D resultsM1D;
      UnsignedM1D UnsignedResults;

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
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

          // Connect sync triggers
          DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // start measure
          VI.StartMeasure(
            measPins,
            VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
            vmRange,
            1,
            10e-6);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
          std::cout << "Before trigger - Results: " << resultsM1D 
            << ", source " << (source == VI_SOURCE_VIS ? "VIS" : "PAS") 
            << ", gang = " << gangMultiplier << std::endl;
#endif
          if (source == VI_SOURCE_PAS && gangMultiplier <= 1)
            CHECK_CLOSE(startLevel, resultsM1D, startLevel*tolerancePercent);
          else
            CHECK_CLOSE(0.1, resultsM1D, 0.02); // loosen the limit until SPR147829 is fixed
          
          for (int i = 0; i < waveSize; i++) {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }

          VI.ClearMeasurements(measPins);

          // Re-trigger with sync connected
          for (int i = 0; i < waveSize; i++)
          {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }
          VI.ClearMeasurements(measPins);

          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");

          // Re-trigger without sync connected
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

          CHECK_EQUAL(true, VI.Wait(measPins));

          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);

          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
          VI.SetTimeout(2); // 2 sec timeout

          VI.StopWaveform(sourcePins);

          // Re-connect sync triggers
          DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
          VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

          VI.SelectWaveform(waveformName, sourcePins);
          VI.PrepareWaveform();
          VI.StartWaveform(sourcePins);

          // trigger with sync re-connected
          for (int i = 0; i < waveSize; i++)
          {
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
            DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
            TIME.Wait(0.010);

            VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
            else
              CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
          }
          VI.ClearMeasurements(measPins);
          VI.StopWaveform(sourcePins);

          // Disconnect sync triggers
          VI.DisconnectSourceTrigger(sourcePins, trigType);
          DIGITAL.DisconnectSyncRef("Sync1");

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
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
TEST(VFVMSineWaveform)
{
  // run on tester only
  if (isSim())
    return;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { sourceSize = 2, trigTypeSize = 1, waveSize = 16 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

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
    double const visExpectedSamples[waveSize] = {1.31316,1.54387,1.67655,1.69102,1.58505,1.3748,1.09226,0.780449,0.486841,0.256132,0.123446,0.108983, 0.214946,0.425202,0.707741,1.01955};

    // PAS expected sample results
    double const pasExpectedSamples[waveSize] = {0.314944,0.351645,0.380484,0.397069,0.398877,0.385632,0.35935,0.324032,0.285056,0.248355,0.219516,0.202931,0.201123,0.214368,0.24065,0.275968};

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
        FloatM1D resultsM1D;
        UnsignedM1D UnsignedResults;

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
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

        // Connect sync triggers
        DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vmRange,
          1,
          10e-6);

        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
        std::cout << "Before trigger - Results: " << resultsM1D 
          << ", source " << (source == VI_SOURCE_VIS ? "VIS" : "PAS") << std::endl;
#endif
        if (source == VI_SOURCE_PAS)
          CHECK_CLOSE(pasExpectedSamples[0], resultsM1D, pasExpectedSamples[0]*tolerancePercent);
        else
          CHECK_CLOSE(1.01955, resultsM1D, 0.02);
          
        for (int i = 0; i < waveSize; i++) {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);

        // Re-execute pattern with sync connected
        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

        // Re-trigger without sync connected
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

        CHECK_EQUAL(true, VI.Wait(measPins));

        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(0, UnsignedResults);

        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger(
          "Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);
        VI.StopWaveform(sourcePins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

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

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;
 
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { sourceSize = 2, trigTypeSize = 1, waveSize = 16 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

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
    FloatM1D resultsM1D;
    UnsignedM1D UnsignedResults;

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.20625,0.3125,0.41875,0.525,0.63125,0.7375,0.84375,0.95,1.05625,1.1625,1.26875,1.375,1.48125,1.5875, 1.69375,0.1};

    // PAS expected sample results
    double const pasExpectedSamples[waveSize] = {0.1,0.11875,0.1375,0.15625,0.175,0.19375,0.2125,0.23125,0.25,0.26875,0.2875,0.30625,0.325,0.34375,0.3625,0.38125};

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
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

        // Connect sync triggers
        DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vmRange,
          1,
          10e-6);

        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
        std::cout << "Before trigger - Results: " << resultsM1D 
          << ", source " << (source == VI_SOURCE_VIS ? "VIS" : "PAS") << std::endl;
#endif
        if (source == VI_SOURCE_PAS)
          CHECK_CLOSE(pasExpectedSamples[0], resultsM1D, pasExpectedSamples[0]*tolerancePercent);
        else
          CHECK_CLOSE(0.1, resultsM1D, 0.02);
          
        for (int i = 0; i < waveSize; i++) {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);
      
        // Re-trigger with sync connected
        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

        // Re-trigger without sync connected
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

        CHECK_EQUAL(true, VI.Wait(measPins));

        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(0, UnsignedResults);

        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          if (source == VI_SOURCE_VIS)
            CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
          else
            CHECK_CLOSE(pasExpectedSamples[i], resultsM1D, pasExpectedSamples[i]*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);
        VI.StopWaveform(sourcePins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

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

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(IFVMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { trigTypeSize = 1, gangSize = 3, waveSize = 16 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    const unsigned int gangMultipliers[gangSize] = {1, 2, 4};
    const double resistors[gangSize] = {8, 4, 2};
    const double tolerancePercents[gangSize] = {0.10, 0.15, 0.20};

    StringS const waveformName("RampWaveform");
    double const vmRange(1.8);
    double const ifRange(0.128);
    double const imRange(0.128);
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const waveformRange(0.128);

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125,0.1};

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const sourcePins(sourcePinGroups[gangIdx]);
      PinML const measPins(measPinGroups[gangIdx]);
      PinML const allPins(sourcePins + measPins);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
      double const resistor(resistors[gangIdx]);
      double const tolerancePercent(tolerancePercents[gangIdx]);

      unsigned int const numPins(measPins.GetNumPins());
      FloatM1D utlVoidM1D(numPins);
      utlVoidM1D = UTL_VOID;
      FloatM1D resultsM1D;
      UnsignedM1D UnsignedResults;


      for (int trigTypeIdx = 0; trigTypeIdx < trigTypeSize; ++trigTypeIdx) {
        VI_TRIGGER_TYPE const trigType(trigTypes[trigTypeIdx]);

        VI.Gate(allPins, VI_GATE_OFF_LOZ);
        VI.Connect(sourcePins, VI_TO_DUT, VI_MODE_REMOTE);
        VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
        VI.Gate(allPins, VI_GATE_ON);

        VI.SetInvalidMeasureValue(measPins, 2e32);
        VI.InitializeMeasure(measPins);

        VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange * gangMultiplier, vClamp);
        VI.Force(measPins, VI_FORCE_I, 0.0, ifRange * gangMultiplier, vClamp);
        TIME.Wait(0.002); // wait 2 msec

        double const startLevel(0.100 * gangMultiplier);
        double const stopLevel(0.125 * gangMultiplier);
        unsigned int const waveformSamples(trigSamples);
        double const waveformSampleRate(10000.0);
        VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples, VI_FORCE_I);
        VI.SetWaveformRange(waveformName, waveformRange * gangMultiplier);
        VI.LoadWaveform(waveformName);
        VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

        // Connect sync triggers
        DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        // start measure
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vmRange,
          1,
          10e-6);

        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
        std::cout << "Before trigger - Results: " << resultsM1D 
          << ", gang = " << gangMultiplier << std::endl;
#endif
        CHECK_CLOSE(gangMultiplier*0.1*resistor, resultsM1D, 0.02);

        for (int i = 0; i < waveSize; i++) {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          CHECK_CLOSE(gangMultiplier*visExpectedSamples[i]*resistor, resultsM1D, visExpectedSamples[i]*resistor*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);

        // Re-execute pattern with sync connected
        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          CHECK_CLOSE(gangMultiplier*visExpectedSamples[i]*resistor, resultsM1D, visExpectedSamples[i]*resistor*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);

        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

        // Re-trigger without sync connected
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

        CHECK_EQUAL(true, VI.Wait(measPins));

        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(0, UnsignedResults);

        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
        VI.SetTimeout(2); // 2 sec timeout

        VI.StopWaveform(sourcePins);

        // Re-connect sync triggers
        DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

        VI.SelectWaveform(waveformName, sourcePins);
        VI.PrepareWaveform();
        VI.StartWaveform(sourcePins);

        for (int i = 0; i < waveSize; i++)
        {
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
          DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
          TIME.Wait(0.010);

          VI.MeasureVAverage(measPins, resultsM1D, utlVoidM1D);
          CHECK_CLOSE(gangMultiplier*visExpectedSamples[i]*resistor, resultsM1D, visExpectedSamples[i]*resistor*tolerancePercent);
        }
        VI.ClearMeasurements(measPins);
        VI.StopWaveform(sourcePins);

        // Disconnect sync triggers
        VI.DisconnectSourceTrigger(sourcePins, trigType);
        DIGITAL.DisconnectSyncRef("Sync1");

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

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { trigTypeSize = 1, waveSize = 16 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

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
    FloatM1D resultsM1D;
    UnsignedM1D UnsignedResults;

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.103125,0.10625,0.109375,0.1125,0.115625,0.11875,0.121875,0.125,0.121875,0.11875,0.115625,0.1125,0.109375,0.10625,0.103125,0.1};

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
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING , DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        imRange,
        1,
        10e-6);

      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
      TIME.Wait(0.010);

      VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
      std::cout << "Before trigger - Results: " << resultsM1D << std::endl;
#endif
      CHECK_CLOSE(0.1, resultsM1D, 0.02);
          
      for (int i = 0; i < waveSize; i++) {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Re-trigger with sync connected
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Since this is a negative test to test the time,
      // reduce the timeout to be faster
      VI.SetTimeout(0.1); // 100 mili sec timeout

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      // Re-trigger without sync connected
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

      CHECK_EQUAL(true, VI.Wait(measPins));

      VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
      CHECK_EQUAL(0, UnsignedResults);

      VI.ClearMeasurements(measPins);

      // After done with a negative test, restore back the 2 second timeout
      VI.SetTimeout(2); // 2 sec timeout

      VI.StopWaveform(sourcePins);

      // Re-connect sync triggers
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // trigger with sync connected (after re-connecting sync triggers)
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], resultsM1D, visExpectedSamples[i]*tolerancePercent);
      }
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
TEST(IFIMSineWaveform)
{
  // run on tester only
  if (isSim())
    return;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { trigTypeSize = 1, waveSize = 16 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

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
    FloatM1D resultsM1D;
    UnsignedM1D UnsignedResults;

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.112911,0.120121,0.124267,0.124719,0.121408,0.114837,0.106008,0.096264,0.0870888,0.0798791,0.0757327,0.0752807,0.0785921,0.0851625,0.0939919,0.103736};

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
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        imRange,
        1,
        10e-6);

      VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
      std::cout << "Before trigger - Results: " << resultsM1D << std::endl;
#endif
      CHECK_CLOSE(-0.1, resultsM1D, 0.02);
          
      for (int i = 0; i < waveSize; i++) {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Re-trigger with sync connected
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Since this is a negative test to test the time,
      // reduce the timeout to be faster
      VI.SetTimeout(0.1); // 100 mili sec timeout

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      // Re-trigger without sync connected
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

      CHECK_EQUAL(true, VI.Wait(measPins));

      VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
      CHECK_EQUAL(0, UnsignedResults);

      VI.ClearMeasurements(measPins);

      // After done with a negative test, restore back the 2 second timeout
      VI.SetTimeout(2); // 2 sec timeout

      VI.StopWaveform(sourcePins);

      // Re-connect sync triggers
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // trigger with sync re-connected
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(IFIMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;

  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTable1");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { trigTypeSize = 1, waveSize = 16 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP };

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
    FloatM1D resultsM1D;
    UnsignedM1D UnsignedResults;

    // VIS expected sample results
    double const visExpectedSamples[waveSize] = {0.101688,0.103375,0.105063,0.10675,0.108438,0.110125,0.111813,0.1135,0.115187,0.116875,0.118563,0.12025,0.121938,0.123625,0.125312,0.1};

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
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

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

       DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
      TIME.Wait(0.010);

      VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
#if 0
      std::cout << "Before trigger - Results: " << resultsM1D << std::endl;
#endif
      CHECK_CLOSE(-0.1, resultsM1D, 0.02);
          
      for (int i = 0; i < waveSize; i++) {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Re-trigger with sync connected
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.ClearMeasurements(measPins);

      // Since this is a negative test to test the time,
      // reduce the timeout to be faster
      VI.SetTimeout(0.1); // 100 mili sec timeout

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      // Re-trigger without sync connected
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
      DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);

      CHECK_EQUAL(true, VI.Wait(measPins));

      VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
      CHECK_EQUAL(0, UnsignedResults);

      VI.ClearMeasurements(measPins);

      // After done with a negative test, restore back the 2 second timeout
      VI.SetTimeout(2); // 2 sec timeout

      VI.StopWaveform(sourcePins);

      // Re-connect sync triggers
      DIGITAL.ConnectSyncRefTrigger("Sync1", "P30", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
      VI.ConnectSourceTrigger(sourcePins, trigType, "Sync1");

      VI.SelectWaveform(waveformName, sourcePins);
      VI.PrepareWaveform();
      VI.StartWaveform(sourcePins);

      // trigger with sync connected (after re-connecting sync triggers)
      for (int i = 0; i < waveSize; i++)
      {
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetDriveMode("P30", DIGITAL_DRV_MODE_LOW);
        TIME.Wait(0.010);

        VI.MeasureIAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedSamples[i], -(resultsM1D), visExpectedSamples[i]*tolerancePercent);
      }
      VI.StopWaveform(sourcePins);

      // Disconnect sync triggers
      VI.DisconnectSourceTrigger(sourcePins, trigType);
      DIGITAL.DisconnectSyncRef("Sync1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}
