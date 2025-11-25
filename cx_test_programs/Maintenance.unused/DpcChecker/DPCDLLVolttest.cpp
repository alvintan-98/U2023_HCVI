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
// |				A vernier minimum and maximum delay referenced from the 32 MHz clock is used to control
// |				the voltage applied to the gate array's. The voltage is verified for each gate array.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCDLLVolttest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: DLL Voltage");

 char	buff[128];
 char s_mux_chan [][80] =
 {	{"1 to  4"},
	{"5 to  8"},
	{"9 to 12"},
	{"13 to 16"}
 }; // s_mux_chan
 unsigned short pmucontrolword, 
				savecontext_pmucontrolword;
 
 int            mux_chan;
 BOOL           testPassed = TRUE;

 double			GUARDED_MIN_DLL=0, 
				GUARDED_MAX_DLL=0,
				MIN_DLL_V_FIELD		= 2.031,   // 75mV from hardware stop of 1.956V
				MAX_DLL_V_FIELD		= 3.500,   // 75mV from hardware stop of 3.575
				MIN_DLL_V_FACTORY	= 2.051,   // 20mV from field
				MAX_DLL_V_FACTORY	= 3.480,   // 20mV from field
				result[16];

if (tester->GetModeVarBool (FACTORY_TEST_MODE))
{
	GUARDED_MIN_DLL = MIN_DLL_V_FACTORY;
	GUARDED_MAX_DLL = MAX_DLL_V_FACTORY;
}
else
{
	GUARDED_MIN_DLL = MIN_DLL_V_FIELD;
	GUARDED_MAX_DLL = MAX_DLL_V_FIELD;
}

	// Load the pattern file
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot, 40);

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
		sprintf(buff, "DLL control voltage for channels %s", s_mux_chan[mux_chan]); 
        int channel = mux_chan * 4;
		testPassed &= tester->DLog(DPCCK_AUTONUM, "DLL Voltage", result[0], GUARDED_MIN_DLL, GUARDED_MAX_DLL, U_V, buff, slot, channel+1);
	} // for mux_chan

	// Clean up
		SETREG ( dpc, slot, DPC_PMU_CONTROL, savecontext_pmucontrolword);
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays(); 
		patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCDLLVolttest

