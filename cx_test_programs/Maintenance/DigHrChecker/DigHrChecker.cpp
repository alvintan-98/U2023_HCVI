//---------------------------------------------------------------------------------------------------------------------
// DigHrChecker.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2007 11-19 wabbott  Tidy up output, las pass.
// 2007-11-6  wabbott  SPR 116705 Logging label shouldn't have ":" in it.
// 2007-10-10 wabbott  SPR 116705  OSI: unconditional logging, fixed #s, etc. 
// 2003-09-18 jvf   SPR 70935 - porting from Cadence
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "StdAfx.h"

#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "UilbDutSiteChecker.h"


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

static bool           g_passFlag    = false;
static bool           g_initialized = false;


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
int GetSlotNumber (void)
{   // logic required to determine whether slot number has been set by system or mode variable.
    if (g_slot != -1)
        return g_slot;
    char message[128];
    int slot = tester->GetGParmInt("Slot");
	if (dighr->IsThis(slot))
        return slot;
    sprintf (message, "Slot %d is not an DIGHR board.", slot);
    TraceMessage(message);
    return -1;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  TemperatureTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE TemperatureTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrTemperatureTest(slot);  
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  PllTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE PllTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrPllTest(slot);					  
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  RegistersTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE RegistersTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrRegistersTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  DataBusTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE DataBusTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrDataBusTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  MemoryTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE MemoryTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrMemoryTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  SyncBusTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE SyncBusTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrSyncBusTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  RelaysTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE RelaysTest() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = DigHrRelaysTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Sequence Function:  DutSiteTest
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE DutSiteTest() 
{ 
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	trumped_result rslt = UilbDigHrTest(slot);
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
// Beginning Function:  InitializeChecker
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE InitializeChecker() 
{ 
	g_ccvStatus = CCV_ABORTED;
	g_initialized = false;

	int	slot = GetSlotNumber();
	if (slot < 0) {
		return CCV_NOT_RUN;
	}
	g_passFlag = g_initialized = DigHrCk(slot);
	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE BurstTransfer() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = BurstRead(slot, DIGHR_MEMSIZE);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE ExhaustiveBurstTransfer() 
{
	int	slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		return CCV_NOT_RUN;
	}
	bool testPassed = ExhaustiveBurstRead (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------
// Ending Function:  CleanUpChecker
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE CleanUpChecker() 
{
	int slot = GetSlotNumber();
	if ((slot < 0) || !g_initialized) {
		g_ccvStatus = CCV_ABORTED;
	}
	else {
		g_ccvStatus = (g_passFlag) ?  CCV_PASSED : CCV_FAILED;
	}

	if (slot >= 0) {
		dighr->BoardInit(slot);
	}
	return g_ccvStatus;
}

