/*************************************************************************\
* (c) Copyright 2004-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "TestExecApi.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "dev/DcvApiDiagSupport.h"
#include "FreqCntr.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace LTXC;

CCV_STATE g_ccvStatus = CCV_PASSED;


DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

{ "Oscillator Frequency Test",                         1000000, 1100000 },
{ "Oscillator Max Voltage Test",                       1100000, 1200000 },
{ "Oscillator Min Voltage Test",                       1200000, 1300000 },
{ "Clock Vrf",                                         1300000, 1400000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	setDcvDlogPntrs(localRegistry);
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int /*slot*/, VERIFY_TYPE /*type*/) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

// The Voltage and Frequency tests are in the same function,
// because the Meter locks up if/when the signal is dead.
//
extern "C" TESTAPP_API CCV_STATE CxOscTest() 
{
   bool useClockVrfForFreqTest(false);
   DCVAPI::DiagSupportAPI::GetTaskParameter("UseClockVrfForFreqTest", useClockVrfForFreqTest, false);

   g_ccvStatus = CCV_PASSED;
 
   tester->DLogTestTitle("Oscillator Min Voltage Test");

   FreqCntr FrequencyCounter;
   bool testPassed = FrequencyCounter.Init();
   if (!testPassed)
   {
	   tester->DLogFailMessage(TR_NO_INT, TR_NO_INT, 100, "Frequency meter 53132A/53220A is not found, task abort.", "");
	   g_ccvStatus = CCV_FAILED;
	   return g_ccvStatus;
   }

   testPassed &= FrequencyCounter.Min_Voltage_Meas();

   tester->DLogTestTitle("Oscillator Max Voltage Test");
   testPassed &= FrequencyCounter.Max_Voltage_Meas();

   if ( !testPassed) {
	   // The signal is dead (= Voltage tests fail).
	   // Return early, without doing a frequency measurement,
	   // to prevent locking up the meter.
	   g_ccvStatus = CCV_FAILED;
	   return g_ccvStatus;
   }

   if (useClockVrfForFreqTest)
      tester->DLogTestTitle("Clock Vrf");
   else
      tester->DLogTestTitle("Oscillator Frequency Test");
   testPassed &= FrequencyCounter.Freq_Meas();

   g_ccvStatus = testPassed ? CCV_PASSED : CCV_FAILED;
   return g_ccvStatus;
}

