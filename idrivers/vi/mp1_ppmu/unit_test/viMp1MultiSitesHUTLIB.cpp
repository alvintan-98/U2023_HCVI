//-----------------------------------------------------------------------------
// viMp1MultiSitesHUTLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>


#include "../mp1_ppmu.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  int isDebug() {
    static char * debugStr(::getenv("DEBUG_MSITE_PM1_PPMU"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }
} // end of namespace

#if 1
TEST(FVMV)
{
  std::cout << "Running FVMV ..." << std::endl;

  // smaller pin group is used for debugging
#if 0
  PinML const testPins("Port0_Data");
  PinML const refPins("Port1_Data");
  PinML const allPins("Port0_Data + Port1_Data");
#endif
#if 1
  PinML const testPins("Port0_Data + Port2_Data");
  PinML const refPins ("Port1_Data + Port3_Data");
  PinML const allPins ("Port0_Data + Port1_Data + Port2_Data + Port3_Data");
#endif

  enum { numSites = 2 };
  double forces[numSites] = { 0.5, 1.0 };
  FloatM forceM;
    
  double const resolutionVal(0.15 * MAX_VMEAS_RANGE); // 15% of voltage range
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    if (isDebug())
      std::cout << "Site=" << site << ", force = " << forceM[site] << std::endl;
  }
    
  VI.InitializeMeasure(allPins);
  VI.SetMeasureSamples(allPins, 5);

  VI.SetMeasureIRange(testPins, MAX_IRANGE);
  VI.SetMeasureVRange(refPins, MAX_VMEAS_RANGE);
  
  VI.SetClampsI(testPins, MAX_ICLAMP, MIN_ICLAMP);
  VI.SetClampsV(refPins, MAX_VCLAMP, MIN_VCLAMP);

  VI.ForceV(testPins, forceM, MAX_VFORCE_RANGE);
  VI.ForceI(refPins, 1e-6, IRANGE_4p096mA);
    
  VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(allPins, VI_GATE_ON);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(VI.GetForceV(testPins));
  VI.MeasureVAverage(refPins, resultM1D, expectM1D);
 
  if (isDebug()) { 
    std::cout << "  testPins = " << testPins << std::endl;
    std::cout << "  refPins  = " << refPins << std::endl;
    int const numPins(refPins.GetNumPins());
    for (int i = 0; i < numPins; ++i) {
      std::cout << "  expect[" << SITE_1 << "] = " << expectM1D[SITE_1][i]
      << ", meas[" << SITE_1 << "] = " <<  resultM1D[SITE_1][i] << std::endl;
      std::cout << "  expect[" << SITE_2 << "] = " << expectM1D[SITE_2][i]
        << ", meas[" << SITE_2 << "] = " <<  resultM1D[SITE_2][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectM1D, resultM1D, 0.15 * expectM1D);

  VI.StartMeasure(
    refPins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    MAX_VMEAS_RANGE,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(refPins));

  VI.ReadMeasureAverage(refPins, resultM1D, expectM1D);
  CHECK_CLOSE(expectM1D, resultM1D, 0.15 * expectM1D);

  VI.ForceV(testPins, 0.0, MAX_VFORCE_RANGE);
  VI.ForceI(refPins, 0.0, IRANGE_40p96mA);
  VI.Gate(allPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(allPins);
}
#endif

#if 1
TEST(FIMI)
{
  std::cout << "Running FIMI ..." << std::endl;

  // smaller pin group is used for debugging
#if 0 
  PinML const testPins("Port0_Data");
  PinML const refPins("Port1_Data");
  PinML const allPins("Port0_Data + Port1_Data");
#endif
#if 1
  PinML const testPins("Port0_Data + Port2_Data");
  PinML const refPins ("Port1_Data + Port3_Data");
  PinML const allPins ("Port0_Data + Port1_Data + Port2_Data + Port3_Data");
#endif

  enum { numSites = 2 };
  double forces[numSites] = { 500e-6, 5e-3 };
  unsigned int samples[numSites] = { 10, 5 };
  double ranges[numSites] = { IRANGE_4p096mA, IRANGE_40p96mA };
  FloatM forceM;
  FloatM rangeM;
    
  unsigned int const numPins(refPins.GetNumPins());
  FloatM1D resolutionM1D(numPins);
  Sites SaveSites = ActiveSites;
  int j=0;
  for(SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1, ++j) {
    SITE site = s1.GetValue(); 
    forceM[site] = forces[j];
    rangeM[site] = ranges[j];
    for (int i = 0; i < numPins; ++i)
      resolutionM1D[site][i] = 0.15 * rangeM[site]; // 15% of the current range
    if (isDebug())
      cout << "Site=" << site << ", force = " << forceM[site]
        << ", forceRange =" << rangeM[site] << endl;
  }
    
  VI.InitializeMeasure(allPins);
  VI.SetMeasureSamples(allPins, 5);

  VI.SetMeasureVRange(testPins, MAX_VFORCE_RANGE);
  VI.SetMeasureIRange(refPins, rangeM);
  
  VI.SetClampsV(testPins, MAX_VCLAMP, MIN_VCLAMP);
  VI.SetClampsI(refPins, MAX_ICLAMP, MIN_ICLAMP);

  VI.ForceI(testPins, forceM, rangeM);
  VI.ForceV(refPins, 1e-6, MAX_VFORCE_RANGE);
    
  VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate(allPins, VI_GATE_ON);
    
  TIME.Wait(1e-3);

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  FloatM1D resultM1D;
  FloatM1D expectM1D(-1 * VI.GetForceI(testPins));
  VI.MeasureIAverage(refPins, resultM1D, expectM1D);

  if (isDebug()) {
    std::cout << "  testPins = " << testPins << std::endl;
    std::cout << "  refPins  = " << refPins << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "  expect[" << SITE_1 << "] = " << expectM1D[SITE_1][i]
        << ", meas[" << SITE_1 << "] = " <<  resultM1D[SITE_1][i] << std::endl;
      std::cout << "  expect[" << SITE_2 << "] = " << expectM1D[SITE_2][i]
        << ", meas[" << SITE_2 << "] = " <<  resultM1D[SITE_2][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.StartMeasure(
    refPins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    rangeM,
    10,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(refPins));

  VI.ReadMeasureAverage(refPins, resultM1D, expectM1D);
  CHECK_CLOSE(expectM1D, resultM1D, resolutionM1D);

  VI.ForceI(testPins, 0.0, IRANGE_40p96mA);
  VI.ForceV(refPins, 0.0, MAX_VFORCE_RANGE);
  VI.Gate(allPins, VI_GATE_OFF_LOZ);
  VI.Disconnect(allPins);
}
#endif

