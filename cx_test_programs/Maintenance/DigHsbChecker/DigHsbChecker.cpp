// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
// --------------------------------------------------------------------------------------------------------------------
/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "DigHsbChecker.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Global Variables
bool  g_testPassed;

CCV_STATE  g_ccvStatus	= CCV_ABORTED;
UINT  g_firstBoardSlot		= 0;
UINT  g_slot			= 0;

bool  g_initialized		= false;

UINT  g_pmuChan1= VI_CHAN1;
UINT  g_pmuChan2= VI_CHAN2;
bool  g_sysPhx= false;

UINT GetSlotNumber ()
{
  return g_slot;
}

void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID)
{
  if (((TypeID == MESSAGE_TYPE_INFO)    || 
     (TypeID == MESSAGE_TYPE_WARNING) || 
     (TypeID == MESSAGE_TYPE_ERROR)   || 
     (TypeID == MESSAGE_TYPE_DEBUG))  &&  (tester->GetModeVarBool(VERBOSE_MODE))) 
    {
        TraceMessage (message,TypeID,"DIGHSB Checker Test");
    }
}
      


// Why not use the math library?
// I have tried to keep things easy to support.  The math library has a rather complex list of includes, which took
//   too much effort just to get it to build.  Once it built in Testscape, it broke the UNIX build.  
//

double Avg( UINT pnts, float *data )
{
  UINT i;
  double sum = 0;
  double avg;

  for ( i= 0; i<pnts; i++ )
    sum += data[i];

  avg = sum/(double)i;
  return avg;
}





extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
        if (dighsb->IsDigHsb(i))
        {
            g_slot=i; // initialize g_slot to the first available slot.
            break;
        }
    }

    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.
  const DcvPmu::PmuInfo *pmu_info;
  if (g_pmu != NULL)
    {
      if (g_pmu->init(g_slot) == true)
        {
          pmu_info = g_pmu->get_pmu_info();
          g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
          g_pmuChan1= VI_CHAN1;
          g_pmuChan2 = VI_CHAN2;
          if (g_sysPhx)
            g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
        }
    }
  if (!g_sysPhx){
  for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    if (! g_firstBoardSlot)
      if (sba->IsSba(i))
        g_firstBoardSlot = i;
  }
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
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
{   // Executed automatically when RunTest ends
 //Open all the relays on the pmu
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->init(g_slot);

  return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API CCV_STATE DIGHSB_CleanUpChecker() 
{   
	int  slot = GetSlotNumber(); //May 12, 2009 SPR 124881 Chuck Brooks, Add board init at the end of the checker
	dighsb->BoardInit(slot, TRUE);
	WaitWithSlotWrite(20000, slot);

	if ( !g_initialized) {
		g_ccvStatus = CCV_ABORTED;
	} else if (g_testPassed) {
		g_ccvStatus = CCV_PASSED;
	} else {
		g_ccvStatus = CCV_FAILED;
	}
	return g_ccvStatus;
}


