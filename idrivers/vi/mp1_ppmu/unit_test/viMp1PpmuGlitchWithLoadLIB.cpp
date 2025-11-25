//-----------------------------------------------------------------------------
// viMp1PpmuLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the mp1_ppmu driver.
// Requires a tester with at least 1 multiwave board, in order to pass.
// The viMp1PpmuEUT.uno/viMp1PpmuHUT.uno or viDigmwPpmuEUT.uno/viDigmwPpmuHUT.uno
// file must be adjusted to match the multiwave board in the particular tester.
// 
// This is a 2 site program.
//
//   Pins                                 Unison Channels          Resistors
//   --------------------------------------------------------------------------------
//   pin1-2,pin7-8,pin31-32               0-3,12-15,60-63          50 Ohm to 0V
//   pin3,pin9,pin33                      4-5,16-17,64-65          500 Ohm to 0V
//   pin4,pin10,pin34                     6-7,18-19,66-67          5 KOhm to 0V
//   pin5,pin11,pin35                     8-9,20-21,68-69          50 KOhm to 0V
//   pin6,pin12,pin36                     10-11,22-23,70-71        500 KOhm to 0V
//   pin13-14,pin19-20,pin25-26,pin37-38  24-27,36-39,48-51,72-75  50 Ohm to 3.3V
//   pin15,pin21,pin27,pin39              28-29,40-41,52-53,76-77  500 Ohm to 3.3V
//   pin16,pin22,pin28,pin40              30-31,42-43,54-55,78-79  5 KOhm to 3.3V
//   pin17,pin23,pin29,pin41              32-33,44-45,56-57,80-81  50 KOhm to 3.3V
//   pin18,pin24,pin30,pin42              34-35,46-47,58-59,82-83  500 KOhm to 3.3V
//
//   PinGroups         Pins
//   ------------------------------------------------
//   pgSupplies        "SduP5V1"
//   pgAll             "pin1"
// 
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

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_VFIM_SOURCE = 0x0001, // dec = 1
    DBG_VFIM_SINK   = 0x0002, // dec = 2
    DBG_IFIM        = 0x0004, // dec = 4
    DBG_ALL         = DBG_VFIM_SOURCE | // dec = 7
                      DBG_VFIM_SINK   |
                      DBG_IFIM 
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  // TBD: loosen the limit since no calibration support yet
  const double percent(0.20); // 20% of expected value
  const double bigPercent(0.85); // 75% of expected value
  const int measSample(4);
}

// Test Glitch positive current on range changes with force 0V (no load)
TEST(GlitchPosCurrentOnRangeChangesVF)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "Begin VFIM Source Current" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin_500_Ohms("pin3");
  PinML const pin_5_KOhms("pin4");
  PinML const pin_50_KOhms("pin5");
  PinML const pin_500_KOhms("pin6");
  double const vfRange(3.5);
  FloatM1D utlVoidM1D(pin_500_KOhms.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double vForce(1.0);
  double resistor(500000.0); // 500 KOhms
  int numPins(pin_500_KOhms.GetNumPins());
  double expectedVal(isSim() ? 0.0 : vForce/resistor);
  double resolutionVal(fabs(expectedVal) * percent);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(supply));

  // force 0V, disconnect, VFIM range tests

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.Force(pin_500_KOhms, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
  CHECK_EQUAL(1.0, VI.GetForceV(pin_500_KOhms));
  CHECK_EQUAL(vfRange, VI.GetForceVRange(pin_500_KOhms));
  CHECK_EQUAL(MAX_ICLAMP, VI.GetClampImax(pin_500_KOhms));
  CHECK_EQUAL(-MAX_ICLAMP, VI.GetClampImin(pin_500_KOhms));

  //VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);
  //VI.Disconnect(pin_500_KOhms);
  VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin_500_KOhms));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pin_500_KOhms));

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500KOhms_init_to_4uA" << std::endl;
  //Breakpoint("VFIM_p2V_500KOhms_init_to_4uA");

  // SDUCBIT Trigger
  //SYS.EnableDUTPower(supply);
  //TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  //SYS.DisableDUTPower("SduP5V1");

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500KOhms_4uA_to_40uA" << std::endl;
  Breakpoint("VFIM_p2V_500KOhms_4uA_to_40uA");

  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);
  CHECK_EQUAL(measSample, VI.GetMeasureSamples(pin_500_KOhms));
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));

  //std::cout << "Init= " << SYS.ReadDUTPowerStatus(supply) << std::endl;
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();
  //CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(supply));
  //std::cout << "On= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  //VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);
  //VI.Disconnect(pin_500_KOhms);
 
  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  CHECK_EQUAL(SYS_POWER_OFF, SYS.ReadDUTPowerStatus(supply));
  //std::cout << "Off= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500KOhms_40uA_to_4uA" << std::endl;
  Breakpoint("VFIM_p2V_500KOhms_40uA_to_4uA");

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();
  //CHECK_EQUAL(SYS_POWER_ON, SYS.ReadDUTPowerStatus(supply));

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500KOhms_4uA_to_400uA" << std::endl;
  Breakpoint("VFIM_p2V_500KOhms_4uA_to_400uA");

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);
  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500KOhms_400uA_to_4uA" << std::endl;
  Breakpoint("VFIM_p2V_500KOhms_400uA_to_4uA");

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "Ending_p500KOhmsVF" << std::endl;
  Breakpoint("Ending_p500KOhmsVF");

  VI.Force(pin_500_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_500_KOhms);

  resistor = 50000.0; // 50 KOhms
  numPins = pin_50_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_50_KOhms, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
  VI.Connect(pin_50_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_50KOhms_init_to_40uA" << std::endl;
  //Breakpoint("VFIM_p2V_50KOhms_init_to_40uA");

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_50KOhms_40uA_to_400uA" << std::endl;
  Breakpoint("VFIM_p2V_50KOhms_40uA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_50KOhms_400uA_to_40uA" << std::endl;
  Breakpoint("VFIM_p2V_50KOhms_400uA_to_40uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_50KOhms_40uA_to_4mA" << std::endl;
  Breakpoint("VFIM_p2V_50KOhms_40uA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_50KOhms_4mA_to_40uA" << std::endl;
  Breakpoint("VFIM_p2V_50KOhms_4mA_to_40uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  
  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "Ending_p50KOhmsVF" << std::endl;
  Breakpoint("Ending_p50KOhmsVF");

  VI.Force(pin_50_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_50_KOhms);

  resistor = 5000.0; // 5 KOhms
  numPins = pin_5_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_5_KOhms, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);
  VI.Connect(pin_5_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_5KOhms_init_to_400uA" << std::endl;
  //Breakpoint("VFIM_p2V_5KOhms_init_to_400uA");
  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_5KOhms_400uA_to_4mA" << std::endl;
  Breakpoint("VFIM_p2V_5KOhms_400uA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);


  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_5KOhms_4mA_to_400uA" << std::endl;
  Breakpoint("VFIM_p2V_5KOhms_4mA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_5KOhms_400uA_to_40mA" << std::endl;
  Breakpoint("VFIM_p2V_5KOhms_400uA_to_40mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_5KOhms_40mA_to_400uA" << std::endl;
  Breakpoint("VFIM_p2V_5KOhms_40mA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "Ending_p5KOhmsVF" << std::endl;
  Breakpoint("Ending_p5KOhmsVF");

  VI.Force(pin_5_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_5_KOhms);

  resistor = 500.0; // 500 Ohms
  numPins = pin_500_Ohms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_500_Ohms, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
  VI.Connect(pin_500_Ohms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500Ohms_init_to_4mA" << std::endl;
  //Breakpoint("VFIM_p2V_500Ohms_init_to_4mA");
  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500Ohms_4mA_to_40mA" << std::endl;
  Breakpoint("VFIM_p2V_500Ohms_4mA_to_40mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "VFIM_p2V_500Ohms_40mA_to_4mA" << std::endl;
  Breakpoint("VFIM_p2V_500Ohms_40mA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SOURCE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  
  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "Ending_p500OhmsVF" << std::endl;
  Breakpoint("Ending_p500OhmsVF");

  VI.Force(pin_500_Ohms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_500_Ohms);

  if (getDebugBits() & DBG_VFIM_SOURCE)
    std::cout << "End VFIM Source Current" << std::endl << std::endl;

  Breakpoint("End-VFIM-Source-Current");
}

// Test Glitch positive current on range changes with force 0V (no load)
TEST(GlitchPosCurrentOnRangeChangesIF)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_IFIM)
    std::cout << "Begin IFIM" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin_500_Ohms("pin3");
  PinML const pin_5_KOhms("pin4");
  PinML const pin_50_KOhms("pin5");
  PinML const pin_500_KOhms("pin6");
  double const vfRange(3.5);
  FloatM1D utlVoidM1D(pin_500_KOhms.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double iForce(2e-6);
  //double resistor(500000.0); // 500 KOhms
  int numPins(pin_500_KOhms.GetNumPins());
  double expectedVal(isSim() ? 0.0 : iForce);
  double resolutionVal(fabs(expectedVal) * percent);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();

  // force 0V, disconnect, VFIM range tests

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.Force(pin_500_KOhms, VI_FORCE_I, iForce, 4e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2V_500KOhms_init_to_4uA" << std::endl;
  //Breakpoint("VFIM_p2V_500KOhms_init_to_4uA");

  // SDUCBIT Trigger
  //SYS.EnableDUTPower(supply);
  //TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  //SYS.DisableDUTPower("SduP5V1");

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2uA_500KOhms_4uA_to_40uA" <<  std::endl;
  Breakpoint("IFIM_p2uA_500KOhms_4uA_to_40uA");

  VI.Force(pin_500_KOhms, VI_FORCE_I, iForce, 40e-6, MAX_VCLAMP, MAX_VCLAMP);

  //std::cout << "Init= " << SYS.ReadDUTPowerStatus(supply) << std::endl;
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();
  //std::cout << "On= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  //VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);
  //VI.Disconnect(pin_500_KOhms);
 
  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  //std::cout << "Off= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2uA_500KOhms_40uA_to_4uA" << std::endl;
  Breakpoint("IFIM_p2uA_500KOhms_40uA_to_4uA");

  VI.Force(pin_500_KOhms, VI_FORCE_I, iForce, 4e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2uA_500KOhms_4uA_to_400uA" << std::endl;
  Breakpoint("IFIM_p2uA_500KOhms_4uA_to_400uA");

  VI.Force(pin_500_KOhms, VI_FORCE_I, iForce, 400e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    } 
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);


  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2uA_500KOhms_400uA_to_4uA" << std::endl;
  Breakpoint("IFIM_p2uA_500KOhms_400uA_to_4uA");

  VI.Force(pin_500_KOhms, VI_FORCE_I, iForce, 4e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "Ending_p500KOhmsIF" << std::endl;
  Breakpoint("Ending_p500KOhmsIF");

  //VI.Force(pin_500_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_500_KOhms, VI_FORCE_I, 0.0, 4e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Disconnect(pin_500_KOhms);

  iForce = 20e-6;
  //resistor = 50000.0; // 50 KOhms
  numPins = pin_50_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : iForce;
  resolutionVal = fabs(expectedVal) * percent;

  //VI.Force(pin_50_KOhms, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_50_KOhms, VI_FORCE_I, iForce, 40e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Connect(pin_50_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p20uA_50KOhms_init_to_40uA" << std::endl;
  //Breakpoint("IFIM_p20uA_50KOhms_init_to_40uA");

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p20uA_50KOhms_40uA_to_400uA" << std::endl;
  Breakpoint("IFIM_p20uA_50KOhms_40uA_to_400uA");

  VI.Force(pin_50_KOhms, VI_FORCE_I, iForce, 400e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p20uA_50KOhms_400uA_to_40uA" << std::endl;
  Breakpoint("IFIM_p20uA_50KOhms_400uA_to_40uA");

  VI.Force(pin_50_KOhms, VI_FORCE_I, iForce, 40e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p20uA_50KOhms_40uA_to_4mA" << std::endl;
  Breakpoint("IFIM_p20uA_50KOhms_40uA_to_4mA");

  VI.Force(pin_50_KOhms, VI_FORCE_I, iForce, 4e-3, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);


  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p20uA_50KOhms_4mA_to_40uA" << std::endl;
  Breakpoint("IFIM_p20uA_50KOhms_4mA_to_40uA");

  VI.Force(pin_50_KOhms, VI_FORCE_I, iForce, 40e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  
  if (getDebugBits() & DBG_IFIM)
    std::cout << "Ending_p50KOhmsIF" << std::endl;
  Breakpoint("Ending_p50KOhmsIF");

  //VI.Force(pin_50_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_50_KOhms, VI_FORCE_I, 0.0, 40e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Disconnect(pin_50_KOhms);

  iForce = 200e-6;
  //resistor = 5000.0; // 5 KOhms
  numPins = pin_5_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : iForce;
  resolutionVal = fabs(expectedVal) * percent;

  //VI.Force(pin_5_KOhms, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_5_KOhms, VI_FORCE_I, iForce, 400e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Connect(pin_5_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p200uA_5KOhms_init_to_400uA" << std::endl;
  //Breakpoint("IFIM_p200uA_5KOhms_init_to_400uA");

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p200uA_5KOhms_400uA_to_4mA" << std::endl;
  Breakpoint("IFIM_p200uA_5KOhms_400uA_to_4mA");

  VI.Force(pin_5_KOhms, VI_FORCE_I, iForce, 4e-3, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p200uA_5KOhms_4mA_to_400uA" << std::endl;
  Breakpoint("IFIM_p200uA_5KOhms_4mA_to_400uA");

  VI.Force(pin_5_KOhms, VI_FORCE_I, iForce, 400e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p200mA_5KOhms_400uA_to_40mA" << std::endl;
  Breakpoint("IFIM_p200mA_5KOhms_400uA_to_40mA");

  VI.Force(pin_5_KOhms, VI_FORCE_I, iForce, 40e-3, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p200mA_5KOhms_40mA_to_400uA" << std::endl;
  Breakpoint("IFIM_p200mA_5KOhms_40mA_to_400uA");

  VI.Force(pin_5_KOhms, VI_FORCE_I, iForce, 400e-6, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "Ending_p5KOhmsIF" << std::endl;
  Breakpoint("Ending_p5KOhmsIF");

  //VI.Force(pin_5_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_5_KOhms, VI_FORCE_I, 0.0, 400e-6, MAX_VCLAMP, MAX_VCLAMP);
  VI.Disconnect(pin_5_KOhms);

  iForce = 2e-3;
  //resistor = 500.0; // 500 Ohms
  numPins = pin_500_Ohms.GetNumPins();
  expectedVal = isSim() ? 0.0 : iForce;
  resolutionVal = fabs(expectedVal) * percent;

  //VI.Force(pin_500_Ohms, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_500_Ohms, VI_FORCE_I, iForce, 4e-3, MAX_VCLAMP, MAX_VCLAMP);
  VI.Connect(pin_500_Ohms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2mA_500Ohms_init_to_4mA" << std::endl;
  //Breakpoint("IFIM_p2mA_500Ohms_init_to_4mA");
  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2mA_500Ohms_4mA_to_40mA" << std::endl;
  Breakpoint("IFIM_p2mA_500Ohms_4mA_to_40mA");

  VI.Force(pin_500_Ohms, VI_FORCE_I, iForce, 40e-3, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "IFIM_p2mA_500Ohms_40mA_to_4mA" << std::endl;
  Breakpoint("IFIM_p2mA_500Ohms_40mA_to_4mA");

  VI.Force(pin_500_Ohms, VI_FORCE_I, iForce, 4e-3, MAX_VCLAMP, MAX_VCLAMP);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFIM) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  
  if (getDebugBits() & DBG_IFIM)
    std::cout << "Ending_p500OhmsIF" << std::endl;
  Breakpoint("Ending_p500OhmsIF");

  //VI.Force(pin_500_Ohms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Force(pin_500_Ohms, VI_FORCE_I, 0.0, 4e-3, MAX_VCLAMP, MAX_VCLAMP);
  VI.Disconnect(pin_500_Ohms);

  if (getDebugBits() & DBG_IFIM)
    std::cout << "End IFIM" << std::endl << std::endl;

  Breakpoint("End-IFIM");
}

#if 1
// Test Glitch neg current on range changes with force 0V (no load)
TEST(GlitchNegCurrentOnRangeChanges)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << std::endl << "Being VFIM Sink Current" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin_500_Ohms("pin3");
  PinML const pin_5_KOhms("pin4");
  PinML const pin_50_KOhms("pin5");
  PinML const pin_500_KOhms("pin6");
  double const vfRange(3.5);
  FloatM1D utlVoidM1D(pin_500_KOhms.GetNumPins());
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double vForce(-1.0);
  double resistor(500000.0); // 500 KOhms
  int numPins(pin_500_KOhms.GetNumPins());
  double expectedVal(isSim() ? 0.0 : vForce/resistor);
  double resolutionVal(fabs(expectedVal) * percent);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();

  // force 0V, disconnect, VFIM range tests

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.Force(pin_500_KOhms, VI_FORCE_V, -1.0, vfRange, MAX_ICLAMP);
  VI.Connect(pin_500_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500KOhms_init_to_4uA" << std::endl;
  //Breakpoint("VFIM_n2V_500KOhms_init_to_4uA");
 
  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500KOhms_4uA_to_40uA" << std::endl;
  Breakpoint("VFIM_n2V_500KOhms_4uA_to_40uA");

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pin_500_KOhms));
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);


  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500KOhms_40uA_to_4uA" << std::endl;
  Breakpoint("VFIM_n2V_500KOhms_40uA_to_4uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500KOhms_4uA_to_400uA" << std::endl;
  Breakpoint("VFIM_n2V_500KOhms_4uA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500KOhms_400uA_to_4uA" << std::endl;
  Breakpoint("VFIM_n2V_500KOhms_400uA_to_4uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_KOhms));
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin_500_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "Ending_n500KOhms" << std::endl;
  Breakpoint("Ending_n500KOhms");

  VI.Force(pin_500_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_500_KOhms);

  resistor = 50000.0; // 50 KOhms
  numPins = pin_50_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_50_KOhms, VI_FORCE_V, -1.0, vfRange, MAX_ICLAMP);
  VI.Connect(pin_50_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_50KOhms_init_to_40uA" << std::endl;
  //Breakpoint("VFIM_n2V_50KOhms_init_to_40uA");
  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_50KOhms_40uA_to_400uA" << std::endl;
  Breakpoint("VFIM_n2V_50KOhms_40uA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_50KOhms_400uA_to_40uA" << std::endl;
  Breakpoint("VFIM_n2V_50KOhms_400uA_to_40uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_50KOhms_40uA_to_4mA" << std::endl;
  Breakpoint("VFIM_n2V_50KOhms_40uA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_50KOhms_4mA_to_40uA" << std::endl;
  Breakpoint("VFIM_n2V_50KOhms_4mA_to_40uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_50_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_50_KOhms));
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin_50_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_50_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_50_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "Ending_n50KOhms" << std::endl;
  Breakpoint("Ending_n50KOhms");

  VI.Force(pin_50_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_50_KOhms);

  resistor = 5000.0; // 5 KOhms
  numPins = pin_5_KOhms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_5_KOhms, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
  VI.Connect(pin_5_KOhms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_5KOhms_init_to_400uA" << std::endl;
  //Breakpoint("VFIM_n2V_5KOhms_init_to_400uA");
  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_5KOhms_400uA_to_4mA" << std::endl;
  Breakpoint("VFIM_n2V_5KOhms_400uA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_5KOhms_4mA_to_400uA" << std::endl;
  Breakpoint("VFIM_n2V_5KOhms_4mA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_5KOhms_400uA_to_40mA" << std::endl;
  Breakpoint("VFIM_n2V_5KOhms_400uA_to_40mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_5KOhms_40mA_to_400uA" << std::endl;
  Breakpoint("VFIM_n2V_5KOhms_40mA_to_400uA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_5_KOhms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    400e-6,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_5_KOhms));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin_5_KOhms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_5_KOhms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_5_KOhms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "Ending_n5KOhms" << std::endl;
  Breakpoint("Ending_n5KOhms");

  VI.Force(pin_5_KOhms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_5_KOhms);

  resistor = 500.0; // 500 Ohms
  numPins = pin_500_Ohms.GetNumPins();
  expectedVal = isSim() ? 0.0 : vForce/resistor;
  resolutionVal = fabs(expectedVal) * percent;

  VI.Force(pin_500_Ohms, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP);
  VI.Connect(pin_500_Ohms, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500Ohms_init_to_4mA" << std::endl;
  //Breakpoint("VFIM_n2V_500Ohms_init_to_4mA");
  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500Ohms_4mA_to_40mA" << std::endl;
  Breakpoint("VFIM_n2V_500Ohms_4mA_to_40mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    40e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * bigPercent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "VFIM_n2V_500Ohms_40mA_to_4mA" << std::endl;
  Breakpoint("VFIM_n2V_500Ohms_40mA_to_4mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.StartMeasure(
    pin_500_Ohms,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    4e-3,
    measSample,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pin_500_Ohms));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin_500_Ohms), 1e-10);

  // read measure
  VI.ReadMeasureCount(pin_500_Ohms, ResultsUnsigned, utlVoidM1D);
  CHECK_EQUAL(1, ResultsUnsigned);
  VI.ReadMeasureAverage(pin_500_Ohms, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VFIM_SINK) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "Ending_n500Ohms" << std::endl;
  Breakpoint("Ending_n500Ohms");

  VI.Force(pin_500_Ohms, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin_500_Ohms);

  if (getDebugBits() & DBG_VFIM_SINK)
    std::cout << "End VFIM Sink Current" << std::endl << std::endl;

  Breakpoint("End-VFIM-Sink-Current");
}
#endif
