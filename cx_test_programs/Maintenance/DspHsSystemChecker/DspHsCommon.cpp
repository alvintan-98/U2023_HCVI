/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
// ------------------------------------------------------------------------- 
// ADD CHANGE COMMENTS TO AwgHsCommon.h TO UPDATE REVISION DATE AND NUMBER
// ------------------------------------------------------------------------- 


#include "StdAfx.h"
#include "TestExecApi.h"
#include "DspHsCommon.h"
#include "DspHs/DigHsIDriver.h"
#include "MathLib.h"

// Global Variables
UINT		g_dlogSubTestNum;
bool		g_passFlag;
CCV_STATE	g_calState;
SYS_TYPE	sysType;

// Local Variables
static UINT		g_maxErrors	  = 10;

void ShowRevisionDetails(UINT awgHsSlot, UINT digHsSlot)
{
	char	outStr[128],
			slot_num_buff[32];
	sprintf(outStr,"DspHsSystem Checker Revision:  %s.  Built:  %s",REVISION, LAST_COMPILE);
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d",awgHsSlot,digHsSlot );
	tester->DLog(AUTONUM, outStr, slot_num_buff);
	ShowTraceMessage (outStr, MESSAGE_TYPE_INFO);
}



void ShowTraceMessage (const char *message, TRACE_MESSAGE_TYPE TypeID)
{
	if ((TypeID >= MESSAGE_TYPE_ERROR) &&
		(TypeID <= MESSAGE_TYPE_INFO) &&
		(tester->GetModeVarBool(VERBOSE_MODE)))
	{
		TraceMessage (message, TypeID, "DspHsSystem Checker Test");
	}
}


UINT GetAwgHsSlotNumber (void)
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("AwgHsSlot");
	
	if (slot > 2 && awghs->IsAwgHs(slot))
		return slot;

    else if (g_firstAwgHsBoardSlot > 2)
    {
        slot = g_firstAwgHsBoardSlot;
        sprintf (message, "Slot not specified, using first AWGHS board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
		return slot;
    }
	else
	{
		sprintf(message, "No AWGHS found in Slot %d",slot);
		TraceMessage(message, MESSAGE_TYPE_ERROR);
		return 0;
	}

    sprintf (message, "Slot %d is not a AWGHS board.", slot);
    TraceMessage(message);
    return 0;
}


UINT GetAwgHsClkSlotNumber (void)
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("AwgHsClkSlot");
	
	if (slot > 2 && awghs->IsAwgHs(slot))
		return slot;
	else
	{
		sprintf(message, "No AWGHS found in Slot %d",slot);
		TraceMessage(message, MESSAGE_TYPE_ERROR);
		return 0;
	}

    sprintf (message, "Slot %d is not a AWGHS board.", slot);
    TraceMessage(message);
    return 0;
}


UINT GetDigHsSlotNumber (void)
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("DigHsSlot");
	
	if (slot > 2 && dighs->IsDigHs(slot))
		return slot;

    else if (g_firstDigHsBoardSlot > 2)
    {
        slot = g_firstDigHsBoardSlot;
        sprintf (message, "Slot not specified, using first DIGHS board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
		return slot;
    }
	else
	{
		sprintf(message, "No DIGHS found in Slot %d",slot);
		TraceMessage(message, MESSAGE_TYPE_ERROR);
		return 0;
	}

    sprintf (message, "Slot %d is not a DIGHS board.", slot);
    TraceMessage(message);
    return 0;
}


UINT GetDpcSlotNumber (void)
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("DpcSlot");
	
	if (slot > 2 && dpc->IsDpc(slot))
		return slot;
	else
	{
		sprintf(message, "No DPC found in Slot %d",slot);
		TraceMessage(message, MESSAGE_TYPE_ERROR);
		return 0;
	}

    sprintf (message, "Slot %d is not a DPC board.", slot);
    TraceMessage(message);
    return 0;
}


UINT GetDsqSlotNumber (void)
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("DsqSlot");
	
	if (slot > 2 && ddp->IsDdp(slot))
		return slot;
	else
	{
		sprintf(message, "No DSQ found in Slot %d",slot);
		TraceMessage(message, MESSAGE_TYPE_ERROR);
		return 0;
	}

    sprintf (message, "Slot %d is not a DSQ board.", slot);
    TraceMessage(message);
    return 0;
}


UINT GetMaxErrors (void)
{
	return g_maxErrors;
}


void SetMaxErrors (void)
{
	if (tester->GParmExists(MAX_ERRORS))
		g_maxErrors = tester->GetGParmInt(MAX_ERRORS);
}


BOOL ReadCompareReg (int slot, unsigned short address, unsigned short exp_data)
{
    BOOL			testFailed = FALSE;
	unsigned short  readdata;
    char            buff[128];


    awghs->ReadRegister(slot, address, &readdata);

    if (readdata != exp_data) 
	{
		testFailed = TRUE;
		sprintf (buff,"    Register ADDRESS = 0x%.4X FAILED",address);
		ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
		sprintf (buff,"        Data Expected = 0x%.4X; Data Read = 0x%.4X", exp_data, readdata);
		ShowTraceMessage(buff,MESSAGE_TYPE_DEBUG);
	}

	return testFailed;
}


float MeasureError (AWGHS_RANGE range, AWGHS_CONN_TYPE connectType, BOOL factoryTestMode)
{
	float			fullScaleVolts;
	float			measureError;


	if ((connectType == AWGHS_CONN_DUT_DIFF_A) || 
		(connectType == AWGHS_CONN_DUT_DIFF_A) ||
		(connectType == AWGHS_CONN_ABUS_DIFF) ||
		(connectType == AWGHS_CONN_CF_DIFF)) {
		if (range == AWGHS_RANGE_1V)
			fullScaleVolts = 4.0f;
		else // range == AWGHS_RANGE_250MV
			fullScaleVolts = 2.0f; // slightly larger to accomodate offset
	}
	else {
		if (range == AWGHS_RANGE_1V)
			fullScaleVolts = 2.0f;
		else // range == AWGHS_RANGE_250MV
			fullScaleVolts = 1.0f; // slightly larger to accomodate offset
	}

	measureError = fullScaleVolts * (factoryTestMode ? FACTORY_TEST_MARGIN:TEST_MARGIN);

	return measureError;
}

void SetupAwgHsClockSource(UINT awgHsSlot, UINT chan, float clkFreq) 
{
	int				startAddr = 0,
					numPoints = 65536,
					numCycles;
	float			sClkFreq = 125e6,
					*awgWaveChan,
					fourierFreq;


	/* Setup AWGHS */
	// Set Clock
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, sClkFreq);

	// Connect AWGHS Channel to System Coax Output
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, chan, 0.0f);
	awghs->SetGain(awgHsSlot, chan, 0.5f);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];

	// Create Waveform		
	fourierFreq = sClkFreq / (float)(numPoints);
	numCycles = static_cast<int>(clkFreq / fourierFreq);
	CreateSineWave (numPoints, numCycles, awgWaveChan);
			
	// Load Waveform into Memory
	awghs->LoadWaveform (awgHsSlot, chan, startAddr, numPoints, awgWaveChan, awgWaveChan);
	tester->WaitmSec(10);
	delete [] awgWaveChan;

	// Trigger Waveform
	awghs->Start(awgHsSlot, chan, startAddr, numPoints, 0, AWGHS_TRIGGER_CPU);
	tester->WaitmSec(10);
}

void DigHsMemInit (UINT slot, UINT channel, UINT startAddr, UINT numPoints) {
	unsigned short  dighsDmaCtrl;
	unsigned short  dighsDmaAddrH;
	unsigned short  dighsDmaAddrL;
	unsigned short  dighsDmaDataH;
	unsigned short  dighsDmaDataL;
	unsigned short  startAddrL;
	unsigned short  startAddrH;
	unsigned short  memDataL;
	unsigned short  memDataH;

    switch (channel) {
    case DSPHS_CHAN_1:
		dighsDmaCtrl	= DIGHS_1_DMA_CTRL;
		dighsDmaAddrH	= DIGHS_1_DMA_ADDR_H;
		dighsDmaAddrL	= DIGHS_1_DMA_ADDR_L;
		dighsDmaDataH	= DIGHS_1_DMA_DATA_H;
		dighsDmaDataL	= DIGHS_1_DMA_DATA_L;
		break;
	case DSPHS_CHAN_2:
		dighsDmaCtrl	= DIGHS_2_DMA_CTRL;
		dighsDmaAddrH	= DIGHS_2_DMA_ADDR_H;
		dighsDmaAddrL	= DIGHS_2_DMA_ADDR_L;
		dighsDmaDataH	= DIGHS_2_DMA_DATA_H;
		dighsDmaDataL	= DIGHS_2_DMA_DATA_L;
		break;
    default:
		dighsDmaCtrl		= DIGHS_1_DMA_CTRL;
		dighsDmaAddrH	= DIGHS_1_DMA_ADDR_H;
		dighsDmaAddrL	= DIGHS_1_DMA_ADDR_L;
		dighsDmaDataH	= DIGHS_1_DMA_DATA_H;
		dighsDmaDataL	= DIGHS_1_DMA_DATA_L;
		break;
    }

    // Enable Data Lo AutoInc; Enable CPU Access
    dighs->WriteRegister  (slot, dighsDmaCtrl,   0x0003);

    // Starting Address
	startAddrL = (unsigned short)(startAddr & 0x0000FFFF);
	startAddrH = (unsigned short)((startAddr & 0x001F0000) >> 16);
    dighs->WriteRegister  (slot, dighsDmaAddrL, startAddrL);
    dighs->WriteRegister  (slot, dighsDmaAddrH, startAddrL);

	// Write Data
    memDataL = 0x0000;
    memDataH = 0x0000;
	unsigned int i;
    for (i = 0; i < numPoints; i++) 
	{
        dighs->WriteRegister  (slot, dighsDmaDataH, memDataH);
        dighs->WriteRegister  (slot, dighsDmaDataL, memDataL);
    }

    // Disable Data Lo AutoInc; Disable CPU Access
    dighs->WriteRegister  (slot, dighsDmaCtrl,   0x0000);
}


void CreateSineWave (int nPoints, int nCycles, float *waveChan)
{
	float	PI = 4* atan (1.0);
	float	phase = 0.0, w;
	int		i;
	
	for (i=0; i<nPoints; i++)
	{
		w =  2.0f*PI*(float)(nCycles)*(float)(i)/(float)(nPoints);
		waveChan [i] = sin (w-phase * PI/180.0f); 
	}
}


void CreateSquareWave (int nPoints, float *waveChan)
{
	int		i;

	for (i=0; i<nPoints; i++)
	{
		if (i < (nPoints / 2.0f))
			waveChan[i] = -1.0f; 
		else
			waveChan[i] = 1.0f;
	}
}


void CreateSawtoothWave (int nPoints, float *waveChan)
{
	int		i;

	for (i=0; i<nPoints; i++)
	{
		if (i < (nPoints / 2.0f))
			waveChan[i] = 4.0f*(float)i/(float)nPoints - 1.0f; 
		else
			waveChan[i] = 3.0f - 4.0f*(float)i/(float)nPoints; 
	}
}



float GetAvgDCVoltage(unsigned short numPoints, float *waveChan)
{
	float	sum		= 0.0f, 
			result	= 0.0f;
	int		i;

	for (i = 0; i < numPoints; i++) 
		sum = sum + waveChan[i];
	 
	result = sum/numPoints;

	return result;
}


void Magfft (int inPoints, float *inArray ,float *outArray)
{
	float	*tempInArray;
	float   *tempArray;
	int		i;

	tempInArray = new float[inPoints];
	for (i = 0; i < inPoints; i++)
		tempInArray[i] = inArray[i];
	tempArray = new float[inPoints];
	
	// perform real fft here
	mathLib.Rfft (tempInArray, tempArray, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = sqrt(tempArray[2*i]*tempArray[2*i]+tempArray[2*i+1]*tempArray[2*i+1])/((float)(inPoints) / 2.0f);
	}
	delete [] tempArray;
	delete [] tempInArray;
}


void Pwrfft (int inPoints, float *inArray ,float *outArray)
{
	float   *tempArray;
	int		i;
	tempArray = new float[inPoints];
	// perform real fft here
	mathLib.Rfft (inArray, tempArray, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		outArray[i] = (tempArray[2*i]*tempArray[2*i]+tempArray[2*i+1]*tempArray[2*i+1])/(float)(inPoints*inPoints);
	}
	delete [] tempArray;
}


void LogdBc (int inPoints, int refBin, float *timeArray ,float *dBcArray)
{
	float	*tempInArray;
	float   *tempArray;
	float	refMag;
	int		i;

	tempInArray = new float[inPoints];
	for (i = 0; i < inPoints; i++)
		tempInArray[i] = timeArray[i];
	tempArray = new float[inPoints];

	// perform real fft here
	mathLib.Rfft (tempInArray, tempArray, inPoints);
	refMag = (tempArray[2*refBin]*tempArray[2*refBin]+tempArray[2*refBin+1]*tempArray[2*refBin+1]);
	for (i=0; i<inPoints/2; i++)
	{
		dBcArray[i] = 10.0*log10((tempArray[2*i]*tempArray[2*i]+tempArray[2*i+1]*tempArray[2*i+1])/refMag+1.0e-12);
	}
	delete [] tempArray;
	delete [] tempInArray;
}


void LogdBm (int inPoints, float *timeArray ,float *dBmArray)
{
	float	*tempInArray;
	float   *tempArray;
	float	scaleFactor;
	float	refPwr = 0.224;  // 0dBm = 0.224Vrms
	int		i;

	tempInArray = new float[inPoints];
	for (i = 0; i < inPoints; i++)
		tempInArray[i] = timeArray[i];
	tempArray = new float[inPoints];

	// perform real fft here
	scaleFactor = 2.0f/(float)inPoints;
	mathLib.Rfft (tempInArray, tempArray, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		dBmArray[i] = float(sqrt(double(tempArray[2*i]*tempArray[2*i] + tempArray[2*i+1]*tempArray[2*i+1])));
		dBmArray[i] *= scaleFactor;
		dBmArray[i] = 20.0*log10(dBmArray[i]/refPwr);
	}
	delete [] tempArray;
	delete [] tempInArray;
}



void NormalizeData (float *dataArray, float *nDataArray, int numPoints)
{
// This function removes the dc offset from a data signal and normalizes its
// maximum amplitude to 1 unit peak.
	int			i;
	float		offset,
				max,
				min,
				peak;

/*
    The average of a symmetric, periodic waveform should be the offset
	but these waveforms are not symetric.  There are glitches at the beginning
	of the capture that will skew the average results.

	Removed this offset derivation code in favor of a peak-to-peak excursion difference.
	SLM 10/14/2004

	sum = 0;
	for (i = 0; i < numPoints; i++) 
		sum = sum + dataArray[i];

	offset = sum / (float)(numPoints);
*/	
	max = -999;
	min = 999;

	for (i = 0; i < numPoints; i++) {
		if (dataArray[i] > max) 
			max = dataArray[i];
		else if (dataArray[i] < min)
			min = dataArray[i];
	}

	// calculate the offset from the peak to peak excursion rather than the average.
	// SLM 10/14/2004
	offset = max - ((max-min)/2.0f);

	if (max > fabs(min))
		peak = max;
	else
		peak = fabs(min);

	// normalize to a large excursion -1 .. +1
	for (i = 0; i < numPoints; i++) 
	{
		nDataArray[i] = (dataArray[i] - offset)/peak;
	}
}

