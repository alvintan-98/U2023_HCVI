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
// | Software Module Name  :	DPCTsettest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_tset_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to switch timing sets (Tsets) on-the-fly 
// |				for all 16 timing sets.  The test drives and compares data in cycle pairs.  
// |				The cycle period duration (T0) for the 1st period is 8 master clock periods.  
// |				Each additional cycle period duration has 8 additional master clock periods 
// |				added to the previous one, resulting in cycle periods as follows:
// |					8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112 120, 128
// |
// |				The test is performed as a 2 step process.
// |					1) Verify all channels pass for all timing sets.
// |					2) Verify all channels fail for all timing sets.
// |
// |				Each channel is verified against itself through the use of timing sets and the ability
// |				to drive data from period N into period N+1.  The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				The accumulated fail register (AFR) and the accumulated fail latch (AFL),
// |				are verified.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void tset_setup ();


CCV_STATE DPCTsettest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Timing Set");

 BOOL			accumulated_fail_latch;
 char			buff[128];
 char			test_name_buff[128];
 unsigned short failed_channels[1];
 CCV_STATE      test_status     = CCV_PASSED;
 BOOL           testPassed      = TRUE;
 int            channel = 0;
 int            num_fails;

	// Load the pattern file 
		const char *patPath = tester->GetFilePath(TSET_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

	// Init the dynamic digital system
		dd_init();
	
	// Set the timing set delays and periods
		tset_setup ();

	// Test all channels "pass"
		tester->DLogTestMessage(0, "  DPC TSet Pass Test");
		sprintf (test_name_buff, "DPC TSet Pass Test");

    // Run the pattern at the "pass" label.  All channels should pass
        safe_burst ("pass", PATTERN_BURST_TIME_OUT);

    // Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
        accumulated_fail_latch = ddp->ReadAFL();
        ddp->ReadAFR (AFRPINS, failed_channels);
        num_fails = ddp->HRAMNumberFailures();

        sprintf (buff, "Accumulated Fail Latch (AFL)"); 
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, channel);

        sprintf (buff, "Accumulated Fail Register (AFR)");
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, channel);

        sprintf (buff, "Number of Failures"); 
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, num_fails, 
                           0, 0, U_INT, buff, slot, channel);

		if ( !testPassed) {
			test_status = CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}


	// Test all channels "fail"
		tester->DLogTestMessage(0, "  DPC TSet Fail Test");
		sprintf (test_name_buff, "DPC TSet Fail Test");

		testPassed = TRUE;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

    // Run the pattern at the "pass" label.  All channels should pass
        safe_burst ("fail", PATTERN_BURST_TIME_OUT);

    // Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
        accumulated_fail_latch = ddp->ReadAFL();
        ddp->ReadAFR (AFRPINS, failed_channels);
        num_fails = ddp->HRAMNumberFailures();

        sprintf (buff, "Accumulated Fail Latch (AFL)"); 
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, accumulated_fail_latch, 
                           TRUE, TRUE, U_INT, buff, slot, channel);

        sprintf (buff, "Accumulated Fail Register (AFR)");
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, failed_channels[0], 
                           0xFFFF, 0xFFFF, U_HEX16, buff, slot, channel);

        sprintf (buff, "Number of Failures"); 
        testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, num_fails, 
                           64, 64, U_INT, buff, slot, channel);

		if ( !testPassed) {
			test_status = CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Clean up 	  
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		patPath = tester->GetFilePath(TSET_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return test_status;
} // DPCTsettest

void tset_setup ()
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
	//				   T0					   T0											   T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_______
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|__________
	// Compare_Window _______|~~|________________________________________________________________
	//
	// Tset2 Compare Period
	// Driver_En   ______________________|~~|____________________________________________|~~|____
	// Drive_Data  ______________________|~~|____________________________________________|~~|____
	// Compare_Window __________|~~|____________________________________________|~~|_________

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
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*3-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset1 period + tset2 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*3-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = tset2 period -2 mclk's, width = 1mclk's; stop = tset2 period -1 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*2-2), (1/MCLK_FREQ)*(c0_mclks*2-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset2 period -2 mclk's, width = 1mclk's; stop = tset2 period -1 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*2-2), (1/MCLK_FREQ)*(c0_mclks*2-1),CAL_AC_FLAG);
		// Compare Window: start = tset2 period -5 mclk's, width = 1mclk's; stop = tset2 period -4 mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*2-5), (1/MCLK_FREQ)*(c0_mclks*2-4),CAL_AC_FLAG);

	// Set up Drive period with TSET 3
		// Drive Enable Window: start = 0ns, stop = (tset3 period + tset4 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*7-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset3 period + tset4 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*7-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 4
		// Drive Enable Window: start = tset4 period -2 mclk's, width = 1mclk's; stop = tset4 period -1 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*4-2), (1/MCLK_FREQ)*(c0_mclks*4-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset4 period -2 mclk's, width = 1mclk's; stop = tset4 period -1 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*4-2), (1/MCLK_FREQ)*(c0_mclks*4-1),CAL_AC_FLAG);
		// Compare Window: start = tset4 period -5 mclk's, width = 1mclk's; stop = tset4 period -4 mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*4-5), (1/MCLK_FREQ)*(c0_mclks*4-4),CAL_AC_FLAG);

	// Set up Drive period with TSET 5
		// Drive Enable Window: start = 0ns, stop = (tset5 period + tset6 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*11-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset5 period + tset6 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*11-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET5, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 6
		// Drive Enable Window: start = tset6 period -2 mclk's, width = 1mclk's; stop = tset6 period -1 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*6-2), (1/MCLK_FREQ)*(c0_mclks*6-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset6 period -2 mclk's, width = 1mclk's; stop = tset6 period -1 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*6-2), (1/MCLK_FREQ)*(c0_mclks*6-1),CAL_AC_FLAG);
		// Compare Window: start = tset6 period -5 mclk's, width = 1mclk's; stop = tset6 period -4 mclk's
			ddp->Delays (ALLPINS, TSET6, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*6-5), (1/MCLK_FREQ)*(c0_mclks*6-4),CAL_AC_FLAG);

	// Set up Drive period with TSET 7
		// Drive Enable Window: start = 0ns, stop = (tset7 period + tset8 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*15-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset7 period + tset8 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*15-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET7, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 8
		// Drive Enable Window: start = tset8 period -2 mclk's, width = 1mclk's; stop = tset8 period -1 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*8-2), (1/MCLK_FREQ)*(c0_mclks*8-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset8 period -2 mclk's, width = 1mclk's; stop = tset8 period -1 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*8-2), (1/MCLK_FREQ)*(c0_mclks*8-1),CAL_AC_FLAG);
		// Compare Window: start = tset8 period -5 mclk's, width = 1mclk's; stop = tset8 period -4 mclk's
			ddp->Delays (ALLPINS, TSET8, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*8-5), (1/MCLK_FREQ)*(c0_mclks*8-4),CAL_AC_FLAG);
	
	// Set up Drive period with TSET 9
		// Drive Enable Window: start = 0ns, stop = (tset9 period + tset10 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*19-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset9 period + tset10 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*19-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET9, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 10
		// Drive Enable Window: start = tset10 period -2 mclk's, width = 1mclk's; stop = tset10 period -1 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*10-2), (1/MCLK_FREQ)*(c0_mclks*10-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset10 period -2 mclk's, width = 1mclk's; stop = tset10 period -1 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*10-2), (1/MCLK_FREQ)*(c0_mclks*10-1),CAL_AC_FLAG);
		// Compare Window: start = tset10 period -5 mclk's, width = 1mclk's; stop = tset10 period -4 mclk's
			ddp->Delays (ALLPINS, TSET10, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*10-5), (1/MCLK_FREQ)*(c0_mclks*10-4),CAL_AC_FLAG);

	// Set up Drive period with TSET 11
		// Drive Enable Window: start = 0ns, stop = (tset11 period + tset12 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*23-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset11 period + tset12 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*23-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET11, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 12
		// Drive Enable Window: start = tset2 period -12 mclk's, width = 1mclk's; stop = tset12 period -1 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*12-2), (1/MCLK_FREQ)*(c0_mclks*12-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset12 period -2 mclk's, width = 1mclk's; stop = tset12 period -1 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*12-2), (1/MCLK_FREQ)*(c0_mclks*12-1),CAL_AC_FLAG);
		// Compare Window: start = tset12 period -5 mclk's, width = 1mclk's; stop = tset12 period -4 mclk's
			ddp->Delays (ALLPINS, TSET12, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*12-5), (1/MCLK_FREQ)*(c0_mclks*12-4),CAL_AC_FLAG);
	
	// Set up Drive period with TSET 13
		// Drive Enable Window: start = 0ns, stop = (tset13 period + tset14 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*27-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset13 period + tset14 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*27-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET13, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 14
		// Drive Enable Window: start = tset14 period -2 mclk's, width = 1mclk's; stop = tset14 period -1 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*14-2), (1/MCLK_FREQ)*(c0_mclks*14-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset14 period -2 mclk's, width = 1mclk's; stop = tset14 period -1 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*14-2), (1/MCLK_FREQ)*(c0_mclks*14-1),CAL_AC_FLAG);
		// Compare Window: start = tset14 period -5 mclk's, width = 1mclk's; stop = tset14 period -4 mclk's
			ddp->Delays (ALLPINS, TSET14, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*14-5), (1/MCLK_FREQ)*(c0_mclks*14-4),CAL_AC_FLAG);
	
	// Set up Drive period with TSET 15
		// Drive Enable Window: start = 0ns, stop = (tset15 period + tset16 period) -2 mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*(c0_mclks*31-2),CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, stop = (tset15 period + tset16 period) -3 mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*(c0_mclks*31-3),CAL_AC_FLAG);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET15, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);

	// Set up Compare period with TSET 16
		// Drive Enable Window: start = tset16 period -2 mclk's, width = 1mclk's; stop = tset16 period -1 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_HIZ, (1/MCLK_FREQ)*(c0_mclks*16-2), (1/MCLK_FREQ)*(c0_mclks*16-1),CAL_AC_FLAG);
		// Drive Data Window:	start = tset16 period -2 mclk's, width = 1mclk's; stop = tset16 period -1 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_DRIVE,   (1/MCLK_FREQ)*(c0_mclks*16-2), (1/MCLK_FREQ)*(c0_mclks*16-1),CAL_AC_FLAG);
		// Compare Window: start = tset16 period -5 mclk's, width = 1mclk's; stop = tset16 period -4 mclk's
			ddp->Delays (ALLPINS, TSET16, DDP_COMPARE, (1/MCLK_FREQ)*(c0_mclks*16-5), (1/MCLK_FREQ)*(c0_mclks*16-4),CAL_AC_FLAG);

	return;
} // tset_setup

