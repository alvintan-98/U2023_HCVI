//---------------------------------------------------------------------------------------------------------------------
// AwgHrChecker.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2003-09-18 jvf   SPR 70935 - porting from Cadence
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "StdAfx.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



//---------------------------------------------------------------------------------------------------------------------
// GLOBAL
//---------------------------------------------------------------------------------------------------------------------
static CCV_STATE      g_ccvStatus              = CCV_ABORTED;
static int            g_slot                   = -1;
unsigned int        *abortFlag                = NULL;

bool                  g_passFlag    = false;
static bool           g_initialized = false;

UINT PMU_CHAN1 = VI_CHAN1;

//---------------------------------------------------------------------------------------------------------------------
// CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// InitializeSystem
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}


//---------------------------------------------------------------------------------------------------------------------
// InitializeTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API void InitializeTest() 
{
	setDcvDlogPntrs(localRegistry);
	tester->DLogSetChansPerSlot(2+1);
#ifndef   WIN32
	DcvLoadboardInterface::Initialize();
#else  /* WIN32 */
	// Visual ATE already initialized the loadboard.
#endif /* WIN32 */
}

//---------------------------------------------------------------------------------------------------------------------
// SetupCheckCalVerify
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
    g_slot = slot;
}

//---------------------------------------------------------------------------------------------------------------------
// CheckCalVerify
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{
  return CCV_NOT_RUN;
}


//---------------------------------------------------------------------------------------------------------------------
// RunTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE RunTest() 
{
	if (g_slot != -1)
		return CheckCalVerify(g_slot, CCV_CHECKER);
	return CCV_NOT_RUN;
}


//---------------------------------------------------------------------------------------------------------------------
// EndTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	return g_ccvStatus;
}


//---------------------------------------------------------------------------------------------------------------------
// UnLoadTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API void UnLoadTest() 
{
  delete tester;
}

//---------------------------------------------------------------------------------------------------------------------
// GetSlotNumber local scope
//---------------------------------------------------------------------------------------------------------------------
static int GetSlotNumber (void)
{   // logic required to determine wheather slot number has been set by system or mode variable.
    if (g_slot != -1)
        return g_slot;
    char message[128];
    int slot = tester->GetGParmInt("Slot");
	if (awghr->IsThis(slot))
        return slot;
    sprintf (message, "Slot %d is not an AWGHR board.", slot);
    TraceMessage(message);
    return -1;
}

//---------------------------------------------------------------------------------------------------------------------
// InitializeChecker() Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE InitializeChecker()
{
	int slot = GetSlotNumber();

	g_passFlag    = true;           // SPR 126896
	g_initialized = AwgHrCk(slot);
	g_ccvStatus = CCV_ABORTED;
	return g_initialized ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// FpgaRevisionTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE FpgaRevisionTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrFpgaRevisionTest(slot); 
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// TemperatureTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE TemperatureTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrTemperatureTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// PllTest() Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE PllTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrPllTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// RegistersTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE RegistersTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrRegistersTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// DataBusTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE DataBusTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrDataBusTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// MemoryTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE MemoryTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrMemoryTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// SyncBusTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE SyncBusTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrSyncBusTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// RelaysTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE RelaysTest()
{
	int slot = GetSlotNumber();
	if ((slot != -1) && g_initialized)
	{
		bool testPassed = AwgHrRelaysTest(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
//---------------------------------------------------------------------------------------------------------------------
// DutSiteTest()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE DutSiteTest()
{
	int slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	trumped_result rslt = UilbAwgHrTest(slot);
	if (rslt == Skipped_result) {
		return CCV_NOT_RUN;
	}
	if (rslt != Pass_result) {
	    g_passFlag = false;
		return CCV_FAILED;
	}
	return CCV_PASSED;
}
//---------------------------------------------------------------------------------------------------------------------
// CleanUpChecker()  Sequence Function Entry Point
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE CleanUpChecker()
{
	int slot = GetSlotNumber();
	if ( !g_initialized) {
		g_ccvStatus = CCV_ABORTED;
	} else if (g_passFlag) {
		g_ccvStatus = CCV_PASSED;
	} else {
		g_ccvStatus = CCV_FAILED;
	}

	if (slot != -1)
		awghr->BoardInit(slot);
	return g_ccvStatus;
}
