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
#include "HvviApiRegTrace.h"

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
            if (hvvi->IsHvvi(i))
                g_firstBoardSlot = i;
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

static UINT GetSlotNumber ()
{
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first HVVI board found in slot %d.", slot);
        TraceMessage(message);
    }
    if (hvvi->IsHvvi(slot))
        return slot;
    sprintf (message, "Slot %d is not an HVVI board.", slot);
    TraceMessage(message);
    return 0;
}

extern "C" TESTAPP_API void Initialize() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        TraceMessage("hvvi->BoardInit(slot)");
        hvvi->BoardInit(slot);    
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
        TraceMessage("hvvi->GateOn  (slot)");
	    hvvi->GateOn  (slot);
        TraceMessage("hvvi->GateOff (slot)");
	    hvvi->GateOff (slot);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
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
        if (hvvi->IsHvvi(slot))
            if (channel > HVVI_PINS)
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

extern "C" TESTAPP_API void ForceVoltage() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH)");
        hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH);

        TraceMessage("hvvi->GateOn (slot, channel)");
        hvvi->GateOn (slot, channel);
    
        TraceMessage("hvvi->SetIClamps(slot, channel, 4.0, -4.0, HVVI_RANGE_AUTO)");
        hvvi->SetIClamps(slot, channel, 4.0, -4.0, HVVI_RANGE_AUTO);
        hvvi->SetIClamps(slot, channel, 4.0, -4.0, HVVI_RANGE_5MA);
        hvvi->SetIClamps(slot, channel, 4.0, -4.0, HVVI_RANGE_10V);

        TraceMessage("hvvi->SetVoltage(slot, channel, 5.5, HVVI_RANGE_AUTO, 5.3 KHz)");
        hvvi->SetVoltage(slot, channel, -7.5, HVVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("hvvi->Disconnect(slot, channel)");
        hvvi->Disconnect(slot, channel);
    
        TraceMessage("hvvi->GateOff (slot, channel)");
        hvvi->GateOff (slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void ForceCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH)");
        hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH);

        TraceMessage("hvvi->GateOn (slot, channel)");
        hvvi->GateOn (slot, channel);
    
        TraceMessage("hvvi->SetVClamps(slot, channel, 40.0, -40.0, HVVI_RANGE_AUTO)");
        hvvi->SetVClamps(slot, channel, 40.0, -40.0, HVVI_RANGE_AUTO);

        TraceMessage("hvvi->SetCurrent(slot, channel, 0.49, HVVI_RANGE_AUTO, 5.3 KHz)");
        hvvi->SetCurrent(slot, channel, 0.49, HVVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("hvvi->Disconnect(slot, channel)");
        hvvi->Disconnect(slot, channel);
    
        TraceMessage("hvvi->GateOff (slot, channel)");
        hvvi->GateOff (slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureVoltage() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        double values[4096];

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH)");
        hvvi->Connect (slot, channel, HVVI_REMOTE, HVVI_GATE_SWITCH);

//        hvvi->SetMeasureGain     (slot, channel, HVVI_RANGES range, double gain)  ;
//        hvvi->SetMeasureOffset   (slot, channel, HVVI_RANGES range, double offset);

        TraceMessage("hvvi->SetIClamps(slot, channel, 40.0, -40.0, HVVI_RANGE_AUTO)");
        hvvi->SetIClamps(slot, channel, 40.003, -40.003, HVVI_RANGE_AUTO);

        TraceMessage("hvvi->SetMeasure(slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_2P5V)");
        hvvi->SetMeasure(slot, channel, HVVI_MODE_VOLTAGE, HVVI_RANGE_2P5V);

        TraceMessage("hvvi->SetVoltage(slot, channel, 5.5, HVVI_RANGE_AUTO, 5.3 KHz)");
        hvvi->SetVoltage(slot, channel, 5.5, HVVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("hvvi->MeasureSetup(slot, channel, HVVI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1)");
        hvvi->MeasureSetup(slot, channel, HVVI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1);
    
        TraceMessage("hvvi->ReadMeasured(slot, channel, values);");
        hvvi->ReadMeasured(slot, values);

        TraceMessage("hvvi->MeasureDifferential(slot, 2, 3, HVVI_RANGE_25V)");
        hvvi->MeasureDifferential(slot, 2, 3, HVVI_RANGE_25V);
    
        TraceMessage("hvvi->Disconnect(slot, channel)");
        hvvi->Disconnect(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API void Modulation() 
{   //Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API void Pulse() 
{   //Test Program Start 
    // Start writing your test program here.
//--- Gate control  -------------------------
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->PulseSetup(slot, channel, 31  ns, HVVI_CPU, HVVI_EDGE,  SYNCBUS_LINE_1)");
        hvvi->PulseSetup(slot, channel, 31  ns, HVVI_CPU, HVVI_EDGE,  SYNCBUS_LINE_1);
        TraceMessage("hvvi->PulseSetup(slot, channel, 100 ms, HVVI_CPU, HVVI_LEVEL, SYNCBUS_LINE_1)");
        hvvi->PulseSetup(slot, channel, 100 ms, HVVI_CPU, HVVI_LEVEL, SYNCBUS_LINE_1);
        TraceMessage("hvvi->PulseSetup(slot, channel, 259 ms, HVVI_CPU, HVVI_EDGE,  SYNCBUS_LINE_1)");
        hvvi->PulseSetup(slot, channel, 250 ms, HVVI_CPU, HVVI_EDGE,  SYNCBUS_LINE_1);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Relays() 
{   //Test Program Start 
    // Start writing your test program here.
//--- Relays  -------------------------
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_FORCE);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_FORCE)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_FORCE);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_SENSE);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_SENSE)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_SENSE);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_OUTPUT)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_OUTPUT);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_OUTPUT)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_OUTPUT);
        
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
        TraceMessage("hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION)");
        hvvi->SetRelays(slot, channel, HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
    
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Alarms() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hvvi->ClearClampAlarms ()");
        hvvi->ClearClampAlarms ();
        TraceMessage("hvvi->ClearClampAlarms (slot)");
        hvvi->ClearClampAlarms (slot);
    
        TraceMessage("hvvi->ClearGateAlarms ()");
        hvvi->ClearGateAlarms();
        TraceMessage("hvvi->ClearGateAlarms (slot)");
        hvvi->ClearGateAlarms(slot);
    
        TraceMessage("hvvi->ClampAlarms()");
        hvvi->ClampAlarms(); 
        TraceMessage("hvvi->ClampAlarms(slot)");
        hvvi->ClampAlarms(slot);
        TraceMessage("hvvi->ClampAlarms(slot, channel)");
    	hvvi->ClampAlarms(slot, channel);
    
        TraceMessage("hvvi->GateAlarms()");
        hvvi->GateAlarms();
        TraceMessage("hvvi->GateAlarms(slot)");
        hvvi->GateAlarms(slot);
        TraceMessage("hvvi->GateAlarms(slot, channel)");
        hvvi->GateAlarms(slot, channel);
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
        hvvi->SetVoltage(slot, channel, 4.0, HVVI_RANGE_AUTO, 22000.0);
        TraceMessage ("GateOn");
        hvvi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        hvvi->SetVoltage(slot, channel, 4.0, HVVI_RANGE_AUTO, HVVI_BAND_DEFAULT);
        TraceMessage ("Fast");
        hvvi->SetVoltage(slot, channel, 4.5, HVVI_RANGE_AUTO, HVVI_BAND_DEFAULT);
        TraceMessage ("Slow");
        hvvi->SetVoltage(slot, channel, 6.0, HVVI_RANGE_AUTO, 5300.0);
        TraceMessage ("GateOff");
        hvvi->GateOff (slot, channel);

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
        hvvi->SetCurrent(slot, channel, 0.04, HVVI_RANGE_AUTO, 22000.0);
        TraceMessage ("GateOn");
        hvvi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        hvvi->SetCurrent(slot, channel, 0.04, HVVI_RANGE_AUTO, HVVI_BAND_DEFAULT);
        TraceMessage ("Fast");
        hvvi->SetCurrent(slot, channel, 0.045, HVVI_RANGE_AUTO, HVVI_BAND_DEFAULT);
        TraceMessage ("Slow");
        hvvi->SetCurrent(slot, channel, 0.4, HVVI_RANGE_AUTO, HVVI_BAND_DEFAULT);
        TraceMessage ("GateOff");
        hvvi->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

