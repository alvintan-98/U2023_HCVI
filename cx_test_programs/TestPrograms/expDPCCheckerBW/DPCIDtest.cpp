// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCIDtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to read the board ID.
// |
// |				The test simply reads and verifies the board ID.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02_Aug-2001    DL.B  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif


int DPCIDtest(int slot, int dlogNumber)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short reg_read, 
				read_id;
 PBoardRegDef	regAddr;

	sprintf (buff,"DPC Board ID Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_BOARD_ID_TEST)) {
		sprintf (buff,"...DPC Board ID Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	reg_read = GETREG (dpc, slot, DPC_SBI_BDID);
	read_id 	= (reg_read & 0x03FFF); 	 // get the board ID
	if (read_id != DPC_BOARD_ID) {
		test_failed = true;
		regAddr  = GETADDR ( dpc, slot, DPC_SBI_BDID );
		sprintf (buff,"  Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", (regAddr->offset), (regAddr->page));
		ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
		sprintf (buff,"    Reg Expected = 0x%.4X Reg Read = 0x%.4X", DPC_BOARD_ID, read_id);
		ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
	} // if read_id

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Board ID Test in SLOT %d FAILED",slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Board ID Test in SLOT %d PASSED",slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Board ID Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
	return !test_failed;   
} // Board_id_test
