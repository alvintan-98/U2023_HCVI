/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "TMU_Repeatability_Test.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init ();
}

int g_maxErrors,
	g_maxChannel;


extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

  bool			g_test_failed = false;
  const char *	serial_number;
  const char *	part_number;
  const char *	version_number;
  const char *	board_revision;
  char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];

  int			intStatus,
				i,
				j,
				intSlot,
				dpcCount,
				test_status,
				data_log_number,
				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];

  StiFlashHeader	dutHeader;
  StiFlashHeader	eeprom;
  StiDpcBoard		dpcBoard;

 static const TESTCONTROL ddp_drive_test_array[] =		 // Test Name, dlogNumber, Test Pointer
 {
 {"Test1",	1000, TMU_Repeatability_Measurements},
 0
 }; // End of function array

	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	// Reset DSQ,Program Master Clock, and enable clocks at DUT site
		ddp->Reset(DDP_DSQ_BOARD);
		ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );

	// Get pin card slots, map pin cards, and map channels
		if (dpc_count == 0) {
			sprintf (buff, "NO DPC Detected in the system, ABORTING");
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
			return;
		} // if dpc_count
		for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++)
			pDPC[i] = dpc_cards[i];

		dpcCount = 0;
		for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
			if (dpc->IsDpc(i)) {
				if (ddp->MapPinCard(dpcCount + 1, i ) != 0)
					return;
				DPCSlotNum[dpcCount] = i;
				dpcBoard = (StiDpcBoard&) *dpc->GetBoard(DPCSlotNum[dpcCount]);
				pDPC[dpcCount] = dpc_cards[dpcCount];
				dpcCount++;
			} // if dpc->IsDpc(i)
		} // for i

		// Map channels to pin cards
			g_maxChannel = 16*dpcCount;
			for (i = 0; i < dpcCount; i++) {	// For every Board in the Card Cage
				pDPC[i] = (dpc_cards[i]);
				for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
					// Mapped (Virtual) Pin, Slot Number, Physical Pin
					if (ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j ) != 0) {
						sprintf (buff, "MapDUTPin Return Error");
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
						return;
					} // if ddp->MapDUTPin
				} // for j
			} // for i

	ddp->Reset();
	if (tester->GetModeVarBool (FACTORY_TEST_MODE))
		tester->DLogMode(DLOG_MODE_IMMEDIATE);

	// Identify the start of test
		sprintf (buff,"TMU_Repeatability Test Started");
		TraceMessage (buff, MESSAGE_TYPE_INFO);
		tester->DLog(0, buff, "");

	g_maxErrors = tester->GetModeVarInt (MAX_ERRORS);


	// Test EEprom read of each Pin card, read and dlog serial number and slot number
		for (i = 0; i < dpcCount; i++) {
		  intSlot = DPCSlotNum[i];
 		  sprintf (slot_num_buff, "DPC in SLOT %d", intSlot);
		  // Identify board part serial number, part number. version, and revision
			  if (ddp->ReadEEPromHeader(intSlot,eeprom) == STISTATUS_ERROR) {
				tester->SetFailed();
				serial_number	= "xxxxxxxx";
				part_number		= "xxx-xxxx";
				version_number	= "xx";
				board_revision	= "xx";
				sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
				TraceMessage (test_name_buff, MESSAGE_TYPE_ERROR);
			  } // if ddp->ReadEEPromHeader
			  else {
				serial_number	= eeprom.GetSerialNumber();
				part_number		= eeprom.GetPartNumber();
				version_number	= eeprom.GetBoardVersion();
				board_revision	= eeprom.GetBoardRevision();
				sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
				TraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
			  } // else ddp->ReadEEPromHeader
		  tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		  DPCThermtest(intSlot,AUTONUM);
		} // for i

/*		
	// Check for DUT LOAD Board(Logic Analyzer)
		sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
		// If DUT LOAD Board not detected ask
		if (strcmp("974-0220",dutHeader.GetPartNumber()) != 0) {
			intStatus = tester->PromptBox("DUT LOAD Board(974-0220) NOT FOUND, CONTINUE-YES, ABORT-NO",PB_YESNO);
			if (intStatus != PBR_YES)
				return;
		} // if strcmp
*/

	// Control Loop
		i = 0;
		while ( true ) {
			if (ddp_drive_test_array[i].f_name == 0x00000000)
				break;
			data_log_number = ddp_drive_test_array[i].dlogNumber;
			test_status = (*ddp_drive_test_array[i].test)(data_log_number);
			if (test_status == 0)
				g_test_failed = true;
			i++;
		} // while true


	if (g_test_failed == true) {
		tester->SetFailed();
		sprintf (buff,"TMU_Repeatability Test Finished but FAILED");
		TraceMessage (buff, MESSAGE_TYPE_ERROR);
		sprintf (test_name_buff, "TMU_Repeatability Test Finished");
		tester->DLog(AUTONUM, test_name_buff, "");
	} // else g_test_failed
	else {
		sprintf (buff,"TMU_Repeatability Test Finished and PASSED");
		TraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (test_name_buff, "TMU_Repeatability Test Finished");
		tester->DLog(AUTONUM, test_name_buff, "");
	} // else g_test_failed

return;


























} // RunTest

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


