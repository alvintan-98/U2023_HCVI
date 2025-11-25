////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
// Module:      viHdviSyncMSiteLIB.cpp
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
  const unsigned int DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT(1); 

  unsigned int const measSamples(4);
  unsigned int const stepTrigSamples(4);
  unsigned int const startTrigSamples(1);
  unsigned int const sampleAverageCount(8);

  // <add local helpers here>

  // ***************************************************************************** 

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

// ***************************************************************************** *************************

// Test the Measure Rountines: force voltage and measure voltage with Sync trigger
TEST(VFVMSyncTrigger)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StepSyncBurst("Th1");
    StringS StartSyncBurst("Th2");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { vforceSize = 4, measMethodSize = 2, gangSize = 4, trigSize = 2};
    double vForces[vforceSize]  =       { 1.0, 1.2, 3.1, 4.0 };
    double vfRanges[vforceSize] =       { 1.8, 1.8, 3.6, 7.0 };
    double vmRanges[vforceSize] =       { 1.2, 1.2, 3.6, 7.0 };
    VI_MEASURE_MODE measModes[vforceSize] = {
      VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupOdd2", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    VI_TRIGGER_TYPE trigTypes[trigSize]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const measPins(pinGroups[gangIdx]);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(measPins.GetNumPins());
      utlVoidM2D = UTL_VOID; 

      VI.Gate(measPins, VI_GATE_OFF_LOZ);
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);

      VI.Gate(measPins, VI_GATE_ON);

      VI.SetInvalidMeasureValue(measPins, 2e32);
      VI.InitializeMeasure(measPins);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const &vForce(vForces[forceIdx]);
          double const &vfRange(vfRanges[forceIdx]);
          double const &vmRange(vmRanges[forceIdx]);
          VI_MEASURE_MODE const measMode(measModes[forceIdx]);

          double const expectedVal(isSim() ? 0.0 : vForce);
          double const resolutionVal(expectedVal * 0.1); // 10% of expected value

          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP * gangMultiplier);

          for (int trigIdx = 0; trigIdx < trigSize; ++trigIdx) {
            VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);
            if (measMode == VI_MEASURE_SAMPLES && trigType == VI_TRIGGER_START)
              continue;
            unsigned int const trigSamples(
              trigType == VI_TRIGGER_STEP ?
                stepTrigSamples : startTrigSamples);
            unsigned int const avgCount(
              trigType == VI_TRIGGER_STEP ? 
                sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
 
            // Connect sync triggers
            DIGITAL.ConnectSyncRefTrigger(
              "Sync1",
              "P30",
              DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
              DIGITAL_TRIGGER_PULSE);
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              measMode,
              vmRange,
              measSamples,
              10e-6,
              avgCount);

            // Execute pattern with sync connected
            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
              
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
            }
            if (measMode == VI_MEASURE_SAMPLES) {  
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
            } else {
              FloatM1D Results;
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolutionVal);
            }
            VI.ClearMeasurements(measPins);

            // Re-execute pattern with sync connected
            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
            }
            if (measMode == VI_MEASURE_SAMPLES) {
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
            } else {
              FloatM1D Results;
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolutionVal);
            }
            VI.ClearMeasurements(measPins);

            // Disconnect sync triggers

            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");

            // Re-execute pattern without sync connected
            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
            CHECK_EQUAL(true, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(measPins);

            // Re-connect sync triggers
            DIGITAL.ConnectSyncRefTrigger(
              "Sync1",
              "P30",
              DIGITAL_CMP_VOH,
              EDGE_RISING /*EDGE_FALLING*/,
              DIGITAL_TRIGGER_PULSE);
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              measMode,
              vmRange,
              measSamples,
              10e-6,
              avgCount);

            // Execute pattern with sync connected (after re-connecting sync triggers)
            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
            }
            if (measMode == VI_MEASURE_SAMPLES) {  
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
            } else {
              FloatM1D Results;
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolutionVal);
            }
            VI.ClearMeasurements(measPins);

            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");
          }
        }
      }
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(measPins);
    }
  }
}


// Test the Measure Rountines: force voltage and measure diff voltage with Sync trigger
// Note: since odd and even channels are connected together on the loadboard, 
//       the measured diff voltage is zero.
TEST(VFVMDiffSyncTrigger)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StepSyncBurst("Th1");
    StringS StartSyncBurst("Th2");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { vforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, trigSize = 2 };
    double vForces[vforceSize]  =       { 1.2, 3.1, 6.5 };
    double vRefForces[vforceSize] =     { 0.5, 0.5, 0.5 };
    double vfRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
    double vmRanges[vforceSize] =       { 1.8, 3.6, 7.0 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    VI_TRIGGER_TYPE trigTypes[trigSize]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(2); // 2 sec timeout

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
    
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

    for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
      VI.SetMeasureMethod(measMethods[methodIdx]);
      CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const expectedVal(vForces[forceIdx] - vRefForces[forceIdx]);
        double const resolutionVal(expectedVal * 0.1); // 10% of the expected value
        // Clamp/Force setup
        VI.Force(measPins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], MAX_CURRENT);
        VI.Force(refPins, VI_FORCE_V, vRefForces[forceIdx], vfRanges[forceIdx], MAX_CURRENT);

        for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
          VI_MEASURE_MODE const measMode(measModes[modeIdx]);
          VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);
          unsigned int const avgCount(trigType == VI_TRIGGER_STEP ? sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

          for (int trigIdx = 0; trigIdx < trigSize; ++trigIdx) {
            VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);
            if (measMode == VI_MEASURE_SAMPLES && trigType == VI_TRIGGER_START)
              continue;
            unsigned int const trigSamples(
              trigType == VI_TRIGGER_STEP ?
                stepTrigSamples : startTrigSamples);
            unsigned int const avgCount(
              trigType == VI_TRIGGER_STEP ? 
                sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

            DIGITAL.ConnectSyncRefTrigger(
              "Sync1",
              "P30",
              DIGITAL_CMP_VOH, EDGE_RISING /*EDGE_FALLING*/,
              DIGITAL_TRIGGER_PULSE);
            VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

            // start measure diff
            VI.StartMeasureDiff(
              measPins,
              refPins,
              VI_MEASURE_V,
              measModes[modeIdx],
              vmRanges[forceIdx],
              measSamples,
              10e-6,
              avgCount);

            if (trigType == VI_TRIGGER_STEP)
              DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
            else
              DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
            CHECK_EQUAL(false, VI.Wait(measPins));

            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            if (measMode == VI_MEASURE_SAMPLES) {  
              FloatM2D M2DResults;
              VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
              CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
            } else {
              FloatM1D Results;
              VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
              CHECK_CLOSE(expectedVal, Results , resolutionVal);
            }
            VI.ClearMeasurements(measPins);

            VI.DisconnectMeasureTrigger(measPins, trigType);
            DIGITAL.DisconnectSyncRef("Sync1");
          }
        }
      }
    }
    VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(allPins);
  }
}

// Test the Measure Rountines: force voltage and measure current with Sync trigger
TEST(VFIMSyncTrigger)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StepSyncBurst("Th1");
    StringS StartSyncBurst("Th2");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4, trigSize = 2 };
    double vForces[vforceSize]  =           { 2.5,   6.8   };
    double vfRanges[vforceSize] =           { 3.6,   7.0   };
    double imRanges[vforceSize] =           { 0.001, 0.008 };
    double vGangForces[vforceSize]  =       { 1.7,   3.5   };
    double vfGangRanges[vforceSize] =       { 1.8,   3.6   };
    double imGangRanges[vforceSize] =       { 0.128, 0.256 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupOdd3", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    double const resistorVals[gangSize] = {3920.0, 8.0, 4.0, 2.0};
    VI_TRIGGER_TYPE trigTypes[trigSize]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(0.002); // 2 msec

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const measPins(pinGroups[gangIdx]);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
      double const resistorVal(resistorVals[gangIdx]);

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
          double const vForce(gangIdx == 0 ? vForces[forceIdx] : vGangForces[forceIdx]);
          double const imRange((gangIdx == 0 ? imRanges[forceIdx] : imGangRanges[forceIdx]) * gangMultiplier);
          double const vfRange(gangIdx == 0 ? vfRanges[forceIdx] : vfGangRanges[forceIdx]);

          VI.Force(measPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP * gangMultiplier);
          double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
          double const resolutionVal(expectedVal * 0.1); // 10% of expected value

          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            VI_MEASURE_MODE const measMode(measModes[modeIdx]);
            VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);
            unsigned int const avgCount(trigType == VI_TRIGGER_STEP ? sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

            for (int trigIdx = 0; trigIdx < trigSize; ++trigIdx) {
              VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);
              if (measMode == VI_MEASURE_SAMPLES && trigType == VI_TRIGGER_START)
                continue;
              unsigned int const trigSamples(
                trigType == VI_TRIGGER_STEP ?
                  stepTrigSamples : startTrigSamples);
              unsigned int const avgCount(
                trigType == VI_TRIGGER_STEP ? 
                  sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

              DIGITAL.ConnectSyncRefTrigger(
                "Sync1",
                "P30",
                DIGITAL_CMP_VOH,
                EDGE_RISING /*EDGE_FALLING*/,
                DIGITAL_TRIGGER_PULSE);
              VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measMode,
                imRange,
                measSamples,
                10e-6,
                avgCount);

              if (trigType == VI_TRIGGER_STEP)
                DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              else
                DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
              CHECK_EQUAL(false, VI.Wait(measPins));

              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              if (measMode == VI_MEASURE_SAMPLES) {  
                FloatM2D M2DResults;
                VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
              } else {
                FloatM1D Results;
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolutionVal);
              }
              VI.ClearMeasurements(measPins);

              VI.DisconnectMeasureTrigger(measPins, trigType);
              DIGITAL.DisconnectSyncRef("Sync1");
            }
          }
        }
      }
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(measPins);
    }
  }
}

// Test the Measure Rountines: force current and measure current with Sync trigger
TEST(IFIMSyncTrigger)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StepSyncBurst("Th1");
    StringS StartSyncBurst("Th2");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4, trigSize = 2 };
    double iForces[iforceSize]  =       { 0.007, 0.125, 0.175 };
    double iGangForces[iforceSize]  =   { 0.007, 0.125, 0.250 };
    double ifRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
    double imRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupOdd5", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    double const resistorVals[gangSize] = {40.0, 8.0, 4.0, 2.0};
   VI_TRIGGER_TYPE trigTypes[trigSize]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(0.002); // 2 msec

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);

    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const measPins(pinGroups[gangIdx]);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
      double const resistorVal(resistorVals[gangIdx]);

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(measPins.GetNumPins());
      utlVoidM2D = UTL_VOID;

      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      VI.SetClampsI(measPins, MAX_CURRENT * gangMultiplier);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
        VI.SetMeasureMethod(measMethods[methodIdx]);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < iforceSize; ++forceIdx) {
          double const iForce((gangIdx == 0 ? iForces[forceIdx] : iGangForces[forceIdx]) * gangMultiplier);
          double const ifRange(ifRanges[forceIdx] * gangMultiplier);
          double const imRange(imRanges[forceIdx] * gangMultiplier);
          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
          TIME.Wait(0.001);
          double const expectedVal(isSim() ? 0.0 : iForce);
          double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      
          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            VI_MEASURE_MODE const measMode(measModes[modeIdx]);
            VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);
            unsigned int const avgCount(trigType == VI_TRIGGER_STEP ? sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

            for (int trigIdx = 0; trigIdx < trigSize; ++trigIdx) {
              VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);
              if (measMode == VI_MEASURE_SAMPLES && trigType == VI_TRIGGER_START)
                continue;
              unsigned int const trigSamples(
                trigType == VI_TRIGGER_STEP ?
                  stepTrigSamples : startTrigSamples);
              unsigned int const avgCount(
                trigType == VI_TRIGGER_STEP ? 
                  sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

              DIGITAL.ConnectSyncRefTrigger(
                "Sync1",
                "P30",
                DIGITAL_CMP_VOH,
                EDGE_RISING /*EDGE_FALLING*/,
                DIGITAL_TRIGGER_PULSE);
              VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_I,
                measMode,
                imRange,
                measSamples,
                10e-6,
                avgCount);

              if (trigType == VI_TRIGGER_STEP)
                DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              else
                DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
              CHECK_EQUAL(false, VI.Wait(measPins));

              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              if (measMode == VI_MEASURE_SAMPLES) {  
                FloatM2D M2DResults;
                VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
              } else {
                FloatM1D Results;
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolutionVal);
              }
              VI.ClearMeasurements(measPins);

              VI.DisconnectMeasureTrigger(measPins, trigType);
              DIGITAL.DisconnectSyncRef("Sync1");
            }
          }
        }
      }
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(measPins);
    }
  }
}

// Test the Measure Rountines: force current and measure voltage with Sync trigger
TEST(IFVMSyncTrigger)
{
  // run on tester only
  if (isSim())
    return;

  if (SetupEntryObject("PWTFlow_OnStart_0_0_0")) {
    SetupEntryObject("Mask1");
    SetupEntryObject("pwt_levels1");
    SetupEntryObject("Seq1");
    StringS StepSyncBurst("Th1");
    StringS StartSyncBurst("Th2");
    // check successful SyncTable sync line allocation
    CHECK(SetupEntryObject("SyncTable1") == true);

    enum { iforceSize = 3, measModeSize = 2, measSampleSize = 2, measMethodSize = 2, gangSize = 4, trigSize = 2 };
    double iForces[iforceSize]  =       { 0.007, 0.085, 0.175 };
    double iGangForces[iforceSize]  =   { 0.007, 0.125, 0.250 };
    double ifRanges[iforceSize] =       { 0.008, 0.128, 0.256 };
    double vmRanges[iforceSize] =       { 1.8,   3.6,   7.0   };
    VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* pinGroups[gangSize] = {"pinGroupOdd5", "pinGroupGangBy2", "pinGroupGangBy4", "pinGroupGangBy8"};
    unsigned int const gangMultipliers[gangSize] = {1, 2, 4, 8};
    double const resistorVals[gangSize] = {40.0, 8.0, 4.0, 2.0};
    VI_TRIGGER_TYPE trigTypes[trigSize]  = { VI_TRIGGER_START, VI_TRIGGER_STEP };

    VI.SetTimeout(0.002); // 2 msec

    // connect
    DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
    
    // test using pinlist
    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const measPins(pinGroups[gangIdx]);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
      double const resistorVal(resistorVals[gangIdx]);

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
          double const iForce((gangIdx == 0 ? iForces[forceIdx] : iGangForces[forceIdx]) * gangMultiplier);
          double const ifRange(ifRanges[forceIdx] * gangMultiplier);
          double const vmRange(vmRanges[forceIdx]);
          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_I, iForce, ifRange, MAX_VCLAMP);
          TIME.Wait(0.001);
          double const expectedVal(isSim() ? 0.0 : iForce * resistorVal); // resistor based non-gang/gang
          double const resolutionVal(expectedVal * 0.1); // 10% of expected value
      
          for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
            VI_MEASURE_MODE const measMode(measModes[modeIdx]);
            VI_TRIGGER_TYPE const trigType(measMode == VI_MEASURE_AVERAGE ? VI_TRIGGER_START : VI_TRIGGER_STEP);
            unsigned int const avgCount(trigType == VI_TRIGGER_STEP ? sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

          for (int trigIdx = 0; trigIdx < trigSize; ++trigIdx) {
            VI_TRIGGER_TYPE trigType(trigTypes[trigIdx]);
            if (measMode == VI_MEASURE_SAMPLES && trigType == VI_TRIGGER_START)
              continue;
            unsigned int const trigSamples(
              trigType == VI_TRIGGER_STEP ?
                stepTrigSamples : startTrigSamples);
            unsigned int const avgCount(
              trigType == VI_TRIGGER_STEP ? 
                sampleAverageCount : DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

              DIGITAL.ConnectSyncRefTrigger(
                "Sync1",
                "P30",
                DIGITAL_CMP_VOH,
                EDGE_RISING /*EDGE_FALLING*/,
                DIGITAL_TRIGGER_PULSE);
              VI.ConnectMeasureTrigger(measPins, trigType, "Sync1");

              // start measure
              VI.StartMeasure(
                measPins,
                VI_MEASURE_V,
                measMode,
                vmRange,
                measSamples,
                10e-6,
                avgCount);

              if (trigType == VI_TRIGGER_STEP)
                DIGITAL.TestPattern(StepSyncBurst, false, TM_PASS);
              else
                DIGITAL.TestPattern(StartSyncBurst, false, TM_PASS);
              CHECK_EQUAL(false, VI.Wait(measPins));

              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              if (measMode == VI_MEASURE_SAMPLES) {  
                FloatM2D M2DResults;
                VI.ReadMeasureSamples(measPins, M2DResults, utlVoidM2D);
                CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
              } else {
                FloatM1D Results;
                VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results , resolutionVal);
              }
              VI.ClearMeasurements(measPins);

              VI.DisconnectMeasureTrigger(measPins, trigType);
              DIGITAL.DisconnectSyncRef("Sync1");
            }
          }
        }
      }
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(measPins);
    }
  }
}
