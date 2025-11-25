// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
// --------------------------------------------------------------------------------------------------------------------
// Background and Objective:  The HSB board contains a thermal sensor that can be used to correlate measurements to board temperature.  
// This test is to ensure that the on-board temperature sensor is functional and returns a value that is within test limits of 10o C 
// and 50o C.
// 
// Implementation detail: The test checks the on-board temperature sensor and ensures that the reading is within limits set.  
// This test will be used only for this checker and will not be expected to be called by the user, so it will not be supported by an API.
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE DIGHSB_ThermTest() 
{   // Check the temperature sensor functionality.
  double  temperature,
          min_temp_value = 10.0, 
          max_temp_value = 50.0;

  UINT    slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  const char* ThermTestName = "DIGHSB Temperature Test";

  tester->DLogTestTitle(ThermTestName);

  // Reads the temperature from the SBA board:
  temperature = dighsb->ReadTemperature(slot);

  BOOL testPassed = tester->DLog(DIGHSBCK_AUTONUM, "DIGHSB Temperature Reading", temperature, min_temp_value, max_temp_value, U_deg_C, NULL, slot, 0);
  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}
