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
#include "AMXInterconnect.h"
#include "i_square_c.h"
#include "InventoryControl.h"
#include "PowerChecks.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

// support for I^2C from SBA need to change for load board CPLD which will drive I^2C

const int IIC_INSTRUMENT_SLOT= 0, 
			  SDA_PORT_ADDR=0x9,
			  SCL_PORT_ADDR=0x9,
			  SDA_BIT= 0x1,
			  SDA_IN_BIT=0x80,
			  SCL_BIT=0x02;

iic uilb;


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
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API void OVI_HVVI() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters
}

extern "C" TESTAPP_API void DPC_HVDP() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void PPVI() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void DSP_HI() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void DSP_LO() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void DSQ() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void SBA() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void Inventory_Load_board_and_backplane() 
{   // 
	int num_of_slots, num_of_backplanes, slot, cage, targetSlot;
	SYS_TYPE systemType= tester->GetSysType();
	instrumentToModule itm;
	char invString[256];
	bool badnessOfanyKind = false;

	uilb.set_medium(IIC_INSTRUMENT_SLOT, SDA_PORT_ADDR, SCL_PORT_ADDR, SDA_BIT, SDA_IN_BIT, SCL_BIT, .000001); // has to change to use DUT bus
	switch (systemType)
	{
		case SYS_CX: 
			num_of_slots = 21;
			num_of_backplanes = 1;
		break;
		case SYS_POKY:
			num_of_slots = 19;
			num_of_backplanes = 1;
		break;
		case SYS_AMX:
			num_of_slots = 21;
			num_of_backplanes = 1;
		break;
		case SYS_COBRA:	// 32 slots logically. SBA in cage 2 is slot 33 ect..
			num_of_slots = 21;
			num_of_backplanes = 4;
		break;
        	case SYS_MX:	// 32 slots logically. SBA in cage 2 is slot 33 etc..
              		num_of_slots = 21;
              		num_of_backplanes = 2;
        	break;
		case SYS_DMX:
			num_of_slots = 8;
			num_of_backplanes = 1;			
		break;
		case SYS_UNKNOWN:
		break;
	}    

// have to wait for SBA write DUT bus/read dut bus routines to 
// encompass multiple SBA's in a system.
//	for (cage=0; cage< num_of_backplanes; cage++)
//	{
		
/*	
	
	
	for (slot=1; slot<= num_of_slots; slot++) // slot 0 is reserved
		{	badnessOfanyKind = false;
			//targetSlot = cage*32+ slot;
			
			TestModuleMatchesInstrument (uilb, slot, &itm);
			sprintf (invString, "SLOT %i <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<", slot); tester->DLog (AUTONUM, invString);
			
			if (itm.instrumentAndModuleReadyToUse)
			{sprintf (invString, "Instrument %s-%s matches Test Module %s-%s", itm.instFullPN, itm.instDescription, itm.tmFullPN, itm.tmDescription);}
			else
			if (!itm.instrumentPresent)
			{sprintf (invString, "No Instrument in slot);
			else
			if (!itm.




			if (itm.instrumentValid == false)
				{sprintf (invString, "INSTRUMENT %s INVALID", itm.instFullPNRead); tester->DLog (AUTONUM, invString); badnessOfanyKind= true;}
			
			if (!itm.instrumentPresent)	{sprintf (invString, "INSTRUMENT ABSENT"); tester->DLog (AUTONUM, invString); badnessOfanyKind= true;}
			
			
			
						sprintf (invString, "INSTRUMENT %s   %s", itm.instFullPN, itm.instDescription); tester->DLog (AUTONUM, invString);

						if (!itm.testModulePresent)	
							{sprintf (invString, "TEST MODULE ABSENT"); tester->DLog (AUTONUM, invString); badnessOfanyKind= true;}
						else
							{sprintf (invString, "TEST MODULE %s   %s", itm.tmFullPN, itm.tmDescription); tester->DLog (AUTONUM, invString);}
					
						if (itm.instrumentAndModuleReadyToUse)
							{sprintf (invString, "TEST MODULE matches Intended Instrument"); tester->DLog (AUTONUM, invString);}
						else
							{
								sprintf (invString, "TEST MODULE does NOT match Intended Instrument USE TEST MODULE %s", itm.tmFullPN); 
								tester->DLog (AUTONUM, invString); badnessOfanyKind= true;
							}
					}
				}
			if (badnessOfanyKind == true)
			{ tester->SetFailed(); tester->DLog(AUTONUM, "Please Correct the problem for this Slot");}
		}
//	}
*/
  
}

extern "C" TESTAPP_API void Write_DUT_Module_EEPROM() 
{   
// if Multiple slots is set to true Slot is ignored.
// every board within the load board will be written with the same information
// the serial number will start at the entry and then increment per slot
	int slot = GetParmInt ("Slot");
    BOOL multiple_slots = GetParmBool ("Multiple_slots");
    const char* companuy = GetParmString ("Companuy");
    const char* partNumber = GetParmString ("PartNumber");
    const char* version = GetParmString ("Version");
    const char* revision = GetParmString ("Revision");
    const char* serialNumber = GetParmString ("SerialNumber");
//} TestScape Parameters

// Start writing your test function here.


}

extern "C" TESTAPP_API void VoltageChecks() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters
// Start writing your test function here.
	
	qack ack= ACK;
	PowerChecks pc;
	const int DataPosition = 6;
	const int ClockPosition = 3;
	const int CSPosition = 4;
	const int BitsToBang = 16;
	const int PCA9501inUse = 0;
	char testString[128];
	PowerAttributes *Pa;
	tester->DLog(AUTONUM, "Dut Power Voltage Checks");
	
	for (int index=0; index < pc.GetMaxElement; index++)
	{
		Pa = pc.GetPowerAttributes(index);
		ack &=uilb.SerialBitBangPCA9501port(PCA9501inUse, Pa->bitPosition, ClockPosition, DataPosition, CSPosition, BitsToBang);
		// Measure with analog bus the reading Using OVI in slot 2
		sprintf(testString, "Testing Power %s",  Pa->powerString);
		tester->DLog(AUTONUM, testString, ReadingV, Pa->LowerLimit, Pa->LowerLimit, U_V);
	}
}

