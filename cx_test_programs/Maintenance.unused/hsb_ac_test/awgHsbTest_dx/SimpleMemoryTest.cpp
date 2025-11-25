// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void SimpleMemoryTest() 
{   // 
 
//} TestScape Parameters

// Start writing your test function here.
	
	int slot = tester->GetParmInt("SLOT");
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
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";

	}
	awghsb->WriteRegister(slot,DIGHSB_DMA_TEST + chanAdrOffset,0x1234);
    awghsb->ReadRegister(slot,DIGHSB_DMA_TEST + chanAdrOffset,&readDataMem);
	str = chStr + "Memory Test - Reg";
	tester->DLog(AUTONUM,str,readDataMem,0x1234,0x1234,U_HEX16);
		
	awghsb->WriteRegister(slot,DIGHSB_DMA_ADDR_H + chanAdrOffset,0x11);
	awghsb->WriteRegister(slot,DIGHSB_DMA_ADDR_L + chanAdrOffset,0x2222);
	awghsb->WriteRegister(slot,DIGHSB_DMA_DATA_H + chanAdrOffset,0x6);
	awghsb->WriteRegister(slot,DIGHSB_DMA_DATA_M + chanAdrOffset,0x7777);
	awghsb->WriteRegister(slot,DIGHSB_DMA_DATA_L + chanAdrOffset,0x8888);
	awghsb->WriteRegister(slot, 0x189             + chanAdrOffset,  0);
	tester->WaitmSec(1);
	awghsb->ReadRegister(slot, 0x189             + chanAdrOffset,&readDataMemLow);
    awghsb->ReadRegister(slot,DIGHSB_DMA_DATA_L + chanAdrOffset,&readDataMemLow);
	awghsb->ReadRegister(slot,DIGHSB_DMA_DATA_M + chanAdrOffset,&readDataMemMid);
	awghsb->ReadRegister(slot,DIGHSB_DMA_DATA_H + chanAdrOffset,&readDataMemHig);
	str = chStr + "Memory Test - Low";
	tester->DLog(AUTONUM,str,readDataMemLow,0x8888,0x8888,U_HEX16);
	str = chStr + "Memory Test - Mid";
	tester->DLog(AUTONUM,str,readDataMemMid,0x7777,0x7777,U_HEX16);
	str = chStr + "Memory Test - High";
	tester->DLog(AUTONUM,str,readDataMemHig,0x6,0x6,U_HEX16);
}

