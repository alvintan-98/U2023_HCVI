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
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	
CCV_STATE DPCVernierlinearitytest(int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Vernier Linearity");

	BOOL        testPassed  = TRUE;

    // Load the format_pattern_test micro-code
    const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
    ddp->PatternLoad (patPath);
    ddp->PatternCurrent(patPath);

    // Init the dynamic digital system
    dd_init();


    // Put test here
    tester->DLogTestMessage(0, "DPC Vernier Linearity Test not implemented yet");


    // Clean up
    ddp->ForceIdle();
    ddp->ClearFails();
    ddp->ClearAFR(ALLPINS);
    ddp->ClearRelays();
    patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
    ddp->PatternUnLoad (patPath);

    return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCVernierlinearitytest
