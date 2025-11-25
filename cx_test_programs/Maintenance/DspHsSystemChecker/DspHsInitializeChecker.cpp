// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"
#include "DspHsCommon.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool     g_initialized = false;

extern "C" TESTAPP_API CCV_STATE DspHsInitializeChecker() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT				awgHsSlot,
						awgHsClkSlot,
						digHsSlot;
	char				promptBuff[256],
						buff[256],
						testNameBuff[256],
						slotNumBuff[32];
	int					promptResult1,
						promptResult2,
						promptResult3,
						promptResult4,
						promptResult5;
	StiFlashHeader		eeprom, 
						dutEeprom;
	BOOL				extClkTestEnabled,
						dualChTestEnabled,
						miscTestsEnabled,
						factoryTestMode;
	TRACE_MESSAGE_TYPE	msgType;

	extClkTestEnabled = tester->IsSequenceEnabled("DspHsExtClockTest");
	dualChTestEnabled = tester->IsSequenceEnabled("DspHsDualChanTrigTest");
	miscTestsEnabled  = tester->IsSequenceEnabled("DspHsMiscTests");

	bool initPassed = true;
	if (0==(awgHsSlot = GetAwgHsSlotNumber()))
	{
		initPassed = false;
	}
	else if (0==(digHsSlot = GetDigHsSlotNumber()))
	{
		initPassed = false;
	}
	else if ((0==(awgHsClkSlot = GetAwgHsClkSlotNumber())) && 
			 (extClkTestEnabled || dualChTestEnabled))
	{
		initPassed = false;
	}
	else if (((0==(GetDpcSlotNumber())) || (0==(GetDsqSlotNumber()))) && miscTestsEnabled)
	{
		initPassed = false;
	}
	else
	{
		// Init Sba to clear SYNCBUS and open all relays
		sba->BoardInit (SBASLOT);
		
        // Init AWG/ Digitizer
		awghs->BoardInit(awgHsSlot,TRUE,FALSE);
		dighs->BoardInit(digHsSlot,FALSE);
		
		if (extClkTestEnabled || dualChTestEnabled)
			awghs->BoardInit(awgHsClkSlot,TRUE,FALSE);

		if (miscTestsEnabled)
			ddp->Init();
		
		// Change DLOG Mode to Immediate for In-House Testing
		if (tester->GetModeVarBool (FACTORY_TEST_MODE))
			tester->DLogMode(DLOG_MODE_IMMEDIATE);

        // Init Globals
		//g_dlogTestNum = 100;
		//g_dlogSubTestNum = 10;

		// Identify the start of test
		sprintf (buff,"DspHsSystem Checker Test Started for AWGHS in SLOT %d, DIGHS in SLOT %d",awgHsSlot,digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (slotNumBuff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot,digHsSlot);
		tester->DLog(0, buff, slotNumBuff);

		// Identify AWGHS Checker Revision
		ShowRevisionDetails(awgHsSlot, digHsSlot);

		// Establish Max Error count from Mode Variable
		SetMaxErrors();

		// Identify AWGHS board part serial number, part number. version, and revision
		if (awghs->ReadEEPromHeader(awgHsSlot,eeprom) == STISTATUS_OK) 
		{
			LbLogHeader(awgHsSlot, "AWGHS", eeprom);
		}
		else
		{
			sprintf (testNameBuff, "AWGHS EEPROM Information Cannot Be Retrieved");
			msgType = MESSAGE_TYPE_ERROR;
			ShowTraceMessage (testNameBuff, msgType);
			tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
			initPassed = false;
		}

		// Identify DIGHS board part serial number, part number. version, and revision
		if (dighs->ReadEEPromHeader(digHsSlot,eeprom) == STISTATUS_OK) 
		{
			LbLogHeader(digHsSlot, "DIGHS", eeprom);
		}
		else
		{
			sprintf (testNameBuff, "DIGHS EEPROM Information Cannot Be Retrieved");
			msgType = MESSAGE_TYPE_ERROR;
			ShowTraceMessage (testNameBuff, msgType);
			tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
			initPassed = false;
		}

		// Indicate Status of Factory Test Mode Variable
		factoryTestMode = tester->GetGParmBool("FactoryTestMode");
		if (factoryTestMode) {
			sprintf(testNameBuff, "DspHsSystem Checker: Factory Test Mode ENABLED");
			tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
		}
		else {
			sprintf(testNameBuff, "DspHsSystem Checker: Factory Test Mode DISABLED");
			tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
		}
		
		// If POKY Test System, Prompt User to Install Paddle Boards
		sysType = tester->GetSysType();

		if (sysType == SYS_POKY)
		{
			sprintf(promptBuff, "Are DspHs Paddle Boards Installed?\nIf NO: \n  -Turn Off Test Head Power\n  -Install DspHs Paddle Boards\n  -Turn On Test Head Power\n  -Restart This Checker");
			promptResult1 = tester->PromptBox(promptBuff, PB_YESNO);
			if (promptResult1 == PBR_NO) 
			{
				sprintf(buff,"ERROR: DspHs Paddle Boards Not Installed");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				sprintf(testNameBuff, "DspHsSystem Checker: DspHs Paddle Boards Not Installed");
				tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
				initPassed = false;
			}
			else 
			{
				sprintf(buff,"DspHs Paddle Boards Installed");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
				sprintf(testNameBuff, "DspHsSystem Checker: DspHs Paddle Boards Installed");
				tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
			}
		}

		// Prompt User To Install Cables
		if (initPassed)
		{
			sprintf(promptBuff, "Connect AWGHS CH.1/2 System Coax Outputs To DIGHS CH.1/2 Coax Inputs");
			promptResult2 = tester->PromptBox(promptBuff, PB_OKCANCEL);
			if (extClkTestEnabled || dualChTestEnabled) {
				sprintf(promptBuff, "Connect Slot %d AWGHS CH.1 System Coax Output\n To Slot %d AWGHS External System Clock Input",awgHsClkSlot, awgHsSlot);
				promptResult3 = tester->PromptBox(promptBuff, PB_OKCANCEL);
				sprintf(promptBuff, "Connect Slot %d AWGHS CH.1 User Coax Output\n To Slot %d DIGHS External System Clock Input",awgHsClkSlot, digHsSlot);
				promptResult4 = tester->PromptBox(promptBuff, PB_OKCANCEL);
			}
			else {
				promptResult3 = PBR_YES;
				promptResult4 = PBR_YES;
			}

			if ((sysType == SYS_POKY) && extClkTestEnabled) { 
				if (promptResult1 == PBR_YES) {
					sprintf(promptBuff, "Connect Slot %d AWGHS CH.2 System Coax Output\n To Slot %d AWGHS DspHs Paddle Board MCX Connector",awgHsClkSlot, awgHsSlot);
					promptResult5 = tester->PromptBox(promptBuff, PB_OKCANCEL);
				}
				else
					promptResult5 = PBR_CANCEL;
			}
			else
				promptResult5 = PBR_YES;

			if ((promptResult2 == PBR_CANCEL) || (promptResult3 == PBR_CANCEL) || 
				(promptResult4 == PBR_CANCEL) || (promptResult5 == PBR_CANCEL))  
			{
				sprintf(buff,"ERROR: DspHs Cables Not Properly Installed");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				sprintf(testNameBuff, "DspHsSystem Checker: DspHs Cables Not Installed");
				tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
				initPassed = false;
			}
			else 
			{
				sprintf(buff,"DspHs Cables Installed");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
				sprintf(testNameBuff, "DspHsSystem Checker: DspHs Cables Installed");
				tester->DLog(AUTONUM, testNameBuff, slotNumBuff);
			}
		}

		g_calState = CCV_NOT_RUN;

		// Disable calibration factors for AWGHS
		StiAwgHsBoard& awghsBoard = (StiAwgHsBoard&) *awghs->GetBoard(awgHsSlot);
		if (&awghsBoard) {
			g_calState = awghsBoard.GetCalibrated();
			awghsBoard.SetCalibrated(CCV_NOT_RUN);
		} // if &awghsBoard

		// Disable calibration factors for DIGHS
		StiDigHsBoard& dighsBoard = (StiDigHsBoard&) *dighs->GetBoard(digHsSlot);
		if (&dighsBoard) {
			g_calState = dighsBoard.GetCalibrated();
			dighsBoard.SetCalibrated(CCV_NOT_RUN);
		} // if &awghsBoard

	}
	g_initialized = initPassed;
	g_passFlag = initPassed;

} // end DspHsInitializeChecker() 

