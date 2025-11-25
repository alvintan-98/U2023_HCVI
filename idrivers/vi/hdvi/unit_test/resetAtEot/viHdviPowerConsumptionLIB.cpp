//-----------------------------------------------------------------------------
// viHdviLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the hdvi driver.
// Requires a tester with at least 1 hdvi board, in order to pass.
// The viHdviEUT.uno/viHdviHUT.una file must be adjusted to match the hdvi board in the
// particular tester.
// 
// This is a 2 site program.
// 
//   Pins        Unison Channels  Gang
//   ----------------------------------
//   pin1        1, 9             8
//   pin2        17, 25           8
//   pin3        33, 41           8
//   pin4        49, 51           2
//   pin5        53, 55           2
//   pin6        57, 59           2
//
//   PinGroups   Pins
//   ----------------------------------
//   pgGangBy8   pin1, pin2, pin3
//   pgGangBy2   pin4, pin5, pin6
//
//-----------------------------------------------------------------------------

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

  bool isDebug() {
    static bool debug = !!::getenv("POWER_CONSUMPTION_DEBUG");
    return debug;
  }

}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100))); // Osprey
}

TEST(PowerConsumption_SPR169106)
{
  // run both on simulator and tester

  PinML const pgGangBy8("pgGangBy8");
  enum { rangeSize = 9 };
  double currentRanges[rangeSize] = {
    15e-6, 1e-3, 32e-3,
    15e-6, 1e-3, 32e-3,
    15e-6, 1e-3, 32e-3};

  for (int idx(0); idx < rangeSize; ++idx) {
    const double irange(currentRanges[idx]);

    VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);
    VI.Disconnect(pgGangBy8);

    VI.SetMeasureIRange(pgGangBy8, irange);
    VI.Connect(pgGangBy8, VI_TO_DUT, VI_MODE_REMOTE);

    VI.Gate(pgGangBy8, VI_GATE_ON);

    VI.ForceV(pgGangBy8, 0.0, 3.6);
  }
}

TEST(PowerConsumption)
{
  // run both on simulator and tester

  PinML const pgGangBy8("pgGangBy8");
  PinML const pgGangBy2("pgGangBy2");
  unsigned int const gangMultiplier(8);
  double const measRange(2.0);
  double const numSamples(10);
  double const measPeriod(5e-6);
  double const iClampMax(2.0);
  double const iClampMin(-iClampMax);
  double const vMax(5.0);
  double const vMin(-vMax);
  double const vIn(4.0);
  double const iSink(2.0);

  FloatM1D utlVoidM1D(pgGangBy8.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  FloatM2D utlVoidM2D(pgGangBy8.GetNumPins());
  utlVoidM2D = UTL_VOID; 
  FloatM1D Results;
  FloatM MResults;
  UnsignedM1D UnsignedResults;

  VI.SetTimeout(0.002); // 2 msec
  VI.Initialize(pgGangBy8);
  VI.SetMeasureFilter(pgGangBy8, VI_FILTER_BYPASS, 25e3);
  VI.SetMeasureIRange(pgGangBy8, measRange);    
  VI.SetMeasureSamples(pgGangBy8, numSamples);
  VI.SetMeasureDelay(pgGangBy8, measPeriod);
   
  if (isDebug())
    std::cout << "Gang-by-8: disconnect" << std::endl;
  VI.Disconnect(pgGangBy8);
  if (isDebug())
    std::cout << "Gang-by-2: disconnect" << std::endl;
  VI.Disconnect(pgGangBy2);
  VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);
  VI.Gate(pgGangBy2, VI_GATE_OFF_LOZ);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V with iclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_V, 0.0, vMax,      measRange, iClampMax, iClampMin,  UTL_VOID);
  if (isDebug())
    std::cout << "Gang-by-8: force 0 A with vclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_I, 0.0, iClampMax, vIn,       vMax,      vMin,       UTL_VOID);

  VI.Gate(pgGangBy8, VI_GATE_ON);
  if (isDebug())
    std::cout << "Gang-by-8: connect" << std::endl;
  VI.Connect(pgGangBy8, VI_TO_DUT, VI_MODE_REMOTE);

  TIME.Wait(1e-3);

  if (isDebug())
    std::cout << "Gang-by-8: force 2 A with vclamps" << std::endl; 
  VI.Force(pgGangBy8, VI_FORCE_I, iSink, iClampMax, vIn, vMax, vMin, UTL_VOID);            
  TIME.Wait(1e-3);
  VI.MeasureIAverage(pgGangBy8, Results, utlVoidM1D);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 A" << std::endl;
  VI.ForceI(pgGangBy8, 0.0, measRange);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V with iclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_V, 0.0, vMax, measRange, iClampMax, iClampMin, UTL_VOID);

  if (isDebug())
    std::cout << "Gang-by-8: force 2 A with vclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_I, iSink, iClampMax, vIn, vMax, vMin, UTL_VOID);            

  if (isDebug())
    std::cout << "Gang-by-8: force 0 A" << std::endl;
  VI.ForceI(pgGangBy8, 0.0, measRange);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V with iclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_V, 0.0, vMax, measRange, iClampMax, iClampMin, UTL_VOID);
 
  TIME.Wait(2e-3);       
  
  if (isDebug())
    std::cout << "Gang-by-8: disconnect" << std::endl;
  VI.Disconnect(pgGangBy8);    
  VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);

  VI.Gate(pgGangBy8, VI_GATE_ON);
  if (isDebug())
    std::cout << "Gang-by-8: connect" << std::endl;
  VI.Connect(pgGangBy8, VI_TO_DUT, VI_MODE_REMOTE);
  TIME.Wait(1e-3);

  if (isDebug())
    std::cout << "Gang-by-8: force 2 A with vclamps" << std::endl; 
  VI.Force(pgGangBy8, VI_FORCE_I, iSink, iClampMax, vIn, vMax, vMin, UTL_VOID);            

  TIME.Wait(1e-3);
  VI.MeasureIAverage(pgGangBy8, Results, utlVoidM1D);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 A" << std::endl;
  VI.ForceI(pgGangBy8, 0.0, measRange);

  if (isDebug())
    std::cout << "Gang-by-8: disconnect" << std::endl;
  VI.Disconnect(pgGangBy8);
  if (isDebug())
    std::cout << "Gang-by-2: disconnect" << std::endl;
  VI.Disconnect(pgGangBy2);
  VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);
  VI.Gate(pgGangBy2, VI_GATE_OFF_LOZ);

  VI.Gate(pgGangBy8, VI_GATE_ON);
  VI.Gate(pgGangBy2, VI_GATE_ON);
  if (isDebug())
    std::cout << "Gang-by-8: connect" << std::endl;
  VI.Connect(pgGangBy8, VI_TO_DUT, VI_MODE_REMOTE);
  if (isDebug())
    std::cout << "Gang-by-2: connect" << std::endl;
  VI.Connect(pgGangBy2, VI_TO_DUT, VI_MODE_REMOTE);
  TIME.Wait(1e-3);

  if (isDebug())
    std::cout << "Gang-by-8: force 2 A with vclamps" << std::endl; 
  VI.Force(pgGangBy8, VI_FORCE_I, iSink, iClampMax, vIn, vMax, vMin, UTL_VOID);

  if (isDebug())
    std::cout << "Gang-by-2: connect" << std::endl;
  VI.Connect(pgGangBy2, VI_TO_DUT, VI_MODE_REMOTE);

  if (isDebug())
    std::cout << "Gang-by-2: force 0.5 A with vclamps" << std::endl;
  
  std::cout << "Expected exception output on the following 2 lines." << std::endl;
  VI.Force(pgGangBy2, VI_FORCE_I, iSink/4, iClampMax/4, vIn/4, vMax/4, vMin/4, UTL_VOID);
  
  TIME.Wait(1e-3);
  VI.MeasureIAverage(pgGangBy8, Results, utlVoidM1D);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 A" << std::endl;
  VI.ForceI(pgGangBy8, 0.0, measRange);

  if (isDebug())
    std::cout << "Gang-by-8: disconnect" << std::endl;
  VI.Disconnect(pgGangBy8);
  if (isDebug())
    std::cout << "Gang-by-2: disconnect" << std::endl;
  VI.Disconnect(pgGangBy2);
  VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);
  VI.Gate(pgGangBy2, VI_GATE_OFF_LOZ);

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V" << std::endl;
  VI.ForceV(pgGangBy8, 0.0, vMax);
    
  TIME.Wait(10e-3); 

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V with clamps (100 uA)" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_V, 0.0, vMax, 100e-6, 100e-6, -1e-3, UTL_VOID);   

  if (isDebug())
    std::cout << "Gang-by-8: force 0 V with iclamps" << std::endl;
  VI.Force(pgGangBy8, VI_FORCE_V, 0.0, vMax,      measRange, iClampMax, iClampMin,  UTL_VOID);  
  
  VI.Gate(pgGangBy8, VI_GATE_OFF_LOZ);  
  if (isDebug())
    std::cout << "Gang-by-8: disconnect" << std::endl;
  VI.Disconnect(pgGangBy8);
}
