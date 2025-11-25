////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Anthony Thongkham
//              JS Lee
// Module:      viHdviSysTrigSSiteLIB.cpp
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
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "TestProg.hxx"

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    return dvrMgr->isSimulator();
  }

  bool isDMDx() {
    return (SYS.GetTestHeadType() == "DMDx" || SYS.GetTestHeadType() == "DxV");
  }

  const double MAX_CURRENT(CSCHDVI::VIS_IRANGE_256mA);   // +256 mA
  const double MIN_CURRENT(-CSCHDVI::VIS_IRANGE_256mA);  // -256 mA
  const double MAX_VCLAMP(CSCHDVI::VIS_VRANGE_7V);       // +7.0 V
  const double MIN_VCLAMP(-CSCHDVI::VIS_VRANGE_7V);      // -7.0 V
  const double MAX_ICLAMP(CSCHDVI::VIS_IRANGE_256mA);    // +256 mA
  const double MIN_ICLAMP(-CSCHDVI::VIS_IRANGE_256mA);   // -256 mA
  const double tolerancePercent(0.25);

  unsigned int const trigSamples(16);
  const double triggerDelay = (isDMDx())?150e-6:250e-6;
  const double rampDelay = 250e-6;
  const double defaultTimeout = 2.0; 

  #define WaitMacro() \
    TIME.StartTimer();\
    while ( VI.Wait(measPins) == true  ) {\
        if ( TIME.GetTimer() > defaultTimeout ) { \
            TIME.StopTimer();\
            break; \
        } \
    }

  // <add local helpers here>
}

#define ENABLE_VFVMRampWaveform 1
#define ENABLE_VFVMTriangleWaveform 1
#define ENABLE_VFVMSineWaveform 1
#define ENABLE_VFVMArbitraryWaveform 1
#define ENABLE_IFIMRampWaveform 1
#define ENABLE_IFIMTriangleWaveform 1
#define ENABLE_IFIMSineWaveform 1
#define ENABLE_IFIMArbitraryWaveform 1
#define ENABLE_SPR171040 1

// ***************************************************************************** 

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
    bool isVtap(SYS.GetTestHeadType() == "DxV");
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? (isVtap ? "Site1_Slot0_Mima_DxV" : "Site1_Slot0_Mima") : "Site1_Slot0");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));
  
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }
}

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
#ifdef ENABLE_VFVMRampWaveform
TEST(VFVMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { sourceSize = 2, trigTypeSize = 2, gangSize = 3 };
    VI_SOURCE_TYPE sources[sourceSize] = { VI_SOURCE_VIS, VI_SOURCE_PAS };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_STEP, VI_TRIGGER_START };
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
    double const visExpectedSamples[2][16] = {
      {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6},
      {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);

    // PAS expected sample results
    double const pasExpectedSamples[2][16] = {
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4},
      {0.1, 0.12, 0.14, 0.16, 0.18, 0.2, 0.22, 0.24, 0.26, 0.28, 0.3, 0.32, 0.34, 0.36, 0.38, 0.4}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) 
    {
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
      visExpectedAvgS1D[0] = 0.2;
      for (unsigned int j = 1; j < numPins; ++j)
        visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
      double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
      FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);

      // PAS expected average results
      FloatS1D pasExpectedAvgS1D(numPins);
      pasExpectedAvgS1D[0] = 0.1089;   // this value depends on how long is the first and second triggers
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
          double stopLevel(1.6);  // 1.6
          if (source == VI_SOURCE_PAS) {
            startLevel = 0.1;
            stopLevel = 0.4;  // 0.4
          }
          unsigned int const waveformSamples(trigSamples);
          double const waveformSampleRate(10000.0);   // 10000.0  max 100000.0
          VI.DefineRampWaveform(waveformName, sourcePins, startLevel, stopLevel, waveformSamples);
          VI.SetWaveformRange(waveformName, waveformRange);
          VI.LoadWaveform(waveformName);
          VI.SetWaveformSampleRate(waveformName, waveformSampleRate);

          SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
          SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
          VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
          VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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
            10e-6);  // 10e-6

          if (trigType == VI_TRIGGER_STEP) {
            
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
                
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);

#if 0       // use for debugging
            int numPins(measPins.GetNumPins());
            std::cout << "Expect:";
            for (int i = 0; i < numPins; ++i) {
              for( unsigned int x=0; x < (trigSamples-1); x++)
                std::cout << " " <<  visExpectedSampleM2D[SITE_1][i][x]; 
              std::cout << std::endl;
            } 
            std::cout << "Meas:  ";
            for (int i = 0; i < numPins; ++i) {
              for( unsigned int x=0; x < (trigSamples-1); x++)
                std::cout << " " <<  resultsM2D[SITE_1][i][x]; 
              std::cout << std::endl;
            } 
#endif

            if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D );
            else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
          } else {
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(triggerDelay);
              WaitMacro();
              CHECK_EQUAL(false, VI.Wait(measPins));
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
            {
              for( unsigned int x=0; x <trigSamples; x++) {
                SYS.GenerateTrigger("CPUTrigger");
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
              }
              WaitMacro();
              CHECK_EQUAL(false, VI.Wait(measPins));
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              if (source == VI_SOURCE_VIS) {
                for( unsigned int y=0; y <2; y++) {
                  for( unsigned int x=1; x <trigSamples; x++) {
                      CHECK_CLOSE(visExpectedSampleM2D[y][x], resultsM2D[y][x], visToleranceSampleM2D[y][x] );
                  }
                }
              }
              else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
            }
            VI.ClearMeasurements(measPins);

            VI.DisconnectSourceTrigger(sourcePins, trigType);
            VI.DisconnectMeasureTrigger(measPins, trigType);

            // problem on Diamond tester
            if ( false /*isDMDx()*/ ) {
                // Since this is a negative test to test the time,
                // reduce the timeout to be faster
                VI.SetTimeout(0.1); // 100 mili sec timeout

                SYS.GenerateTrigger("CPUTrigger");
                SYS.GenerateTrigger("CPUTrigger1");
                CHECK_EQUAL(true, VI.Wait(measPins));

                {
                  UnsignedM1D UnsignedResults;
                  VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                  CHECK_EQUAL(0, UnsignedResults);
                }
                VI.ClearMeasurements(measPins);
                // After done with a negative test, restore back the 2 second timeout
                VI.SetTimeout(defaultTimeout); // 2 sec timeout
            }

            VI.StopWaveform(sourcePins);

            VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
            VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

            VI.SelectWaveform(waveformName, sourcePins);
            VI.PrepareWaveform();
            VI.StartWaveform(sourcePins);
            TIME.Wait(0.0005);

            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              VI_MEASURE_SAMPLES,
              vmRange,
              trigSamples,
              10e-6);

            {
                if (source == VI_SOURCE_VIS)
                {
                    // 1 source sample is loaded on the output on a start waveform
                    // so only measure the first sample and not source it
                    SYS.GenerateTrigger("CPUTrigger1");
                    TIME.Wait(rampDelay);
                      
                    for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                      SYS.GenerateTrigger("CPUTrigger");
                      SYS.GenerateTrigger("CPUTrigger1");
                      TIME.Wait(rampDelay);
                    }
                }
                else
                {
                    for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                      SYS.GenerateTrigger("CPUTrigger");
                      SYS.GenerateTrigger("CPUTrigger1");
                      TIME.Wait(rampDelay);
                    }
                }
                
              WaitMacro();
              CHECK_EQUAL(false, VI.Wait(measPins));
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(trigSamples, UnsignedResults);
              FloatM2D resultsM2D;
              VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
              if (source == VI_SOURCE_VIS) {
                for( unsigned int y=0; y <2; y++) {
                  for( unsigned int x=0; x <trigSamples; x++) {
                      CHECK_CLOSE(visExpectedSampleM2D[y][x], resultsM2D[y][x], visToleranceSampleM2D[y][x] );
                  }
                }
              }
              else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
            }
            VI.ClearMeasurements(measPins);
          }

          VI.StopWaveform(sourcePins);

          VI.DisconnectSourceTrigger(measPins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);
          SYS.DisconnectSyncRef("CPUTrigger");
          SYS.DisconnectSyncRef("CPUTrigger1");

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
#endif // ENABLE_VFVMRampWaveform

/******************  New ******************************/
// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
#ifdef ENABLE_VFVMTriangleWaveform
TEST(VFVMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {0.1, 0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875},
      {0.1, 0.2875, 0.475, 0.6625, 0.85, 1.0375, 1.225, 1.4125, 1.6, 1.4125, 1.225, 1.0375, 0.85, 0.6625, 0.475, 0.2875}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.2875;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[2][16] = {
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375},
      {0.1, 0.1375, 0.175, 0.2125, 0.25, 0.2875, 0.325, 0.3625, 0.4, 0.3625, 0.325, 0.2875, 0.25, 0.2125, 0.175, 0.1375}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.1100;   // this value depends on how long is the first and second triggers
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * (tolerancePercent*2)); // x% of expected value  why ?
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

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

        // CPU Trigger
        SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        if (trigType == VI_TRIGGER_STEP) {
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D );
          else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
        } else {
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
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
          {
            for( unsigned int x=0; x <trigSamples; x++) {
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D );
            else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);

          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);

          // problem on Diamond tester
          if ( isDMDx() ) {
              // Since this is a negative test to test the time,
              // reduce the timeout to be faster
              VI.SetTimeout(0.1); // 100 mili sec timeout

              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              CHECK_EQUAL(true, VI.Wait(measPins));

              {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(0, UnsignedResults);
              }
              VI.ClearMeasurements(measPins);

              // After done with a negative test, restore back the 2 second timeout
              VI.SetTimeout(defaultTimeout); // 2 sec timeout
          }

          VI.StopWaveform(sourcePins);

          VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
          VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

          {
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
                CHECK_CLOSE(visExpectedSampleM2D, resultsM2D, visToleranceSampleM2D );
            else
                CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D, pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);
        }

        VI.StopWaveform(sourcePins);

        VI.DisconnectSourceTrigger(measPins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        SYS.DisconnectSyncRef("CPUTrigger");
        SYS.DisconnectSyncRef("CPUTrigger1");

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
#endif // ENABLE_VFVMTriangleWaveform

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
#ifdef ENABLE_VFVMSineWaveform
TEST(VFVMSineWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {1.01955, 1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741 },
      {1.01955, 1.31316, 1.54387, 1.67655, 1.69102, 1.58505, 1.3748, 1.09226, 0.780449, 0.486841, 0.256132, 0.123446, 0.108983, 0.214946, 0.425202, 0.707741 }};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * 0.20);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 1.31;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[2][16] = {
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968},
      {0.314944, 0.351645, 0.380484, 0.397069, 0.398877, 0.385632, 0.35935, 0.324032, 0.285056, 0.248355, 0.219516, 0.202931, 0.201123, 0.214368, 0.24065, 0.275968}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = (isDMDx())?0.3155:0.3340;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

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

        SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        if (trigType == VI_TRIGGER_STEP) {  
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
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
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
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
          {
            for( unsigned int x=0; x <trigSamples; x++) {
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(triggerDelay);
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D,pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);

          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);

          // problem on Diamond tester
          if ( isDMDx() ) {
          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          CHECK_EQUAL(true, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(0, UnsignedResults);
          }
          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
              VI.SetTimeout(defaultTimeout); // 2 sec timeout
          }

          VI.StopWaveform(sourcePins);

          VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
          VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

          {
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS)
              CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D,pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);
        }
        VI.StopWaveform(sourcePins);

        VI.DisconnectSourceTrigger(measPins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        SYS.DisconnectSyncRef("CPUTrigger");
        SYS.DisconnectSyncRef("CPUTrigger1");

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
#endif // ENABLE_VFVMSineWaveform

// Test: 2 syncs, 2 VIS/PAS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
#ifdef ENABLE_VFVMArbitraryWaveform
TEST(VFVMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;
 
  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {0.1, 0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375},
      {0.1, 0.20625, 0.3125, 0.41875, 0.525, 0.63125, 0.7375, 0.84375, 0.95, 1.05625, 1.1625, 1.26875, 1.375, 1.48125, 1.5875, 1.69375}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.206;
    for (unsigned int j = 1; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[0];
    double const visToleranceAvg(visExpectedAvgS1D[0] * tolerancePercent); // x% of expected value
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    // PAS expected sample results
    double const pasExpectedSamples[2][16] = {
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125},
      {0.1, 0.11875, 0.1375, 0.15625, 0.175, 0.19375, 0.2125, 0.23125, 0.25, 0.26875, 0.2875, 0.30625, 0.325, 0.34375, 0.3625, 0.38125}};
    FloatM2D const pasExpectedSampleM2D(pasExpectedSamples);
    FloatM2D const pasToleranceSampleM2D(pasExpectedSampleM2D * tolerancePercent);
    // PAS expected average results
    FloatS1D pasExpectedAvgS1D(numPins);
    pasExpectedAvgS1D[0] = 0.1;
    for (unsigned int j = 1; j < numPins; ++j)
      pasExpectedAvgS1D[j] = pasExpectedAvgS1D[0];
    double const pasToleranceAvg(pasExpectedAvgS1D[0] * (tolerancePercent*2)); // x% of expected value
    FloatM1D const pasExpectedAvgM1D(pasExpectedAvgS1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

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

        SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        if (trigType == VI_TRIGGER_STEP) {  
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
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
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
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
          {
            for( unsigned int x=0; x <trigSamples; x++) {
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(triggerDelay);
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS) {
              for( unsigned int y=0; y <2; y++) {
                for( unsigned int x=1; x <trigSamples; x++) {
                  CHECK_CLOSE(visExpectedSampleM2D[y][x], resultsM2D[y][x], visToleranceSampleM2D[y][x] );
                }
              }
            }
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D,pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);

          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);

          // problem on Diamond tester
          if ( isDMDx() ) {
              // Since this is a negative test to test the time,
              // reduce the timeout to be faster
              VI.SetTimeout(0.1); // 100 mili sec timeout

              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              CHECK_EQUAL(true, VI.Wait(measPins));

              {
                UnsignedM1D UnsignedResults;
                VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
                CHECK_EQUAL(0, UnsignedResults);
              }
              VI.ClearMeasurements(measPins);

              // After done with a negative test, restore back the 2 second timeout
              VI.SetTimeout(defaultTimeout); // 2 sec timeout
          }

          VI.StopWaveform(sourcePins);

          VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
          VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

          {
            if (source == VI_SOURCE_VIS)
            {
                // 1 source sample is loaded on the output on a start waveform
                // so only measure the first sample and not source it
                SYS.GenerateTrigger("CPUTrigger1");
                TIME.Wait(rampDelay);
                  
                for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            else
            {
                for( unsigned int x=0; x < trigSamples; x++) {    // 16 triggering
                  SYS.GenerateTrigger("CPUTrigger");
                  SYS.GenerateTrigger("CPUTrigger1");
                  TIME.Wait(rampDelay);
                }
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            if (source == VI_SOURCE_VIS) {
              for( unsigned int y=0; y <2; y++) {
                for( unsigned int x=1; x <trigSamples; x++) {
                  CHECK_CLOSE(visExpectedSampleM2D[y][x], resultsM2D[y][x], visToleranceSampleM2D[y][x] );
                }
              }
            }
            else
              CHECK_CLOSE(pasExpectedSampleM2D, resultsM2D,pasToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);
        }

        VI.StopWaveform(sourcePins);

        VI.DisconnectSourceTrigger(measPins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        SYS.DisconnectSyncRef("CPUTrigger");
        SYS.DisconnectSyncRef("CPUTrigger1");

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
#endif // ENABLE_VFVMArbitraryWaveform

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Ramp waveform
#ifdef ENABLE_IFIMRampWaveform
TEST(IFIMRampWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

    enum { trigTypeSize = 2, gangSize = 3 };
    VI_TRIGGER_TYPE trigTypes[trigTypeSize] = { VI_TRIGGER_START, VI_TRIGGER_START };
    const char* sourcePinGroups[gangSize] = {"OddPwrPins", "SourceGangBy2Pins", "SourceGangBy4Pins"};
    const char* measPinGroups[gangSize] = {"EvenPwrPins", "MeasGangBy2Pins", "MeasGangBy4Pins"};
    const unsigned int gangMultipliers[gangSize] = {1, 2, 4};
    const double tolerancePercents[gangSize] = {0.10, 0.15, 0.20};

    StringS const waveformName("RampWaveform");
    double const vfRange(1.8);
    double const ifRange(0.128);
    double const imRange(0.128);
    double const iClamp(MAX_CURRENT);
    double const vClamp(6.0);
    double const waveformRange(0.128);

    // VIS expected sample results
    double const visExpectedSamples[2][16] = {
      {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1},
      {0.101667, 0.103333, 0.105, 0.106667, 0.108333, 0.11, 0.111667, 0.113333, 0.115, 0.116667, 0.118333, 0.12, 0.121667, 0.123333, 0.125, 0.1}};

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

    for (int gangIdx = 0; gangIdx < gangSize; ++gangIdx) {
      PinML const sourcePins(sourcePinGroups[gangIdx]);
      PinML const measPins(measPinGroups[gangIdx]);
      PinML const allPins(sourcePins + measPins);
      unsigned int const gangMultiplier(gangMultipliers[gangIdx]);
      double const tolerancePercent(tolerancePercents[gangIdx]);

      unsigned int const numPins(measPins.GetNumPins());
      FloatM1D utlVoidM1D(numPins);
      utlVoidM1D = UTL_VOID; 
      FloatM2D utlVoidM2D(numPins);
      utlVoidM2D = UTL_VOID;

      FloatM2D const visExpectedSampleM2D(visExpectedSamples);
      FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
      // VIS expected average results
      FloatS1D visExpectedAvgS1D(numPins);
      visExpectedAvgS1D[0] = 0.1011235;
      visExpectedAvgS1D[1] = 0.101154;
      for (unsigned int j = 0; j < numPins; ++j)
        visExpectedAvgS1D[j] = visExpectedAvgS1D[j];
      FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
      FloatM1D const visToleranceAvg(visExpectedAvgM1D * tolerancePercent);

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

        SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        if (trigType == VI_TRIGGER_STEP) {
            // 1 source sample is loaded on the output on a start waveform
            // so only measure the first sample and not source it
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(rampDelay);
              
            for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
        } else {
          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          TIME.Wait(triggerDelay);
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(1, UnsignedResults);
          FloatM1D resultsM1D;
          VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
          CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
        }
        VI.ClearMeasurements(measPins);

        if (trigType == VI_TRIGGER_STEP) {
          for( unsigned int x=0; x <trigSamples; x++) {
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
          }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);

          VI.DisconnectSourceTrigger(sourcePins, trigType);
          VI.DisconnectMeasureTrigger(measPins, trigType);

          // problem on Diamond tester
          if ( isDMDx() ) {
          // Since this is a negative test to test the time,
          // reduce the timeout to be faster
          VI.SetTimeout(0.1); // 100 mili sec timeout

          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          CHECK_EQUAL(true, VI.Wait(measPins));

          {
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(0, UnsignedResults);
          }//CPU trigger

          VI.ClearMeasurements(measPins);

          // After done with a negative test, restore back the 2 second timeout
              VI.SetTimeout(defaultTimeout); // 2 sec timeout
          }

          VI.StopWaveform(sourcePins);

          VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
          VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

          {
            // 1 source sample is loaded on the output on a start waveform
            // so only measure the first sample and not source it
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(rampDelay);
              
            for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
            WaitMacro();
            CHECK_EQUAL(false, VI.Wait(measPins));
            UnsignedM1D UnsignedResults;
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(trigSamples, UnsignedResults);
            FloatM2D resultsM2D;
            VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
            CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
          }
          VI.ClearMeasurements(measPins);
        }
        VI.StopWaveform(sourcePins);

        VI.DisconnectSourceTrigger(measPins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);
        SYS.DisconnectSyncRef("CPUTrigger");
        SYS.DisconnectSyncRef("CPUTrigger1");

        VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
        TIME.Wait(0.002);

        VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
        VI.Disconnect(allPins);

        VI.DeleteWaveform(waveformName);
      }
    }
  }
}
#endif // ENABLE_IFIMRampWaveform

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Triangle waveform
#ifdef ENABLE_IFIMTriangleWaveform
TEST(IFIMTriangleWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {0.1, 0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125},
      {0.1, 0.103125, 0.10625, 0.109375, 0.1125, 0.115625, 0.11875, 0.121875, 0.125, 0.121875, 0.11875, 0.115625, 0.1125, 0.109375, 0.10625, 0.103125}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.103;
    visExpectedAvgS1D[1] = 0.103;
    for (unsigned int j = 0; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[j];
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    FloatM1D const visToleranceAvg(visExpectedAvgM1D * tolerancePercent);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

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

      SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
      SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
      VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
      VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

      if (trigType == VI_TRIGGER_STEP) {
        // 1 source sample is loaded on the output on a start waveform
        // so only measure the first sample and not source it
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(rampDelay);
          
        for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          TIME.Wait(rampDelay);
        }
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
      } else {
        UnsignedM1D UnsignedResults;
        FloatM1D resultsM1D;
        SYS.GenerateTrigger("CPUTrigger");
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(triggerDelay);
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, resultsM1D, visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {
        {
          for( unsigned int x=0; x <trigSamples; x++) {
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
          }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);

        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);

        // problem on Diamond tester
        if ( isDMDx() ) {
        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        SYS.GenerateTrigger("CPUTrigger");
        SYS.GenerateTrigger("CPUTrigger1");
        CHECK_EQUAL(true, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);
        }
        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
            VI.SetTimeout(defaultTimeout); // 2 sec timeout
        }

        VI.StopWaveform(sourcePins);

        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        {
            // 1 source sample is loaded on the output on a start waveform
            // so only measure the first sample and not source it
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(rampDelay);
              
            for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      VI.DisconnectSourceTrigger(measPins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      SYS.DisconnectSyncRef("CPUTrigger");
      SYS.DisconnectSyncRef("CPUTrigger1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}
#endif // ENABLE_IFIMTriangleWaveform

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Sine waveform
#ifdef ENABLE_IFIMSineWaveform
TEST(IFIMSineWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {0.103736, 0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919},
      {0.103736, 0.112911, 0.120121, 0.124267, 0.124719, 0.121408, 0.114837, 0.106008, 0.096264, 0.0870888, 0.0798791, 0.0757327, 0.0752807, 0.0785921, 0.0851625, 0.0939919}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.0872;
    visExpectedAvgS1D[1] = 0.0995;
    for (unsigned int j = 0; j < numPins; ++j)
      visExpectedAvgS1D[j] = visExpectedAvgS1D[j];
    FloatM1D const visExpectedAvgM1D(visExpectedAvgS1D);
    FloatM1D const visToleranceAvg(visExpectedAvgM1D);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

    // connect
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

      SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
      SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
      VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
      VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

      if (trigType == VI_TRIGGER_STEP) {
        // 1 source sample is loaded on the output on a start waveform
        // so only measure the first sample and not source it
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(rampDelay);
          
        for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          TIME.Wait(rampDelay);
        }
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        for( unsigned int y=0; y <2; y++) {
            for( unsigned int x=0; x <trigSamples; x++) {
                if (( x==0 ) && ( y==0 )) {}  
                else CHECK_CLOSE(visExpectedSampleM2D[y][x], -resultsM2D[y][x], visToleranceSampleM2D[y][x] );
            }
        }
      } else {
        UnsignedM1D UnsignedResults;
        FloatM1D resultsM1D;
        SYS.GenerateTrigger("CPUTrigger");
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(triggerDelay);
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, -resultsM1D, visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {
        {
          for( unsigned int x=0; x <trigSamples; x++) {
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
          }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);

        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);

        // problem on Diamond tester
        if ( isDMDx() ) {
            // Since this is a negative test to test the time,
            // reduce the timeout to be faster
            VI.SetTimeout(0.1); // 100 mili sec timeout

            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            CHECK_EQUAL(true, VI.Wait(measPins));

            {
              UnsignedM1D UnsignedResults;
              VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
              CHECK_EQUAL(0, UnsignedResults);
            }
            VI.ClearMeasurements(measPins);

            // After done with a negative test, restore back the 2 second timeout
            VI.SetTimeout(defaultTimeout); // 2 sec timeout
        }

        VI.StopWaveform(sourcePins);

        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        {
            // 1 source sample is loaded on the output on a start waveform
            // so only measure the first sample and not source it
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(rampDelay);
              
            for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      VI.DisconnectSourceTrigger(measPins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      SYS.DisconnectSyncRef("CPUTrigger");
      SYS.DisconnectSyncRef("CPUTrigger1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}
#endif // ENABLE_IFIMSineWaveform

// Test: 2 syncs, 2 VIS Source pins, 2 VIS Meas pins, Start/Step triggers on Arbitrary waveform
#ifdef ENABLE_IFIMArbitraryWaveform
TEST(IFIMArbitraryWaveform)
{
  // run on tester only
  if (isSim())
    return;

  // check successful SyncTable sync line allocation
  UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "Seq1", "SyncTableCPU");
  CHECK(setupObjects.Valid());
  if(setupObjects.Valid())
  {
    StringS StartSyncBurst("Th2");
    StringS StepSyncBurst("Th3");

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
    double const visExpectedSamples[2][16] = {
      {0.1, 0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312},
      {0.1, 0.101688, 0.103375, 0.105063, 0.10675, 0.108438, 0.110125, 0.111813, 0.1135, 0.115187, 0.116875, 0.118563, 0.12025, 0.121938, 0.123625, 0.125312}};
    FloatM2D const visExpectedSampleM2D(visExpectedSamples);
    FloatM2D const visToleranceSampleM2D(visExpectedSampleM2D * tolerancePercent);
    // VIS expected average results
    FloatS1D visExpectedAvgS1D(numPins);
    visExpectedAvgS1D[0] = 0.101;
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
    VI.SetTimeout(defaultTimeout); // 2 sec timeout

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

      SYS.ConnectSyncRef("CPUTrigger", "mySyncHdviS");
      SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
      VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
      VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

      if (trigType == VI_TRIGGER_STEP) {
        // 1 source sample is loaded on the output on a start waveform
        // so only measure the first sample and not source it
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(rampDelay);
          
        for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
          SYS.GenerateTrigger("CPUTrigger");
          SYS.GenerateTrigger("CPUTrigger1");
          TIME.Wait(rampDelay);
        }
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        UnsignedM1D UnsignedResults;
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(trigSamples, UnsignedResults);
        FloatM2D resultsM2D;
        VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
        CHECK_CLOSE(visExpectedSampleM2D, -resultsM2D,visToleranceSampleM2D );
      } else {
        UnsignedM1D UnsignedResults;
        FloatM1D resultsM1D;
        SYS.GenerateTrigger("CPUTrigger");
        SYS.GenerateTrigger("CPUTrigger1");
        TIME.Wait(triggerDelay);
        WaitMacro();
        CHECK_EQUAL(false, VI.Wait(measPins));
        VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        VI.ReadMeasureAverage(measPins, resultsM1D, utlVoidM1D);
        CHECK_CLOSE(visExpectedAvgM1D, -resultsM1D, visToleranceAvg);
      }
      VI.ClearMeasurements(measPins);

      if (trigType == VI_TRIGGER_STEP) {
        {
          for( unsigned int x=0; x <trigSamples; x++) {
            SYS.GenerateTrigger("CPUTrigger");
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(triggerDelay);
          }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);

        VI.DisconnectSourceTrigger(sourcePins, trigType);
        VI.DisconnectMeasureTrigger(measPins, trigType);

        // problem on Diamond tester
        if ( isDMDx() ) {
        // Since this is a negative test to test the time,
        // reduce the timeout to be faster
        VI.SetTimeout(0.1); // 100 mili sec timeout

        SYS.GenerateTrigger("CPUTrigger");
        SYS.GenerateTrigger("CPUTrigger1");
        CHECK_EQUAL(true, VI.Wait(measPins));

        {
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(0, UnsignedResults);
        }
        VI.ClearMeasurements(measPins);

        // After done with a negative test, restore back the 2 second timeout
            VI.SetTimeout(defaultTimeout); // 2 sec timeout
        }

        VI.StopWaveform(sourcePins);

        VI.ConnectSourceTrigger(sourcePins, trigType, "mySyncHdviS");
        VI.ConnectMeasureTrigger(measPins, trigType, "mySyncHdviM");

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

        {
            // 1 source sample is loaded on the output on a start waveform
            // so only measure the first sample and not source it
            SYS.GenerateTrigger("CPUTrigger1");
            TIME.Wait(rampDelay);
              
            for( unsigned int x=0; x < (trigSamples-1); x++) {    // 16-1 triggering
              SYS.GenerateTrigger("CPUTrigger");
              SYS.GenerateTrigger("CPUTrigger1");
              TIME.Wait(rampDelay);
            }
          WaitMacro();
          CHECK_EQUAL(false, VI.Wait(measPins));
          UnsignedM1D UnsignedResults;
          VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
          CHECK_EQUAL(trigSamples, UnsignedResults);
          FloatM2D resultsM2D;
          VI.ReadMeasureSamples(measPins, resultsM2D, utlVoidM2D);
          CHECK_CLOSE(visExpectedSampleM2D, -resultsM2D,visToleranceSampleM2D );
        }
        VI.ClearMeasurements(measPins);
      }
      VI.StopWaveform(sourcePins);

      VI.DisconnectSourceTrigger(measPins, trigType);
      VI.DisconnectMeasureTrigger(measPins, trigType);
      SYS.DisconnectSyncRef("CPUTrigger");
      SYS.DisconnectSyncRef("CPUTrigger1");

      VI.Force(sourcePins, VI_FORCE_I, 0.0, ifRange, vClamp);
      TIME.Wait(0.002);

      VI.Gate(allPins, VI_GATE_OFF_LOZ); // include force 0V
      VI.Disconnect(allPins);

      VI.DeleteWaveform(waveformName);
    }
  }
}
#endif // ENABLE_IFIMArbitraryWaveform

#ifdef ENABLE_SPR171040
// SPR171040: This test is used to read all possible conditions that generate invalid measurements and test the timeout combinations.
TEST(SPR_171040)
{
    // run on tester only
    if (isSim())
        return;
        
#define ENABLE_SIM_TRACE_SPR171040 0
#if ENABLE_SIM_TRACE_SPR171040
    LTXC::Core::TesterBusIf().enableLog();
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    LTXC::Core::Register& reg(hwc.getRegister());
    StringS slot = "Slot" + PinM("PwrPin2").GetSlotNumber(); // if pin is on multiple slots, ex. rsrc("Slot12+Slot13")
    LTXC::Core::Resource rsrc(slot);
    reg.setResource(rsrc);
    LTXC::Core::RegisterBus &rbus(rsrc.getRegisterBus());
    rbus.tracerMark("Begin SPR_171040"); // inserts a string into the trace file
#endif
        
    UnitTestSetupObjects setupObjects("SyncTableCPU");
    CHECK(setupObjects.Valid());
    
    // Test constants
    PinML pwrPin2("PwrPin2");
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
    FloatM1D utlVoidM1D(pwrPin2.GetNumPins()); // for ReadMeasureAverage
    utlVoidM1D = UTL_VOID;
    FloatM2D utlVoidM2D(pwrPin2.GetNumPins()); // for ReadMeasureSamples
    utlVoidM2D = UTL_VOID;
    double measTol = 0.01; // derived from experimental measurements on D10 and DMDx
      
    // Test setup for this sub test
    VI.Gate   (pwrPin2, VI_GATE_OFF_LOZ);
    VI.Connect(pwrPin2, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate   (pwrPin2, VI_GATE_ON);
      
#if 0
    // See SPR183472 "HDVI & VIS16 VI.ReadMeasureAverage() without prior calling VI.StarMeasure() behavior is not correct"
    // Remove this code block after that SPR is resolved
    // use for debugging (condition "1 == connectTrig && 0 == startMeas && 1 == sendTrig")
    {
        FloatM1D measVal_1_M1D, measVal_2_M1D;

        // We expect this case to measure the VI.Force value because we DO call VI.StartMeasure()
        // (condition "1 == connectTrig && 1 == startMeas && 1 == sendTrig")
        VI.InitializeMeasure(pin1);
        VI.SetInvalidMeasureValue(pwrPin2, invalidMeasVal);
        VI.SetMeasureVRange(pwrPin2, 1.8);
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectMeasureTrigger(pwrPin2, VI_TRIGGER_START, "mySyncHdviM");
        VI.ClearMeasurements(pwrPin2);
        VI.Force(pwrPin2, VI_FORCE_V, 0.5, 1.8, 0.1);
        TIME.Wait(0.01);
        VI.StartMeasure(pwrPin2, VI_MEASURE_V, VI_MEASURE_AVERAGE, 1.8, 16, 0.01);
        SYS.GenerateTrigger("CPUTrigger1");
        VI.Wait(pwrPin2);
        VI.ReadMeasureAverage(pwrPin2, measVal_1_M1D, utlVoidM1D); // measure value is 0.8
        std::cout << "force 0.5V and with measurement, measure results: " << measVal_1_M1D << std::endl;
      
        VI.DisconnectMeasureTrigger(pwrPin2, VI_TRIGGER_START);
        SYS.DisconnectSyncRef("CPUTrigger1");

        // We expect this case to NOT measure the VI.Force value because we DO NOT call VI.StartMeasure()
        // (condition "1 == connectTrig && 0 == startMeas && 1 == sendTrig")
        VI.InitializeMeasure(pin1);
        VI.SetInvalidMeasureValue(pwrPin2, invalidMeasVal);
        VI.SetMeasureVRange(pwrPin2, 1.8);
        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
        VI.ConnectMeasureTrigger(pwrPin2, VI_TRIGGER_START, "mySyncHdviM");
        VI.ClearMeasurements(pwrPin2);
        VI.Force(pwrPin2, VI_FORCE_V, 0.8, 1.8, 0.1);
        TIME.Wait(0.01);
        SYS.GenerateTrigger("CPUTrigger1");
        VI.Wait(pwrPin2);
        VI.ReadMeasureAverage(pwrPin2, measVal_2_M1D, utlVoidM1D); // measure value is 0.8
        std::cout << "force 0.8V and without measurement, measure results: " << measVal_2_M1D << std::endl;
      
        VI.DisconnectMeasureTrigger(pwrPin2, VI_TRIGGER_START);
        SYS.DisconnectSyncRef("CPUTrigger1");
    }
#endif

    VI.ForceV(pwrPin2, 0.0);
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
                    VI.InitializeMeasure(pwrPin2);
                    VI.SetInvalidMeasureValue(pwrPin2, invalidMeasVal);
                    VI.SetMeasureVRange(pwrPin2, 1.8);

                    // There is no API to just change the measure mode
                    // Perform StartMeasure to set it
                    VI.StartMeasure(pwrPin2, VI_MEASURE_V, measMode, 1.8, 1, 1e-3);
                    VI.Wait(pwrPin2);

                    if (measMode == VI_MEASURE_AVERAGE)
                        VI.SetSamplesAverageCount(pwrPin2, iAvgCount); // for ReadMeasureAverage
                    else // VI_MEASURE_SAMPLES
                        VI.SetMeasureSamples(pwrPin2, iSamples); // for ReadMeasureSamples
              
                    // Define expected results              
                    double forceVal = testCount*initForceVal;  // create a unique force value per test
                    bool shouldTimeOut(false);
                    FloatM expMeas;
                    if      (0 == connectTrig && 0 == startMeas && 0 == sendTrig){
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (0 == connectTrig && 0 == startMeas && 1 == sendTrig){
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (0 == connectTrig && 1 == startMeas && 0 == sendTrig){
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else if (0 == connectTrig && 1 == startMeas && 1 == sendTrig){
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else if (1 == connectTrig && 0 == startMeas && 0 == sendTrig){
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (1 == connectTrig && 0 == startMeas && 1 == sendTrig) {
                        shouldTimeOut = false;
                        expMeas = invalidMeasVal; // See SPR183472
                    }
                    else if (1 == connectTrig && 1 == startMeas && 0 == sendTrig){
                        shouldTimeOut = true;
                        expMeas = invalidMeasVal;
                    }
                    else if (1 == connectTrig && 1 == startMeas && 1 == sendTrig){
                        shouldTimeOut = false;
                        expMeas = forceVal;
                    }
                    else {
                        CHECK(false); // should never be reached
                    }
              
                    //force new value
                    VI.Force(pwrPin2, VI_FORCE_V, forceVal, 1.8, 0.2);
                    TIME.Wait(0.01);

                    VI.ClearMeasurements(pwrPin2); // clear measurement FIFO
              
                    if (connectTrig) {
                        SYS.ConnectSyncRef("CPUTrigger1", "mySyncHdviM");
                        VI.ConnectMeasureTrigger(pwrPin2, trigType, "mySyncHdviM");
                    }
              
                    if (startMeas) {
                        VI.StartMeasure(pwrPin2, VI_MEASURE_V, measMode, 1.8, iSamples, 1e-3);
                    }
              
                    if (connectTrig && sendTrig) {
                        if (trigType == VI_TRIGGER_START) {
                            SYS.GenerateTrigger("CPUTrigger1");
                        }
                        else {// VI_TRIGGER_STEP
                            for (int i = 0; i < iSamples; ++i) {
                                SYS.GenerateTrigger("CPUTrigger1");
                                TIME.Wait(0.001); // must be insert a delay between the triggers, otherwise timeout always occurs
                            }
                        }
                    }
              
                    // Check for timed out and whether it waited the time-out amount of time
                    TIME.StartTimer();
                    BoolM1D timedOutM1D = VI.Wait(pwrPin2);
                    FloatS elapsedTime = TIME.StopTimer();
              
                    // Perform the measurement
                    FloatM1D measValM1D;
                    FloatM2D measValM2D;
                    if (measMode == VI_MEASURE_AVERAGE) {
                        VI.ReadMeasureAverage(pwrPin2, measValM1D, utlVoidM1D);
                    }
                    else { // VI_MEASURE_SAMPLES
                        VI.ReadMeasureSamples(pwrPin2, measValM2D, utlVoidM2D);
                    }
              
#if 0       // use for debugging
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
#if ENABLE_SIM_TRACE_SPR171040
                    rbus.tracerMark(msg.str());
#endif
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
                    VI.DisconnectMeasureTrigger(pwrPin2, trigType);
                    SYS.DisconnectSyncRef("CPUTrigger1");
                }
            }
        }
    }
    VI.ForceV(pwrPin2, 0.0);
    
#if ENABLE_SIM_TRACE_SPR171040
    rbus.tracerMark("End SPR_171040");
    LTXC::Core::TesterBusIf().disableLog();
#endif
}
#endif //ENABLE_SPR171040
