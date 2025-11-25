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

extern "C" TESTAPP_API void AwgMemoryTest() 
{  //{ TestScape Parameters Auto Generated
    int maxFailCount = GetParmInt ("FAIL COUNT");
    BOOL  doubleRead = GetParmBool ("Double Read");
//} TestScape Parameters

// Start writing your test function here.
	//int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	slot = GetSlotNumber();
	if ( !(slot && g_initialized) )
    return;
	int chan = tester->GetParmInt("CHANNEL");
	int failCount = 0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	dStr  = "Single Read";

	STEPREG chanAdrOffset = 0x0;
	UINT addr = 0;

	STEPREG readDataMemHig;
	STEPREG readDataMemMid;
	STEPREG readDataMemLow;
	STEPREG readDataDummy;    

	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";
	}

	// Fill up memory with data:
	for ( STEPREG hAdr = 0; hAdr < 0x7f; hAdr++)
	{
		awghsb->WriteRegister(slot,DIGHSB_DMA_ADDR_H + chanAdrOffset,  hAdr);

		for ( STEPREG lAdr = 0; lAdr < 0xffff; lAdr++)
		{
			awghsb->WriteRegister(slot, DIGHSB_DMA_ADDR_L + chanAdrOffset,  lAdr);
			awghsb->WriteRegister(slot, DIGHSB_DMA_DATA_H + chanAdrOffset,  lAdr);
			awghsb->WriteRegister(slot, DIGHSB_DMA_DATA_M + chanAdrOffset, ~lAdr);
			awghsb->WriteRegister(slot, DIGHSB_DMA_DATA_L + chanAdrOffset,  lAdr);
			awghsb->WriteRegister(slot, 0x189             + chanAdrOffset,  0);
		}
	}
		
		
	for ( STEPREG hAdr = 0; hAdr < 0x7f; hAdr++)
	{
		awghsb->WriteRegister(slot, DIGHSB_DMA_ADDR_H + chanAdrOffset, hAdr);

		for ( STEPREG lAdr = 0; lAdr < 0xffff; lAdr++)
		{
			awghsb->WriteRegister(slot, DIGHSB_DMA_ADDR_L + chanAdrOffset, lAdr);

			awghsb->ReadRegister(slot, 0x189             + chanAdrOffset,&readDataDummy);
			awghsb->ReadRegister(slot, DIGHSB_DMA_DATA_L + chanAdrOffset,&readDataMemLow);
			awghsb->ReadRegister(slot, DIGHSB_DMA_DATA_M + chanAdrOffset,&readDataMemMid);
			awghsb->ReadRegister(slot, DIGHSB_DMA_DATA_H + chanAdrOffset,&readDataMemHig);

			addr = ((hAdr << 16) | lAdr);
					
			if ( readDataMemLow != lAdr)
			{ 
				if (failCount < maxFailCount)
				{
					str.Format("%s%s0x%x %s",chStr,"Memory Test - Low @ Addr: ", addr,dStr);
					tester->DLog(AUTONUM,str,readDataMemLow,lAdr,lAdr,U_HEX16);
				}
				failCount++;
			}

			if ( readDataMemMid != ((~lAdr) & 0xFFFF))
			{
				if (failCount < maxFailCount)
				{
					str.Format("%s%s0x%x %s",chStr,"Memory Test - Mid @ Addr: ", addr,dStr);
					tester->DLog(AUTONUM,str,readDataMemMid,(~lAdr)& 0xFFFF,(~lAdr)& 0xFFFF,U_HEX16);
				}
				failCount++;
			}

			if ( readDataMemHig != (lAdr & 0xF))
			{
				if (failCount < maxFailCount)
				{
					str.Format("%s%s0x%x %s",chStr,"Memory Test - High @ Addr: ", addr,dStr);
					tester->DLog(AUTONUM,str,readDataMemHig,lAdr & 0xF,lAdr & 0xF,U_HEX16);
				}
				failCount++;
			}
		}
		str.Format("%s Fail Count - Bank %d %s", chStr , hAdr + 1,dStr);
		tester->DLog(AUTONUM,str,failCount,0,0,U_INT);
	}
}


