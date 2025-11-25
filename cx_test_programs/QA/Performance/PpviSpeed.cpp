/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// OVI API performance tests.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "StepDll.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif

#define ITERATIONS 1000

static void InitTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ppvi->BoardInit(slot);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Board Initialization", xTime, 20 us, 75 * SPEEDFACTOR us, U_us);
}

static void GateOnOffTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
    UINT channels = ppvi->ChannelCount(slot);
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ppvi->GateOn(slot);
	    ppvi->GateOff(slot);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
    xTime /= channels;
	tester->DLog(AUTONUM, "Channel Gate On and Off", xTime, 0.3 us, 1 * SPEEDFACTOR us, U_us);
}

static void ConnectTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
//		ppvi->Connect(slot, 1, PPVI_REMOTE, PPVI_HOT_SWITCH);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Channel Connect", xTime, 3 us, 5 * SPEEDFACTOR us, U_us);
}

static void DisconnectTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
		ppvi->Disconnect(slot, 1);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Channel Disconnect", xTime, 3 us, 5 * SPEEDFACTOR us, U_us);
}

static void SetVoltageTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ppvi->SetVoltage(slot, 1, 8.0, PPVI_RANGE_10V);
	    ppvi->SetVoltage(slot, 1, 4.0, PPVI_RANGE_5V);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
  	xTime /= 2;
	tester->DLog(AUTONUM, "Set Voltage", xTime, 2 us, 18 * SPEEDFACTOR us, U_us);
}

static void SetVoltageFastTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ppvi->SetVoltage(slot, 1, 8.0);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Set Voltage Fast", xTime, 0.3 us, 3 * SPEEDFACTOR us, U_us);
}

static void MeasureVoltageTime (UINT slot)
{
    double value;
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    value = ppvi->MeasureVoltage(slot, 1, PPVI_RANGE_10V);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Measure Voltage", xTime, 12 us, 30 * SPEEDFACTOR us, U_us);
}

static void MeasureVoltageArrayTime (UINT slot)
{
    double value[1024];
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS/10 ; i++)
	{
	    ppvi->MeasureVoltage(slot, 1, value, PPVI_RANGE_10V, 1024);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS/10;
	tester->DLog(AUTONUM, "Measure Voltage Array 1024", xTime, U_us);
	tester->DLog(AUTONUM, "Measure Voltage Array 1", xTime / 1024, 5 us, 10 * SPEEDFACTOR us, U_us);
}

void MeasurePpvi ()
{
    UINT firstViSlot = 0;
    for (int i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! firstViSlot)
            if (ppvi->IsPpvi(i))
                firstViSlot = i;

    if (! firstViSlot)
        tester->SetFailed();
    tester->DLog(300, "Ppvi API Measurements", firstViSlot, U_INT, "Board Detect");

    if (firstViSlot)
    {
        InitTime(firstViSlot);
        GateOnOffTime(firstViSlot);
//        ConnectTime(firstViSlot);
//        DisconnectTime(firstViSlot);

        ppvi->SetRelays(firstViSlot, 1, PPVI_RELAY_CLOSE, PPVI_RELAY_OUTPUT);
		ppvi->GateOn(firstViSlot, 1);
        SetVoltageTime(firstViSlot);
        SetVoltageFastTime(firstViSlot);
        MeasureVoltageTime(firstViSlot);
    	MeasureVoltageArrayTime(firstViSlot);
		ppvi->GateOff(firstViSlot, 1);
        ppvi->SetRelays(firstViSlot, 1, PPVI_RELAY_OPEN, PPVI_RELAY_OUTPUT);
    }
}

