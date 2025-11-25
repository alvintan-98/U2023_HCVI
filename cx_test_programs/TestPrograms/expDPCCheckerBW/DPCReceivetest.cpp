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
// | Software Module Name  :	DPCReceivetest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_waveform_receive_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau and Brett Werner
// |
// | Description:	This module verifies the functionality of the Waveform Receive Memory.
// |				The test is performed as a 7 step process:
// |					1) 16 bit parallel
// |					2) 12 bit serial Least Significant Bit First (LSBF)
// |					3) 12 bit serial Most Significant Bit First (MSBF)
// |					4) 16 bit serial Least Significant Bit First (LSBF)
// |					5) 16 bit serial Most Significant Bit First (MSBF)
// |					6) 20 bit serial Least Significant Bit First (LSBF)
// |					7) 20 bit serial Most Significant Bit First (MSBF)
// |
// |				Each test utilizies the waveform send memory as the source of data 
// |				to be captured by the receive memory.  The outline for each test follows:
// |					* Load the send memory with the particular patterns 
// |					* Configure the mode of operation for both send and receive memories
// |					* Burst a pattern that sources from the send memory
// |					* Read the receive memory and compare it one to one to the array we put into send memeory
// |
// |				Each channel is verfied against itself thru the use of timing sets and the ability
// |				to drive data from period N into period N+1.  The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				In each step, the accumulated fail register (AFR), the accumulated fail latch (AFL),
// |				and the receive memory are verified.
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
	bool waveform_receive_verify (unsigned short expected_data[],unsigned short acquired_data[], short int size );
	BOOL safe_acquire_in_progress(	char * WaveName,  double maxtime );
	void waveform_receive_setup (void);
	void DPCReceivetestCleanUp ( int slot );


int DPCReceivetest (int slot, int dlogNumber)
{
 BOOL			test_failed = false,
				sub_test_failed = false,
				accumulated_fail_latch;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short failed_channels[1]; 

 USHORT p_send_data1[P_SR_SIZE*2],
		s12_send_data[S12_SR_SIZE*2],
		s16_send_data[S16_SR_SIZE*2],
		s20lsb_send_data[S20_SR_SIZE*2*2],
		s20msb_send_data[S20_SR_SIZE*2*2],
		s12_receive_data[S12_SR_SIZE*2],
		s16_receive_data[S16_SR_SIZE*2],
		s20lsb_receive_data[S20_SR_SIZE*2*2],
		s20msb_receive_data[S20_SR_SIZE*2*2],
		p_receive_data[P_SR_SIZE*2],
		i,
		Shift_reg,
		send_data;
 int	send_data_pointer=0, // for 256K data vector tests
		total_vectors=0,
		modId	=	1,
		num_fails;


	sprintf (buff,"DPC Receive Data Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_RECEIVE_MEMORY_TEST)) {
		sprintf (buff,"...DPC Receive Data Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Receive Data Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Initialize the DDsystem
		waveform_receive_setup();

	// Create parallel 16 bit send data
		send_data = 0xFFFF; 		// start with 1's and shift 0
		for (i=0; i<P_SR_SIZE; i++) {
			p_send_data1[i] = send_data;
			if (send_data == 0)
				send_data = 0xFFFF;
			else send_data = send_data / 2;
		} // for i
		send_data = 0xFFFF; 		// start with 1's and shift 0
		for (i=P_SR_SIZE; i<P_SR_SIZE*2; i++) {
			p_send_data1[i] = send_data;
			if (send_data == 0)
				send_data = 0xFFFF;
			else send_data = send_data / 2;
		} // for i

	// create serial 12 bit send data 
		Shift_reg = 0;
		for (i=0; i<S12_SR_SIZE; i++) {
			s12_send_data[i] = Shift_reg;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x1000)
				Shift_reg = 0x0000;
		} // for i
		Shift_reg = 0;
		for (i=S12_SR_SIZE; i<S12_SR_SIZE*2; i++) {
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
			s16_send_data[i] =	Shift_reg; // We only need half of the long the bottom half
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001;
			if (Shift_reg == 0x10000) 
				Shift_reg = 0x0000; 
		} // for i
		Shift_reg = 0;
		for (i=S16_SR_SIZE; i<S16_SR_SIZE*2; i++) {
			s16_send_data[i] =	Shift_reg;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x10000)
				Shift_reg = 0x0000;
		} // for i

	//	Create serial 20 bit LSBF send data walking one LSB to MSB
		Shift_reg = 0;
		for (i= 0; i<S20_SR_SIZE; i+=2) { 
			s20lsb_send_data[i] = Shift_reg; // should only copy the bottom half
			s20lsb_send_data[i+1] = Shift_reg >> 16; // just the top 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x00100000)
				Shift_reg = 0x0000;
		} // for i
		Shift_reg = 0;
		for (i= S20_SR_SIZE; i<S20_SR_SIZE*2; i+=2) {
			s20lsb_send_data[i] = Shift_reg;
			s20lsb_send_data[i+1] = Shift_reg >> 16;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x00100000)
				Shift_reg = 0x0000;
		} // for i

	// Create serial 20 bit MSBF using 20 bit LSBF data,
		for (i=0; i<S20_SR_SIZE*2; i+=2) {
			s20msb_send_data[i+1] =  s20lsb_send_data[i];
			s20msb_send_data[i]   =  s20lsb_send_data[i+1];
		} // for i

	// define parallel and serial send waveforms
		ddp->SendWaveformMap(modId, P_SEND_NAME1, P_SR_SIZE, P_N_BITS, DDP_PARALLEL); 
		ddp->SendWaveformMap(modId, S12_SEND_L_NAME, S12_SR_SIZE, S12_N_BITS, DDP_SERIAL_LSB);
		ddp->SendWaveformMap(modId, S16_SEND_L_NAME, S16_SR_SIZE, S16_N_BITS, DDP_SERIAL_LSB);
		ddp->SendWaveformMap(modId, S20_SEND_L_NAME, S20_SR_SIZE, S20_N_BITS, DDP_SERIAL_LSB);
		ddp->SendWaveformMap(modId, S12_SEND_M_NAME, S12_SR_SIZE, S12_N_BITS, DDP_SERIAL_MSB);
		ddp->SendWaveformMap(modId, S16_SEND_M_NAME, S16_SR_SIZE, S16_N_BITS, DDP_SERIAL_MSB);
		ddp->SendWaveformMap(modId, S20_SEND_M_NAME, S20_SR_SIZE, S20_N_BITS, DDP_SERIAL_MSB);

	// load the waveforms in the send memory
		ddp->SendLoad (P_SEND_NAME1, p_send_data1, ALLPINS);
		ddp->SendLoad (S12_SEND_L_NAME, s12_send_data, ALLPINS);
		ddp->SendLoad (S16_SEND_L_NAME, s16_send_data, ALLPINS);
		ddp->SendLoad (S20_SEND_L_NAME, s20lsb_send_data, ALLPINS);
		ddp->SendLoad (S12_SEND_M_NAME, s12_send_data, ALLPINS);
		ddp->SendLoad (S16_SEND_M_NAME, s16_send_data, ALLPINS);
		ddp->SendLoad (S20_SEND_M_NAME, s20msb_send_data, ALLPINS);

	// define parallel and serial receive waveforms
		ddp->AcquireWaveformMap(modId, P_RECEIVE_NAME, P_SR_SIZE*2 , P_N_BITS, DDP_PARALLEL);
		ddp->AcquireWaveformMap(modId, S12_RECEIVE_L_NAME, S12_SR_SIZE*2, S12_N_BITS, DDP_SERIAL_LSB);
		ddp->AcquireWaveformMap(modId, S16_RECEIVE_L_NAME, S16_SR_SIZE*2, S16_N_BITS, DDP_SERIAL_LSB);
		ddp->AcquireWaveformMap(modId, S20_RECEIVE_L_NAME, S20_SR_SIZE*2, S20_N_BITS, DDP_SERIAL_LSB);
		ddp->AcquireWaveformMap(modId, S12_RECEIVE_M_NAME, S12_SR_SIZE*2, S12_N_BITS, DDP_SERIAL_MSB);
		ddp->AcquireWaveformMap(modId, S16_RECEIVE_M_NAME, S16_SR_SIZE*2, S16_N_BITS, DDP_SERIAL_MSB);
		ddp->AcquireWaveformMap(modId, S20_RECEIVE_M_NAME, S20_SR_SIZE*2, S20_N_BITS, DDP_SERIAL_MSB);

	///////////////////// 16 bit parallel /////////////////////
		sprintf (buff,"  DPC Parallel 16 bit Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit parallel send data and wait for "start" micro-code
			ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START); // gets us going!
			ddp->AcquireEnable(P_RECEIVE_NAME, ALLPINS);
			safe_burst ("parallel_16", PATTERN_BURST_TIME_OUT);

		if (safe_acquire_in_progress(P_RECEIVE_NAME, PATTERN_BURST_TIME_OUT)) {
			// we should have acquired every vector, the still acquire flag should be false
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 16 bit Parallel <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 16 bit Parallel Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (P_RECEIVE_NAME, p_receive_data, ALLPINS); 
			if (waveform_receive_verify (p_send_data1, p_receive_data, P_SR_SIZE*2 ))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Parallel 16 bit Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Parallel 16 bit Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Parallel 16 bit Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 12 bit LSBF Receive Test /////////////////////
		sprintf (buff,"  DPC Serial 12 bit LSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		sub_test_failed = false;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 12 bit serial LSBF send data and wait for "start" micro-code
			ddp->SendEnable (S12_SEND_L_NAME, DDP_SEND_TRIGGER_START); // gets us going!
			ddp->AcquireEnable (S12_RECEIVE_L_NAME, SINPIN );
			safe_burst ("Serial_12", PATTERN_BURST_TIME_OUT); 
		
		if (safe_acquire_in_progress(S12_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT)) {
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 12 bit LSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress 
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 12 bit LSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S12_RECEIVE_L_NAME, s12_receive_data, ALLPINS);
			if (waveform_receive_verify (s12_send_data, s12_receive_data, S12_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 12 bit LSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 12 bit LSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 12 bit LSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 12 bit MSBF Receive Test /////////////////////
		sprintf (buff,"  DPC Serial 12 bit MSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		sub_test_failed = false;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 12 bit serial MSBF send data and wait for "start" micro-code
			ddp-> SendEnable (S12_SEND_M_NAME,DDP_SEND_TRIGGER_START); // gets us going!);
			ddp->AcquireEnable (S12_RECEIVE_M_NAME, SINPIN);
			safe_burst ("Serial_12", PATTERN_BURST_TIME_OUT);

		if (safe_acquire_in_progress(S12_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT)) {
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 12 bit MSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 12 bit MSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S12_RECEIVE_M_NAME, s12_receive_data, ALLPINS);
			if (waveform_receive_verify (s12_send_data, s12_receive_data, S12_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 12 bit MSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 12 bit MSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 12 bit MSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 16 bit LSBF Receive Test /////////////////////
		sprintf (buff,"  DPC Serial 16 bit LSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		sub_test_failed = false;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial LSBF send data and wait for "start" micro-code
			ddp-> SendEnable (S16_SEND_L_NAME,DDP_SEND_TRIGGER_START); // gets us going!););
			ddp-> AcquireEnable (S16_RECEIVE_L_NAME, SINPIN );
			safe_burst ("serial_16", PATTERN_BURST_TIME_OUT);

		if (safe_acquire_in_progress(S16_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT)) {
			// we should have acquired every vector, the still acquire flag should be false
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 16 bit LSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 16 bit LSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S16_RECEIVE_L_NAME, s16_receive_data, ALLPINS);
			if (waveform_receive_verify (s16_send_data, s16_receive_data, S16_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed ) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 16 bit LSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 16 bit LSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 16 bit LSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 16 bit MSBF Receive Test /////////////////////
		sprintf (buff,"  DPC  Serial 16 bit MSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
			ddp-> SendEnable (S16_SEND_M_NAME,DDP_SEND_TRIGGER_START); // gets us going!););
			ddp->AcquireEnable (S16_RECEIVE_M_NAME, SINPIN );	
			safe_burst ("serial_16", PATTERN_BURST_TIME_OUT);

		if (safe_acquire_in_progress(S16_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT)) {
			// we should have acquired every vector, the still acquire flag should be false
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 16 bit MSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 16 bit MSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S16_RECEIVE_M_NAME, s16_receive_data, ALLPINS);
			if (waveform_receive_verify (s16_send_data, s16_receive_data, S16_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 16 bit MSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 16 bit MSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 16 bit MSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 20 bit LSBF Receive Test /////////////////////
		sprintf (buff,"  DPC  Serial 20bit LSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		sub_test_failed = false;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
			ddp-> SendEnable (S20_SEND_L_NAME, DDP_SEND_TRIGGER_START); // gets us going!);););
			ddp->AcquireEnable (S20_RECEIVE_L_NAME, SINPIN);
			safe_burst ("serial_20", PATTERN_BURST_TIME_OUT); 

		if (safe_acquire_in_progress(S20_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT)) {
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 20bit LSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 20 bit LSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S20_RECEIVE_L_NAME, s20lsb_receive_data, ALLPINS);	
			if (waveform_receive_verify (s20lsb_send_data, s20lsb_receive_data, S20_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 20 bit LSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 20 bit LSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 20 bit LSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 20 bit MSBF Receive Test /////////////////////
		sprintf (buff,"  DPC Serial 20bit MSBF Receive Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	
		sub_test_failed = false;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
			hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
			ddp-> SendEnable (S20_SEND_M_NAME, DDP_SEND_TRIGGER_START); // gets us going!);););
			ddp->AcquireEnable (S20_RECEIVE_M_NAME, SINPIN);
			safe_burst ("Serial_20", PATTERN_BURST_TIME_OUT); 

		if (safe_acquire_in_progress(S20_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT)) {
			test_failed = true;
			ddp->StopAcquire (modId);
			sprintf (buff,"  ...DPC Receive 20bit MSBF <Receive Acquisition done flag not set after full acquisition> FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if safe_acquire_in_progress
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
				accumulated_fail_latch = ddp->ReadAFL();
				ddp->ReadAFR (AFRPINS, failed_channels);
				num_fails = ddp->HRAMNumberFailures();
				if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
					sub_test_failed = true;
					sprintf ( buff,"    DPC Receive 20 bit MSBF Test FAILED, %d times", num_fails);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if accumulated_fail_latch

			ddp->AcquireRead (S20_RECEIVE_M_NAME, s20msb_receive_data, ALLPINS);	
			if (waveform_receive_verify (s20msb_send_data, s20msb_receive_data, S20_SR_SIZE*2))
				sub_test_failed = true;

			if (sub_test_failed) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff, "  ...DPC Serial 20 bit MSBF Receive Test FAILED");
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			} // if sub_test_failed
			else {
				sprintf (buff, "  ...DPC Serial 20 bit MSBF Receive Test PASSED");
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sub_test_failed
			
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Serial 20 bit MSBF Receive Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // else safe_acquire_in_progress

	// Clean up
		DPCReceivetestCleanUp ( slot );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Receive Data Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Receive Data Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Receive Data Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCReceivetest

// Local Utiliy functions

bool waveform_receive_verify (unsigned short expected_data[], unsigned short acquired_data[], 
							  short int size) 
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short expect_data,
				acquire_data;
 int			i,
				number_errors = 0;

	for (i = 0; i < size; i++) {
		expect_data  = expected_data[i];
		acquire_data = acquired_data[i];
		if (expect_data != acquire_data) {
			test_failed = true;
			sprintf (buff,"    DPC Receive at Address = 0x%X FAILED", i);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"      Expected data  = 0x%.4X Read data  = 0x%.4X", expect_data, acquire_data);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    DPC Receive Memory Verification ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;;
			} // if tester
		} // if expect_data
	}  // for i
	return test_failed;
} // waveform_receive_verify

void waveform_receive_setup (void)
{
 char	buff[128];

	// Load the waveform_send_pattern_test micro-code
		sprintf(buff, GetFilePath(WAVE_RECEIVE_PATTERN_NAME));
		ddp->PatternLoad (buff);
		ddp->PatternCurrent(buff);

	// Init the DD system
		dd_init();
} // waveform_receive_setup

BOOL safe_acquire_in_progress( char * WaveName, double maxtime )
{
 BOOL	result;
 long	startTime,
		stopTime;

	time(&startTime);
	while (difftime( stopTime, startTime) < maxtime)
		time( &stopTime );	 
	ddp-> AcquireInProgress (WaveName, &result);
	return result;
} // safe_acquire_in_progress


void DPCReceivetestCleanUp ( int slot )
{
 char	buff[128];

	// Clear the fails
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);

	// Unmap the acquire memory
		ddp->AcquireWaveformUnmap ( P_RECEIVE_NAME );
		ddp->AcquireWaveformUnmap ( S12_RECEIVE_L_NAME );
		ddp->AcquireWaveformUnmap ( S16_RECEIVE_L_NAME );
		ddp->AcquireWaveformUnmap ( S20_RECEIVE_L_NAME );
		ddp->AcquireWaveformUnmap ( S12_RECEIVE_M_NAME );
		ddp->AcquireWaveformUnmap ( S16_RECEIVE_M_NAME );
		ddp->AcquireWaveformUnmap ( S20_RECEIVE_M_NAME );

	// Unmap memory the send
		ddp->SendWaveformUnmap( P_SEND_NAME1 );
		ddp->SendWaveformUnmap( S12_SEND_L_NAME );
		ddp->SendWaveformUnmap( S16_SEND_L_NAME );
		ddp->SendWaveformUnmap( S20_SEND_L_NAME );
		ddp->SendWaveformUnmap( S12_SEND_M_NAME );
		ddp->SendWaveformUnmap( S16_SEND_M_NAME );
		ddp->SendWaveformUnmap( S20_SEND_M_NAME );
	// Unmap the pattern
		sprintf(buff, GetFilePath( WAVE_RECEIVE_PATTERN_NAME ));
		ddp->PatternUnLoad (buff);
} // DPCReceivetestCleanUp