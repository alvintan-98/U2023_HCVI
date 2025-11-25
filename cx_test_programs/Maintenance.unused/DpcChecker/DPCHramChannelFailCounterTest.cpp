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
// | Software Module Name  :	DPCHramChannelFailCounterTest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_format_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		Brett Werner
// |
// | Description:	This module verifies the burst operation of each channels 32 bit Fail counter 
// |				Located in the History Memory FPGA
// |					
// |					
// | >>>>>>>>>>>>>	!!NOTE!!	This test will skip itself on DPC cards that have a HRAM FPGA
// |							Revision less then 2.0
// |							subtests within the HRAM FPGA register test will also skip themselves 
// |							
// |				Test Objectives:					
// |
// |				1. To verify that Failure counts can be generated on independent channels
// |				2. To Verify the All clear mechanism works
// |				4. To verify that every bit in the counters work & that carries from bit to bit work
// |				5. To verify that the counters do not roll at the end of there bits
// |				6. To verify that the operation of the counters can meet pipeline timing requirements 
// |				
// |
// |
// |
// |
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 04-APR-2002    BW		First Draft
// | 02-Jul-2002	DL.B	Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |


#include "StdAfx.h"         // DPCChecker #includes

////////////// New Defines and constants for HRAM fail counters
//	#define HRAM_FAIL_CNT_ADD   0x9      
//	#define HRAM_FAIL_DATA_LOW  0xA      
//	#define HRAM_FAIL_DATA_HIGH 0xB 
//	#define HRAM_INCREMENT_FAIL_CNT 0x04
//	#define HRAM_FAIL_CNT_GLOBAL_CLEAR  0x08
	

// Local Utilities
void DPCHramChannelFailCounterTest ( void );

unsigned long DdpReadHramFailCounter (int slot, long channel); // retruns count for that channel 32 bit result 
unsigned long DdpReadHramFailCounter (int slot, long channel)
{	unsigned long compositeRead;
	unsigned short high_read, low_read;
	SETREG (dpc, slot, DPC_HRAM_FCOUNTER_ADDR, (unsigned short)((channel & 0xFFFF))); // point to channel's fail counter 
	low_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
	high_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI);
	compositeRead = (high_read << 16) | low_read;
	return compositeRead;
}


CCV_STATE DPCHramChannelFailCounterTest (int slot, int dlogNumber)
{
 
    tester->DLogTestTitle("dpc_ck: History RAM");
    
 char			buff[128];
 char			test_name_buff[128];
 BOOL           testPassed = TRUE;

	unsigned short reg_read = GETREG (dpc, slot, DPC_HRAM_STATUS);
	unsigned short fpga_rev = (reg_read & 0xFF00) >> 8;
	
	sprintf (test_name_buff, "HRAM FPGA Revision");
	sprintf (buff, "DPCHramChannelFailCounterTest requires Rev 2 or higher");
	testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * 0, test_name_buff, fpga_rev,
				   0, 0xFF, U_INT, buff, slot, 0);
	if (fpga_rev < 2)
	{
		return CCV_PASSED; // Test requires Rev 2 or higher
	}

		const char *patPath = tester->GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);
		dd_init();

/////// Setup //////////////////

		char fcc_string[16];
		const int expectedNunmberOfFailures = 2048; 
		int gotnumberOfFailures;
		int  testBitFail,fail_counter_channel;

////////////////////////////////

/////////////////// Schedule to Fail two places at first Vector and end vector only		
	
		sprintf (test_name_buff, "HRAM Fail counters Check Fail first and Last");

		//DDP_DATA_LOW,	
		//DDP_DATA_HIGH,	

		ddp->Format (ALLPINS, DDP_NRZ);
		ddp->SetPatternPinControl(ALLPINS, DDP_DATA_HIGH);
		ddp->SetPatternPinControl(ALLPINS, DDP_DRIVER_ON);

		//ddp->C0Clock (TSET2, 1);			 
		//ddp->T0Clock (TSET1, 1);
		//ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

		ddp->BurstEnableAt("Fail_twice_begining_and_end");
		tester->WaitmSec (50);
		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	
            gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * 1, test_name_buff, gotnumberOfFailures, 
                           2, 2, U_INT, buff, slot, fail_counter_channel+1);
		}
	
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check independance of counters (per counting channel scheduled fails)
	
		sprintf (test_name_buff, "HRAM Fail counters channel independance");
		

		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{
			sprintf(fcc_string, "%i", fail_counter_channel + 1);
			ddp->ClearUserPinControl(ALLPINS);
			ddp->SetUserPinControl (fcc_string, DDP_DATA_LOW);		// Force only this pin always high
			ddp->BurstEnableAt("Fail_independance_per_channel");	// Pattern expects low on allpins	
			tester->WaitmSec (200);

			for (testBitFail = 0; testBitFail <16; testBitFail++)
			{	
                gotnumberOfFailures = DdpReadHramFailCounter(slot, testBitFail);
                sprintf (buff, "Number of Failures, Exclusive Channel set to Fail %i this Channel number %i", 
						 testBitFail, fail_counter_channel+1);
				if (testBitFail == fail_counter_channel)
				{	
                    testPassed &= tester->DLog((testBitFail == 0) ? abs(DPCCK_AUTONUM) * 2 : DPCCK_AUTONUM, 
                                   test_name_buff, gotnumberOfFailures, expectedNunmberOfFailures, 
                                   expectedNunmberOfFailures, U_INT, buff, slot, fail_counter_channel+1);
				}
				else
				{	
                    testPassed &= tester->DLog((testBitFail == 0) ? abs(DPCCK_AUTONUM) * 2 : DPCCK_AUTONUM, 
                                   test_name_buff, gotnumberOfFailures, 0, 0, U_INT, buff, slot, fail_counter_channel+1);
				}
			}					
		}
		// Clean up
		ddp->ClearUserPinControl(ALLPINS);


///////////////////////////////////////////////////////////////////////////////////////
////////////////// Check some # of fails counted (already covered in line above but...
/*		
		ddp->BurstEnableAt("Fail_independance_per_channel");
	
*/
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check MASK mode on first vector and last vector With fails scheduled in the data on all vectors
	
		ddp->SetPatternPinControl(ALLPINS, DDP_DATA_HIGH);  // Allows first vector to 
		ddp->SetPatternPinControl(ALLPINS, DDP_DRIVER_ON);  // do compares of the drivers before being driven
															// by pattern
		sprintf (test_name_buff, "HRAM Fail counters check function on masked vectors");
		ddp->BurstEnableAt("Fail_all_vectors_mask_begin_and_end");
		tester->WaitmSec (50);
		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	
            gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);
            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * 18, test_name_buff, gotnumberOfFailures, 
                           expectedNunmberOfFailures, expectedNunmberOfFailures, U_INT, buff, slot, fail_counter_channel+1);
		}
	
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check MATCH mode on first vector and last vector With fails scheduled in the data on all vectors

		sprintf (test_name_buff, "HRAM Fail counters check function on match mode vectors");
		ddp->BurstEnableAt("Fail_all_vectors_match_begin_and_end");		
		tester->WaitmSec (50);
		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	
            gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);
            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * 19, test_name_buff, gotnumberOfFailures, 
                           expectedNunmberOfFailures, expectedNunmberOfFailures, U_INT, buff, slot, fail_counter_channel+1);
		}
	
///////////////////////////////////////////////////////////////////////////////////////		

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		patPath = tester->GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPC Hram channel Fail Counter Test
