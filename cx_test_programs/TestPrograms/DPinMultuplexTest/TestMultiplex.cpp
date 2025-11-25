/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "MSVSDefs.h"
#include "StdAfx.h"
#include "TestExecApi.h"

#include "DPinMultuplexTest.h"
#include "Extern.h"
#include <sys/timeb.h>

#ifndef WIN32
	#include "DLog.h"
#endif

// Local Utilities
void multiplex_setup ();
void level_func_setup (void);
void delay_func_setup (void);
void dd_init (void);
void hram_init (int slot, int num_locations);
void safe_burst( char *label, double maxtime );
void tset_setup ( void );

extern "C" TESTAPP_API void TestMultiplex ( void )
{
  char				buff[128],slot_num_buff[16];
  short				i,j;
  unsigned short	failed_channels[1],limit_low=0x0000,limit_high=0x0000;
  int				Slot,num_fails,mode;
  BOOL				accumulated_fail_latch;

	ddp->Init ();
	// Find if there is a dpc in the system
	if (dpc_count == 0) {
		tester->DLog(AUTONUM,"NO DPC FOUND","TEST ABORTED");
		return;
	}
	// Work with the first board found
	for (i = 2;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			if (ddp->MapPinCard(i + 1, i )) {
				sprintf (buff, "MapPinCard Error Slot %d",i);
				tester->DLog (AUTONUM, "DSQ Checker", buff);
				return;
			}
			else {
				for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
					if (ddp->MapDUTPin( j , i, j )) {
						sprintf (buff, "MapDUTPin Error Pin %d",i+1);
						tester->DLog (AUTONUM, "DSQ Checker", buff);
						return;
					}
				}
				break;
			}
		}
	}
	Slot = i;
	ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);
	sprintf (buff,"Rev. %s START",DPINMULTIPLEXTESTREV);
	tester->DLog (0,"TestMultiplex",buff);
// DEBUG
	ddp->ForceIdle ();
	sprintf(buff, GetFilePath(MUXED_PATTERN_NAME));
	ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM );	//DDP_PATTERN_LOAD_SVM
	ddp->PatternCurrent( buff);
	dd_init();
	multiplex_setup ();
//	safe_burst ("pass", PATTERN_BURST_TIME_OUT);
// DEBUG
	// Load the Multiplex pattern test micro-code
//	multiplex_setup ();
	// Run the pattern at the "start" label.	All channels should pass
	safe_burst ("start", PATTERN_BURST_TIME_OUT);
	accumulated_fail_latch = ddp->ReadAFL();
	ddp->ReadAFR ("AFRpins", failed_channels);
	num_fails = ddp->HRAMNumberFailures();

	if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
		tester->SetFailed ();
		tester->DLog (AUTONUM,"Multiplex Test","AFR Failure");
	} // if accumulated_fail_latch
	// ReadAFR Test
	for (mode = 0; mode < 3; mode++) {
	// Run the pattern at the "start_even_X" label. Test EVEN Channels
		for (i = 0; i < 8; i ++) {
			switch (i) {
			case 0:
				if (mode == 0)
					safe_burst ("start_even_1", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_1", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_1", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0001;
				break;
			case 1:
				if (mode == 0)
					safe_burst ("start_even_2", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_2", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_2", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0002;
				break;
			case 2:
				if (mode == 0)
					safe_burst ("start_even_4", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_4", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_4", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0004;
				break;
			case 3:
				if (mode == 0)
					safe_burst ("start_even_8", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_8", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_8", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0008;
				break;
			case 4:
				if (mode == 0)
					safe_burst ("start_even_10", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_10", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_10", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0010;
				break;
			case 5:
				if (mode == 0)
					safe_burst ("start_even_20", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_20", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_20", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0020;
				break;
			case 6:
				if (mode == 0)
					safe_burst ("start_even_40", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_40", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_40", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0040;
				break;
			case 7:
				if (mode == 0)
					safe_burst ("start_even_80", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_80", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_80", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0080;
				break;
			default:
				break;
			}
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR ("Allpins", failed_channels);
			num_fails = ddp->HRAMNumberFailures();
	
			if ((accumulated_fail_latch == FALSE) || (num_fails == 0)) {
				sprintf (buff, "ACC. LATCH %d, NUM. FAILURES %d", accumulated_fail_latch, num_fails);
				tester->DLog (AUTONUM, "  DPC Multiplex Test FAILED", buff);
				continue;
			} // if accumulated_fail_latch
			if (mode == 0)
				sprintf (slot_num_buff, "EVEN Pins DPC in SLOT %d", Slot);
			else if (mode == 1)
				sprintf (slot_num_buff, "ODD Pins DPC in SLOT %d", Slot);
			else
				sprintf (slot_num_buff, "ALL Pins DPC in SLOT %d", Slot);
			tester->DLog (AUTONUM, "  DPC Multiplex_Test", failed_channels[0], limit_low, limit_low, U_HEX16, slot_num_buff);
			ddp->ClearAFR(ALLPINS);
		}
	}
	sprintf(buff, GetFilePath(MUXED_PATTERN_NAME));
	ddp->PatternUnLoad (buff);

	sprintf(buff, GetFilePath(UNMUXED_PATTERN_NAME));
	ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM );	//DDP_PATTERN_LOAD_SVM
	ddp->PatternCurrent( buff);
	return;
}

void multiplex_setup ()
{
// unsigned short 	reg_read;
 
	// The period and edge delays are programmed as shown below:
	//													16 1  2  3	4  5  6  7	8  9  10 11 12 13 14 15 16
	//	T0												T0												T0
	//	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|
	//
	// Tset1 Odd Channels Drive Period	
	// Driver_En	____________________________________|~~~~~~~~~~~~~~|_________________________________
	// Drive_Data	____________________________________|~~~~~~~~~~~~~~|_________________________________
	// Compare_Window ________________________________________|~~|_______________________________________
	//
	// Tset1 Even Channels Drive Period  
	// Driver_En	___________________________________________________|~~~~~~~~~~~~~~|
	// Drive_Data	___________________________________________________|~~~~~~~~~~~~~~|__________________
	// Compare_Window _______________________________________________________|~~|________________________
	//
	// Tset2 Odd Channels Drive Period	
	// Driver_En	________________________________________________________________________|~~|_________
	// Drive_Data	________________________________________________________________________|~~|_________
	// Compare_Window ___________________________________________|~~|____________________________________
	//
	// Tset2 Even Channels Drive Period  
	// Driver_En	________________________________________________________________________|~~|_________
	// Drive_Data	________________________________________________________________________|~~|_________
	// Compare_Window __________________________________________________________|~~|_____________________
	//

	// Initialize the DDsystem
	ddp->C0Clock (TSET1, 16);				// Set C0 = 16 mclk periods
	ddp->T0Clock (TSET1, 1);				// Set T0 = 16 mclk periods
	ddp->C0Clock (TSET2, 16);				// Set C0 = 16 mclk periods
	ddp->T0Clock (TSET2, 1);				// Set T0 = 16 mclk periods
	ddp->Format (OUTPUTS, DDP_NRZ); 		// set NRZ format

	// 1/MCLK_FREQ = T0/T0Divisor, T0 = 16 ticks, T0/2 = 8 ticks
	// Set up timing system.  Drive beginning at N+1 and compare in N+1

	// Drive Enable Window: 	start = 16 mclk's, width = 5 mclk's; stop = 21 mclk's
	ddp->Delays (ODD, TSET1, DDP_HIZ,		(1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,false);
	// Drive Data Window:		start = 16 mclk, width = 5 mclk's; stop = 21 mclk's
	ddp->Delays (ODD, TSET1, DDP_DRIVE, (1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,false);
	// Compare Window: start = 18 mclk's, width = 1 mclk; stop = 19 mclk's
	ddp->Delays (ODD, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*18, (1/MCLK_FREQ)*19,false);

	// Drive Enable Window:   start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
	// OR start = t_start + T0/2 and stop = t_stop + T0/2, i.e. 21 = 8 + 13 ticks etc.
	ddp->Delays (EVEN, TSET1, DDP_HIZ,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,false);
	// Drive Data Window:	start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
	ddp->Delays (EVEN, TSET1, DDP_DRIVE,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,false);
	// Compare Window: start = 23 mclk's, width = 1 mclk; stop = 24 mclk's
	ddp->Delays (EVEN, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*15, (1/MCLK_FREQ)*16,false);
	// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (ODD, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,false);
	// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (ODD, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,false);
	// Compare Window: start = 3 mclk's, width = 1 mclk; stop = 4 mclk's
	ddp->Delays (ODD, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,false);
	// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (EVEN, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,false);
	// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (EVEN, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,false);
	// Compare Window: start = 8 mclk's, width = 1 mclk; stop = 9 mclk's
	ddp->Delays (EVEN, TSET2, DDP_COMPARE, 0.0, ((1/MCLK_FREQ)*1),false);
	
	ddp->SetPatternPinControl (OUTPUTS, DDP_DATA_LOW);
	ddp->SetPatternPinControl (OUTPUTS, DDP_DRIVER_ON);

	return;
} // multiplex_setup

void dd_init (void)
{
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
	ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*12,false);
	// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
	ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7,false);
	// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
	ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,false);	// remove the strobe
	// Set up Compare period with TSET 2
	// Drive Enable Window: start = 5mclk's, width = 1mclk's; stop = 6mclk's
	ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,false);
	// Drive Data Window:	start = 5mclk's, width = 1mclk's; stop = 6mclk's
	ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,false);
	// Compare Window: start = 3mclk's, width = 1mclk's; stop = 4mclk's
	ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,false);
																									 
} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
	ddp->SetRef (INPUTS,  DDP_VIL, 0.0, false);	// driver low level
	ddp->SetRef (INPUTS,  DDP_VIH, 4.0, false);	// driver high level
	ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, false);	// comparator low level was 1.5
	ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, false);	// comparator high level

	// Set sink, source, and commutate reference levels
	ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3, false);	// 4mA sink current
	ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3, false);	// 4mA source current
	ddp->SetRef (OUTPUTS, DDP_VC,  2.0,  false);	// 2.0 commutate voltage

	// Set slew reference levels
	ddp->SetRef (OUTPUTS, DDP_VS,4, false);
} // level_func_setup

void hram_init (int slot, int num_locations)
{
 short int	address,hist_reg;

	// write F's in num_locations
	// Get cpu access and disable auto-inc address 
	SETDPCREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0001 );

	for (address = OEM_16_NULL; address <= (num_locations-1); address++) {
		SETDPCREG ( dpc, slot, DPC_HRAM_ADDR, address );
		for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) 
			SETDPCREG (dpc, slot, hist_reg, 0xFFFF);
	} // for address
 
	ddp->HRAMSetup (DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
	ddp->HRAMTriggerCycle (0);

	// Disable CPU access to hram and enable auto-inc
	SETDPCREG ( dpc, slot, DPC_HRAM_CONTROL, 0x2 );
} // hram_init

void safe_burst( char *label, double maxtime )
{
 BOOL		bursting = true;
 double		start,time_diff;
 struct		timeb timebuffer;

	ddp->BurstEnableAt( label );
	ftime( &timebuffer );
	start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
	time_diff = start + PATTERN_BURST_TIME_OUT;
	while ((bursting) && (start <= time_diff) )
	{
		bursting = ddp->BurstInProgress(0);
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
	} // while bursting
	ddp->ForceIdle();
} // safe_burst

void tset_setup ( void )
{
 int				c0_mclks = 8;

	// Set up the C0 and T0 clock periods
		ddp->C0Clock (TSET1,  c0_mclks* 1); 	// Set C0 =   8 mclk periods
		ddp->C0Clock (TSET2,  c0_mclks* 2); 	// Set C0 =  16 mclk periods
		ddp->C0Clock (TSET3,  c0_mclks* 3); 	// Set C0 =  24 mclk periods
		ddp->C0Clock (TSET4,  c0_mclks* 4); 	// Set C0 =  32 mclk periods
		ddp->C0Clock (TSET5,  c0_mclks* 5); 	// Set C0 =  40 mclk periods
		ddp->C0Clock (TSET6,  c0_mclks* 6); 	// Set C0 =  48 mclk periods
		ddp->C0Clock (TSET7,  c0_mclks* 7); 	// Set C0 =  56 mclk periods
		ddp->C0Clock (TSET8,  c0_mclks* 8); 	// Set C0 =  64 mclk periods
		ddp->C0Clock (TSET9,  c0_mclks* 9); 	// Set C0 =  72 mclk periods
		ddp->C0Clock (TSET10, c0_mclks*10); 	// Set C0 =  80 mclk periods
		ddp->C0Clock (TSET11, c0_mclks*11); 	// Set C0 =  88 mclk periods
		ddp->C0Clock (TSET12, c0_mclks*12); 	// Set C0 =  96 mclk periods
		ddp->C0Clock (TSET13, c0_mclks*13); 	// Set C0 = 104 mclk periods
		ddp->C0Clock (TSET14, c0_mclks*14); 	// Set C0 = 112 mclk periods
		ddp->C0Clock (TSET15, c0_mclks*15); 	// Set C0 = 120 mclk periods
		ddp->C0Clock (TSET16, c0_mclks*16); 	// Set C0 = 128 mclk periods

		ddp->T0Clock (TSET1,  1);				// Set T0 =   8 mclk periods
		ddp->T0Clock (TSET2,  1);				// Set T0 =  16 mclk periods
		ddp->T0Clock (TSET3,  1);				// Set T0 =  24 mclk periods
		ddp->T0Clock (TSET4,  1);				// Set T0 =  32 mclk periods
		ddp->T0Clock (TSET5,  1);				// Set T0 =  40 mclk periods
		ddp->T0Clock (TSET6,  1);				// Set T0 =  48 mclk periods
		ddp->T0Clock (TSET7,  1);				// Set T0 =  56 mclk periods
		ddp->T0Clock (TSET8,  1);				// Set T0 =  64 mclk periods
		ddp->T0Clock (TSET9,  1);				// Set T0 =  72 mclk periods
		ddp->T0Clock (TSET10, 1);				// Set T0 =  80 mclk periods
		ddp->T0Clock (TSET11, 1);				// Set T0 =  88 mclk periods
		ddp->T0Clock (TSET12, 1);				// Set T0 =  96 mclk periods
		ddp->T0Clock (TSET13, 1);				// Set T0 = 104 mclk periods
		ddp->T0Clock (TSET14, 1);				// Set T0 = 112 mclk periods
		ddp->T0Clock (TSET15, 1);				// Set T0 = 120 mclk periods
		ddp->T0Clock (TSET16, 1);				// Set T0 = 128 mclk periods

	ddp->Format (OUTPUTS, DDP_NRZ); 		// set NRZ format

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, stop = (tset1 period + tset2 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*3-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset1 period + tset2 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*3-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = tset2 period -2 mclk's, width = 1mclk's; stop = tset2 period -1 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*2-2), (1/MCLK_FREQ)*(c0_mclks*2-1),false);
		// Drive Data Window:	start = tset2 period -2 mclk's, width = 1mclk's; stop = tset2 period -1 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*2-2), (1/MCLK_FREQ)*(c0_mclks*2-1),false);
		// Compare Window: start = tset2 period -5 mclk's, width = 1mclk's; stop = tset2 period -4 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*2-5), (1/MCLK_FREQ)*(c0_mclks*2-4),false);

	// Set up Drive period with TSET 3
		// Drive Enable Window: start = 0ns, stop = (tset3 period + tset4 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*7-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset3 period + tset4 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*7-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 4
		// Drive Enable Window: start = tset4 period -2 mclk's, width = 1mclk's; stop = tset4 period -1 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*4-2), (1/MCLK_FREQ)*(c0_mclks*4-1),false);
		// Drive Data Window:	start = tset4 period -2 mclk's, width = 1mclk's; stop = tset4 period -1 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*4-2), (1/MCLK_FREQ)*(c0_mclks*4-1),false);
		// Compare Window: start = tset4 period -5 mclk's, width = 1mclk's; stop = tset4 period -4 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*4-5), (1/MCLK_FREQ)*(c0_mclks*4-4),false);

	// Set up Drive period with TSET 5
		// Drive Enable Window: start = 0ns, stop = (tset5 period + tset6 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*11-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset5 period + tset6 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*11-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 6
		// Drive Enable Window: start = tset6 period -2 mclk's, width = 1mclk's; stop = tset6 period -1 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*6-2), (1/MCLK_FREQ)*(c0_mclks*6-1),false);
		// Drive Data Window:	start = tset6 period -2 mclk's, width = 1mclk's; stop = tset6 period -1 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*6-2), (1/MCLK_FREQ)*(c0_mclks*6-1),false);
		// Compare Window: start = tset6 period -5 mclk's, width = 1mclk's; stop = tset6 period -4 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*6-5), (1/MCLK_FREQ)*(c0_mclks*6-4),false);

	// Set up Drive period with TSET 7
		// Drive Enable Window: start = 0ns, stop = (tset7 period + tset8 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*15-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset7 period + tset8 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*15-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 8
		// Drive Enable Window: start = tset8 period -2 mclk's, width = 1mclk's; stop = tset8 period -1 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*8-2), (1/MCLK_FREQ)*(c0_mclks*8-1),false);
		// Drive Data Window:	start = tset8 period -2 mclk's, width = 1mclk's; stop = tset8 period -1 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*8-2), (1/MCLK_FREQ)*(c0_mclks*8-1),false);
		// Compare Window: start = tset8 period -5 mclk's, width = 1mclk's; stop = tset8 period -4 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*8-5), (1/MCLK_FREQ)*(c0_mclks*8-4),false);
	
	// Set up Drive period with TSET 9
		// Drive Enable Window: start = 0ns, stop = (tset9 period + tset10 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*19-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset9 period + tset10 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*19-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 10
		// Drive Enable Window: start = tset10 period -2 mclk's, width = 1mclk's; stop = tset10 period -1 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*10-2), (1/MCLK_FREQ)*(c0_mclks*10-1),false);
		// Drive Data Window:	start = tset10 period -2 mclk's, width = 1mclk's; stop = tset10 period -1 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*10-2), (1/MCLK_FREQ)*(c0_mclks*10-1),false);
		// Compare Window: start = tset10 period -5 mclk's, width = 1mclk's; stop = tset10 period -4 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*10-5), (1/MCLK_FREQ)*(c0_mclks*10-4),false);

	// Set up Drive period with TSET 11
		// Drive Enable Window: start = 0ns, stop = (tset11 period + tset12 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*23-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset11 period + tset12 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*23-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 12
		// Drive Enable Window: start = tset2 period -12 mclk's, width = 1mclk's; stop = tset12 period -1 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*12-2), (1/MCLK_FREQ)*(c0_mclks*12-1),false);
		// Drive Data Window:	start = tset12 period -2 mclk's, width = 1mclk's; stop = tset12 period -1 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*12-2), (1/MCLK_FREQ)*(c0_mclks*12-1),false);
		// Compare Window: start = tset12 period -5 mclk's, width = 1mclk's; stop = tset12 period -4 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*12-5), (1/MCLK_FREQ)*(c0_mclks*12-4),false);
	
	// Set up Drive period with TSET 13
		// Drive Enable Window: start = 0ns, stop = (tset13 period + tset14 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*27-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset13 period + tset14 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*27-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 14
		// Drive Enable Window: start = tset14 period -2 mclk's, width = 1mclk's; stop = tset14 period -1 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*14-2), (1/MCLK_FREQ)*(c0_mclks*14-1),false);
		// Drive Data Window:	start = tset14 period -2 mclk's, width = 1mclk's; stop = tset14 period -1 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*14-2), (1/MCLK_FREQ)*(c0_mclks*14-1),false);
		// Compare Window: start = tset14 period -5 mclk's, width = 1mclk's; stop = tset14 period -4 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*14-5), (1/MCLK_FREQ)*(c0_mclks*14-4),false);
	
	// Set up Drive period with TSET 15
		// Drive Enable Window: start = 0ns, stop = (tset15 period + tset16 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*31-2),false);
		// Drive Data Window:	start = 1mclk, stop = (tset15 period + tset16 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*31-3),false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);

	// Set up Compare period with TSET 16
		// Drive Enable Window: start = tset16 period -2 mclk's, width = 1mclk's; stop = tset16 period -1 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*16-2), (1/MCLK_FREQ)*(c0_mclks*16-1),false);
		// Drive Data Window:	start = tset16 period -2 mclk's, width = 1mclk's; stop = tset16 period -1 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*16-2), (1/MCLK_FREQ)*(c0_mclks*16-1),false);
		// Compare Window: start = tset16 period -5 mclk's, width = 1mclk's; stop = tset16 period -4 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*16-5), (1/MCLK_FREQ)*(c0_mclks*16-4),false);

	return;
} // tset_setup
