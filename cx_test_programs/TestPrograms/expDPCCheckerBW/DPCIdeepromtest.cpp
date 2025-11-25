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
// | Software Module Name  :	DPCIdeepromtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to read the ID EEProm.
// |
// |				The test simply reads the EEProm and reports the following:
// |					* Board serial number, 
// |					* Part number, 
// |					* Version,
// |					* Revision.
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

int DPCIdeepromtest (int slot, int dlogNumber)
{
 
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 const char *	serial_number;
 const char *	part_number;
 const char *	version_number;
 const char *	board_revision;
 StiFlashHeader eeprom;


	sprintf (buff,"DPC ID EEprom Read Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_EEPROM_TEST)) {
		sprintf (buff,"...DPC ID EEProm Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // if GetModeVarBool

	if (ddp->ReadEEPromHeader(slot,eeprom) == STISTATUS_ERROR)
		test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		serial_number	= "xxxxxxxx";
		part_number		= "xxx-xxxx";
		version_number	= "xx";
		board_revision	= "xx";
		sprintf (buff, "  DPC ID EEprom S/N = %s Part # = %s-%s Rev. # = %s ",serial_number, part_number, version_number, board_revision);
		ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		sprintf (buff,"...DPC ID EEprom Read Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		serial_number	= eeprom.GetSerialNumber();
		part_number		= eeprom.GetPartNumber();
		version_number	= eeprom.GetBoardVersion();
		board_revision	= eeprom.GetBoardRevision();

		sprintf (buff,"...DPC ID EEprom Read Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC ID EEprom S/N = %s Part # = %s-%s Rev. # = %s ",serial_number, part_number, version_number, board_revision);
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCIdeepromtest
