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
// |				to be captured by the receive memory. The outline for each test follows:
// |					* Load the send memory with the particular patterns 
// |					* Configure the mode of operation for both send and receive memories
// |					* Burst a pattern that sources from the send memory
// |					* Read the receive memory and compare it one to one to the array we put into send memory
// |
// |				Each channel is verfied against itself thru the use of timing sets and the ability
// |				to drive data from period N into period N+1. The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				In each step, the accumulated fail register (AFR), the accumulated fail latch (AFL),
// |				and the receive memory are verified.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	bool waveform_receive_verify (unsigned short expected_data[],unsigned short acquired_data[], short int size, int slot );
	BOOL safe_acquire_in_progress(	const char * WaveName,  double maxtime );
	void waveform_receive_setup (void);
	void DPCReceivetestCleanUp ( int slot );
    int testId(int dlogNumber);

    static int subtestNumber = 0;

CCV_STATE DPCReceivetest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Receive Memory");

 BOOL			accumulated_fail_latch,
                inProgress;
 char			buff[128];
 char			test_name_buff[128];
 unsigned short failed_channels[1];
 CCV_STATE      test_status = CCV_PASSED;
 BOOL           testPassed  = TRUE;

    subtestNumber = 0;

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
		i;

	UINT   Shift_reg;
	USHORT send_data;
 int	modId	=	1,
		num_fails;

		sprintf (test_name_buff, "DPC Receive Data Test");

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
			s12_send_data[i] = Shift_reg & 0xFFFF;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x1000)
				Shift_reg = 0x0000;
		} // for i
		Shift_reg = 0;
		for (i=S12_SR_SIZE; i<S12_SR_SIZE*2; i++) {
			s12_send_data[i] = Shift_reg & 0xFFFF;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x1000)
				Shift_reg = 0x0000;
		} // for i

	// Create serial 16 bit LSBF send data walking one from LSB to MSB, data is used for both LSBF and MSBF tests
		Shift_reg = 0;
		for (i=0; i<S16_SR_SIZE; i++) { 
			s16_send_data[i] =	Shift_reg & 0xFFFF; // We only need half of the long the bottom half
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0) 
				Shift_reg = 0x0001;
			if (Shift_reg == 0x10000) 
				Shift_reg = 0x0000; 
		} // for i
		Shift_reg = 0;
		for (i=S16_SR_SIZE; i<S16_SR_SIZE*2; i++) {
			s16_send_data[i] = Shift_reg & 0xFFFF;
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x10000)
				Shift_reg = 0x0000;
		} // for i

	//	Create serial 20 bit LSBF send data walking one LSB to MSB
		Shift_reg = 0;
		for (i= 0; i<S20_SR_SIZE; i+=2) { 
			s20lsb_send_data[i] = Shift_reg & 0xFFFF; // should only copy the bottom half
			s20lsb_send_data[i+1] = Shift_reg >> 16; // just the top 
			Shift_reg = Shift_reg << 1;
			if (Shift_reg == 0)
				Shift_reg = 0x0001;
			if (Shift_reg == 0x00100000)
				Shift_reg = 0x0000;
		} // for i
		Shift_reg = 0;
		for (i= S20_SR_SIZE; i<S20_SR_SIZE*2; i+=2) {
			s20lsb_send_data[i] = Shift_reg & 0xFFFF;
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
        subtestNumber = 1;
		sprintf (test_name_buff, "DPC Parallel 16 bit Receive Test");
		tester->DLogTestMessage(0, test_name_buff);
		
		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit parallel send data and wait for "start" micro-code
        ddp->SendEnable (P_SEND_NAME1, DDP_SEND_TRIGGER_START); // gets us going!
        ddp->AcquireEnable(P_RECEIVE_NAME, ALLPINS);
        safe_burst ("parallel_16", PATTERN_BURST_TIME_OUT);

        inProgress = safe_acquire_in_progress(P_RECEIVE_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (P_RECEIVE_NAME, p_receive_data, ALLPINS); 
			if (!waveform_receive_verify (p_send_data1, p_receive_data, P_SR_SIZE*2, slot ))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 12 bit LSBF Receive Test /////////////////////
        subtestNumber = 2;
		sprintf (test_name_buff, "DPC Serial 12 bit LSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);

		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 12 bit serial LSBF send data and wait for "start" micro-code
        ddp->SendEnable (S12_SEND_L_NAME, DDP_SEND_TRIGGER_START); // gets us going!
        ddp->AcquireEnable (S12_RECEIVE_L_NAME, SINPIN );
        safe_burst ("Serial_12", PATTERN_BURST_TIME_OUT); 
    
        inProgress = safe_acquire_in_progress(S12_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S12_RECEIVE_L_NAME, s12_receive_data, ALLPINS);
			if (!waveform_receive_verify (s12_send_data, s12_receive_data, S12_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 12 bit MSBF Receive Test /////////////////////
        subtestNumber = 3;
		sprintf (test_name_buff, "DPC Serial 12 bit MSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);

		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 12 bit serial MSBF send data and wait for "start" micro-code
        ddp-> SendEnable (S12_SEND_M_NAME,DDP_SEND_TRIGGER_START); // gets us going!);
        ddp->AcquireEnable (S12_RECEIVE_M_NAME, SINPIN);
        safe_burst ("Serial_12", PATTERN_BURST_TIME_OUT);

        inProgress = safe_acquire_in_progress(S12_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S12_RECEIVE_M_NAME, s12_receive_data, ALLPINS);
			if (!waveform_receive_verify (s12_send_data, s12_receive_data, S12_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress

	///////////////////// SERIAL 16 bit LSBF Receive Test /////////////////////
        subtestNumber = 4;
		sprintf (test_name_buff, "DPC Serial 16 bit LSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);
		
		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial LSBF send data and wait for "start" micro-code
        ddp-> SendEnable (S16_SEND_L_NAME,DDP_SEND_TRIGGER_START); // gets us going!););
        ddp-> AcquireEnable (S16_RECEIVE_L_NAME, SINPIN );
        safe_burst ("serial_16", PATTERN_BURST_TIME_OUT);

        inProgress = safe_acquire_in_progress(S16_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S16_RECEIVE_L_NAME, s16_receive_data, ALLPINS);
			if (!waveform_receive_verify (s16_send_data, s16_receive_data, S16_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 16 bit MSBF Receive Test /////////////////////
        subtestNumber = 5;
		sprintf (test_name_buff, "DPC Serial 16 bit MSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);

		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
        ddp-> SendEnable (S16_SEND_M_NAME,DDP_SEND_TRIGGER_START); // gets us going!););
        ddp->AcquireEnable (S16_RECEIVE_M_NAME, SINPIN );	
        safe_burst ("serial_16", PATTERN_BURST_TIME_OUT);

        inProgress = safe_acquire_in_progress(S16_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S16_RECEIVE_M_NAME, s16_receive_data, ALLPINS);
			if (!waveform_receive_verify (s16_send_data, s16_receive_data, S16_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 20 bit LSBF Receive Test /////////////////////
        subtestNumber = 6;
		sprintf (test_name_buff, "DPC Serial 20 bit LSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);

		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
        ddp-> SendEnable (S20_SEND_L_NAME, DDP_SEND_TRIGGER_START); // gets us going!);););
        ddp->AcquireEnable (S20_RECEIVE_L_NAME, SINPIN);
        safe_burst ("serial_20", PATTERN_BURST_TIME_OUT); 

        inProgress = safe_acquire_in_progress(S20_RECEIVE_L_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S20_RECEIVE_L_NAME, s20lsb_receive_data, ALLPINS);	
			if (!waveform_receive_verify (s20lsb_send_data, s20lsb_receive_data, S20_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress


	///////////////////// SERIAL 20 bit MSBF Receive Test /////////////////////
        subtestNumber = 7;
		sprintf (test_name_buff, "DPC Serial 20 bit MSBF Receive Test");
		tester->DLogTestMessage(0, test_name_buff);
	
		testPassed = TRUE;

		// Initialize P_SR_SIZE*2+10 locations and trigger hram
		hram_init(slot, P_SR_SIZE*2+10);

		// Trigger and start the 16 bit serial MSBF send data and wait for "start" micro-code
        ddp-> SendEnable (S20_SEND_M_NAME, DDP_SEND_TRIGGER_START); // gets us going!);););
        ddp->AcquireEnable (S20_RECEIVE_M_NAME, SINPIN);
        safe_burst ("Serial_20", PATTERN_BURST_TIME_OUT); 

        inProgress = safe_acquire_in_progress(S20_RECEIVE_M_NAME, PATTERN_BURST_TIME_OUT);
        sprintf (buff, "Acquire is done"); 
        testPassed &= tester->DLog(testId(1), test_name_buff, inProgress, 
                           0, 0, U_INT, buff, slot, 0);

        if (inProgress) {
		    ddp->StopAcquire (modId);
        }
		else {
			// Read the Accumulated Fail Latch (AFL) and the Accumulated Fail Register (AFR)
            accumulated_fail_latch = ddp->ReadAFL();
            ddp->ReadAFR (AFRPINS, failed_channels);
            num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testId(2), test_name_buff, accumulated_fail_latch, 
                           FALSE, FALSE, U_INT, buff, slot, 0);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testId(3), test_name_buff, failed_channels[0], 
                           0, 0, U_HEX16, buff, slot, 0);

			ddp->AcquireRead (S20_RECEIVE_M_NAME, s20msb_receive_data, ALLPINS);	
			if (!waveform_receive_verify (s20msb_send_data, s20msb_receive_data, S20_SR_SIZE*2, slot))
				testPassed = FALSE;

			if ( !testPassed) {
				test_status = CCV_FAILED;
			}
			
		} // else safe_acquire_in_progress

	// Clean up
		DPCReceivetestCleanUp ( slot );

    tester->DLogFlush(); // Flush buffer before it overflow shared memory buffer of 500k.

	return test_status;
} // DPCReceivetest

// Local Utiliy functions

bool waveform_receive_verify (unsigned short expected_data[], unsigned short acquired_data[], 
							  short int size, int slot) 
{
 char			buff[128];
 unsigned short expect_data,
				acquire_data;
 int			i;
 int			number_errors = 0;
 bool           test_status = true; // status of whole test

	for (i = 0; i < size; i++) {
		expect_data  = expected_data[i];
		acquire_data = acquired_data[i];
        if (acquire_data != expect_data) {
            test_status = false;
		    sprintf (buff,"at Address = 0x%X", i);
            tester->DLog(testId(4), "DPC Receive Memory", acquire_data, 
                       expect_data, expect_data, U_HEX16, buff, slot, 0);
            number_errors++;
            if (tester->GetModeVarBool (STOP_ON_ERROR) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "DPC Receive Memory Verification ABORTED Early");
                break;;
            }
        }
	}  // for i

	return test_status; // return true if pass, false otherwise
} // waveform_receive_verify

void waveform_receive_setup (void)
{
	// Load the waveform_send_pattern_test micro-code
		const char *patPath = tester->GetFilePath(WAVE_RECEIVE_PATTERN_NAME);
		ddp->PatternLoad (patPath);
		ddp->PatternCurrent(patPath);

	// Init the DD system
		dd_init();
} // waveform_receive_setup

BOOL safe_acquire_in_progress( const char * WaveName, double maxtime )
{
 BOOL	result;
	time_t startTime;
	time_t stopTime;

	time(&startTime);
	stopTime = startTime + (long) maxtime;
	while (startTime < stopTime)
		time( &startTime );	 
	ddp-> AcquireInProgress (WaveName, &result);
	return result;
} // safe_acquire_in_progress


void DPCReceivetestCleanUp ( int slot )
{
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
		const char *patPath = tester->GetFilePath(WAVE_RECEIVE_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);
} // DPCReceivetestCleanUp

int testId(int dlogNumber)
{
    int number;
    // there are 4 different types of dlog message
    number = abs(DPCCK_AUTONUM) * (((subtestNumber - 1) * 4) + dlogNumber);
    return number;
}

