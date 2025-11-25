/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

int DSQMCLKOutputTest (int slot )
{
  bool				status 	= true;
  char				mode = 0;
  unsigned short	read_val,write_val,mask,initial_value,offset;
  unsigned short	TMU_error_code = 0,tmu_status;
  int				i_status,temp, i,t, channel = 0;
  BOOL				calFlag = FALSE;
  double			rResult,min,max;
  double			delay_lines = 22*1e-9;		// Four delay lines and traces.to TMU
  double			vol = 1.5;
  double			voh = 1.5;
  double			expectFreq,expectGate;
  StiFlashHeader	readTest;

	
	if ((!tester->GetModeVarBool (SKIP_TMU_TEST)) || (!tester->GetModeVarBool (SKIP_TMU_TEST))) {

///

	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( "Allpins", DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR("AllPins");
	ddp->ClearRelays();
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 100*1e+6 );// Re-Setting Master Clock to 100 MHz
	WaitmSec (1);
	for (t = 75.0*1e6; t<= 100.0*1e6; t = t + 1*1e3) {
	min = t*(1-2*1e-6);
	max = t*(1+2*1e-6);
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, t );// Re-Setting Master Clock to 100 MHz
	WaitmSec (1);
	ddp->TMUResetTMU ();
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		125.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		75.0*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x00 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x20 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	ddp->TMUMeasure (&rResult, 1.0, false);
    status &= tester->DLog(DSQCK_AUTONUM, "MUX Test Master Clock Frequency", rResult, min, max, U_MHz, "Master Clock Frequency Tolerance  +/-2ppm", slot, channel);
	}
	// Clean up
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( "Allpins", DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR("AllPins");
	ddp->ClearRelays();
	const char *patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	ddp->PatternUnLoad(patPath);
	if (status)
		return TEST_SUCCESS;
	else
		return TEST_FAILED;
  }
return TEST_SKIPPED;
}
