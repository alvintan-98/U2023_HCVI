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
#include "ViApiRegTrace.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static UINT g_firstBoardSlot = 0;
DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (ovi->IsOvi(i) || ovi->IsVi16(i))
                g_firstBoardSlot = i;
}

static UINT GetSlotNumber ()
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first VI board found in slot %d.", slot);
        TraceMessage(message);
    }
    if (ovi->IsOvi(slot) || ovi->IsVi16(slot))
        return slot;
    sprintf (message, "Slot %d is not an VI board.", slot);
    TraceMessage(message);
    return 0;
}

static int GetChannelNumber(UINT slot)
{
//------------------------------------------------------------------------------------------------
// First look at Test Function's channel parameter.  
// If it is not set, then look at global channel parameter.
//------------------------------------------------------------------------------------------------
    int channel = tester->GetGParmInt("Channel");
    if (channel != 0)
    {
        char msg[128];
        if (ovi->IsOvi(slot) || ovi->IsVi16(slot))
            if (channel > (int) ovi->ChannelCount(slot))
            {
                sprintf(msg, "Invalid channel number %d'.", channel);
                TraceMessage(msg);
                channel = 1;
            }
        if (channel <= 0)
            channel = 1;
    }
    else
        channel = 1;
    return channel;
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API void Initialize() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        TraceMessage("ovi->BoardInit(slot)");
        ovi->BoardInit(slot);    
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Gate() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        TraceMessage("ovi->GateOn  (slot)");
	    ovi->GateOn  (slot);
        TraceMessage("ovi->GateOff (slot)");
	    ovi->GateOff (slot);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void ForceVoltage() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    double values[4096];
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->GateOn (slot, channel)");
        ovi->GateOn (slot, channel);
    
        TraceMessage("ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH)");
        ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH);

        TraceMessage("ovi->SetVoltageRange (slot, channel, VI_RANGE_16V, VI_RANGE_500MA, VI_HIBAND)");
	    ovi->SetVoltageRange (slot, channel, VI_RANGE_16V, VI_RANGE_50MA, VI_HIBAND);

        TraceMessage("ovi->SetVoltage(slot, channel, 4.0, 0.003, -0.003, 40.0, -40.0, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 4.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);

        TraceMessage("ovi->SetVoltage(slot, channel, 6.0, 0.003, -0.003, 40.0, -40.0, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 6.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);

        TraceMessage("double volts = ovi->MeasureVoltage(slot, channel)");
        double volts = ovi->MeasureVoltage(slot, channel);
    
        TraceMessage("ovi->MeasureVoltage(slot, channel, values, 20, 1 ms)");
        ovi->MeasureVoltage(slot, channel, values, 20, 1 ms);

        TraceMessage("ovi->SetVoltage(slot, channel, 50.0, 0.003, -0.003, 60.0, -40.0, VI_RANGE_100V_NOFIL, VI_RANGE_AUTO, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 10.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);

        TraceMessage("ovi->Disconnect(slot, channel)");
        ovi->Disconnect(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void ForceCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    double values[4096];
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->Connect (slot, channel, VI_LOCAL, VI_HOT_SWITCH)");
        ovi->Connect   (slot, channel, VI_LOCAL, VI_HOT_SWITCH);

        TraceMessage("ovi->SetCurrentRange (slot, channel, VI_RANGE_50UA, VI_RANGE_16V, VI_HIBAND)");
	    ovi->SetCurrentRange (slot, channel, VI_RANGE_50UA, VI_RANGE_16V, VI_HIBAND);

        TraceMessage("ovi->SetCurrent(slot, channel, 0.5, 10.0, -10.0, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND");
        ovi->SetCurrent(slot, channel, 0.5, 10.0, -10.0, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);

        TraceMessage("ovi->SetCurrent(slot, channel, 0.4, 10.0, -10.0, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND");
        ovi->SetCurrent(slot, channel, 0.4, 10.0, -10.0, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);

        TraceMessage("double amps = ovi->MeasureCurrent(slot, channel)");
        double amps = ovi->MeasureCurrent(slot, channel);
    
        TraceMessage("ovi->MeasureCurrent(slot, channel, values, 20, 1 ms)");
        ovi->MeasureCurrent(slot, channel, values, 20, 1 ms);

        TraceMessage("ovi->Disconnect(slot, channel)");
        ovi->Disconnect(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureVoltage() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    double values[4096];
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH)");
        ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH);

        TraceMessage("ovi->SetVoltage(slot, channel, 5.5, 0.003, -0.003, 40.0, -40.0, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 5.5, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);

        TraceMessage("ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1)");
        ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1);
    
        TraceMessage("ovi->ReadMeasured(slot, channel, values");
        ovi->ReadMeasured(slot, values);

        TraceMessage("ovi->Disconnect(slot, channel)");
        ovi->Disconnect(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    double values[4096];
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH)");
        ovi->Connect (slot, channel, VI_REMOTE, VI_GATE_SWITCH);

        TraceMessage("ovi->SetCurrent(slot, channel, 5.5, 0.003, -0.003, 40.0, -40.0, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 5.5, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);

        TraceMessage("ovi->MeasureSetup(slot, channel, VI_MODE_CURRENT, VI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1)");
        ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1);
    
        TraceMessage("ovi->ReadMeasuredAverage(slot)");
        double amps = ovi->ReadMeasured(slot, values);

        TraceMessage("ovi->Disconnect(slot, channel)");
        ovi->Disconnect(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Modulation() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->ConnectModulation(slot, channel OVI_INVERTED)");
        ovi->ConnectModulation(slot, channel, OVI_INVERTED);
        TraceMessage("ovi->ConnectModulation(slot, channel OVI_NORMAL)");
        ovi->ConnectModulation(slot, channel, OVI_NORMAL);
        TraceMessage("ovi->SetVoltage(slot, channel, 5.5, 0.003, -0.003, 40.0, -40.0, VI_RANGE_AUTO, VI_RANGE_100V_MOD, VI_HIBAND)");
        ovi->SetVoltage(slot, channel, 5.5, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);
        TraceMessage("ovi->DisconnectModulation(slot, channel)");
        ovi->DisconnectModulation(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Relays() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_FORCE)");
        ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_FORCE);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_FORCE)");
        ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_FORCE);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_SENSE)");
        ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_SENSE);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_SENSE)");
        ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_SENSE);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_OUTPUT)");
        ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_OUTPUT);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_OUTPUT)");
        ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_OUTPUT);
    
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION)");
        ovi->SetRelays(slot, channel, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
        TraceMessage("ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_CALIBRATION)");
        ovi->SetRelays(slot, channel, VI_RELAY_OPEN,  VI_RELAY_CALIBRATION);

        TraceMessage("ovi->SetCBits(slot, channel, VI_RELAY_CLOSE)");
        ovi->SetCBits(slot, channel, VI_RELAY_CLOSE);
        TraceMessage("ovi->SetCBits(slot, channel, VI_RELAY_OPEN)");
        ovi->SetCBits(slot, channel, VI_RELAY_OPEN);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Alarms() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot    = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);

        TraceMessage("ovi->ClearClampAlarms ()");
        ovi->ClearClampAlarms ();
        TraceMessage("ovi->ClearClampAlarms (slot)");
        ovi->ClearClampAlarms (slot);

        TraceMessage("ovi->ClearTemperatureAlarms ()");
        ovi->ClearTemperatureAlarms();
        TraceMessage("ovi->ClearTemperatureAlarms (slot)");
        ovi->ClearTemperatureAlarms(slot);

        TraceMessage("ovi->ClampAlarms()");
        ovi->ClampAlarms(); 
        TraceMessage("ovi->ClampAlarms(slot)");
        ovi->ClampAlarms(slot);
        TraceMessage("ovi->ClampAlarms(slot, channel)");
	    ovi->ClampAlarms(slot, channel);

        TraceMessage("ovi->TemperatureAlarms()");
        ovi->TemperatureAlarms();
        TraceMessage("ovi->TemperatureAlarms(slot)");
        ovi->TemperatureAlarms(slot);
        TraceMessage("ovi->TemperatureAlarms(slot, channel)");
        ovi->TemperatureAlarms(slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void FastSetVoltage() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    UINT slot    = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        TraceMessage ("Off");
        ovi->SetVoltage(slot, channel, 4.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);
        TraceMessage ("GateOn");
        ovi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        ovi->SetVoltage(slot, channel, 4.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);
        TraceMessage ("Fast");
        ovi->SetVoltage(slot, channel, 6.0, 0.003, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);
        TraceMessage ("Slow");
        ovi->SetVoltage(slot, channel, 6.0, 0.004, -0.003, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_HIBAND);
        TraceMessage ("GateOff");
        ovi->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void FastSetCurrent() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    UINT slot    = GetSlotNumber();
    UINT channel = GetChannelNumber(slot);
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        TraceMessage ("Off");
        ovi->SetCurrent(slot, channel, 0.4, 4.003, -4.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);
        TraceMessage ("GateOn");
        ovi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        ovi->SetCurrent(slot, channel, 0.4, 4.003, -4.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);
        TraceMessage ("Fast");
        ovi->SetCurrent(slot, channel, 0.6, 4.003, -4.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);
        TraceMessage ("Slow");
        ovi->SetCurrent(slot, channel, 0.6, 4.004, -4.003, VI_RANGE_AUTO, VI_RANGE_16V, VI_HIBAND);
        TraceMessage ("GateOff");
        ovi->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

