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
// | Software Module Name  :	DPCSendtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_waveform_send_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau and Brett Werner
// |
// | Description:	This module verifies the functionality of the Waveform Send Memory.
// |				The test is performed as an 8 step process:
// |					1) 16 bit parallel
// |					2) 12 bit serial Least Significant Bit First (LSBF)
// |					3) 12 bit serial Most Significant Bit First (MSBF)
// |					4) 16 bit serial Least Significant Bit First (LSBF)
// |					5) 16 bit serial Most Significant Bit First (MSBF)
// |					6) 20 bit serial Least Significant Bit First (LSBF)
// |					7) 20 bit serial Most Significant Bit First (MSBF)
// |
// |				Each test utilizies the waveform send memory as the source of data 
// |				to be captured in the history memory.  The outline for each test follows:
// |					* Load the send memory with the particular patterns 
// |					* Configure the mode of operation for the send memory
// |					* Burst a pattern that sources from the send memory
// |					* Read the history memory and compare it to a array we create to verify operation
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
	void waveform_send_setup (void);
	void waveform_send_delay_setup (void);
	void Transfer_HramPin_to_array (int slot, long array_declared_size, unsigned short hram_data[]);
	bool check_array_to_array (unsigned short array1[], unsigned short expected_array2[],
							   int total_elements_to_check);
	void DPCSendtestCleanUp (void);


int DPCSendtest (int slot, int dlogNumber)
{
 bool			test_failed 	= false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short p_send_data1[P_SR_SIZE], 
				p_send_data2[P_SR_SIZE],  
				s12_send_data[S12_SR_SIZE],
				s16_send_data[S16_SR_SIZE], 
				s20lsb_send_data[S20_SR_SIZE],		// takes two words for every data point 
				s20msb_send_data[S20_SR_SIZE],		// takes two words for every data point
				hram_data[S20_SR_SIZE*20*4],		// # of vectors * 20bits per send data point * 4words per 16 channels
				hram_expected_data[S20_SR_SIZE*20*4], 
				send_data, 
				h, 
				i, 
				j, 
				k, 
				temp, 
				expected, 
				create, mask_bit,
				mask_nibble;	// big enough to hold 16 channels of failed channels
 signed short	wavedata_element,
				bit_in_vector,
				chansEntirePincard; 				// four data registers (expect//history memory)
 signed long	Shift_reg;
 int			bit_in_send, 
				history_reg_one_of_four, 
				nibble_in_history_reg, 
				history_index, 
				clean, 
				one_bit_mask,
				copy_from,
				modId=1;

	sprintf (buff,"DPC Send Data Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_SEND_MEMORY_TEST)) {
		sprintf (buff,"...DPC Send Data Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Send Data Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Create parallel 16 bit send data
		send_data = 0xFFFF; 		// start with 1's and shift 0 from MSB
		for (i=0; i<P_SR_SIZE; i++) {
			p_send_data1[i] = send_data;
			if (send_data == 0)
				send_data = 0xFFFF;
			else 
				send_data = send_data / 2;
		} // for i

	// Creat walking one
		Shift_reg = 0;
		for (i=0; i<P_SR_SIZE; i++) {
			p_send_data2[i] = Shift_reg; 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001; 	
			if (Shift_reg == 0x10000) 
				Shift_reg = 0x0000; 
		} // for i

	// Create serial 12 bit send data
		Shift_reg = 0;
		for (i=0; i<S12_SR_SIZE; i++) {
			s12_send_data[i] = Shift_reg; 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001; 	
			if (Shift_reg == 0x1000) 
				Shift_reg = 0x0000; 
		} // for i

	// Create serial 16 bit LSBF send data walking one from LSB to MSB, data is used for both LSBF and MSBF tests
		Shift_reg = 0;
		for (i=0; i<S16_SR_SIZE; i++) { 
			s16_send_data[i] = Shift_reg; 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001; 	
			if (Shift_reg == 0x10000) 
				Shift_reg = 0x0000; 
		} // for i

	// Create serial 20 bit LSBF send data walking one LSB to MSB
		Shift_reg = 0;
		for (i= 0; i<(S20_SR_SIZE); i+=2) { 
			s20lsb_send_data[i]   = Shift_reg;			// should only copy the bottom half
			s20lsb_send_data[i+1] = Shift_reg >> 16;	// just the top 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001; 	
			if (Shift_reg == 0x00100000) 
				Shift_reg = 0x0000; 
		} // for i

	// Create serial 20 bit MSBF using 20 bit LSBF data, 
		for (i=0; i<(S20_SR_SIZE); i+=2) {
			s20msb_send_data[i+1] =  s20lsb_send_data[i];
			s20msb_send_data[i]   =  s20lsb_send_data[i+1];
		} // for i

	// define parallel and serial waveforms
		// define parallel waveforms...
			ddp->SendWaveformMap(modId, P_SEND_NAME1, P_SR_SIZE, P_N_BITS, DDP_PARALLEL);
			ddp->SendWaveformMap(modId, P_SEND_NAME2, P_SR_SIZE, P_N_BITS, DDP_PARALLEL);
		// define serial waveforms allocated in send ram
			ddp->SendWaveformMap(modId, S12_SEND_L_NAME, S12_SR_SIZE, S12_N_BITS, DDP_SERIAL_LSB);
			ddp->SendWaveformMap(modId, S16_SEND_L_NAME, S16_SR_SIZE, S16_N_BITS, DDP_SERIAL_LSB);
			ddp->SendWaveformMap(modId, S20_SEND_L_NAME, S20_SR_SIZE/2, S20_N_BITS, DDP_SERIAL_LSB);
			ddp->SendWaveformMap(modId, S12_SEND_M_NAME, S12_SR_SIZE, S12_N_BITS, DDP_SERIAL_MSB);
			ddp->SendWaveformMap(modId, S16_SEND_M_NAME, S16_SR_SIZE, S16_N_BITS, DDP_SERIAL_MSB);
			ddp->SendWaveformMap(modId, S20_SEND_M_NAME, S20_SR_SIZE/2, S20_N_BITS, DDP_SERIAL_MSB);

	// Initialize the DDsystem
		waveform_send_setup();
		ddp->Format (OUTPUTS,DDP_RZ );

	// load the waveforms in the send memory
		ddp->SendLoad (P_SEND_NAME1, p_send_data1, ALLPINS);
		ddp->SendLoad (P_SEND_NAME2, p_send_data2, ALLPINS);
		ddp->SendLoad (S12_SEND_L_NAME, s12_send_data);
		ddp->SendLoad (S16_SEND_L_NAME, s16_send_data);
		ddp->SendLoad (S20_SEND_L_NAME, s20lsb_send_data);
		ddp->SendLoad (S12_SEND_M_NAME, s12_send_data);
		ddp->SendLoad (S16_SEND_M_NAME, s16_send_data);
		ddp->SendLoad (S20_SEND_M_NAME, s20msb_send_data);

	///////////////////// Parallel Test Wait till opcode=start /////////////////////
		sprintf (buff,"  DPC Parallel 16 Bit <Wait till OPCODE = start>...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the parallel send data and wait for "start" micro-code
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START);
			safe_burst ("parallel_16_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			for (h = 0; h <= 1; h++) {		// create a 2 loop data array, each of size P_SR_SIZE
				send_data = 0xFFFF; 		// start with 1's and shift 0
				for (i = 0; i < ((P_SR_SIZE*2) - 1) ; i++) {
					for (j = 0; j <= 3; j++) {
						mask_nibble = 0x000F;
						mask_bit = 1;
						expected = 0;
						temp = send_data >> (j*4);
						temp = temp & mask_nibble;
						for (k=1; k<=4; k++) {
							create = temp & mask_bit;
							if (create >= 1) 
							{	create = 1;
								create = create << (k-1)*4;
							} // if create
							expected = expected | create;
							mask_bit = mask_bit << 1;
						} // for k
						hram_expected_data[((i*4)+(j)) + ((P_SR_SIZE*4)*h)] = expected; 
					} // for j
					if (send_data == 0)
						send_data = 0xFFFF;
					else send_data = send_data / 2;
				} // for i
			} // for h

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, P_SR_SIZE*2);

			if (check_array_to_array (hram_data , hram_expected_data, P_SR_SIZE*2) == false) {
				tester->SetFailed();
				test_failed 	= true;
				sprintf (buff,"  ...DPC Parallel 16 Bit <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else { 
				sprintf (buff,"  ...DPC Parallel 16 Bit <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Parallel 16 Bit <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails();
			ddp->ClearAFR (ALLPINS);

	//////////////////// Parallel Test wait until vector COUNT	= 0 ////////////////////
		sprintf (buff,"  DPC Parallel 16 Bit <Wait till Vector = zero> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		// Initialize P_SR_SIZE locations and trigger hram
			hram_init(slot, P_SR_SIZE);

		// Trigger and start the parallel send data and wait for "zero" 
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START); // gets us going!

			// load counters command 
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);

			ddp->SendEnable (P_SEND_NAME2, DDP_SEND_TRIGGER_ZERO);	// Jump to this pattern at Vector=0 from P1
			safe_burst ("parallel_16_zero", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			// each bit in send becomes a nibble in hram, 4 nibbles times 4 words is 16 pin channels
			send_data = 0x7FFF; // should have missed the first vector 
			for (history_index = 0; history_index < (P_SR_SIZE-1); history_index++) { // turn the bits into nibbles, not F's ... 1's (Drive)
				 for (clean=0; clean<=3; clean++)	// ok i want to or in 0x01 into each nibble, so clean them out
					hram_expected_data [history_index * 4 + clean] =0;
				 for (bit_in_send=0; bit_in_send <=15; bit_in_send++) {
					nibble_in_history_reg = ((bit_in_send%4)*4);
					history_reg_one_of_four = ((bit_in_send)/4) ; 
					if (((one_bit_mask=0x01) << bit_in_send) & (send_data))
						hram_expected_data[(history_index * 4) + history_reg_one_of_four] |= (0x01 << nibble_in_history_reg);
				} // for bit_in_send
				if (send_data == 0)
				send_data = 0xFFFF;
				else send_data = send_data / 2;
			} // for history_index
			Shift_reg = 0;
			for ( ; history_index < ((P_SR_SIZE*2)-1); history_index++) { // start where I left off
				for (clean=0; clean<=3; clean++)	// ok i want to or in 0x01 into each nibble, so clean them out
					hram_expected_data [history_index * 4 + clean] =0;
				for (bit_in_send=0; bit_in_send <=15; bit_in_send++) {
					nibble_in_history_reg = ((bit_in_send%4)*4);
					history_reg_one_of_four = ((bit_in_send)/4);
					if ((one_bit_mask=0x01 << bit_in_send) & (Shift_reg))
						hram_expected_data[(history_index * 4) + history_reg_one_of_four] |= (0x01 << nibble_in_history_reg);
				} // for bit_in_send
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0) Shift_reg = 0x0001;
					if (Shift_reg == 0x10000) Shift_reg = 0x0000;
			} // for history_index 
			for  (	; history_index < ((P_SR_SIZE)*2); history_index ++) { // go back two!! we need to put zeros in them
				for (history_reg_one_of_four = 0; history_reg_one_of_four<=3; history_reg_one_of_four++) {
					hram_expected_data[ (history_index * 4) + history_reg_one_of_four] = 0;
				} // for  history_reg_one_of_four	// the last two elements are zero because the last vector caught up with the one we missed the first time ie next opcode!
			} // for history_index					// in the beginning. And in the second

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, P_SR_SIZE);

			if (check_array_to_array (hram_data , hram_expected_data, P_SR_SIZE) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait till Vector = zero> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else {
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait till Vector = zero> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Parallel 16 Bit <Wait till Vector = zero>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails(); 
			ddp->ClearAFR (ALLPINS);

	//////////////////// 16 Bit Parallel WAIT FOR "Next Op-Code" ////////////////////
		sprintf (buff, "  DPC Parallel 16 Bit <Wait till OPCODE = Next> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize P_SR_SIZE locations and trigger hram
			hram_init(slot,P_SR_SIZE);

		// Trigger and start the parallel send data and wait for "next" micro-code
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START); // get us going
			// load counters command 
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);

			ddp->SendEnable (P_SEND_NAME2, DDP_SEND_TRIGGER_NEXT);	// when next is encountered goto this pattern
			safe_burst ("parallel_16_next", PATTERN_BURST_TIME_OUT);
		
		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0;
			for (history_index=0; history_index < ((P_SR_SIZE)); history_index++) { // start on data point 1, 0 is from first send array
				for (clean=0; clean<=3; clean++)
					hram_expected_data [history_index * 4 + clean] =0;
				for (bit_in_send=0; bit_in_send <=15; bit_in_send++) {
					nibble_in_history_reg = ((bit_in_send%4)*4);
					history_reg_one_of_four = ((bit_in_send)/4);
					if ((one_bit_mask=0x01 << bit_in_send) & (Shift_reg))
						hram_expected_data[(history_index * 4) + history_reg_one_of_four] |= (0x01 << nibble_in_history_reg);
				} // for bit_in_send
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x10000)
					Shift_reg = 0x0000;
			} // for history_index
			// where we left off.. next 256 locations, but copy them from the beginning to simulate wrap around
			for (copy_from=0 ; history_index < ((P_SR_SIZE*2)), copy_from < (P_SR_SIZE); history_index++, copy_from++) {
				for (history_reg_one_of_four=0; history_reg_one_of_four <=3; history_reg_one_of_four++) {
					hram_expected_data [history_index * 4 + history_reg_one_of_four] =
					hram_expected_data [copy_from * 4 + history_reg_one_of_four];
				} // for history_reg_one_of_four
			} // for copy_from

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, P_SR_SIZE*2);

			if (check_array_to_array (hram_data , hram_expected_data, P_SR_SIZE*2) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait till OPCODE = Next> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array 
			else {
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait till OPCODE = Next> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Parallel 16 Bit <Wait till OPCODE = Next>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails(); 
			ddp->ClearAFR (ALLPINS);

	//////////////////// SERIAL 12 BIT LSBF TEST wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 12bit LSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S16_SR_SIZE*15+10 locations and trigger hram
			hram_init (slot,S16_SR_SIZE*15+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S12_SEND_L_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_12_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0x0000;
			for ( wavedata_element=0; wavedata_element < S12_SR_SIZE  ; wavedata_element ++ ) {
				for (bit_in_vector=0; bit_in_vector <=11; bit_in_vector++) {
					send_data = ( (Shift_reg & (0x0001 << bit_in_vector)) == (0x0001 << bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode			   
					for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++)  // copy it into the four history (16 channel) regs per Vector
						hram_expected_data [ chansEntirePincard + (bit_in_vector*4) + (wavedata_element *12*4) ] =	send_data;
				} // for bit_in_vector	
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0x0000)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x1000)
					Shift_reg = 0x0000;
			} // for wavedata_element

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, S12_SR_SIZE*12);

			if (check_array_to_array (hram_data , hram_expected_data, (S12_SR_SIZE*12)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 12bit LSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else {
				sprintf (buff, "  ...DPC Serial 12bit LSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 12bit LSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails();
			ddp->ClearAFR (ALLPINS);

	//////////////////// SERIAL 12 BIT MSBF TEST  wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 12bit MSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S12_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot,S12_SR_SIZE*2+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S12_SEND_M_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_12_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0;
			for ( wavedata_element=0; wavedata_element < S12_SR_SIZE; wavedata_element ++ ) { // 4 * number of elemnets containing bits 
				//(We have a Zero in the walking one 12 bits/ 12 elements + 1 more elementr for zero)
				for (bit_in_vector=0; bit_in_vector <=11; bit_in_vector++)	{
					send_data = ( (Shift_reg & (0x800 >> bit_in_vector)) == (0x800 >> bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode				 
					for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++)  // copy it into the four history (16 channel) regs per Vector
						hram_expected_data [ chansEntirePincard + (bit_in_vector* 4) + (wavedata_element *12* 4) ] = send_data;
				} // for bit_in_vector	
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x1000)
					Shift_reg = 0x0000;
			} // for wavedata_element

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, S12_SR_SIZE*12);

			if (check_array_to_array (hram_data , hram_expected_data, (S12_SR_SIZE*12)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 12bit MSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array 
			else {
				sprintf (buff, "  ...DPC Serial 12bit MSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 12bit MSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails();
			ddp->ClearAFR (ALLPINS);

	//////////////////// SERIAL 16 bit LSBF TEST wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 16bit LSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S12_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot,S16_SR_SIZE*2+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S16_SEND_L_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_16_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0; // synthesize send data that should be in history memory
			for ( wavedata_element=0; wavedata_element < S16_SR_SIZE; wavedata_element ++ ){ // 4 * number of vectors containing bits 
				for (bit_in_vector=0; bit_in_vector <=15; bit_in_vector++) {
					send_data = ( (Shift_reg & (0x0001 << bit_in_vector)) == (0x0001 << bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode			   
					for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++){ // copy it into the four history (16 channel) regs per Vector
						hram_expected_data [ chansEntirePincard + (bit_in_vector *4) + (wavedata_element * 16 *4) ] = send_data; }	
				} // for bit_in_vector	
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x10000)
					Shift_reg = 0x0000;
			} // for wavedata_element		//(We have a Zero in the walking one 16 bits/ 16 vectors + 1 more vector for zero)

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, S16_SR_SIZE*16);

			if (check_array_to_array (hram_data , hram_expected_data, (S16_SR_SIZE*16)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 16bit LSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else {
				sprintf (buff, "  ...DPC Serial 16bit LSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 16bit LSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails();
			ddp->ClearAFR (ALLPINS);

	//////////////////// SERIAL 16 bit MSB TEST wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 16bit MSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S16_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot,S16_SR_SIZE*2+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S16_SEND_M_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_16_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0;
			for ( wavedata_element=0; wavedata_element < S16_SR_SIZE; wavedata_element ++ ) {// 4 * number of vectors containing bits 
				for (bit_in_vector=0; bit_in_vector<=15; bit_in_vector++) {
					send_data = ( (Shift_reg & (0x8000 >> bit_in_vector)) == (0x8000 >> bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode			   
				for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++)  // copy it into the four history (16 channel) regs per Vector
					hram_expected_data [ chansEntirePincard + (bit_in_vector * 4) + (wavedata_element * 16* 4) ] = send_data; } 
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x10000)
					Shift_reg = 0x0000;
			} // for wavedata_element

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, S16_SR_SIZE*16);

			if (check_array_to_array (hram_data , hram_expected_data, (S16_SR_SIZE*16)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 16bit MSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else {
				sprintf (buff, "  ...DPC Serial 16bit MSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 16bit MSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails(); 
			ddp->ClearAFR (ALLPINS);
			
	//////////////////// SERIAL 20 bit LSB TEST wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 20bit LSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S20_SR_SIZE*2+10 locations and trigger hram
			hram_init( slot, S20_SR_SIZE*2+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S20_SEND_L_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_20_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0;
			for ( wavedata_element=0; wavedata_element < (S20_SR_SIZE) ; wavedata_element ++ )	{
				for (bit_in_vector=0; bit_in_vector <=19; bit_in_vector++)	{
					send_data = ( (Shift_reg & (0x0001 << bit_in_vector)) == (0x0001 << bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode			   
					for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++)  // copy it into the four history (16 channel) regs per Vector
						hram_expected_data [ chansEntirePincard + (bit_in_vector * 4) + (wavedata_element * 20 * 4) ] = send_data;
				} // for bit_in_vector
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x00100000)
					Shift_reg = 0x0000;
			} // for wavedata_element

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, (S20_SR_SIZE*20));

			if (check_array_to_array (hram_data , hram_expected_data, ((S20_SR_SIZE/2)*20)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 20bit LSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array 
			else {
				sprintf (buff, "  ...DPC Serial 20bit LSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 20bit LSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails(); 
			ddp->ClearAFR (ALLPINS);

	//////////////////// SERIAL 20 bit MSB TEST wait for opcode = start ////////////////////
		sprintf (buff, "  DPC Serial 20bit MSBF <Wait till OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize S20_SR_SIZE*2+10 locations and trigger hram
			hram_init( slot, S20_SR_SIZE*2+10);

		// Trigger and start the serial send data and wait for "start" micro-code
			ddp->SendEnable (S20_SEND_M_NAME, DDP_SEND_TRIGGER_START);
			safe_burst ("serial_20_start", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
		// initialize Hram expected data array
			Shift_reg = 0;
			for ( wavedata_element=0; wavedata_element < S20_SR_SIZE; wavedata_element ++ ) {// 4 * number of elements containing bits 
				for (bit_in_vector=0; bit_in_vector <=19; bit_in_vector++) {
					send_data = ( (Shift_reg & (0x80000 >> bit_in_vector)) == (0x80000 >> bit_in_vector) ) ? 0x1111 : 0x0000 ; // direction of this shift denotes lsb mode				 
					for (chansEntirePincard=0; chansEntirePincard <=3; chansEntirePincard++)  // copy it into the four history (16 channel) regs per Vector
						hram_expected_data [ chansEntirePincard + (bit_in_vector * 4) + (wavedata_element * 20 * 4) ] = send_data;
				} // for bit_in_vector		//(We have a Zero in the walking one 20 bits/ 20 elements + 1 more element	for zero) << 1
				Shift_reg = Shift_reg << 1;
				if (Shift_reg == 0)
					Shift_reg = 0x0001;
				if (Shift_reg == 0x00100000)
					Shift_reg = 0x0000;
			} // for wavedata_element

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, (S20_SR_SIZE*20));

			if (check_array_to_array (hram_data , hram_expected_data,  ((S20_SR_SIZE/2)*20)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 20bit MSBF <Wait till OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array
			else {
				sprintf (buff, "  ...DPC Serial 20bit MSBF <Wait till OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Serial 20bit MSBF <Wait till OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up for next test
			ddp->ClearFails(); 
			ddp->ClearAFR (ALLPINS);

	//////////////////// 16 Bit Parallel "Wait for pattern jump and OPCODE = START" ////////////////////
		sprintf (buff, "  DPC Parallel 16 Bit <Wait for pattern jump and OPCODE = start> ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize P_SR_SIZE locations and trigger hram
			hram_init(slot,P_SR_SIZE);

		// Trigger and start the parallel send data and wait for "start" micro-code
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START); // get us going
			safe_burst ("parallel_16_pattern_jump", PATTERN_BURST_TIME_OUT);

		// Verify all channels passed by looking at the data in the HRAM.
			// initialize Hram expected data for the first 16 elements in the first data array
				send_data = 0xFFFF; 		// start with 1's and shift 0
				for (i = 0; i <= 15 ; i++) {
					for (j = 0; j <= 3; j++) {
						mask_nibble = 0x000F;
						mask_bit = 1;
						expected = 0;
						temp = send_data >> (j*4);
						temp = temp & mask_nibble;
						for (k=1; k<=4; k++) {
							create = temp & mask_bit;
							if (create >= 1)
							{	create = 1;
								create = create << (k-1)*4;
							} // if create
							expected = expected | create;
							mask_bit = mask_bit << 1;
						} // for k
						hram_expected_data[(i*4)+j] = expected;
					} // for j
					if (send_data == 0)
						send_data = 0xFFFF;
					else send_data = send_data / 2;
				} // for i

			// initialize Hram expected data for the next 4 vectors during loading of the address and vectors, the data is held constant
				send_data = 0x0001; 		// the last thing sent was 0x0001
				for (i = 16; i <= 19 ; i++) {
					for (j = 0; j <= 3; j++) {
						mask_nibble = 0x000F;
						mask_bit = 1;
						expected = 0;
						temp = send_data >> (j*4);
						temp = temp & mask_nibble;
						for (k=1; k<=4; k++) {
							create = temp & mask_bit;
							if (create >= 1) 
							{	create = 1;
								create = create << (k-1)*4;
							} // if create
							expected = expected | create;
							mask_bit = mask_bit << 1;
						} // for k
						hram_expected_data[(i*4)+j] = expected;
					} // for j
				} // for i

			// initialize Hram expected data for the next 256 vectors of the second data array
				Shift_reg = 0;
				for (history_index=20; history_index < (P_SR_SIZE+20); history_index++) { 
					for (clean=0; clean<=3; clean++)
						hram_expected_data [history_index * 4 + clean] =0;
					for (bit_in_send=0; bit_in_send <=15; bit_in_send++) {
						nibble_in_history_reg = ((bit_in_send%4)*4);
						history_reg_one_of_four = ((bit_in_send)/4);
						if ((one_bit_mask=0x01 << bit_in_send) & (Shift_reg))
							hram_expected_data[(history_index * 4) + history_reg_one_of_four] |= (0x01 << nibble_in_history_reg);
					} // for bit_in_send
					Shift_reg = Shift_reg << 1;
					if (Shift_reg == 0) 
						Shift_reg = 0x0001; 	
					if (Shift_reg == 0x10000)
						Shift_reg = 0x0000; 	
				} // for history_index

			// There are 2 loops of data in the second data array.	So create the expected hram data for the second loop.
				Shift_reg = 0;
				for (history_index=(P_SR_SIZE+20); history_index < ((P_SR_SIZE*2+20)); history_index++) { 
					for (clean=0; clean<=3; clean++)
						hram_expected_data [history_index * 4 + clean] =0;
					for (bit_in_send=0; bit_in_send <=15; bit_in_send++) {
						nibble_in_history_reg = ((bit_in_send%4)*4);
						history_reg_one_of_four = ((bit_in_send)/4);
						if ((one_bit_mask=0x01 << bit_in_send) & (Shift_reg))
							hram_expected_data[(history_index * 4) + history_reg_one_of_four] |= (0x01 << nibble_in_history_reg);
					} // for bit_in_send
					Shift_reg = Shift_reg << 1;
					if (Shift_reg == 0) 
						Shift_reg = 0x0001;
					if (Shift_reg == 0x10000)
						Shift_reg = 0x0000;
				} // for history_index

		// read and verify Hram data to hram expect data
			ddp->HRAMReadPinData (ALLPINS, hram_data, 0, (16+4+P_SR_SIZE*2)); // first 16 data points from first data array + 4 Previous during LWAL op-codes + 512 points (256*2)

			if (check_array_to_array (hram_data , hram_expected_data, (16+4+P_SR_SIZE*2)) == false) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait for pattern jump and OPCODE = start> FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if check_array_to_array 
			else {
				sprintf (buff, "  ...DPC Parallel 16 Bit <Wait for pattern jump and OPCODE = start> PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else check_array_to_array

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Parallel 16 Bit <Wait for pattern jump and OPCODE = start>");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

		// Clean up
			DPCSendtestCleanUp ();

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Send Data Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Send Data Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Send Data Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Send Data Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCSendtest


void waveform_send_setup (void)
{
 char	buff[128];
	
	// Load the waveform_send_pattern_test micro-code
		sprintf(buff, GetFilePath(WAVE_SEND_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent (buff);
	
	// Init the DD system
		dd_init();

	// Set up the delays 
		waveform_send_delay_setup();
} // waveform_send_setup

	/////////////////////////////////////////////////////////////////////////////
	// The waveform send test will source data from the waveform send memory to be captured 
	// by the history memory. The timing edges are not involved in the capture process since 
	// data is stored in the history memory via t0 boundaries.	For debug purposes timing 
	// data will be programmed for this test as shown below:
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					 T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// TSET1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~|__|~~~~~~~~~~~~~~~~~|_______
	// Drive_Data  _______|~~~~~~~~~~~|________|~~~~~~~~~~~|__________
	// Compare_Window _______|~~|_________________|~~|________________
	//

// setup delay for the waveform send test
void waveform_send_delay_setup (void)
{
	// Set up the clocks 
		ddp->C0Clock (TSET1, 7);			// Set C0 = 7 mclk periods
		ddp->T0Clock (TSET1, 1);			// Set T0 = 7 mclk periods
		ddp->ClockSelect (ALLPINS, DDP_T0); // Set allpins at T0 rate

	// Drive Enable Window:   start = 0ns, width = 6 mclk's; stop = 6 mclk's
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ,	(1/MCLK_FREQ)*0, (1/MCLK_FREQ)*6,CAL_AC_FLAG);

	// Drive Data Window:	start = 1 mclk, width = 4 mclk's; stop = 5 mclk's
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*5,CAL_AC_FLAG);

	// Compare Window: start = 2 mclk's, width = 1 mclk; stop = 3 mclk's
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,CAL_AC_FLAG);
} // waveform_send_delay_setup


void Transfer_HramPin_to_array (int slot, long array_declared_size, unsigned short hram_data[])
{
	// Get cpu access and auto-inc address enable
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0001 ); // was 3

	// Init address
		unsigned short hram_address = 0;
		SETREG ( dpc, slot, DPC_HRAM_ADDR, hram_address );

	// loads array with history data, Note array is filled 4 times the declared size you pass 
		for (unsigned long i = 0; i < ((unsigned long)array_declared_size * 4); i++) {
			SETREG ( dpc, slot, DPC_HRAM_ADDR, i );
			for (long j = DPC_HRAM_DATA_0; j <= DPC_HRAM_DATA_3; j++)  // 4 words for 16 channels
				hram_data[i*4+(j-DPC_HRAM_DATA_0)] = GETREG (  dpc, slot, j);
		} // for i

	// Disable cpu access to history memory
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0);
} // Transfer_HramPin_to_array


bool check_array_to_array (unsigned short hram_data[], unsigned short hram_expected_data[],
						   int num_locs_in_hram_to_check)
{
 // compares the two arrays to each other for each element
 // at any address that doesn't match, annotates to checker output the address of the failure
 bool	they_match = true; // innocent until proven guilty
 char	buff[128];
 int	i,
		total_elements_to_check,
		number_errors = 0;


	total_elements_to_check = num_locs_in_hram_to_check * 4;	// there are 4 registers per location in Hram

	// Verify Hram data with Hram expected data
		for (i = 0; i < total_elements_to_check; i=i+4)
		{	if ((hram_data[i+0] != hram_expected_data[i+0]) ||
				(hram_data[i+1] != hram_expected_data[i+1]) ||
				(hram_data[i+2] != hram_expected_data[i+2]) ||
				(hram_data[i+3] != hram_expected_data[i+3]))

			{	they_match = false;
				sprintf (buff,"    Hram Memory at Address = 0x%X FAILED", i/4);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      Data Read = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_data[i+3], hram_data[i+2], hram_data[i+1], hram_data[i+0]);  
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      Expected  = 0x%.4X 0x%.4X 0x%.4X 0x%.4X", hram_expected_data[i+3], hram_expected_data[i+2], hram_expected_data[i+1], hram_expected_data[i+0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    Hram Memory Verification ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					break;;
				} // if tester
			} // if hram_data
		} // for i
	return they_match;
} // check_array_to_array


void DPCSendtestCleanUp ( void )
{
 char	buff[128];

	ddp->ClearFails();
	ddp->ClearAFR (ALLPINS);
	// undefine parallel waveforms
		ddp->SendWaveformUnmap(P_SEND_NAME1); 
		ddp->SendWaveformUnmap(P_SEND_NAME2);
	// undefine serial waveforms
		ddp->SendWaveformUnmap( S12_SEND_L_NAME );
		ddp->SendWaveformUnmap( S16_SEND_L_NAME );
		ddp->SendWaveformUnmap( S20_SEND_L_NAME );
		ddp->SendWaveformUnmap( S12_SEND_M_NAME );
		ddp->SendWaveformUnmap( S16_SEND_M_NAME );
		ddp->SendWaveformUnmap( S20_SEND_M_NAME );
	//	unload pattern
		sprintf(buff, GetFilePath(WAVE_SEND_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
} // DPCSendtestCleanUp