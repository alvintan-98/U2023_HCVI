// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "DcvMeter.h"
#include "LbSupport.h"
#include "AwgHsbVerify.h"
#include "DcvPmu.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// To store the status per slot. The initialize will happen once per slot at the begining of the tasks.
static std::map< UINT /*slot*/, bool > g_initializedBySlot;
static std::map< UINT /*slot*/, bool > g_passFlagBySlot;

const char *dmmStatusStr[3] =
{
	"DMM Initialization PASSED",
	"DMM Initialization FAILED",
	"DMM Rear Terminals Not Connected"
};

static int InitializeMeter (void)
{
	int	retVal = 0;

	if (g_dcv_meter->meter_reset() == true)
	{
		return 1;
	}
	return retVal;
}
extern "C" TESTAPP_API CCV_STATE InitializeVerifyTask() 
{  // Per task Initialize.
  // Anything to initialize before every task needs to go here. 
  int  slot = GetSlotNumber();   
  g_initialized     = g_initializedBySlot[slot];
  g_ccvStatus       =  CCV_ABORTED;
	g_passFlag        = g_passFlagBySlot[slot];

  return CCV_PASSED;
}


extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL			testPassed = true;
	STISTATUS		status;
	UINT            slot;
	StiAwgHsbBoard	*board;
	char			outStr[128];
	char			commentStr[64];
	int meterStatus = InitializeMeter();	

	// GetSlotNumber displays information in DLog()
	slot = GetSlotNumber();

	g_initializedBySlot[slot]   = false;
  g_passFlagBySlot[slot] = g_passFlag;

	setDcvDlogPntrs(localRegistry);

	tester->DLogTestMessage(1, "");
	tester->DLogTestTitle("AWGHSB Verify Initialize");

	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(2+1);

#if 0
	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);

	if (!g_loadboard_and_power_ok) {
		return CCV_NOT_RUN;
	}
#endif

	sprintf(outStr,"  AWGHSB Verify Revision:  %s.  Built:  %s",REVISION, LAST_COMPILE);
	tester->DLogTestMessage(0,outStr);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/1/07
					
	if (!tester->IsEmulating())
	{
		if (meterStatus != 1)
		{
			if(meterStatus == -1)
			{
				tester->DLogTestMessage(1,"  Meter not set to use rear terminals.  Verify halted.  Correct meter front panel button setting and rerun."); // Datalog update for OSI, SPR 116856, Chuck Brooks, 10/22/07
				testPassed = false;
			}
			else
			{
				tester->DLogTestMessage(1,"  Meter did not initialize.  Verify halted.  Install/fix meter and rerun.");
				testPassed = false;
			}
		}
	}

	const DcvPmu::PmuInfo *pmu_info;
	if (g_pmu != NULL)
	{
		if (g_pmu->init(slot) == false)
			tester->DLogTestMessage(0, "AWGHSB Verify: Failure to Initalize PMU");
		pmu_info = g_pmu->get_pmu_info();
    g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		g_pmuChan1 = VI_CHAN1;
		g_pmuChan2 = VI_CHAN2;
		if (g_sysPhx)
      g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
	}
	else{
		tester->DLogTestMessage(0, "AWGHSB Verify: PMU not Detected");
    testPassed = false;
  }

	if (testPassed)
	{
		StiFlashHeader eeprom;
		awghsb->ReadEEPromHeader( slot, eeprom);
		LbLogHeader(slot, "AwgHsb", eeprom);

		//Initialize AWGHSB hardware, not memory
		status = awghsb->BoardInit(slot,TRUE,FALSE);
		if(status != STISTATUS_OK)
		{
			sprintf(commentStr,"  AWGHSB in Slot %d failed to initialize.  Verify halted.",slot);
			tester->DLogTestMessage(1,outStr);
			testPassed = false;
		}
		else
		{
			board = (StiAwgHsbBoard*) awghsb->GetBoard(slot);
			if (!tester->IsEmulating())
			{
				if (!(CCV_PASSED == board->GetCalibrated()))
				{
					tester->DLogTestMessage(1,"  Board not calibrated.  Verify halted.  Calibrate the board and rerun.");
					testPassed = false;
				}
			}
		}

	}

	g_initializedBySlot[slot] = testPassed;
	g_passFlagBySlot[slot] = testPassed;
	tester->DLog(AWGHSBVRF_AUTONUM, "Any initialization error condition associated with this Dlog is described above.", testPassed, TRUE, TRUE, U_INT, "", slot, 0);

  return testPassed ? CCV_PASSED : CCV_FAILED;
}

