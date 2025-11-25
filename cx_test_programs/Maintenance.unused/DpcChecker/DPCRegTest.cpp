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
// |					 1) Verify the Basic Board Registers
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
// | 02-Aug-2001    DL.B  Released
// | 15-May-2002	DL.B  Changed send memory register test cpu enable for Shrec_FPGA_Rev2
// | 05-June-2002	BW	  Added HRAM fail counter reg test For HRAM FPGA rev 2 and beyond implementations only!
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

	// BW BW BW /////////////// New Defines and constants for HRAM fail counters

	#define HRAM_INCREMENT_FAIL_CNT 0x04
	#define HRAM_FAIL_CNT_GLOBAL_CLEAR  0x08

// Local Utilities
   
	BOOL board_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL svm_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL lvm_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL history_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL waveform_receive_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL waveform_send_reg_test (int slot, const char* test_name, int testid_offset );
	BOOL arec_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL pin_electronics_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL pmu_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL tmu_syncbus_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL sample_hold_reg_test (int slot, const char* test_name, int testid_offset);
	BOOL fedex_control_reg_test (int slot, const char* test_name, int testid_offset);

	BOOL ads_reg_test (int slot, const char* test_name, int testid_offset);
	void Lvm_Reg_Failed (int slot, unsigned long address, PBoardRegDef regAddr, unsigned short expect_data0, unsigned short read_data0, int testid_offset);
	BOOL read_fpga_rev (int slot, int address, int fpga_rev, unsigned short mask, const char * DatalogMessage, const char* test_name, int testid_offset);
	BOOL test_send_data_reg (int slot, int address, unsigned short mask, int testid_offset);
    BOOL test_reg (int slot, int address, unsigned short mask, const char* test_name, int testid_offset);
    
    BOOL DatalogFail(int testid_offset, const char* test_name, unsigned short measured, 
                   unsigned short expected, STI_UNITS unit, const char* buff, int slot, int channel);

CCV_STATE DPCRegistertest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Register");

    BOOL test_passed = true;

    // A data bus integrity test is performed on all registers.
    test_passed &= board_reg_test(slot, "Board Registers", abs(DPCCK_AUTONUM)*1);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= svm_reg_test(slot, "SVM Registers", abs(DPCCK_AUTONUM)*2);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= lvm_reg_test(slot, "LVM Registers", abs(DPCCK_AUTONUM)*3);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= history_reg_test(slot, "HM Registers", abs(DPCCK_AUTONUM)*4);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= waveform_receive_reg_test(slot, "WRM Registers", abs(DPCCK_AUTONUM)*5);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= waveform_send_reg_test(slot, "WSM Registers", abs(DPCCK_AUTONUM)*6);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= arec_reg_test(slot, "AREC Registers", abs(DPCCK_AUTONUM)*7);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= pin_electronics_reg_test(slot, "Pin Elec Registers", abs(DPCCK_AUTONUM)*8);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= pmu_reg_test(slot, "PMU Registers", abs(DPCCK_AUTONUM)*9);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= tmu_syncbus_reg_test(slot, "SyncBus Registers", abs(DPCCK_AUTONUM)*10);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= sample_hold_reg_test(slot, "Sample&Hold Registers", abs(DPCCK_AUTONUM)*11);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    test_passed &= fedex_control_reg_test(slot, "Fedex Registers", abs(DPCCK_AUTONUM)*12);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
            return CCV_ABORTED;

    /*	
	test_passed &= ads_reg_test(slot, "ADS Registers", abs(DPCCK_AUTONUM)*13);
	if (!test_passed && tester->GetModeVarBool(STOP_ON_ERROR))
        return CCV_ABORTED;
     */

    // clean up
    fedex_init(slot);

    tester->DLogFlush(); // Flush buffer before it overflow shared memory buffer of 500k.
    
    return test_passed ? CCV_PASSED : CCV_FAILED;
} // DPCRegistertest

BOOL board_reg_test ( int slot, const char* test_name, int testid_offset )
{

 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC Board Register Test");
	// board registers, Page 0x0
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_SBI_PPROM, DPC_SHARC_FPGA_REV, mask,"SHARC FPGA", test_name, testid_offset);

		mask = 0x0007;
		test_passed &= test_reg(slot, DPC_SBI_PPROM, mask, test_name, testid_offset);

		mask = 0x000E;
		test_passed &= test_reg(slot, DPC_SBI_IRQ_EN, mask, test_name, testid_offset);

		mask = 0x000F;
		test_passed &= test_reg(slot, DPC_SBI_CSR, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SBI_PCR, mask, test_name, testid_offset);

	return test_passed;
} // board_reg_test

BOOL svm_reg_test ( int slot, const char* test_name, int testid_offset )
{

 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC SVM Memory Test");
	// svm registers, Page 0x1
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_SVM_STATUS, DPC_SVM_FPGA_REV, mask, "SVM FPGA", test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_svm_reg (slot, DPC_SVM_ADDR_LO, mask, testid_offset);
		test_passed &= test_svm_reg (slot, DPC_SVM_DATA_0, mask, testid_offset);
		test_passed &= test_svm_reg (slot, DPC_SVM_DATA_1, mask, testid_offset);
		test_passed &= test_svm_reg (slot, DPC_SVM_DATA_2, mask, testid_offset);
		test_passed &= test_svm_reg (slot, DPC_SVM_DATA_3, mask, testid_offset);
		test_passed &= test_svm_reg (slot, DPC_SVM_DATA_4, mask, testid_offset);

	return test_passed;
} // svm_reg_test

BOOL lvm_reg_test ( int slot, const char* test_name, int testid_offset )
{
 char			buff[128];
 unsigned short mask, 
				readword,
				readwordmask;
    int         i;
    BOOL        test_passed = true;

	tester->DLogTestMessage(0, "  DPC LVM Memory Test");

	// lvm Control register, Page 0x2
		mask = 0x000F;
		test_passed &= test_reg(slot, DPC_LVM_CONTROL, mask, test_name, testid_offset);

	// Init Dram controller   
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0002);   // Refreash disabled
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0003);   // LVM init (toggle LSB)
		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0002);   // keep refresh disabled

		// wait until LVM controller idle
        for (i = 0; i < 0x00FF; i++) {					   
            readword = GETREG (dpc, slot, DPC_LVM_STATUS);
            readwordmask = readword & 0x00FF;
            if (readwordmask == 0)
                    break;
        } // for i
		sprintf(buff,"LVM Initialize TIMEOUT waiting for SDRAM Init");
        test_passed &= tester->DLog(testid_offset, test_name, i, 
                       0, 0x00FE, U_HEX16, buff, slot, 0);

		SETREG (dpc, slot, DPC_LVM_CONTROL, 0x0000);	 // refresh enable

	// lvm registers, Page 0x2
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_LVM_STATUS, DPC_LVM_FPGA_REV, mask, "LVM FPGA", test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_LVM_ADDR_LO, mask, test_name, testid_offset);
		mask = 0x00FF;
		test_passed &= test_reg(slot, DPC_LVM_ADDR_HI, mask, test_name, testid_offset);

		mask = 0x7777;
		test_passed &= test_lvm_reg (slot, mask, testid_offset);

	return test_passed;
} // lvm_reg_test

BOOL history_reg_test ( int slot, const char* test_name, int testid_offset )
{
 // History RAM Reg's 
 BOOL			test_passed = true;
 char			buff[128];

 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC History Register Test");
	// Enable cpu access to history memory
		SETREG (dpc, slot, DPC_HRAM_CONTROL, 0x1);

	// hram registers, Page 0x3
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_HRAM_STATUS, DPC_HRAM_FPGA_REV, mask, "HRAM FPGA", test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_HRAM_ADDR, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_HRAM_DATA_0, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_HRAM_DATA_1, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_HRAM_DATA_2, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_HRAM_DATA_3, mask, test_name, testid_offset);

		mask = 0x0000;
		test_passed &= test_reg(slot, DPC_HRAM_AFR, mask, test_name, testid_offset);

		mask = 0x0FFF;
		test_passed &= test_reg(slot, DPC_HRAM_CONTROL, mask, test_name, testid_offset);
		
	// Modified starting 04/05/2002 Brett Werner to Add History Failure count per channel test to register set 
	unsigned short reg_read;	
	reg_read = GETREG (dpc, slot, DPC_HRAM_STATUS);
	unsigned short fpga_rev = (reg_read & 0xFF00) >> 8;

	if (fpga_rev < 2)
	{	// The FPGa rev is a 1
		tester->DLogTestMessage(0, "    DPC Hram Fail Counter Register Test SKIPPED");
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
					low_write = (unsigned short)(bitshiftword & 0xFFFF);
					high_write =(unsigned short)((bitshiftword >> 16) & 0xFFFF);
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO, low_write); 
					SETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI, high_write);
					low_read  =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
					high_read =  GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI); 

					test_passed &= DatalogFail(testid_offset, test_name, low_read, low_write, 
					   U_INT, "HRAM Fail Counter Low Value", slot, fail_counter+1);

					test_passed &= DatalogFail(testid_offset, test_name, high_read, high_write, 
					   U_INT, "HRAM Fail Counter High Value", slot, fail_counter+1);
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

                    sprintf (buff, "After Preloading HRAM 32bit FAIL counter"); 
                    test_passed &= tester->DLog(testid_offset, test_name, (int)composite_fail_count, 
                                   (int)expect_roll_over_word, (int)expect_roll_over_word, U_HEX32, buff, slot, fail_counter+1);

					bits_rollover	|= 0x01 << next_carry;  // one walks in from right  
					high_write		= (unsigned short)((bits_rollover >> 16) & 0xFFFF);
					low_write		= (unsigned short)(bits_rollover & 0xFFFF);	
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
			{	
                low_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
				high_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI);  

                sprintf (buff, "After preloading 32bit counter Low Value"); 
                test_passed &= tester->DLog(testid_offset, test_name, low_read, 
                               0, 0, U_INT, buff, slot, fail_counter+1);

                sprintf (buff, "After preloading 32bit counter High Value"); 
                test_passed &= tester->DLog(testid_offset, test_name, high_read, 
                               0, 0, U_INT, buff, slot, fail_counter+1);
			}
	} // The FPGA rev is not a 1 !
		
		
		// clean up
		// Disable cpu access to history memory
			SETREG (dpc, slot, DPC_HRAM_CONTROL, 0x0);

	return test_passed;
} // history_reg_test

BOOL waveform_receive_reg_test ( int slot, const char* test_name, int testid_offset )
{
 // Receive Memory Reg's
 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  Waveform Receive Memory Test");
	// waveform receive registers, Page 0x4
		mask = 0xFF00;	
		test_passed &= read_fpga_rev (slot, DPC_RRAM_STATUS, DPC_SEND_REC_FPGA_REV, mask, "WAVEFORM RECEIVE FPGA", test_name, testid_offset);

		mask = 0xF0FF;
		test_passed &= test_reg(slot, DPC_RRAM_CONTROL_SELECT, mask, test_name, testid_offset);
	
		// Allow CPU access to the receive memory address and data registers
			SETREG (dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x4000);
			SETREG (dpc, slot, DPC_RRAM_STATUS, 0x0002);
	
		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_RRAM_ADDR_LO, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_RRAM_DATA, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_RRAM_VEC_LO, mask, test_name, testid_offset);
	
		mask = 0x0003;
		test_passed &= test_reg(slot, DPC_RRAM_ADDR_HI, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_RRAM_VEC_HI, mask, test_name, testid_offset);
		test_passed &= test_receive_status_reg (slot, DPC_RRAM_STATUS, mask, testid_offset);

		// test the read only waveform receive address and vector counters
			test_passed &= test_receive_counters (slot, testid_offset);

	// Clean up
		SETREG (dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_STATUS, 0x0002);

	return test_passed;
} // waveform_receive_reg_test
	
BOOL waveform_send_reg_test ( int slot, const char* test_name, int testid_offset )
{
// Send Memory Reg's
 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC Waveform Send Memory test");
	// waveform send registers, Page 0x5
		mask = 0xE00F;
		test_passed &= test_reg(slot, DPC_SRAM_SHIFT_CONTROL, mask, test_name, testid_offset);
	
		// Enable access to the send registers and memory
			SETREG (dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x5800); // DL.B was 4000
	
		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_SRAM_NEXT_ADDR_LO, mask, test_name, testid_offset);
		test_passed &= test_send_data_reg (slot, DPC_SRAM_DATA, mask, testid_offset);
		test_passed &= test_reg(slot, DPC_SRAM_NEXT_VEC_LO, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SRAM_SERIAL_CHAN_SELECT, mask, test_name, testid_offset);
	
		mask = 0x0003;
		test_passed &= test_reg(slot, DPC_SRAM_NEXT_ADDR_HI, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SRAM_NEXT_VEC_HI, mask, test_name, testid_offset);

		// test the read only waveform send address and vector registers & counters
			test_passed &= test_send_counters (slot, testid_offset);

	// Clean up
		SETREG (dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000);

	return test_passed;
} // waveform_send_reg_test

BOOL arec_reg_test ( int slot, const char* test_name, int testid_offset )
{
// Asynchronous Receive Reg's
 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC AREC Register Test");

	// AREC registers, Page 0x6
		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_ARAM_ADDR_LO, mask, test_name, testid_offset);
	
		mask = 0x0003;
		test_passed &= test_reg(slot, DPC_ARAM_ADDR_HI, mask, test_name, testid_offset);
	
		mask = 0xFFFF;
		test_passed &= test_arec_data_reg(slot, testid_offset);
	
		mask = 0xFF7E;
		test_passed &= test_reg(slot, DPC_ARAM_CONTROL, mask, test_name, testid_offset);

		test_passed &= test_arec_counters(slot, testid_offset);

	return test_passed;
} // arec_reg_test

BOOL pin_electronics_reg_test ( int slot, const char* test_name, int testid_offset )
{
 // Pin Electronics Control Reg's
 BOOL			test_passed = true;
 unsigned short mask;

	tester->DLogTestMessage(0, "  DPC Pin Electronics Register Test");

	// Pin electronics registers, Page 0x7
		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_PE_CONTROL_0, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_CONTROL_1, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_RELAY_CONTROL_0, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_RELAY_CONTROL_1, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_RELAY_CONTROL_2, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_RELAY_CONTROL_3, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_PE_RELAY_CONTROL_4, mask, test_name, testid_offset);

	return test_passed;
} // pin_electronics_reg_test

BOOL pmu_reg_test ( int slot, const char* test_name, int testid_offset )
{
 // Pin Electronics Measurement Reg's
 BOOL			test_passed = true;
 unsigned short mask;

	// PMU registers, Page 0x8
		mask = 0x01FF;
		test_passed &= test_reg(slot, DPC_PMU_CONTROL, mask, test_name, testid_offset);

		mask = 0x0FFF;
		test_passed &= test_reg(slot, DPC_PMU_FV_LEVEL, mask, test_name, testid_offset);

		test_passed &= test_reg(slot, DPC_PMU_FI_LEVEL, mask, test_name, testid_offset);

	return test_passed;
} // pmu_reg_test

BOOL tmu_syncbus_reg_test ( int slot, const char* test_name, int testid_offset )
{
 // Tmu and SyncBus Reg's 
 BOOL			test_passed = true;
 unsigned short mask;

	// tmu & SyncBus registers, Page 0x8
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_TMU_SYNC_STATUS, DPC_TMU_SYNC_BUS_FPGA_REV, mask, "TMU SYNCBUS FPGA", test_name, testid_offset);

		mask = 0x7FFF;
		test_passed &= test_reg(slot, DPC_TMU_SELECT, mask, test_name, testid_offset);

		mask = 0x0007;
		test_passed &= test_reg(slot, DPC_TMU_ENABLE, mask, test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_SYNC_ENABLE, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SYNC_POLAR, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SYNC_SELECT_0, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SYNC_SELECT_1, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SYNC_SELECT_2, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_SYNC_SELECT_3, mask, test_name, testid_offset);

	return test_passed;
} // tmu_syncbus_reg_test


BOOL sample_hold_reg_test ( int slot, const char* test_name, int testid_offset )
{
 BOOL			test_passed = true;
 unsigned short mask, 
				channel, 
				sample_hold_reg;

	// Sample & Hold Registers, Page 0x9
		channel = 0;
		mask	= 0x0001;
		test_passed &= test_channel_reg (slot, channel, DPC_CHAN_SH_CONTROL, mask, testid_offset);

	// This test will verify the reference levels for channel 0 ONLY
		mask	   = 0x0FFF;
		// Enable sample and hold cpu access
			SETPINREG (dpc, slot, channel, DPC_CHAN_SH_CONTROL, 0x0000);

		for (sample_hold_reg = DPC_CHAN_VIH; sample_hold_reg <= DPC_CHAN_VC; sample_hold_reg++) {
			test_passed &= test_channel_reg (slot, channel, sample_hold_reg, mask, testid_offset);
		} // for sample_hold_reg

	return test_passed;
} // sample_hold_reg_test

BOOL fedex_control_reg_test ( int slot, const char* test_name, int testid_offset )
{
 BOOL			test_passed = true;
 unsigned short mask, 
				reg_write, 
				channel, 
				fedex_control_reg;

	// Fedex control registers, Page 0xB
		reg_write  = 0;
			
		mask	   = 0xFFFF;
		for (channel = 0; channel <= 15; channel++) {
			for (fedex_control_reg = DPC_CHAN_CONTROL; fedex_control_reg <= DPC_DELAY_LOCKED_LOOP_MAX; fedex_control_reg++) {
				test_passed &= test_channel_reg (slot, channel, fedex_control_reg, mask, testid_offset);
			} // for fedex_control_reg
		} // for channel

	return test_passed;
} // fedex_control_reg_test

BOOL ads_reg_test ( int slot , const char* test_name, int testid_offset)
{
 // ADS RAM Reg's 
 BOOL			test_passed = true;
 unsigned short mask;

	// Enable cpu access to ads memory
		SETREG (dpc, slot, DPC_ADS_CONTROL, 0x1);

	// ads registers, Page 0xC
		mask = 0xFF00;
		test_passed &= read_fpga_rev (slot, DPC_ADS_STATUS, DPC_ADS_FPGA_REV, mask, NULL, test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_ADS_ADDR, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_ADS_DATA_0, mask, test_name, testid_offset);
		test_passed &= test_reg(slot, DPC_ADS_DATA_1, mask, test_name, testid_offset);

		mask = 0xFFFF;
		test_passed &= test_reg(slot, DPC_ADS_CONTROL, mask, test_name, testid_offset);
	// clean up
		// Disable cpu access to ads memory
			SETREG (dpc, slot, DPC_ADS_CONTROL, 0x0);

	return test_passed;
} // ads_reg_test

// ************************** SUB Tests **************************

BOOL read_fpga_rev (int slot, int address, int fpga_rev, unsigned short mask, const char * DatalogMessage, const char* test_name, int testid_offset)
{
    char			buff[128];
    unsigned short  reg_read,
                    reg_read_mask;
    BOOL            test_passed = TRUE;

    PBoardRegDef	regAddr;

    reg_read = GETREG (dpc, slot, address);
    reg_read_mask  = (reg_read & mask) >> 8;
    regAddr  = GETADDR ( dpc, slot, address );

    sprintf (buff, "%s Revision at Address 0x%.4X at Page 0x%.1X", DatalogMessage, regAddr->offset, regAddr->page);
    // Revision number should be >= fpga_rev
    test_passed &= tester->DLog(testid_offset, test_name, reg_read_mask, 
                   fpga_rev, TR_NO_INT, U_INT, buff, slot, 0);
    
    return test_passed;
} // read_fpga_rev

BOOL test_reg (int slot, int address, unsigned short mask, const char* test_name, int testid_offset)
{
    char			buff[128];
    unsigned short  reg_write, 
                    reg_read,
                    reg_write_mask,
                    reg_read_mask;
    BOOL            test_passed = true;
    PBoardRegDef	regAddr;

    for (reg_write = 0x0001; reg_write != OEM_16_NULL; (reg_write = reg_write << 1)) 
    {
        reg_write_mask = (reg_write & mask);
        SETREG (dpc, slot, address, reg_write_mask);
        reg_read = GETREG (dpc, slot, address);
        reg_read_mask  = reg_read & mask;

        regAddr  = GETADDR ( dpc, slot, address );
        sprintf (buff, "at Address 0x%.4X at Page 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= DatalogFail(testid_offset, test_name, 
                       reg_read_mask, reg_write_mask, U_INT, buff, slot, 0);
    } // for reg_write
    SETREG (dpc, slot, address, 0x0000); // Clear the register before exiting

    return test_passed;
} // test_reg

BOOL test_svm_reg (int slot, int address, short mask, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "SVM Registers";
 unsigned short reg_write,
				reg_read,
				reg_write_mask,
				reg_read_mask;
 PBoardRegDef	regAddr;

    BOOL            test_passed = true;

	for (reg_write = 0x0001; reg_write != 0x0000; (reg_write = reg_write << 1)) {
		// Get cpu write access to the SVM memory
		SETREG (dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_MODE+DPC_SBI_CR_SVM_ACCESS) );

		reg_write_mask = (reg_write & mask);
		SETREG (dpc, slot, address, reg_write_mask);

		// Get cpu read access to svm memory
		SETREG (dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_SVM_ACCESS );

		reg_read = GETREG (dpc, slot, address);
		reg_read_mask	= reg_read & mask;
        regAddr 	= GETADDR ( dpc, slot, address );

        sprintf (buff,"at Address = 0x%.4X at Page = 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= DatalogFail(testid_offset, test_name, reg_read_mask, 
                       reg_write_mask, U_HEX16, buff, slot, 0);
	} // for reg_write

	// Clean up
	SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);
	SETREG (dpc, slot, address, 0x0000);	// Clear the register before exiting

	return test_passed;
} // test_svm_reg

BOOL test_lvm_reg (int slot, short maskp, int testid_offset)
{
 BOOL			test_passed = true;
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
		test_passed &= test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
											mem_write0,  mem_write1,  mem_write2,  mem_write3, testid_offset);
	
	// Read incrementing 5's write incrementing A's
		mem_expect0 = (0x5555 & LVM_DATA_MASK);
		mem_expect1 = (0x6666 & LVM_DATA_MASK);
		mem_expect2 = (0x7777 & LVM_DATA_MASK);
		mem_expect3 = (0x8888 & LVM_DATA_MASK);
		mem_write0	= (0xAAAA & LVM_DATA_MASK);
		mem_write1	= (0x9999 & LVM_DATA_MASK);
		mem_write2	= (0x8888 & LVM_DATA_MASK);
		mem_write3	= (0x7777 & LVM_DATA_MASK);
		test_passed &= test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
											mem_write0,  mem_write1,  mem_write2,  mem_write3, testid_offset);
	
	// Read incrementing A's write 0's
		mem_expect0 = (0xAAAA & LVM_DATA_MASK);
		mem_expect1 = (0x9999 & LVM_DATA_MASK);
		mem_expect2 = (0x8888 & LVM_DATA_MASK);
		mem_expect3 = (0x7777 & LVM_DATA_MASK);
		mem_write0	= (0x0000 & LVM_DATA_MASK);
		mem_write1	= (0x0000 & LVM_DATA_MASK);
		mem_write2	= (0x0000 & LVM_DATA_MASK);
		mem_write3	= (0x0000 & LVM_DATA_MASK);
		test_passed &= test_lvm_register_cache (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
											mem_write0,  mem_write1,  mem_write2,  mem_write3, testid_offset);
	
	// Clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);

	return test_passed;
} // test_lvm_reg

BOOL test_lvm_register_cache (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
										unsigned short mem_expect2, unsigned short mem_expect3,
										unsigned short mem_write0,	unsigned short mem_write1,
										unsigned short mem_write2,	unsigned short mem_write3,
                                        int testid_offset)
{
 BOOL			test_passed = true;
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
			test_passed = false;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_0 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data0, read_data0, testid_offset);
		} // if read_data0
		if (read_data1 != expect_data1) {
			test_passed = false;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_1 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data1, read_data1, testid_offset);
		} // if read_data1
		if (read_data2 != expect_data2) {
			test_passed = false;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_2 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data2, read_data2, testid_offset);
		} // read_data2
		if (read_data3 != expect_data3) {
			test_passed = false;
			regAddr  = GETADDR ( dpc, slot, DPC_LVM_DATA_3 );
			Lvm_Reg_Failed (slot, address, regAddr, expect_data3, read_data3, testid_offset);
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

	return test_passed;
} // test_lvm_register_cache

BOOL test_send_data_reg (int slot, int address, unsigned short mask, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "Send Data Register";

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

    BOOL            test_passed = true;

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
        regAddr = GETADDR ( dpc, slot, address );

        sprintf (buff,"at Address = 0x%.4X at Page = 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= DatalogFail(testid_offset, test_name, reg_read_mask, 
                       reg_write_mask, U_HEX16, buff, slot, 0);
	} // for reg_write

	return test_passed;
} // test_send_data_reg
 
BOOL test_arec_data_reg ( int slot, int testid_offset )
{
 char			buff[128];
 const char     *test_name = "AREC Data Registers";

 unsigned short reg_write, 
				reg_read, 
				reg_expect, 
				address_low,
				address_high,
				i;
 unsigned long	address;
 PBoardRegDef	regAddr; 

    BOOL            test_passed = true;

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
        CLREG ( dpc, slot, DPC_ARAM_DATA);   // One read for STI Bus
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false); // 4 more for AREC Pipeline
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);

	// auto decrement thru the address field for 16 locations
	for (i = 0x0001; i != OEM_16_NULL; (i = i << 1)) {
		reg_read = GETMEMREG (dpc, slot, DPC_ARAM_DATA, false);
		reg_expect	= i;
		regAddr  = GETADDR ( dpc, slot, DPC_ARAM_DATA );

        sprintf (buff,"at Address = 0x%.4X at Page = 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= DatalogFail(testid_offset, test_name, reg_read, 
                       reg_expect, U_HEX16, buff, slot, 0);
	} // for i

	// Clean up
		SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0000);

	return test_passed;
} // test_arec_data_reg


BOOL test_receive_status_reg (int slot, int address, unsigned short mask, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "Receive Data Register";
 unsigned short reg_write, 
				reg_read, 
				reg_write_mask, 
				reg_read_mask;
 PBoardRegDef	regAddr;

    BOOL            test_passed = true;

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
		regAddr  = GETADDR ( dpc, slot, address );

        sprintf (buff,"at address = 0x%.4X at Page = 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= tester->DLog(testid_offset, test_name, reg_read_mask, 
                       reg_write_mask, reg_write_mask, U_HEX16, buff, slot, 0);
	} // for reg_write

	// clear Acquire in process flag
	SETREG (dpc, slot, address, DPC_RRAM_STATUS_RECECEIVE_STOP);

	return test_passed;
} // test_receive_status_reg

BOOL test_channel_reg (int slot, int channel, int address, unsigned short mask, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "Channel Registers";
 unsigned short reg_write, 
				reg_read, 
				reg_write_mask, 
				reg_read_mask;
 PBoardRegDef	regAddr;

    BOOL            test_passed = true;
	
	for (reg_write = 0x0001; reg_write != OEM_16_NULL; (reg_write = reg_write << 1)) {
		reg_write_mask = (reg_write & mask);
		SETPINREG ( dpc, slot, channel, address, reg_write_mask);
		reg_read = GETPINREG ( dpc, slot, channel, address );
		reg_read_mask	= reg_read & mask;
		regAddr  = GETADDR ( dpc, slot, address );

        sprintf (buff,"at Address = 0x%.4X at Page = 0x%.1X", regAddr->offset, regAddr->page);
        test_passed &= DatalogFail(testid_offset, test_name, reg_read_mask, 
                       reg_write_mask, U_HEX16, buff, slot, channel+1);
	} // for reg_write

	return test_passed;
} // test_channel_reg

BOOL test_receive_counters (int slot, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "Receive Counter";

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

    BOOL            test_passed = true;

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
			addr_counter_low_addr  = GETADDR ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO );
			addr_counter_high_addr = GETADDR ( dpc, slot, DPC_RRAM_ADDR_COUNTER_HI );

			sprintf (buff," Low Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_low_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_low_cntr, 
                           address_low, U_HEX16, buff, slot, 0);

			sprintf (buff,"High Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_high_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_high_cntr, 
                           address_high, U_HEX16, buff, slot, 0);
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
			read_vector_high_cntr = GETREG (dpc, slot, DPC_RRAM_VEC_COUNTER_HI);
			vec_counter_low_addr  = GETADDR (dpc, slot, DPC_RRAM_VEC_COUNTER_LO );
			vec_counter_high_addr = GETADDR (dpc, slot, DPC_RRAM_VEC_COUNTER_HI );

			sprintf (buff," Low Vector Counter at Address = 0x%.4X at Page = 0x%.1X", vec_counter_low_addr->offset, vec_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_vector_low_cntr, 
                           vector_low, U_HEX16, buff, slot, 0);

			sprintf (buff,"High Vector Counter at Address = 0x%.4X at Page = 0x%.1X", vec_counter_high_addr->offset, vec_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_vector_high_cntr, 
                           vector_high, U_HEX16, buff, slot, 0);
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_RRAM_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_ADDR_HI, 0x0000);
		SETREG (dpc, slot, DPC_RRAM_VEC_LO,  0x0000);
		SETREG (dpc, slot, DPC_RRAM_VEC_HI,  0x0000);
		// Transfer registers to counters
		SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );

	return test_passed;
} // test_receive_counters

BOOL test_send_counters (int slot, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "Send Counter";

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

    BOOL            test_passed = true;

	// Get cpu access to the Send Memory and disable auto-inc mode
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x5800 ); // DL.B was 4000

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

            addr_current_reg_low_addr	= GETADDR (dpc, slot, DPC_SRAM_CURR_ADDR_LO);
            addr_current_reg_high_addr	= GETADDR (dpc, slot, DPC_SRAM_CURR_ADDR_HI);
            addr_counter_low_addr		= GETADDR (dpc, slot, DPC_SRAM_ADDR_COUNTER_LO);
            addr_counter_high_addr		= GETADDR (dpc, slot, DPC_SRAM_ADDR_COUNTER_HI);

			sprintf (buff," Low Current Address Register at Address = 0x%.4X at Page = 0x%.1X", addr_current_reg_low_addr->offset, addr_current_reg_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_current_address_low_reg, 
                           address_low, U_HEX16, buff, slot, 0);

			sprintf (buff,"High Current Address Register at Address = 0x%.4X at Page = 0x%.1X", addr_current_reg_high_addr->offset, addr_current_reg_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_current_address_high_reg, 
                           address_high, U_HEX16, buff, slot, 0);

			sprintf (buff," Low Current Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_low_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_low_cntr, 
                           address_low, U_HEX16, buff, slot, 0);

			sprintf (buff,"High Current Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_high_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_high_cntr, 
                           address_high, U_HEX16, buff, slot, 0);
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

            vec_current_reg_low_addr   = GETADDR (dpc, slot, DPC_SRAM_CURR_VEC_LO);
            vec_current_reg_high_addr  = GETADDR (dpc, slot, DPC_SRAM_CURR_VEC_HI);
            vec_counter_low_addr	   = GETADDR (dpc, slot, DPC_SRAM_VEC_COUNTER_LO);
            vec_counter_high_addr	   = GETADDR (dpc, slot, DPC_SRAM_VEC_COUNTER_HI);

            sprintf (buff," Low Current Vector Register at Address = 0x%.4X at Page = 0x%.1X", vec_current_reg_low_addr->offset, vec_current_reg_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_current_vector_low_reg, 
                           vector_low, U_HEX16, buff, slot, 0);

            sprintf (buff,"High Current Vector Register at Address = 0x%.4X at Page = 0x%.1X", vec_current_reg_high_addr->offset, vec_current_reg_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_current_vector_high_reg, 
                           vector_high, U_HEX16, buff, slot, 0);

			sprintf (buff," Low Current Vector Counter at Address = 0x%.4X at Page = 0x%.1X", vec_counter_low_addr->offset, vec_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_vector_low_cntr, 
                           vector_low, U_HEX16, buff, slot, 0);

			sprintf (buff,"High Current Vector Counter at Address = 0x%.4X at Page = 0x%.1X", vec_counter_high_addr->offset, vec_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_vector_high_cntr, 
                           vector_high, U_HEX16, buff, slot, 0);
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_ADDR_HI, 0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_LO,  0x0000);
		SETREG (dpc, slot, DPC_SRAM_NEXT_VEC_HI,  0x0000);
			// Transfer registers to current registers and counters
		SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);

	return test_passed;
} // test_send_counters

BOOL test_arec_counters (int slot, int testid_offset)
{
 char			buff[128];
 const char     *test_name = "AREC Counter";

 unsigned short address_low,
				address_high,
				read_address_low_cntr,
				read_address_high_cntr;
 unsigned long	address;
 PBoardRegDef	addr_counter_low_addr,
				addr_counter_high_addr;

    BOOL            test_passed = true;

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

            addr_counter_low_addr  = GETADDR ( dpc, slot, DPC_ARAM_ADDR_COUNTER_LO );
            addr_counter_high_addr = GETADDR ( dpc, slot, DPC_ARAM_ADDR_COUNTER_HI );

            sprintf (buff," Low Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_low_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_low_cntr, 
                           address_low, U_HEX16, buff, slot, 0);

            sprintf (buff,"High Address Counter at Address = 0x%.4X at Page = 0x%.1X", addr_counter_high_addr->offset, addr_counter_low_addr->page);
            test_passed &= DatalogFail(testid_offset, test_name, read_address_high_cntr, 
                           address_high, U_HEX16, buff, slot, 0);
		} // for address

	// Clean up
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, 0x0000);
		SETREG (dpc, slot, DPC_ARAM_ADDR_LO, 0x0000);
		// Transfer registers to counters
		SETREG (dpc, slot, DPC_ARAM_CONTROL, 0x0001 );

	return test_passed;
} // test_arec_counters


BOOL DatalogFail(int testid_offset, const char* test_name, unsigned short measured, 
                unsigned short expected, STI_UNITS unit, const char* buff, int slot, int channel)
{
    // Log result only in case of failure
    if (measured != expected)
    {
        tester->DLog(testid_offset, test_name, measured, 
                     expected, expected, unit, buff, slot, channel);
        return false;
    }
    return true;
}

