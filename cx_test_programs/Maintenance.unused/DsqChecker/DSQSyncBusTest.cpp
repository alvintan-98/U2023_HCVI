/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

// Defines for SBA registers, same as in SbaIDriver.h
// kdowty - 21 July 2004
// all of these registers have changed in the SSBA.  

#define SBA_SYNCBUS_CONTROL			0x000A
#define SBA_SYNCBUS_DRIVE_SELECT    0x000B
#define SBA_SYNCBUS_CPU_TRIGGER     0x000C
#define SBA_SYNCBUS_TRIGGER_DETECT  0x000F
#define SBA_SYNCBUS_LVDS_DRIVE      0x0020

//press all lines into one word, to make sure we trigger only on one line
unsigned int SbaSlaveReads(UINT sbaSlot)
{
	unsigned int result_t = 0;
	for (int i=0; i<8; i++) 
		result_t = result_t | (sba->IsSyncBusTriggered(sbaSlot, (SYNCBUS_LINE)i) << i); 
	return result_t;
}

// set selected line to the certain type, set all other lines to something else
void SetMasterSource (int syn_bus_line, DDP_SYNCBUS_MASTER_MODE source_type, DDP_SYNCBUS_MASTER_MODE source_type_2)
{
	for (int i=0; i<8; i++) {
		if (syn_bus_line == i)
			ddp->SyncBusMasterEnable((SYNCBUS_LINE)i, source_type, NULL);
		else 
			ddp->SyncBusMasterEnable((SYNCBUS_LINE)i, source_type_2, NULL);
	}
}

void ResetAllLines(UINT sbaSlot)
{
	for (int i=0; i<8; i++) {
		sba->ResetSyncBusTriggerDetect(sbaSlot, (SYNCBUS_LINE)i);
	}
}

void SetSbaMasterSource (UINT sbaSlot)
{
	for (int i=0; i<8; i++) 
		sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)i);
}


BOOL DSQChkSyncBusTest (int slot)
{
  BOOL              testPassed = true;
  unsigned short	read_val,i;
  BOOL				verbose = FALSE;
  UINT				sbaSlot;
  UINT				SyncLine;
  int               channel = 0, offset = 0, offset1, offset2;

    sbaSlot = SbaSlotForCageSlot(slot);
	verbose = (tester->GetModeVarBool (VERBOSE_MODE)) || (tester->GetGParmBool (VERBOSE_MODE));
	ddp->Reset ();
	sba->BoardInit(sbaSlot);
	
	// SBA drives, DSQ receives
	
		// kdowty 21 July 2004.  
		// Rewrite using API instead of Bit Pushing.
		// SBA/SSBA to become Master of all lines.  (This is default for SSBA, but I am not sure on SBA
		// So I am leaving the code.

		for (SyncLine = 0; SyncLine < 8; SyncLine++) 
		{
			sba->SyncBusMasterEnable(sbaSlot,(SYNCBUS_LINE)SyncLine);
		}

//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_LVDS_DRIVE, 0x00FF);
//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_CONTROL, 0x00FF);
//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_DRIVE_SELECT, 0x0000);

	//SetSbaMasterSource();
	// Set DSQ to Receive
	/*
	for (i=0; i<8; i++) 
		ddp->SyncBusMasterDisable((SYNCBUS_LINE)i);
	*/

	// Flash DSQ Sync Buffer
	
	//kdowty.  the following line should be unnecessary.  Set up in the above code.
//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_CONTROL, 0x00FF);
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL, 0xFF00 );
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, 0x00FF );
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, 0x0000 );
	WaitmSec (2);
	// Do the walking 1's test
    ++offset;
	for (i = 0; i < 8; i++) {
	//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_CPU_TRIGGER, (0x0001 << i));
	//	sba->WriteRegister(sbaSlot, SBA_SYNCBUS_CPU_TRIGGER, 0x0000);
		sba->SyncBusCPUTrigger(sbaSlot,(SYNCBUS_LINE)i);
        WaitmSec (3);
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET );
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "SyncBUS Trigger", read_val, (0x0001 << i), (0x0001 << i), U_HEX16, NULL, slot, channel);
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, (0x0001 << i) );
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, 0x0000 );
	}
	//make reverse check

	//make sure SBA doesnt drive and set to it receive
	for (i=0; i<8; i++) 
	{
		
		sba->SyncBusSlaveEnable(sbaSlot, (SYNCBUS_LINE)i);
		if (sba->IsSsba(sbaSlot))
		{  // have to connect cage syncBus to drive system syncBus
		
			sba->SsbiSysSyncBusMasterDisable (sbaSlot, (SYNCBUS_LINE)i);	
			sba->SsbiSysSyncBusSlaveEnable (sbaSlot, (SYNCBUS_LINE)i);	
			sba->SysSyncBusMasterEnable  (sbaSlot, (SYNCBUS_LINE)i, (SYNCBUS_LINE)i); 
		}
	}

	const char *patPath = tester->GetFilePath(SEQ_PATTERN_NAME);
	ddp->PatternLoad(patPath);
	ddp->PatternCurrent(patPath);
	BOOL waitResult;
	unsigned int result_t = 0;
    offset1 = ++offset;
    offset2 = ++offset;
	for (i = 0; i < 8; i++) {
		SetMasterSource (i, DDP_T0_TRIG, DDP_A1_TRIG);
		//need this her for ssba because SetMasterSource disables both drive & receive 
		for (int mrl =0; mrl<8; mrl++) 
			sba->SyncBusSlaveEnable(sbaSlot, (SYNCBUS_LINE)mrl);


		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("T0SyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset1, "T0 DSQ Master to SBA", result_t, (0x0001 << i), (0x0001 << i), U_HEX16, NULL, slot, channel);

		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("NOSyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset2, "T0 DSQ Master to SBA no trigger", result_t, 0x0000, 0x0000, U_HEX16, NULL, slot, channel);


	}

    offset1 = ++offset;
    offset2 = ++offset;
	for (i = 0; i < 8; i++) {
		SetMasterSource (i, DDP_A0_TRIG, DDP_A1_TRIG);
		for (int mrl =0; mrl<8; mrl++) 
			sba->SyncBusSlaveEnable(sbaSlot, (SYNCBUS_LINE)mrl);
		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("A0SyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset1, "A0 DSQ Master to SBA", result_t, (0x0001 << i), (0x0001 << i), U_HEX16, NULL, slot, channel);

		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("NOSyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset2, "A0 DSQ Master to SBA no trigger", result_t, 0x0000, 0x0000, U_HEX16, NULL, slot, channel);
	}

    offset1 = ++offset;
    offset2 = ++offset;
	for (i = 0; i < 8; i++) {
		SetMasterSource (i, DDP_A1_TRIG, DDP_A0_TRIG);
		for (int mrl =0; mrl<8; mrl++) 
			sba->SyncBusSlaveEnable(sbaSlot, (SYNCBUS_LINE)mrl);

		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("A1SyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset1, "A1 DSQ Master to SBA", result_t, (0x0001 << i), (0x0001 << i), U_HEX16, NULL, slot, channel);

		ResetAllLines(sbaSlot);
		ddp->BurstWait(1e-3, &waitResult, 0);
		ddp->BurstEnableAt("NOSyncTest");
        sba->WaitWithSlotWrite(1, slot);
		result_t = SbaSlaveReads(sbaSlot);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset2, "A1 DSQ Master to SBA no trigger", result_t, 0x0000, 0x0000, U_HEX16, NULL, slot, channel);
	}


	patPath = tester->GetFilePath(SEQ_PATTERN_NAME);
	ddp->PatternUnLoad(patPath);
	sba->BoardInit(sbaSlot);  // reinitialize the S/SBA before exiting


	// Disable SYNC Bus
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL, 0x0000 );
	return testPassed;
}

