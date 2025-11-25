// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "CXeThermalApplication.h"
#include <time.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

float  wave1[1024],wave2[1024];


const char *BOARD_TYPE_STRING [TH_SLOT_MAX]=
{"EMPTY","SBB","SBA","SSBA","OVI","DSP","DIG","AWG",
 "UNUSED1","DPC","DSQ","DDP","RFTRAY","TMU_RIDER","VI16",
 "FCS","HVDP","DIGHR","AWGHR","DIGHS","SBC","RF16","RF16_EVEN",
 "DSPHR","HVVI","AWGHS","PPVI","UNKNOWN"};









extern "C" TESTAPP_API void Burn() 
{   // 


//{ TestScape Parameters Auto Generated
// Thermometer Samples Per Hour
    int                  sampleRate = GetParmInt ("SampleRate");
// Total Number of Thermometer Samples
    int                  totalSamples = GetParmInt ("TotalSamples");

	int                  waitTimeInSeconds;
	int                  iSlot,
		                 iSample,
						 iPin;
	double               temperature,
		                 current;
	unsigned short		 status;
	BOOL                 ddpRetVal,
		                 notForcedIdle;
	TESTHEAD_SLOT_TYPE   thisBoard;
	char                 outStr[128],
						 outFile[128];
	FILE				 *fp;
    struct tm            *timeStruct;
	__time64_t           ltime,
		                 prevTime,
						 thisTime,
						 deltaTime,
						 percentDutyCycle;

	
// Whole Number Percent of Samples Per Hour
    percentDutyCycle = GetParmInt ("DDPDutyCycle");
//} TestScape Parameters

	waitTimeInSeconds = 3600 / sampleRate;

	percentDutyCycle = (__time64_t) tester->GetParmInt("DDPDutyCycle");

// Start writing your test function here.

	_time64( &ltime );
    timeStruct = _localtime64( &ltime );

	sprintf(outFile,"c:\\cxe_burnDDP%03dPctDC_%02d%02d%02d%02d.csv",percentDutyCycle,timeStruct->tm_mon,timeStruct->tm_mday,timeStruct->tm_hour,timeStruct->tm_min);
	fp = fopen(outFile,"w");
    // start OVIs, VI16s, AWGs and DDP cards here

	//ddp->HRAMTriggerCycle(0);
	//ddp->HRAMSetup(DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
	//ddp->PrintHRAMDump("AllPins", 0, 20);
	// loop for at most number of VI16s in system
	for (iSlot=0;iSlot<NUM_VI16;iSlot++)
	{
		if (iSlot < NUM_OVI)
			ovi->GateOn(OVI_SLOTS[iSlot]);
		if (iSlot < NUM_VI16)
			vi->GateOn(VI16_SLOTS[iSlot]);
		if (iSlot < NUM_AWG)
            awg->Start(AWG_SLOTS[iSlot],3,0,1024);
	}
	awghr->Start(AWGHR_SLOT,3,"Rubbish");  //SLM UPPERCAGE
	
	for (iSample = 0;iSample < totalSamples; iSample++)
	{
		ddp->ClearUserPinControl(ALLPINS);
		ddp->BurstEnableAt("clkpattern");
		notForcedIdle = TRUE;
		_time64( &prevTime );
		do
		{
			for (iSlot=0;iSlot<NUM_DIG;iSlot++)
			{
			   dig->Start(DIG_SLOTS[iSlot],3,0,1024);
			   dighr->Start(DIGHR_SLOT,3,1024); //SLM UPPERCAGE
			   dig->ReadWaveform(DIG_SLOTS[iSlot],3,0,1024,wave1,wave2);
			   dighr->ReadWaveform(DIGHR_SLOT,1,1024,wave1); //SLM UPPERCAGE
			   dighr->ReadWaveform(DIGHR_SLOT,2,1024,wave1); //SLM UPPERCAGE
			}
		    ddpRetVal = ddp->BurstInProgress(&status);

			for (iSlot=0;iSlot<NUM_OVI;iSlot++)
			{
				for (iPin=1;iPin<9;iPin++)
				{
			       ovi->MeasureCurrent(OVI_SLOTS[iSlot],iPin,&current);
				   if (fabs(current) < oviCurrent*0.5)
				   {
					   sprintf(outStr,"OVI under-current slot %d, ch %d",current);
					   tester->DLog(AUTONUM,outStr);
				   }
				   else if (fabs(current) > (oviCurrent*1.5))
				   {
					   sprintf(outStr,"OVI over-current slot %d, ch %d",current);
					   tester->DLog(AUTONUM,outStr);
				   }
				}
			}
			for (iSlot=0;iSlot<NUM_VI16;iSlot++)
			{
				for (iPin=1;iPin<17;iPin++)
				{
			       vi->MeasureCurrent(VI16_SLOTS[iSlot],iPin,&current);
				   if (fabs(current) < oviCurrent*0.5)
				   {
					   sprintf(outStr,"VI16 under-current slot %d, ch %d",current);
					   tester->DLog(AUTONUM,outStr);
				   }
				   else if (fabs(current) > (oviCurrent*1.5))
				   {
					   sprintf(outStr,"VI16 over-current slot %d, ch %d",current);
					   tester->DLog(AUTONUM,outStr);
				   }
				}
			}
			_time64( &thisTime );
			deltaTime = thisTime-prevTime;
			if (deltaTime >= (waitTimeInSeconds*percentDutyCycle/100)&& notForcedIdle)
			{
			   ddp->ForceIdle();
			   ddp->SetUserPinControl(ALLPINS,DDP_DRIVER_OFF);
			   ddp->SetUserPinControl(ALLPINS,DDP_LOAD_OFF);
			   notForcedIdle = FALSE;
			   sprintf(outStr,"*** Percent Duty Cycle %d reached at count %d out of total %d***",percentDutyCycle,deltaTime,waitTimeInSeconds);
			   tester->DLog(AUTONUM,outStr);
			}
		} while (deltaTime < waitTimeInSeconds);

		tester->DLog(1,"*** Board Thermometer Temperature Acquisition ***");
		for (iSlot=1;iSlot<118;)
		{
			thisBoard = StiIDriver::GetBoardType(iSlot);
			temperature = StiIDriver::ReadTemperature(iSlot);
			sprintf(outStr,"%s in slot %d reads %lf",BOARD_TYPE_STRING[thisBoard],iSlot,temperature);
			tester->DLog(AUTONUM,outStr,temperature,10.0,55.0,U_deg_C);
			sprintf(outStr,"\n%s,%d,%lf",BOARD_TYPE_STRING[thisBoard],iSlot,temperature);
			fprintf(fp,outStr);
			iSlot++;
			if ((iSlot%32) > 21)
				iSlot += 11;
		}
		fflush(fp);
	}
	fclose(fp);
	ovi->ConnectLocalGroundSense(OVI_SLOTS[iSlot],VI_RELAY_OPEN);
	vi->ConnectLocalGroundSense(VI16_SLOTS[iSlot],VI_RELAY_OPEN);
	ovi->AllBoardInit();
	vi->AllBoardInit();
	awg->AllBoardInit();
	dig->AllBoardInit();
	
	char pattern[128];
	GetFilePath("burn_pattern.do", pattern); // for all cages
	ddp->PatternUnLoad(pattern);
	ddp->Reset();
}

