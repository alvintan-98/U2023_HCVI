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
// | Software Module Name  :	DPCEdgeplacementtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_edge_placement_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to place edges across cycle 
// |				boundaries by driving and comparing into period 3.  The test is 
// |				performed as a 2 step process.
// |					1) Bursts a pattern and expects no fails.
// |					2) Bursts a pattern and expects fails.
// |
// |				Each channel is verfied against itself thru the use of timing sets and the ability
// |				to drive data from period N into period N+1.  The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				In each step, the accumulated fail register (AFR) and the accumulated fail latch (AFL),
// |				are verified.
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

// Local Utilities
	void delay_edge_placement_setup (void);
	void DPCEdgeplacetestCleanUp ( void );

int DPCEdgeplacetest (int slot, int dlogNumber)
{
 BOOL			test_failed = false;
 BOOL			int_test_failed = false;
 BOOL			accumulated_fail_latch;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short failed_channels[2];
 int			num_fails;


	sprintf (buff, "DPC Edge Placement Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_EDGE_PLACE_TEST)) {
		sprintf (buff,"...DPC Edge Placement Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Edge Placement Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(EDGE_PLACEMENT_PATTERN_NAME));
		ddp->PatternLoad (buff,DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();

	// Set up the levels, delays and init
		delay_edge_placement_setup();

	// Verify edges can be placed in 4 periods without fail 
		sprintf (buff, "  DPC Edge Placement Pass Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		// load the hram with F's, trigger it, and start the pattern
			hram_init (slot, 40);
			safe_burst ("start_pass_3", PATTERN_BURST_TIME_OUT);

		// read the AFL and AFR to determine errors
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1) || (num_fails != 0)) {
				int_test_failed = true;
				test_failed = true;
				sprintf (buff, "    Edge Placement Pass Test FAILED"); 
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff, "      AFL = 0x%x AFR = 0x%.4X Expected = 0x0000: Num fails Expected = 0, got %d", accumulated_fail_latch, failed_channels[0], num_fails);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch

		if (int_test_failed == TRUE) {
			tester->SetFailed();
			sprintf (buff, "  ...DPC Edge Placement Pass Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed
		else {
			sprintf (buff, "  ...DPC Edge Placement Pass Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Edge Placement Pass Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Verify edges can be placed in 4 periods but force fails on all channels	
		sprintf (buff, "  DPC Edge Placement Fail Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
		int_test_failed = false;
		ddp->ClearFails(); 
		ddp->ClearAFR (ALLPINS);

		// load the hram with F's, trigger it, and start the pattern
			hram_init (slot, 40);
			safe_burst ("start_fail_3", PATTERN_BURST_TIME_OUT);

		// read the AFL and AFR to determine errors
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch != TRUE) || (failed_channels[0] != 0xFFFF ) || (num_fails != 16)) {
				int_test_failed = true;
				test_failed = true;
				sprintf (buff, "    Edge Placement Fail Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG );
				sprintf (buff, "      AFL = 0x%x AFR = 0x%.4X Expected = 0xFFFF: Num fails Expected = 16, got %d", accumulated_fail_latch, failed_channels[0],num_fails);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG );
			} // if accumulated_fail_latch

		if (int_test_failed == TRUE){
			tester->SetFailed();
			sprintf (buff, "  ...DPC Edge Placement Fail Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed
		else {
			sprintf (buff, "  ...DPC Edge Placement Fail Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Edge Placement Fail Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up
		sprintf(buff, GetFilePath(EDGE_PLACEMENT_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Edge Placement Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Edge Placement Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Edge Placement Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCEdgeplacetest

void delay_edge_placement_setup (void)
{

 int	rc, 
		i, 
		timeset;
 char	*Tsetname[4] = {"Tset1", "Tset2", "Tset3", "Tset4"};

	/////////////////////////////////////////////////////////////////////////////
	// Since each driver is connected directly to its comparator, We can test a 
	// driver to it's own comparator by setting up the test pattern to drive for 
	// 2 periods while we compare on the second period. 
	//	
	// To do this, we must keep the driver "on" for 2 periods during 
	// all odd periods (1, 3) and compare on all even periods (2, 4) 
	// using another tset.	During the compare period, we must set the driver enable 
	// time after the compare window because the driver will tri-state at the driver 
	// enable time during the compare period.
	//
	//											mclk counts
	// for tset = 1, 3					  tset 1,  3	   tset 2,	4
	//	 drenchx = 15+(tset*8)			   // 15, 23		:  12, 20
	//	 drdischx = 20+(tset*8) 		   // 20, 28		:  13, 21
	//	 drstartrisingchx = 15+(tset*8)    // 15, 23		:  12, 20
	//	 drstartfallingchx = 15+(tset*8)   // 15, 23		:  12, 20
	//	 drendrisingchx = 20+(tset*8)	   // 20, 28		:  13, 21
	//	 drendfallingchx = 20+(tset*8)	   // 20, 28		:  13, 21
	//	 compstartchx = 110+(tset*8)	   //110, 118		:  10, 18
	//	 compendchx =  120+(tset*8) 	   //120, 128		:  11, 19 
	// 4 timing sets will be used to verify edge placement across period boundaries.  
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0					   T0					   T0					   T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |
	//
	// Tset1 Drive Period  
	// Driver_En   _________________________________________________|~~~~~~~~~~~~~~|____________
	// Drive_Data  _________________________________________________|~~~~~~~~~~~~~~|____________
	// Compare_Window __________________________________________________________________________
	//
	// Tset2 Compare Period  
	// Driver_En   ________________________________________________________________|~~|____________
	// Drive_Data  ________________________________________________________________|~~|____________
	// Compare_Window _______________________________________________________|~~|_______________
	//

		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// timing set up to verify data between drive start and end time
		i = 0;
		for (timeset = 0; timeset <= 3; timeset = timeset + 2) 
		{
			rc = ddp->C0Clock (Tsetname[timeset], 8);				// Set C0 = 8 mclk's
			rc = ddp->T0Clock (Tsetname[timeset], 1); 
			rc = ddp->C0Clock (Tsetname[timeset+1], 8); 			// Set C0 = 8 mclk's
			rc = ddp->T0Clock (Tsetname[timeset+1], 1); 

			// Set up Drive period with Tset 1, 3
				// Drive Enable Window:   start = 15, 23 mclk's; stop = 20, 28 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset], DDP_HIZ,		(15+(i*8))*(1/MCLK_FREQ), (20+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 15, 20
				// Drive Data Window:	start = 15, 23 mclk's; stop = 20, 28 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset], DDP_DRIVE,	(15+(i*8))*(1/MCLK_FREQ), (20+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 15, 20
				// Compare Window: start = 110, 118 mclk's; stop = 120, 128 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset], DDP_COMPARE,	(110+(i*8))*(1/MCLK_FREQ), (120+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 110, 120

			// Set up Compare period with Tset 2, 4
				// Drive Enable Window:   start = 12, 20 mclk's; stop = 13, 21 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset+1], DDP_HIZ,		(12+(i*8))*(1/MCLK_FREQ), (13+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 12, 13
				// Drive Data Window:	start = 12, 20 mclk's; stop = 13, 21 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset+1], DDP_DRIVE,		(12+(i*8))*(1/MCLK_FREQ), (13+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 12, 13
				// Compare Window: start = 10, 18 mclk's; stop = 11, 19 mclk's
					rc = ddp->Delays (ALLPINS, Tsetname[timeset+1], DDP_COMPARE,	(10+(i*8))*(1/MCLK_FREQ), (11+(i*8))*(1/MCLK_FREQ),CAL_AC_FLAG);	// was 10, 11
			i++;
		} // for timeset
} // delay_edge_placement_setup


void DPCEdgeplacetestCleanUp ( void )
{
 char	buff[128];

	ddp->ForceIdle();
	ddp->ClearFails(); 
	ddp->ClearAFR (ALLPINS);
	ddp->ClearRelays();
	sprintf(buff, GetFilePath(EDGE_PLACEMENT_PATTERN_NAME));
	ddp->PatternUnLoad (buff);
} // DPCEdgeplacetestCleanUp