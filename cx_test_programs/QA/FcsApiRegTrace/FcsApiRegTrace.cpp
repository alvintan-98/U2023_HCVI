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
#include "FcsApiRegTrace.h"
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
            if (fcs->IsFcs(i))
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
        sprintf (message, "Slot not specified, using first FCS board found in slot %d.", slot);
        TraceMessage(message);
    }
    if (fcs->IsFcs(slot))
        return slot;
    sprintf (message, "Slot %d is not an FCS board.", slot);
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
        TraceMessage("fcs->BoardInit(slot)");
        fcs->BoardInit(slot);    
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
        TraceMessage("fcs->GateOn  (slot)");
	    fcs->GateOn  (slot);
        TraceMessage("fcs->GateOff (slot)");
	    fcs->GateOff (slot);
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
        if (fcs->IsFcs(slot))
            if (channel > FCS_PINS)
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

extern "C" TESTAPP_API void ForceCurrent() 
{   //Test Program Start 
    // Start writing your test program here.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFF);
        UINT channel = GetChannelNumber(slot);

        TraceMessage("fcs->Connect (slot, channel, FCS_LOCAL, FCS_GATE_SWITCH)");
        fcs->Connect (slot, channel, FCS_LOCAL, FCS_GATE_SWITCH);

        TraceMessage("fcs->GateOn (slot, channel)");
        fcs->GateOn (slot, channel);
    
        TraceMessage("fcs->SetCurrent(slot, channel, 15.0, FCS_RANGE_AUTO)");
        fcs->SetCurrent(slot, channel, 15.0, FCS_RANGE_AUTO);

        TraceMessage("fcs->SetCurrent(slot, channel, 4.0, FCS_RANGE_AUTO)");
        fcs->SetCurrent(slot, channel, 4.0, FCS_RANGE_AUTO);

        TraceMessage("fcs->Disconnect(slot, channel)");
        fcs->Disconnect(slot, channel);
    
        TraceMessage("fcs->GateOff (slot, channel)");
        fcs->GateOff (slot, channel);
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

        TraceMessage("fcs->Connect (slot, channel, FCS_LOCAL, FCS_GATE_SWITCH)");
        fcs->Connect (slot, channel, FCS_LOCAL, FCS_GATE_SWITCH);

//        fcs->SetMeasureGain     (slot, channel, FCS_RANGES range, double gain)  ;
//        fcs->SetMeasureOffset   (slot, channel, FCS_RANGES range, double offset);

        TraceMessage("fcs->SetMeasure(slot, channel, FCS_MODE_VOLTAGE, FCS_RANGE_10V)");
        fcs->SetMeasure(slot, channel, FCS_MODE_VOLTAGE, FCS_RANGE_10V);

        TraceMessage("fcs->MeasureSetup(slot, channel, FCS_INTERNAL, 20, 1 us, SYNCBUS_LINE_1)");
        fcs->MeasureSetup(slot, channel, FCS_INTERNAL, 20, 1 us, SYNCBUS_LINE_1);
    
        TraceMessage("fcs->ReadMeasured(slot, channel, values);");
        fcs->ReadMeasured(slot, values);

        TraceMessage("fcs->MeasureVoltage(slot, 1, FCS_RANGE_10V)");
        fcs->MeasureVoltage(slot, 1, FCS_RANGE_10V);
    
        TraceMessage("fcs->Disconnect(slot, channel)");
        fcs->Disconnect(slot, channel);
        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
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

        TraceMessage("fcs->PulseSetup(slot, channel, 31  ns, FCS_CPU, FCS_EDGE,  SYNCBUS_LINE_1)");
        fcs->PulseSetup(slot, channel, 31  ns, FCS_CPU, FCS_EDGE,  SYNCBUS_LINE_1);
        TraceMessage("fcs->PulseSetup(slot, channel, 100 ms, FCS_CPU, FCS_LEVEL, SYNCBUS_LINE_1)");
        fcs->PulseSetup(slot, channel, 100 ms, FCS_CPU, FCS_LEVEL, SYNCBUS_LINE_1);
        TraceMessage("fcs->PulseSetup(slot, channel, 259 ms, FCS_CPU, FCS_EDGE,  SYNCBUS_LINE_1)");
        fcs->PulseSetup(slot, channel, 250 ms, FCS_CPU, FCS_EDGE,  SYNCBUS_LINE_1);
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
        TraceMessage("fcs->SetPowerRails(slot, channel, FCS_RAIL_40V, FCS_RAIL_40V)");
                      fcs->SetPowerRails(slot, channel, FCS_RAIL_40V, FCS_RAIL_40V);
        TraceMessage("fcs->SetPowerRails(slot, channel, FCS_RAIL_40V, FCS_RAIL_100V)");
                      fcs->SetPowerRails(slot, channel, FCS_RAIL_40V, FCS_RAIL_100V);
        TraceMessage("fcs->SetPowerRails(slot, channel, FCS_RAIL_100V, FCS_RAIL_40V)");
                      fcs->SetPowerRails(slot, channel, FCS_RAIL_100V, FCS_RAIL_40V);
        TraceMessage("fcs->SetPowerRails(slot, channel, FCS_RAIL_100V, FCS_RAIL_100V)");
                      fcs->SetPowerRails(slot, channel, FCS_RAIL_100V, FCS_RAIL_100V);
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

        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_FORCE_NEG)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_FORCE_NEG);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_FORCE_NEG)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_FORCE_NEG);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_FORCE_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_FORCE_POS);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_FORCE_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_FORCE_POS);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_OUTPUT)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_OUTPUT);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_OUTPUT)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_OUTPUT);
        
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_MEASURE_SENSE)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_MEASURE_SENSE);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_MEASURE_SENSE)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_MEASURE_SENSE);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_DIAG_SENSE)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_DIAG_SENSE);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_DIAG_SENSE)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_DIAG_SENSE);
    
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_CLEAN)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_CLEAN);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_CLEAN)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_CLEAN);
    
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE,  FCS_RELAY_CALIBRATION_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE,  FCS_RELAY_CALIBRATION_POS);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN, FCS_RELAY_CALIBRATION_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN, FCS_RELAY_CALIBRATION_POS);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE,  FCS_RELAY_CALIBRATION_NEG)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE,  FCS_RELAY_CALIBRATION_NEG);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN, FCS_RELAY_CALIBRATION_NEG)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN, FCS_RELAY_CALIBRATION_NEG);

        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_GROUND_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_CLOSE, FCS_RELAY_GROUND_POS);
        TraceMessage("fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_GROUND_POS)");
        fcs->SetRelays(slot, channel, FCS_RELAY_OPEN,  FCS_RELAY_GROUND_POS);

        // Board relays
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_FORCEH)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_FORCEH);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_FORCEH)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_FORCEH);

        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_FORCEL)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_FORCEL);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_FORCEL)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_FORCEL);

        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_SENSEH)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_SENSEH);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_SENSEH)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_SENSEH);

        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_SENSEL)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_SENSEL);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_SENSEL)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_SENSEL);

        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_ANLG1)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_CALR_ANLG1);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_ANLG1)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_CALR_ANLG1);

        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_P3_OHM_SHORT)");
        fcs->SetCalRelays(slot, FCS_RELAY_CLOSE, FCS_RELAY_P3_OHM_SHORT);
        TraceMessage("fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_P3_OHM_SHORT)");
        fcs->SetCalRelays(slot, FCS_RELAY_OPEN,  FCS_RELAY_P3_OHM_SHORT);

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

        TraceMessage("fcs->ClearOverDriveAlarms ()");
        fcs->ClearOverDriveAlarms ();
        TraceMessage("fcs->ClearOverDriveAlarms (slot)");
        fcs->ClearOverDriveAlarms (slot);
    
        TraceMessage("fcs->ClearGateAlarms ()");
        fcs->ClearGateAlarms();
        TraceMessage("fcs->ClearGateAlarms (slot)");
        fcs->ClearGateAlarms(slot);
    
        TraceMessage("fcs->OverDriveAlarms()");
        fcs->OverDriveAlarms(); 
        TraceMessage("fcs->OverDriveAlarms(slot)");
        fcs->OverDriveAlarms(slot);
        TraceMessage("fcs->OverDriveAlarms(slot, channel)");
    	fcs->OverDriveAlarms(slot, channel);
    
        TraceMessage("fcs->UnderCurrentAlarms()");
        fcs->UnderCurrentAlarms(); 
        TraceMessage("fcs->UnderCurrentAlarms(slot)");
        fcs->UnderCurrentAlarms(slot);
        TraceMessage("fcs->UnderCurrentAlarms(slot, channel)");
    	fcs->UnderCurrentAlarms(slot, channel);
    
        TraceMessage("fcs->GateAlarms()");
        fcs->GateAlarms();
        TraceMessage("fcs->GateAlarms(slot)");
        fcs->GateAlarms(slot);
        TraceMessage("fcs->GateAlarms(slot, channel)");
        fcs->GateAlarms(slot, channel);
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
        fcs->SetCurrent(slot, channel, 4.0, FCS_RANGE_AUTO);
        TraceMessage ("GateOn");
        fcs->GateOn  (slot, channel);
        TraceMessage ("Fast");
        fcs->SetCurrent(slot, channel, 4.0, FCS_RANGE_AUTO);
        TraceMessage ("Fast");
        fcs->SetCurrent(slot, channel, 4.5, FCS_RANGE_AUTO);
        TraceMessage ("Slow");
        fcs->SetCurrent(slot, channel, 7.0, FCS_RANGE_AUTO);
        TraceMessage ("GateOff");
        fcs->GateOff (slot, channel);

        tester->TraceMode(TRACE_MODE_IMMEDIATE, 0xFFFE);
    }
}

