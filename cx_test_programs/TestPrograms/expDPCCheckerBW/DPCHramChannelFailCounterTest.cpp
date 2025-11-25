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
// |				1. To verify that Failure counts can be generated on independant channels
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
// | 04-APR-02     BW  First Draft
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
	SETREG (dpc, slot, DPC_HRAM_FCOUNTER_ADDR, channel); // point to channel's fail counter 
	low_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_LO); 
	high_read =	GETREG (dpc, slot, DPC_HRAM_FCOUNTER_HI);
	compositeRead = (high_read << 16) | low_read;
	return compositeRead;
}


int DPCHramChannelFailCounterTest (int slot, int dlogNumber)
{
 
 BOOL			testFailed	 	= false,
				int_test_failed = false,
				StopOnErrorFlag = false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 
	sprintf (buff,"DPC Hram Fail Counter per channel Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_HRAM_FAIL_COUNT_PER_CHAN_TEST)) {
		sprintf (buff,"...DPC Hram Fail Counter per channel Test SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

/////////////////////////////////////////// Place self abort here \\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\
	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Hram channel Fail Counter per channel Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

		unsigned short reg_read;	
		reg_read = GETREG (dpc, slot, DPC_HRAM_STATUS);
		reg_read  = (reg_read & 0xFF00) >> 8;
		
		if (reg_read < 2)
		{	// self abort 
			sprintf (buff,"DPC Hram channel Fail Counter Test ABORTING do to FPGA rev < 2.0 Functionality does not exsist");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			return TEST_SKIPPED;		
		}
	
		sprintf(buff, GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);
		dd_init();
		sprintf (buff,"  DPC Hram channel Fail Counter Test...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

/////// Setup //////////////////

		char fcc_string[16];
		UINT p=0;
		const unsigned short expectedNunmberOfFailures = 2048; 
		unsigned short gotnumberOfFailures, failedChannelsAFR[8];
		int achannelFailed, testBitFail,fail_counter_channel;

//		ddp->SetRef(ALLPINS, DDP_VIH, 4.0, false);
//		ddp->SetRef(ALLPINS, DDP_VIL, 1.0, false);
//		ddp->SetRef(ALLPINS, DDP_VOH, 3.0, false);
//		ddp->SetRef(ALLPINS, DDP_VOL, 2.0, false);
//		ddp->SetRef(ALLPINS, DDP_IOH, 0.0, false);
//		ddp->SetRef(ALLPINS, DDP_IOL, 0.0, false);
//		ddp->SetRef(ALLPINS, DDP_VC, 2.5, false);

////////////////////////////////

/////////////////// Schedule to Fail two places at first Vector and end vector only		
	
		sprintf (buff,"HRAM Fail counters Check Fail first and Last...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            	

		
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
		{	gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);
			if (gotnumberOfFailures != 2)
			{	sprintf (buff,"expected 2 failures for every channel & entire pattern, got %i failures for channel %i",
				gotnumberOfFailures, fail_counter_channel);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);            
				testFailed = true;
			}
		}
		sprintf (buff,"...HRAM Fail counters Check Fail first and Last");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
	
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check independance of counters (per counting channel scheduled fails)
	
		sprintf (buff,"HRAM Fail counters channel independance...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
		

		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	sprintf(fcc_string, "%i", fail_counter_channel + 1);
			ddp->ClearUserPinControl(ALLPINS);
			ddp->SetUserPinControl (fcc_string, DDP_DATA_LOW);		// Force only this pin always high
			ddp->BurstEnableAt("Fail_independance_per_channel");	// Pattern expects low on allpins	
			tester->WaitmSec (200);

			for (testBitFail = 0; testBitFail <16; testBitFail++)
			{	gotnumberOfFailures = DdpReadHramFailCounter(slot, testBitFail);
				if (testBitFail == fail_counter_channel)
				{	if (gotnumberOfFailures != expectedNunmberOfFailures) // This channel should have fails
					{	sprintf (buff,"Exclusive Channel set to Fail %i this Channel number %i got fails %i expected %i fails",
						fail_counter_channel,  testBitFail,	gotnumberOfFailures, expectedNunmberOfFailures);
						ShowTraceMessage (buff, MESSAGE_TYPE_ERROR); testFailed = true;
					}
				}
				else
				{	if (gotnumberOfFailures != 0) // This channel should have fails
					{	sprintf (buff,"Exclusive Channel set to Fail %i this Channel number %i got fails %i expected %i fails",
						fail_counter_channel,  testBitFail,	gotnumberOfFailures, 0);
						ShowTraceMessage (buff, MESSAGE_TYPE_ERROR); testFailed = true;
					}
				}
			}					
		}
		sprintf (buff,"...HRAM Fail counters channel independance");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
		// Clean up
		ddp->ClearUserPinControl(ALLPINS);


///////////////////////////////////////////////////////////////////////////////////////
////////////////// Check some # of fails counted (already covered in line above but...
/*		
		sprintf (buff,"HRAM Fail counters check number of fails...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
		
		
		ddp->BurstEnableAt("Fail_independance_per_channel");
	
		sprintf (buff,"...HRAM Fail counters check number of fails");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
*/
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check MASK mode on first vector and last vector With fails scheduled in the data on all vectors
	
		ddp->SetPatternPinControl(ALLPINS, DDP_DATA_HIGH);  // Allows first vector to 
		ddp->SetPatternPinControl(ALLPINS, DDP_DRIVER_ON);  // do compares of the drivers before being driven
															// by pattern
		sprintf (buff,"HRAM Fail counters check function on masked vectors...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
		ddp->BurstEnableAt("Fail_all_vectors_mask_begin_and_end");
		tester->WaitmSec (50);
		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);
			if (gotnumberOfFailures != expectedNunmberOfFailures)
			{	sprintf (buff,"Expected %i Fails During pattern, got %i of failures for channel %i",
				expectedNunmberOfFailures, gotnumberOfFailures, fail_counter_channel);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);            
				testFailed = true;
			}
		}
		sprintf (buff,"...HRAM Fail counters check function on masked vectors");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
	
///////////////////////////////////////////////////////////////////////////////////////
/////////////////// Check MATCH mode on first vector and last vector With fails scheduled in the data on all vectors

		sprintf (buff,"HRAM Fail counters check function on match mode vectors...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
		ddp->BurstEnableAt("Fail_all_vectors_match_begin_and_end");		
		tester->WaitmSec (50);
		for (fail_counter_channel= 0 ; fail_counter_channel < 16; fail_counter_channel++)
		{	gotnumberOfFailures = DdpReadHramFailCounter(slot, fail_counter_channel);
			if (gotnumberOfFailures != expectedNunmberOfFailures)
			{	sprintf (buff,"Expected %i Fails During pattern, got %i of failures for channel %i",
				expectedNunmberOfFailures, gotnumberOfFailures, fail_counter_channel);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);            
				testFailed = true;
			}
		}
		sprintf (buff,"...HRAM Fail counters check function on match mode vectors");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);            
	
///////////////////////////////////////////////////////////////////////////////////////		

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		sprintf(buff, GetFilePath(HRAM_FAIL_COUNTER_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Hram channel Fail Counter Test per channel in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Hram channel Fail Counter Test per channel  in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Hram channel Fail Counter Test per channel ");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !testFailed;
} // DPC Hram channel Fail Counter Test