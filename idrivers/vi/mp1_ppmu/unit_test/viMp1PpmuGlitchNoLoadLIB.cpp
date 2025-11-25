//-----------------------------------------------------------------------------
// viMp1PpmuLIBGlitchNoLoad.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the awgmw driver.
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

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_VF_CONNECT       = 0x0001, // dec = 1
    DBG_IF_CONNECT       = 0x0002, // dec = 2
    DBG_VF_IRANGE_CHANGE = 0x0004, // dec = 4
    DBG_IF_IRANGE_CHANGE = 0x0008, // dec = 8
    DBG_ALL              = DBG_VF_CONNECT       | // dec = 15
                           DBG_IF_CONNECT       |
                           DBG_VF_IRANGE_CHANGE |
                           DBG_IF_IRANGE_CHANGE 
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
  const double percent(0.40); // 10% of expected value

  const int measSample(4);
}

// Test Glitch on Connect/Disconnect with force 0V and 1V (no load)
TEST(GlitchOnConnectDisconnectVF)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "Begin GlitchOnConnectDisconnectVF" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin("pin1");
  double const vfRange(3.5);
  int numPins(pin.GetNumPins());
  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double expectedVal(0.0);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();
  //std::cout << "Init= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  // disconnect and force tests

  VI.Disconnect(pin);
  VI.Force(pin, VI_FORCE_V, 0.01, vfRange, MAX_ICLAMP);
 
  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "disconnect_init_to_0V" << std::endl;
  Breakpoint("disconnect_init_to_0V");

  VI.StartMeasure(
    pin,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    3.5,
    measSample,
    10e-6);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();
  //std::cout << "On= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  VI.Force(pin, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.5;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  //TIME.WaitForAllDelays();
  //std::cout << "Off= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "0V_to_disconnect" << std::endl;
  Breakpoint("0V_to_disconnect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Disconnect(pin);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.75;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "disconnect_to_1V" << std::endl;
  Breakpoint("disconnect_to_1V");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.5;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "1V_to_disconnect" << std::endl;
  Breakpoint("1V_to_disconnect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Disconnect(pin);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 1.5;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  //CHECK_CLOSE(expectedVal, Results, 0.1);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  // connect and force tests

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "connect_to_0V" << std::endl;
  Breakpoint("connect_to_0V");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 0.1);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "0V_to_connect" << std::endl;
  Breakpoint("0V_to_connect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 0.1);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "connect_to_1V" << std::endl;
  Breakpoint("connect_to_1V");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_V, 1.0, vfRange, MAX_ICLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 1.0;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "1V_to_connect" << std::endl;
  Breakpoint("1V_to_connect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 1.0;
  if (getDebugBits() & DBG_VF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);


  VI.Force(pin, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_VF_CONNECT)
    std::cout << "End GlitchOnConnectDisconnectVF" << std::endl << std::endl;
  Breakpoint("EndingOnConnectDisconnectVF");
}

// Test Glitch on Connect/Disconnect with force 0V and 1V (no load)
TEST(GlitchOnConnectDisconnectIF)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "Begin GlitchOnConnectDisconnectIF" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin("pin1");
  double const ifRange(40e-3);
  int numPins(pin.GetNumPins());
  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double expectedVal(0.0);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();
  //std::cout << "Init= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  // disconnect and force tests

  VI.Disconnect(pin);
  VI.Force(pin, VI_FORCE_I, 1e-6, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);
 
  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "disconnect_to_0A" << std::endl;
  Breakpoint("disconnect_to_0A");

  VI.StartMeasure(
    pin,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    3.5,
    measSample,
    10e-6);

  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();
  //std::cout << "On= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  VI.Force(pin, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.5;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);
  //TIME.WaitForAllDelays();
  //std::cout << "Off= " << SYS.ReadDUTPowerStatus(supply) << std::endl;

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "0mA_to_disconnect" << std::endl;
  Breakpoint("0mA_to_disconnect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Disconnect(pin);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -0.4;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  //CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "disconnect_to_1mA" << std::endl;
  Breakpoint("disconnect_to_1mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_I, 1e-3, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.5;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "1mA_to_disconnect" << std::endl;
  Breakpoint("1mA_to_disconnect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Disconnect(pin);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.5;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  // connect and force tests

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "connect_to_0mA" << std::endl;
  Breakpoint("connect_to_0mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "0mA_to_connect" << std::endl;
  Breakpoint("0mA_to_connect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "connect_to_1mA" << std::endl;
  Breakpoint("connect_to_1mA");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Force(pin, VI_FORCE_I, 1e-3, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.65;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "1mA_to_connect" << std::endl;
  Breakpoint("1mA_to_connect");
  // SDUCBIT Trigger
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 3.65;
  if (getDebugBits() & DBG_IF_CONNECT) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  VI.Force(pin, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);
  VI.Disconnect(pin);

  if (getDebugBits() & DBG_IF_CONNECT)
    std::cout << "End GlitchOnConnectDisconnectIF" << std::endl << std::endl;
  Breakpoint("EndingOnConnectDisconnectIF");
}

// Test Glitch on range changes with force 0V (no load)
TEST(GlitchOnRangeChangesVF)
{
  // run both on simulator and tester
 
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "Begin GlitchOnRangeChangesVF" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin("pin1");
  double const vfRange(3.5);
  int numPins(pin.GetNumPins());
  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double expectedVal(0.0);
  double resolutionVal(0.01);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();

  // force 0V, disconnect, VFIM range tests

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.Force(pin, VI_FORCE_V, 0.0, vfRange, MAX_ICLAMP);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.StartMeasure(
    pin,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    3.5,
    measSample,
    10e-6);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "disconnect_to_VFIM_0V_4uA" << std::endl;
  Breakpoint("disconnect_to_VFIM_0V_4uA");

  VI.SetMeasureIRange(pin, 4e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4uA_to_40uA" << std::endl;
  Breakpoint("VFIM_0V_4uA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40uA_to_4uA" << std::endl;
  Breakpoint("VFIM_0V_40uA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4uA_to_400uA" << std::endl;
  Breakpoint("VFIM_0V_4uA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 400e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_400uA_to_4uA" << std::endl;
  Breakpoint("VFIM_0V_400uA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4uA_to_4mA" << std::endl;
  Breakpoint("VFIM_0V_4uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4mA_to_4uA" << std::endl;
  Breakpoint("VFIM_0V_4mA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4uA_to_40mA" << std::endl;
  Breakpoint("VFIM_0V_4uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40mA_to_4uA" << std::endl;
  Breakpoint("VFIM_0V_40mA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4uA_to_40uA_reset" << std::endl;
  //Breakpoint("VFIM_0V_4uA_to_40uA_reset");

  VI.SetMeasureIRange(pin, 40e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40uA_to_400uA" << std::endl;
  Breakpoint("VFIM_0V_40uA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 400e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_400uA_to_40uA" << std::endl;
  Breakpoint("VFIM_0V_400uA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40uA_to_4mA" << std::endl;
  Breakpoint("VFIM_0V_40uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4mA_to_40uA" << std::endl;
  Breakpoint("VFIM_0V_4mA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40uA_to_40mA" << std::endl;
  Breakpoint("VFIM_0V_40uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40mA_to_40uA" << std::endl;
  Breakpoint("VFIM_0V_40mA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40uA_to_400uA_reset" << std::endl;
  //Breakpoint("VFIM_0V_40uA_to_400uA_reset");
 
  VI.SetMeasureIRange(pin, 400e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_400uA_to_4mA" << std::endl;
  Breakpoint("VFIM_0V_400uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4mA_to_400uA" << std::endl;
  Breakpoint("VFIM_0V_4mA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 400e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_400uA_to_40mA" << std::endl;
  Breakpoint("VFIM_0V_400uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40mA_to_400uA" << std::endl;
  Breakpoint("VFIM_0V_40mA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 400e-6);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_400uA_to_4mA_reset" << std::endl;
  //Breakpoint("VFIM_0V_400uA_to_4mA_reset");

  VI.SetMeasureIRange(pin, 4e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_4mA_to_40mA" << std::endl;
  Breakpoint("VFIM_0V_4mA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 40e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "VFIM_0V_40mA_to_4mA" << std::endl;
  Breakpoint("VFIM_0V_40mA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.SetMeasureIRange(pin, 4e-3);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  if (getDebugBits() & DBG_VF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_VF_IRANGE_CHANGE)
    std::cout << "End GlitchOnRangeChangesVF" << std::endl << std::endl;

  Breakpoint("EndingOnRangeChangesVF");
}

// Test Glitch on range changes with force 0V (no load)
TEST(GlitchOnRangeChangesIF)
{
  // run both on simulator and tester

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "Begin GlitchOnRangeChangesIF" << std::endl;

  PinML supply("pgSupplies");
  PinML const pin("pin1");
  int numPins(pin.GetNumPins());
  FloatM1D utlVoidM1D(numPins);
  utlVoidM1D = UTL_VOID;
  FloatM1D Results;
  UnsignedM1D ResultsUnsigned;
  double expectedVal(0.0);

  SYS.DisableDUTPower(supply);
  TIME.WaitForAllDelays();

  // force 0V, disconnect, IFIM range tests

  VI.SetMeasureMethod(MEASURE_PARALLEL);
  VI.Force(pin, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MAX_VCLAMP);
  VI.Connect(pin, VI_TO_DUT, VI_MODE_LOCAL);

  VI.StartMeasure(
    pin,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    3.5,
    measSample,
    10e-6);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "disconnect_to_IFIM_0A_4uA" << std::endl;
  //Breakpoint("disconnect_to_IFIM_0A_4uA");

  VI.ForceI(pin, 0.0, 4e-6); // also change imrange
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, 0.5);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4uA_to_40uA" << std::endl;
  Breakpoint("IFIM_0A_4uA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-6); // also change imrange
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40uA_to_4uA" << std::endl;
  Breakpoint("IFIM_0A_40uA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-6); // also change imrange
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4uA_to_400uA" << std::endl;
  Breakpoint("IFIM_0A_4uA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 400e-6); // also change imrange
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 0.8);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_400uA_to_4uA" << std::endl;
  Breakpoint("IFIM_0A_400uA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-6); // also change imrange
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4uA_to_4mA" << std::endl;
  Breakpoint("IFIM_0A_4uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-3); // also change imrange
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4mA_to_4uA" << std::endl;
  Breakpoint("IFIM_0A_4mA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-6); // also change imrange
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, 0.5);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4uA_to_40mA" << std::endl;
  Breakpoint("IFIM_0A_4uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-3); // also change imrange
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40mA_to_4uA" << std::endl;
  Breakpoint("IFIM_0A_40mA_to_4uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-6); // also change imrange
  CHECK_CLOSE(IRANGE_4p096uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 0.5);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4uA_to_40uA_reset" << std::endl;
  //Breakpoint("IFIM_0A_4uA_to_40uA_reset");

  VI.ForceI(pin, 0.0, 40e-6); // also change imrange
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 0.8);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40uA_to_400uA" << std::endl;
  Breakpoint("IFIM_0A_40uA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 400e-6); // also change imrange
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  //CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_400uA_to_40uA" << std::endl;
  Breakpoint("IFIM_0A_400uA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-6); // also change imrange
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40uA_to_4mA" << std::endl;
  Breakpoint("IFIM_0A_40uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-3); // also change imrange
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4mA_to_40uA" << std::endl;
  Breakpoint("IFIM_0A_4mA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-6); // also change imrange
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -0.93;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  //CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40uA_to_40mA" << std::endl;
  Breakpoint("IFIM_0A_40uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-3); // also change imrange
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40mA_to_40uA" << std::endl;
  Breakpoint("IFIM_0A_40mA_to_40uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-6); // also change imrange
  CHECK_CLOSE(IRANGE_40p96uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 1.0);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40uA_to_400uA_reset" << std::endl;
  //Breakpoint("IFIM_0A_40uA_to_400uA_reset");

  VI.ForceI(pin, 0.0, 400e-6); // also change imrange
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = 0.0;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  } 
  CHECK_CLOSE(expectedVal, Results, 1.0);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_400uA_to_4mA" << std::endl;
  Breakpoint("IFIM_0A_400uA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-3); // also change imrange
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4mA_to_400uA" << std::endl;
  Breakpoint("IFIM_0A_4mA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 400e-6); // also change imrange
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  //CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_400uA_to_40mA" << std::endl;
  Breakpoint("IFIM_0A_400uA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-3); // also change imrange
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40mA_to_400uA" << std::endl;
  Breakpoint("IFIM_0A_40mA_to_400uA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 400e-6); // also change imrange
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  //CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  TIME.Wait(0.010);
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_400uA_to_4mA_reset" << std::endl;
  //Breakpoint("IFIM_0A_400uA_to_4mA_reset");

  VI.ForceI(pin, 0.0, 4e-3); // also change imrange
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_4mA_to_40mA" << std::endl;
  Breakpoint("IFIM_0A_4mA_to_40mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 40e-3); // also change imrange
  CHECK_CLOSE(IRANGE_40p96mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "IFIM_0A_40mA_to_4mA" << std::endl;
  Breakpoint("IFIM_0A_40mA_to_4mA");
  SYS.EnableDUTPower(supply);
  TIME.WaitForAllDelays();

  VI.ForceI(pin, 0.0, 4e-3); // also change imrange
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pin), 1e-10);

  VI.MeasureVAverage(pin, Results, utlVoidM1D);
  expectedVal = -1.5;
  if (getDebugBits() & DBG_IF_IRANGE_CHANGE) {
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal << ", meas = " <<  Results[SITE_1][i] << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, fabs(expectedVal) * percent);

  // Disable DUT power
  SYS.DisableDUTPower(supply);

  if (getDebugBits() & DBG_IF_IRANGE_CHANGE)
    std::cout << "End GlitchOnRangeChangesIF" << std::endl << std::endl;
  Breakpoint("EndingOnRangeChangesIF");
}

