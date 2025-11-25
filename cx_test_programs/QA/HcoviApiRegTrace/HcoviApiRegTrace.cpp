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
#include "HcoviApiRegTrace.h"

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
            if (hcovi->IsHcovi(i))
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
        sprintf (message, "Slot not specified, using first HCOVI board found in slot %d.", slot);
        TraceMessage(message);
    }
    if (hcovi->IsHcovi(slot))
        return slot;
    sprintf (message, "Slot %d is not an HCOVI board.", slot);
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
        TraceMessage("hcovi->BoardInit(slot)");
        hcovi->BoardInit(slot);    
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
        TraceMessage("hcovi->GateOn  (slot)");
	    hcovi->GateOn  (slot);
        TraceMessage("hcovi->GateOff (slot)");
	    hcovi->GateOff (slot);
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
        if (hcovi->IsHcovi(slot))
            if (channel > HCOVI_PINS)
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

        TraceMessage("hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH)");
        hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);

        TraceMessage("hcovi->GateOn (slot, channel)");
        hcovi->GateOn (slot, channel);
    
        TraceMessage("hcovi->SetVoltage(slot, channel, 5.5, 3 uA, -3 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO)");
        hcovi->SetVoltage(slot, channel, -3.5, 3 uA, -3 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);

        TraceMessage("hcovi->Disconnect(slot, channel)");
        hcovi->Disconnect(slot, channel);
    
        TraceMessage("hcovi->GateOff (slot, channel)");
        hcovi->GateOff (slot, channel);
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

        TraceMessage("hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH)");
        hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);

        TraceMessage("hcovi->GateOn (slot, channel)");
        hcovi->GateOn (slot, channel);
    
        TraceMessage("hcovi->SetCurrent(slot, channel, 0.49, 50.0, -50.0, HCOVI_RANGE_AUTOHCOVI_RANGE_AUTO)");
        hcovi->SetCurrent(slot, channel, 0.49, 5.0, -5.0, HCOVI_RANGE_AUTO);

        TraceMessage("hcovi->Disconnect(slot, channel)");
        hcovi->Disconnect(slot, channel);
    
        TraceMessage("hcovi->GateOff (slot, channel)");
        hcovi->GateOff (slot, channel);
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

        TraceMessage("hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH)");
        hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);

        TraceMessage("hcovi->SetMeasure(slot, channel, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_1V)");
        hcovi->SetMeasure(slot, channel, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_1V);

        TraceMessage("hcovi->SetVoltage(slot, channel, 5.5, HCOVI_RANGE_AUTO)");
        hcovi->SetVoltage(slot, channel, 5.5, 40.003, -40.003, HCOVI_RANGE_AUTO);

        TraceMessage("hcovi->MeasureSetup(slot, channel, HCOVI_INTERNAL, 20, 10 us, SYNCBUS_LINE_1)");
        hcovi->MeasureSetup(slot, channel, HCOVI_INTERNAL, 20, 10 us, SYNCBUS_LINE_1);
    
        TraceMessage("hcovi->ReadMeasured(slot, channel, values);");
        hcovi->ReadMeasured(slot, values);

        TraceMessage("hcovi->MeasureDifferential(slot, 2, 3, HCOVI_RANGE_8V)");
        hcovi->MeasureDifferential(slot, 2, 3, HCOVI_RANGE_8V);
    
        TraceMessage("hcovi->Disconnect(slot, channel)");
        hcovi->Disconnect(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void MeasureCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        double values[4096];

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH)");
        hcovi->Connect (slot, channel, HCOVI_REMOTE, HCOVI_GATE_SWITCH);

        TraceMessage("hcovi->SetMeasure(slot, channel, HCOVI_MODE_CURRENT, HCOVI_RANGE_1V)");
        hcovi->SetMeasure(slot, channel, HCOVI_MODE_CURRENT, HCOVI_RANGE_1V);

        TraceMessage("hcovi->SetCurrent(slot, channel, 0.025, HCOVI_RANGE_AUTO)");
        hcovi->SetCurrent(slot, channel, 0.025, 40.003, -40.003, HCOVI_RANGE_AUTO);

        TraceMessage("hcovi->MeasureSetup(slot, channel, HCOVI_INTERNAL, 20, 10 us, SYNCBUS_LINE_1)");
        hcovi->MeasureSetup(slot, channel, HCOVI_INTERNAL, 20, 10 us, SYNCBUS_LINE_1);
    
        TraceMessage("hcovi->ReadMeasured(slot, channel, values);");
        hcovi->ReadMeasured(slot, values);

        TraceMessage("hcovi->Disconnect(slot, channel)");
        hcovi->Disconnect(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

extern "C" TESTAPP_API void Compensation() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);
        TraceMessage("hcovi->SetCompensation(slot, 1, HCOVI_COMP_GAIN_X4, TRUE, HCOVI_COMP_TIME_940US);");
        hcovi->SetCompensation(slot, 1, HCOVI_COMP_GAIN1_X4, HCOVI_COMP_GAIN2_X5, HCOVI_COMP_TIME_500US);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}


UINT slaves[8] = {3, 4, 5, 6, 7, 0, 0, 0};
UINT eSlaves[8] = {2, 8, 0, 0, 0, 0, 0, 0};
extern "C" TESTAPP_API void Parallel() 
{   //Test Program Start 
    // Start writing your test program here.
//--- Gate control  -------------------------
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("hcovi->SetParallel(slot, 1, slaves, 5, TRUE);");
        hcovi->SetParallel(slot, 1, slaves, 5, TRUE);

        TraceMessage("hcovi->SetSlaveBus  (slot, HCOVI_PARALLEL_BUS3);");
        hcovi->SetSlaveBus  (slot, HCOVI_PARALLEL_BUS3);
        TraceMessage("hcovi->SetMasterBus (slot + 1, HCOVI_PARALLEL_BUS3);");
        hcovi->SetMasterBus (slot + 1, HCOVI_PARALLEL_BUS3);
        TraceMessage("hcovi->SetExternalSlave(slot, eSlaves, 2, TRUE);");
        hcovi->SetExternalSlave(slot, eSlaves, 2, TRUE);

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

        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_FORCE);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_FORCE)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_FORCE);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_SENSE);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_SENSE)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_SENSE);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_OUTPUT)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_OUTPUT);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_OUTPUT)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_OUTPUT);
        
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
        TraceMessage("hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION)");
        hcovi->SetRelays(slot, channel, HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
    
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

        TraceMessage("hcovi->ClearClampAlarms ()");
        hcovi->ClearClampAlarms ();
        TraceMessage("hcovi->ClearClampAlarms (slot)");
        hcovi->ClearClampAlarms (slot);
    
//        TraceMessage("hcovi->ClearGateAlarms ()");
//        hcovi->ClearGateAlarms();
//        TraceMessage("hcovi->ClearGateAlarms (slot)");
//        hcovi->ClearGateAlarms(slot);
    
        TraceMessage("hcovi->ClampAlarms()");
        hcovi->ClampAlarms(); 
        TraceMessage("hcovi->ClampAlarms(slot)");
        hcovi->ClampAlarms(slot);
        TraceMessage("hcovi->ClampAlarms(slot, channel)");
    	hcovi->ClampAlarms(slot, channel);
    
//        TraceMessage("hcovi->GateAlarms()");
//        hcovi->GateAlarms();
//        TraceMessage("hcovi->GateAlarms(slot)");
//        hcovi->GateAlarms(slot);
//        TraceMessage("hcovi->GateAlarms(slot, channel)");
//        hcovi->GateAlarms(slot, channel);
//        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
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
        hcovi->SetVoltage(slot, channel, 4.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        TraceMessage ("GateOn");
        hcovi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        hcovi->SetVoltage(slot, channel, 0.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        hcovi->SetVoltage(slot, channel, 1.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        hcovi->SetVoltage(slot, channel, 2.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        hcovi->SetVoltage(slot, channel, 3.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        hcovi->SetVoltage(slot, channel, 4.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        TraceMessage ("Fast");
        hcovi->SetVoltage(slot, channel, 3.5, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        TraceMessage ("Slow");
        hcovi->SetVoltage(slot, channel, 6.0, 300 uA, -300 uA, HCOVI_RANGE_AUTO, HCOVI_RANGE_AUTO);
        TraceMessage ("GateOff");
        hcovi->GateOff (slot, channel);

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
        hcovi->SetCurrent(slot, channel, 0.04, 2.0, -2.0, HCOVI_RANGE_AUTO);
        TraceMessage ("GateOn");
        hcovi->GateOn  (slot, channel);
        TraceMessage ("Fast");
        hcovi->SetCurrent(slot, channel, 0.04, 2.0, -2.0, HCOVI_RANGE_AUTO);
        TraceMessage ("Fast");
        hcovi->SetCurrent(slot, channel, 0.045, 2.0, -2.0, HCOVI_RANGE_AUTO);
        TraceMessage ("Slow");
        hcovi->SetCurrent(slot, channel, 0.4, 2.0, -2.0, HCOVI_RANGE_AUTO);
        TraceMessage ("GateOff");
        hcovi->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

