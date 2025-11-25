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
// | Software Module Name  :	DPCBurstcomptest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_burst_compare_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Author:		David L. Boudreau
// |
// | Description:	This module bursts 0's, 1's, and 1's & 0's on all channels and is used 
// |				primarily as a debug tool in the factory.  The test is performed in 3 steps:
// |					1) Drive 0's and compare 0's
// |					2) Drive 1's and compare 1's
// |					3) Drive 1's, compare 1's, drive 0's, compare 0's
// |
// |				Each channel is verfied against itself thru the use of timing sets and the ability
// |				to drive data from period N into period N+1.  The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				In each step, the accumulated fail register (AFR), the accumulated fail latch (AFL),
// |				and the history memory are verified.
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
	void DPCBurstcomptestCleanUp ( void );

int DPCBurstcomptest (int slot, int dlogNumber)
{
 #define PATTERN_DEPTH			2
 #define NUM_VECTORS_TO_VERIFY	100

 BOOL			accumulated_fail_latch,
				test_failed 	= false,
				int_test_failed = false,
				StopOnErrorFlag = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short failed_channels[1], 
				hram_data[2048], 
				pattern_czero[PATTERN_DEPTH], 
				pattern_cone[PATTERN_DEPTH],
				pattern_conezero[PATTERN_DEPTH*2], 
				hram_expected_data[2048], 
				mask_bit, 
				mask_nibble, 
				hram_drive,
				hram_compare, 
				drive_data, 
				compare_data, 
				temp,
				data_to_convert;
 int			num_fails, 
				i, 
				j, 
				k, 
				loop;

	sprintf (buff,"DPC Burst Compare Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_BURST_COMP_TEST)) {
		sprintf (buff,"...DPC Burst Compare Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Burst Compare Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// pattern data at czero label 
		pattern_czero[0]	= 0x0000;	// drive data
		pattern_czero[1]	= 0x0000;	// compare data
	// pattern data at cone label
		pattern_cone[0] 	= 0xFFFF;	// drive data
		pattern_cone[1] 	= 0xFFFF;	// compare data
	// pattern data at conezero label
		pattern_conezero[0] = 0xFFFF;	// drive data
		pattern_conezero[1] = 0xFFFF;	// compare data
		pattern_conezero[2] = 0x0000;	// drive data
		pattern_conezero[3] = 0x0000;	// compare data

	// Load the burst_compare_pattern_test micro-code
		sprintf(buff, GetFilePath(BURST_COMPARE_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent( buff);
	// init the DD System
		dd_init();
	// load the hram with F's and trigger it	
		hram_init (slot,40);

	// Test all channels drive and compare 0's.  All channel should pass.
		sprintf (buff, "  Burst Compare 0's Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Run the pattern at the "czero" label.
			ddp->BurstEnableAt( "czero" );
			WaitmSec(300);		  // burst pattern for 300ms
			ddp->ForceIdle();
		// Verify no channels have failed.
		// read the AFL and AFR to determine errors   
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
				int_test_failed = true;
				test_failed = true;
				sprintf ( buff,"    Burst_Compare_0's_Test FAILED, %d times", num_fails );
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"      AFL = 0x%X AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch
			ddp->ClearAFR(ALLPINS);
			ddp->ClearFails();

		// Verify content of Hram 
			// Initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b0010 and 0b0011 per channel
				for (loop = 0; loop <= NUM_VECTORS_TO_VERIFY-1; loop++) {
					for (i = 0; i <= PATTERN_DEPTH-1; i=i+2) {
						data_to_convert = pattern_czero[i];
						for (j=0; j<=3; j++)  {
							mask_nibble = 0x000F;
							mask_bit = 1;
							hram_drive = 0;
							hram_compare = 0;
							temp = data_to_convert >> (j*4);
							temp = temp & mask_nibble; // get the 1st 4 channel data
							for (k=1; k<=4; k++) { // create a word for hram
								drive_data = temp & mask_bit;
								if (drive_data >= 1) {
									drive_data = 1;
									drive_data = drive_data << (k-1)*4;
									compare_data = 0x3;
									compare_data = compare_data << (k-1)*4;
								} // if drive_data
								else {
									compare_data = 0x2;
									compare_data = compare_data << (k-1)*4;
								} // else drive_data
								hram_drive = hram_drive | drive_data;
								hram_compare = hram_compare | compare_data;
								mask_bit = mask_bit << 1;
							} // for k
							hram_expected_data[(i*4)+(j)+(8*loop)]	  = hram_drive;
							hram_expected_data[(i*4)+4+(j)+(8*loop)]  = hram_compare;
						} // for j
					} // for i
				} // loop

			// read the Hram
				ddp->HRAMReadPinData (AFRPINS, hram_data, 0, NUM_VECTORS_TO_VERIFY);
			// Verify Hram data with Hram expected data
				for (i = 0; i <= NUM_VECTORS_TO_VERIFY-1; i++) {
					if ((hram_data[i*4]   != hram_expected_data[i*4])||
						(hram_data[i*4+1] != hram_expected_data[i*4+1])||
						(hram_data[i*4+2] != hram_expected_data[i*4+2])||
						(hram_data[i*4+3] != hram_expected_data[i*4+3])) {
						int_test_failed = true;
						test_failed = true;
						sprintf (buff,"    Hram Memory at Address = 0x%X FAILED ", i);
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						sprintf (buff,"      Data Read = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_data[i*4+3], hram_data[i*4+2], hram_data[i*4+1], hram_data[i*4]);  
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						sprintf (buff,"      Expected  = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_expected_data[i*4+3], hram_expected_data[i*4+2], hram_expected_data[i*4+1], hram_expected_data[i*4]);
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					} // if hram_data
				} // for i

			if (int_test_failed) {
				tester->SetFailed();
				sprintf (buff,"  ...Burst_Compare_0's_Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return TEST_FAILED;
				} // tester->GetModeVarBool 
			} // if int_test_failed
			else {
				sprintf (buff,"  ...Burst_Compare_0's_Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else int_test_failed

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  Burst_Compare_0's_Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Test all channels drive and compare 1's
		sprintf (buff, "  Burst Compare 1's Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);
		int_test_failed = false;
		// load the hram with F's and trigger it	
			hram_init (slot,40);
		// Run the pattern at the "cone" label.  All channels should pass
			ddp->BurstEnableAt( "cone" );
			WaitmSec(300);		  // burst pattern for 300ms
			ddp->ForceIdle();

		// Verify all channels have passed.
		// read the AFL and AFR to determine errors
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] != 0x0000)) {
				int_test_failed = true;
				test_failed = true;
				sprintf (buff,"    Burst_Compare_1's_Test FAILED, %d times", num_fails );
				ShowTraceMessage ( buff,MESSAGE_TYPE_DEBUG );
				sprintf ( buff,"     AFL = 0x%X AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage ( buff,MESSAGE_TYPE_DEBUG );
			} // if accumulated_fail_latch
		// Verify content of Hram 
			// initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b0010 and 0b0011 per channel
				for (loop = 0; loop <= NUM_VECTORS_TO_VERIFY-1; loop++) {
					for (i = 0; i <= PATTERN_DEPTH-1; i=i+2) {
						data_to_convert = pattern_cone[i];
						for (j=0; j<=3; j++) { // 4 words for 16 channels
							mask_nibble = 0x000F;
							mask_bit = 1;
							hram_drive = 0;
							hram_compare = 0;
							temp = data_to_convert >> (j*4);
							temp = temp & mask_nibble; // get the 1st 4 channel data
							for (k=1; k<=4; k++) { // create a word for hram
								drive_data = temp & mask_bit;
								if (drive_data >= 1) {
									drive_data = 1;
									drive_data = drive_data << (k-1)*4;
									compare_data = 0x3;
									compare_data = compare_data << (k-1)*4;
								} // if drive_data
								else {
									compare_data = 0x2;
									compare_data = compare_data << (k-1)*4;
								} // else drive_data
								hram_drive = hram_drive | drive_data;
								hram_compare = hram_compare | compare_data;
								mask_bit = mask_bit << 1;
							} // for k
							hram_expected_data[(i*4)+(j)+(8*loop)]	  = hram_drive;
							hram_expected_data[(i*4)+4+(j)+(8*loop)]  = hram_compare;
						} // for j
					} // for i
				} // loop

			// read the Hram
				ddp->HRAMReadPinData (AFRPINS, hram_data, 0, NUM_VECTORS_TO_VERIFY);
			// Verify Hram data with Hram expected data
				for (i = 0; i <= (NUM_VECTORS_TO_VERIFY-1); i++) {
					if ((hram_data[i*4]   != hram_expected_data[i*4])||
						(hram_data[i*4+1] != hram_expected_data[i*4+1])||
						(hram_data[i*4+2] != hram_expected_data[i*4+2])||
						(hram_data[i*4+3] != hram_expected_data[i*4+3])) {
						int_test_failed = true;
						test_failed = true;
						sprintf(buff,"    Hram Memory at Address = 0x%X FAILED ", i);
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						sprintf (buff,"     Data Read = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_data[i*4+3], hram_data[i*4+2], hram_data[i*4+1], hram_data[i*4]);  
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						sprintf (buff,"     Expected  = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_expected_data[i*4+3], hram_expected_data[i*4+2], hram_expected_data[i*4+1], hram_expected_data[i*4]);
						ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
						if (tester->GetModeVarBool (STOP_ON_ERROR)) {
							DPCBurstcomptestCleanUp ();
							return TEST_FAILED;
						}
					} // if hram_data
				} // for i

			if (int_test_failed) {
				tester->SetFailed();
				sprintf (buff, "  ...Burst_Compare_1's_Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return TEST_FAILED;
				} // if tester->GetModeVarBool
			} // if int_test_failed
			else {
				sprintf (buff, "  ...Burst_Compare_1's_Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else int_test_failed

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  Burst_Compare_1's_Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Test all channels drive 0, 1, 0, 1, etc and compare 0, 1, 0, 1, etc
		sprintf (buff, "  Burst Compare 1's & 0's Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);
		int_test_failed = false;
		// load the hram with F's and trigger it	
			hram_init (slot,40);
		// Run the pattern at the "conezero" label.  All channels should pass
			ddp->BurstEnableAt( "conezero" );
			WaitmSec(300);		  // burst pattern for 300ms
			ddp->ForceIdle();
		// Verify all channels passed.	
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
				int_test_failed = true;
				test_failed = true;
				sprintf(buff,"    Burst_Compare_1's & 0's_Test - FAILED, %d times", num_fails);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return TEST_FAILED;
				} // if tester->GetModeVarBool 
			} // if accumulated_fail_latch

			// Verify content of Hram 
			// initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b0010 and 0b0011 per channel
				for (loop = 0; loop <= NUM_VECTORS_TO_VERIFY-1; loop++) {
					for (i = 0; i <= ((PATTERN_DEPTH*2)-1); i=i+2) {
						data_to_convert = pattern_conezero[i];
						for (j=0; j<=3; j++) { // 4 words for 16 channels
							mask_nibble = 0x000F;
							mask_bit = 1;
							hram_drive = 0;
							hram_compare = 0;
							temp = data_to_convert >> (j*4);
							temp = temp & mask_nibble; // get the 1st 4 channel data
							for (k=1; k<=4; k++) { // create a word for hram
								drive_data = temp & mask_bit;
								if (drive_data >= 1) {
									drive_data = 1;
									drive_data = drive_data << (k-1)*4;
									compare_data = 0x3;
									compare_data = compare_data << (k-1)*4;
								} // if drive_data
								else {
									compare_data = 0x2;
									compare_data = compare_data << (k-1)*4;
								} // else drive_data
								hram_drive = hram_drive | drive_data;
								hram_compare = hram_compare | compare_data;
								mask_bit = mask_bit << 1;
							} // for k
							hram_expected_data[(i*4)+(j)+(16*loop)]    = hram_drive;
							hram_expected_data[(i*4)+4+(j)+(16*loop)]  = hram_compare;
						} // for j
					} // for i
				} // loop

				// read the Hram
					ddp->HRAMReadPinData (AFRPINS, hram_data, 0, NUM_VECTORS_TO_VERIFY);
				// Verify Hram data with Hram expected data
					for (i = 0; i <= NUM_VECTORS_TO_VERIFY-1; i++) {
						if ((hram_data[i*4]   != hram_expected_data[i*4])||
							(hram_data[i*4+1] != hram_expected_data[i*4+1])||
							(hram_data[i*4+2] != hram_expected_data[i*4+2])||
							(hram_data[i*4+3] != hram_expected_data[i*4+3])) {
							int_test_failed = true;
							test_failed = true;
							sprintf(buff,"    Hram Memory at Address = 0x%X FAILED ", i);
							ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
							sprintf (buff,"     Data Read = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_data[i*4+3], hram_data[i*4+2], hram_data[i*4+1], hram_data[i*4]);
							ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
							sprintf (buff,"     Expected  = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_expected_data[i*4+3], hram_expected_data[i*4+2], hram_expected_data[i*4+1], hram_expected_data[i*4]);
							ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
							if (tester->GetModeVarBool (STOP_ON_ERROR)) {
								DPCBurstcomptestCleanUp ();
								return TEST_FAILED;
							} // if tester->GetModeVarBool
						} // if hram_data
					} // for i

			if (int_test_failed) {
				tester->SetFailed();
				sprintf (buff, "  ...Burst Compare 1's & 0's Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return TEST_FAILED;
				} // if tester->GetModeVarBool 
			} // if int_test_failed 
			else {
				sprintf (buff, "  ...Burst Compare 1's & 0's Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else int_test_failed

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  Burst Compare 1's & 0's Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up
		DPCBurstcomptestCleanUp();

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Burst Compare Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Burst Compare Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Burst Compare Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCBurstcomptest

void DPCBurstcomptestCleanUp ( void )
{
 char	buff[128];

	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	sprintf(buff, GetFilePath(BURST_COMPARE_PATTERN_NAME));
	ddp->PatternUnLoad (buff);
} // DPCBurstcomptestCleanUp