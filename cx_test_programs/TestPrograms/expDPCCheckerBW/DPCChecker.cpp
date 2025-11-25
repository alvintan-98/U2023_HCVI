/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// DPCChecker program file.
// 
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "DPCChecker.h"
#include "CheckDPC.h"
#include "DpcExtern.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// StiFlashHeader eeprom; ???
UINT GetSlotNumber ();

DWORD procId;			// needed to connect to the plotter
UINT g_ccvStatus = CCV_ABORTED;
UINT g_firstBoardSlot = 0;
unsigned long * abortFlag = NULL;


#ifdef WIN32
extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{	// Executed once when this Program is loaded.

	testExec = testExecutive;	// Do not remove this line.
	procId = GetCurrentProcessId(); 	// needed to connect to the plotter
	tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void UnLoadTest() 
{	// Executed when this Program is unloaded.
	delete tester;
}
#endif

extern "C" TESTAPP_API void InitializeTest() 
{	// Executed before RunTest.
	// Find the first DPC board and store slot number

	for (int i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
		if (! g_firstBoardSlot)
			if (dpc->IsDpc(i))
				g_firstBoardSlot = i;
	ddp->Init();
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{	// Test Head board checker code goes here.
	BOOL	status = FALSE;

	status = CheckDPC( slot );
	return status;
}

extern "C" TESTAPP_API void RunTest() 
{	// Main Test Program Start 

	if (g_firstBoardSlot)
		CheckCalVerify(g_firstBoardSlot, CHECKER);

}

extern "C" TESTAPP_API BOOL EndTest() 
{	// Executed when RunTest ends
	meterMan->BoxClear(METER_BOX);
	return !g_test_failed;
}

#ifndef WIN32
DRIVER_API int DpcChecker(int slot, VERIFY_TYPE type, unsigned long * abort_flag)
{
	return UnixEntry(slot, type, abort_flag);
}
#endif

// Test Sequence
// Utilities
UINT GetSlotNumber ()
{
  int	i;
  UINT	slot = 0;

    slot = tester->GetGParmInt("Slot");
    if (slot < 2) {
		for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
			if (dpc->IsDpc(i)) {
				slot = i;
				break;
			}
    }
	if (dpc->IsDpc(slot))
		return slot;
	else
		return 0;
}

// Test Shells
extern "C" TESTAPP_API void InitializeChecker()
{
    // This function is called when Test Sequence is executed
  const char *	serial_number;
  const char *	part_number;
  const char *	version_number;
  const char *	board_revision;
  int			i;
  UINT			slot;

  StiFlashHeader eeprom;

	slot = GetSlotNumber();
	if (!dpc->IsDpc(slot)) {
		tester->DLog (0, "DPC Checker", "Board NOT Found, ABORT");
		slot = 0;
		return;
	}
	ddp->Reset();
	g_test_failed = false;		
	if (tester->GetModeVarBool (FACTORY_TEST_MODE))
		tester->DLogMode(DLOG_MODE_IMMEDIATE);
	if (ddp->ReadEEPromHeader(slot,eeprom) == STISTATUS_ERROR) {
		tester->SetFailed();
		serial_number	= "xxxxxxxx";
		part_number		= "xxx-xxxx";
		version_number	= "xx";
		board_revision	= "xx";
	}
	else {
		serial_number	= eeprom.GetSerialNumber();
		part_number		= eeprom.GetPartNumber();
		version_number	= eeprom.GetBoardVersion();
		board_revision	= eeprom.GetBoardRevision();
	}
	tester->DLog (0,"DPC Checker Board S/N",serial_number);
	tester->DLog (0,"DPC Checker Board P/N",part_number);
	tester->DLog (0,"DPC Checker Board V/N",version_number);
	tester->DLog (0,"DPC Checker Board Brd.Rev.",board_revision);
	tester->DLog (0,"DPC Checker Rev.",DPCCHECKERREVISION);
	ddp->MapPinCard(1, slot);
	for (i = 0; i < 16;i++)
		ddp->MapDUTPin (i+1, slot, i+1);
	StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
	dpcBoard.SetCalibrated(CCV_NOT_RUN);
	ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);
	if (tester->GetGParmInt("MaxErrors") != tester->GetModeVarInt("MaxErrors"))
		gMaxErrors = tester->GetModeVarInt("MaxErrors");
	else
		gMaxErrors = tester->GetGParmInt("MaxErrors");
	if (tester->GetGParmFloat("Master_Clock_Freq") != tester->GetModeVarFloat("Master_Clock_Freq"))
		MCLK_FREQ = tester->GetModeVarFloat ("Master_Clock_Freq");
	else
		MCLK_FREQ = tester->GetGParmFloat ("Master_Clock_Freq");
}

extern "C" TESTAPP_API void DPCIDtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCIDtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCIDtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCIDtest FAILED");
}

extern "C" TESTAPP_API void DPCIdeepromtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCIdeepromtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCIdeepromtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCIdeepromtest FAILED");
}

extern "C" TESTAPP_API void DPCRegistertest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCRegistertest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCRegistertest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCRegistertest FAILED");
}

extern "C" TESTAPP_API void DPCThermtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCThermtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCThermtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCThermtest FAILED");
}

extern "C" TESTAPP_API void DPCMemorytest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCMemorytest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCMemorytest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCMemorytest FAILED");
}

extern "C" TESTAPP_API void DPCPMUtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCPMUtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCPMUtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCPMUtest FAILED");
}

extern "C" TESTAPP_API void DPCPinDrivetest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCPinDrivetest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCPinDrivetest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCPinDrivetest FAILED");
}

extern "C" TESTAPP_API void DPCPinComptest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCPinComptest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCPinComptest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCPinComptest FAILED");
}

extern "C" TESTAPP_API void DPCPinLoadtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCPinLoadtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCPinLoadtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCPinLoadtest FAILED");
}

extern "C" TESTAPP_API void DPCDLLVolttest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCDLLVolttest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCDLLVolttest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCDLLVolttest FAILED");
}

extern "C" TESTAPP_API void DPCTMUtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCTMUtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCTMUtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCTMUtest FAILED");
}

extern "C" TESTAPP_API void DPCSynctest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCSynctest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCSynctest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCSynctest FAILED");
}

extern "C" TESTAPP_API void DPCSvmlvmtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCSvmlvmtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCSvmlvmtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCSvmlvmtest FAILED");
}

extern "C" TESTAPP_API void DPCFormattest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCFormattest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCFormattest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCFormattest FAILED");
}

extern "C" TESTAPP_API void DPCBurstcomptest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCBurstcomptest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCBurstcomptest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCBurstcomptest FAILED");
}

extern "C" TESTAPP_API void DPCTsettest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCTsettest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCTsettest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCTsettest FAILED");
}

extern "C" TESTAPP_API void DPCC0test() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCC0test (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCC0test PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCC0test FAILED");
}

extern "C" TESTAPP_API void DPCSendtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCSendtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCSendtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCSendtest FAILED");
}

extern "C" TESTAPP_API void DPCReceivetest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCReceivetest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCReceivetest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCReceivetest FAILED");
}

extern "C" TESTAPP_API void DPCEdgeplacetest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCEdgeplacetest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCEdgeplacetest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCEdgeplacetest FAILED");
}

extern "C" TESTAPP_API void DPCMultiplextest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCMultiplextest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCMultiplextest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCMultiplextest FAILED");
}

extern "C" TESTAPP_API void DPCARECtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCARECtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCARECtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCARECtest FAILED");
}

extern "C" TESTAPP_API void DPCMatchtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCMatchtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCMatchtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCMatchtest FAILED");
}

extern "C" TESTAPP_API void DPCAtspeedtest() 
{
  UINT	slot;
  int	test_num = 13000;
  BOOL	status;

	slot = GetSlotNumber ();

	status = DPCAtspeedtest (slot, test_num);
	if (status)
		tester->DLog (test_num,"DPC Checker","DPCAtspeedtest PASSED");
	else
		tester->DLog (test_num,"DPC Checker","DPCAtspeedtest FAILED");
}

