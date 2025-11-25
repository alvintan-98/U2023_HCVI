/*
* Copyright (c) 2000 StepTech Inc.
* All Rights Reserved
*/

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "ddpSyncBus.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define PIN1						"pin1"
#define SVM_LVM_PATTERN_NAME        "ddpSyncBus.do"
#define TSET1						"TSET1"
#define MCLK_FREQ					100e6

UNIX_STATIC void dd_init (void);
UNIX_STATIC void delay_func_setup (void);
UNIX_STATIC void level_func_setup (void);
void setupAwgDig(void);
void sbiSequence();
void quickTest();
void readTriggers();

void handShake();

void pviSimulate();

float awgArray[1024];
float digArrayA[1024];
float digArrayB[1024];
float stepArray[9];


DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}



/* 
                                                                  ________
		 ________________________________________   _____________|___   __|________
		|	            Digital                  | |      AWG        | |    DIG    |
		|					                     | |	             | |           |
		| Ext              A0	     A1	     T0  | |            Ext  | |      Ext  | 
		| Trig TA0  TA1  Clk Trig  Clk Trig Trig | | MKR1  Clk  Trig | | Clk  Trig |
		|________________________________________| |_________________| |___________|
           |    |    |    |    |    |    |   |        |     |     |       |     |
           ^    ^    ^    v    v    v    v   v        v     ^     ^       ^     ^
           |    |    |    |    |    |    |   |        |     |     |       |     |
           |    |    |    |    |    |    |   |        |     |     |       |     |
           |    |    |    |    |    |    |   |        |     |     |       |     |
           |    |    |    |    |    |    |   |        |     |     |       |     |
SyncBus 1 -|----|----|----|----|----X----X---|--------|-----|-----|-------X-----X----- 
           |    |    |    |    |             |        |     |     |       
SyncBus 2 -|----X----|----|----|-------------|--------X-----|-----|------------------- 
           |         |    |    |             |              |     |       
SyncBus 3 -|---------|----X----X-------------|--------------X-----X------------------- 
           |         |                       |                             
SyncBus 4 -|---------X---------X-------------|--------------------------------X------- 
           |                   |             |                                |
SyncBus 5 -X--------------X----|-------------|--------------------------------|------- 
                          |    |             |                                |
SyncBus 6 ----------------|----|-------------X---------X---------------X------|------- 
                          |    |                       |               |      | 
						  |	   | 			    	   |			   |	  |		
                          ^    ^                       v			   v      ^
		              ____|____|____             ______|_______     ___|______|_____
				     |              |           |	           |   |	            |
				     | CPU Triggers |           |              |   |  SBA Triggers  |
				     |              |           |              |   |      via       |
		             |	   SBA      |           |	  OVI      |   |  SBI Sequence  |
		             |______________|           |______________|   |________________|
     

*/





extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	
	int		driver_status,i;
	char			buff[128];
	USHORT status;
	BOOL running;
	int rcode; 
	double v,vArray[20];
	
	//**********************************************************************
	// assign pin card cage slots to pin card unit numbers and then map pins
	//**********************************************************************
	driver_status = ddp->MapPinCard(1, 12);
	if (driver_status) {
		TraceMessage ("DPC MapPinCard FAILED", MESSAGE_TYPE_FATAL);
//		return ;
	}
	//*****************************************************
	//*****************  map pins *************************
	//*****************************************************
	for (i = 0; i < 16;i++){
		driver_status = ddp->MapDUTPin (i+1, 12, i+1);
		if(driver_status) {
			TraceMessage ("DPC MapDUTPin FAILED", MESSAGE_TYPE_FATAL);
//			return ;
		}
	}
	WaitmSec( 10 );
//	ddp->Init(DDP_ALL_BOARDS);
	//ddp->BoardInit(10);
	ddp->MasterClock(DDP_INTERNAL_CLOCK,MCLK_FREQ);
	//*** Load pattern  ****************************
	GetFilePath(SVM_LVM_PATTERN_NAME, buff);
    ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
    ddp->PatternCurrent( buff);
	dd_init();	//initialize, set Formats, Delays and Levels
	
	ddp->ClearRelays(); 
	ddp->ClearUserPinControl(PIN1);
	ddp->SetPatternPinControl(PIN1,DDP_DRIVER_ON);
	ddp->PinRelay (PIN1,  DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (PIN1,  DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
	
	ddp->A0Clock(4);
	ddp->A1Clock(4);
	ddp->SyncAllClocks();
	

	// Disable sba driving SyncBus
//	tester->SyncBusMasterDisable(SYNCBUS_LINE_6);
//	tester->SyncBusMasterDisable(SYNCBUS_LINE_3);
//	tester->SyncBusMasterDisable(SYNCBUS_LINE_2);
//	tester->SyncBusMasterDisable(SYNCBUS_LINE_1);
	
	//Enable DDP to drive SyncBus (Outputs/Triggers)
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_3,DDP_A0_TRIG,NULL,NULL);
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_1,DDP_A1_TRIG,NULL,NULL);
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_6,DDP_T0_TRIG,NULL,NULL);
	
	// Connect flags to SyncBus (Inputs/Conditions)
	ddp->SetA0Flag(SYNCBUS_LINE_2);
	ddp->SetA1Flag(SYNCBUS_LINE_4);
	
	// Define SyncBus line for DDP Ext Trigger (Input)
	ddp->SetExtTrigger(SYNCBUS_LINE_5);

pviSimulate();
return;
//	readTriggers();
	handShake();
	quickTest();
	sbiSequence();
	
	
	// SetUp AWG & Digitizer
	
	setupAwgDig();
	


	awg->SetMarker(16,1,1023,1,AWG_MARKER_1);
	awg->SyncBusMasterEnable(16,1,SYNCBUS_LINE_2,AWG_SYNCBUS_TRIGGER_MARKER_1);
/***************************************************	
/*  This is the pattern

syncBus:nop			1        T=TSET1 C={A0SYNC,A1SYNC}
		rep 35		0        T=TSET1 
		rcode 1		0        T=TSET1 C={A0TRIG}
		rep  10		1        T=TSET1 
		nop			1        T=TSET1 C={A1TRIG}
		nop			1        T=TSET1 C={T0TRIG}
		cwait TA0	1        T=TSET1 
		rcode 2		1        T=TSET1 
		cwait TA1	1        T=TSET1 
		rcode 3		1        T=TSET1 
		halt		1	     T=TSET1 

****************************************************
*/

int LOOPCOUNT = 1 ;
// Start pattern without external trigger

	for ( i = 0 ; i < LOOPCOUNT; i++)
	{
		// Start AWG & Digitizer - trigger on SyncBus
		awg->Start(16,AWG_DUAL_CHAN,0,1024,AWG_TRIGGER_SYNC_3);
		dig->Start(6,DIG_DUAL_CHAN,0,1024,DIG_TRIGGER_SYNC_1);
		
		// Start Pattern - NO External trigger
		ddp->BurstEnableAt("syncBus",false);   
		
		running = ddp->BurstInProgress(&status);  
		
		tester->DLog(AUTONUM,"Pattern Start",running,1,1,U_INT,"Running Bit");
		tester->DLog(AUTONUM,"Pattern Status",status,0x21,0x21,U_HEX16);

		// Generate SBA SyncBus Trigger 
		//tester->TriggerSyncBus(SYNCBUS_LINE_5);
		
	//	running = ddp->BurstInProgress(&status);
		
		rcode = ddp->BurstReadCode();//  Read Code Should be 2
		tester->DLog(AUTONUM,"Pattern Read Code",rcode,2,2,U_INT,"Pattern Waiting");
		
		// Generate SBA SyncBus Trigger 
		tester->TriggerSyncBus(SYNCBUS_LINE_4);
		
		running = ddp->BurstInProgress(&status);
		tester->DLog(AUTONUM,"Pattern Stop",running,1,1,U_INT,"Running Bit");
		tester->DLog(AUTONUM,"Pattern Status",status,0x24,0x24,U_HEX16);
	
		rcode = ddp->BurstReadCode(); //  Read Code Should be 3
		tester->DLog(AUTONUM,"Pattern Read Code",rcode,3,3,U_INT,"Pattern Done");
	
		status = dig->ReadArray(6,DIG_DUAL_CHAN,0,1024,digArrayA,digArrayB);
		
		awg->Stop(16,AWG_DUAL_CHAN);
		ddp->ForceIdle();
	}
	LOOPCOUNT = 1 ;
	for ( i = 0 ; i < LOOPCOUNT; i++)
	{
		// Start AWG & Digitizer - trigger on SyncBus
		awg->Start(16,AWG_DUAL_CHAN,0,1024,AWG_TRIGGER_SYNC_3,1);
		dig->Start(6,DIG_DUAL_CHAN,0,1024,DIG_TRIGGER_SYNC_1);
		
		// Start Pattern - External trigger
		ddp->BurstEnableAt("syncBus",true);
		
		running = ddp->BurstInProgress(&status);
		tester->DLog(AUTONUM,"Pattern Start - No Trigger",running,0,0,U_INT,"Running Bit");
		tester->DLog(AUTONUM,"Pattern Status",status,0x24,0x24,U_HEX16);

		// Generate SBA SyncBus Trigger 
		tester->TriggerSyncBus(SYNCBUS_LINE_5);
		
		running = ddp->BurstInProgress(&status);
		tester->DLog(AUTONUM,"Pattern Started",running,1,1,U_INT,"Running Bit");
		tester->DLog(AUTONUM,"Pattern Status",status,0x21,0x21,U_HEX16);

		rcode = ddp->BurstReadCode();//  Read Code Should be 2
		tester->DLog(AUTONUM,"Pattern Read Code",rcode,2,2,U_INT,"Pattern Waiting");
	
		// Generate SBA SyncBus Trigger 
		tester->TriggerSyncBus(SYNCBUS_LINE_4);
		tester->DLog(AUTONUM,"Pattern Stoped",running,0,0,U_INT,"Running Bit");
		tester->DLog(AUTONUM,"Pattern Status",status,0x24,0x24,U_HEX16);
	
		running = ddp->BurstInProgress(&status);
		
		rcode = ddp->BurstReadCode(); //  Read Code Should be 3
		tester->DLog(AUTONUM,"Pattern Read Code",rcode,3,3,U_INT,"Pattern Done");
		
		status = dig->ReadArray(6,DIG_DUAL_CHAN,0,1024,digArrayA,digArrayB);
		
		awg->Stop(16,AWG_DUAL_CHAN);
		ddp->ForceIdle();
	}
	ovi->GateOn(20,1);
	ovi->GateOn(20,2);
	ovi->SetCurrent(20,1,0.0,14.0,-14.0);
	ovi->SetCurrent(20,2,0.0,14.0,-14.0);
	ovi->Connect(20,1,VI_LOCAL);
	ovi->Connect(20,2,VI_LOCAL);
	v = ovi->MeasureVoltage(20,1);
	v = ovi->MeasureVoltage(20,2);
	
	ddp->A0Clock(1000);  // 10uS
	
	for ( i = 0 ; i < 100; i++)
	{
		// OVI SyncBus Stuff
		awg->Start(16,AWG_DUAL_CHAN,2000,9,AWG_TRIGGER_SYNC_3);
	//	ovi->MeasureSetup(20,1,VI_MODE_VOLTAGE,VI_ASYNC_TRIGGER,1,0.0,SYNCBUS_LINE_6);
		ovi->MeasureSetup(20,2,VI_MODE_VOLTAGE,VI_SYNC,9,0.0,SYNCBUS_LINE_6);
		
		// Start Pattern 
		ddp->BurstEnableAt("oviSyncBus",false);
		
	
	//	ovi->ReadMeasuredVoltage(20,1,&v,1);
		ovi->ReadMeasured(20,vArray,20);
			
		awg->Stop(16,AWG_DUAL_CHAN);
		ddp->ForceIdle();
	}

	ovi->Disconnect(20,1);
	ovi->Disconnect(20,2);


	// Disable SyncBus on DDP & AWG
	ddp->SetA0Flag(SYNCBUS_LINE_DISABLED);
	ddp->SetA1Flag(SYNCBUS_LINE_DISABLED);
	awg->SyncBusMasterDisable(16,1,SYNCBUS_LINE_2);
	// Enable SyncBus on SBA
//	tester->SyncBusMasterEnable(SYNCBUS_LINE_6);
//	tester->SyncBusMasterEnable(SYNCBUS_LINE_3);
//	tester->SyncBusMasterEnable(SYNCBUS_LINE_2);
//	tester->SyncBusMasterEnable(SYNCBUS_LINE_1);



}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}



UNIX_STATIC void dd_init (void)
{
	
	// Set up the levels, delays and formats
	delay_func_setup(); 				// set the clocks and delays
	level_func_setup(); 				// set the drive, compare, load levels
	ddp->Format (PIN1, DDP_NRZ); 	// set non-return to zero format
	
	// Disable keepalive
	ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable(PIN1); 	// Disable keep alive
	ddp->KeepAlive (PIN1, DDP_P);	// Set keepalive/idle data to previous
	
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	
	ddp->ClearUserPinControl (PIN1);
} 


UNIX_STATIC void delay_func_setup (void)
{
	
	
	// Set up the clocks 
	ddp->C0Clock (TSET1, 10);			  // Set C0 = 10 mclk periods
	ddp->T0Clock (TSET1, 1);			  // Set T0 = 10 mclk periods
	ddp->ClockSelect (PIN1, DDP_T0);   // Set allpins at T0 rate
	
	// Set up Drive period with TSET 1
	// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
	ddp->Delays (PIN1, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*11);
	// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
	ddp->Delays (PIN1, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7);
	// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
	ddp->Delays (PIN1, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3);


} 

UNIX_STATIC void level_func_setup (void)
{
	// Set drive and compare reference voltages
	ddp->SetRef (PIN1,  DDP_VIL, 0.0);	// driver low level
	ddp->SetRef (PIN1,  DDP_VIH, 4.0);	// driver high level
	ddp->SetRef (PIN1, DDP_VOL, 1.5);	// comparator low level
	ddp->SetRef (PIN1, DDP_VOH, 3.0);	// comparator high level
	
	// Set sink, source, and commutate reference levels
	ddp->SetRef (PIN1, DDP_IOL, 4e-3);	// 4mA sink current
	ddp->SetRef (PIN1, DDP_IOH, 4e-3);	// 4mA source current
	ddp->SetRef (PIN1, DDP_VC,  2.0);	// 2.0 commutate voltage
	
	// Set slew reference levels
	ddp->SetRef (PIN1, DDP_VS,4);		// 
} 





void setupAwgDig(void) 
{   
	double clock;
	float offsetValue,fsValue;
	float PI=4*atan(1.0);
	int   M,i;
	float w;
	int	PNTS;
	
	//	USHORT digDataA[1024],digDataB[1024];
	float phase=0.0;
	clock = 25e6;
	
	PNTS=1024;
	
	M=1;
	
	
	for(i=0;i<PNTS;i++)
	{
		w=2*PI*i*M/PNTS;
		awgArray[i]=sin(w-phase*(PI/180)); //phase shift
	}

	for(i=0;i<PNTS/2;i++)
	{
		
		awgArray[i]=-1; //phase shift
	}
	for(i=PNTS/2;i<PNTS;i++)
	{
	
		awgArray[i]=1; //phase shift
	}
	for(i=0;i<9;i++)
	{
		stepArray[i]= -1.0+(i*0.25); //phase shift
	}
	awg->BoardInit(16);	
	awg->Connect(16,AWG_DUAL_CHAN,AWG_SINGLE_ENDED_POS,AWG_FILTER_2MHZ);
	
	awg->Connect(16,1,AWG_SINGLE_ENDED_POS,AWG_FILTER_2MHZ);
	awg->Connect(16,2,AWG_SINGLE_ENDED_POS,AWG_FILTER_2MHZ);
	
	awg->Connect(16,1,AWG_AUX_J1,AWG_FILTER_2MHZ);
	
	
	awg->SelectClock(16,1,AWG_CLOCK_SYNC_3);
	awg->SelectClock(16,2,AWG_CLOCK_SYNC_3);

	awg->LoadWaveform(16,1,0,PNTS,awgArray);
	awg->LoadWaveform(16,2,0,PNTS,awgArray);

	awg->LoadWaveform(16,1,2000,9,stepArray);
	awg->LoadWaveform(16,2,2000,9,stepArray);
	
	


	awg->SetClock(16,1,AWG_CLOCK_A,clock);
	
	fsValue = 2.0;
	offsetValue = 0.0;
	
	awg->SetFS(16,2,AWG_RANGE_2V,fsValue,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);
	awg->SetOffset(16,2,AWG_RANGE_2V,offsetValue,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);
	awg->SetFS(16,1,AWG_RANGE_2V,fsValue,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);
	awg->SetOffset(16,1,AWG_RANGE_2V,offsetValue,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);
	
	awg->SetFS(16,AWG_DUAL_CHAN,AWG_RANGE_2V,fsValue,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);

//	awg->SetClock(16,1,AWG_CLOCK_A,100e3);
//	awg->SelectClock(16,AWG_DUAL_CHAN,AWG_CLOCK_A);
//	awg->Start(16,AWG_DUAL_CHAN,1000,9);
	
	awg->Stop(16,AWG_DUAL_CHAN);
	
	
	dig->MeasureSetup(6,DIG_CHAN2,DIG_TIME,0,clock);
	dig->MeasureSetup(6,DIG_CHAN1,DIG_TIME,0,clock);
	
	dig->SetClock(6,2,DSP_CLOCK_B,clock);
	dig->SetClock(6,1,DSP_CLOCK_A,clock);
	dig->SelectClock(6,1,AWG_CLOCK_SYNC_1);
	dig->SelectClock(6,2,AWG_CLOCK_SYNC_1);
	
	
	dig->Connect(6,DIG_DUAL_CHAN,DIG_SINGLE_ENDED_POS,DIG_NO_FILTER,DIG_RANGE_4V);
	tester->WaitmSec(50);
	
	
	
	
	
	
}




void sbiSequence()
{
int OVI_SLOT = 2;
	USHORT status;
	BOOL running;

	
	sba->SyncBusTriggerSelect(SYNCBUS_LINE_4,SBA_TRIGGER_1);
	sba->SyncBusMasterEnable(SYNCBUS_LINE_4,SBA_SS_TRIGGER);

	sba->SyncBusSlaveEnable(SYNCBUS_LINE_6);

	sba->SeqTriggerDriveSelect(SBA_TRIGGER_1,SYNCBUS_LINE_6);
	sba->ResetSeqTrigger(SBA_TRIGGER_1);

	
	ovi->Connect(OVI_SLOT,1,OVI_LOCAL);
	ovi->SetVoltage(OVI_SLOT,1,1.9,1*1e-3,-1*1e-3);
	ovi->GateOn(OVI_SLOT);

	ddp->SetA1Flag(SYNCBUS_LINE_4);
	
	ovi->StartSequenceRecording("SBI SEQUENCE");

		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);



		ovi->SetVoltage(OVI_SLOT,1,2.0,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);


		ovi->SetVoltage(OVI_SLOT,1,2.1,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);

		ovi->SetVoltage(OVI_SLOT,1,2.2,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);

		ovi->SetVoltage(OVI_SLOT,1,2.3,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);

		ovi->SetVoltage(OVI_SLOT,1,2.4,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);


		
		ovi->SetVoltage(OVI_SLOT,1,2.5,1*1e-3,-1*1e-3);
		ovi->SequenceWait(100e-3);
		ovi->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->WaitForExternalTrigger(SEQ_TRIGGER_1,1.0);
		sba->ResetSeqTrigger(SBA_TRIGGER_1);
		
	ovi->EndSequenceRecording();

	ovi->StartSequence("SBI SEQUENCE");

	ddp->BurstEnableAt("sbiSequence");   
	running = ddp->BurstInProgress(&status);  
	
	ovi->WaitForSequencer();

	ddp->SetA1Flag(SYNCBUS_LINE_DISABLED);
	
}



void quickTest()
{
/***************************************************	
/*  This is the pattern

quickTest:
		rep 10		0        T=TSET1 
		rep 1		1        T=TSET1 
		rep 35		0        T=TSET1 
		rcode 1		1        T=TSET1 
		cwait TA1	0        T=TSET1 
		rep 100		1        T=TSET1 
		rcode 2		0        T=TSET1 
		cwait TA1	1        T=TSET1 
		rep 35		0        T=TSET1 
		rcode 3		1        T=TSET1 
		halt		0   	 T=TSET1 

****************************************************
*/
	USHORT status;
	UINT seqStatus;
	BOOL running;
	int rcode; 

	sba->SyncBusTriggerSelect  (SYNCBUS_LINE_2, SBA_TRIGGER_1); 
	sba->SyncBusTriggerSelect  (SYNCBUS_LINE_4, SBA_TRIGGER_1); 
	sba->SyncBusMasterEnable  (SYNCBUS_LINE_2 , SBA_SS_CPU);
	sba->SyncBusMasterEnable  (SYNCBUS_LINE_4 , SBA_SS_CPU);

tester->WaituSec(0);
	ddp->ForceIdle();
	ddp->BurstEnableAt("quickTest"); 

//	ddp->BurstEnableAt("syncBus"); 

//	running = ddp->BurstInProgress(&status);  
	
//	rcode = ddp->BurstReadCode(); //  Read Code Should be 1

	tester->TriggerSyncBus(SYNCBUS_LINE_2);  // A0 FLAG

//	running = ddp->BurstInProgress(&status);  
	
//	rcode = ddp->BurstReadCode(); //  Read Code Should be 2
tester->WaituSec(0);
	tester->TriggerSyncBus(SYNCBUS_LINE_4);  // A1 FLAG

	running = ddp->BurstInProgress(&status);  
	
	rcode = ddp->BurstReadCode(); //  Read Code Should be 3





	sba->SyncBusTriggerSelect  (SYNCBUS_LINE_2, SBA_TRIGGER_1); 
	sba->SyncBusTriggerSelect  (SYNCBUS_LINE_4, SBA_TRIGGER_2); 
	sba->SyncBusMasterEnable  (SYNCBUS_LINE_2 , SBA_SS_TRIGGER);
	sba->SyncBusMasterEnable  (SYNCBUS_LINE_4 , SBA_SS_TRIGGER);

	ovi->Connect(3,1,OVI_LOCAL);
	ovi->SetVoltage(3,1,0,1e-3,-1e-3);
	ovi->GateOn(3);

	tester->StartSequenceRecording("QUICK TEST");
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		ovi->SetVoltage(3,1,1.0,1e-3,-1e-3);
		tester->SequenceWait(100e-6);

		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_2);
		ovi->SetVoltage(3,1,2.0,1e-3,-1e-3);
		tester->SequenceWait(10e-6);
	tester->EndSequenceRecording();
	
	tester->StartSequenceRecording("SEQ 1");
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		
	tester->EndSequenceRecording();

	tester->StartSequenceRecording("SEQ 2");
	
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_2);
	
	tester->EndSequenceRecording();


	tester->StartSequenceRecording("SEQ WAIT TEST");
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,10.0);
		ovi->SetVoltage(3,1,1.0,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,10.0);
		ovi->SetVoltage(3,1,2.0,1e-3,-1e-3);
		tester->SequenceWait(10e-6);
	tester->EndSequenceRecording();




	ddp->ForceIdle();
	ddp->BurstEnableAt("quickTest");
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
	
	tester->StartSequence("SEQ 1");
	tester->WaitForSequencer();
	
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
//tester->WaituSec(0);

	tester->StartSequence("SEQ 2");
	tester->WaitForSequencer();

	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();


	ddp->ForceIdle();
	ovi->SetVoltage(3,1,0,1e-3,-1e-3);

	ddp->BurstEnableAt("quickTest");
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
	
	tester->StartSequence("QUICK TEST");
	seqStatus = tester->WaitForSequencer();
	
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
//tester->WaituSec(0);


	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();
	


	sba->SeqTriggerDriveSelect(SBA_TRIGGER_1,SYNCBUS_LINE_6);
	sba->ResetSeqTrigger(SBA_TRIGGER_1);

	sba->SyncBusSlaveEnable(SYNCBUS_LINE_6);
	ddp->ForceIdle();
	ovi->SetVoltage(3,1,0,1e-3,-1e-3);

	tester->StartSequence("SEQ WAIT TEST");
	ddp->BurstEnableAt("quickTest");
	seqStatus = tester->WaitForSequencer();
	
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
//tester->WaituSec(0);


	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();
}




void handShake()
{


	USHORT status;
	UINT seqStatus;
	BOOL running;
	int rcode; 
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

	ovi->Connect(3,1,OVI_LOCAL);
	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);
	ovi->GateOn(3);

	sba->ResetSeqTrigger(SBA_TRIGGER_1);
	BOOL isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);

	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_1);
	
/***************************************************	
/*  This is the pattern

handShake:
		rep 35		0        T=TSET1 
		rcode 1		1        T=TSET1 
		cwait TA0	0        T=TSET1 
		rep 35		1        T=TSET1 C={A1TRIG}
		rcode 2		0        T=TSET1  
		cwait TA0	1        T=TSET1 
		rep 35		0        T=TSET1 C={A1TRIG}
		rcode 3		1        T=TSET1  
		cwait TA0	0        T=TSET1 
		rep 35		1        T=TSET1 
		rcode 4		0        T=TSET1 
		halt		1   	 T=TSET1 

****************************************************
*/
	tester->StartSequenceRecording("HANDSHAKE");
		ovi->SetVoltage(3,1,0.5,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		ovi->SetVoltage(3,1,1.0,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
				
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  
		ovi->SetVoltage(3,1,1.5,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.100);   // C={A1TRIG}
		ovi->SetVoltage(3,1,2.0,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		
		sba->ResetSeqTrigger(SBA_TRIGGER_1);
		ovi->SetVoltage(3,1,2.5,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.100);   // C={A1TRIG}
		sba->ResetSeqTrigger(SBA_TRIGGER_1);
		ovi->SetVoltage(3,1,3.0,1e-3,-1e-3);
		tester->SequenceWait(100e-6);
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  
	tester->EndSequenceRecording();


	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);

	ddp->ForceIdle();
	ddp->BurstEnableAt("handshake");
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();
	
	tester->StartSequence("HANDSHAKE");
	seqStatus = tester->WaitForSequencer();
	
	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);

	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();


}

void readTriggers()
{


	USHORT status;
	UINT seqStatus;
	BOOL running;
	int rcode; 
	//Enable DDP to drive SyncBus (Outputs/Triggers)
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_1,DDP_A1_TRIG,NULL,NULL);
	ddp->SyncBusMasterEnable(SYNCBUS_LINE_3,DDP_A0_TRIG,NULL,NULL);
	// Connect Digital flags to SyncBus (Inputs/Conditions)
	sba->SyncBusSlaveEnable(SYNCBUS_LINE_1);	
	sba->SyncBusSlaveEnable(SYNCBUS_LINE_3);	
	sba->SeqTriggerDriveSelect(SBA_TRIGGER_1,SYNCBUS_LINE_1);
	sba->SeqTriggerDriveSelect(SBA_TRIGGER_2,SYNCBUS_LINE_3);

	
/***************************************************	
/*  This is the pattern

triggers:
		rep 35		0        T=TSET1 
		rep 35		1        T=TSET1  C={A0TRIG}
		rep 35		0        T=TSET1  
		rep 35		1        T=TSET1  C={A1TRIG}
		halt		1   	 T=TSET1 

****************************************************
*/
	ULONG trig ;
	BOOL isTrig; 

	trig = sba->ReadSequenceExternalTrigger();

	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_3);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_2);
	
	sba->ResetSeqTrigger(SBA_TRIGGER_1);
	sba->ResetSeqTrigger(SBA_TRIGGER_2);
	sba->ResetSeqTrigger(SBA_TRIGGER_3);
	sba->ResetSeqTrigger(SBA_TRIGGER_4);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);

	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_1);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_2);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_3);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_4);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_5);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_6);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_7);
	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_8);
	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	
	ddp->ForceIdle();
	ddp->BurstEnableAt("triggers");
	

	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();


	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_3);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_2);
	

}






void pviSimulate()
{


	USHORT status;
	UINT seqStatus;
	BOOL running;
	int rcode; 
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

	ovi->Connect(3,1,OVI_LOCAL);
	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);
	ovi->GateOn(3);

//	sba->ResetSeqTrigger(SBA_TRIGGER_1);
	BOOL isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);

//	sba->ResetSyncBusTriggerDetect(SYNCBUS_LINE_1);
//	sba->ResetSeqTrigger(SBA_TRIGGER_1);

/***************************************************	
/*  This is the pattern

pvi:
		rep 10		1        T=TSET1 
		rcode 1		0        T=TSET1 
		cwait TA0	0        T=TSET1 
		rep 10		1        T=TSET1  
		rcode 2		0        T=TSET1  C={A1TRIG}
		cwait TA0	0        T=TSET1 
		rep 10		1        T=TSET1  
		rcode 3		0        T=TSET1  C={A1TRIG}
		cwait TA0	0        T=TSET1 
		rep 10		1        T=TSET1 
		rcode 4		0        T=TSET1 
		halt		0   	 T=TSET1 


****************************************************
*/
	tester->StartSequenceRecording("HANDSHAKE");

	
		ovi->SetVoltage(3,1,1.0,1e-3,-1e-3);
		tester->SequenceWait(175e-6);

		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  
	
		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.100);   // C={A1TRIG}
		sba->ResetSeqTrigger(SBA_TRIGGER_1);

		ovi->SetVoltage(3,1,2.0,1e-3,-1e-3);
		tester->SequenceWait(175e-6);
		
		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  

		tester->WaitForExternalTrigger(SEQ_TRIGGER_1,0.100);   // C={A1TRIG}
		sba->ResetSeqTrigger(SBA_TRIGGER_1);

		ovi->SetVoltage(3,1,3.0,1e-3,-1e-3);
		tester->SequenceWait(175e-6);

		tester->SetSequenceExternalTrigger(SEQ_TRIGGER_1);    // cwait TA0
		tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);  

	tester->EndSequenceRecording();


	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);

	ddp->ForceIdle();
	ddp->BurstEnableAt("pvi");
//	running = ddp->BurstInProgress(&status);  
//	rcode = ddp->BurstReadCode();

	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);

	tester->StartSequence("HANDSHAKE");
	seqStatus = tester->WaitForSequencer();
	
	ovi->SetVoltage(3,1,0.0,1e-3,-1e-3);

	running = ddp->BurstInProgress(&status);  
	rcode = ddp->BurstReadCode();
	isTrig = tester->IsSyncBusTriggered(SYNCBUS_LINE_1);
	isTrig = sba->IsSeqTriggered(SBA_TRIGGER_1);


}extern "C" TESTAPP_API void hhh() 
{   //Test Program Start 
    // Start writing your test program here.
}

