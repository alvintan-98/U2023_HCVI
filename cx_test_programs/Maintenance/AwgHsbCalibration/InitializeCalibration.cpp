// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "DcvMeter.h"
#include "LbSupport.h"
#include "AwgHsbCalibration.h"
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

UINT g_pmuChan1 = VI_CHAN1;
UINT g_pmuChan2 = VI_CHAN2;
bool g_sysPhx = false;

const char *dmmStatusStr[3] =
{
	"DMM Initialization PASSED",
	"DMM Initialization FAILED",
	"DMM Rear Terminals Not Connected"
};



int InitializeMeter (void)
{
	int	retVal = 0;

	if (g_dcv_meter->meter_reset() == true)
	{
			return 1;
	}
	return retVal;
}

extern "C" TESTAPP_API CCV_STATE InitializeCalibrationTask() 
{  
  // Per task Initialize.
  // Anything to initialize before every task needs to go here.
  int  slot = GetSlotNumber();   
	g_initialized = g_initializedBySlot[slot];
	g_passFlag = g_passFlagBySlot[slot];

  return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE InitializeCalibration() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL            testPassed = TRUE;
	STISTATUS       boardInitStatus;
	bool            awghsbInitPassedFlag = false;
	int             meterStatus;
	UINT            slot;
	StiAwgHsbBoard *board;

	// GetSlotNumber displays information in DLog()
	slot = GetSlotNumber();

	g_initializedBySlot[slot] = false;
	g_passFlagBySlot[slot] = false;
	
	setDcvDlogPntrs(localRegistry);

	tester->DLogTestMessage(1, "");
	tester->DLogTestTitle("AWGHSB Calibrate Tester Initialize");

	if( (g_sbaSlot != 0) && (!g_sysPhx) ) //SPR158965: g_sbaSlot==0 is not valid
		sba -> BoardInit(g_sbaSlot);

	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(2+1);

#if 0
	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);

	if ( !g_loadboard_and_power_ok) {
		return CCV_FAILED;
	}
#endif
	
	meterStatus = InitializeMeter();
	if (!tester->IsEmulating())
	{
		if (meterStatus == 0)
		{
			tester->DLogTestMessage(1,"  Meter did not initialize.  Calibration halted.  Install/fix meter and rerun."); // Datalog update for OSI, SPR 117197, Chuck Brooks, 11/07/07
			testPassed = false;
		}
		else if(meterStatus == -1)
		{
			tester->DLogTestMessage(1,"  Meter not set to use rear terminals.  Calibration halted.  Correct meter front panel button setting and rerun."); // Datalog update for OSI, SPR 117197, Chuck Brooks, 11/07/07
			testPassed = false;
		}
	}

	StiFlashHeader eeprom;
	awghsb->ReadEEPromHeader( slot, eeprom);
	LbLogHeader(slot, "AwgHsb", eeprom);

	tester->DLog(AWGHSBCAL_AUTONUM, "Any error condition associated with this Dlog is described above.", testPassed, TRUE, TRUE, U_INT, "", slot, 0);

	tester->DLogTestTitle("AWGHSB Calibrate AwgHsb Initialize"); // Datalog update for OSI, SPR 117197, Chuck Brooks, 11/09/07

	if ( !testPassed)
	{
		tester->DLogTestMessage(1,"  AWGHSB Calibrate AwgHsb Initialize not run due to tester initialization error."); // Datalog update for OSI, SPR 117197, Chuck Brooks, 11/09/07
		return CCV_FAILED;
	}
	boardInitStatus = awghsb->BoardInit(slot,TRUE,FALSE);
	WaitWithSlotWrite(100000, slot);
	if(boardInitStatus == STISTATUS_OK)
	{
		awghsbInitPassedFlag = true;
	}
	testPassed &= tester->DLog(AWGHSBCAL_AUTONUM, "awghsb->BoardInit", awghsbInitPassedFlag, TRUE, TRUE, U_INT, "", slot, 0);
	if (testPassed)
	{
		board = awghsb->GetBoard(slot);
		board->SetCalibrated(CCV_NOT_RUN);
	}

  const DcvPmu::PmuInfo *pmu_info;
	
	if (g_pmu != NULL)
	{
		if (g_pmu->init(g_slot) == false)
		{	
			tester->DLogTestMessage(0,"AWGHSB Calibration: Failure to Initalize PMU");
			return CCV_FAILED;
		}	
		pmu_info = g_pmu->get_pmu_info();
       	g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		g_pmuChan1 = VI_CHAN1;
		g_pmuChan2 = VI_CHAN2;
		if (g_sysPhx)
      g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
	}
	else
	{	
		tester->DLogTestMessage(0,"AWGHSB Calibration: PMU not Detected");
		return CCV_FAILED;
	}	

	// set passflag and initialized
	g_passFlagBySlot[slot] = testPassed;
	g_initializedBySlot[slot] = testPassed;

	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

