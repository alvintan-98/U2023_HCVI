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
#include "PpviApiRegTrace.h"
#include "Multipliers.h"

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
            if (ppvi->IsPpvi(i))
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
        sprintf (message, "Slot not specified, using first PPVI board found in slot %d.", slot);
        TraceMessage(message);
    }
    if (ppvi->IsPpvi(slot))
        return slot;
    sprintf (message, "Slot %d is not an PPVI board.", slot);
    TraceMessage(message);
    return 0;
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
        TraceMessage("ppvi->BoardInit(slot)");
        ppvi->BoardInit(slot);    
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
        TraceMessage("ppvi->GateOn  (slot)");
	    ppvi->GateOn  (slot);
        TraceMessage("ppvi->GateOff (slot)");
	    ppvi->GateOff (slot);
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
        if (ppvi->IsPpvi(slot))
            if (channel > PPVI_PINS)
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

        TraceMessage("ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH)");
        ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH);

        TraceMessage("ppvi->GateOn (slot, channel)");
        ppvi->GateOn (slot, channel);
    
        TraceMessage("ppvi->SetIClamps(slot, channel, 4.0, -4.0, PPVI_RANGE_AUTO)");
        ppvi->SetIClamps(slot, channel, 4.0, -4.0, PPVI_RANGE_AUTO);
//        ppvi->SetIClamps(slot, channel, 4.0, -4.0, PPVI_RANGE_5MA);
//        ppvi->SetIClamps(slot, channel, 4.0, -4.0, PPVI_RANGE_10V);

        TraceMessage("ppvi->SetVoltage(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz)");
        ppvi->SetVoltage(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("ppvi->GateOff (slot, channel)");
        ppvi->GateOff (slot, channel);

        TraceMessage("ppvi->Disconnect(slot, channel)");
        ppvi->Disconnect(slot, channel);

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

        TraceMessage("ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH)");
        ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH);

        TraceMessage("ppvi->GateOn (slot, channel)");
        ppvi->GateOn (slot, channel);
    
        TraceMessage("ppvi->SetVClamps(slot, channel, 40.0, -40.0, PPVI_RANGE_AUTO)");
        ppvi->SetVClamps(slot, channel, 40.0, -40.0, PPVI_RANGE_AUTO);

        TraceMessage("ppvi->SetCurrent(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz)");
        ppvi->SetCurrent(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("ppvi->Disconnect(slot, channel)");
        ppvi->Disconnect(slot, channel);
    
        TraceMessage("ppvi->GateOff (slot, channel)");
        ppvi->GateOff (slot, channel);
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

        TraceMessage("ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH)");
        ppvi->Connect (slot, channel, PPVI_REMOTE, PPVI_GATE_SWITCH);

//        ppvi->SetMeasureGain     (slot, channel, PPVI_RANGES range, double gain)  ;
//        ppvi->SetMeasureOffset   (slot, channel, PPVI_RANGES range, double offset);

        TraceMessage("ppvi->SetIClamps(slot, channel, 20.0, -20.0, PPVI_RANGE_AUTO)");
        ppvi->SetIClamps(slot, channel, 20.0, -20.0, PPVI_RANGE_AUTO);

        TraceMessage("ppvi->SetMeasure(slot, channel, PPVI_MODE_VOLTAGE, PPVI_RANGE_10V)");
        ppvi->SetMeasure(slot, channel, PPVI_MODE_VOLTAGE, PPVI_RANGE_10V);

        TraceMessage("ppvi->SetVoltage(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz)");
        ppvi->SetVoltage(slot, channel, 5.5, PPVI_RANGE_AUTO, 5.3 KHz);

        TraceMessage("ppvi->MeasureSetup(slot, channel, PPVI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1)");
        ppvi->MeasureSetup(slot, channel, PPVI_INTERNAL, 20, 1 us, SYNCBUS_LINE_1);
    
        TraceMessage("ppvi->ReadMeasured(slot, channel, values);");
        ppvi->ReadMeasured(slot, values);

        TraceMessage("ppvi->MeasureDifferential(slot, 1, 2, PPVI_RANGE_10V)");
        ppvi->MeasureDifferential(slot, 1, 2, PPVI_RANGE_10V);
    
        TraceMessage("ppvi->Disconnect(slot, channel)");
        ppvi->Disconnect(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureCurrent() 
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

        TraceMessage("ppvi->PulseSetup(slot, channel, 31  ns, PPVI_CPU, PPVI_EDGE,  SYNCBUS_LINE_1)");
        ppvi->PulseSetup(slot, channel, 31  ns, PPVI_CPU, PPVI_EDGE,  SYNCBUS_LINE_1);
        TraceMessage("ppvi->PulseSetup(slot, channel, 100 ms, PPVI_CPU, PPVI_LEVEL, SYNCBUS_LINE_1)");
        ppvi->PulseSetup(slot, channel, 100 ms, PPVI_CPU, PPVI_LEVEL, SYNCBUS_LINE_1);
        TraceMessage("ppvi->PulseSetup(slot, channel, 259 ms, PPVI_CPU, PPVI_EDGE,  SYNCBUS_LINE_1)");
        ppvi->PulseSetup(slot, channel, 250 ms, PPVI_CPU, PPVI_EDGE,  SYNCBUS_LINE_1);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Modulation() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("ppvi->ConnectModulation(slot, channel, PPVI_MOD_ABUS3, PPVI_MOD_100V_NORMAL)");
        ppvi->ConnectModulation(slot, channel, PPVI_MOD_ABUS3, PPVI_MOD_100V_NORMAL);
        TraceMessage("ppvi->ConnectModulation(slot, channel, PPVI_MOD_DUT, PPVI_MOD_10V_INVERTED)");
        ppvi->ConnectModulation(slot, channel, PPVI_MOD_DUT, PPVI_MOD_10V_INVERTED);
        TraceMessage("ppvi->SetIClamps(slot, channel, 20.0, -20.0, PPVI_RANGE_AUTO)");
        ppvi->SetIClamps(slot, channel, 20.0, -20.0, PPVI_RANGE_AUTO);

        TraceMessage("ppvi->DisconnectModulation(slot, channel)");
        ppvi->DisconnectModulation(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Power() 
{   //Test Program Start 
    // Start writing your test program here.
//--- Power Config  -------------------------
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);
        TraceMessage("ppvi->SetPowerRails(slot, channel, PPVI_RAIL_40V, PPVI_RAIL_40V)");
                      ppvi->SetPowerRails(slot, channel, PPVI_RAIL_40V, PPVI_RAIL_40V);
        TraceMessage("ppvi->SetPowerRails(slot, channel, PPVI_RAIL_40V, PPVI_RAIL_100V)");
                      ppvi->SetPowerRails(slot, channel, PPVI_RAIL_40V, PPVI_RAIL_100V);
        TraceMessage("ppvi->SetPowerRails(slot, channel, PPVI_RAIL_100V, PPVI_RAIL_40V)");
                      ppvi->SetPowerRails(slot, channel, PPVI_RAIL_100V, PPVI_RAIL_40V);
        TraceMessage("ppvi->SetPowerRails(slot, channel, PPVI_RAIL_100V, PPVI_RAIL_100V)");
                      ppvi->SetPowerRails(slot, channel, PPVI_RAIL_100V, PPVI_RAIL_100V);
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

        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_FORCE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_FORCE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_FORCE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_FORCE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_SENSE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_SENSE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_SENSE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_SENSE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_OUTPUT)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_OUTPUT);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_OUTPUT)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_OUTPUT);
        
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_MEASURE_SENSE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_MEASURE_SENSE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_MEASURE_SENSE)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_MEASURE_SENSE);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_CALIBRATION)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE, PPVI_RELAY_CALIBRATION);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_CALIBRATION)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN,  PPVI_RELAY_CALIBRATION);
    
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN, PPVI_RELAY_HF_TO_HS)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN, PPVI_RELAY_HF_TO_HS);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE,  PPVI_RELAY_HF_TO_HS)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE,  PPVI_RELAY_HF_TO_HS);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN, PPVI_RELAY_HS_TO_MS)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_OPEN, PPVI_RELAY_HS_TO_MS);
        TraceMessage("ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE,  PPVI_RELAY_HS_TO_MS)");
        ppvi->SetRelays(slot, channel, PPVI_RELAY_CLOSE,  PPVI_RELAY_HS_TO_MS);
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

        TraceMessage("ppvi->ClearClampAlarms ()");
        ppvi->ClearClampAlarms ();
        TraceMessage("ppvi->ClearClampAlarms (slot)");
        ppvi->ClearClampAlarms (slot);
    
        TraceMessage("ppvi->ClearGateAlarms ()");
        ppvi->ClearGateAlarms();
        TraceMessage("ppvi->ClearGateAlarms (slot)");
        ppvi->ClearGateAlarms(slot);
    
        TraceMessage("ppvi->ClampAlarms()");
        ppvi->ClampAlarms(); 
        TraceMessage("ppvi->ClampAlarms(slot)");
        ppvi->ClampAlarms(slot);
        TraceMessage("ppvi->ClampAlarms(slot, channel)");
    	ppvi->ClampAlarms(slot, channel);
    
        TraceMessage("ppvi->GateAlarms()");
        ppvi->GateAlarms();
        TraceMessage("ppvi->GateAlarms(slot)");
        ppvi->GateAlarms(slot);
        TraceMessage("ppvi->GateAlarms(slot, channel)");
        ppvi->GateAlarms(slot, channel);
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
        ppvi->SetVoltage(slot, channel, 4.0, PPVI_RANGE_AUTO, 22000.0);
        TraceMessage ("GateOn");
        ppvi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        ppvi->SetVoltage(slot, channel, 4.0, PPVI_RANGE_AUTO, PPVI_BAND_DEFAULT);
        TraceMessage ("Fast");
        ppvi->SetVoltage(slot, channel, 4.5, PPVI_RANGE_AUTO, PPVI_BAND_DEFAULT);
        TraceMessage ("Slow");
        ppvi->SetVoltage(slot, channel, 6.0, PPVI_RANGE_AUTO, 5300.0);
        TraceMessage ("GateOff");
        ppvi->GateOff (slot, channel);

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
        ppvi->SetCurrent(slot, channel, 0.4, PPVI_RANGE_AUTO, 22000.0);
        TraceMessage ("GateOn");
        ppvi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        ppvi->SetCurrent(slot, channel, 0.4, PPVI_RANGE_AUTO, PPVI_BAND_DEFAULT);
        TraceMessage ("Fast");
        ppvi->SetCurrent(slot, channel, 0.45, PPVI_RANGE_AUTO, PPVI_BAND_DEFAULT);
        TraceMessage ("Slow");
        ppvi->SetCurrent(slot, channel, 0.6, PPVI_RANGE_AUTO, PPVI_BAND_DEFAULT);
        TraceMessage ("GateOff");
        ppvi->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

