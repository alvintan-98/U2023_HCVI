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
#include "DPCLinear.h"
#include "gpib32.h" // copied from nt 
#include "main.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
char buff[128];
int slot;
int	g_HP53131_address = 27;
int g_Gpib_handle=-1;


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}



////////////////////////////////////////////////


extern "C" TESTAPP_API void RunTest() 
{  
	testparams *tp;
	tp = new testparams;
	
	bool Cal = true;
	
	BOOL			test_aborted = false;
	char			buff[128];

	int				i,
					j,
					dpcCount,
					g_maxChannel,
					DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
	DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];

	StiFlashHeader	dutHeader;
	StiFlashHeader	eeprom;
	StiDpcBoard		dpcBoard;

	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	
	ddp->Reset(DDP_DSQ_BOARD);
	tester->DLogMode(DLOG_MODE_IMMEDIATE);
	// Get pin card slots, map pin cards, and map channels
		if (dpc_count == 0) {
			sprintf (buff, "NO DPC Detected in the system, ABORTING");
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
			return;
		} // if dpc_count
		for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++)
			pDPC[i] = dpc_cards[i];

		dpcCount = 0;
		for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
			if (dpc->IsDpc(i)) {
				if (ddp->MapPinCard(dpcCount + 1, i ) != 0)
					return;
				DPCSlotNum[dpcCount] = i;
				dpcBoard = (StiDpcBoard&) *dpc->GetBoard(DPCSlotNum[dpcCount]);
				if (&dpcBoard) {
					CCV_STATE  STATUS;
					STATUS = dpcBoard.GetCalibrated();
				//	if (dpcBoard.GetCalibrated() != PASSED)
					//	intStatus = tester->PromptBox("Most Recent DPC Cal Failed, CONTINUE-YES, ABORT-NO",PB_YESNO);
				//	if (intStatus == PBR_YES)
					//	dpcBoard.SetCalibrated(PASSED);
				//	else
					//	return;
				} // if &dpcBoard
				pDPC[dpcCount] = dpc_cards[dpcCount];
				dpcCount++;
			} // if dpc->IsDpc(i)
		} // for i

			// Map channels to pin cards
				g_maxChannel = 16*dpc_count;
				for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
					pDPC[i] = (dpc_cards[i]);
					for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
						// Mapped (Virtual) Pin, Slot Number, Physical Pin
						if (ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j ) != 0) {
							sprintf (buff, "MapDUTPin Return Error");
							TraceMessage (buff, MESSAGE_TYPE_FATAL);
							return;
						} // if ddp->MapDUTPin
					} // for j
				} // for i

	ddp->Reset();
	g_Gpib_handle = gpibHandle (g_HP53131_address); // Wavecrest
	main_perform_testing();

}	// Start writing your test program above.


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TakeDriverVernierReadings (testparams *tPl)
{
	const int c_pause_for_reply = 10;
	const int total_readings = 4000; // 40000
	
	int channel, unitDelay;
	int vTset = 0;  
	char gBuf[1024];
	char outBuf[256];
	double oldVal= -1.0;
	char sVernier[128];
	char recBuf[total_readings *  SIZEOFFLOAT + 100]; 

	channel = tPl->channel;
	ddp->MasterClock(DDP_INTERNAL_CLOCK, tPl->mclock_freq);
	ddp->ClockSelect (ALLPINS, DDP_T0);	

	ddp->T0Clock (TSET1, tPl->t0_divider[vTset]);
	ddp->C0Clock (TSET1, tPl->c0_divider[vTset]);

	ddp->Delays(ALLPINS, TSET1, DDP_DRIVE, tPl->DrvStart, tPl->DrvEnd, tPl->ACCal);// Drive Data
	ddp->Delays(ALLPINS, TSET1, DDP_HIZ, tPl->DrvEnabStart, tPl->DrvEnabEnd, tPl->ACCal);// Drive enable
	ddp->Delays(ALLPINS, TSET1, DDP_COMPARE, tPl->CmpStart, tPl->CmpEnd, tPl->ACCal);// Compare
	ddp->SetRef(ALLPINS, DDP_VIH, tPl->vih, tPl->DCCal);    
	ddp->SetRef(ALLPINS, DDP_VIL, tPl->vil, tPl->DCCal);
	ddp->SetRef(ALLPINS, DDP_VOH, tPl->voh, tPl->DCCal); 
	ddp->SetRef(ALLPINS, DDP_VOL, tPl->vol, tPl->DCCal); 
	ddp->SetRef(ALLPINS, DDP_IOH, tPl->ioh, tPl->DCCal);             
	ddp->SetRef(ALLPINS, DDP_IOL, tPl->iol, tPl->DCCal);             
	ddp->SetRef(ALLPINS, DDP_VC,  tPl->vc,	tPl->DCCal);             
	ddp->Format(ALLPINS, tPl->format);

	ddp->SetUserPinControl (ALLPINS, DDP_LOAD_OFF);
	ddp->SetPatternPinControl(ALLPINS,  DDP_DRIVER_OFF);

	AllUnmeasuredSilent (tPl);

	ddp->PinRelayState (ALLPINS, DDP_IDLE);	
	ddp->OnePinRelay (ALLPINS, 16, DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 16, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE); 

	tester->WaitmSec(7);

	sprintf(outBuf,  ":ACQ:COUN%i",total_readings ); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
	sprintf(outBuf,  ":ACQ:COUN?" ); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 

	sprintf(outBuf,  tPl->waveCrestMeasureType); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);   	
	sprintf(outBuf,  ":ACQ:FUNC?" );	 gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 

	ddp->BurstEnableAt(tPl->BurstAt); // Find the pulse
	sprintf(outBuf,  ":ACQ:LEV");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	tester->WaitmSec(1000);
	ddp->ForceIdle();

	sprintf(outBuf,  ":CHANSTAR:LEV?");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 
	sprintf (gBuf, "WaveCrest Determined Start Trigger V-Level %sV", recBuf);
	TraceMessage (gBuf, MESSAGE_TYPE_INFO);

	sprintf(outBuf,  ":CHANSTOP:LEV?");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 
	sprintf (gBuf, "WaveCrest Determined Stop Trigger V-Level %sV", recBuf);
	TraceMessage (gBuf, MESSAGE_TYPE_INFO);

	sprintf(outBuf,  ":SYST:HEADOFF" );	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  

	for (unitDelay=0; unitDelay < MAX_VERNIER ;unitDelay++)
	{		switch (tPl->VernierSelected)
			{	case	DRV_START_RISING_VER:
							SetVerniersDirect	(tPl->slot, vTset, channel, unitDelay,0,0,0,0,0,0,0); 
							sprintf (sVernier, "start rising");
							break;
				case	DRV_START_FALLING_VER:
							SetVerniersDirect	(tPl->slot, vTset, channel,0,unitDelay,0,0,0,0,0,0); 
							sprintf (sVernier, "start falling");
							break;
				case	DRV_END_RISING_VER:
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,unitDelay,0,0,0,0,0); 
							sprintf (sVernier, "end rising");
							break;
				case	DRV_END_FALLING_VER:
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,0,unitDelay,0,0,0,0); 
							sprintf (sVernier, "end falling");
							break;
				case	DRV_ENABLE_VER:
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,0,0,unitDelay,0,0,0); 
							sprintf (sVernier, "enable");
							break;
				case	DRV_DISABLE_VER:
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,0,0,0,unitDelay,0,0); 
							sprintf (sVernier, "disable");
							break;
				case	DRV_END_CMP_VER:
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,0,0,0,0,unitDelay,0); 	
							sprintf (sVernier, "end cmp");
							break;
				case	DRV_START_CMP_VER: 
							SetVerniersDirect 	(tPl->slot, vTset, channel,0,0,0,0,0,0,0,unitDelay); 	
							sprintf (sVernier, "start cmp");
							break;
			} // Vernier Selected 


		sprintf(outBuf,  ":RUN" );	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
		ddp->BurstEnableAt(tPl->BurstAt); 
		tester->WaitmSec(300); 
		ddp->ForceIdle();

		char wc_min[30];
		char wc_max[30];
		char wc_sdev[30];
		char wc_aver[30];
		char wc_jitt[30];
		float td;

		tester->WaitmSec(c_pause_for_reply); 
		sprintf(outBuf,  ":MEAS:MIN?" );	
		gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
		gpibR (g_Gpib_handle, wc_min, 42);	tester->WaitmSec(c_pause_for_reply); 

		sprintf(outBuf,  ":MEAS:MAX?" );	
		gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
		gpibR (g_Gpib_handle, wc_max, 42);	tester->WaitmSec(c_pause_for_reply); 

		sprintf(outBuf,  ":MEAS:SDEV?" );				
		gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
		gpibR (g_Gpib_handle, wc_sdev, 42);	tester->WaitmSec(c_pause_for_reply); 

		sprintf(outBuf,  ":MEAS:AVER?" );	
		gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
		gpibR (g_Gpib_handle, wc_aver, 42);	tester->WaitmSec(c_pause_for_reply); 

		sprintf(outBuf,  ":MEAS:JITT?" );	
		gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
		gpibR (g_Gpib_handle, wc_jitt, 42);	tester->WaitmSec(c_pause_for_reply); 
		 
		sscanf (wc_min, "%f", &td);
		tPl->svns[unitDelay][channel][tPl->VernierSelected].absoluteMinOfNReadings = td;
		
		sscanf (wc_max, "%f", &td);
		tPl->svns[unitDelay][channel][tPl->VernierSelected].absoluteMaxOfNReadings = td;
		
		sscanf (wc_sdev, "%f", &td);
		tPl->svns[unitDelay][channel][tPl->VernierSelected].stanDardDeviationOfNreadings = td;

		sscanf (wc_aver, "%f", &td);
		tPl->svns[unitDelay][channel][tPl->VernierSelected].meanOfNReadings = td;
		
		sscanf (wc_jitt, "%f", &td);
		tPl->svns[unitDelay][channel][tPl->VernierSelected].jitterOfreadings = td;

	} // Vt
	ddp->PinRelayState (ALLPINS, DDP_IDLE);
	ddp->ClearUserPinControl(ALLPINS);	  	
//	delete fv1;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Stats(float data[], int samples, statsForNsamples *statResults)
{
	// returns max, min, mean, and standard deviation of the sample set
	float variance=0;
	
	statResults->absoluteMinOfNReadings = 100;
	statResults->absoluteMaxOfNReadings = 0;
	statResults->meanOfNReadings = 0;
	statResults->stanDardDeviationOfNreadings = 0;

	for (int i=0; i< samples; i++)
	{
		statResults->absoluteMinOfNReadings = (data[i] < statResults->absoluteMinOfNReadings) ? data[i] : statResults->absoluteMinOfNReadings;
		statResults->absoluteMaxOfNReadings = (data[i] > statResults->absoluteMaxOfNReadings) ? data[i] : statResults->absoluteMaxOfNReadings;
		statResults->meanOfNReadings += data[i];
	}
	statResults->meanOfNReadings /= samples;
	
	for (i=0; i< samples; i++)
			variance += ( pow (data[i] - statResults->meanOfNReadings, 2) );
			
	statResults->stanDardDeviationOfNreadings = sqrt ( (double) (variance/ (samples - 1)) );
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void CalcBestFitLine (double dataInSet[][2], double bestFitLine[][2], double diffLine[][2] , unsigned int numpoints, 
					  double * bout, double * mout)
{ // arrays are [x][y]
// Calculates best fit line using least squares
// outputs to the supplied arrays:
// The best fit line as a function of the supplied line (corrleated to X's supplied)
// The relative difference between the calculated best fit line and the supplied line (correlated to X's supplied)

double SumXy=0, SumXSqr=0, SumX=0, SumY=0, m=0, b=0;
int i;

	for ( i= 0; i< numpoints; i++ )
	{	SumX += dataInSet[i][0];
		SumY += dataInSet[i][1];
		SumXy += ( dataInSet[i][0] * dataInSet[i][1] );
		SumXSqr += ( dataInSet[i][0] * dataInSet[i][0] );
	}

	m = ( (numpoints * SumXy) - (SumX * SumY) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	b = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	
	for ( i= 0; i< numpoints; i++)
	{	bestFitLine[i][0] = dataInSet[i][0];		  // x of best fit = x of dataset	
		bestFitLine[i][1] = m * dataInSet[i][0] + b; // y = mx+ b
		diffLine[i][0] = dataInSet[i][0];
		diffLine[i][1] = dataInSet[i][1] - bestFitLine[i][1]; // measured - theoretical
	}

	*mout = m;
	*bout = b;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SetVerniersDirect 	(UINT slot,int Tset, int Chan, 
						int drvStartRisingVer, int drvStartFallingVer, int drvEndRisingVer, int drvEndFallingVer, 
						int drvEnableVer, int drvDisableVer, int drvEndCmpver, int drvstartCmpVer)
{
	
	SETPINREG(dpc,slot,Chan,DPC_TIMING_SET_MEM_ADDR,Tset); 
	
	SETPINREG(dpc,slot,Chan, DPC_DRV_START_RISING_VER_DELAY, drvStartRisingVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_START_FALLING_VER_DELAY,drvStartFallingVer); 

	SETPINREG(dpc,slot,Chan, DPC_DRV_END_RISING_VER_DELAY, drvEndRisingVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_END_FALLING_VER_DELAY, drvEndFallingVer); 
	
	SETPINREG(dpc,slot,Chan, DPC_DRV_ENABLE_VER_DELAY, drvEnableVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_DISABLE_VER_DELAY, drvDisableVer); 

	SETPINREG(dpc,slot,Chan, DPC_CMP_START_VER_DELAY, drvEndCmpver); 
	SETPINREG(dpc,slot,Chan, DPC_CMP_START_VER_DELAY, drvstartCmpVer); 		
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void dd_init (void)
{
	ddp->ForceIdle();
	// Disable keepalive
	ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
	ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous

	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl (ALLPINS);
} // dd_init


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

int gpibHandle (int address)
{
	return ibdev (0, address, NO_SAD, T3s, 1, 0);
}


void gpibW (int Handle, char * command)
{
	int length;
	length = strlen(command);
	ibwrt(Handle, command,length);
}

void gpibR (int Handle, char * reply, int CharsToRead)
{
	//static char buffer[2048];
	ibrd(Handle, reply, CharsToRead);
	if (ibcnt > 0) 
			reply[ibcnt-1]= NULL;
		else 
			reply[0]=NULL;

}

extern "C" TESTAPP_API void PerfromLinearityOnOneChannel() 
{   //Test Program Start 
    // Start writing your test program here.
}

void DumpEdgeVernierReadings (testparams *tPl)
{
	// Leaves a file per channel that describes:
	// 1. Raw data taken per vernier type vs Tap setting
	// 2. Calculated best fit line raw data
	// 3. Calculated best fit - mean (Diff)
	// 4. measured (calculated by wavecrest) Standard deviation (Jitter) of each sample point
	// 5. slope for each best fit line calculated shown as summary at bottom

	// Things to check during datalogging but NIY 
	// 1. Standard deviation on any population less then some value (Jitter)
	// 2. Diff from ideal based upon bestline fit, that is diff linearity less then some acceptaed value
	// 3. calculated Slope of best fit line vs accepted slope (The one utilized in the driver API
	
	int i,j;
	char timeStr[64];
	FILE *vernierData=NULL;
	double slope, intercept;
	char charbuf[2048];
	time_t ltime; 
	double dataInSet[MAX_VERNIER][2], bestFitLine[MAX_VERNIER][2], diffLine[MAX_VERNIER][2];
	double 	temperature = ddp->ReadTemperature(tPl->slot);

	time( &ltime );
	sprintf (timeStr, "%d", ltime);
	sprintf (charbuf, "C:\\ DPC_SN%s_CHAN_%d_%s.txt", tPl->serialNumString, tPl->channel, timeStr); 
	vernierData = fopen (charbuf, "a+");
	
	// Extract bestfitline, diffline and place into structure
	for (j=0; j< LASTITEM_VERNIER; j++)
	{	for (i=0; i <MAX_VERNIER; i++)
		{	dataInSet[i][0] = i; dataInSet[i][1] = tPl->svns[i][tPl->channel][j].meanOfNReadings;}
		
		CalcBestFitLine ( dataInSet,  bestFitLine, diffLine, MAX_VERNIER, &intercept, &slope);
		
		for (i=0; i <MAX_VERNIER; i++)
		{	tPl->svns[i][tPl->channel][j].bestfitline = bestFitLine[i][1]; 
			tPl->svns[i][tPl->channel][j].diff=  diffLine[i][1];
		}	
		tPl->vernierSlopeSummary[tPl->channel][j] = slope;
	}
	
	fprintf (vernierData, "DPC SN:%s\n", tPl->serialNumString);
	fprintf (vernierData, "Channel:%i\n", tPl->channel);

	fprintf (vernierData, "Tap\tStartRise\t\t\t\tStartFall\t\t\t\tEndRise\t\t\t\tEndFall\t\t\t\tEnable\t\t\t\tDisable\n");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd");
	fprintf (vernierData, "\tmean\tbfl\tdiff\tsd\n");

	for (i=0; i <MAX_VERNIER; i++)
	{	fprintf (vernierData, "%i", i);
		for (j=0; j< LASTITEM_VERNIER-2; j++)
		{	fprintf (vernierData, "\t%e\t%e\t%e\t%e",
					tPl->svns[i][tPl->channel][j].meanOfNReadings,
					tPl->svns[i][tPl->channel][j].bestfitline,
					tPl->svns[i][tPl->channel][j].diff,
					tPl->svns[i][tPl->channel][j].jitterOfreadings
					);
		}
		fprintf (vernierData, "\n");
	}	

	fprintf (vernierData, "BFL Slope per vernier:\t");
	double meanV=0;
	for (j=0; j< LASTITEM_VERNIER-2; j++)
	{	fprintf (vernierData, "%e\t\t\t\t", tPl->vernierSlopeSummary[tPl->channel][j]);
		meanV += tPl->vernierSlopeSummary[tPl->channel][j];
	}
	meanV /= (LASTITEM_VERNIER-2);
	fprintf (vernierData, "\nMean Vernier Slope within This Channel %e Seconds\n" ,  meanV);
	fprintf (vernierData, dateAndTimeString());
	fprintf(vernierData, "Temperature %e C ", temperature);
	fclose (vernierData);
}


void TakeTemperatureRelatedData (testparams *tPl)
{
	const int c_pause_for_reply = 10;
	const int total_readings = 4000; // 40000
	int channel, unitDelay;
	int vTset = 0;  
	char gBuf[1024];
	char outBuf[256];
	double oldVal= -1.0;
	char	charbuf[1024];
	char recBuf[total_readings *  SIZEOFFLOAT + 100]; 

//	float *fv1; 
//	fv1 = new float [total_readings];

	channel = tPl->channel;
	ddp->MasterClock(DDP_INTERNAL_CLOCK, tPl->mclock_freq);
	ddp->ClockSelect (ALLPINS, DDP_T0);	

	ddp->T0Clock (TSET1, tPl->t0_divider[vTset]);
	ddp->C0Clock (TSET1, tPl->c0_divider[vTset]);

	ddp->Delays(ALLPINS, TSET1, DDP_DRIVE, tPl->DrvStart, tPl->DrvEnd, tPl->ACCal);// Drive Data
	ddp->Delays(ALLPINS, TSET1, DDP_HIZ, tPl->DrvEnabStart, tPl->DrvEnabEnd, tPl->ACCal);// Drive enable
	ddp->Delays(ALLPINS, TSET1, DDP_COMPARE, tPl->CmpStart, tPl->CmpEnd, tPl->ACCal);// Compare
	ddp->SetRef(ALLPINS, DDP_VIH, tPl->vih, tPl->DCCal);    
	ddp->SetRef(ALLPINS, DDP_VIL, tPl->vil, tPl->DCCal);
	ddp->SetRef(ALLPINS, DDP_VOH, tPl->voh, tPl->DCCal); 
	ddp->SetRef(ALLPINS, DDP_VOL, tPl->vol, tPl->DCCal); 
	ddp->SetRef(ALLPINS, DDP_IOH, tPl->ioh, tPl->DCCal);             
	ddp->SetRef(ALLPINS, DDP_IOL, tPl->iol, tPl->DCCal);             
	ddp->SetRef(ALLPINS, DDP_VC,  tPl->vc,	tPl->DCCal);             
	ddp->Format(ALLPINS, tPl->format);

	ddp->SetUserPinControl (ALLPINS, DDP_LOAD_OFF);
	ddp->SetPatternPinControl(ALLPINS,  DDP_DRIVER_OFF);

	AllUnmeasuredSilent (tPl);

	ddp->PinRelayState (ALLPINS, DDP_IDLE);	
	ddp->OnePinRelay (ALLPINS, 16, DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 16, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE); 

	tester->WaitmSec(7);


	


	
	
/*
	sprintf(outBuf,  ":ACQ:COUN%i",total_readings ); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
	sprintf(outBuf,  ":ACQ:COUN?" ); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 

	sprintf(outBuf,  tPl->waveCrestMeasureType); gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);   	
	sprintf(outBuf,  ":ACQ:FUNC?" );	 gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 

	ddp->BurstEnableAt(tPl->BurstAt); // Find the pulse
	sprintf(outBuf,  ":ACQ:LEV");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	tester->WaitmSec(1000);
	ddp->ForceIdle();

	sprintf(outBuf,  ":CHANSTAR:LEV?");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 
	sprintf (gBuf, "WaveCrest Determined Start Trigger V-Level %sV", recBuf);
	TraceMessage (gBuf, MESSAGE_TYPE_INFO);

	sprintf(outBuf,  ":CHANSTOP:LEV?");	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
	gpibR (g_Gpib_handle, recBuf, 42);	tester->WaitmSec(c_pause_for_reply); 
	sprintf (gBuf, "WaveCrest Determined Stop Trigger V-Level %sV", recBuf);
	TraceMessage (gBuf, MESSAGE_TYPE_INFO);

	sprintf(outBuf,  ":SYST:HEADOFF" );	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  
*/

///////////////// Divide out the top from this stuff so it can be taken


	double dataInSet[MAX_VERNIER][2], bestFitLine[MAX_VERNIER][2], diffLine[MAX_VERNIER][2];
	int minutes;
	double readings[4]; 
	double meanOfNReadings[MAX_VERNIER];
	int i;
	double 	temperature;
	float meanReading;
	double intercept, slope;
	char wc_aver[30];
	char filesernum[128];

	
	unitDelay= 20;
	SetVerniersDirect	(tPl->slot, vTset, channel, unitDelay,0,0,0,0,0,0,0); 

	ddp->BurstEnableAt(tPl->BurstAt); 
	tester->WaitmSec(300); 
	ddp->ForceIdle();	
	
	
	
	
	
	
	
	
	FILE *vernierData=NULL;
	time_t ltime; 
	time( &ltime );

	sprintf (filesernum, "%d", ltime);
	sprintf (charbuf, "C:\\ SlopVsTempDataDPC_SN%s_CHAN_%d_%s.txt", tPl->serialNumString, tPl->channel, filesernum); 
	vernierData = fopen (charbuf, "a+");
	fprintf(vernierData, "Minutes\tTemperatureC\tDLL Volt\tlsbCalc\t\n");

	for (minutes=0; minutes < 30; minutes ++)
	{	tester->Wait(60); //Wait 1 minute
		for (unitDelay=0; unitDelay < MAX_VERNIER ;unitDelay++)
		{	SetVerniersDirect	(tPl->slot, vTset, channel, unitDelay,0,0,0,0,0,0,0); 
			sprintf(outBuf,  ":RUN" );	gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply); 
			ddp->BurstEnableAt(tPl->BurstAt); 
			tester->WaitmSec(300); 
			ddp->ForceIdle();

			sprintf(outBuf,  ":MEAS:AVER?" );	
			gpibW (g_Gpib_handle, outBuf); tester->WaitmSec(c_pause_for_reply);  

			gpibR (g_Gpib_handle, wc_aver, 42);	tester->WaitmSec(c_pause_for_reply); 
			sscanf (wc_aver, "%f", &meanReading); 
			
			sprintf (gBuf, "Tap: %i  Meas:%e", unitDelay, meanReading);
			TraceMessage (gBuf, MESSAGE_TYPE_INFO);
			
			meanOfNReadings[unitDelay] = meanReading;
		}
	
		for (i=0; i <MAX_VERNIER; i++)
		{	dataInSet[i][0] = i; dataInSet[i][1] = meanOfNReadings[i];}
		
		ReadDLLVoltages (tPl->slot, readings);
		CalcBestFitLine ( dataInSet,  bestFitLine, diffLine, MAX_VERNIER, &intercept, &slope);
		temperature = ddp->ReadTemperature(tPl->slot);
		fprintf(vernierData, "%s\t%e\t%e\t%e\n", dateAndTimeString(), temperature, readings[0], slope);
		minutes++;
	fflush (vernierData);
	}
	fclose (vernierData);
}



void ReadDLLVoltages (int slot, double * readings)
{
	// pass in readings double [4]
	int			mux_chan;
	unsigned short pmucontrolword; 
					

	double reading [1];
	for (mux_chan=0; mux_chan <=3; mux_chan++)
	{	pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
		pmucontrolword = pmucontrolword | ((mux_chan+1) << 6);	// Set them to what we want
		SETREG (dpc, slot, DPC_PMU_CONTROL, pmucontrolword);
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
		WaitmSec(10);											// Wait for PMU to settle
		ddp->PMUMeasure("1", reading );
		*readings++ = reading[0];
	} // for mux_chan
}


void DumpBoardSummary (testparams *tPl)
{

	int channel,j;
	char timeStr[64];
	FILE *vernierData=NULL;
	char charbuf[2048];
	time_t ltime; 

	time( &ltime );
	sprintf (timeStr, "%d", ltime);
	sprintf (charbuf, "C:\\ BOARD_SUMMARY_DPC_SN%s_%s.txt", tPl->serialNumString, timeStr); 
	vernierData = fopen (charbuf, "a+");

	fprintf (vernierData, "Board Vernier Tap Slope Summary for DPC SN:%s\n", tPl->serialNumString);
	fprintf (vernierData, "Channel\tStartRise\tStartFall\tEndRise\tEndFall\tEnable\tDisable\n");
	
	for (channel = 0; channel < MAX_CHANNEL; channel++)
	{	fprintf (vernierData, "%i\t", channel);
		for (j=0; j< LASTITEM_VERNIER; j++)			// edge order displayed is as above
		{	
			fprintf (vernierData, "%e\t" , tPl->vernierSlopeSummary[channel][j]);		
		}
		fprintf (vernierData, "All units in seconds\n"); 
	}
	fprintf (vernierData, dateAndTimeString());
	fclose (vernierData);
}


void AllUnmeasuredSilent (testparams *tPl)
{	// Turns off all unmeasured channels
	int i;
	char strg[16];
	for (i=0; i< 15; i++)
	{	if (tPl->channel != i)
		{	sprintf(strg, "%i",i+1);
			ddp->SetUserPinControl(strg, DDP_DRIVER_OFF);
		}
	}	
}


char * dateAndTimeString(void)
{
	static char charDateAndTime[128];
    time_t ltime;
    time( &ltime );
	struct tm *today;
        tm t;
	today = localtime_t( &ltime, &t );
	strftime( charDateAndTime, 128, "%c", today );

    //sprintf( charDateAndTime, "%s", ctime( &ltime ) );
	return charDateAndTime;
}
