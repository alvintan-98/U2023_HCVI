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
// | Software Module Name  :	DPCRegtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies all registers on the board by performing 
// |				a sliding 1 thru a field of 0's test on each register.
// |
// |				The test is performed as a 12 step process as follows:
// |					 1) Verify the basic Board Registers
// |					 2) Verify the Small Vector Memory Registers
// |					 3) Verify the Large Vector Memory registers
// |					 4) Verify the History Memory Registers
// |					 5) Verify the Waveform Receive Memory Registers
// |					 6) Verify the Waveform Send Memory Registers
// |					 7) Verify the Asynchronous Receive Memory Registers
// |					 8) Verify the Pin Electronic Registers
// |					 9) Verify the PMU Registers
// |					10) Verify the SyncBus Registers
// |					11) Verify the Sample&Hold Memory Registers
// |					12) Verify the Fedex Control Registers
// |
// |		Note:
// |			A sliding 1 thru a field of 0's test is performed as follows:
// |				For (write_data = 1; write_data <= last bit position; write_data shift to left 1 bit)
// |					Mask off bits you can't write
// |					Write register with write data masked
// |					Read register and mask off bits you couldn't write
// |					if (read register data masked != write register data masked) 
// |						report error
// |				} // for write_data
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-APR-2002	BW	  Added testing with HRAM reg test for functionality of HRAM fail counters per channel For FPGA rev 2 implementations only!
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




	// BW BW BW /////////////// New Defines and constants for HRAM fail counters

	#define HRAM_INCREMENT_FAIL_CNT 0x04
	#define HRAM_FAIL_CNT_GLOBAL_CLEAR  0x08

// Local Utilities
	void Lvm_Reg_Failed (int slot, unsigned long address, PBoardRegDef regAddr, unsigned short expect_data0, unsigned short read_data0);
	bool board_reg_test (int slot);
	bool svm_reg_test (int slot);
	bool lvm_reg_test (int slot);
	bool history_reg_test (int slot);
	bool waveform_receive_reg_test (int slot);
	bool waveform_send_reg_test (int slot );
	bool test_send_data_reg (int slot, int address, unsigned short mask);
	bool arec_reg_test (int slot);
	bool pin_electronics_reg_test (int slot);
	bool pmu_reg_test (int slot);
	bool fedex_control_reg_test (int slot);
	bool ads_reg_test (int slot);
	bool tmu_syncbus_reg_test (int slot);
	bool sample_hold_reg_test (int slot);
	bool read_fpga_rev (int slot, int address, int fpga_rev, unsigned short mask);

int DPCRegistertest (int slot, int dlogNumber)
{
 bool	test_failed = false;
 char	buff[128],
		test_name_buff[128],
		slot_num_buff[32];

	sprintf (buff,"DPC Register Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_REG_TEST)) {
		sprintf (buff,"...DPC Register Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// A data bus integrity test is performed on all registers.
	if (!board_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if board_reg_test
	if (!svm_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if svm_reg_test
	if (!lvm_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if lvm_reg_test
	if (!history_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if history_reg_test
	if (!waveform_receive_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if waveform_receive_reg_test
	if (!waveform_send_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if waveform_send_reg_test
	if (!arec_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if arec_reg_test
	if (!pin_electronics_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if pin_electronics_reg_test
	if (!pmu_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if pmu_reg_test
	if (!tmu_syncbus_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if tmu_syncbus_reg_test
	if (!sample_hold_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if sample_hold_reg_test
	if (!fedex_control_reg_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if fedex_control_reg_test

/*	
	if (!ads_reg_test(slot))  {
		test_failed = true;
		if (tester->GetModeVarBool(STOP_ON_ERROR))
			return TEST_FAILED;
	} // if ads_reg_test
*/

	// clean up
		fedex_init(slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
	return !test_failed;
} // DPCRegistertest

bool board_reg_test ( int slot )
{

 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Board Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// board registers, Page 0x0
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_SBI_PPROM, DPC_SHARC_FPGA_REV, mask))
			test_failed = true;

		mask = 0x0007;
		if (!test_reg (slot, DPC_SBI_PPROM, mask))
			test_failed = true;

		mask = 0x000E;
		if (!test_reg (slot, DPC_SBI_IRQ_EN, mask))
			test_failed = true;

		mask = 0x000F;
		if (!test_reg (slot, DPC_SBI_CSR, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SBI_PCR, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Board Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Board Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Board Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // board_reg_test

bool svm_reg_test ( int slot )
{

 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Svm Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// svm registers, Page 0x1
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_SVM_STATUS, DPC_SVM_FPGA_REV, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_svm_reg (slot, DPC_SVM_ADDR_LO, mask))
			test_failed = true;
		if (!test_svm_reg (slot, DPC_SVM_DATA_0, mask))
			test_failed = true;
		if (!test_svm_reg (slot, DPC_SVM_DATA_1, mask))
			test_failed = true;
		if (!test_svm_reg (slot, DPC_SVM_DATA_2, mask))
			test_failed = true;
		if (!test_svm_reg (slot, DPC_SVM_DATA_3, mask))
			test_failed = true;
		if (!test_svm_reg (slot, DPC_SVM_DATA_4, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Svm Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Svm Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Svm Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // svm_reg_test

bool lvm_reg_test ( int slot )
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask, 
				readword,
				readwordmask;
 int			i;

	sprintf (buff,"  DPC Lvm Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	// lvm Control register, Page 0x2
		mask = 0x000F;
		if (!test_reg (slot, DPC_LVM_CONTROL, mask))
			test_failed = true;

	// Init Dram controller   
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0002);   // Refreash disabled
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0003);   // LVM init (toggle LSB)
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0002);   // keep refresh disabled

		// wait until LVM controller idle
			for (i = 0; i < 0x00FF; i++) {					   
				readword = GETREG (dpc, slot, DPC_LVM_STATUS);
				readwordmask = readword & 0x00FF;
				if (readwordmask == OEM_16_NULL)
						break;
			} // for i
		if (i >= 0x00FF) {
			test_failed = true;
			sprintf(buff,"    LVM Initialize in SLOT %d TIMEOUT waiting for SDRAM Init FAILED", slot);
			ShowTraceMessage(buff,MESSAGE_TYPE_ERROR);
			return !test_failed;
		} // if i
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0000);	 // refresh enable

	// lvm registers, Page 0x2
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_LVM_STATUS, DPC_LVM_FPGA_REV, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_reg (slot, DPC_LVM_ADDR_LO, mask))
			test_failed = true;
		mask = 0x00FF;
		if (!test_reg (slot, DPC_LVM_ADDR_HI, mask))
			test_failed = true;

		mask = 0x7777;
		if (!test_lvm_reg (slot, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Lvm Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Lvm Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Lvm Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // lvm_reg_test

bool history_reg_test ( int slot )
{
 // History RAM Reg's 
  
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC History Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// Enable cpu access to history memory
		SETREG (dpc, slot, DPC_HRAM_CONTROL, 0x1);

	// hram registers, Page 0x3
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_HRAM_STATUS, DPC_HRAM_FPGA_REV, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_reg (slot, DPC_HRAM_ADDR, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_HRAM_DATA_0, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_HRAM_DATA_1, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_HRAM_DATA_2, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_HRAM_DATA_3, mask))
			test_failed = true;

		mask = 0x0000;
		if (!test_reg (slot, DPC_HRAM_AFR, mask))
			test_failed = true;

		mask = 0x0FFF;
		if (!test_reg (slot, DPC_HRAM_CONTROL, mask))
			test_failed = true;
		
	// BEGIN BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW  //
	// Modified starting 04/05/2002 Brett Werner to Add History Failure count per channel test to register set 
	unsigned short reg_read;	
	reg_read = GETREG (dpc, slot, DPC_HRAM_STATUS);
	reg_read  = (reg_read & 0xFF00) >> 8;

	if (reg_read < 2)
	{	// The FPGa rev is a 1
		sprintf (buff, "Aborting Functionality test of HRAM fail count per channel due to Revision of FPGA not being >= 2.0");
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);                
	}
	else
	{	// FPGa rev is not a 1 ! 
		//////////////// Testing HRAM Fail Counter Data paths .. Walking one in field of zeros' Write then verify

		unsigned short low_write, high_write, low_read, high_read;
		unsigned short fail_counter, bitshift;
		unsigned long bitshiftword, next_carry; 
		unsigned long bits_rollover, expect_roll_over_word, composite_fail_count, breakDownHighExpected, breakDownLowExpected;

		for (fail_counter = 0; fail_counter < 16; fail_counter++) 
		{	SETREG (dpc, slot, DPC_HRAM_FCOUNTER_ADDR, fail_counter); // point to channel's fail counter 
				for (bitshift = 0; bitshift < 32; bitshift ++)
				{	bitshiftword = 1 << bitshift;
					low_write = bitshiftword & 0xFFFF; high_write = bitshiftword >> 16;
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO, low_write); 
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI, high_write);
					low_read  =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
					high_read =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI); 

					if (low_read == low_write && high_read == high_write)
					{}
					else
						{ // bad stuff
							sprintf (buff,"HRAM FAIL counter Channel %i highWrite: 0x%.4X lowwrite 0x%.4X  highread 0x%.4X lowread 0x%.4X", 
							fail_counter, high_write, low_write, high_read, low_read);
							ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);                
							test_failed = true;
						}				
				}
		} // Fail counter
		
		////////////// Testing HRAM Fail Counter operation, Carries from bit to bit 
			for (fail_counter = 0; fail_counter < 16; fail_counter++) 
			{	bits_rollover = expect_roll_over_word = low_write = high_write =0;
				SETREG (dpc, slot, DPC_HRAM_FCOUNTER_ADDR, fail_counter);				// point to channel's fail counter 
				SETREG (dpc, slot, DPC_HRAM_CONTROL, HRAM_FAIL_CNT_GLOBAL_CLEAR);		// Clear all the counters 	

				for (next_carry =0 ; next_carry < 33 ; next_carry++)	
				{	expect_roll_over_word = 0x01 << next_carry;
					if (next_carry == 32) 
						expect_roll_over_word =0;	
					
					breakDownHighExpected = expect_roll_over_word >> 16;
					breakDownLowExpected = expect_roll_over_word & 0xFFFF;
		
					SETREG (dpc, slot, DPC_HRAM_CONTROL, HRAM_INCREMENT_FAIL_CNT); 
					low_read  =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO);
					high_read =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI); 
					composite_fail_count = 	low_read | 	(high_read << 16);
					if (composite_fail_count == expect_roll_over_word)
					{}
					else
					{ // bad stuff
						sprintf (buff,"got 0x%.4X %.4X after preloading HRAM 32bit FAIL counter with 0x%.4X %.4X then incrementing. Expected 0x%.4X %.4X for channel %i", 
						high_read, low_read, high_write, low_write, breakDownHighExpected, breakDownLowExpected, fail_counter);
						ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);                
						test_failed = true;
					}
			
					bits_rollover	|= 0x01 << next_carry;  // one walks in from right  
					high_write		= bits_rollover >> 16;
					low_write		= bits_rollover & 0xFFFF;	
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO, low_write);
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI, high_write);
				}
			} // Fail counter
	
		//////////////// Testing global clear for all counters 
			for (fail_counter = 0; fail_counter < 16; fail_counter++) // load them all up first with some data
			{	high_write = 0x5555; low_write = 0xAAAA;
				SETREG (dpc, slot, DPC_HRAM_FCOUNTER_ADDR, fail_counter); // point to channel's fail counter 
				SETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO, low_write);
				SETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI, high_write);
			}

			SETREG (dpc, slot, DPC_HRAM_CONTROL, HRAM_FAIL_CNT_GLOBAL_CLEAR); // Clear all the counters 	
			
			for (fail_counter = 0; fail_counter < 16; fail_counter++) 
			{	low_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
				high_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI);  
				if (low_read == 0 && high_read == 0)
				{}
				else // bad stuff they should have cleared 
				{	sprintf (buff,"got 0x%.4X %.4X after preloading 32bit counter with 0x%.4X %.4X then setting global clear bit. expected 0x0000 0000 for channel %i", 
					high_read, low_read, high_write, low_write, fail_counter);
					ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);                
					test_failed = true;
				}
			}
	} // The FPGA rev is not a 1 !
	
	// END BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW BW  //

	//////////////////////////////////////////////////////////////////////////////////////////////////////////		
	// clean up
	// Disable cpu access to history memory
			SETREG (dpc, slot, DPC_HRAM_CONTROL, 0x0);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC History Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC History Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC History Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // history_reg_test

bool waveform_receive_reg_test ( int slot )
{
 // Receive Memory Reg's
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Waveform Receive Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// waveform receive registers, Page 0x4
		mask = 0xFF00;	
		if (!read_fpga_rev (slot, DPC_RRAM_STATUS, DPC_SEND_REC_FPGA_REV, mask))
			test_failed = true;

		mask = 0xF0FF;
		if (!test_reg (slot, DPC_RRAM_CONTROL_SELECT, mask))
			test_failed = true;
	
		// Allow CPU access to the receive memory address and data registers
			SETREG (dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x4000);
			SETREG (dpc, slot, DPC_RRAM_STATUS, 0x0002);
	
		mask = 0xFFFF;
		if (!test_reg (slot, DPC_RRAM_ADDR_LO, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_RRAM_DATA, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_RRAM_VEC_LO, mask))
			test_failed = true;
	
		mask = 0x0003;
		if (!test_reg (slot, DPC_RRAM_ADDR_HI, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_RRAM_VEC_HI, mask))
			test_failed = true;
		if (!test_receive_status_reg (slot, DPC_RRAM_STATUS, mask))
			test_failed = true;

		// test the read only waveform receive address and vector counters
			if (!test_receive_counters (slot))
				test_failed = true;

	// Clean up
		SETREG (dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_STATUS, 0x0002);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Waveform Receive Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Waveform Receive Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Waveform Receive Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // waveform_receive_reg_test
	
bool waveform_send_reg_test ( int slot )
{
// Send Memory Reg's
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Waveform Send Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	// waveform send registers, Page 0x5
		mask = 0xE00F;
		if (!test_reg (slot, DPC_SRAM_SHIFT_CONTROL, mask))
			test_failed = true;
	
		// Enable access to the send registers and memory
			SETREG (dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x4000);
	
		mask = 0xFFFF;
		if (!test_reg (slot, DPC_SRAM_NEXT_ADDR_LO, mask))
			test_failed = true;
		if (!test_send_data_reg (slot, DPC_SRAM_DATA, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SRAM_NEXT_VEC_LO, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SRAM_SERIAL_CHAN_SELECT, mask))
			test_failed = true;
	
		mask = 0x0003;
		if (!test_reg (slot, DPC_SRAM_NEXT_ADDR_HI, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SRAM_NEXT_VEC_HI, mask))
			test_failed = true;

		// test the read only waveform send address and vector registers & counters
			if (!test_send_counters (slot))
				test_failed = true;

	// Clean up
		SETREG (dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Waveform Send Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Waveform Send Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Waveform Send Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // waveform_send_reg_test

bool arec_reg_test ( int slot )
{
// Asynchronous Receive Reg's
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC AREC Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	// AREC registers, Page 0x6
		mask = 0xFFFF;
		if (!test_reg (slot, DPC_ARAM_ADDR_LO, mask))
			test_failed = true;
	
		mask = 0x0003;
		if (!test_reg (slot, DPC_ARAM_ADDR_HI, mask))
			test_failed = true;
	
		mask = 0xFFFF;
		if (!test_arec_data_reg(slot))
			test_failed = true;
	
		mask = 0xFF7E;
		if (!test_reg (slot, DPC_ARAM_CONTROL, mask))
			test_failed = true;

		if (!test_arec_counters(slot))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC AREC Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC AREC Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC AREC Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // arec_reg_test

bool pin_electronics_reg_test ( int slot )
{
 // Pin Electronics Control Reg's
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Pin Electronics Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	// Pin electronics registers, Page 0x7
		mask = 0xFFFF;
		if (!test_reg (slot, DPC_PE_CONTROL_0, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_CONTROL_1, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_RELAY_CONTROL_0, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_RELAY_CONTROL_1, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_RELAY_CONTROL_2, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_RELAY_CONTROL_3, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_PE_RELAY_CONTROL_4, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Pin Electronics Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Pin Electronics Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Pin Electronics Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // pin_electronics_reg_test

bool pmu_reg_test ( int slot )
{
 // Pin Electronics Measurement Reg's
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC PMU Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	// PMU registers, Page 0x8
		mask = 0x01FF;
		if (!test_reg (slot, DPC_PMU_CONTROL, mask))
			test_failed = true;

		mask = 0x0FFF;
		if (!test_reg (slot, DPC_PMU_FV_LEVEL, mask))
			test_failed = true;

		if (!test_reg (slot, DPC_PMU_FI_LEVEL, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC PMU Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC PMU Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC PMU Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // pmu_reg_test

bool tmu_syncbus_reg_test ( int slot )
{
 // Tmu and SyncBus Reg's 
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC Tmu & SyncBus Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// tmu & SyncBus registers, Page 0x8
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_TMU_SYNC_STATUS, DPC_TMU_SYNC_BUS_FPGA_REV, mask))
			test_failed = true;

		mask = 0x7FFF;
		if (!test_reg (slot, DPC_TMU_SELECT, mask))
			test_failed = true;

		mask = 0x0007;
		if (!test_reg (slot, DPC_TMU_ENABLE, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_reg (slot, DPC_SYNC_ENABLE, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SYNC_POLAR, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SYNC_SELECT_0, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SYNC_SELECT_1, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SYNC_SELECT_2, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_SYNC_SELECT_3, mask))
			test_failed = true;

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Tmu & SyncBus Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Tmu & SyncBus Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Tmu & SyncBus Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // tmu_syncbus_reg_test


bool sample_hold_reg_test ( int slot )
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask, 
				channel, 
				sample_hold_reg;

	sprintf (buff,"  DPC Sample & Hold Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// Sample & Hold Registers, Page 0x9
		channel = 0;
		mask	= 0x0001;
		if (!test_channel_reg (slot, channel, DPC_CHAN_SH_CONTROL, mask))
			test_failed = true;

	// This test will verify the reference levels for channel 0 ONLY
		mask	   = 0x0FFF;
		// Enable sample and hold cpu access
			SETPINREG (dpc, slot, channel, DPC_CHAN_SH_CONTROL, 0x0000);

		for (sample_hold_reg = DPC_CHAN_VIH; sample_hold_reg <= DPC_CHAN_VC; sample_hold_reg++) {
			if (!test_channel_reg (slot, channel, sample_hold_reg, mask))
			 test_failed = true;
		} // for sample_hold_reg

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Sample & Hold Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Sample & Hold Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Sample & Hold Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // sample_hold_reg_test

bool fedex_control_reg_test ( int slot )
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask, 
				reg_write, 
				channel, 
				fedex_control_reg;

	sprintf (buff,"  DPC FEDEX Control Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// Fedex control registers, Page 0xB
		reg_write  = 0;
			
		mask	   = 0xFFFF;
		for (channel = 0; channel <= 15; channel++) {
			for (fedex_control_reg = DPC_CHAN_CONTROL; fedex_control_reg <= DPC_DELAY_LOCKED_LOOP_MAX; fedex_control_reg++) {
				if (!test_channel_reg (slot, channel, fedex_control_reg, mask))
				 test_failed = true;
			} // for fedex_control_reg
		} // for channel

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC FEDEX Control Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC FEDEX Control Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC FEDEX Control Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // fedex_control_reg_test

bool ads_reg_test ( int slot )
{
 // ADS RAM Reg's 
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mask;

	sprintf (buff,"  DPC ADS Register Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);
	// Enable cpu access to ads memory
		SETREG (dpc, slot, DPC_ADS_CONTROL, 0x1);

	// ads registers, Page 0xC
		mask = 0xFF00;
		if (!read_fpga_rev (slot, DPC_ADS_STATUS, DPC_ADS_FPGA_REV, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_reg (slot, DPC_ADS_ADDR, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_ADS_DATA_0, mask))
			test_failed = true;
		if (!test_reg (slot, DPC_ADS_DATA_1, mask))
			test_failed = true;

		mask = 0xFFFF;
		if (!test_reg (slot, DPC_ADS_CONTROL, mask))
			test_failed = true;
	// clean up
		// Disable cpu access to ads memory
			SETREG (dpc, slot, DPC_ADS_CONTROL, 0x0);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC ADS Register Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC ADS Register Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC ADS Register Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // ads_reg_test

// ************************** SUB Tests **************************

bool read_fpga_rev (int slot, int address, int fpga_rev, unsigned short mask)
{
 bool			test_failed  = false;
 char			buff[128];
 unsigned short reg_read,
				reg_read_mask;

 PBoardRegDef	regAddr;
	
	reg_read = GETREG (dpc, slot, address);
	reg_read_mask  = (reg_read & mask) >> 8;
	regAddr  = GETADDR ( dpc, slot, address );
	sprintf (buff,"    FPGA at Address: 0x%.4X Page: 0x%.1X is Rev %d", (regAddr->offset), (regAddr->page), reg_read_mask);
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (reg_read_mask < fpga_rev ) 
	{
		test_failed = true;
		regAddr  = GETADDR ( dpc, slot, address );
		sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", (regAddr->offset), (regAddr->page));
		ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
		sprintf (buff,"        Reg Expected = 0x%.2X Reg Read = 0x%.2X", fpga_rev, reg_read_mask);
		ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
	} // if reg_read_mask
	return !test_failed;
} // read_fpga_rev

bool test_reg (int slot, int address, unsigned short mask)
{
 bool			test_failed  = false;
 char			buff[128];
 unsigned short reg_write, 
				reg_read,
				reg_write_mask,
				reg_read_mask;

 PBoardRegDef	regAddr;
	
	for (reg_write = 0x0001; reg_write != OEM_16_NULL; (reg_write = reg_write << 1)) 
	{
		reg_write_mask = (reg_write & mask);
		SETREG (dpc, slot, address, reg_write_mask);
		reg_read = GETREG (dpc, slot, address);
		reg_read_mask  = reg_read & mask;

		if (reg_read_mask != reg_write_mask) 
		{
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, address );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", (regAddr->offset), (regAddr->page));
			ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", reg_write_mask, reg_read_mask);
			ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
		} // if reg_read_mask
	} // for reg_write
	SETREG (dpc, slot, address, 0x0000); // Clear the register before exiting
	return !test_failed;
} // test_reg

bool test_svm_reg (int slot, int address, short mask)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short reg_write,
				reg_read,
				reg_write_mask,
				reg_read_mask;
 PBoardRegDef	regAddr;

	for (reg_write = 0x0001; reg_write != 0x0000; (reg_write = reg_write << 1)) {
		// Get cpu write access to the SVM memory
			SETREG (dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_MODE+DPC_SBI_CR_SVM_ACCESS) );

		reg_write_mask = (reg_write & mask);
		SETREG (dpc, slot, address, reg_write_mask);

		// Get cpu read access to svm memory
			SETREG (dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_SVM_ACCESS );

		reg_read = GETREG (dpc, slot, address);
		reg_read_mask	= reg_read & mask;
		if (reg_read_mask != reg_write_mask) 
		{ 
			test_failed = true;
			regAddr 	= GETADDR ( dpc, slot, address );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED",regAddr->offset, regAddr->page);
			ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", reg_write_mask, reg_read_mask);
			ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
		} // if reg_read_mask
	} // for reg_write

	// Clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);
		SETREG (dpc, slot, address, 0x0000);	// Clear the register before exiting

	return !test_failed;
} // test_svm_reg

bool test_lvm_reg (int slot, short maskp)
{
 bool			test_failed = false;
 unsigned short i, 
				address_low, 
				address_high, 
				mem_write0, 
				mem_write1, 
				mem_write2, 
				mem_write3, 
				mem_expect0,
				mem_expect1, 
				mem_expect2, 
				mem_expect3;
 unsigned long	address;

	// Get cpu access in write mode to the LVM Memory
		SETREG (dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS));

	address 		= 0x00000000;
	address_high	= (unsigned short) (address >> 16);
	address_low 	= (unsigned short) address;
	SETREG (dpc, slot, DPC_LVM_ADDR_HI, address_high);
	SETREG (dpc, slot, DPC_LVM_ADDR_LO, address_low );
	mem_write0	= 0;
	mem_write1	= 0;
	mem_write2	= 0;
	mem_write3	= 0;
	SETREG (dpc, slot, DPC_LVM_DATA_0, mem_write0 );
	SETREG (dpc, slot, DPC_LVM_DATA_1, mem_write1 );
	SETREG (dpc, slot, DPC_LVM_DATA_2, mem_write2 );
	SETREG (dpc, slot, DPC_LVM_DATA_3, mem_write3 );

	// use the global command register to increment thru the address field
		for (i = 0; i <= 7; i++) 
			SETREG (dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR+DPC_SBI_CR_LVM_WRITE_ALL));

	// Read 0's write incrementing 5's
		mem_expect0 = (0x0000 & LVM_DATA_MASK);
		mem_expect1 = (0x0000 & LVM_DATA_MASK);
		mem_expect2 = (0x0000 & LVM_DATA_MASK);
		mem_expect3 = (0x0000 & LVM_DATA_MASK);
		mem_write0	= (0x5555 & LVM_DATA_MASK);
		mem_write1	= (0x6666 & LVM_DATA_MASK);
		mem_write2	= (0x7777 & LVM_DATA_MASK);
		mem_write3	= (0x8888 & LVM_DATA_MASK);
		if (!test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
											mem_write0,  mem_write1,  mem_write2,  mem_write3))
			test_failed = true;
	
	// Read incrementing 5's write incrementing A's
		mem_expect0 = (0x5555 & LVM_DATA_MASK);
		mem_expect1 = (0x6666 & LVM_DATA_MASK);
		mem_expect2 = (0x7777 & LVM_DATA_MASK);
		mem_expect3 = (0x8888 & LVM_DATA_MASK);
		mem_write0	= (0xAAAA & LVM_DATA_MASK);
		mem_write1	= (0x9999 & LVM_DATA_MASK);
		mem_write2	= (0x8888 & LVM_DATA_MASK);
		mem_write3	= (0x7777 & LVM_DATA_MASK);
		if (!test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
											mem_write0,  mem_write1,  mem_write2,  mem_write3))
			test_failed = true;
	
	// Read incrementing A's write 0's
		mem_expect0 = (0xAAAA & LVM_DATA_MASK);
		mem_expect1 = (0x9999 & LVM_DATA_MASK);
		mem_expect2 = (0x8888 & LVM_DATA_MASK);
		mem_expect3 = (0x7777 & LVM_DATA_MASK);
		mem_write0	= (0x0000 & LVM_DATA_MASK);
		mem_write1	= (0x0000 & LVM_DATA_MASK);
		mem_write2	= (0x0000 & LVM_DATA_MASK);
		mem_write3	= (0x0000 & LVM_DATA_MASK);
		if (!test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
											mem_write0,  mem_write1,  mem_write2,  mem_write3))
			test_failed = true;
	
	// Clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);

	return !test_failed;
} // test_lvm_reg

bool test_lvm_register_cache (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
										unsigned short mem_expect2, unsigned short mem_expect3,
										unsigned short mem_write0,	unsigned short mem_write1,
										unsigned short mem_write2,	unsigned short mem_write3)
{
 bool			test_failed = false;
 unsigned short read_data0, 
				read_data1, 
				read_data2, 
				read_data3, 
				expect_data0, 
				expect_data1,
				expect_data2, 
				expect_data3, 
				write_data0, 
				write_data1, 
				write_data2, 
				write_data3,
				address_high, 
				address_low;
 short			i;
 unsigned long	address;
 PBoardRegDef	regAddr;

	// Get cpu read access to the LVM Memory
		SETREG (dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_LVM_ACCESS );

	address = 0x00000000;
	address_high = (unsigned short) (address >> 16);
	address_low  = (unsigned short) address;
	SETREG (dpc, slot, DPC_LVM_ADDR_HI, address_high);
	SETREG (dpc, slot, DPC_LVM_ADDR_LO, address_low);

	expect_data0 = mem_expect0;
	expect_data1 = mem_expect1;
	expect_data2 = mem_expect2;
	expect_data3 = mem_expect3;
	write_data0  = mem_write0;
	write_data1  = mem_write1;
	write_data2  = mem_write2;
	write_data3  = mem_write3;

	// read 8 lvm locations
	for (i = 0; i <= 7; i++) {
		read_data0 = GETREG (dpc, slot, DPC_LVM_DATA_0);
		read_data1 = GETREG (dpc, slot, DPC_LVM_DATA_1);
		read_data2 = GETREG (dpc, slot, DPC_LVM_DATA_2);
		read_data3 = GETREG (dpc, slot, DPC_LVM_DATA_3);
		if (read_data0 != expect_data0) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_0 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data0, read_data0);
		} // if read_data0
		if (read_data1 != expect_data1) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_1 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data1, read_data1);
		} // if read_data1
		if (read_data2 != expect_data2) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_2 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data2, read_data2);
		} // read_data2
		if (read_data3 != expect_data3) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_3 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data3, read_data3);
		} // if read_data3

		// Get next lvm vector data
			SETREG (dpc, slot, DPC_SBI_LCR, 0x0408 );

		// if memory is being verified for inc. or dec. pattern; otherwise it's cleared
		if ((expect_data0 != 0) | (expect_data1 != 0) |
			(expect_data2 != 0) | (expect_data3 != 0)) {
				expect_data0 = ((expect_data0 + 0x1111) & LVM_DATA_MASK);
				expect_data1 = ((expect_data1 + 0x1111) & LVM_DATA_MASK);
				expect_data2 = ((expect_data2 + 0x1111) & LVM_DATA_MASK);
				expect_data3 = ((expect_data3 + 0x1111) & LVM_DATA_MASK);
		} // if expect_data0
	} // for i

	// Get cpu access in write mode to the LVM Memory
		SETREG (dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS) );
		SETREG (dpc, slot, DPC_LVM_ADDR_HI, address_high);
		SETREG (dpc, slot, DPC_LVM_ADDR_LO, address_low );

	// write 8 lvm locations
		for (i = 0; i <= 7; i++) {
			SETREG (dpc, slot, DPC_LVM_DATA_0, write_data0 );
			SETREG (dpc, slot, DPC_LVM_DATA_1, write_data1 );
			SETREG (dpc, slot, DPC_LVM_DATA_2, write_data2 );
			SETREG (dpc, slot, DPC_LVM_DATA_3, write_data3 );
			write_data0 = ((write_data0 + 0x1111) & LVM_DATA_MASK);
			write_data1 = ((write_data1 + 0x1111) & LVM_DATA_MASK);
			write_data2 = ((write_data2 + 0x1111) & LVM_DATA_MASK);
			write_data3 = ((write_data3 + 0x1111) & LVM_DATA_MASK);

			// Write data and increment lvm address
				SETREG (dpc, slot, DPC_SBI_LCR, 0x0C0C );
		} // for i

	// clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);

	return !test_failed;
} // test_lvm_register_cache

bool test_send_data_reg (int slot, int address, unsigned short mask)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short reg_write, 
				reg_read, 
				reg_write_mask, 
				reg_read_mask, 
				address_low, 
				address_high,
				count_low, 
				count_high;
 unsigned long	mem_address,
				counter;
 PBoardRegDef	regAddr;

	mem_address 	= 0x00000000;
	counter 		= MAX_SND_ADD;
	address_low 	= (unsigned short) mem_address;
	address_high	= (unsigned short) (mem_address >>16);
	count_low		= (unsigned short) counter;
	count_high		= (unsigned short) (counter >>16);
	
	SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_HI, address_high);
	SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_LO, address_low );
	SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_HI, count_high);
	SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_LO, count_low );

	// load counters and load immediate command 
		SETREG (dpc, slot, DPC_SRAM_TRIG, 0x0008);

	for (reg_write = 0x0001; reg_write != OEM_16_NULL; (reg_write = reg_write << 1)) {
		reg_write_mask = (reg_write & mask);
		SETREG (dpc, slot, address, reg_write_mask);

		// load counters and load immediate command 
			SETREG (dpc, slot, DPC_SRAM_TRIG, 0x0008);

		reg_read  = GETREG (dpc, slot, address);
		reg_read_mask	= reg_read & mask;
		if (reg_read_mask != reg_write_mask) {
			test_failed = true;
			regAddr 	= GETADDR ( dpc, slot, address );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", slot,regAddr->offset, regAddr->page);
			ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", reg_write_mask, reg_read_mask);
			ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
		} // If reg_read_mask
	} // for reg_write

	return !test_failed;
} // test_send_data_reg
 
bool test_arec_data_reg ( int slot )
{
 bool			status = true;
 bool			test_failed = false;
 char			buff[128];
 unsigned short reg_write, 
				reg_read, 
				reg_expect, 
				address_low,
				address_high,
				i;
 unsigned long	address;
 PBoardRegDef	regAddr; 

	// test AREC data register by shifting a 1 in a field of zeros on 16 memory locations
	
	// Initialize the address and enable CPU access
		address = MAX_AREC_ADD;
		address_high = (unsigned short) (address >> 16);
		address_low  = (unsigned short) address;
		SETREG (dpc, slot, DPC_ARAM_ADDR_HI, address_high);
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, address_low );
		// Cpu write mode access and CPU Trigger the AREC Memory to get write access
			SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0080 ); // reset state machine
			SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0041 );

	// write the data
		for (i = 0x0001; i != OEM_16_NULL; (i = i << 1))
			SETREG (dpc, slot, DPC_ARAM_DATA, i );

	// perform 3 dummy write operations to write last 3 data from the pipeline
		reg_write	= 0;
		SETREG (dpc, slot, DPC_ARAM_DATA, reg_write );
		SETREG (dpc, slot, DPC_ARAM_DATA, reg_write );
		SETREG (dpc, slot, DPC_ARAM_DATA, reg_write ); 
	
	// read and verify
	// start by initializing the starting address and enable CPU access
		address 	= MAX_AREC_ADD;
		address_high = (unsigned short) (address >> 16);
		address_low  = (unsigned short) address;
		SETREG (dpc, slot, DPC_ARAM_ADDR_HI, address_high);
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, address_low );

		// Cpu read mode access and CPU Trigger the AREC Memory to get read access
			SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0080 );	// reset state machine
			SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0001 );

	// perform 4 dummy read operations to synchronize strobes. 
		// GETMEMREG set to false  performs ONLY one read operation, 
		// GETMEMREG set to true performs two read operations = to GETREG
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false); // One read for STI Bus
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false); // 4 more for AREC Pipeline
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);

	// auto decrement thru the address field for 16 locations
	for (i = 0x0001; i != OEM_16_NULL; (i = i << 1)) {
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_expect	= i;
		if (reg_read != reg_expect) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, DPC_ARAM_DATA );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", regAddr->offset, regAddr->page);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected 0x%.4X, Reg Read 0x%.4X",reg_expect, reg_read);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		} // if reg_read
	} // for i

	// Clean up
		SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0000);

	return !test_failed;
} // test_arec_data_reg


bool test_receive_status_reg (int slot, int address, unsigned short mask)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short reg_write, 
				reg_read, 
				reg_write_mask, 
				reg_read_mask;
 PBoardRegDef	regAddr;

	// clear Acquire in process flag
		SETREG (dpc, slot, address, DPC_RRAM_STATUS_RECECEIVE_STOP);

	for (reg_write = 0x0001; reg_write <= 0x0002; (reg_write = reg_write << 1)) {
		reg_write_mask = (reg_write & mask);
		SETREG (dpc, slot, address, reg_write_mask);
		reg_read = GETREG (dpc, slot, address);
		if (reg_write == 0x0001)
			reg_read_mask = (reg_read & 0x0001);
		else {
			reg_read_mask = (reg_read & mask);
			reg_write_mask = 0;
		} // else reg_write
		if (reg_read_mask != reg_write_mask) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, address );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", regAddr->offset, regAddr->page);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", reg_write_mask, reg_read_mask);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		} // If reg_read_mask
	} // for reg_write

	// clear Acquire in process flag
		SETREG (dpc, slot, address, DPC_RRAM_STATUS_RECECEIVE_STOP);
	return !test_failed;
} // test_receive_status_reg

bool test_channel_reg (int slot, int channel, int address, unsigned short mask)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short reg_write, 
				reg_read, 
				reg_write_mask, 
				reg_read_mask;
 PBoardRegDef	regAddr;
	
	for (reg_write = 0x0001; reg_write != OEM_16_NULL; (reg_write = reg_write << 1)) {
		reg_write_mask = (reg_write & mask);
		SETPINREG ( dpc, slot, channel, address, reg_write_mask);
		reg_read = GETPINREG ( dpc, slot, channel, address );
		reg_read_mask	= reg_read & mask;
		if (reg_read_mask != reg_write_mask) {
			test_failed = true;
			regAddr  = GETADDR ( dpc, slot, address );
			sprintf (buff,"    Register ADDRESS = 0x%.4X at Page = 0x%.1X, Channel = 0x%.4X FAILED", regAddr->offset, regAddr->page, channel);
			ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", reg_write_mask, reg_read_mask);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		} // if reg_read_mask
	} // for reg_write
	return !test_failed;
} // test_channel_reg

bool test_receive_counters (int slot)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address_low,
				address_high,
				vector_low,
				vector_high,
				read_address_low_cntr,
				read_address_high_cntr,
				read_vector_low_cntr,
				read_vector_high_cntr;
 unsigned long	address,
				vector;
 PBoardRegDef	addr_counter_low_addr,
				addr_counter_high_addr,
				vec_counter_low_addr,
				vec_counter_high_addr;

	// Allow CPU access to the receive memory address registers
		SETREG (dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x4000);

	// shift a 1 thru a field of zero's for the address registers then 
	// transfer the registers to the counters and read the counters
		for (address = 0x00001; address != 0x40000; (address = address << 1)) 
		{
			address_low  = (unsigned short) address;
			address_high = (unsigned short) (address >> 16);
			SETREG (dpc, slot, DPC_RRAM_ADDR_LO, address_low );
			SETREG (dpc, slot, DPC_RRAM_ADDR_HI, address_high);

			// Transfer registers to counters
				SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );

			// read the address counters	
				read_address_low_cntr  = GETREG (dpc, slot, DPC_RRAM_ADDR_COUNTER_LO);
				read_address_high_cntr = GETREG (dpc, slot, DPC_RRAM_ADDR_COUNTER_HI);

			if ((read_address_low_cntr != address_low) & (read_address_high_cntr != address_high))	
			{
				test_failed = true;
				// get the address of the address counters for the error message
					addr_counter_low_addr  = GETADDR ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO );
					addr_counter_high_addr = GETADDR ( dpc, slot, DPC_RRAM_ADDR_COUNTER_HI );
				sprintf (buff,"    Address High Cntr ADDRESS = 0x%.4X and Address Low Cntr ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", addr_counter_high_addr->offset, addr_counter_low_addr->offset, addr_counter_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Cntr = 0x%.4X Low Cntr = 0x%.4X    Read High Cntr = 0x%.4X Low Cntr = 0x%.4X", address_high, address_low, read_address_high_cntr, read_address_low_cntr);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			} // if read_address_low_cntr
		} // for address

	// shift a 1 thru a field of zero's for the vector registers then 
	// transfer the registers to the counters and read the counters
		for (vector = 0x00001; vector != 0x40000; (vector = vector << 1)) 
		{
			vector_low	= (unsigned short) vector;
			vector_high = (unsigned short) (vector >> 16);
			SETREG (dpc, slot, DPC_RRAM_VEC_LO, vector_low );
			SETREG (dpc, slot, DPC_RRAM_VEC_HI, vector_high);

			// Transfer registers to counters
				SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );

			// read the vector counters    
				read_vector_low_cntr  = GETREG (dpc, slot, DPC_RRAM_VEC_COUNTER_LO);
				read_vector_high_cntr  = GETREG (dpc, slot, DPC_RRAM_VEC_COUNTER_HI);

			if ((read_vector_low_cntr != vector_low) & (read_vector_high_cntr != vector_high))	
			{
				test_failed = true;
				// get the address of the address counters for the error message
					vec_counter_low_addr  = GETADDR ( dpc, slot, DPC_RRAM_VEC_COUNTER_LO );
					vec_counter_high_addr = GETADDR ( dpc, slot, DPC_RRAM_VEC_COUNTER_HI );
				sprintf (buff,"    Vector High Cntr ADDRESS = 0x%.4X and Vector Low Cntr ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", vec_counter_high_addr->offset, vec_counter_low_addr->offset, vec_counter_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Cntr = 0x%.4X Low Cntr = 0x%.4X    Read High Cntr = 0x%.4X Low Cntr = 0x%.4X", vector_high, vector_low, read_vector_high_cntr, read_vector_low_cntr);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			} // if read_address_low_cntr
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_RRAM_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_ADDR_HI, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_VEC_LO,  0x0000);
		SETREG (dpc, slot, DPC_RRAM_VEC_HI,  0x0000);
		// Transfer registers to counters
			SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );
	return !test_failed;
} // test_receive_counters

bool test_send_counters (int slot)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address_low,
				address_high,
				vector_low,
				vector_high,
				read_current_address_low_reg,
				read_current_address_high_reg,
				read_current_vector_low_reg,
				read_current_vector_high_reg,
				read_address_low_cntr,
				read_address_high_cntr,
				read_vector_low_cntr,
				read_vector_high_cntr;
 unsigned long	address,
				vector;
 PBoardRegDef	addr_current_reg_low_addr,
				addr_current_reg_high_addr,
				vec_current_reg_low_addr,
				vec_current_reg_high_addr,
				addr_counter_low_addr,
				addr_counter_high_addr,
				vec_counter_low_addr,
				vec_counter_high_addr;

	// Get cpu access to the Send Memory and disable auto-inc mode
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x4000 );

	// shift a 1 thru a field of zero's for the ADDRESS registers then 
	// transfer the registers to the current registers and counters.  
	// Read the next registers and counters

		for (address = 0x00001; address != 0x40000; (address = address << 1)) 
		{
			address_low  = (unsigned short) address;
			address_high = (unsigned short) (address >> 16);
			SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_LO, address_low );
			SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_HI, address_high);

			// Transfer registers to current registers and counters
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);

			// read the current address registers	 
				read_current_address_low_reg  = GETREG (dpc, slot, DPC_SRAM_CURR_ADDR_LO);
				read_current_address_high_reg = GETREG (dpc, slot, DPC_SRAM_CURR_ADDR_HI);
			// read the current address counters	
				read_address_low_cntr  = GETREG (dpc, slot, DPC_SRAM_ADDR_COUNTER_LO);
				read_address_high_cntr = GETREG (dpc, slot, DPC_SRAM_ADDR_COUNTER_HI);

			if ((read_current_address_low_reg != address_low) & (read_address_low_cntr != address_low) & (read_current_address_high_reg != address_high) & (read_address_high_cntr != address_high))  
			{
				test_failed = true;
				// get the address of the current registers and counters for the error message
					addr_current_reg_low_addr	= GETADDR (dpc, slot, DPC_SRAM_CURR_ADDR_LO);
					addr_current_reg_high_addr	= GETADDR (dpc, slot, DPC_SRAM_CURR_ADDR_HI);
					addr_counter_low_addr		= GETADDR (dpc, slot, DPC_SRAM_ADDR_COUNTER_LO);
					addr_counter_high_addr		= GETADDR (dpc, slot, DPC_SRAM_ADDR_COUNTER_HI);
				sprintf (buff,"    Current Address High Reg ADDRESS = 0x%.4X Low Reg ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", addr_current_reg_high_addr->offset, addr_current_reg_low_addr->offset, addr_current_reg_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Reg = 0x%.4X Low Reg 0x%.4X    Read High Reg = 0x%.4X Low Reg = 0x%.4X", address_high, address_low, read_current_address_high_reg, read_current_address_low_reg);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
				
				sprintf (buff,"    Address High Cntr ADDRESS = 0x%.4X Low Cntr ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", addr_counter_high_addr->offset, addr_counter_low_addr->offset, addr_counter_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Cntr = 0x%.4X Low Cntr 0x%.4X    Read High Cntr = 0x%.4X Low Cntr = 0x%.4X", address_high, address_low, read_address_high_cntr, read_address_low_cntr);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			} // if read_current_address_low_reg
		} // for address

	// shift a 1 thru a field of zero's for the VECTOR registers then 
	// transfer the registers to the current registers and counters.  
	// Read the next registers and counters
		for (vector = 0x00001; vector != 0x40000; (vector = vector << 1)) 
		{
			vector_low	= (unsigned short) vector;
			vector_high = (unsigned short) (vector >> 16);
			SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_LO, vector_low );
			SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_HI, vector_high);

			// Transfer registers to current registers and counters
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);
			  
			// read the current vector registers
				read_current_vector_low_reg  = GETREG (dpc, slot, DPC_SRAM_CURR_VEC_LO);
				read_current_vector_high_reg = GETREG (dpc, slot, DPC_SRAM_CURR_VEC_HI);
			// read the current vector counters    
				read_vector_low_cntr  = GETREG (dpc, slot, DPC_SRAM_VEC_COUNTER_LO);
				read_vector_high_cntr = GETREG (dpc, slot, DPC_SRAM_VEC_COUNTER_HI);

			if ((read_current_vector_low_reg != vector_low) & (read_vector_low_cntr != vector_low) & (read_current_vector_high_reg != vector_high) & (read_vector_low_cntr != vector_low))	
			{
				test_failed = true;
				// get the address of the current registers and counters for the error message
					vec_current_reg_low_addr   = GETADDR (dpc, slot, DPC_SRAM_CURR_VEC_LO);
					vec_current_reg_high_addr  = GETADDR (dpc, slot, DPC_SRAM_CURR_VEC_HI);
					vec_counter_low_addr	   = GETADDR (dpc, slot, DPC_SRAM_VEC_COUNTER_LO);
					vec_counter_high_addr	   = GETADDR (dpc, slot, DPC_SRAM_VEC_COUNTER_HI);
				sprintf (buff,"    Current Vector High Reg ADDRESS = 0x%.4X Low Reg ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", vec_current_reg_high_addr->offset, vec_current_reg_low_addr->offset, vec_current_reg_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Reg = 0x%.4X Low Reg 0x%.4X    Read High Reg = 0x%.4X Low Reg = 0x%.4X", vector_high, vector_low, read_current_vector_high_reg, read_current_vector_low_reg);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
				
				sprintf (buff,"    Vector High Cntr ADDRESS = 0x%.4X Low Cntr ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", vec_counter_high_addr->offset, vec_counter_low_addr->offset, vec_counter_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Cntr = 0x%.4X Low Cntr 0x%.4X   Read High Cntr = 0x%.4X Low Cntr = 0x%.4X", vector_high, vector_low, read_vector_high_cntr, read_vector_low_cntr);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			} // if read_current_address_low_reg
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_HI, 0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_LO,  0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_HI,  0x0000);
			// Transfer registers to current registers and counters
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);
	return !test_failed;
} // test_send_counters

bool test_arec_counters (int slot)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address_low,
				address_high,
				read_address_low_cntr,
				read_address_high_cntr;
 unsigned long	address;
 PBoardRegDef	addr_counter_low_addr,
				addr_counter_high_addr;

	// shift a 1 thru a field of zero's for the address registers then 
	// transfer the registers to the counters and read the counters
		for (address = 0x0001; address != 0x40000; (address = address << 1)) 
		{
			address_low  = (unsigned short) address;
			address_high = (unsigned short) (address >> 16);
			SETREG (dpc, slot, DPC_ARAM_ADDR_HI, address_high);
			SETREG (dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			// Cpu write mode access and CPU Trigger the AREC Memory to get write access
				SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0080); // reset state machine
				SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0041);

			// perform 3 dummy write operations to pipeline data into the memory
				SETREG ( dpc, slot, DPC_ARAM_DATA, 0x0000 );
				SETREG ( dpc, slot, DPC_ARAM_DATA, 0x0000 );
				SETREG ( dpc, slot, DPC_ARAM_DATA, 0x0000 );


			// read the address counters
				read_address_low_cntr  = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_LO);
				read_address_high_cntr = GETREG (dpc, slot, DPC_ARAM_ADDR_COUNTER_HI);

			if ((read_address_low_cntr != address_low) | (read_address_high_cntr != address_high))	
			{
				test_failed = true;
				// get the address of the address counters for the error message
					addr_counter_low_addr  = GETADDR ( dpc, slot, DPC_ARAM_ADDR_COUNTER_LO );
					addr_counter_high_addr = GETADDR ( dpc, slot, DPC_ARAM_ADDR_COUNTER_HI );
				sprintf (buff,"    Address High Cntr ADDRESS = 0x%.4X and Address Low Cntr ADDRESS = 0x%.4X at Page = 0x%.1X FAILED", addr_counter_high_addr->offset, addr_counter_low_addr->offset, addr_counter_low_addr->page);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected High Cntr = 0x%.4X Low Cntr = 0x%.4X    Read High Cntr = 0x%.4X Low Cntr = 0x%.4X", address_high, address_low, read_address_high_cntr, read_address_low_cntr);
				ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
			} // if read_address_low_cntr
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, 0x0000);
		// Transfer registers to counters
			SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0001 );
	return !test_failed;
} // test_arec_counters

