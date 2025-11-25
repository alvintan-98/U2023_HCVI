/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "ReadDigiPots.h"
#include "Rf16/Rf16IDriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
unsigned int RF16_SLOT, RF16_SlotMap[2];

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{
	StiRf16Board *board = rf16->GetBoard(RF16_SLOT_SBA);

	if ( rf16->GetBoard(RF16_SLOT_SBA) ) //SBA Slot 100
		RF16_SLOT = RF16_SLOT_SBA;
	else if ( rf16->GetBoard(RF16_SLOT_SSBA) ) //SSBA Slot 228
		RF16_SLOT = RF16_SLOT_SSBA;

	RF16_SlotMap[RF16_LEFT] = RF16_SLOT;
	RF16_SlotMap[RF16_RIGHT] = RF16_SLOT+1;
}

extern "C" TESTAPP_API void RunTest() 
{
	char tStr[256];

	for ( unsigned int portNum = 0;  portNum < 16;  portNum++ )
	{
		RF16_PORT port = static_cast<RF16_PORT>(portNum);	
		unsigned int slot = portNum%2 ? RF16_SlotMap[RF16_RIGHT] : RF16_SlotMap[RF16_LEFT];

		unsigned short potData[2];
		Rf16ReadPots( slot, port, &potData[0], &potData[1] );

		for ( unsigned int pot = 0;  pot < 2;  pot++ )
		{
			for ( unsigned int reg = 0;  reg < 2;  reg++ )
			{
				unsigned short val = Rf16ReadPotReg( slot, port, pot, reg );
				sprintf( tStr, "Port %d amplifier potentiometer %d register %d", port+1, pot+1, reg+1 );
				tester->DLog( AUTONUM, tStr, val, U_NULL );
			}

			sprintf( tStr, "Port %d amplifier potentiometer %d WCR", port+1, pot+1 );
			tester->DLog( AUTONUM, tStr, potData[pot], U_NULL );
		}
	}
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

