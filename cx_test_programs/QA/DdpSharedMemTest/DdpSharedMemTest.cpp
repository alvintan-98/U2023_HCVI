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
#include "DdpSharedMemTest.h"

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
	unsigned short send_data [64];
	unsigned short rec_data [64];
	unsigned short async_data [64];
	int i;

	for (i = 0; i < 64; i++)
		send_data[i] = i;

	for (i = 0; i < 64; i++)
		rec_data[i] = 0xFFFF - i;

	for (i = 0; i < 64; i++)
		async_data[i] = 0x100 + i;

	ddp->Init();

	ddp->MapPinCard(1, 10);
	ddp->MapPinCard(2, 12);

	int pin = 1;
	int slot = 10;
	int chan;
	for (chan = 1; chan <= 16; chan++)
		ddp->MapDUTPin(pin++, slot, chan); 
	slot = 12;
	for (chan = 1; chan <= 16; chan++)
		ddp->MapDUTPin(pin++, slot, chan); 

	char buff[128];
	GetFilePath("test1.do", buff);

	ddp->PatternLoad(buff);
	ddp->PatternLoad("test2.do");
	ddp->PatternLoad("test3.do");

	ddp->PatternCurrent("test2.do");

	ddp->AcquireWaveformMap(1, "acquire1", 32, 10, DDP_SERIAL_LSB);
	ddp->AcquireWaveformMap(1, "acquire2", 64, 12, DDP_SERIAL_MSB);
	ddp->AcquireWaveformMap(2, "acquire2", 64, 12, DDP_SERIAL_MSB);

	ddp->SendWaveformMap(1, "send1", 32, 10, DDP_SERIAL_LSB);
	ddp->SendWaveformMap(1, "send2", 64, 12, DDP_SERIAL_MSB);
	ddp->SendWaveformMap(2, "send2", 64, 12, DDP_SERIAL_MSB);

	ddp->AsyncReceiveWaveformMap(1, "async1", 32);
	ddp->AsyncReceiveWaveformMap(1, "async2", 64);
	ddp->AsyncReceiveWaveformMap(2, "async2", 64);

	ddp->SendLoad("send1", send_data);
	ddp->SendLoad("send2", send_data);

	ddp->AcquireLoad("acquire1", rec_data);
	ddp->AcquireLoad("acquire2", rec_data);

	ddp->AsyncReceiveLoad("async1", async_data);
	ddp->AsyncReceiveLoad("async2", async_data);

	ddp->SendEnable("send2");
	ddp->SendEnable("send1");

	ddp->AcquireEnable("acquire2", "1");
	ddp->AcquireEnable("acquire1", "16");

	ddp->AsyncReceiveEnable("async2", "1..15", DDP_ASYNC_TRIG_PATTERN);
	ddp->AsyncReceiveEnable("async1", "1..15", DDP_ASYNC_TRIG_PATTERN);

	ddp->BurstEnable();

	ddp->SendWaveformUnmap("send1");
	ddp->AcquireWaveformUnmap("acquire2");

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

