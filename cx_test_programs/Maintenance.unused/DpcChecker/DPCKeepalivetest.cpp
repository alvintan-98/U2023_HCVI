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
// | Software Module Name  :	DPCKeepalivetest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module will test the keepalive function 
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B  Created template  
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

void DPCKeepalivetest_init ( void );

CCV_STATE DPCKeepalivetest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Keep Alive");

 BOOL           testPassed = TRUE;

	// Load the svm_lvm_pattern_test micro-code
    	const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
    	ddp->PatternLoad (patPath);
    	ddp->PatternCurrent(patPath);
 
    // Init the DD System
        dd_init();

	// Drive Enable Window:   start = 0ns, width = 50ns; stop = 50ns
    	ddp->Delays (ALLPINS, TSET1, DDP_HIZ,   0*1e-9, 50*1e-9,CAL_AC_FLAG);
	// Drive Data Window:   start = 10ns, width = 30ns; stop = 40
    	ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   10*1e-9, 40*1e-9,CAL_AC_FLAG);
	// Compare Window: start = 20ns, width = 10ns; stop = 30ns
    	ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 20*1e-9, 30*1e-9,CAL_AC_FLAG);
	
    ddp->Format (OUTPUTS, DDP_RZ);			// set return to zero format

	// Enable keepalive
    	ddp->KeepAliveTset (TSET1);
    	ddp->KeepAliveEnable(OUTPUTS);
    	ddp->KeepAlive (OUTPUTS, DDP_1);		// set keepalive/idle data to drive 1's

	// Must enable the sequencer to operate in keepalive mode
    	ddp->ForceKeepAlive();


    // Put test here


	// Clean up
//		ddp->ForceIdle();
		ddp->ClearFails(); 
		ddp->ClearAFR (ALLPINS);
		ddp->ClearRelays(); 
        patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
        ddp->PatternUnLoad (patPath);

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCKeepalivetest

