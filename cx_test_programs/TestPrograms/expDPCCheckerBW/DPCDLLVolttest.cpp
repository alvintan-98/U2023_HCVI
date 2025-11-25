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
// | Software Module Name  :	DPCDLLVolttest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		Brett Werner and David L. Boudreau
// |
// | Description:	This module verifies the phase locked loop voltage applied to each Fedex Gate Array.
// |				A 32Mhz clock source from the Sequencer is applied to the Fedex Gate Array for the 
// |				purpose of adjusting the voltage applied to the vernier logic within the gate array.
// |				A vernier minimum and maximum delay referenced from the 32 Mhz clock is used to control
// |				the voltage applied to the gate array's.  The voltage is verfied for each gate array.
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

int DPCDLLVolttest (int slot, int dlogNumber)
{
 bool	test_failed = false;
 char	buff[128],
		test_name_buff[128],
		slot_num_buff[32];
 char s_mux_chan [][80] =
 {	{"0 to  3"},
	{"4 to  7"},
	{"8 to 11"},
	{"12 to 15"}
 }; // s_mux_chan
 unsigned short pmucontrolword, 
				savecontext_pmucontrolword;
 
 int			mux_chan;

 double 		MIN_DLL_V		= 1.956,
				MAX_DLL_V		= 3.575,
				QPOINT,
				PERCENTGUARD	= 0.80,	//80%
				GUARDED_MIN_DLL,
				GUARDED_MAX_DLL,
				result[1];


	sprintf (buff, "DPC DLL Voltage Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_DLL_VOLT_TEST)) {
		sprintf (buff,"...DPC DLL Voltage Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC DLL Voltage Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the pattern file
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent( buff );

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot, 40);

	QPOINT = (MAX_DLL_V - MIN_DLL_V)/2;
	GUARDED_MAX_DLL = MIN_DLL_V + QPOINT + (QPOINT * PERCENTGUARD);
	GUARDED_MIN_DLL = MIN_DLL_V + QPOINT - (QPOINT * PERCENTGUARD); 

	savecontext_pmucontrolword = GETREG(dpc, slot, DPC_PMU_CONTROL);   // Save PMU_CONTROL_REG content
	pmucontrolword = savecontext_pmucontrolword;

	for (mux_chan=0; mux_chan <=3; mux_chan++)
	{
		pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
		pmucontrolword = pmucontrolword | ((mux_chan+1) << 6);	// Set them to what we want
		SETREG (dpc, slot, DPC_PMU_CONTROL, pmucontrolword);
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
		WaitmSec(10);											// Wait for PMU to settle
		ddp->PMUMeasure("1", result);
		sprintf(buff, "  DLL control voltage for channels %s", s_mux_chan[mux_chan]); 
		tester->DLog(AUTONUM, buff, result[0], GUARDED_MIN_DLL, GUARDED_MAX_DLL, U_V, slot_num_buff);

		if ((result[0] >= GUARDED_MIN_DLL) && (result[0] <= GUARDED_MAX_DLL)) { 
				sprintf(buff, "  DLL control voltage for channels %s Read: %.3fV Expected %.3fV thru %.3fV PASSED", s_mux_chan[mux_chan], result[0], GUARDED_MIN_DLL, GUARDED_MAX_DLL); 
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		}// if result
		else {
			test_failed = true;
			sprintf(buff, "  DLL control voltage for channels %s Read: %.3fV Expected %.3fV thru %.3fV FAILED!", s_mux_chan[mux_chan], result[0], GUARDED_MIN_DLL, GUARDED_MAX_DLL); 
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		} // else result
	} // for mux_chan

	// Clean up
		SETREG ( dpc, slot, DPC_PMU_CONTROL, savecontext_pmucontrolword);
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays(); 
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC DLL Voltage Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC DLL Voltage Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC DLL Voltage Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCDLLVolttest

