// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCVernierlinearitytest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module tests the linearity of all edge delay verniers 
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B created template  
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

// Local Utilities
	
int DPCVernierlinearitytest(int slot, int dlogNumber)
{
  BOOL			test_failed = false,
				int_test_failed = false;
  char			test_name_buff[128],
				slot_num_buff[128],
				buff[128];

	sprintf (buff,"DPC Vernear Linearity Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_VERNIER_LINEARITY_TEST)) {
		sprintf (buff,"...DPC Vernear Linearity Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Vernear Linearity Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();


	// Put test here


	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Vernear Linearity Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Vernear Linearity Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Vernear Linearity Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCVernierlinearitytest
