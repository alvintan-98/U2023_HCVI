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
#include "SequencerTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
//    tester->AbortSequence();
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
//    tester->ClearSequencer();
    delete tester;
}

extern "C" TESTAPP_API void ViSetMeasure() 
{   //Test Program Start 
    // Start writing your test program here.
    double voltages[100];
    int slot = GetParmInt("Slot");
	double measureTime = GetParmFloat("MeasureTime");
    ovi->GateOn(slot);
    if (! tester->SequenceLoaded("Vi"))
    {
    	tester->StartSequenceRecording("Vi");
        ovi->SetVoltage(slot, 1, 0.0, 0.0003, -0.0003);
    	tester->SequenceWait(measureTime);
        ovi->MeasureSetup(slot, 1, VI_MODE_VOLTAGE, VI_INTERNAL, 1, 0, SYNCBUS_LINE_1);
	    for (int i = -16 ; i <= 16 ; i++)
    	{
	        ovi->SetVoltage(slot, 1, i, 0.0003, -0.0003);
    		tester->SequenceWait(measureTime);
            ovi->MeasureIntoFifo(slot);
    	}
	    if (GetParmBool("GenerateTimeout"))
    	{
	    	tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);
    		tester->WaitForExternalTrigger(SEQ_TRIGGER_3, 0.5);
    	}
	    for (i = 15 ; i >= -16 ; i--)
    	{
	    	ovi->SetVoltage(slot, 1, i, 0.0003, -0.0003);
    		tester->SequenceWait(measureTime);
            ovi->MeasureIntoFifo(slot);
	    }
    	UINT handle = tester->EndSequenceRecording();
    }
    ovi->GateOff(slot);
    sba->ConnectDVMVoltage(CAGE_1);
    ovi->ConnectLocalGroundSense(slot, OVI_RELAY_CLOSE);
    ovi->SetRelays(slot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    ovi->GateOn(slot, 1);
	tester->StartSequence ("Vi");
	WaitmSec(100);
	if (GetParmBool("MakeAccessViolation"))
		sba->WriteRegister(2, 0, 0);
	tester->WaitForSequencer();
	WaitmSec(100);
    ovi->ReadMeasured(slot, voltages, 66);
	DLog(1, "Vi Sequence");
    for (int i = 0 ; i < 66 ; i++)
        DLog(2, "Vi Seqeunce Measures", voltages[i], U_V);
	WaitmSec(100);
	WaitmSec(100);
    ovi->GateOff(slot, 1);
    ovi->SetRelays(slot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    ovi->ConnectLocalGroundSense(slot, OVI_RELAY_OPEN);
    sba->DisconnectDVM();
}

extern "C" TESTAPP_API void PpviSetMeasure() 
{   //Test Program Start 
    double voltages[100];
    int slot = GetParmInt("Slot");
	double measureTime = GetParmFloat("MeasureTime");

    ppvi->SetIClamps(slot, 1, 20.0, -20.0, PPVI_RANGE_5MA);
    ppvi->SetVClamps(slot, 1, 20.0, -20.0);
	ppvi->GateOn(slot);
    if (! tester->SequenceLoaded("Ppvi"))
    {
    	tester->StartSequenceRecording("Ppvi");
        ppvi->SetMeasure(slot, 1, PPVI_MODE_VOLTAGE, PPVI_RANGE_25V);
        ppvi->MeasureSetup(slot, 1, PPVI_INTERNAL, 0, 0, SYNCBUS_LINE_1);
    	for (int i = -16 ; i <= 16 ; i++)
	    {
		    ppvi->SetVoltage(slot, 1, i, PPVI_RANGE_25V);
    		tester->SequenceWait(measureTime);
            ppvi->MeasureIntoFifo(slot);
    	}
	    for (i = 15 ; i >= -16 ; i--)
    	{
	    	ppvi->SetVoltage(slot, 1, i, PPVI_RANGE_25V);
		    tester->SequenceWait(measureTime);
            ppvi->MeasureIntoFifo(slot);
	    }
    	UINT handle = tester->EndSequenceRecording();
    }
	ppvi->GateOff(slot);
    sba->ConnectDVMVoltage(slot);
    ppvi->SetRelays(slot, 1, PPVI_RELAY_CLOSE, PPVI_RELAY_CALIBRATION);
//    ppvi->SetRelays(slot, 1, PPVI_RELAY_CLOSE, PPVI_RELAY_FORCE_CAL_LOW);
    ppvi->SetRelays(slot, 1, PPVI_RELAY_CLOSE, PPVI_RELAY_HF_TO_HS);
	ppvi->GateOn(slot);
	tester->StartSequence ("Ppvi");
	WaitmSec(100);
	tester->WaitForSequencer();
	WaitmSec(100);
    ppvi->ReadMeasured(slot, voltages, 65);
	DLog(1, "Ppvi Sequence");
    for (int i = 0 ; i < 65 ; i++)
        DLog(3, "Ppvi Seqeunce Measures", voltages[i], U_V);
	WaitmSec(100);
	WaitmSec(100);
    ppvi->SetRelays(slot, 1, PPVI_RELAY_OPEN, PPVI_RELAY_CALIBRATION);
 //   ppvi->SetRelays(slot, 1, PPVI_RELAY_OPEN, PPVI_RELAY_FORCE_CAL_LOW);
    ppvi->SetRelays(slot, 1, PPVI_RELAY_OPEN, PPVI_RELAY_HF_TO_HS);
    sba->DisconnectDVM();
	ppvi->GateOff(slot);
}

extern "C" TESTAPP_API void HvviSetMeasure() 
{   //Test Program Start 
    double voltages[100];
    int slot = GetParmInt("Slot");
	double measureTime = GetParmFloat("MeasureTime");

    hvvi->SetIClamps(slot, 1, 20.0, -20.0, HVVI_RANGE_5MA);
    hvvi->SetVClamps(slot, 1, 20.0, -20.0);
	hvvi->GateOn(slot);
    if (! tester->SequenceLoaded("Hvvi"))
    {
    	tester->StartSequenceRecording("Hvvi");
        hvvi->SetMeasure(slot, 1, HVVI_MODE_VOLTAGE, HVVI_RANGE_25V);
        hvvi->MeasureSetup(slot, 1, HVVI_INTERNAL, 0, 0, SYNCBUS_LINE_1);
    	for (int i = -16 ; i <= 16 ; i++)
	    {
		    hvvi->SetVoltage(slot, 1, i, HVVI_RANGE_25V);
    		tester->SequenceWait(measureTime);
            hvvi->MeasureIntoFifo(slot);
    	}
	    for (i = 15 ; i >= -16 ; i--)
    	{
	    	hvvi->SetVoltage(slot, 1, i, HVVI_RANGE_25V);
		    tester->SequenceWait(measureTime);
            hvvi->MeasureIntoFifo(slot);
	    }
    	UINT handle = tester->EndSequenceRecording();
    }
	hvvi->GateOff(slot);
    sba->ConnectDVMVoltage(slot);
    hvvi->SetRelays(slot, 1, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
    hvvi->ConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
	hvvi->GateOn(slot);
	tester->StartSequence ("Hvvi");
	WaitmSec(100);
	tester->WaitForSequencer();
	WaitmSec(100);
    hvvi->ReadMeasured(slot, voltages, 65);
	DLog(1, "Hvvi Sequence");
    for (int i = 0 ; i < 65 ; i++)
        DLog(3, "Hvvi Seqeunce Measures", voltages[i], U_V);
	WaitmSec(100);
	WaitmSec(100);
    hvvi->SetRelays(slot, 1, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
    hvvi->ConnectLocalGroundSense(slot, HVVI_RELAY_OPEN);
    sba->DisconnectDVM();
	hvvi->GateOff(slot);
}

extern "C" TESTAPP_API void EveryType2() 
{   //Test Program Start 
	tester->StartSequenceRecording      ("Type2");
    tester->StartSequenceTimer          (SEQ_TIMER_1, 0.3);
    tester->WaitForSequenceTimer        (SEQ_TIMER_1);
    tester->SequenceWait                (1 ms);
    tester->SetSequenceExternalTrigger  (SEQ_TRIGGER_1);
    tester->ResetSequenceExternalTrigger(SEQ_TRIGGER_1);
    tester->WaitForExternalTrigger      (SEQ_TRIGGER_1, 0.5);
	UINT handle = tester->EndSequenceRecording();
    // Start writing your test program here.
}

extern "C" TESTAPP_API void NoName() 
{   //Test Program Start 
    double voltages[100];
    int slot = GetParmInt("Slot");
	double measureTime = GetParmFloat("MeasureTime");
//    ovi->GateOn(slot);
    tester->StartSequenceRecording(NULL);
    ovi->SetVoltage(slot, 1, 0.0, 0.0003, -0.0003);
    tester->SequenceWait(measureTime);
    ovi->MeasureSetup(slot, 1, VI_MODE_VOLTAGE, VI_INTERNAL, 1, 0, SYNCBUS_LINE_1);
	for (int i = -16 ; i <= 16 ; i++)
    {
	    ovi->SetVoltage(slot, 1, i, 0.0003, -0.0003);
    	tester->SequenceWait(measureTime);
        ovi->MeasureIntoFifo(slot);
    }
	for (i = 15 ; i >= -16 ; i--)
    {
		ovi->SetVoltage(slot, 1, i, 0.0003, -0.0003);
    	tester->SequenceWait(measureTime);
        ovi->MeasureIntoFifo(slot);
	}
    UINT handle = tester->EndSequenceRecording();
//    ovi->GateOff(slot);
    sba->ConnectDVMVoltage(slot);
    ovi->ConnectLocalGroundSense(slot, OVI_RELAY_CLOSE);
    ovi->SetRelays(slot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
//    ovi->GateOn(slot, 1);
	tester->StartSequence (handle);
	WaitmSec(100);
	tester->WaitForSequencer();
	WaitmSec(100);
    ovi->ReadMeasured(slot, voltages, 66);
	DLog(1, "Vi Sequence");
    for (i = 0 ; i < 66 ; i++)
        DLog(2, "Vi Seqeunce Measures", voltages[i], U_V);
	WaitmSec(100);
	WaitmSec(100);
    ovi->GateOff(slot, 1);
    ovi->SetRelays(slot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    ovi->ConnectLocalGroundSense(slot, OVI_RELAY_OPEN);
    sba->DisconnectDVM();
}

extern "C" TESTAPP_API void MixedMeasure() 
{   //Test Program Start 
    // Start writing your test program here.
    double voltages[100];
    int oviSlot = GetParmInt("OviSlot");
    int ppviSlot = GetParmInt("PpviSlot");
	double measureTime = GetParmFloat("MeasureTime");
    ovi->GateOn(oviSlot);
    ppvi->SetIClamps(ppviSlot, 1, 20.0, -20.0, PPVI_RANGE_5MA);
    ppvi->SetVClamps(ppviSlot, 1, 20.0, -20.0);
	ppvi->GateOn(ppviSlot);

    if (! tester->SequenceLoaded("PpviAndVi"))
    {
    	tester->StartSequenceRecording("PpviAndVi");
        ovi->SetVoltage(oviSlot, 1, 0.0, 0.0003, -0.0003);
    	tester->SequenceWait(measureTime);
        ovi->MeasureSetup(oviSlot, 1, VI_MODE_VOLTAGE, VI_INTERNAL, 1, 0, SYNCBUS_LINE_1);
        ppvi->SetMeasure(ppviSlot, 1, PPVI_MODE_VOLTAGE, PPVI_RANGE_25V);
        ppvi->MeasureSetup(ppviSlot, 1, PPVI_INTERNAL, 0, 0, SYNCBUS_LINE_1);
	    for (int i = -16 ; i <= 16 ; i++)
    	{
	        ovi->SetVoltage(oviSlot, 1, i, 0.0003, -0.0003);
	    	ppvi->SetVoltage(ppviSlot, 1, i, PPVI_RANGE_25V);
    		tester->SequenceWait(measureTime);
            ovi->MeasureIntoFifo(oviSlot);
            ppvi->MeasureIntoFifo(ppviSlot);
    	}
	    for (i = 15 ; i >= -16 ; i--)
    	{
	    	ovi->SetVoltage(oviSlot, 1, i, 0.0003, -0.0003);
	    	ppvi->SetVoltage(ppviSlot, 1, i, PPVI_RANGE_25V);
    		tester->SequenceWait(measureTime);
            ovi->MeasureIntoFifo(oviSlot);
            ppvi->MeasureIntoFifo(ppviSlot);
	    }
    	UINT handle = tester->EndSequenceRecording();
    }

	ppvi->GateOff(ppviSlot);
    ovi->GateOff(oviSlot);

    sba->ConnectDVMVoltage(oviSlot);
    ovi->ConnectLocalGroundSense(oviSlot, OVI_RELAY_CLOSE);
    ovi->SetRelays(oviSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
    ovi->GateOn(oviSlot, 1);
	ppvi->GateOn(ppviSlot);
	tester->StartSequence ("PpviAndVi");
	WaitmSec(100);
	tester->WaitForSequencer();
	WaitmSec(100);
	ppvi->GateOff(ppviSlot);
    ovi->GateOff(oviSlot, 1);
	WaitmSec(100);
    ovi->SetRelays(oviSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
    ovi->ConnectLocalGroundSense(oviSlot, OVI_RELAY_OPEN);
    sba->DisconnectDVM();

    ovi->ReadMeasured(oviSlot, voltages, 66);
	DLog(1, "Vi Sequence");
    for (int i = 0 ; i < 66 ; i++)
        DLog(2, "Vi Seqeunce Measures", voltages[i], U_V);

    ppvi->ReadMeasured(ppviSlot, voltages, 65);
	DLog(1, "Ppvi Sequence");
    for (i = 0 ; i < 65 ; i++)
        DLog(3, "Ppvi Seqeunce Measures", voltages[i], U_V);
}

extern "C" TESTAPP_API void ClearSeq() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	tester->ClearSequencer();
}

