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

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <UTLDMDHelpers.h>
#include <UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <CSCRM_ResMap.h>

#include <EVO_SyncReference.hxx>
#include <UTLSyncManager.h>
#include <stdio.h>
#include "CSCHDVIRegDef.h"

#include <unit_test/LtxUtso.h>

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

  unsigned int const trigSamples(16);

  // <add local helpers here>

  bool SetupEntryObject(const char *Name)
  {
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
      switch(symb -> GetType()) {
      case EV_PAT_SEQ: {
        EVO_PSeq *pseq = (EVO_PSeq *)symb;
        pseq->Execute(EVS_PATTERN_EXEC);
        int cid = ev_RunTime.GetLastSpecCxt ();
        pseq->LoadTiming(cid);
        ev_RunTime.RegisterPSeq(pseq);
        ret = true;
        break;
      }
      case EV_PAT_SETUP: {
        EVO_PatSetup *setup = (EVO_PatSetup *)symb;
        ev_RunTime. SetLastPatSetup(setup, true);
        boolean stat = symb -> Execute();
        int cid = ev_RunTime.GetLastSpecCxt ();
        setup -> LoadTiming(cid);
        ev_RunTime.RegisterPatSetup(setup);
        ret = true;
        break;
      }
      case EV_THREAD:
        break;
      case EV_SPEC:
        break;
      case EV_MASK:
        ((EVO_Mask *)symb) -> Setup();
        ret = true;
        break;
      case EV_LEVELS:
        symb -> Execute();
        ret = true;
        break;
      case EV_FLOWNODE:
        ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
        ((EVO_FlowNode *)symb) -> ExecSpec();
        ret = true;
        break;
      case EV_SYNC_REFERENCE:
        ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
        ret = ((EVO_SyncReference *) symb) -> Execute();
        break;
      }
    }
    return ret;
  }
}

// ***************************************************************************** 

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(VFVMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { sourceSize = 2, trigTypeSize = 2 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("RampWaveform");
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
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1},
      //{0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1},
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1},
      {0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.3;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      //{0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * 0.1);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.28; // this value depends on how long is the first and second triggers
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
      VI_SOURCE_TYPE const source(sources[sourceIdx]);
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

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(VFVMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { sourceSize = 2, trigTypeSize = 2 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("TriangleWaveform");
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
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1},
      //{0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1},
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1},
      {0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.475;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      //{0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * 0.1);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.3625;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
      VI_SOURCE_TYPE const source(sources[sourceIdx]);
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

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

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
      //{1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955},
      {1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955},
      {1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741, 1.01955}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.54387;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      //{0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * 0.1);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.248355;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * 0.1); // 10% of expected value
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
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(VFVMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;
 
  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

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
      //{0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1},
      {0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1},
      {0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.3125;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[3][16] = {
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      //{0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * 0.1);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.26875;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * 0.1); // 10% of expected value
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

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
TEST(IFIMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { sourceSize = 2, trigTypeSize = 2 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };

    PinML const sourcePins("OddPwrPins");
    PinML const measPins("EvenPwrPins");
    PinML const allPins("AllPwrPins");
    StringS const waveformName("RampWaveform");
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
      {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1},
      //{0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1},
      {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1},
      {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.103333;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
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
      double const stopLevel(-0.125);
      unsigned int const waveformSamples(trigSamples);
      double const waveformSampleRate(10000.0);
      VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples, VI_FORCE_I);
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
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
TEST(IFIMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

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
      //{0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1},
      {0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1},
      {0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.10625;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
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
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
TEST(IFIMSineWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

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
      //{0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736},
      {0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736},
      {0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919, 0.103736}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.120121;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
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
}

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
TEST(IFIMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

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
      //{0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1},
      {0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1},
      {0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312, 0.1}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.1);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.103375;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * 0.1); // 10% of expected value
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
}
