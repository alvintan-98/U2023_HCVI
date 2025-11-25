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

extern "C" TESTAPP_API void SimpleMemoryTest() 
{   // 
 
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
	STEPREG readDataMem;
	STEPREG readDataMemHig;
	STEPREG readDataMemMid;
	STEPREG readDataMemLow;
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";

	}
	dighsb->WriteRegister(slot,DIGHSB_MEM_TEST + chanAdrOffset,0x1234);
  dighsb->ReadRegister(slot,DIGHSB_MEM_TEST + chanAdrOffset,&readDataMem);
	str = chStr + "Memory Test - Reg";
	tester->DLog(AUTONUM,str,readDataMem,0x1234,0x1234,U_HEX16);
		
	dighsb->WriteRegister(slot,DIGHSB_MEM_ADDR_H + chanAdrOffset,0x11);
	dighsb->WriteRegister(slot,DIGHSB_MEM_ADDR_L + chanAdrOffset,0x2222);
	dighsb->WriteRegister(slot,DIGHSB_MEM_DATA_H + chanAdrOffset,0x6);
	dighsb->WriteRegister(slot,DIGHSB_MEM_DATA_M + chanAdrOffset,0x7777);
	dighsb->WriteRegister(slot,DIGHSB_MEM_DATA_L + chanAdrOffset,0x8888);
	dighsb->WriteRegister(slot, 0x189             + chanAdrOffset,  0);
    
	dighsb->ReadRegister(slot, 0x189             + chanAdrOffset,&readDataMemLow);
	dighsb->ReadRegister(slot,DIGHSB_MEM_DATA_L + chanAdrOffset,&readDataMemLow);
	dighsb->ReadRegister(slot,DIGHSB_MEM_DATA_M + chanAdrOffset,&readDataMemMid);
	dighsb->ReadRegister(slot,DIGHSB_MEM_DATA_H + chanAdrOffset,&readDataMemHig);
	str = chStr + "Memory Test - Low";
	tester->DLog(AUTONUM,str,readDataMemLow,0x8888,0x8888,U_HEX16);
	str = chStr + "Memory Test - Mid";
	tester->DLog(AUTONUM,str,readDataMemMid,0x7777,0x7777,U_HEX16);
	str = chStr + "Memory Test - High";
	tester->DLog(AUTONUM,str,readDataMemHig,0x6,0x6,U_HEX16);
}

