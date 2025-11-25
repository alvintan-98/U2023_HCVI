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
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCIdeepromtest (int slot, int dlogNumber)
{
 
    tester->DLogTestTitle("dpc_ck: ID EEprom");

 char			buff[128];
 CCV_STATE		test_status = CCV_PASSED;

 StiFlashHeader eeprom;

	STISTATUS readStatus = ddp->ReadEEPromHeader(slot, eeprom);
	if (readStatus != STISTATUS_OK)
	{
		tester->DLogFailMessage(slot, 0, DPCCK_AUTONUM, "dpc_ck", "Could not read DPC EEprom");
		test_status = CCV_FAILED;
	}
	else {
		LbLogHeader(slot, "DPC", eeprom);
		sprintf (buff,"Slot %2d OK", slot);
	}
	tester->DLog(DPCCK_AUTONUM, "DPC ID EEprom", readStatus, STISTATUS_OK, STISTATUS_OK, U_INT, buff, slot, 0);

	return test_status;
} // DPCIdeepromtest


