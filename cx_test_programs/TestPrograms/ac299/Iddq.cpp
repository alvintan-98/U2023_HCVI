// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "ac299.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Iddq() 
{   //Test Program Start 
    // Start writing your test program here.

	//****************************************
/*	
	STISTATUS	status;
	double			result;
	bool				running = true;
	float VccVoltage;

	VccVoltage = tester->GetParmFloat("Vcc Voltage");
//	ovi->Connect("Vcc",VI_REMOTE);
//	ovi->SetVoltage("Vcc",VccVoltage,20.0 mA,-20.0 mA);
//	ovi->GateOn("Vcc");
//    tester->WaitmSec(5);
	status = ddp->BurstEnableAt( "PI_SO_PAT" );		
	running = ddp->BurstInProgress(NULL);
//	tester->WaitmSec(2);

	ovi->SetVoltage("Vcc",VccVoltage,2 uA,-2 uA);
	tester->WaitmSec(5);
	//Sleep(5);
	result = ovi->MeasureAverageCurrent("Vcc",10);
	ovi->SetVoltage("Vcc",VccVoltage,10 mA,-10 mA);
	tester->DLog("PI_SO_PAT_Iddq",result);
    tester->WaitmSec(10);

	status = ddp->BurstEnableAt( "SI_PO_PAT" );		
	running = ddp->BurstInProgress(NULL);
//	tester->WaitmSec(2);

	ovi->SetVoltage("Vcc",VccVoltage,5 uA,-5 uA);
	tester->WaitmSec(5);
	//Sleep(5);
	result = ovi->MeasureAverageCurrent("Vcc",10);
	ovi->SetVoltage("Vcc",VccVoltage,10 mA,-10 mA);
	tester->DLog("SI_PO_PAT_Iddq",result);

  //***************************************
*/



	bool				running = true;
	float VccVoltage;
	float data[2];
	STEPREG huh;

	VccVoltage = tester->GetParmFloat("Vcc Voltage");


	//Enable DDP to drive SyncBus (Outputs/Triggers)
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_3,DDP_A0_TRIG,NULL,NULL);
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_1,DDP_A1_TRIG,NULL,NULL);
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_6,DDP_T0_TRIG,NULL,NULL);
	
	// Connect flags to SyncBus (Inputs/Conditions)
	ddp->SetA0Flag(SYNCBUS_LINE_2);
	ddp->SetA1Flag(SYNCBUS_LINE_4);
	
	// Define SyncBus line for DDP Ext Trigger (Input)
	ddp->SetExtTrigger(SYNCBUS_LINE_5);


	UINT seqStatus;
	//Enable DDP to drive SyncBus (Outputs/Triggers)
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_1,DDP_A1_TRIG,NULL,NULL);
	// Connect Digital flags to SyncBus (Inputs/Conditions)
	ddp->SetA0Flag(SYNCBUS_LINE_2);

	// Connect SBI trigger to SyncBus Line
	sba->SyncBusTriggerSelect  (SYNCBUS_LINE_2, SBA_TRIGGER_1); 
	// Drive SyncBus	
	sba->SyncBusMasterEnable  (SYNCBUS_LINE_2 , SBA_SS_TRIGGER);

	sba->SyncBusSlaveEnable(SYNCBUS_LINE_1);	
	sba->SeqTriggerDriveSelect(SBA_TRIGGER_1,SYNCBUS_LINE_1);


//	sba->ResetSeqTrigger(SBA_TRIGGER_1);
	BOOL isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);

	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_1); 
	
	
	tester->ClearSequencer();


	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

// *** begin sequence
	tester->StartSequenceRecording ("IDDQ");

		ddp->BurstEnableAt( "PI_SO_PAT" );		
		tester->SequenceWait(1e-3);

		/*
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.010);   // C={A1TRIG}
		sba->ResetSeqTrigger(SBA_TRIGGER_1);
		ovi->SetVoltage("Vcc",VccVoltage,2 uA,-2 uA);

		ovi->MeasureSetup("Vcc", VI_MODE_CURRENT, VI_INTERNAL, 1, 10.0e-6, SYNCBUS_LINE_8,TRUE);
		tester->SequenceWait(5e-6);
//		data[0] = ovi->MeasureAverageCurrent("Vcc",10);
		ovi->MeasureIntoFifo(SLOT2);

		ovi->SetVoltage("Vcc",VccVoltage,10 mA,-10 mA);
*/
/*
		ddp->BurstEnableAt( "SI_PO_PAT" );		
		tester->SequenceWait(1e-3);

		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.010);   // C={A1TRIG}
		sba->ResetSeqTrigger(SBA_TRIGGER_1);
		ovi->SetVoltage("Vcc",VccVoltage,2 uA,-2 uA);

		tester->SequenceWait(5e-6);

		ovi->SetVoltage("Vcc",VccVoltage,2 uA,-2 uA);	

		tester->SequenceWait(5e-6);
		data[1] = ovi->MeasureAverageCurrent("Vcc",10);
		ovi->SetVoltage("Vcc",VccVoltage,10 mA,-10 mA);

*/
	tester->EndSequenceRecording ();

// *** end sequence



	tester->StartSequence("IDDQ");
	seqStatus = tester->WaitForSequencer();
	
	DDWAVE
	DDDEBUG
	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);


//	ovi->ReadData("Vcc", &huh);


	tester->DisqualifyBin (2);
	tester->DLog("PI_SO_PAT_Iddq",data[0]);

	tester->DisqualifyBin (2);
	tester->DLog("SI_PO_PAT_Iddq",data[1]);



}

