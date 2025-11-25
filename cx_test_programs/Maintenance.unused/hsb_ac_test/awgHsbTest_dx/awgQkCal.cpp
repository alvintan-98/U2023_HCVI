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

extern "C" TESTAPP_API void awgQkCal() 
{   // awgQkcal channel1
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	unsigned int memTestReg = 0x181;
	
	unsigned int memEcho = 0x18c;
	unsigned int memDelay = 0x18d;
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int awgSlot = GetSlotNumber(AWGHSB);
  //int awgSlot = tester->GetModeVarInt("SLOT");
	//int awgSlot = tester->GetParmInt("SLOT");
	int awg_chan = tester->GetParmInt("CHANNEL");
	STEPREG chanAdrOffset = 0x0;

	STEPREG readDataMem;
	if (awg_chan == 2)
	{
		chanAdrOffset = AWGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";

	}
	awghsb->WriteRegister(awgSlot,memTestReg + chanAdrOffset,0x1234);
    awghsb->ReadRegister(awgSlot,memTestReg + chanAdrOffset,&readDataMem);
	
	STEPREG i;
	STEPREG delay;
	STEPREG echoClock[64];
	for ( delay = 0 ; delay < 64 ; delay++)
	{
		echoClock [delay] = 0;
	}

	for ( delay = 0 ; delay < 64 ; delay++)
	{

		awghsb->WriteRegister(awgSlot,memDelay + chanAdrOffset,delay);
		awghsb->ReadRegister(awgSlot,memEcho + chanAdrOffset,&readDataMem);
		echoClock[delay] = readDataMem;
	}

	STEPREG bit;
	for ( bit = 1; bit <= 2 ; bit++)
	{

		STEPREG transition = (~(echoClock[0] & bit )& bit);
		
		for ( i = 0 ; i <= 63 ; i++)
		{
			if ( (echoClock[i] & bit ) == transition)
			{
				break;
			}
		}
		if (i != 63)
		{
			if (transition)
				delay = i + 12;
			else
				delay = i - 12;

			if (delay < 0 )
				delay = 64 + delay;

			if (delay > 63)
				delay = delay - 64;
		
			str.Format("%s%s%d",chStr,"Qk Cal Delay - Bit 0x", bit);
			tester->DLog(AUTONUM,str,delay,0,63,U_INT);

			if  (bit == 1)
				awghsb->WriteRegister(awgSlot,memDelay + chanAdrOffset,delay);
		}
		else
		{
			delay = 9999;
			str.Format("%s%s%d",chStr,"Qk Cal Delay - Bit 0x", bit);
			tester->DLog(AUTONUM,str,delay,0,63,U_INT);
		}
	}
}

