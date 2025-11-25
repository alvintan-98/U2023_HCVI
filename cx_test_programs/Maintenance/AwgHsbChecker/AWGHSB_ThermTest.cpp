
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "AwgHsbChecker.h"
#include "UilbDutSiteChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE AWGHSB_ThermTest() 
{   
  double temperature;
  bool testPassed = true;

  if (g_initialized == 0)
    return CCV_NOT_RUN;

  tester->DLogTestTitle("awghsb: Temperature Test.");

  temperature = awghsb -> ReadTemperature(g_slot);
  testPassed &= tester -> DLog(AWGHSBCK_AUTONUM, "Temperature Test", temperature,
                                10.0, 50.0, U_deg_C, "", g_slot, 0);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
