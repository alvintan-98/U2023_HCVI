// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "MathLib.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SETDPCREG(board,slot,address,reg_data) (board)->GetDpcBoard(slot)->BaseBoard()->SetReg ((address),(reg_data)); 
#define WAVEFORM_SIZE 65536

float	awgTmuWaveform[WAVEFORM_SIZE];
float	tmuTestWaveform[WAVEFORM_SIZE];
float	tmuTestFFT[WAVEFORM_SIZE];

extern "C" TESTAPP_API void TmuBusConnect() 
{   //Test Program Start 
    // Start writing your test program here.
	char	buff[128],
			outStr[128];
	int		unit, pin;
	UINT	slot,
			awgSlot,
			ddpSlot,
			dpcSlot,
			smeBox,
			passFlag;
	double	awgFreq,
			wdsFreq,
			rResult,
			awgTone,
			gatePeriods,
			smeFreq,
			smeLevel;
	UINT	bufferedChannel,
			awgPoints;
	int		i;
	USHORT	error_code;
	MathLib	mathlib;
	BOOL	doDig,
			doTmuConnect,
			smeInUse = FALSE;
	float	awgFsVoltage;

	slot = tester->GetGParmInt("Slot");
	awgSlot = tester->GetParmInt("AwgSlot");
	bufferedChannel = tester->GetParmInt("BufferedChannel");
	awgFreq = tester->GetParmFloat("AwgFreq");
	dpcSlot = tester->GetParmInt("DPCSlot");
	ddpSlot = tester->GetParmInt("DDPSlot");
	wdsFreq = tester->GetParmFloat("WDSFreq");
	doDig	= tester->GetParmBool("DoDigitize");
	doTmuConnect	= tester->GetParmBool("DoTMUConnect");
	gatePeriods = tester->GetParmFloat("GatePeriods");
	awgPoints = tester->GetParmInt("AWGPoints");
	smeBox = tester->GetParmInt("SmeBox");
	smeFreq = tester->GetParmFloat("SmeFreq");
	smeLevel = tester->GetParmFloat("SmeLevel");

	if (!sme->IsSme(smeBox))
	{
		tester->DLog(AUTONUM,"No SME at specified box");
		if (!awg->IsAwg(awgSlot))
		{
			tester->DLog(AUTONUM,"No AWG at specified slot");
			return;
		}
	}
	else
		smeInUse = TRUE;

	if (!dighs->IsDigHs(slot))
	{
		tester->DLog(AUTONUM,"No DIGHS at specified slot");
		return;
	}

	if (!dpc->IsDpc(dpcSlot))
	{
		tester->DLog(AUTONUM,"No DPC at specified slot");
		return;
	}

	if (!ddp->IsDdp(ddpSlot))
	{
		tester->DLog(AUTONUM,"No DDP at specified slot");
		return;	
	}
	for (i=0;i<awgPoints;i++)
	{
		awgTmuWaveform[i] = 1.0 * sin(2.0*3.14159*i/awgPoints);
	}

	int index=0;

	if (!smeInUse)
		awgTone = awgFreq / (double) awgPoints;
	else
		awgTone = smeFreq;

	// initialize all boards in system
	dighs->BoardInit(slot,FALSE);
	ddp->Init ();				// All reference values and timing = defaults
	//dpc->BoardInit(dpcSlot);
	awg->BoardInit(awgSlot,FALSE);
	
	// Map DPC pins, load the pattern and make it current
	ddp->GetUnitMap(1, dpcSlot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);
	ddp->MapPinCard(1, dpcSlot);			// Only One Board at a time
    for (i = 1; i <= NUM_PINS_PER_BOARD;i ++) {
		ddp->DutPin(1,dpcSlot,i, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);
        ddp->MapDUTPin (i, dpcSlot, i);
	}
	GetFilePath("DpcCalibrationPat.do", buff);
	ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(buff);
	// connect analog bus
	if (!smeInUse)
	{
		awg->Connect(awgSlot,AWG_CHAN1,AWG_SINGLE_ENDED_POS,AWG_FILTER_5MHZ);
		awg->AbusConnect(awgSlot,AWG_CHAN1,AWG_ABUS_SINGLE_ENDED_POS);
		awg->LoadWaveform(awgSlot,AWG_CHAN1,0,awgPoints,awgTmuWaveform,NULL);
		awgFsVoltage = (float) (pow(10.0,(smeLevel/20.0)) + 0.223606);
		awg->SetFS(awgSlot,AWG_CHAN1,AWG_RANGE_1V,awgFsVoltage,AWG_50OHM,AWG_SINGLE_ENDED_POS);
		awg->SetOffset(awgSlot,AWG_CHAN1,AWG_RANGE_1V,0.0,AWG_50OHM,AWG_SINGLE_ENDED_POS);
		awg->SetClock(awgSlot,AWG_CHAN1,AWG_CLOCK_A,awgFreq);
		awg->SetClock(awgSlot,AWG_CHAN1,AWG_CLOCK_B,awgFreq);
		awg->Start(awgSlot,AWG_CHAN1,0,awgPoints);
	}
	else
	{
		sme->SetOutput (smeBox, smeFreq, smeLevel);
	}

	// set the clock
	if (doDig)
		dighs->SetClock(slot,DIGHS_CLKSEL_REF_DDS,wdsFreq);
	if (!smeInUse)
		dighs->Connect(slot,bufferedChannel,DIGHS_CONN_ABUS_SE_P,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);
	else
		dighs->Connect(slot,bufferedChannel,DIGHS_CONN_COAX,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);
	
	if (doTmuConnect)
	  dighs->TmuConnect(slot,bufferedChannel);

	// connect and measure analog bus on channel 1
	//tester->WaitmSec(5);
	//tester->WaitmSec(5000);
	if (doDig)
	{
	   dighs->Start(slot,bufferedChannel,0,WAVEFORM_SIZE,DIGHS_TRIGGER_CPU,FALSE);
	   dighs->ReadWaveform(slot,bufferedChannel,0,WAVEFORM_SIZE,tmuTestWaveform);
	}

	passFlag = 1;
	ddp->TMUResetTMU ();
	ddp->TMUArmChannel ("First", DDP_TMU_RISING, DDP_TMU_COMP_HIGH, FALSE);
	do
	{
		sprintf(outStr,"TMU Measure, Level %.1lf%s",smeLevel,"dBm");
		ddp->TMUFrequency(DDP_TMU_PROG_ARM, "First", DDP_TMU_RISING, 
                (gatePeriods / awgTone), DDP_TMU_COMP_HIGH, awgTone, FALSE, TRUE); 

		tester->WaitmSec(5);
		ddp->TMUMeasure (&rResult, 10.0); 
		if (rResult > (awgTone + 10.0) || rResult < (awgTone - 10.0))
			tester->DLog(AUTONUM,"Error > 10 Hz");
		passFlag &= tester->DLog(AUTONUM,outStr,rResult,awgTone-(awgTone*0.1),awgTone+(awgTone*0.1),U_NULL);
// 		passFlag=1;
		ddp->TMULastError (&error_code);
		smeLevel -= 0.1;
		if (smeInUse)
		{
			sme->SetOutput(smeBox,smeFreq,smeLevel);
			tester->WaitmSec(200);
		}
		else
		{
			awgFsVoltage = (float) (pow(10.0,(smeLevel/20.0)) + 0.223606);
			awg->SetFS(awgSlot,AWG_CHAN1,AWG_RANGE_1V,awgFsVoltage,AWG_50OHM,AWG_SINGLE_ENDED_POS);
		}
	} while (passFlag);

	//mathlib.Rfft (tmuTestWaveform,tmuTestFFT,WAVEFORM_SIZE/2);

	dighs->TmuDisconnect(slot);
	dighs->Disconnect(slot,bufferedChannel);
	if (!smeInUse)
	{
		awg->Stop(awgSlot,AWG_CHAN1);
		awg->Disconnect(awgSlot,AWG_CHAN1);
	}
	GetFilePath("DpcCalibrationPat.do", buff);
	ddp->PatternUnLoad (buff);


}

