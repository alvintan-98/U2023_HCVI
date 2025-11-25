/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif

void DPCKeepalivetest_init ( void );

int DPCKeepalivetest (int slot, int dlogNumber)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];


    sprintf (buff,"DPC Keep Alive Test ...");
    ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

    if (tester->GetModeVarBool (SKIP_KEEP_ALIVE_TEST)) {
		sprintf (buff,"...DPC Keepalive Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
       return TEST_SKIPPED;
    } // tester->GetModeVarBool
	
	// Load the svm_lvm_pattern_test micro-code
    	sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
    	ddp->PatternLoad (buff);
    	ddp->PatternCurrent(buff);
 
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
        sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
        ddp->PatternUnLoad (buff);

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Keep Alive Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);

	if (test_failed) {
		tester->SetFailed();
        sprintf (buff,"...DPC Keep Alive Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
        sprintf (buff,"...DPC Keep Alive Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCKeepalivetest

