// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void RandomMemoryTest() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    //int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");

	CString chStr;
	CString str;
	chStr = "Channel 1 ";
    STEPREG chanAdrOffset = 0x0;
	//STEPREG readDataMem;
	STEPREG addressLow;
	STEPREG writeDataMemHig;
	STEPREG writeDataMemMid;
	STEPREG writeDataMemLow;
	STEPREG readDataMemHig;
	STEPREG readDataMemMid;
	STEPREG readDataMemLow;
	int lowError[16] = {0};

	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}

	slot = 8;

	writeDataMemHig = 0x0;
    writeDataMemMid = 0x000;
	writeDataMemLow = 0x0000;

	dighsb->WriteRegister(slot, 0x182, 0x10);     // ADDR H
    dighsb->WriteRegister(slot, 0x183, 0x0000);   // ADDR L
	
    dighsb->WriteRegister(slot, 0x186, writeDataMemHig); // DATA H
    dighsb->WriteRegister(slot, 0x187, writeDataMemMid); // DATA M

	// Clear out histogram array:
	for (int i = 0; i <= 15; i++)
	{
		lowError[i] = 0;
	}

	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H, writeDataMemLow); // DATA L
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M, writeDataMemMid); // DATA M

	for (int j = 0; j < 1000; j++)
	{
		for (int i = 0; i <= 15; i = i+1)
		{
			writeDataMemLow = (1 << i);
            readDataMemLow  = 0x0000;

			dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L, writeDataMemLow);  // DATA L
			dighsb->ReadRegister (slot, DIGHSB_MEM_DATA_L, &readDataMemLow);  // DATA L

			if (0) // second read:
				dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_L, &readDataMemLow);  // DATA L

			if (readDataMemLow != writeDataMemLow)
				lowError[i] = lowError[i] + 1;
		}
	}

	dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_M, &readDataMemMid);  // DATA M
	dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_H, &readDataMemHig);  // DATA L


// ADDRESS
	// Clear out histogram array:
	for (int i = 0; i <= 15; i++)
	{
		lowError[i] = 0;
	}
	writeDataMemHig = 0x1;
    writeDataMemMid = 0xABCD;
	writeDataMemLow = 0x1234;

	for (int j = 0; j < 1000; j++)
	{
		for (int i = 0; i <= 15; i = i+1)
		{
			addressLow = (1 << i);
            readDataMemLow  = 0x0000;
			dighsb->WriteRegister(slot, 0x182, 0x10);     // ADDR H
			dighsb->WriteRegister(slot, 0x183, addressLow);   // ADDR L
	

			dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H, writeDataMemHig); // DATA L
			dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M, writeDataMemMid); // DATA L
			dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L, writeDataMemLow);  // DATA L
			dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_L, &readDataMemLow);  // DATA L
			dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_M, &readDataMemMid);  // DATA L
			dighsb->ReadRegister(slot, DIGHSB_MEM_DATA_H, &readDataMemHig);  // DATA L

			if (0)
			{   // second read:
				dighsb->ReadRegister(slot, 0x188, &readDataMemLow);  // DATA L
			}

			if (readDataMemLow != writeDataMemLow)
			{
				lowError[i] = lowError[i] + 1;
			}
		}
	}
}


