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
// | Software Module Name  :	DPCSvmlvmtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to burst a drive/compare pattern from 
// |				small vector memory (SVM) and large vector memory (LVM).
// |
// |				The test is performed as a 4 step process.
// |					1) Verify drive & compare without fails.
// |					2) Verify drive and compare with fails.
// |					3) Verify mask mode without fails
// |					4) Verify mask mode with fails
// |
// |				Verify drive & compare without fails:
// |					Each channel is tested for drive and compare data. No failures are expected.
// |
// |				Verify drive & compare with fails:
// |					Each channel is tested for drive and compare data. Failures are expected on each channel
// |
// |				Verify mask mode without fails:
// |					Mask mode vectors are enabled in the pattern to prevent failures from being detected.
// |					The compares during these mask mode enabled vectors would normally have passed and 
// |					should continue to pass. All 16 channels are verified simultaneously.
// |
// |				Verify mask mode with fails:
// |					Mask mode vectors are enabled in the pattern to prevent failures from being detected.
// |					The compares during these mask mode enabled vectors would normally have caused failures.
// |					All 16 channels are verified simultaneously.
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
	void svm_lvm_setup (void);


CCV_STATE DPCSvmlvmtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: SVM LVM");

 BOOL			accumulated_fail_latch;
 char			buff[128];
 char			test_name_buff[128];
 unsigned short failed_channels[1], 
				hram_data[1024],					// hram_data[pattern_depth*4+8] 
				pattern_pass[PATTERN_PASS_DEPTH], 
				pattern_fail[PATTERN_FAIL_DEPTH],
				pattern_mask[PATTERN_MASK_DEPTH],
				hram_expected_data[1024],			// hram_expected_data[pattern_depth*4+8]
				mask_bit, mask_nibble, 
				hram_drive, 
				hram_compare, 
				drive_data,
				comp_data,
				compare_data, 
				temp,
				temp_drive,
				temp_comp,
				data_to_convert,
				drive_data_to_convert,
				comp_data_to_convert;
 BOOL           testPassed  = TRUE;
 CCV_STATE      test_status = CCV_PASSED;
 int            num_fails, 
				i, 
				j, 
				k,
                testid_offset = 0,
				number_errors = 0;

	// pattern data at pass label 
		pattern_pass[0] 	= 0x1111;	// drive data
		pattern_pass[1] 	= 0x1111;	// compare data
		pattern_pass[2] 	= 0x0001;	// drive data
		pattern_pass[3] 	= 0x0001;	// compare data
		pattern_pass[4] 	= 0x0002;	// drive data
		pattern_pass[5] 	= 0x0002;	// compare data
		pattern_pass[6] 	= 0x0004;	// drive data
		pattern_pass[7] 	= 0x0004;	// compare pass
		pattern_pass[8] 	= 0x0008;	// drive pass
		pattern_pass[9] 	= 0x0008;	// compare data
		pattern_pass[10]	= 0x0010;	// drive data
		pattern_pass[11]	= 0x0010;	// compare data
		pattern_pass[12]	= 0x0020;	// drive data
		pattern_pass[13]	= 0x0020;	// compare data
		pattern_pass[14]	= 0x0040;	// drive data
		pattern_pass[15]	= 0x0040;	// compare data
		pattern_pass[16]	= 0x0080;	// drive data
		pattern_pass[17]	= 0x0080;	// compare data
		pattern_pass[18]	= 0x0100;	// drive data
		pattern_pass[19]	= 0x0100;	// compare data
		pattern_pass[20]	= 0x0200;	// drive data
		pattern_pass[21]	= 0x0200;	// compare data
		pattern_pass[22]	= 0x0400;	// drive data
		pattern_pass[23]	= 0x0400;	// compare data
		pattern_pass[24]	= 0x0800;	// drive data
		pattern_pass[25]	= 0x0800;	// compare data
		pattern_pass[26]	= 0x1000;	// drive data
		pattern_pass[27]	= 0x1000;	// compare data
		pattern_pass[28]	= 0x2000;	// drive data
		pattern_pass[29]	= 0x2000;	// compare data
		pattern_pass[30]	= 0x4000;	// drive data
		pattern_pass[31]	= 0x4000;	// compare data
		pattern_pass[32]	= 0x8000;	// drive data
		pattern_pass[33]	= 0x8000;	// compare data
		pattern_pass[34]	= 0xFFFF;	// drive data
		pattern_pass[35]	= 0xFFFF;	// compare data
	// pattern data at fail label
		pattern_fail[0] 	= 0x0001;	// drive data
		pattern_fail[1] 	= 0x0000;	// compare data
		pattern_fail[2] 	= 0x0002;	// drive data
		pattern_fail[3] 	= 0x0000;	// compare data
		pattern_fail[4] 	= 0x0004;	// drive data
		pattern_fail[5] 	= 0x0000;	// compare fail
		pattern_fail[6] 	= 0x0008;	// drive fail
		pattern_fail[7] 	= 0x0000;	// compare data
		pattern_fail[8] 	= 0x0010;	// drive data
		pattern_fail[9] 	= 0x0000;	// compare data
		pattern_fail[10]	= 0x0020;	// drive data
		pattern_fail[11]	= 0x0000;	// compare data
		pattern_fail[12]	= 0x0040;	// drive data
		pattern_fail[13]	= 0x0000;	// compare data
		pattern_fail[14]	= 0x0080;	// drive data
		pattern_fail[15]	= 0x0000;	// compare data
		pattern_fail[16]	= 0x0100;	// drive data
		pattern_fail[17]	= 0x0000;	// compare data
		pattern_fail[18]	= 0x0200;	// drive data
		pattern_fail[19]	= 0x0000;	// compare data
		pattern_fail[20]	= 0x0400;	// drive data
		pattern_fail[21]	= 0x0000;	// compare data
		pattern_fail[22]	= 0x0800;	// drive data
		pattern_fail[23]	= 0x0000;	// compare data
		pattern_fail[24]	= 0x1000;	// drive data
		pattern_fail[25]	= 0x0000;	// compare data
		pattern_fail[26]	= 0x2000;	// drive data
		pattern_fail[27]	= 0x0000;	// compare data
		pattern_fail[28]	= 0x4000;	// drive data
		pattern_fail[29]	= 0x0000;	// compare data
		pattern_fail[30]	= 0x8000;	// drive data
		pattern_fail[31]	= 0x0000;	// compare data
	// Test mask mode vectors.	No vectors should fail
		pattern_mask[0] 	= 0xFFFF;	// drive data
		pattern_mask[1] 	= 0xFFFF;	// compare data
		pattern_mask[2] 	= 0x0000;	// drive data
		pattern_mask[3] 	= 0x0000;	// compare data
		pattern_mask[4] 	= 0xFFFF;	// drive data
		pattern_mask[5] 	= 0x0000;	// compare data
		pattern_mask[6] 	= 0x0000;	// drive data
		pattern_mask[7] 	= 0xFFFF;	// compare data

	// Initialize the DDsystem
		svm_lvm_setup ();

	// Test all channels "pass"
		sprintf (test_name_buff, "SVM LVM Pass Test");
        testid_offset = abs(DPCCK_AUTONUM);

		// load the hram with F's and trigger it
			hram_init (slot, NUMBER_HRAM_LOCATIONS);

		// Run the pattern at the "pass" label.  All channels should pass
			safe_burst ("pass", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the 
		// history memory to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid_offset, test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, num_fails, 
                           0, 0, U_INT, buff, slot, 0);

		// Verify content of Hram 
			// initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b0010 and 0b0011 per channel
			for (i=0; i<=(PATTERN_PASS_DEPTH-1); i=i+2) 
			{	data_to_convert = pattern_pass[i];
				for (j=0; j<=3; j++)			// 4 words for 16 channels
				{	mask_nibble = 0x000F;
					mask_bit = 1;
					hram_drive = 0;
					hram_compare = 0;
					temp = data_to_convert >> (j*4);
					temp = temp & mask_nibble;	// get the 1st 4 channel data
					for (k=1; k<=4; k++)		// create a word for hram
					{	drive_data = temp & mask_bit;
						if (drive_data >= 1) 
						{	drive_data = 1;
							drive_data = drive_data << (k-1)*4;
							compare_data = 0x3;
							compare_data = compare_data << (k-1)*4;
						} // if drive_data
						else 
						{	compare_data = 0x2;
							compare_data = compare_data << (k-1)*4;
						} // else drive_data
						hram_drive = hram_drive | drive_data;
						hram_compare = hram_compare | compare_data;
						mask_bit = mask_bit << 1;
					} // for k
					hram_expected_data[(i*4)+(j)]	= hram_drive;
					hram_expected_data[(i*4)+4+(j)] = hram_compare;
				} // for j
			} // for i
			// read the Hram
				ddp->HRAMReadPinData (AFRPINS, hram_data, 0, PATTERN_PASS_DEPTH);

			// Verify Hram data with Hram expected data
				for (i = 0; i <= ((PATTERN_PASS_DEPTH*4)-1); i=i+4)
				{	if ((hram_data[i+0] != hram_expected_data[i+0])||
						(hram_data[i+1] != hram_expected_data[i+1])||
						(hram_data[i+2] != hram_expected_data[i+2])||
						(hram_data[i+3] != hram_expected_data[i+3]))
					{
                        sprintf (buff,"Hram Memory at Address = 0x%X Data 1", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+0], 
                                   hram_expected_data[i+0], hram_expected_data[i+0], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 2", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+1], 
                                   hram_expected_data[i+1], hram_expected_data[i+1], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 3", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+2], 
                                   hram_expected_data[i+2], hram_expected_data[i+2], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 4", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+3], 
                                   hram_expected_data[i+3], hram_expected_data[i+3], U_INT, buff, slot, 0);
						number_errors++;
						if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
							tester->DLogTestMessage(0, "Hram Memory Verification ABORTED Early");
							break;
						} // if tester
					} // if hram_data
				} // for i

		if ( !testPassed) {
			test_status = CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Test all channels "fail"
		sprintf (test_name_buff, "SVM LVM Fail Test");
        testid_offset = abs(DPCCK_AUTONUM) * 2;

		testPassed = TRUE;
		number_errors = 0;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// load the hram with F's and trigger it	
			hram_init (slot, NUMBER_HRAM_LOCATIONS);

		// Run the pattern at the "fail" label.  All channels should fail
			safe_burst ("fail", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the 
		// history memory to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, accumulated_fail_latch, 
                           TRUE, TRUE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid_offset, test_name_buff, failed_channels[0], 
                           0xFFFF, 0xFFFF, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, num_fails, 
                           16, 16, U_INT, buff, slot, 0);

		// Verify content of Hram 
			// initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b1010 and 0b1011 per channel
			for (i = 0; i <= (PATTERN_FAIL_DEPTH-1); i=i+2) 
			{	data_to_convert = pattern_fail[i];
				for (j=0; j<=3; j++)			// 4 words for 16 channels
				{	mask_nibble = 0x000F;
					mask_bit = 1;
					hram_drive = 0;
					hram_compare = 0;
					temp = data_to_convert >> (j*4);
					temp = temp & mask_nibble;	// get the 1st 4 channel data
					for (k=1; k<=4; k++)		// create a word for hram
					{	drive_data = temp & mask_bit;
						compare_data = 0x2;
						if (drive_data >= 1) 
						{	drive_data = 1;
							compare_data = 0xA;
							drive_data = drive_data << (k-1)*4;
						} // if drive_data
						//compare_data = 0x2;
						compare_data = compare_data << (k-1)*4;
						hram_drive = hram_drive | drive_data;
						hram_compare = hram_compare | compare_data;
						mask_bit = mask_bit << 1;
					} // for k
					hram_expected_data[(i*4)+(j)]	= hram_drive;
					hram_expected_data[(i*4)+4+(j)] = hram_compare;
				} // for j
			} // for i

			// read the Hram
				ddp->HRAMReadPinData (AFRPINS, hram_data, 0, PATTERN_FAIL_DEPTH);

			// Verify Hram data with Hram expected data
				for (i = 0; i <= ((PATTERN_FAIL_DEPTH*4)-1); i=i+4) {
					if ((hram_data[i+0] != hram_expected_data[i+0])||
						(hram_data[i+1] != hram_expected_data[i+1])||
						(hram_data[i+2] != hram_expected_data[i+2])||
						(hram_data[i+3] != hram_expected_data[i+3])) {

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 1", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+0], 
                                   hram_expected_data[i+0], hram_expected_data[i+0], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 2", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+1], 
                                   hram_expected_data[i+1], hram_expected_data[i+1], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 3", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+2], 
                                   hram_expected_data[i+2], hram_expected_data[i+2], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 4", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+3], 
                                   hram_expected_data[i+3], hram_expected_data[i+3], U_INT, buff, slot, 0);

						number_errors++;
						if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
							tester->DLogTestMessage(0, "Hram Memory Verification ABORTED Early");
							break;
						} // if tester
					} // if hram_data
				} // for i

		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Test "mask without Fails"
		sprintf (test_name_buff, "SVM LVM Mask without Fails Test");
        testid_offset = abs(DPCCK_AUTONUM) * 3;

		testPassed = TRUE;
		number_errors = 0;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// load the hram with F's and trigger it	
			hram_init (slot, NUMBER_HRAM_LOCATIONS);

		// Run the pattern at the "mask_no_fails" label.  All channels should pass
			safe_burst ("mask_no_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the 
		// history memory to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid_offset, test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, num_fails, 
                           0, 0, U_INT, buff, slot, 0);

		// Verify content of Hram 
			// initialize Hram expected data array.  Get the pattern_data array and convert drive 0's and 1's
			// to 0b0000 and 0b0001.  Convert compare 0's and 1's to 0b0010 and 0b0011 per channel
			for (i=0; i<=(PATTERN_MASK_DEPTH-1); i=i+2) 
			{	drive_data_to_convert = pattern_mask[i];
				comp_data_to_convert  = pattern_mask[i+1];

				for (j=0; j<=3; j++)			// 4 words for 16 channels
				{	mask_nibble = 0x000F;
					mask_bit = 1;
					hram_drive = 0;
					hram_compare = 0;
					temp_drive = drive_data_to_convert >> (j*4);
					temp_drive = temp_drive & mask_nibble;	// get the 1st 4 channel data
					temp_comp  = comp_data_to_convert >> (j*4);
					temp_comp  = temp_comp & mask_nibble;  // get the 1st 4 channel data
					for (k=1; k<=4; k++)		// create a word for hram
					{	drive_data = temp_drive & mask_bit;
						comp_data  = temp_comp & mask_bit;
						if (drive_data >= 1) { 
							drive_data = 1;
							drive_data = drive_data << (k-1)*4;
						} // if drive_data
						if (comp_data >= 1)
							compare_data = 0x3;
						else 
							compare_data = 0x2;
						compare_data = compare_data << (k-1)*4;
						hram_drive = hram_drive | drive_data;
						hram_compare = hram_compare | compare_data;
						mask_bit = mask_bit << 1;
					} // for k
					hram_expected_data[(i*4)+(j)]	= hram_drive;
					hram_expected_data[(i*4)+4+(j)] = hram_compare;
				} // for j
			} // for i

			// read the Hram
				ddp->HRAMReadPinData (AFRPINS, hram_data, 0, PATTERN_MASK_DEPTH);

			// Verify Hram data with Hram expected data
				for (i = 0; i <= ((PATTERN_MASK_DEPTH*4)-1); i=i+4) {
					if ((hram_data[i+0] != hram_expected_data[i+0])||
						(hram_data[i+1] != hram_expected_data[i+1])||
						(hram_data[i+2] != hram_expected_data[i+2])||
						(hram_data[i+3] != hram_expected_data[i+3])) {
						testPassed = FALSE;
                        
                        sprintf (buff,"Hram Memory at Address = 0x%X Data 1", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+0], 
                                   hram_expected_data[i+0], hram_expected_data[i+0], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 2", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+1], 
                                   hram_expected_data[i+1], hram_expected_data[i+1], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 3", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+2], 
                                   hram_expected_data[i+2], hram_expected_data[i+2], U_INT, buff, slot, 0);

                        sprintf (buff,"Hram Memory at Address = 0x%X Data 4", i/4);
                        testPassed &= tester->DLog(testid_offset, test_name_buff, hram_data[i+3], 
                                   hram_expected_data[i+3], hram_expected_data[i+3], U_INT, buff, slot, 0);

						number_errors++;
						if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
							tester->DLogTestMessage(0, "Hram Memory Verification ABORTED Early");
							break;
						} // if tester
					} // if hram_data
				} // for i

		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Test "mask with Fails"
		sprintf (test_name_buff, "SVM LVM Mask with Fails Test");
        testid_offset = abs(DPCCK_AUTONUM) * 4;
        
		testPassed = TRUE;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// Run the pattern at the "mask_with_fails" label.
			safe_burst ("mask_with_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the 
		// history memory to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, accumulated_fail_latch, 
                           TRUE, TRUE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid_offset, test_name_buff, failed_channels[0], 
                           0xAAAA, 0xAAAA, U_HEX16, buff, slot, 0);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(testid_offset, test_name_buff, num_fails, 
                           1, 1, U_INT, buff, slot, 0);

		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return test_status;
} // DPCSvmlvmtest


// initialize for svm_lvm test
void svm_lvm_setup (void)
{
 int	rc;

	// Load the svm_lvm_pattern_test micro-code
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
//		rc = ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		rc = ddp->PatternLoad (patPath);
		rc = ddp->PatternCurrent(patPath);

	// Init the DD system
		dd_init();
} // svm_lvm_setup

