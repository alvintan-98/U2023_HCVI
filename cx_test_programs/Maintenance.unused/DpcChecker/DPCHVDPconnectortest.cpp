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
// | Software Module Name  :	DPCHVDPconnectortest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_format_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		Brett Werner
// |
// | Description:	This module verifies the HVDP connector on the pin card during Bench mode testing ONLY
// |
// |				Test Objectives:					
// |
// |				1. To verify the active/de-active states of all sixteen differential enable signals from the HVDP connector
// |					Residing on the pin card
// |
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 15-JAN-2003    BW		First Draft
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCHVDPconnectortest (int slot, int dlogNumber)
{
 
    tester->DLogTestTitle("dpc_ck: HVDP Connector");

    CCV_STATE test_status = CCV_PASSED;

	/*

	const char *patPath = tester->GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME);
	ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(patPath);
	*/
	//dd_init();

	// Place your test here
    tester->DLogTestMessage(0, "  Skipping HVDP connector test : not implemented");

	// Clean up
	/*
	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	patPath = tester->GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME);
	ddp->PatternUnLoad (patPath);
	*/

	return test_status;
} // end DPCHVDPconnectortest()
