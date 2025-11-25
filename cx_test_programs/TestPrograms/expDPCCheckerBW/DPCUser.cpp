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


void delay_func_setup (void)
{

	/////////////////////////////////////////////////////////////////////////////
	// Since each driver is connected directly to its comparator, We can test a 
	// driver to it's own comparator by setting up the test pattern to drive for 
	// 2 periods while we compare on the second period. 
	//	
	// To do this, we must keep the driver "on" for 2 periods during 
	// period N using 1 tset and compare on period N+1 using another tset.	During 
	// the compare period, we must set the driver enable time after the compare 
	// window because the driver will tri-state at the driver enable time during 
	// the compare period.
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|______
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window ____________________________________________
	//
	// Tset2 Compare Period
	// Driver_En   ________________________________________|~~|___
	// Drive_Data  ________________________________________|~~|___
	// Compare_Window _______________________________|~~|_________

	// Set up the clocks 
		ddp->C0Clock (TSET1, 7);			  // Set C0 = 7 mclk periods
		ddp->C0Clock (TSET2, 7);			 
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 7 mclk periods
		ddp->T0Clock (TSET2, 1);			  
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*12,CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,CAL_AC_FLAG);	// remove the strobe

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
		// Drive Data Window:	start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
		// Compare Window: start = 3mclk's, width = 1mclk's; stop = 4mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,CAL_AC_FLAG);
																									 
} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (INPUTS,  DDP_VIL, 0.0, CAL_DC_FLAG);	// driver low level
		ddp->SetRef (INPUTS,  DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
		ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level was 1.5
		ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, CAL_DC_FLAG);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3, CAL_DC_FLAG);	// 4mA sink current
		ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3, CAL_DC_FLAG);	// 4mA source current
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0,  CAL_DC_FLAG);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (OUTPUTS, DDP_VS,4, CAL_DC_FLAG);
} // level_func_setup

double periods_mclk (const int mclk_periods)		// returns a double in seconds! 
{
	return (1/MCLK_FREQ * mclk_periods);			// making MCLK_FREQ debuggable
}

void safe_burst( char *label, double maxtime )
{
 BOOL	bursting = true;
 long	startTime, stopTime;

	ddp->BurstEnableAt( label );
	time(&startTime);			// mark
    stopTime = startTime;
    if (maxtime < 2.0)          // Prevent alias on one second timer.
        maxtime = 2.0;
	while ((bursting) && (difftime( stopTime, startTime) < maxtime) )
	{
		time( &stopTime );	 
		bursting = ddp->BurstInProgress(0);
	} // while bursting
	ddp->ForceIdle();
} // safe_burst

char *int_to_asc_bin (const int data_to_format , const int masked_bits )
{
// this converts a 16 bit word into binary string, Masked bits have an M in them.. set the mask bits
// If that bit is undefined 

 int i;
 char *start;
 char converted[30];
 strcpy( converted, "" );

	for (i=0; i<16; i++) {
		if (i==0)	strcat(converted, "0b ");
		if ((i%4 == 0) & (i !=0)) strcat(converted, " "); // seperate the nibbles
		if (masked_bits & (0x8000 >> i))
			strcat(converted, "M");
		else {
			if ( data_to_format & (0x8000 >> i)) 
				strcat(converted, "1");
			else
				strcat(converted, "0");
		} // else masked_bits
	} // for i
	start=converted;
	return start;
} // int_to_asc_bin

void Lvm_Reg_Failed (int slot, unsigned long address, PBoardRegDef regAddr, unsigned short expect_data0, unsigned short read_data0)
{
 char			buff[128];

	sprintf (buff,"    Lvm Memory at ADDRESS = 0x%X and Page = 0x%.1X FAILED", address, regAddr->page);
	ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
	sprintf (buff,"        Data Register ADDRESS = 0x%.4X  Expected = 0x%.4X Read = 0x%.4X", regAddr->offset, expect_data0, read_data0);
	ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
} // Lvm_Reg_Failed

void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID )
{
	if (((TypeID == MESSAGE_TYPE_INFO) || (TypeID == MESSAGE_TYPE_WARNING) || (TypeID == MESSAGE_TYPE_ERROR) || (TypeID == MESSAGE_TYPE_DEBUG)) && (tester->GetModeVarBool(VERBOSE_MODE))) {
		TraceMessage (message,TypeID,"DPC Checker Test");
	} // TypeID

} // ShowTraceMessage

void Dlog_OFF (BOOL On)
{
	if (On) {
		if (!tester->GetModeVarBool (VERBOSE_MODE))
			tester->DLogMode(DLOG_MODE_OFF);
	}
	else {
		if (!tester->GetModeVarBool (VERBOSE_MODE))
			tester->DLogMode(DLOG_MODE_IMMEDIATE);
	}
}

void dd_init (void)
{
	// Assert sysnchronous clear
//		ddp->Reset();

	// Set up the levels, delays and formats
		delay_func_setup(); 				// set the clocks and delays
		level_func_setup(); 				// set the drive, compare, load levels
		ddp->Format (OUTPUTS, DDP_NRZ); 	// set non-return to zero format
	
	// Disable keepalive
		ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
		ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
		ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
   
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearAFR (ALLPINS);

	ddp->ClearUserPinControl (OUTPUTS);
} // dd_init

void fedex_init( int slot )
{
 int	fedex_device;
 int	vernier_min = 0x0, 
		vernier_max = 0x4c;

	// Init FEDEX gate array max vernier
	for (fedex_device = 0; fedex_device <= 3; fedex_device++) {
			SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MIN, vernier_min);
			SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MAX, vernier_max);
	} //for fedex_device
} // fedex_init

void hram_init (int slot, int num_locations)
{
 short int	address,hist_reg;

	// write F's in num_locations
		// Get cpu access and disable auto-inc address 
			SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0001 );

		for (address = OEM_16_NULL; address <= (num_locations-1); address++) {
			SETREG ( dpc, slot, DPC_HRAM_ADDR, address );
			for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) 
				SETREG (dpc, slot, hist_reg, 0xFFFF);
		} // for address
 
	ddp->HRAMSetup (DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
	ddp->HRAMTriggerCycle (0);

	// Disable CPU access to hram and enable auto-inc
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x2 );
} // hram_init
