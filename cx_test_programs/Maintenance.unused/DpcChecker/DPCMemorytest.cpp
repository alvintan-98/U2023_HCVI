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
// | Software Module Name  :	DPCMemorytest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies all memories on the board by performing 
// |				a memory march test.
// |
// |				The test is performed as an 8 step process as follows:
// |					1) Verify the Small Vector Memory (32K x 64)
// |					2) Verify the Large Vector Memory (8M x 48/64)
// |					3) Verify the Asynchronous Receive Memory (256K x 16)
// |					4) Verify the History Memory (32K x 64)
// |					5) Verify the Waveform Receive Memory (256K x 16)
// |					6) Verify the Waveform Send Memory (256K x 16)
// |					7) Verify the Timing Set Memory (16 x 16) * 8 *16
// |					8) Verify the Sample&Hold Memory (8 x 12/16) * 16
// |
// |		Note:
// |			A typical memory march test is an address and data integrity test performed as follows:
// |				1) Clear the memory
// |				2) Address = 0	// read 0's, write 5's
// |					while (address <= maximum address) {
// |						read 0's
// |						write 5's
// |						increment address
// |					} // While address
// |				3) Address = 0	// read 5's, write A's
// |					while (address <= maximum address) {
// |						read 5's
// |						write A's
// |						increment address
// |					} // While address
// |				4) Address = 0	// read A's, write 0's
// |					while (address <= maximum address) {
// |						read A's
// |						write 0's
// |						increment address
// |					} // While address
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 15-May-2002	DL.B  DL.B  Changed send memory test cpu enable for Shrec_FPGA_Rev2 
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

#define MAX_FAILS_TO_LOG 10

 // Local Utility functions
	
 bool svm_mem_test      (int slot, int testid_offset);
 bool lvm_mem_test      (int slot, int testid_offset);
 bool lvm_address_test  (int slot, int testid_offset);
 bool arec_mem_test     (int slot, int testid_offset);
 bool history_mem_test  (int slot, int testid_offset);
 bool waveform_rec_mem_test (int slot, int testid_offset);
 bool waveform_snd_mem_test (int slot, int testid_offset);
 bool tset_mem_test     (int slot, int testid_offset);
 bool sh_mem_test       (int slot, int testid_offset);
 bool ads_mem_test      (int slot, int testid_offset);
 bool test_svm_memory   (int slot, int testid_offset, 
                                 unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_expect4, unsigned short mem_write0,
								 unsigned short mem_write1,  unsigned short mem_write2,
								 unsigned short mem_write3,  unsigned short mem_write4);
 bool test_lvm_memory   (int slot, int testid_offset, 
                                 unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_write0,  unsigned short mem_write1,
								 unsigned short mem_write2,  unsigned short mem_write3);
 bool test_lvm_address  (int slot, int testid_offset, 
                                 unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_write0,  unsigned short mem_write1,
								 unsigned short mem_write2,  unsigned short mem_write3);
 bool test_hist_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);
 bool test_rec_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);
 bool test_snd_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);
 bool test_tset_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);
 bool test_sh_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);
 bool test_ads_memory	(int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write);


CCV_STATE DPCMemorytest (int slot, int dlogNumber)
{

    tester->DLogTestTitle("dpc_ck: Memory");

	CCV_STATE test_status = CCV_PASSED;

	if (!svm_mem_test(slot, abs(DPCCK_AUTONUM) * 1)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // svm_mem_test

	if (!lvm_address_test(slot, abs(DPCCK_AUTONUM) * 2)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_FAILED;
	} // lvm_address_test 

	if ( !tester->GetModeVarBool (SKIP_EXTENSIVE_LVM_MEMORY_TEST))
	{
		if (!lvm_mem_test(slot, abs(DPCCK_AUTONUM) * 3)) {
			test_status = CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		} // lvm_mem_test
	} // tester->GetModeVarBool

	if (!arec_mem_test(slot, abs(DPCCK_AUTONUM) * 4)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // arec_mem_test 

	if (!history_mem_test(slot, abs(DPCCK_AUTONUM) * 5)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // history_mem_test

	if (!waveform_rec_mem_test(slot, abs(DPCCK_AUTONUM) * 6)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // waveform_rec_mem_test

	if (!waveform_snd_mem_test(slot, abs(DPCCK_AUTONUM) * 7)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // waveform_snd_mem_test

	if (!tset_mem_test(slot, abs(DPCCK_AUTONUM) * 8)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // tset_mem_test

	if (!sh_mem_test(slot, abs(DPCCK_AUTONUM) * 9)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // sh_mem_test

/*	if (!ads_mem_test(slot, abs(DPCCK_AUTONUM) * 10)) {
		test_status = CCV_FAILED;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return CCV_ABORTED;
	} // ads_mem_test
*/

	return test_status;
} // DPCMemorytest

// Svm memory test
bool svm_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write0,
				mem_write1,
				mem_write2,
				mem_write3,
				mem_write4,
				mem_expect0,
				mem_expect1,
				mem_expect2,
				mem_expect3,
				mem_expect4,
				address;
 int			i;

	tester->DLogTestMessage(0,"DPC Svm Memory Test");
 
	// Get cpu access in write mode to the SVM Memory
		SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_MODE));

	// Clear memory
		// start by initializing the starting address and data to 0
		address  = 0x0000;
		mem_write0	= 0;
		mem_write1	= 0;
		mem_write2	= 0;
		mem_write3	= 0;
		mem_write4	= 0;
		SETREG ( dpc, slot, DPC_SVM_ADDR_LO, address );
		SETREG ( dpc, slot, DPC_SVM_DATA_0, mem_write0 );
		SETREG ( dpc, slot, DPC_SVM_DATA_1, mem_write1 );
		SETREG ( dpc, slot, DPC_SVM_DATA_2, mem_write2 );
		SETREG ( dpc, slot, DPC_SVM_DATA_3, mem_write3 );
		SETREG ( dpc, slot, DPC_SVM_DATA_4, mem_write4 );

		// use the global command register to increment thru the address field
			for (i = 0x0000; i <= MAX_SVM_ADD; i++) 
				SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_MODE+DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_WRITE_ALL+DPC_SBI_CR_SVM_INCR));//0x0303 );
		
		// Disable cpu access to the SVM Memory
			SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	// Read 0's write 5's
		mem_expect0 = 0x0000;
		mem_expect1 = 0x0000;
		mem_expect2 = 0x0000;
		mem_expect3 = 0x0000;
		mem_expect4 = 0x0000;
		mem_write0	= 0x5555;
		mem_write1	= 0x6666;
		mem_write2	= 0x7777;
		mem_write3	= 0x8888;
		mem_write4	= 0x9999;
		if (!test_svm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) {
			test_passed = false;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return false;
		} // test_svm_memory read 0's

	// Read 5's write A's
		mem_expect0 = 0x5555;
		mem_expect1 = 0x6666;
		mem_expect2 = 0x7777;
		mem_expect3 = 0x8888;
		mem_expect4 = 0x9999;
		mem_write0	= 0xAAAA;
		mem_write1	= 0xBBBB;
		mem_write2	= 0xCCCC;
		mem_write3	= 0xDDDD;
		mem_write4	= 0xEEEE;
		if (!test_svm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) {
			test_passed = false;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return false;
		} // test_svm_memory read 5's
	// Read A's write 0's
		mem_expect0 = 0xAAAA;
		mem_expect1 = 0xBBBB;
		mem_expect2 = 0xCCCC;
		mem_expect3 = 0xDDDD;
		mem_expect4 = 0xEEEE;
		mem_write0	= 0x0000;
		mem_write1	= 0x0000;
		mem_write2	= 0x0000;
		mem_write3	= 0x0000;
		mem_write4	= 0x0000;
		if (!test_svm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) { 
			test_passed = false;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return false;
		} // test_svm_memory read A's
		
	// Clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);

	return test_passed;
} // svm_mem_test

bool test_svm_memory (int slot, int testid_offset, unsigned short mem_expect0, unsigned short mem_expect1, 
								unsigned short mem_expect2, unsigned short mem_expect3,
								unsigned short mem_expect4, unsigned short mem_write0,
								unsigned short mem_write1,	unsigned short mem_write2,
								unsigned short mem_write3,	unsigned short mem_write4)
{
    char		    buff[128];
    unsigned short  address,
                    mem_read;
    PBoardRegDef	regAddr;
    int			    number_errors = 0, // number of dlog errors
                    test_status = CCV_PASSED;  // cummulative pass/fail status of all addresses
    bool            test_status_addr = true;   // pass/fail status for current address only

    unsigned short  mem_expect[5]   = {mem_expect0, mem_expect1, 
                                       mem_expect2, mem_expect3, mem_expect4};
    unsigned short  DPC_SVM_DATA[5] = {DPC_SVM_DATA_0, DPC_SVM_DATA_1, 
                                       DPC_SVM_DATA_2, DPC_SVM_DATA_3, DPC_SVM_DATA_4};

    for (address = 0x0000; address <= MAX_SVM_ADD; address++) {
        test_status_addr = true;   // reset to pass

        // Get cpu read access to svm memory
        SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_SVM_ACCESS );
        SETREG ( dpc, slot, DPC_SVM_ADDR_LO, address );

        for (int i = 0; i < 5; i++) {
            mem_read = GETREG ( dpc, slot, DPC_SVM_DATA[i] );
            if (mem_read != mem_expect[i])
            {
                test_status_addr = false;
                test_status = CCV_FAILED;
                if (number_errors++ < MAX_FAILS_TO_LOG)
                {
                    regAddr = GETADDR ( dpc, slot, DPC_SVM_DATA[i] );
                    sprintf (buff, "Svm Memory at Address = 0x%X, Data Register Address = 0x%.4X", address, regAddr->offset);
                    tester->DLog(testid_offset, NULL, mem_read, 
                            mem_expect[i], mem_expect[i], U_HEX16, buff, slot, 0);
                }
            }
        }
        // Get cpu write access to svm memory
        SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_MODE) );
        SETREG ( dpc, slot, DPC_SVM_DATA_0, mem_write0 );
        SETREG ( dpc, slot, DPC_SVM_DATA_1, mem_write1 );
        SETREG ( dpc, slot, DPC_SVM_DATA_2, mem_write2 );
        SETREG ( dpc, slot, DPC_SVM_DATA_3, mem_write3 );
        SETREG ( dpc, slot, DPC_SVM_DATA_4, mem_write4 );

        // Write and increment
        SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_MODE+DPC_SBI_CR_SVM_WRITE_ALL+DPC_SBI_CR_SVM_INCR) );

        if (test_status_addr == false) {
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "Svm Memory Test ABORTED Early");
                break;
            } // if tester
        } 
    } // for address

    // clean up
    SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "Svm Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

    return (test_status == CCV_PASSED);
} // test_svm_memory

// Lvm memory test
bool lvm_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned int	mem_write0,
				mem_write1,
				mem_write2,
				mem_write3,
				mem_expect0,
				mem_expect1,
				mem_expect2,
				mem_expect3,
				address_low,
				address_high;
 int			i,
				readword,
				readwordmask;
 long int		address;


	tester->DLogTestMessage(0,"DPC Lvm Memory Test");

	// Init Dram controller   
		SETREG ( dpc, slot, DPC_LVM_CONTROL, DPC_LVM_RF_DISABLE );						// refresh disabled
		SETREG ( dpc, slot, DPC_LVM_CONTROL, (DPC_LVM_RF_DISABLE+DPC_LVM_SDRAM_INIT) ); // LVM init (toggle LSB)
		SETREG ( dpc, slot, DPC_LVM_CONTROL, DPC_LVM_RF_DISABLE );						// keep refresh disabled
	
	// wait until LVM controller idle
		for (i = 0; i < 0x00FF; i++) {					
			readword = GETREG( dpc, slot, DPC_LVM_STATUS); 
			readwordmask = readword & 0x00FF;
			if (readwordmask == 0x0000)
				break;
		} // for i
		SETREG( dpc, slot, DPC_LVM_CONTROL, 0x0000 );		// refresh enable
	
	// Clear memory
		// Get cpu access in write mode to the LVM Memory
			SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );
		address 		= 0x00000000;
		address_high	= (unsigned short) (address >> 16);
		address_low 	= (unsigned short) address;
		SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
		SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
		mem_write0	= 0;
		mem_write1	= 0;
		mem_write2	= 0;
		mem_write3	= 0;
		SETREG ( dpc, slot, DPC_LVM_DATA_0, mem_write0 );
		SETREG ( dpc, slot, DPC_LVM_DATA_1, mem_write1 );
		SETREG ( dpc, slot, DPC_LVM_DATA_2, mem_write2 );
		SETREG ( dpc, slot, DPC_LVM_DATA_3, mem_write3 );
		// use the global command register to increment thru the address field
			for (i = 0x0000; i <= MAX_LVM_ADD; i++) 
				SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C0C );
	// Read 0's write incrementing 5's
		mem_expect0 = (0x0000 & LVM_DATA_MASK);
		mem_expect1 = (0x0000 & LVM_DATA_MASK);
		mem_expect2 = (0x0000 & LVM_DATA_MASK);
		mem_expect3 = (0x0000 & LVM_DATA_MASK);
		mem_write0	= (0x5555 & LVM_DATA_MASK);
		mem_write1	= (0x6666 & LVM_DATA_MASK);
		mem_write2	= (0x7777 & LVM_DATA_MASK);
		mem_write3	= (0x8888 & LVM_DATA_MASK);
		if (!test_lvm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Read incrementing 5's write incrementing A's
		mem_expect0 = (0x5555 & LVM_DATA_MASK);
		mem_expect1 = (0x6666 & LVM_DATA_MASK);
		mem_expect2 = (0x7777 & LVM_DATA_MASK);
		mem_expect3 = (0x8888 & LVM_DATA_MASK);
		mem_write0	= (0xAAAA & LVM_DATA_MASK);
		mem_write1	= (0x9999 & LVM_DATA_MASK);
		mem_write2	= (0x8888 & LVM_DATA_MASK);
		mem_write3	= (0x7777 & LVM_DATA_MASK);
		if (!test_lvm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Read incrementing A's write 0's
		mem_expect0 = (0xAAAA & LVM_DATA_MASK);
		mem_expect1 = (0x9999 & LVM_DATA_MASK);
		mem_expect2 = (0x8888 & LVM_DATA_MASK);
		mem_expect3 = (0x7777 & LVM_DATA_MASK);
		mem_write0	= (0x0000 & LVM_DATA_MASK);
		mem_write1	= (0x0000 & LVM_DATA_MASK);
		mem_write2	= (0x0000 & LVM_DATA_MASK);
		mem_write3	= (0x0000 & LVM_DATA_MASK);
		if (!test_lvm_memory (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	return test_passed;
} // lvm_mem_test

// Lvm address test
bool lvm_address_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned int	mem_write0,
				mem_write1,
				mem_write2,
				mem_write3,
				mem_expect0,
				mem_expect1,
				mem_expect2,
				mem_expect3,
				address_low,
				address_high;
 int			i,
				readword,
				readwordmask;
 long int		address;


	tester->DLogTestMessage(0,"DPC Lvm Address Test");

	// Init Dram controller   
		SETREG ( dpc, slot, DPC_LVM_CONTROL, DPC_LVM_RF_DISABLE );						// refresh disabled
		SETREG ( dpc, slot, DPC_LVM_CONTROL, (DPC_LVM_RF_DISABLE+DPC_LVM_SDRAM_INIT) ); // LVM init (toggle LSB)
		SETREG ( dpc, slot, DPC_LVM_CONTROL, DPC_LVM_RF_DISABLE );						// keep refresh disabled
	
	// wait until LVM controller idle
		for (i = 0; i < 0x00FF; i++) {					
			readword = GETREG( dpc, slot, DPC_LVM_STATUS); 
			readwordmask = readword & 0x00FF;
			if (readwordmask == 0x0000)
				break;
		} // for i
		SETREG( dpc, slot, DPC_LVM_CONTROL, 0x0000 );		// refresh enable
	
	// Clear 8 address locations with each address line
		// Get cpu access in write mode to the LVM Memory
			SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );

		mem_write0	= 0;
		for (address = 8; address < (MAX_LVM_ADD + 1); (address = address << 1)) {			
			address_high	= (unsigned short) (address >> 16);
			address_low 	= (unsigned short) address;
			SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
			SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_LVM_DATA_0, mem_write0 );
			SETREG ( dpc, slot, DPC_LVM_DATA_1, mem_write0 );
			SETREG ( dpc, slot, DPC_LVM_DATA_2, mem_write0 );
			SETREG ( dpc, slot, DPC_LVM_DATA_3, mem_write0 );
			// use the global command register to increment thru the address field
				for (i = 0; i <= 7; i++) 
					SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C0C );
		} // for address

	// Read 0's write incrementing 5's
		mem_expect0 = (0x0000 & LVM_DATA_MASK);
		mem_expect1 = (0x0000 & LVM_DATA_MASK);
		mem_expect2 = (0x0000 & LVM_DATA_MASK);
		mem_expect3 = (0x0000 & LVM_DATA_MASK);
		mem_write0	= (0x5555 & LVM_DATA_MASK);
		mem_write1	= (0x6666 & LVM_DATA_MASK);
		mem_write2	= (0x7777 & LVM_DATA_MASK);
		mem_write3	= (0x8888 & LVM_DATA_MASK);
		if (!test_lvm_address (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Read incrementing 5's write incrementing A's
		mem_expect0 = (0x5555 & LVM_DATA_MASK);
		mem_expect1 = (0x6666 & LVM_DATA_MASK);
		mem_expect2 = (0x7777 & LVM_DATA_MASK);
		mem_expect3 = (0x8888 & LVM_DATA_MASK);
		mem_write0	= (0xAAAA & LVM_DATA_MASK);
		mem_write1	= (0x9999 & LVM_DATA_MASK);
		mem_write2	= (0x8888 & LVM_DATA_MASK);
		mem_write3	= (0x7777 & LVM_DATA_MASK);
		if (!test_lvm_address (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Read incrementing A's write 0's
		mem_expect0 = (0xAAAA & LVM_DATA_MASK);
		mem_expect1 = (0x9999 & LVM_DATA_MASK);
		mem_expect2 = (0x8888 & LVM_DATA_MASK);
		mem_expect3 = (0x7777 & LVM_DATA_MASK);
		mem_write0	= (0x0000 & LVM_DATA_MASK);
		mem_write1	= (0x0000 & LVM_DATA_MASK);
		mem_write2	= (0x0000 & LVM_DATA_MASK);
		mem_write3	= (0x0000 & LVM_DATA_MASK);
		if (!test_lvm_address (slot, testid_offset, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
	// Clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	return test_passed;
} // lvm_address_test

bool test_lvm_address (int slot, int testid_offset, unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_write0,	 unsigned short mem_write1,
								 unsigned short mem_write2,	 unsigned short mem_write3)
{
    char			buff[128];
    unsigned short  address_high,
                    address_low;
    unsigned long	address;
    int			    i,
                    j,
                    test_status = CCV_PASSED,
                    number_errors = 0;
    PBoardRegDef	regAddr;

    unsigned short  expect_data[4]  = {mem_expect0, mem_expect1, 
                                       mem_expect2, mem_expect3};
    unsigned short  write_data[4]   = {mem_write0, mem_write1, 
                                       mem_write2, mem_write3};
    unsigned short  DPC_LVM_DATA[4] = {DPC_LVM_DATA_0, DPC_LVM_DATA_1, 
                                       DPC_LVM_DATA_2, DPC_LVM_DATA_3};
    unsigned short  read_data[4];
    bool            test_status_addr = true; // pass/fail status for current address only

    // Read and verify.
    for (address = 8; address < (MAX_LVM_ADD + 1); (address = address << 1)) {			
        // Get cpu access in read mode to the LVM Memory
        SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_LVM_ACCESS );

        address_high = (unsigned short) (address >> 16);
        address_low  = (unsigned short) address;

        SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
        SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
        // read 8 lvm locations
        for (i = 0; i < 8; i++) {
            test_status_addr = true; // reset to pass
            for (j = 0; j < 4; j++) {
                read_data[j] = GETREG  ( dpc, slot, DPC_LVM_DATA[j] );
                if (read_data[j] != expect_data[j])
                {
                    test_status_addr = false;
                    test_status = CCV_FAILED;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
                        regAddr = GETADDR ( dpc, slot, DPC_LVM_DATA[j] );
                        sprintf (buff,"Lvm Memory at Address = 0x%lX, Data Register Address = 0x%.4X", address, regAddr->offset);
                        tester->DLog(testid_offset, NULL, read_data[j], 
                                expect_data[j], expect_data[j], U_HEX16, buff, slot, 0);
                    }
                }
            }

            // Get next lvm vector data
            SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR) );
            // if memory is being verified for inc. or dec. pattern; otherwise it's cleared
            if ((expect_data[0] != 0) | (expect_data[1] != 0) |
                (expect_data[2] != 0) | (expect_data[3] != 0)) {
                expect_data[0] = ((expect_data[0] + 0x1111) & LVM_DATA_MASK);
                expect_data[1] = ((expect_data[1] + 0x1111) & LVM_DATA_MASK);
                expect_data[2] = ((expect_data[2] + 0x1111) & LVM_DATA_MASK);
                expect_data[3] = ((expect_data[3] + 0x1111) & LVM_DATA_MASK);
            }
        } // for i

        // Get cpu access in write mode to the LVM Memory
        SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );
        SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
        SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );

        // write 8 lvm locations	
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 4; j++) {
                SETREG ( dpc, slot, DPC_LVM_DATA[j], write_data[j] );
                write_data[j] = ((write_data[j] + 0x1111) & LVM_DATA_MASK);
            }
            // Write data and increment lvm address
            SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR+DPC_SBI_CR_LVM_WRITE_ALL) );
        } // for i

        if (test_status_addr == false) {
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "Lvm Address Test ABORTED Early");
                break;
            } // if tester
        }
    } // for address

    // clean up
    SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "LVM Address Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

    return (test_status == CCV_PASSED);
} // test_lvm_address



bool test_lvm_memory (int slot, int testid_offset, unsigned short mem_expect0, unsigned short mem_expect1, 
								unsigned short mem_expect2, unsigned short mem_expect3,
								unsigned short mem_write0,	unsigned short mem_write1,
								unsigned short mem_write2,	unsigned short mem_write3)
{
    char			buff[128];
    unsigned short  address_high,
                    address_low;
    unsigned long	address;
    int			    i,
                    j,
                    channel_to_test = 0,
                    number_errors = 0;
    bool            test_status = true;
    PBoardRegDef	regAddr;
    unsigned short  expect_data[4]  = {mem_expect0, mem_expect1, 
                                       mem_expect2, mem_expect3};
    unsigned short  write_data[4]   = {mem_write0, mem_write1, 
                                       mem_write2, mem_write3};
    unsigned short  DPC_LVM_DATA[4] = {DPC_LVM_DATA_0, DPC_LVM_DATA_1, 
                                       DPC_LVM_DATA_2, DPC_LVM_DATA_3};
    unsigned short  read_data[4];
    bool            test_status_addr = true; // pass/fail status for current address only

    // Read and verify.
    for (address = 0x00000000; address <= MAX_LVM_ADD; address = address + 8) {
        // Get cpu access in read mode to the LVM Memory
        SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_LVM_ACCESS );

        address_high	= (unsigned short) (address >> 16);
        address_low 	= (unsigned short) address;
        SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
        SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );

        // read 8 lvm locations
        for (i = 0; i < 8; i++) {
            test_status_addr = true; // reset to pass
            for (j = 0; j < 4; j++) {
                read_data[j] = GETREG  ( dpc, slot, DPC_LVM_DATA[j] );
                if (read_data[j] != expect_data[j])
                {
                    test_status_addr = false;
                    test_status      = false;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
                        regAddr = GETADDR ( dpc, slot, DPC_LVM_DATA[j] );
                        sprintf (buff,"Lvm Memory at Address = 0x%lX, Data Register Address = 0x%.4X", address, regAddr->offset);
                        tester->DLog(testid_offset, NULL, read_data[j], 
                                expect_data[j], expect_data[j], U_HEX16, buff, slot, channel_to_test);
                    }
                }
            }

            // Get next lvm vector data
            SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR) );
            // if memory is being verified for inc. or dec. pattern; otherwise it's cleared
            if ((expect_data[0] != 0) | (expect_data[1] != 0) |
                (expect_data[2] != 0) | (expect_data[3] != 0)) {
                expect_data[0] = ((expect_data[0] + 0x1111) & LVM_DATA_MASK);
                expect_data[1] = ((expect_data[1] + 0x1111) & LVM_DATA_MASK);
                expect_data[2] = ((expect_data[2] + 0x1111) & LVM_DATA_MASK);
                expect_data[3] = ((expect_data[3] + 0x1111) & LVM_DATA_MASK);
            }
        } // for i

        // Get cpu access in write mode to the LVM Memory
        SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );
        SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
        SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
        // write 8 lvm locations	
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 4; j++) {
                SETREG ( dpc, slot, DPC_LVM_DATA[j], write_data[j] );
                write_data[j] = ((write_data[j] + 0x1111) & LVM_DATA_MASK);
            }
            // Write data and increment lvm address
            SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR+DPC_SBI_CR_LVM_WRITE_ALL) );
        } // for i

        if (test_status_addr == false) {
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "Lvm Memory Test ABORTED Early");
                break;
            } // if tester
        }
    } // for address

    // clean up
    SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "LVM Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

    return test_status;
} // test_lvm_memory

// arec memory test
bool arec_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 char			buff[128];
 char			test_name_buff[128];
 unsigned short mem_write,
				mem_expect,
				mem_read,
				address_low,
				address_high;
 unsigned long	address;
 int			i,
				number_errors = 0;
 bool           test_status_addr = true; // pass/fail status of current address only

	sprintf (test_name_buff, "DPC AREC Memory Test");
	tester->DLogTestMessage(0,"DPC AREC Memory Test");

	// Clear memory
		// start by initializing the starting address and data
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu write mode access and CPU Trigger the AREC Memory to get write access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0080 );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0041 );
			mem_write	 = 0;
		// auto decrement thru the address field
			for (i = 0; i <= MAX_AREC_ADD; i++)
				SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
		// perform 3 dummy write operations to pipeline data into the memory
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
	// Read 0's
		// start by initializing the starting address
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu read mode access and CPU Trigger the AREC Memory to get read access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0080 );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0001 );
		// perform 5 dummy read operations to synchronize strobes
			CLREG ( dpc, slot, DPC_ARAM_DATA);   // One read for STI Bus
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 4 for pipeline init 
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect = 0x0;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
                test_status_addr = true; // reset to pass
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
                if (mem_read != mem_expect)
                {
                    test_status_addr = false;
                    test_passed      = false;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
                        sprintf (buff,"AREC Memory at Address = 0x%X", i);
                        tester->DLog(testid_offset, test_name_buff, mem_read, 
                                     mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                    }
                    if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                        tester->DLogTestMessage(0, "AREC Memory Test ABORTED Early");
                        break;
                    } // if tester
                }
			} // for i

	// Write Decrementing pattern from Max Address
		// start by initializing the starting address and data
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu write mode access and CPU Trigger the AREC Memory to get write access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, DPC_ARAM_AREC_ACQUIRE_RESET );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, (DPC_ARAM_CONTROL_CPU_TRIGGER+DPC_ARAM_CONTROL_CPU_WRITE_ENABLE) );
			mem_write	 = 0xFFFF;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
				SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
				mem_write	= mem_write - 1;
			} // for i
		// perform 3 write operations to syncronize strobes
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
	// Read decrementing pattern from Max Address
		// start by initializing the starting address
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu read mode access and CPU Trigger the AREC Memory to get read access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0080 );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0001 );
		// perform 5 dummy read operations to synchronize strobes
            CLREG ( dpc, slot, DPC_ARAM_DATA);   // One read for STI Bus
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 4 for pipeline init
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect	= 0xFFFF;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
                test_status_addr = true; // reset to pass
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
                if (mem_read != mem_expect)
                {
                    test_status_addr = false;
                    test_passed      = false;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
                        sprintf (buff,"AREC Memory at Address = 0x%X", i);
                        tester->DLog(testid_offset, test_name_buff, mem_read, 
                                     mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                    }
                    if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                        tester->DLogTestMessage(0, "AREC Memory Test ABORTED Early");
                        break;
                    } // if tester
                }
				mem_expect	= mem_expect - 1;
			} // for i
                
	// Write incrementing pattern from Max Address
		// start by initializing the starting address and data
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu write mode access and CPU Trigger the AREC Memory to get write access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0080 );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0041 );
		mem_write	 = 0x0000;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
				SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
				mem_write = mem_write + 1;
			} // for i
		// perform 3 write operations to syncronize strobes
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
			SETREG ( dpc, slot, DPC_ARAM_DATA, mem_write );
	// Read incrementing pattern from Max Address
		// start by initializing the starting address
			address = MAX_AREC_ADD;
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_ARAM_ADDR_LO, address_low );
			SETREG ( dpc, slot, DPC_ARAM_ADDR_HI, address_high );
		// Cpu read mode access and CPU Trigger the AREC Memory to get read access
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0080 );
			SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0001 );
		// perform 5 dummy read operations to synchronize strobes
            CLREG ( dpc, slot, DPC_ARAM_DATA);   // One read for STI Bus
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect	= 0x0000;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
                test_status_addr = true; // reset to pass
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
                if (mem_read != mem_expect)
                {
                    test_status_addr = false;
                    test_passed      = false;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
                        sprintf (buff,"AREC Memory at Address = 0x%X", i);
                        tester->DLog(testid_offset, test_name_buff, mem_read, 
                                     mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                    }
                    if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                        tester->DLogTestMessage(0, "AREC Memory Test ABORTED Early");
                        break;
                    } // if tester
                }

				mem_expect = mem_expect + 1;
			} // for i

	// Clean up
	SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "AREC Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

	return test_passed;
} // arec_mem_test

// history memory test
bool history_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				address,
				hist_reg;

	tester->DLogTestMessage(0,"DPC History Memory Test");

	// Get cpu access 
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0001 );
	// Clear memory
		mem_write = 0;
		for (address = 0x0000; address <= MAX_HIST_ADD; address++) {
			SETREG ( dpc, slot, DPC_HRAM_ADDR, address );
			for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) 
				SETREG (dpc, slot, hist_reg, mem_write);
		} // for address
	// Read 0's write incrementing 5's
		mem_expect	= 0x0000;
		mem_write	= 0x5555;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// Read 5's write A's
		mem_expect	= 0x5555;
		mem_write	= 0xAAAA;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// Read A's 0's
		mem_expect	= 0xAAAA;
		mem_write	= 0x0000;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// Read 0's write incrementing 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// Read incrementing A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_hist_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_hist_memory
	// clean up
		// Disable cpu access to history memory
			SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0000 );

	return test_passed;
} // history_mem_test

// test_history_memory
bool test_hist_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
    char            buff[128];
    unsigned short  address,
                    mem_read,
                    hist_reg;
    int			    number_errors = 0,
                    test_status = CCV_PASSED;
    PBoardRegDef	regAddr;
    bool            aborted = false; // needed to break out of address for loop
    bool            test_status_addr = true; // pass/fail status of current address

    // Get cpu access and disable auto-inc address 
    SETREG ( dpc, slot, DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE );

    for (address = 0x0000; address <= MAX_HIST_ADD && !aborted; address++) {
        SETREG ( dpc, slot, DPC_HRAM_ADDR, address );
        for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) {
            test_status_addr = true; // reset to pass
            mem_read = GETREG (dpc, slot, hist_reg);
            if (mem_read != mem_expect)
            {
                test_status_addr = false;
                test_status = CCV_FAILED;
                if (number_errors++ < MAX_FAILS_TO_LOG)
                {
                    regAddr = GETADDR ( dpc, slot, hist_reg );
                    sprintf (buff,"History Memory at Address = 0x%X Data Register Address = 0x%.4X", address, regAddr->offset);
                    tester->DLog(testid_offset, NULL, mem_read, 
                            mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                }
                if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                    tester->DLogTestMessage(0, "History Memory Test ABORTED Early");
                    aborted = true;
                    break;
                } // if tester
            }
            SETREG ( dpc, slot, hist_reg, mem_write );
        } // for hist_reg
    } // for address

    // clean up
    SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "History Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

    return (test_status == CCV_PASSED);
} // test_hist_memory

// waveform receive memory test
bool waveform_rec_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,counter;

	tester->DLogTestMessage(0,"DPC Waveform Receive Memory Test");

	// get CPU access and disable auto-inc mode
		SETREG ( dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x4000 );
	// Make sure we are not acquiring
		SETREG ( dpc, slot, DPC_RRAM_STATUS, 0x0002 );
	// Clear memory
		// start by initializing the vector countert
			counter 		= MAX_REC_ADD;
			count_low		= (unsigned short) counter;
			count_high		= (unsigned short) (counter >> 16);
			SETREG ( dpc, slot, DPC_RRAM_VEC_HI, count_high);
			SETREG ( dpc, slot, DPC_RRAM_VEC_LO, count_low );
		// Transfer registers to counters
			SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );
		mem_write = 0;
		for (address = 0x00000000; address <= MAX_REC_ADD; address++) {
			address_low 	= (unsigned short) address;
			address_high	= (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_RRAM_ADDR_HI, address_high);
			SETREG ( dpc, slot, DPC_RRAM_ADDR_LO, address_low );
			// Transfer registers to counters
				SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );
			SETREG ( dpc, slot, DPC_RRAM_DATA, mem_write );
		} // for address
	// Read 0's write 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_rec_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_rec_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_rec_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_rec_memory
	// Read A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_rec_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_rec_memory

	return test_passed;
} // waveform_rec_mem_test

bool test_rec_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
    char			buff[128];
    unsigned short mem_read,
                   address_low,
                   address_high,
                   count_low,
                   count_high;
    unsigned long	address,counter;
    int			number_errors = 0,
                test_status = CCV_PASSED;
    bool            test_status_addr = true; // pass/fail status of current address
    PBoardRegDef	regAddr;

    // Get cpu access to the Receive Memory and disable auto-inc
    SETREG ( dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x4000 );
    // Make sure we are not acquiring
    SETREG ( dpc, slot, DPC_RRAM_STATUS, 0x0002 );
    // Load the vector counter with max value
    counter 	= MAX_REC_ADD;
    count_low	= (unsigned short) counter;
    count_high	= (unsigned short) (counter >> 16);
    SETREG ( dpc, slot, DPC_RRAM_VEC_HI, count_high );
    SETREG ( dpc, slot, DPC_RRAM_VEC_LO, count_low );

    for (address = 0x00000000; address <= MAX_REC_ADD; address++) {
        test_status_addr = true; // reset to pass
        address_low 	= (unsigned short) address;
        address_high	= (unsigned short) (address >> 16);
        SETREG ( dpc, slot, DPC_RRAM_ADDR_HI, address_high);
        SETREG ( dpc, slot, DPC_RRAM_ADDR_LO, address_low );
        // Transfer registers to counters
        SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );
        mem_read = GETREG ( dpc, slot, DPC_RRAM_DATA );
        if (mem_read != mem_expect)
        {
            test_status_addr = false;
            test_status = CCV_FAILED;
            if (number_errors++ < MAX_FAILS_TO_LOG)
            {
                regAddr = GETADDR ( dpc, slot, DPC_RRAM_DATA );
                sprintf (buff,"Receive Memory at Address = 0x%lX Data Register Address = 0x%.4X", address, regAddr->offset);
                tester->DLog(testid_offset, NULL, mem_read, 
                        mem_expect, mem_expect, U_HEX16, buff, slot, 0);
            }
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "Receive Memory Test ABORTED Early");
                break;
            } // if tester
        }
        SETREG ( dpc, slot, DPC_RRAM_DATA, mem_write );
    } // for address

    // clean up
    SETREG ( dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "Receive Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

    return (test_status == CCV_PASSED);
} // test_rec_memory

// waveform send memory test
bool waveform_snd_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,counter;

	tester->DLogTestMessage(0,"DPC Waveform Send Memory Test");
	
	// Get cpu access to the Send Memory and disable auto-inc mode
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x5800 ); // DL.B was 4000
	// Clear memory
		counter 	= MAX_SND_ADD;
		count_low	= (unsigned short) counter;
		count_high	= (unsigned short) (counter >> 16);
		SETREG ( dpc, slot, DPC_SRAM_NEXT_VEC_HI, count_high);
		SETREG ( dpc, slot, DPC_SRAM_NEXT_VEC_LO, count_low );
		// load counters command 
			SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);

		mem_write	   = 0;
		for (address = 0x00000000; address <= MAX_SND_ADD; address++) {
			address_low    = (unsigned short) address;
			address_high   = (unsigned short) (address >> 16);
			SETREG ( dpc, slot, DPC_SRAM_NEXT_ADDR_HI, address_high);
			SETREG ( dpc, slot, DPC_SRAM_NEXT_ADDR_LO, address_low );
			// load counters command 
				SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);
			SETREG ( dpc, slot, DPC_SRAM_DATA, mem_write );
		} // for address

	// Read 0's write 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_snd_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_snd_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_snd_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_snd_memory
	// Read A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_snd_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_snd_memory
	
	// clean up
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000 );
		SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0000 );

	return test_passed;
} // waveform_snd_mem_test

bool test_snd_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
 char			buff[128];
 unsigned short mem_read,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,
				counter;
 int			number_errors = 0,
                test_status = CCV_PASSED;
 bool           test_status_addr = true; // pass/fail status of current address
 PBoardRegDef	regAddr;

	// Get cpu access to the Send Memory and disable auto-inc of address
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x5800 );  // was 4000
	// Load the vector counter with max value
		counter 	= MAX_SND_ADD;
		count_low	= (unsigned short) counter;
		count_high	= (unsigned short) (counter >> 16);
		SETREG ( dpc, slot, DPC_SRAM_NEXT_VEC_HI, count_high );
		SETREG ( dpc, slot, DPC_SRAM_NEXT_VEC_LO, count_low );
	for (address = 0x00000000; address <= MAX_SND_ADD; address++) {
		address_low 	= (unsigned short) address;
		address_high	= (unsigned short) (address >> 16);
		SETREG ( dpc, slot, DPC_SRAM_NEXT_ADDR_HI, address_high);
		SETREG ( dpc, slot, DPC_SRAM_NEXT_ADDR_LO, address_low );
		// load counters command 
		SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0004);
		mem_read = GETREG ( dpc, slot, DPC_SRAM_DATA );
        if (mem_read != mem_expect)
        {
            test_status_addr = false;
            test_status = CCV_FAILED;
            if (number_errors++ < MAX_FAILS_TO_LOG)
            {
		        regAddr = GETADDR ( dpc, slot, DPC_SRAM_DATA );
                sprintf (buff,"Send Memory at Address = 0x%lX Data Register Address = 0x%.4X", address, regAddr->offset);
                tester->DLog(testid_offset, NULL, mem_read, 
                        mem_expect, mem_expect, U_HEX16, buff, slot, 0);
            }
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "Send Memory Test ABORTED Early");
                break;
            } // if tester
        }
		SETREG ( dpc, slot, DPC_SRAM_DATA, mem_write );
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "Send Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

	return (test_status == CCV_PASSED);
} // test_snd_memory


// tset memory test
bool tset_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				tset_address,
				channel;
 int			delay_address;

	tester->DLogTestMessage(0,"DPC Tset Memory Test");
	
	// Clear memory
		mem_write	 = 0;
		for (channel = 0; channel <= 15; channel++) {
			for (tset_address = 0; tset_address <= MAX_TSET_ADDRESS; tset_address++) {
				SETPINREG (dpc, slot, channel, DPC_TIMING_SET_MEM_ADDR, tset_address);
				for (delay_address = DPC_DRV_START_RISING_CNT_DELAY; delay_address <= DPC_CMP_END_VER_DELAY; delay_address++) 
					SETPINREG (dpc, slot, channel, delay_address, mem_write);
			} // for tset_address
		} // for channel
	// Read 0's write 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_tset_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_tset_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_tset_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_tset_memory
	// Read A's 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_tset_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_tset_memory

	return test_passed;
} // tset_mem_test

bool test_tset_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
 char					buff[128];
 unsigned short 		channel,
						tset_address,
						delay_address,
						mem_read;
 int					number_errors = 0,
                        test_status = CCV_PASSED;
 bool                   test_status_addr = true; // pass/fail status of current address
 P_DDP_DPC_PIN_REG_DEF	regAddr;


	for (channel = 0; channel <= 15; channel++) {
		for (tset_address = 0; tset_address <= MAX_TSET_ADDRESS; tset_address++) {
			SETPINREG (dpc, slot, channel, DPC_TIMING_SET_MEM_ADDR, tset_address);
			for (delay_address = DPC_DRV_START_RISING_CNT_DELAY; delay_address <= DPC_CMP_END_VER_DELAY; delay_address++) {
				mem_read = GETPINREG (dpc, slot, channel, delay_address);
                if (mem_read != mem_expect)
                {
                    test_status_addr = false;
                    test_status = CCV_FAILED;
                    if (number_errors++ < MAX_FAILS_TO_LOG)
                    {
				        regAddr = GETPINADDR ( dpc, slot, delay_address );
                        sprintf (buff,"TSet Memory at Address = 0x%X Data Register Address = 0x%.4X", tset_address, regAddr->offset);
                        tester->DLog(testid_offset, NULL, mem_read, 
                                mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                    }
                    if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                        tester->DLogTestMessage(0, "TSet Memory Test ABORTED Early");
                        return false;
                    } // if tester
                }
				SETPINREG (dpc, slot, channel, delay_address, mem_write);
			} // for delay_address
		} // for tset_address
	} // for channel

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "TSet Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

	return (test_status == CCV_PASSED);
} // test_tset_memory

bool sh_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				sh_address,
				channel;

	tester->DLogTestMessage(0,"DPC Sample & Hold Memory Test");
	
	// Enable sample and hold cpu access
		channel = 0;
		SETPINREG (dpc, slot, channel, DPC_CHAN_SH_CONTROL, 0x0000);
	// Clear memory
		mem_write	 = 0;
		for (channel = 0; channel <= 15; channel++) {
			for (sh_address = DPC_CHAN_VIH; sh_address <= DPC_CHAN_VC; sh_address++) 
				SETPINREG (dpc, slot, channel, sh_address, mem_write);
		} // for channel

	// Read 0's write incrementing 5's
		mem_expect = 0x0000;
		mem_write  = 0x0555;
		if (!test_sh_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_sh_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x0555;
		mem_write  = 0x0AAA;
		if (!test_sh_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_sh_memory
	// Read incrementing A's write 0's
		mem_expect = 0x0AAA;
		mem_write  = 0x0000;
		if (!test_sh_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_sh_memory
	
	// clean up
		SETREG ( dpc, slot, DPC_CHAN_SH_CONTROL, 0x0000 );

	return test_passed;
} // sh_mem_test

bool test_sh_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
 char			buff[128];
 unsigned short channel,
				sh_address,
				mem_read,
				reg_address;
 int			number_errors = 0,
                test_status = CCV_PASSED;
 bool           test_status_addr = true; // pass/fail status of current address
 PBoardRegDef	regAddr;

	for (channel = 0; channel <= 15; channel++) {
		for (sh_address = DPC_CHAN_VIH; sh_address <= DPC_CHAN_VC; sh_address++) {
			mem_read = GETPINREG (dpc, slot, channel, sh_address);
            if (mem_read != mem_expect)
            {
                test_status_addr = false;
                test_status = CCV_FAILED;
                if (number_errors++ < MAX_FAILS_TO_LOG)
                {
			        regAddr	= GETADDR ( dpc, slot, sh_address );
			        reg_address = regAddr->offset - DPC_CHAN_VIH;
                    sprintf (buff,"Sample&Hold Memory on Channel = 0x%.4X Data Register Address = 0x%.4X", channel, reg_address);
                    tester->DLog(testid_offset, NULL, mem_read, 
                            mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                }
                if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                    tester->DLogTestMessage(0, "Sample&Hold Memory Test ABORTED Early");
                    return false;
                } // if tester
            }
            SETPINREG (dpc, slot, channel, sh_address, mem_write);
		} // for sh_address
	} // for channel

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "Sample&Hold Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

	return (test_status == CCV_PASSED);

} // test_sh_memory

// ads memory test
bool ads_mem_test (int slot, int testid_offset)
{
 bool			test_passed = true;
 unsigned short mem_write,
				mem_expect,
				address,
				ads_reg;
 
	tester->DLogTestMessage(0,"DPC ADS Memory Test");

	// Get cpu access 
		SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0001 );
	// Clear memory
		mem_write = 0;
		for (address = 0x0000; address <= MAX_ADS_ADD; address++) {
			SETREG ( dpc, slot, DPC_ADS_ADDR, address );
			for (ads_reg = DPC_ADS_DATA_0; ads_reg <= DPC_ADS_DATA_1; ads_reg++) 
				SETREG (dpc, slot, ads_reg, mem_write);
		} // for address
	// Read 0's write incrementing 5's
		mem_expect	= 0x0000;
		mem_write	= 0x5555;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// Read 5's write A's
		mem_expect	= 0x5555;
		mem_write	= 0xAAAA;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// Read A's 0's
		mem_expect	= 0xAAAA;
		mem_write	= 0x0000;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// Read 0's write incrementing 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// Read incrementing A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_ads_memory (slot, testid_offset, mem_expect, mem_write)) {
			test_passed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		} // if test_ads_memory
	// clean up
		// Disable cpu access to ads memory
			SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0000 );

	return test_passed;
} // ads_mem_test

// test_ads_memory
bool test_ads_memory (int slot, int testid_offset, unsigned short mem_expect, unsigned short mem_write)
{
 char			buff[128];
 unsigned short address,
				mem_read,
				ads_reg;
 int			number_errors = 0,
                test_status = CCV_PASSED;
 bool           test_status_addr = true; // pass/fail status of current address
 PBoardRegDef	regAddr;

	// Get cpu access and disable auto-inc address 
		SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0001 );

	for (address = 0x0000; address <= MAX_ADS_ADD; address++) {
		SETREG ( dpc, slot, DPC_ADS_ADDR, address );
		for (ads_reg = DPC_ADS_DATA_0; ads_reg <= DPC_ADS_DATA_1; ads_reg++) {
			mem_read = GETREG (dpc, slot, ads_reg);
            if (mem_read != mem_expect)
            {
                test_status_addr = false;
                test_status = CCV_FAILED;
                if (number_errors++ < MAX_FAILS_TO_LOG)
                {
			        regAddr = GETADDR ( dpc, slot, ads_reg );
                    sprintf (buff,"ADS Memory at Address = 0x%X Data Register Address = 0x%.4X", address, regAddr->offset);
                    tester->DLog(testid_offset, NULL, mem_read, 
                            mem_expect, mem_expect, U_HEX16, buff, slot, 0);
                }
                if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                    tester->DLogTestMessage(0, "ADS Memory Test ABORTED Early");
                    return false;
                } // if tester
            }
			SETREG ( dpc, slot, ads_reg, mem_write );
		} // for ads_reg
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0000 );

    sprintf (buff, "Number of Failures");
    tester->DLog(testid_offset, "ADS Memory Test", number_errors, 
            0, 0, U_HEX16, buff, slot, 0);

	return (test_status == CCV_PASSED);
} // test_ads_memory

