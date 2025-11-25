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
// | Software Module Name  :	DPCMatchtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_match_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability of the match mode flag.
// |
// |				The test is performed as a 2 step process.
// |					1) Verify match mode pipeline.
// |					2) Verify match mode wait for match.
// |
// |				Verify match mode pipeline:
// |					Dut match happens on the 36th vector stored in history memory.  Match mode 
// |					is detected on the 1st cycle and propagates to history memory 35 cycles later.
// |
// |				Verify match mode wait for match:
// |					Dut match happens on the 99th vector stored in history memory.  The send data 
// |					generates a 1 on channel 1 on the 64th vector.  Match mode is detected on 
// |					the 64th cycle and propagates to history memory 35 cycles later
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
	bool check_hram_expected_to_actual (unsigned short array1[], unsigned short expected_array2[],
							   int total_elements_to_check);
	void setup_match_test();

int DPCMatchtest (int slot, int dlogNumber)
{

#define 		MATCH_DATA_SEND_SIZE 64
#define 		HRAM_SVM_SIZE 40
#define 		HRAM_SEND_SIZE 103

 BOOL			test_failed = false,
				int_test_failed = false,
				accumulated_fail_latch;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short send_data,
				failed_channels[1],
				p_send_data[MATCH_DATA_SEND_SIZE],
				hram_svm_expected_data[HRAM_SVM_SIZE],
				hram_send_expected_data[HRAM_SEND_SIZE],
				hram_data[HRAM_SEND_SIZE*4];
 int			i,
				num_fails,
				modId=1;

	// hram expected data for svm data source 
		hram_svm_expected_data[ 0]	= 1;
		hram_svm_expected_data[ 1]	= 1;
		hram_svm_expected_data[ 2]	= 1;
		hram_svm_expected_data[ 3]	= 1;
		hram_svm_expected_data[ 4]	= 1;
		hram_svm_expected_data[ 5]	= 1;
		hram_svm_expected_data[ 6]	= 1;
		hram_svm_expected_data[ 7]	= 1;
		hram_svm_expected_data[ 8]	= 1;
		hram_svm_expected_data[ 9]	= 1;
		hram_svm_expected_data[10]	= 1;
		hram_svm_expected_data[11]	= 1;
		hram_svm_expected_data[12]	= 1;
		hram_svm_expected_data[13]	= 1;
		hram_svm_expected_data[14]	= 1;
		hram_svm_expected_data[15]	= 1;
		hram_svm_expected_data[16]	= 1;
		hram_svm_expected_data[17]	= 1;
		hram_svm_expected_data[18]	= 1;
		hram_svm_expected_data[19]	= 1;
		hram_svm_expected_data[20]	= 1;
		hram_svm_expected_data[21]	= 1;
		hram_svm_expected_data[22]	= 1;
		hram_svm_expected_data[23]	= 1;
		hram_svm_expected_data[24]	= 1;
		hram_svm_expected_data[25]	= 1;
		hram_svm_expected_data[26]	= 1;
		hram_svm_expected_data[27]	= 1;
		hram_svm_expected_data[28]	= 1;
		hram_svm_expected_data[29]	= 1;
		hram_svm_expected_data[30]	= 1;
		hram_svm_expected_data[31]	= 1;
		hram_svm_expected_data[32]	= 1;
		hram_svm_expected_data[33]	= 1;
		hram_svm_expected_data[34]	= 1;
		hram_svm_expected_data[35]	= 1;
		hram_svm_expected_data[36]	= 0;
		hram_svm_expected_data[37]	= 1;
		hram_svm_expected_data[38]	= 1;
		hram_svm_expected_data[39]	= 5;

	// hram expected data for send data source 
		hram_send_expected_data[ 0] 	= 0;
		hram_send_expected_data[ 1] 	= 0;
		hram_send_expected_data[ 2] 	= 0;
		hram_send_expected_data[ 3] 	= 0;
		hram_send_expected_data[ 4] 	= 0;
		hram_send_expected_data[ 5] 	= 0;
		hram_send_expected_data[ 6] 	= 0;
		hram_send_expected_data[ 7] 	= 0;
		hram_send_expected_data[ 8] 	= 0;
		hram_send_expected_data[ 9] 	= 0;
		hram_send_expected_data[10] 	= 0;
		hram_send_expected_data[11] 	= 0;
		hram_send_expected_data[12] 	= 0;
		hram_send_expected_data[13] 	= 0;
		hram_send_expected_data[14] 	= 0;
		hram_send_expected_data[15] 	= 0;
		hram_send_expected_data[16] 	= 0;
		hram_send_expected_data[17] 	= 0;
		hram_send_expected_data[18] 	= 0;
		hram_send_expected_data[19] 	= 0;
		hram_send_expected_data[20] 	= 0;
		hram_send_expected_data[21] 	= 0;
		hram_send_expected_data[22] 	= 0;
		hram_send_expected_data[23] 	= 0;
		hram_send_expected_data[24] 	= 0;
		hram_send_expected_data[25] 	= 0;
		hram_send_expected_data[26] 	= 0;
		hram_send_expected_data[27] 	= 0;
		hram_send_expected_data[28] 	= 0;
		hram_send_expected_data[29] 	= 0;
		hram_send_expected_data[30] 	= 0;
		hram_send_expected_data[31] 	= 0;
		hram_send_expected_data[32] 	= 0;
		hram_send_expected_data[33] 	= 0;
		hram_send_expected_data[34] 	= 0;
		hram_send_expected_data[35] 	= 0;
		hram_send_expected_data[36] 	= 0;
		hram_send_expected_data[37] 	= 0;
		hram_send_expected_data[38] 	= 0;
		hram_send_expected_data[39] 	= 0;
		hram_send_expected_data[40] 	= 0;
		hram_send_expected_data[41] 	= 0;
		hram_send_expected_data[42] 	= 0;
		hram_send_expected_data[43] 	= 0;
		hram_send_expected_data[44] 	= 0;
		hram_send_expected_data[45] 	= 0;
		hram_send_expected_data[46] 	= 0;
		hram_send_expected_data[47] 	= 0;
		hram_send_expected_data[48] 	= 0;
		hram_send_expected_data[49] 	= 0;
		hram_send_expected_data[50] 	= 0;
		hram_send_expected_data[51] 	= 0;
		hram_send_expected_data[52] 	= 0;
		hram_send_expected_data[53] 	= 0;
		hram_send_expected_data[54] 	= 0;
		hram_send_expected_data[55] 	= 0;
		hram_send_expected_data[56] 	= 0;
		hram_send_expected_data[57] 	= 0;
		hram_send_expected_data[58] 	= 0;
		hram_send_expected_data[59] 	= 0;
		hram_send_expected_data[60] 	= 0;
		hram_send_expected_data[61] 	= 0;
		hram_send_expected_data[62] 	= 0;
		hram_send_expected_data[63] 	= 1;
		hram_send_expected_data[64] 	= 0;
		hram_send_expected_data[65] 	= 0;
		hram_send_expected_data[66] 	= 0;
		hram_send_expected_data[67] 	= 0;
		hram_send_expected_data[68] 	= 0;
		hram_send_expected_data[69] 	= 0;
		hram_send_expected_data[70] 	= 0;
		hram_send_expected_data[71] 	= 0;
		hram_send_expected_data[72] 	= 0;
		hram_send_expected_data[73] 	= 0;
		hram_send_expected_data[74] 	= 0;
		hram_send_expected_data[75] 	= 0;
		hram_send_expected_data[76] 	= 0;
		hram_send_expected_data[77] 	= 0;
		hram_send_expected_data[78] 	= 0;
		hram_send_expected_data[79] 	= 0;
		hram_send_expected_data[80] 	= 0;
		hram_send_expected_data[81] 	= 0;
		hram_send_expected_data[82] 	= 0;
		hram_send_expected_data[83] 	= 0;
		hram_send_expected_data[84] 	= 0;
		hram_send_expected_data[85] 	= 0;
		hram_send_expected_data[86] 	= 0;
		hram_send_expected_data[87] 	= 0;
		hram_send_expected_data[88] 	= 0;
		hram_send_expected_data[89] 	= 0;
		hram_send_expected_data[90] 	= 0;
		hram_send_expected_data[91] 	= 0;
		hram_send_expected_data[92] 	= 0;
		hram_send_expected_data[93] 	= 0;
		hram_send_expected_data[94] 	= 0;
		hram_send_expected_data[95] 	= 0;
		hram_send_expected_data[96] 	= 0;
		hram_send_expected_data[97] 	= 0;
		hram_send_expected_data[98] 	= 0;
		hram_send_expected_data[99] 	= 0;
		hram_send_expected_data[100]	= 1;
		hram_send_expected_data[101]	= 1;
		hram_send_expected_data[102]	= 5;

	sprintf (buff,"DPC Match Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_MATCH_TEST)) {
		sprintf (buff,"...DPC Match Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Match Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Init the dynamic digital system
		setup_match_test();

	// Verify match mode pipeline 
		// Dut match happens on the 36th vector stored in history memory.  Match mode is detected on the 1st cycle 
		// and propagates to history memory 35 cycles later. 
		
		sprintf (buff,"  DPC Match Pipeline Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize 100 locations and trigger hram
			hram_init(slot, 100);

		// Run the pattern at the "start_match" label.
			safe_burst ("start_match", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1) || (num_fails != 0)) {
				int_test_failed = true;
				sprintf ( buff,"    Match Pipeline Test FAILED, %d times expected 0 failures", num_fails);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"      AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, HRAM_SVM_SIZE);

			if (check_hram_expected_to_actual (hram_data , hram_svm_expected_data, HRAM_SVM_SIZE) == false) {
				int_test_failed = true;

		if (int_test_failed)
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"  ...DPC Match Pipeline Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed
		else { 
			sprintf (buff,"  ...DPC Match Pipeline Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Match Pipeline Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			int_test_failed = false;


	// Verify match mode wait for match 
		// Dut match happens on the 99th vector stored in history memory.  The send data 
		// generates a 1 on channel 1 on the 64th vector.  Match mode is detected on the 64th cycle and 
		// propagates to history memory 35 cycles later
	
		sprintf (buff,"  DPC Wait for Data Match Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Fill with 0 except 1 in last location
			send_data = 0;
			for (i = 0; i < MATCH_DATA_SEND_SIZE-1; i++)
				p_send_data[i] = send_data; 

			p_send_data[MATCH_DATA_SEND_SIZE-1] = 1; 

		// define and load send data 
			// define parallel waveforms...
				ddp->SendWaveformMap(modId, P_SEND_NAME1, MATCH_DATA_SEND_SIZE, P_N_BITS, DDP_PARALLEL);

			// load the waveforms in the send memory
				ddp->SendLoad (P_SEND_NAME1, p_send_data, ALLPINS);

		// Initialize 100 locations and trigger hram
			hram_init(slot, 100);

		// Trigger and start the parallel send data and wait for "start" micro-code
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START);

		// Run the pattern at the "pass" label.  All channels should pass
			safe_burst ("start_match_send", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1) || (num_fails != 0)) {
				test_failed = true;
				sprintf ( buff,"    Wait for Data Match Test FAILED, %d times expected 0 failures", num_fails);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"      AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, HRAM_SEND_SIZE);

			if (check_hram_expected_to_actual (hram_data , hram_send_expected_data, HRAM_SEND_SIZE) == false)
				int_test_failed = true;

		if (int_test_failed) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"  ...DPC Wait for Data Match Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if int_test_failed
		else { 
			sprintf (buff,"  ...DPC Wait for Data Match Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Wait for Data Match Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails(); 
		ddp->ClearAFR (ALLPINS);
		ddp->ClearRelays();
		ddp->SendWaveformUnmap( P_SEND_NAME1 );
		sprintf(buff, GetFilePath(MATCH_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Match Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Match Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Match Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
	return !test_failed;
} // DPCMatchtest


void setup_match_test()
{
 char	buff[128];

	// Load the svm_lvm_pattern_test micro-code
		sprintf(buff, GetFilePath(MATCH_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	// Init the DD system
		dd_init();

	// Set up Drive period with TSET 1
		/////////////////////////////////////////////////////////////////////////////
		//
		// The period and edge delays are programmed as shown below:
		//
		//				   T0					T0					T0
		//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
		//
		// Tset1 Drive Period  
		// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~|_____________________
		// Drive_Data  ____|~~~~~~~~~~~~~~~~~~~~|_____________________
		// Compare_Window ________________|~~|_____________________________
		//

		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*7,CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*7,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);

	// Close driver connect and bus connect relays on channels 0 and 1
		ddp->OnePinRelay (ALLPINS, 15, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, 15, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, 16, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, 16, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		WaitmSec(3);
} // setup_match_test

bool check_hram_expected_to_actual (unsigned short hram_data[], unsigned short hram_expected_data[],
									int num_locs_in_hram_to_check)
{
 // compares the two arrays to each other for each element
 // at any address that doesn't match, annotates to checker output the address of the failure
 bool	they_match = true; // innocent until proven guilty
 char	buff[128];
 int	i,
		j,
		total_elements_to_check,
		number_errors = 0;


	total_elements_to_check = num_locs_in_hram_to_check * 4;	// there are 4 registers per location in Hram

	// Verify Hram data with Hram expected data
		j = 0;
		for (i = 0; i < total_elements_to_check; i=i+4) {
			if ((hram_data[i+0] & 0xF) != (hram_expected_data[j] & 0xF)) {
				they_match = false;
				sprintf (buff,"    Hram Memory at Address = 0x%X FAILED", i/4);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      Data Read = 0x%.4X Data Expected = 0x%.4X", (hram_data[i] & 0xF), (hram_expected_data[j] & 0xF));	
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    Hram Memory Verification ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					break;
				} // if tester
			} // if hram_data
			j++;
		} // for i
	return they_match;
} // check_hram_expected_to_actual

