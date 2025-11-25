/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "LbSupport.h"
#include "DigHsbVerify.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// To store the status per slot. The initialize will happen once per slot at the begining of the tasks.
static std::map< UINT /*slot*/, bool > g_passFlagBySlot;
static std::map< UINT /*slot*/, bool > g_initPassedBySlot;

bool       g_passFlag;
bool       g_initPassed;
UINT       g_slot = 0;

UINT g_pmuChan1 = VI_CHAN1;
UINT g_pmuChan2 = VI_CHAN2;
bool g_sysPhx = false;

static  UINT  g_firstBoardSlot   = 0;
static  int   g_meterInitialized = 0;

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
            g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.}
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

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
 //Open all the relays on the pmu
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->init(g_slot);

	if (g_initPassed)
		return g_passFlag ? CCV_PASSED : CCV_FAILED;
	return CCV_ABORTED;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

//
//end of auto-generated code
//

UINT GetSlotNumber ()
{
	return g_slot;
}


int InitializeMeter (void)
{
	if (g_dcv_meter->meter_reset() == true)
	{
		//  1: OK, initialized and rear terminals connected
		// -1; Error, rear terminals not connected
		g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
	}
	else
		g_meterInitialized = 0; //Error, meter failed to initialize

    return g_meterInitialized;
}
extern "C" TESTAPP_API CCV_STATE InitializeTask() 
{ 
  // Per task Initialize.
  // Anything to initialize before every task needs to go here.
  int  slot = GetSlotNumber();   
  g_passFlag   = g_passFlagBySlot[slot];
  g_initPassed = g_initPassedBySlot[slot];

  return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE Initialize() 
{
	bool initPassed = true;

	setDcvDlogPntrs(localRegistry);

	tester->DLogTestMessage(1, "");
	tester->DLogTestTitle("DIGHSB Verify Initialize");

	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(2+1);

	int meterStatus = InitializeMeter();

	if (!tester->IsEmulating())
	{
		if (meterStatus == 0)
		{
			tester->DLogTestMessage(1,"  Meter did not initialize.  Verify halted.  Install/fix meter and rerun.");
			initPassed = false;
		}
		else if(meterStatus == -1)
		{
			tester->DLogTestMessage(1,"  Meter not set to use rear terminals.  Verify halted.  Correct meter front panel button setting and rerun.");
			initPassed = false;
		}
	}

	g_slot = GetSlotNumber();
	g_passFlagBySlot[g_slot] = false;
	g_initPassedBySlot[g_slot] = false;

	if (initPassed)
	{
		StiFlashHeader eeprom;
		dighsb->ReadEEPromHeader( g_slot, eeprom);
		LbLogHeader(g_slot, "DigHsb", eeprom);

		dighsb->BoardInit(g_slot);
		WaitWithSlotWrite(100000, g_slot);

		StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(g_slot);
		if (!tester->IsEmulating())
		{
			if (!(CCV_PASSED == board->GetCalibrated()))
			{
				tester->DLogTestMessage(1,"Board not calibrated.  Verify halted.  Calibrate the board and rerun."); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/22/07
				initPassed = false;
			}
		}
	}

	g_initPassedBySlot[g_slot] = tester->DLog(DIGHSBVRF_AUTONUM, "  Any error condition associated with this Dlog is described above.", initPassed, true, true, U_INT, "", g_slot, 0);
	g_passFlag = g_initPassedBySlot[g_slot];
	return g_initPassedBySlot[g_slot] ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE Finalize() 
{   
	int  slot = GetSlotNumber(); //May 13, 2009 SPR 124881 Chuck Brooks, Add board init at the end of the checker
	dighsb->BoardInit(slot, TRUE);
	WaitWithSlotWrite(20000, slot);
	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

