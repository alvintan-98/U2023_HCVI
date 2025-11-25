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

 // Local Utility functions
	
 bool svm_mem_test (int slot);
 bool lvm_mem_test (int slot);
 bool lvm_address_test (int slot);
 bool arec_mem_test (int slot);
 bool history_mem_test (int slot);
 bool waveform_rec_mem_test (int slot);
 bool waveform_snd_mem_test (int slot);
 bool tset_mem_test (int slot);
 bool sh_mem_test (int slot);
 bool ads_mem_test (int slot);
 bool test_svm_memory (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_expect4, unsigned short mem_write0,
								 unsigned short mem_write1,  unsigned short mem_write2,
								 unsigned short mem_write3,  unsigned short mem_write4);
 bool test_lvm_memory (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_write0,  unsigned short mem_write1,
								 unsigned short mem_write2,  unsigned short mem_write3);
 bool test_lvm_address (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								  unsigned short mem_expect2, unsigned short mem_expect3,
								  unsigned short mem_write0,  unsigned short mem_write1,
								  unsigned short mem_write2,  unsigned short mem_write3);
 bool test_hist_memory	(int slot, unsigned short mem_expect, unsigned short mem_write);
 bool test_rec_memory	(int slot, unsigned short mem_expect, unsigned short mem_write);
 bool test_snd_memory	(int slot, unsigned short mem_expect, unsigned short mem_write);
 bool test_tset_memory	(int slot, unsigned short mem_expect, unsigned short mem_write);
 bool test_sh_memory	(int slot, unsigned short mem_expect, unsigned short mem_write);
 bool test_ads_memory	(int slot,	unsigned short mem_expect, unsigned short mem_write);
 void Show_LVM_Failed	(int slot, PBoardRegDef regAddr, unsigned long address, unsigned short expect_data0, unsigned short read_data0 );

int DPCMemorytest (int slot, int dlogNumber)
{
 bool		test_failed = false;
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];

	sprintf (buff,"DPC Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_MEMORY_TEST)) {
		sprintf (buff,"...DPC Memory Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	if (!svm_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // svm_mem_test
	if (!lvm_address_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // lvm_address_test
	if (tester->GetModeVarBool (SKIP_EXTENSIVE_LVM_MEMORY_TEST)) {
		sprintf (buff,"  ...DPC Extensive LVM Memory Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
	} // if tester->GetModeVarBool
	else {
		if (!lvm_mem_test(slot)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // lvm_mem_test
	} // tester->GetModeVarBool
	if (!arec_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // arec_mem_test
	if (!history_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // history_mem_test
	if (!waveform_rec_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // waveform_rec_mem_test
	if (!waveform_snd_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // waveform_snd_mem_test
	if (!tset_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // tset_mem_test
	if (!sh_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // sh_mem_test

/*	if (!ads_mem_test(slot)) {
		test_failed = true;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return TEST_FAILED;
	} // ads_mem_test
*/

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
	return !test_failed;
} // DPCMemorytest

// Svm memory test
bool svm_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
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


	sprintf (buff,"  DPC Svm Memory Test ...");
	ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
 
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
		if (!test_svm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) {
			test_failed = true;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_svm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) {
			test_failed = true;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_svm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, mem_expect4, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3,	mem_write4)) { 
			test_failed = true;
			if (tester->GetModeVarBool(STOP_ON_ERROR))
				return TEST_FAILED;
		} // test_svm_memory read A's
		
	// Clean up
		SETREG (dpc, slot, DPC_SBI_LCR, 0x0000);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Svm Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC Svm Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Svm Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // svm_mem_test

bool test_svm_memory (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								unsigned short mem_expect2, unsigned short mem_expect3,
								unsigned short mem_expect4, unsigned short mem_write0,
								unsigned short mem_write1,	unsigned short mem_write2,
								unsigned short mem_write3,	unsigned short mem_write4)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address,
				mem_read0,
				mem_read1,
				mem_read2,
				mem_read3,
				mem_read4;
 PBoardRegDef	regAddr;
 int			number_errors = 0;

	for (address = 0x0000; address <= MAX_SVM_ADD; address++) {
		// Get cpu read access to svm memory
			SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_SVM_ACCESS );

		SETREG ( dpc, slot, DPC_SVM_ADDR_LO, address );
		mem_read0 = GETREG ( dpc, slot, DPC_SVM_DATA_0 );
		mem_read1 = GETREG ( dpc, slot, DPC_SVM_DATA_1 );
		mem_read2 = GETREG ( dpc, slot, DPC_SVM_DATA_2 );
		mem_read3 = GETREG ( dpc, slot, DPC_SVM_DATA_3 );
		mem_read4 = GETREG ( dpc, slot, DPC_SVM_DATA_4 );
		if (mem_read0 != mem_expect0) {
			test_failed = true;
			// Decode the address of DPC_SVM_DATA_0
			regAddr  = GETADDR ( dpc, slot, DPC_SVM_DATA_0 );
			sprintf (buff,"    Svm Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect0, mem_read0);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		}  // if mem_read0
		if (mem_read1 != mem_expect1) {
			test_failed = true;
			// get the address of DPC_SVM_DATA_1 
			regAddr  = GETADDR ( dpc, slot, DPC_SVM_DATA_1 );
			sprintf (buff,"    Svm Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect1, mem_read1);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		}  // if mem_read1
		if (mem_read2 != mem_expect2) {
			test_failed = true;
			// get the address of DPC_SVM_DATA_2 
			regAddr  = GETADDR ( dpc, slot, DPC_SVM_DATA_2 );
			sprintf (buff,"    Svm Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect2, mem_read2);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		}  // if mem_read2
		if (mem_read3 != mem_expect3) {
			test_failed = true;
			// get the address of DPC_SVM_DATA_3 
			regAddr  = GETADDR ( dpc, slot, DPC_SVM_DATA_3 );
			sprintf (buff,"    Svm Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect3, mem_read3);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		}  // if mem_read3
		if (mem_read4 != mem_expect4) {
			test_failed = true;
			// get the address of DPC_SVM_DATA_4 
			regAddr  = GETADDR ( dpc, slot, DPC_SVM_DATA_4 );
			sprintf (buff,"    Svm Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect4, mem_read4);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
		} // if mem_read4

		// Get cpu write access to svm memory
			SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_MODE) );

		SETREG ( dpc, slot, DPC_SVM_DATA_0, mem_write0 );
		SETREG ( dpc, slot, DPC_SVM_DATA_1, mem_write1 );
		SETREG ( dpc, slot, DPC_SVM_DATA_2, mem_write2 );
		SETREG ( dpc, slot, DPC_SVM_DATA_3, mem_write3 );
		SETREG ( dpc, slot, DPC_SVM_DATA_4, mem_write4 );

		// Write and increment
			SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_SVM_ACCESS+DPC_SBI_CR_SVM_MODE+DPC_SBI_CR_SVM_WRITE_ALL+DPC_SBI_CR_SVM_INCR) );
		
		if (test_failed) {
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    Svm Memory Test ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;
			} // if tester
		} // if test_failed
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	return !test_failed;
} // test_svm_memory

// Lvm memory test
bool lvm_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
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


	sprintf (buff,"  DPC Lvm Memory Test ...");
	ShowTraceMessage (buff,MESSAGE_TYPE_INFO);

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
		if (!test_lvm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_lvm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_lvm_memory (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	// Clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Lvm Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC Lvm Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Lvm Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // lvm_mem_test

// Lvm address test
bool lvm_address_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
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


	sprintf (buff,"  DPC Lvm Address Test ...");
	ShowTraceMessage (buff,MESSAGE_TYPE_INFO);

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
		if (!test_lvm_address (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3, 
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_lvm_address (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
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
		if (!test_lvm_address (slot, mem_expect0, mem_expect1, mem_expect2, mem_expect3,  
									 mem_write0,  mem_write1,  mem_write2,  mem_write3)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	// Clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Lvm Address Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC Lvm Address Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Lvm Address Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !test_failed;
} // lvm_address_test

bool test_lvm_address (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								 unsigned short mem_expect2, unsigned short mem_expect3,
								 unsigned short mem_write0,	 unsigned short mem_write1,
								 unsigned short mem_write2,	 unsigned short mem_write3)
{
 bool			test_failed = false;
 char			buff[128];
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
 unsigned long	address;
 int			i,
				number_errors = 0;
PBoardRegDef	regAddr;

	// Read and verify.
	for (address = 8; address < (MAX_LVM_ADD + 1); (address = address << 1)) {			
		// Get cpu access in read mode to the LVM Memory
			SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_LVM_ACCESS );

		address_high	= (unsigned short) (address >> 16);
		address_low 	= (unsigned short) address;
		SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
		SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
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
				read_data0 = GETREG ( dpc, slot, DPC_LVM_DATA_0 );
				read_data1 = GETREG ( dpc, slot, DPC_LVM_DATA_1 );
				read_data2 = GETREG ( dpc, slot, DPC_LVM_DATA_2 );
				read_data3 = GETREG ( dpc, slot, DPC_LVM_DATA_3 );
				if (read_data0 != expect_data0) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_0 
						regAddr = GETADDR ( dpc, slot, DPC_LVM_DATA_0 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data0, read_data0 );
				}  // if read_data0
				if (read_data1 != expect_data1) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_1 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_1 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data1, read_data1 );
				}  // if read_data1
				if (read_data2 != expect_data2) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_2 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_2 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data2, read_data2 );
				}  // if read_data2
				if (read_data3 != expect_data3) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_3 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_3 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data3, read_data3 );
				} // if read_data3

				// Get next lvm vector data
					 SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR) );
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
			SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );
			SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
			SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
		// write 8 lvm locations	
			for (i = 0; i <= 7; i++) {
				SETREG ( dpc, slot, DPC_LVM_DATA_0, write_data0 );
				SETREG ( dpc, slot, DPC_LVM_DATA_1, write_data1 );
				SETREG ( dpc, slot, DPC_LVM_DATA_2, write_data2 );
				SETREG ( dpc, slot, DPC_LVM_DATA_3, write_data3 );
				write_data0 = ((write_data0 + 0x1111) & LVM_DATA_MASK);
				write_data1 = ((write_data1 + 0x1111) & LVM_DATA_MASK);
				write_data2 = ((write_data2 + 0x1111) & LVM_DATA_MASK);
				write_data3 = ((write_data3 + 0x1111) & LVM_DATA_MASK);
				// Write data and increment lvm address
					SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR+DPC_SBI_CR_LVM_WRITE_ALL) );
			} // for i
		
		if (test_failed) {
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    Lvm Address Test ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;
			} // if tester
		} // if test_failed
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	return !test_failed;
} // test_lvm_address



bool test_lvm_memory (int slot, unsigned short mem_expect0, unsigned short mem_expect1, 
								unsigned short mem_expect2, unsigned short mem_expect3,
								unsigned short mem_write0,	unsigned short mem_write1,
								unsigned short mem_write2,	unsigned short mem_write3)
{
 bool			test_failed = false;
 char			buff[128];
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
 unsigned long	address;
 int			i,
				number_errors = 0;
PBoardRegDef	regAddr;

	// Read and verify.
	for (address = 0x00000000; address <= MAX_LVM_ADD; address = address + 8) {
		// Get cpu access in read mode to the LVM Memory
			SETREG ( dpc, slot, DPC_SBI_LCR, DPC_SBI_CR_LVM_ACCESS );

		address_high	= (unsigned short) (address >> 16);
		address_low 	= (unsigned short) address;
		SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
		SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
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
				read_data0 = GETREG ( dpc, slot, DPC_LVM_DATA_0 );
				read_data1 = GETREG ( dpc, slot, DPC_LVM_DATA_1 );
				read_data2 = GETREG ( dpc, slot, DPC_LVM_DATA_2 );
				read_data3 = GETREG ( dpc, slot, DPC_LVM_DATA_3 );
				if (read_data0 != expect_data0) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_0 
						regAddr = GETADDR ( dpc, slot, DPC_LVM_DATA_0 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data0, read_data0 );
				}  // if read_data0
				if (read_data1 != expect_data1) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_1 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_1 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data1, read_data1 );
				}  // if read_data1
				if (read_data2 != expect_data2) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_2 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_2 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data2, read_data2 );
				}  // if read_data2
				if (read_data3 != expect_data3) {
					test_failed = true;
					// get the address of DPC_LVM_DATA_3 
						regAddr    = GETADDR ( dpc, slot, DPC_LVM_DATA_3 );
					Show_LVM_Failed ( slot, regAddr, address, expect_data3, read_data3 );
				} // if read_data3

				// Get next lvm vector data
					 SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR) );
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
			SETREG ( dpc, slot, DPC_SBI_LCR, 0x0C00 );
			SETREG ( dpc, slot, DPC_LVM_ADDR_HI, address_high);
			SETREG ( dpc, slot, DPC_LVM_ADDR_LO, address_low );
		// write 8 lvm locations	
			for (i = 0; i <= 7; i++) {
				SETREG ( dpc, slot, DPC_LVM_DATA_0, write_data0 );
				SETREG ( dpc, slot, DPC_LVM_DATA_1, write_data1 );
				SETREG ( dpc, slot, DPC_LVM_DATA_2, write_data2 );
				SETREG ( dpc, slot, DPC_LVM_DATA_3, write_data3 );
				write_data0 = ((write_data0 + 0x1111) & LVM_DATA_MASK);
				write_data1 = ((write_data1 + 0x1111) & LVM_DATA_MASK);
				write_data2 = ((write_data2 + 0x1111) & LVM_DATA_MASK);
				write_data3 = ((write_data3 + 0x1111) & LVM_DATA_MASK);
				// Write data and increment lvm address
					SETREG ( dpc, slot, DPC_SBI_LCR, (DPC_SBI_CR_LVM_MODE+DPC_SBI_CR_LVM_ACCESS+DPC_SBI_CR_LVM_INCR+DPC_SBI_CR_LVM_WRITE_ALL) );
			} // for i
		
		if (test_failed) {
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    Lvm Memory Test ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;
			} // if tester
		} // if test_failed
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_SBI_LCR, 0x0000 );

	return !test_failed;
} // test_lvm_memory

// arec memory test
bool arec_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				mem_read,
				address_low,
				address_high;
 unsigned long	address;
 int			i,
				number_errors = 0;

	sprintf (buff, "  DPC AREC Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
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
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 1 for ST Interface
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 4 for pipeline init 
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect = 0x0;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
				if (mem_read != mem_expect) {
					test_failed = true;
					sprintf (buff,"    AREC Memory at Address = 0x%X FAILED ", i);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"        Expect = 0x%.4X Read = 0x%.4X", mem_expect, mem_read);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					number_errors++;
					if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
						sprintf (buff,"    AREC Memory Test ABORTED Early");
						ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
						break;
					} // if tester
				} // if mem_read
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
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 1 for ST Interface 
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );  // 4 for pipeline init
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect	= 0xFFFF;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
				if (mem_read != mem_expect) {
					test_failed = true;
					sprintf (buff,"    AREC Memory at Address = 0x%X FAILED ", i);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"        Expect = 0x%.4X Read = 0x%.4X", mem_expect, mem_read);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					number_errors++;
					if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
						sprintf (buff,"    AREC Memory Test ABORTED Early");
						ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
						break;
					} // if tester
				} // if mem_read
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
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
			mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
		mem_expect	= 0x0000;
		// auto decrement thru the address field
			for (i = MAX_AREC_ADD; i >= 0; i--) {
				mem_read = GETMEMREG ( dpc, slot, DPC_ARAM_DATA, false );
				if (mem_read != mem_expect) {
					test_failed = true;
					sprintf (buff,"    AREC Memory at Address = 0x%X FAILED ", i);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"        Expect = 0x%.4X Read = 0x%.4X", mem_expect, mem_read);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					number_errors++;
					if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
						sprintf (buff,"    AREC Memory Test ABORTED Early");
						ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
						break;
					} // if tester
				} // if mem_read
				mem_expect = mem_expect + 1;
			} // for i

	// Clean up
		SETREG ( dpc, slot, DPC_ARAM_CONTROL, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC AREC Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC AREC Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC AREC Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // arec_mem_test

// history memory test
bool history_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				address,
				hist_reg;

	sprintf (buff,"  DPC History Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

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
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// Read 5's write A's
		mem_expect	= 0x5555;
		mem_write	= 0xAAAA;
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// Read A's 0's
		mem_expect	= 0xAAAA;
		mem_write	= 0x0000;
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// Read 0's write incrementing 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// Read incrementing A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_hist_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_hist_memory
	// clean up
		// Disable cpu access to history memory
			SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC History Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
		} // if test_failed
	else {
		sprintf (buff,"  ...DPC History Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC History Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // history_mem_test

// test_history_memory
bool test_hist_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address,
				mem_read,
				hist_reg;
 int			number_errors = 0;
 PBoardRegDef	regAddr;

	// Get cpu access and disable auto-inc address 
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, DPC_HRAM_CPU_ENABLE );

	for (address = 0x0000; address <= MAX_HIST_ADD; address++) {
		SETREG ( dpc, slot, DPC_HRAM_ADDR, address );
		for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) {
			mem_read = GETREG (dpc, slot, hist_reg);
			if (mem_read != mem_expect) {
				test_failed = true;
				// get the address of DPC_HRAM_ADDR 
					regAddr = GETADDR ( dpc, slot, hist_reg );
				sprintf (buff,"    History Memory at Address = 0x%X FAILED ", address);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect, mem_read);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    History Memory Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					// clean up
						SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0000 );
					return (!test_failed);
				} // if tester
			}  // if mem_read
			SETREG ( dpc, slot, hist_reg, mem_write );
		} // for hist_reg
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0000 );

	return (!test_failed);
} // test_hist_memory

// waveform receive memory test
bool waveform_rec_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,counter;

	sprintf (buff, "  DPC Waveform Receive Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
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
		if (!test_rec_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_rec_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_rec_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_rec_memory
	// Read A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_rec_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_rec_memory

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Waveform Receive Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Waveform Receive Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Waveform Receive Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // waveform_rec_mem_test

bool test_rec_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short mem_read,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,counter;
 int			number_errors = 0;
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
		address_low 	= (unsigned short) address;
		address_high	= (unsigned short) (address >> 16);
		SETREG ( dpc, slot, DPC_RRAM_ADDR_HI, address_high);
		SETREG ( dpc, slot, DPC_RRAM_ADDR_LO, address_low );
		// Transfer registers to counters
			SETREG ( dpc, slot, DPC_RRAM_ADDR_COUNTER_LO, 0x0000 );
		mem_read = GETREG ( dpc, slot, DPC_RRAM_DATA );
		if (mem_read != mem_expect) {
			test_failed = true;
			// get the address of DPC_RRAM_DATA 
			regAddr 	= GETADDR ( dpc, slot, DPC_RRAM_DATA );
			sprintf (buff,"    Receive Memory at Address = 0x%X FAILED", address);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			sprintf (buff,"       Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect, mem_read);
			ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    Receive Memory Test ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;
			} // if tester
		} // if mem_read
		SETREG ( dpc, slot, DPC_RRAM_DATA, mem_write );
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_RRAM_CONTROL_SELECT, 0x0000 );

	return (!test_failed);
} // test_rec_memory

// waveform send memory test
bool waveform_snd_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,counter;

	sprintf (buff, "  DPC Waveform Send Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	
	// Get cpu access to the Send Memory and disable auto-inc mode
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x4000 );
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
		if (!test_snd_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_snd_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_snd_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_snd_memory
	// Read A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_snd_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_snd_memory
	
	// clean up
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000 );
		SETREG ( dpc, slot, DPC_SRAM_TRIG, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Waveform Send Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"  ...DPC Waveform Send Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Waveform Send Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // waveform_snd_mem_test

bool test_snd_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short mem_read,
				address_low,
				address_high,
				count_low,
				count_high;
 unsigned long	address,
				counter;
 int			number_errors = 0;
 PBoardRegDef	regAddr;

	// Get cpu access to the Send Memory and disable auto-inc of address
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x4000 );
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
		if (mem_read != mem_expect) {
			test_failed = true;
			// get the address of DPC_SRAM_DATA 
				regAddr 	= GETADDR ( dpc, slot, DPC_SRAM_DATA );
			sprintf (buff,"    Send Memory at Address = 0x%X FAILED ", address);
			ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
			sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect, mem_read);
			ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
			number_errors++;
			if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
				sprintf (buff,"    Send Memory Test ABORTED Early");
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				break;
			} // if tester
		}  // if mem_read
		SETREG ( dpc, slot, DPC_SRAM_DATA, mem_write );
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_SRAM_SHIFT_CONTROL, 0x0000 );

	return (!test_failed);
} // test_snd_memory


// tset memory test
bool tset_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				tset_address,
				channel;
 int			delay_address;

	sprintf (buff, "  DPC Tset Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	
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
		if (!test_tset_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_tset_memory
	// Read 5's write A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_tset_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_tset_memory
	// Read A's 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_tset_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_tset_memory
	
	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Tset Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC Tset Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Tset Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // tset_mem_test

bool test_tset_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool					test_failed = false;
 char					buff[128];
 unsigned short 		channel,
						reg_address,
						tset_address,
						delay_address,
						mem_read;
 int					number_errors = 0;
 P_DDP_DPC_PIN_REG_DEF	regAddr;


	for (channel = 0; channel <= 15; channel++) {
		for (tset_address = 0; tset_address <= MAX_TSET_ADDRESS; tset_address++) {
			SETPINREG (dpc, slot, channel, DPC_TIMING_SET_MEM_ADDR, tset_address);
			for (delay_address = DPC_DRV_START_RISING_CNT_DELAY; delay_address <= DPC_CMP_END_VER_DELAY; delay_address++) {
				mem_read = GETPINREG (dpc, slot, channel, delay_address);
				if (mem_read != mem_expect) {
					test_failed = true;
					// get the address of delay_address 
						regAddr 	= GETPINADDR ( dpc, slot, delay_address );
						reg_address = regAddr->offset;
					sprintf (buff,"    Tset Memory at Address = 0x%X and Channel = 0x%.4X FAILED ", tset_address, channel);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", reg_address, mem_expect, mem_read);
					ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
					number_errors++;
					if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
						sprintf (buff,"    Tset Memory Test ABORTED Early");
						ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
						return (!test_failed);
					} // if tester
				}  // if mem_read
				SETPINREG (dpc, slot, channel, delay_address, mem_write);
			} // for delay_address
		} // for tset_address
	} // for channel
	return (!test_failed);
} // test_tset_memory

bool sh_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				sh_address,
				channel;

	sprintf (buff, "  DPC Sample & Hold Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	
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
		if (!test_sh_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_sh_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x0555;
		mem_write  = 0x0AAA;
		if (!test_sh_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_sh_memory
	// Read incrementing A's write 0's
		mem_expect = 0x0AAA;
		mem_write  = 0x0000;
		if (!test_sh_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_sh_memory
	
	// clean up
		SETREG ( dpc, slot, DPC_CHAN_SH_CONTROL, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC Sample & Hold Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else { 
		sprintf (buff,"  ...DPC Sample & Hold Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Sample & Hold Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return (!test_failed);
} // sh_mem_test

bool test_sh_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short channel,
				sh_address,
				mem_read,
				reg_address;
 int			number_errors = 0;
 PBoardRegDef	regAddr;

	for (channel = 0; channel <= 15; channel++) {
		for (sh_address = DPC_CHAN_VIH; sh_address <= DPC_CHAN_VC; sh_address++) {
			mem_read = GETPINREG (dpc, slot, channel, sh_address);
			if (mem_read != mem_expect) {
				test_failed = true;
				// get the address of sh_address 
					regAddr 	= GETADDR ( dpc, slot, sh_address );
					reg_address = regAddr->offset - DPC_CHAN_VIH;
				sprintf (buff,"    Sample&Hold Memory on Channel = 0x%.4X FAILED ", channel);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", reg_address, mem_expect, mem_read);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    Sample&Hold Memory Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					return (!test_failed);
				} // if tester
			}  // if mem_read
			SETPINREG (dpc, slot, channel, sh_address, mem_write);
		} // for sh_address
	} // for channel
	return (!test_failed);
} // test_sh_memory

// ads memory test
bool ads_mem_test (int slot)
{
 bool			test_failed = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short mem_write,
				mem_expect,
				address,
				ads_reg;
 
	sprintf (buff,"  DPC ADS Memory Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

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
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// Read 5's write A's
		mem_expect	= 0x5555;
		mem_write	= 0xAAAA;
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// Read A's 0's
		mem_expect	= 0xAAAA;
		mem_write	= 0x0000;
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// Read 0's write incrementing 5's
		mem_expect = 0x0000;
		mem_write  = 0x5555;
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// Read incrementing 5's write incrementing A's
		mem_expect = 0x5555;
		mem_write  = 0xAAAA;
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// Read incrementing A's write 0's
		mem_expect = 0xAAAA;
		mem_write  = 0x0000;
		if (!test_ads_memory (slot, mem_expect, mem_write)) {
			test_failed = true;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if test_ads_memory
	// clean up
		// Disable cpu access to ads memory
			SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0000 );

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"  ...DPC ADS Memory Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
		} // if test_failed
	else {
		sprintf (buff,"  ...DPC ADS Memory Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC ADS Memory Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !test_failed;
} // ads_mem_test

// test_ads_memory
bool test_ads_memory (int slot, unsigned short mem_expect, unsigned short mem_write)
{
 bool			test_failed = false;
 char			buff[128];
 unsigned short address,
				mem_read,
				ads_reg;
 int			number_errors = 0;
 PBoardRegDef	regAddr;

	// Get cpu access and disable auto-inc address 
		SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0001 );

	for (address = 0x0000; address <= MAX_ADS_ADD; address++) {
		SETREG ( dpc, slot, DPC_ADS_ADDR, address );
		for (ads_reg = DPC_ADS_DATA_0; ads_reg <= DPC_ADS_DATA_1; ads_reg++) {
			mem_read = GETREG (dpc, slot, ads_reg);
			if (mem_read != mem_expect) {
				test_failed = true;
				// get the address of DPC_ADS_ADDR 
					regAddr = GETADDR ( dpc, slot, ads_reg );
				sprintf (buff,"    ADS Memory at Address = 0x%X FAILED ", address);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, mem_expect, mem_read);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    ADS Memory Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					// clean up
						SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0000 );
					return (!test_failed);
				} // if tester
			}  // if mem_read
			SETREG ( dpc, slot, ads_reg, mem_write );
		} // for ads_reg
	} // for address

	// clean up
		SETREG ( dpc, slot, DPC_ADS_CONTROL, 0x0000 );

	return (!test_failed);
} // test_ads_memory

void Show_LVM_Failed ( int slot, PBoardRegDef regAddr, unsigned long address, unsigned short expect_data0, unsigned short read_data0 )
{
 char	 buff[128];

	sprintf (buff,"    Lvm Memory at Address = 0x%X FAILED ", address);
	ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
	sprintf (buff,"        Data Register Address = 0x%.4X  Expect = 0x%.4X Read = 0x%.4X", regAddr->offset, expect_data0, read_data0);
	ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
} // Show_LVM_Failed