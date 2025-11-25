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
	    ovi->BoardInit(slot);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Board Initialization", xTime, 1 ms, 1 ms + (2 * SPEEDFACTOR) ms, U_ms);
}

static void GateOnOffTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
    UINT channels = ovi->ChannelCount(slot);
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ovi->GateOn(slot, 1);
	    ovi->GateOff(slot, 1);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Channel Gate On and Off", xTime, 4 us, 36 * SPEEDFACTOR us, U_us);
}

static void ConnectTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
		ovi->Connect(slot, 1, OVI_REMOTE);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Channel Connect", xTime, 1 us, 5 * SPEEDFACTOR us, U_us);
}

static void DisconnectTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
		ovi->Disconnect(slot, 1);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Channel Disconnect", xTime, 1 us, 5 * SPEEDFACTOR us, U_us);
}

static void SetVoltageTime (UINT slot)
{
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ovi->SetVoltage(slot, 1, 8.0, 0.002, -0.002);
	    ovi->SetVoltage(slot, 1, 8.0, 0.02,  -0.02);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	xTime /= 2;
	tester->DLog(AUTONUM, "Set Voltage", xTime, 2 us, 18 * SPEEDFACTOR us, U_us);
}

static void SetVoltageFastTime (UINT slot)
{
	double xTime = 0.0;
    ovi->SetVoltage(slot, 1, 8.0, 0.002, -0.002);
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ovi->SetVoltage(slot, 1, 8.0, 0.002, -0.002);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Set Voltage Fast", xTime, 0.5 us, 3 * SPEEDFACTOR us, U_us);
}

static void SetCurrentToFrom1ATime (UINT slot)
{
    if (ovi->IsOvi(slot))
    {
    	double xTime = 0.0;
	    GetXTime();
    	for (int i = 0 ; i < ITERATIONS ; i++)
	    {
    	    ovi->SetCurrent(slot, 1, 0.0, 1.0, -1.0, VI_RANGE_1A);
	        ovi->SetCurrent(slot, 1, 0.0, 1.0, -1.0, VI_RANGE_5MA);
    	}
	    xTime = GetXTime();
    	xTime /= ITERATIONS;
	    tester->DLog(AUTONUM, "Set Current To/From 1A", xTime, (157 + 8) us, (157 + 50 * SPEEDFACTOR) us, U_us);
    }
}

#ifdef WIN32
static void SetVoltagePinMapTime (UINT slot)
{
    if (ovi->IsOvi(slot))
    {
    	double xTime = 0.0;
    	GetXTime();
	    for (int i = 0 ; i < ITERATIONS ; i++)
    	{
	        ovi->SetVoltage("TestPin", 8.0, 0.002, -0.002);
	        ovi->SetVoltage("TestPin", 8.0, 0.02,  -0.02);
    	}
	    xTime = GetXTime();
    	xTime /= ITERATIONS;
    	xTime /= 2;
	    tester->DLog(AUTONUM, "Set PinMap Voltage", xTime, 2 us, 18 * SPEEDFACTOR us, U_us);
    }
}

static void SetVoltagePinMapFastTime (UINT slot)
{
    if (ovi->IsOvi(slot))
    {
    	double xTime = 0.0;
        ovi->SetVoltage("TestPin", 8.0, 0.002, -0.002);
    	GetXTime();
	    for (int i = 0 ; i < ITERATIONS ; i++)
    	{
	        ovi->SetVoltage("TestPin", 8.0, 0.002, -0.002);
    	}
	    xTime = GetXTime();
    	xTime /= ITERATIONS;
	    tester->DLog(AUTONUM, "Set PinMap Fast Voltage", xTime, 0.5 us, 3 * SPEEDFACTOR us, U_us);
    }
}
#endif

static void MeasureVoltageTime (UINT slot)
{
    double value;
	double xTime = 0.0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
	    ovi->MeasureVoltage(slot, 1, &value);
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
	    ovi->MeasureVoltage(slot, 1, value, 1024);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS/10;
	tester->DLog(AUTONUM, "Measure Voltage Array 1024", xTime, U_us);
	tester->DLog(AUTONUM, "Measure Voltage Array 1", xTime / 1024, 5 us, 10 * SPEEDFACTOR us, U_us);
}

void MeasureVi ()
{
    UINT firstViSlot = 0;
    for (int i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! firstViSlot)
            if (ovi->IsOvi(i) || ovi->IsVi16(i))
                firstViSlot = i;

    if (! firstViSlot)
        tester->SetFailed();
    const char* name = "Ovi API Measurements";
    if (ovi->IsVi16(firstViSlot))
        name = "Vi16 API Measurements";
    tester->DLog(300, name, firstViSlot, U_INT, "Board Detect");

    if (firstViSlot)
    {
        InitTime(firstViSlot);
        GateOnOffTime(firstViSlot);
        ConnectTime(firstViSlot);
        DisconnectTime(firstViSlot);

        ovi->SetRelays(firstViSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
		ovi->GateOn(firstViSlot, 1);
        WaitmSec(10);
        SetVoltageTime(firstViSlot);
        WaitmSec(10);
        SetCurrentToFrom1ATime(firstViSlot);
        WaitmSec(10);
        SetVoltageFastTime(firstViSlot);
#ifdef WIN32
        WaitmSec(10);
		SetVoltagePinMapTime(firstViSlot);
        WaitmSec(10);
		SetVoltagePinMapFastTime(firstViSlot);
#endif
        WaitmSec(10);
        MeasureVoltageTime(firstViSlot);
        WaitmSec(10);
    	MeasureVoltageArrayTime(firstViSlot);
		ovi->GateOff(firstViSlot, 1);
        ovi->SetRelays(firstViSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
    }
}

