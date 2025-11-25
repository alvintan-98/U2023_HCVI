//-----------------------------------------------------------------------------
// viDps16GangBy2MeasLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the dps16 driver.
// Requires a tester with at least 1 dps16 board, in order to pass.
// The viDps16EUT.uno/viDps16HUT.una file must be adjusted to match the dps16 board in the
// particular tester.
//
// This is a 2 site program.
//
//   Diamond     Unison       Resistor
//   Channels    Channels     Values
//   ----------------------------------
//   0           1            None
//   2           3            None
//   4           5            None
//   6           7            None
//   8           9            None
//   10          11           None
//   12          13           None
//   14          15           None
//
//   Pins        Unison Channels
//   ----------------------------------
//   pin1        1, 9
//   pin2        3, 11
//   pin3        5, 13
//   pin4        7, 15
//
//   PinGroups   Pins
//   ----------------------------------
//   pinGroup1   pin1, pin2, pin3, pin4
//-----------------------------------------------------------------------------

#include "DPS16.h"
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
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

  unsigned int gangMultiplier(2);

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("PHX_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture
}

// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMCpuTrigger)
{
  DumpDebug0("VFVMCpuTrigger");
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =       { 1.2, 5.8 };
  double vfRanges[vforceSize] =       { 6.0, 6.0 };
  double vmRanges[vforceSize] =       { 6.0, 6.0 };
  VI_MEASURE_MODE measModes[vforceSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[vforceSize] = { 1, 4 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  PinML pins("pinGroup1");

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;
   
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      VI.Force(pins, VI_FORCE_V, vForces[forceIdx], vfRanges[forceIdx], DPS16_IRANGE_2A * gangMultiplier);
      TIME.Wait(0.002);
      double const expectedVal(isSim() ? 0.0 : vForces[forceIdx]);
      double const resolutionVal(expectedVal * 0.1); // 10% of expected value

      // start measure
      VI.StartMeasure(
        pins,
        VI_MEASURE_V,
        measModes[forceIdx],
        vmRanges[forceIdx],
        measSamples[forceIdx],
        10e-6);
      CHECK_EQUAL(vfRanges[forceIdx], VI.GetForceVRange(pins));
      CHECK_EQUAL(false, VI.Wait(pins));

      // read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
        VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
        CHECK_EQUAL(1, UnsignedResults);
        VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
        CHECK_CLOSE(expectedVal, Results, resolutionVal);
      } else {
        VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
        CHECK_EQUAL(measSamples[forceIdx], UnsignedResults);
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedVal, M2DResults , resolutionVal);
      }

      // start auto measure
      VI.StartMeasure(pins, VI_MEASURE_V, measModes[forceIdx]);
      CHECK_EQUAL(false, VI.Wait(pins));

      // read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE) {
        VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
        CHECK_CLOSE(expectedVal, Results , resolutionVal);
      }
      else {
        FloatM2D M2DResults;
        VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
      }

      // start and read measure
      if (measModes[forceIdx] == VI_MEASURE_AVERAGE){
        VI.MeasureVAverage(pins, Results, utlVoidM1D);
        CHECK_CLOSE(expectedVal, Results, resolutionVal);
      }
      else {
        FloatM2D M2DResults;
        VI.MeasureVSamples(pins, M2DResults, utlVoidM2D);
        CHECK_CLOSE(expectedVal, M2DResults, resolutionVal);
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}

// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(VFIMCpuTrigger)
{
  DumpDebug0("VFIMCpuTrigger");
  // run both on simulator and tester

  enum { vforceSize = 2, measModeSize = 2, measSampleSize = 2, measMethodSize = 2 };
  double vForces[vforceSize]  =           { 0.09,  5.8   };
  double vfRanges[vforceSize] =           { 6.0,   6.0   };
  double imRanges[vforceSize] =           { 0.002, 0.200 };
  VI_MEASURE_MODE measModes[measModeSize] = { VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES };
  int measSamples[measSampleSize] = { 1, 4 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
  double const resistorVal(50.0);

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  PinML pins("pinGroup1");

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pins.GetNumPins());
  utlVoidM2D = UTL_VOID;
  FloatM1D Results;
  FloatM FloatMResults;
  UnsignedM1D UnsignedResults;
  
  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
    VI.SetMeasureMethod(measMethods[methodIdx]);
    CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      double const vForce(vForces[forceIdx]);
      VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], DPS16_IRANGE_2A * gangMultiplier);
      TIME.Wait(0.002);
      double const expectedVal(isSim() ? 0.0 : (vForce/resistorVal));
      double const resolution(expectedVal * 0.1); // 10% of expected value
      
      for (int modeIdx = 0; modeIdx < measModeSize; ++modeIdx) {
        for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
          double const imRange(imRanges[forceIdx] * gangMultiplier);
          // start measure
          VI.StartMeasure(
            pins,
            VI_MEASURE_I,
            measModes[modeIdx],
            imRange,
            measSamples[sampleIdx],
            10e-6);
            CHECK_EQUAL(false, VI.Wait(pins));

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureCount(pins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults);
            VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            VI.ReadMeasureCount(pins, UnsignedResults,  utlVoidM1D);
            CHECK_EQUAL(measSamples[sampleIdx], UnsignedResults);
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }
           // start auto measure
          VI.StartMeasure(pins, VI_MEASURE_I, measModes[modeIdx]);
          CHECK_EQUAL(false, VI.Wait(pins));
          //TIME.Wait(0.2);

          // read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.ReadMeasureAverage(pins, Results,  utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results , resolution);
          }
          else {
            FloatM2D M2DResults;
            VI.ReadMeasureSamples(pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults, resolution);
          }

          // start and read measure
          if (measModes[modeIdx] == VI_MEASURE_AVERAGE) {
            VI.MeasureIAverage(pins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolution);
          }
          else {
            FloatM2D M2DResults;
            VI.MeasureISamples(pins, M2DResults, utlVoidM2D);
            CHECK_CLOSE(expectedVal, M2DResults , resolution);
          }
        }
      }
    }
  }
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
  VI.Disconnect(pins);
}
