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
// | Software Module Name  :	DPCFormattest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_format_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to produce all formats on each channel.
// |				The following formats are verfied:
// |					DDP_NRZ, DDP_NRZC,
// |					DDP_RZ, DDP_RZC,
// |					DDP_RO, DDP_ROC,
// |					DDP_CLK, DDP_CLKC,
// |					DDP_HI, DDP_LO,
// |					DDP_MAN, DDP_MANC,
// |					DDP_CLKE, DDP_CLKEC
// |					DDOFF
// |
// |				The test is performed as a 2 step process.
// |					1) Verify the format for each channel before the drive end edge.
// |					2) Verify the format for each channel after the drive end edge.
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
	void delay_format_setup (void);

int DPCFormattest (int slot, int dlogNumber)
{

 // The format test will verify the following formats:	  
 //   0 = DDP_NRZ,	1 = DDP_RZ,   2 = DDP_RO,	3 = DDP_CLK,  4  = DDP_HI,	5 = DDP_MANC,  6 = DDP_CLKE, 7 = DDOFF,
 //   8 = DDP_NRZC, 9 = DDP_RZC, 10 = DDP_ROC, 11 = DDP_CLKC, 12 = DDP_LO, 13 = DDP_MAN,  14 = DDP_CLKEC

 BOOL			accumulated_fail_latch;
 BOOL			test_failed 	= false;
 BOOL			int_test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short failed_channels[2];
 int			format,
				num_fails;
	sprintf (buff,"DPC Format Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_FORMAT_TEST)) {
		sprintf (buff,"...DPC Format Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Format Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(FORMAT_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);
	// Init the dynamic digital system
		dd_init();
	// Set up the levels, delays and init
		delay_format_setup();
	// load the hram with F's and trigger it
		hram_init (slot, 40);

	// Burst the pattern based on the format and verify data BEFORE the drive end edge
		sprintf (buff,"  Format test BEFORE drive end edge...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		for (format=DDP_NRZ; format <= DDP_CLKEC; format++) {
			ddp->Format (OUTPUTS, (const DDP_FORMAT)format);
			switch (format) 
			{
				case DDP_NRZ:
				case DDP_RZ:
				case DDP_RO:
				case DDP_MANC:
					ddp->BurstEnableAt( "drive_comp_data" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					break;
				case DDP_NRZC:
				case DDP_RZC:
				case DDP_ROC:
				case DDP_MAN:
					ddp->BurstEnableAt( "drive_comp_data_n" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					break;
				case DDP_CLK:
				case DDP_HI:
				case DDP_CLKE:
					ddp->BurstEnableAt( "drive_comp_1" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					break;
				case DDP_CLKC:
				case DDP_LO:
				case DDP_CLKEC:
					ddp->BurstEnableAt( "drive_comp_0" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					break;
				case DDP_OFF:
					ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
					ddp->BurstEnableAt( "drive_off" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					ddp->ClearUserPinControl (OUTPUTS);
					break;
				default:
					ddp->BurstEnableAt( "drive_comp_data" );
					WaitmSec(300);		// burst pattern for 300ms
					ddp->ForceIdle();
					break;
			} // switch format

		// read the AFL and AFR to determine errors 
			accumulated_fail_latch = ddp->ReadAFL(); 
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					int_test_failed = true;
					test_failed = true;
					sprintf (buff,"    Format 0x%.4X before drive end edge FAILED", (const DDP_FORMAT)format );
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"      AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					if (tester->GetModeVarBool (STOP_ON_ERROR))
						return TEST_FAILED;
			} // if accumulated_fail_latch

			// load the hram with F's and trigger it	
			hram_init (slot, 40);
			ddp->ClearFails();
			ddp->ClearAFR(ALLPINS);
		} // for format

		if (int_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ... Format Test BEFORE drive end edge FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed 
		else {
			sprintf (buff,"  ... Format Test BEFORE drive end edge PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  Format Test BEFORE drive end edge");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Burst the pattern based on the format and verify data AFTER the drive end edge

		// Clean up before next test
			int_test_failed = false;

		// Burst the pattern based on the format and verify data after the drive end edge
			sprintf (buff,"  Format test AFTER drive end edge...");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

			for (format=DDP_NRZ; format <= DDP_CLKEC; format++) 
			{
				ddp->Format (OUTPUTS, (const DDP_FORMAT)format);
				switch (format) 
				{
					case DDP_NRZ: 
					case DDP_MAN:
						ddp->BurstEnableAt( "return_comp_data" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						break;
					case DDP_MANC: 
					case DDP_NRZC:
						ddp->BurstEnableAt( "return_comp_data_n" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						break;
					case DDP_RO: 
					case DDP_HI: 
					case DDP_RZC: 
					case DDP_CLKC: 
					case DDP_CLKEC:
						ddp->BurstEnableAt( "return_comp_1" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						break;
					case DDP_RZ: 
					case DDP_CLK: 
					case DDP_CLKE: 
					case DDP_ROC: 
					case DDP_LO:
						ddp->BurstEnableAt( "return_comp_0" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						break;
					case DDP_OFF:
						ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
						ddp->BurstEnableAt( "return_off" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						ddp->ClearUserPinControl (OUTPUTS);
						break;
					default:
						ddp->BurstEnableAt( "drive_comp_data" );
						WaitmSec(300);		// burst pattern for 300ms
						ddp->ForceIdle();
						break;
				} // switch

				// read the AFR to determine errors   
					accumulated_fail_latch = ddp->ReadAFL(); 
					ddp->ReadAFR (AFRPINS, failed_channels);
					num_fails = ddp->HRAMNumberFailures();

					if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
						int_test_failed = true;
						test_failed = true;
						sprintf ( buff,"    Format 0x%.4X after drive end edge FAILED", (const DDP_FORMAT)format  );
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						sprintf ( buff,"      AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					} // if accumulated_fail_latch

				ddp->ClearFails();
				ddp->ClearAFR(ALLPINS);
			} // for format

		if (int_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ... Format Test AFTER drive end edge FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed 
		else {
			sprintf (buff,"  ... Format Test AFTER drive end edge PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  Format Test AFTER drive end edge");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up
		ddp->ClearFails();
		ddp->ClearAFR (ALLPINS);
		sprintf(buff, GetFilePath(FORMAT_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Format Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Format Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Format Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCFormattest

// setup clocks and delays for a format test
void delay_format_setup (void)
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
	//					T0					 T0 				   T0
	//					|  |  |  |	|  |  |  |	|  |  |  |	|  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En	____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|____________
	// Drive_Data	____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|____________
	// Compare_Window _____|~~|____________________________________
	//
	// Tset2 Compare Period
	// Driver_En	_____________________________________|~~|______
	// Drive_Data	_____________________________________|~~|______
	// Compare_Window __________________________|~~|_______________

	// Tset3 Drive Period	
	// Driver_En	____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|____________
	// Drive_Data	____|~~~~~~~~~~~~~~|________________________
	// Compare_Window _____|~~|____________________________________
	//
	// Tset4 Compare Period
	// Driver_En	_____________________________________|~~|______
	// Drive_Data	_____________________________________|~~|______
	// Compare_Window __________________________|~~|_______________

	// Set up the clocks 
		ddp->C0Clock (TSET1, 7);				// Set C0 = 7 mclks
		ddp->C0Clock (TSET2, 7);
		ddp->C0Clock (TSET3, 7);
		ddp->C0Clock (TSET4, 7);

		ddp->T0Clock (TSET1, 1);				// Set T0 = 7 mclks
		ddp->T0Clock (TSET2, 1);
		ddp->T0Clock (TSET3, 1);
		ddp->T0Clock (TSET4, 1);

		ddp->ClockSelect (ALLPINS, DDP_T0); 	// Set allpins at T0 rate

	// timing set up to verify format between drive start and end time
		// Set up Drive period with Tset 1
			// Drive Enable Window: start = 0mclk's, width = 10mclk's; stop = 10mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ,	(1/MCLK_FREQ)*0, (1/MCLK_FREQ)*10,CAL_AC_FLAG);
			// Drive Data Window:	start = 0mclk's, width = 10mclk's; stop = 10mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,  (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*10,CAL_AC_FLAG);
			// Compare Window:	start = 1mclk's, width = 1mclk's; stop = 2mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*2,CAL_AC_FLAG);

		// Set up Compare period with Tset 2
			// Drive Enable Window: start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ,	(1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
			// Drive Data Window:	start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,  (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
			// Compare Window:	start = 1mclk's, width = 1mclk's; stop = 2mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*2,CAL_AC_FLAG);
			// timing set up to verify format after end time

	// timing set up to verify format after end time
		// Set up Drive period with Tset 3
			// Drive Enable Window: 0mclk's, width = 10mclk's; stop = 10mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_HIZ,	(1/MCLK_FREQ)*0, (1/MCLK_FREQ)*11,CAL_AC_FLAG);
			// Drive Data Window:	start = 0mclk's, width = 5mclk's; stop = 5mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_DRIVE,  (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
			// Compare Window:	start = 1mclk's, width = 1mclk's; stop = 2mclk's
			ddp->Delays (ALLPINS, TSET3, DDP_COMPARE, (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*2,CAL_AC_FLAG);

		// Set up Compare period with Tset 4
			// Drive Enable Window:   start = 4mclk's, width = 1mclk's; stop = 5mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_HIZ,	(1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
			// Drive Data Window:	start = 4mclk's, width = 1mclk's; stop = 5mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_DRIVE,  (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
			// Compare Window:	start = 1mclk's, width = 1mclk's; stop = 2mclk's
			ddp->Delays (ALLPINS, TSET4, DDP_COMPARE, (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*2,CAL_AC_FLAG);
} // delay_format_setup

