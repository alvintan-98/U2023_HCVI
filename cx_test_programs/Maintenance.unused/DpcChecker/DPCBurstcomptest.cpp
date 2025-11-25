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
// |				primarily as a debug tool in the factory. The test is performed in 3 steps:
// |					1) Drive 0's and compare 0's
// |					2) Drive 1's and compare 1's
// |					3) Drive 1's, compare 1's, drive 0's, compare 0's
// |
// |				Each channel is verified against itself through the use of timing sets and the ability
// |				to drive data from period N into period N+1. The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				In each step, the accumulated fail register (AFR), the accumulated fail latch (AFL),
// |				and the history memory are verified.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void DPCBurstcomptestCleanUp ( void );

CCV_STATE DPCBurstcomptest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Burst Compare");

 #define PATTERN_DEPTH			2
 #define NUM_VECTORS_TO_VERIFY	100

 BOOL			accumulated_fail_latch;
 char			buff[128],
				test_name_buff[128];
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
				data_to_convert,
                measured = 0, 
                expected = 0;
 CCV_STATE      test_status = CCV_PASSED;
 BOOL           testPassed  = TRUE;
 int            num_fails, 
				i, 
				j, 
				k, 
				loop,
                offset = 0,
                testid1,
                testid2,
                testid3,
                testid4;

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
		const char *patPath = tester->GetFilePath(BURST_COMPARE_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);
	// init the DD System
		dd_init();
	// load the hram with F's and trigger it	
		hram_init (slot,40);

	// Step 1: Test all channels drive and compare 0's.  All channel should pass.
        sprintf (test_name_buff, "Burst Compare 0's Test");
        tester->DLogTestMessage(0,test_name_buff);

        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
        testid4 = abs(DPCCK_AUTONUM) * ++offset;

		// Run the pattern at the "czero" label.
			ddp->BurstEnableAt( "czero" );
			WaitmSec(300);		  // burst pattern for 300ms
			ddp->ForceIdle();
		// Verify no channels have failed.
		// read the AFL and AFR to determine errors   
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed = TRUE;
            testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0, 0, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of failures"); 
            testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 0, 0, U_INT, buff, slot, 0);

            if ( !testPassed) {
				test_status = CCV_FAILED;
			}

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

            for (i = 0; i <= NUM_VECTORS_TO_VERIFY-1; i++) {
                for (j = 3; j >= 0; j--) {
                    measured = hram_data[i*4+j];
                    expected = hram_expected_data[i*4+j];
                    sprintf (buff,"Hram Memory at Address = 0x%X, Data %d", i, 4-j);
                    testPassed &= tester->DLog(testid4, test_name_buff, measured, expected, expected, U_HEX16, buff, slot, 0);
                }
            } // for i

            if ( !testPassed) {
				test_status = CCV_FAILED;
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return CCV_ABORTED;
				} // tester->GetModeVarBool 
			} // if testPassed

	// Step 2: Test all channels drive and compare 1's
        sprintf (test_name_buff, "Burst Compare 1's Test");
        tester->DLogTestMessage(0,test_name_buff);

        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
        testid4 = abs(DPCCK_AUTONUM) * ++offset;

		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);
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

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
			testPassed = TRUE;
            testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0, 0, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of failures"); 
            testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 0, 0, U_INT, buff, slot, 0);

            if ( !testPassed) {
				test_status = CCV_FAILED;
			}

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
            for (i = 0; i <= NUM_VECTORS_TO_VERIFY-1; i++) {
                for (j = 3; j >= 0; j--) {
                    measured = hram_data[i*4+j];
                    expected = hram_expected_data[i*4+j];
                    sprintf (buff,"Hram Memory at Address = 0x%X, Data %d", i, 4-j);
                    testPassed &= tester->DLog(testid4, test_name_buff, measured, expected, expected, U_HEX16, buff, slot, 0);
                }
            } // for i

			if ( !testPassed) {
				test_status = CCV_FAILED;
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return CCV_ABORTED;
				} // if tester->GetModeVarBool
			} // if testPassed

	// Step 3: Test all channels drive 0, 1, 0, 1, etc and compare 0, 1, 0, 1, etc
        sprintf (test_name_buff, "Burst Compare 1's & 0's Test");
        tester->DLogTestMessage(0,test_name_buff);

        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
        testid4 = abs(DPCCK_AUTONUM) * ++offset;

		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);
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

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed = TRUE;
            testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0, 0, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of failures"); 
            testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 0, 0, U_INT, buff, slot, 0);

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}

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
                for (j = 3; j >= 0; j--) {
                    measured = hram_data[i*4+j];
                    expected = hram_expected_data[i*4+j];
                    sprintf (buff,"Hram Memory at Address = 0x%X, Data %d", i, 4-j);
                    testPassed &= tester->DLog(testid4, test_name_buff, measured, expected, expected, U_HEX16, buff, slot, 0);
                }
            } // for i


			if ( !testPassed) {
				test_status = CCV_FAILED;
				if (tester->GetModeVarBool (STOP_ON_ERROR)) {
					DPCBurstcomptestCleanUp ();
					return CCV_ABORTED;
				} // if tester->GetModeVarBool 
			} // if testPassed 

	// Clean up
		DPCBurstcomptestCleanUp();

	return test_status;
} // DPCBurstcomptest

void DPCBurstcomptestCleanUp ( void )
{
	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	const char *patPath = tester->GetFilePath(BURST_COMPARE_PATTERN_NAME);
	ddp->PatternUnLoad (patPath);
} // DPCBurstcomptestCleanUp
