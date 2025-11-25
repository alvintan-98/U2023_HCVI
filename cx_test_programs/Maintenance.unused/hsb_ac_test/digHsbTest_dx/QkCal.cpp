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


const UINT   MAX_DELAY_TAPS  =  64;
int getQkValue(unsigned short *inputArray);
extern "C" TESTAPP_API void QkCal() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

//// Start writing your test function here.
		


	int slot = tester->GetModeVarInt("SLOT");
	int chan = tester->GetParmInt("CHANNEL");

	unsigned int chanQkcal;

	STEPREG chanAdrOffset = 0x00;
	STEPREG readQkPoint;
	STEPREG readStatus =0x0000;

	CString chStr;
	CString str;
	chStr = "Channel 1 ";
    STEPREG i = 0;
	
	STEPREG QkLoCh1[64];
	STEPREG QkHiCh1[64];
	STEPREG QkLoCh2[64];
	STEPREG QkHiCh2[64];
	
	STEPREG bit = 0;
	STEPREG prev = 0;
    STEPREG curr = 0;
    STEPREG lo_to_hi = 0;
	STEPREG hi_to_lo = 0;
	STEPREG distance = 0;


	char fileSave[512];
	sprintf(fileSave,"%s%","QKCH1CH2");
	FILE *fileHandle = openSaveFile(fileSave, "C:\\CXTester\\DLog\\QK_FILES");

	dighsb->BoardInit(slot, true);
	dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x3); //DISable  DSP clock 
	//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x7); //enable  DSP clock 
	//dighsb->WriteRegister(slot,DIGHSB_DSPDAT_MODE  ,0x21); //enable test DSP mode 
	
	tester->WaitmSec(10);
	//dighsb->ReadRegister(slot, DIGHSB_DCM_CLKENA, &readStatus);	
	if(readStatus ==7)
	{
		fprintf(fileHandle,"\nDSP_CLK_ON\n");
	}
	fprintf(fileHandle,"\nIndex\tQkHiChan1\tQkLoChan1\tQkHiChan2\tQkLoChan2\n");

	
	//ZERO OUT ARRAY
	for (i = 0; i <= 63; i++)
	{
		QkHiCh1[i] = 0;
		QkLoCh1[i] = 0;
		QkHiCh2[i] = 0;
		QkLoCh2[i] = 0;
	}
	//SETUP CH1 & CH2 TO READ QK
	dighsb->WriteRegister(slot,CH1_QK_OVERRIDE, 0x8000); //turn on override ch1
	dighsb->WriteRegister(slot,CH2_QK_OVERRIDE, 0x8000); //turn on override ch2
	dighsb->WriteRegister(slot,QK_RDBCK        , 0x3333); //setup increment mode & reset ch1&ch2
	
 	//READ BACK FIRST QK VALUE
	dighsb->ReadRegister(slot, QK_RDBCK, &readQkPoint);
	i = 0;
	QkHiCh1[i] = ((readQkPoint & 0x8000)== 0x8000)?1:0;
	QkLoCh1[i] = ((readQkPoint & 0x0800)== 0x0800)?1:0;
	QkHiCh2[i] = ((readQkPoint & 0x0080)== 0x0080)?1:0;
	QkLoCh2[i] = ((readQkPoint & 0x0008)== 0x0008)?1:0;

	fprintf(fileHandle,"\n%5d\t%8d\t%8d\t%8d\t%8d\n",i,QkHiCh1[i],QkLoCh1[i],QkHiCh2[i],QkLoCh2[i]);
	
	for (i = 1; i <= 63; i++)
	{
		dighsb->WriteRegister(slot, QK_RDBCK, 0x6666);
		dighsb->ReadRegister(slot, QK_RDBCK, &readQkPoint);
		QkHiCh1[i] = ((readQkPoint & 0x8000)== 0x8000)?1:0;
		QkLoCh1[i] = ((readQkPoint & 0x0800)== 0x0800)?1:0;
		QkHiCh2[i] = ((readQkPoint & 0x0080)== 0x0080)?1:0;
		QkLoCh2[i] = ((readQkPoint & 0x0008)== 0x0008)?1:0;
		fprintf(fileHandle,"\n%5d\t%8d\t%8d\t%8d\t%8d\n",i,QkHiCh1[i],QkLoCh1[i],QkHiCh2[i],QkLoCh2[i]);
	}
	tester->WaitmSec(10);
	//DLOG QK HI CHAN1
	str.Format("%s","---------------DLOG QK HI CHAN1--------------------");
	tester->DLog(AUTONUM,str);
	for(i = 0; i<64; i++)
	{
		str.Format("%s%d count = %d","Chan1 QkHI data point = ", QkHiCh1[i], i);
		tester->DLog(AUTONUM,str, QkHiCh1[i], U_INT);
	}
	//DLOG QK LO CHAN1
	str.Format("%s","---------------DLOG QK LO CHAN1--------------------");
	tester->DLog(AUTONUM,str);
	for(i = 0; i<64; i++)
	{
		str.Format("%s%d count = %d","Chan1 QkLO data point = ", QkLoCh1[i], i);
		tester->DLog(AUTONUM,str,QkLoCh1[i], U_INT );
	}
	//DLOG QK HI CHAN2
	str.Format("%s","---------------DLOG QK HI CHAN2--------------------");
	tester->DLog(AUTONUM,str);
	for(i = 0; i<64; i++)
	{
		str.Format("%s%d count = %d","Chan2 QkHI data point = ", QkHiCh2[i], i);
		tester->DLog(AUTONUM,str, QkHiCh2[i],U_INT);
	}
	//DLOG QK LO CHAN2
	str.Format("%s","---------------DLOG QK LO CHAN2--------------------");
	tester->DLog(AUTONUM,str);
	for(i = 0; i<64; i++)
	{
		str.Format("%s%d count = %d","Chan2 QkLO data point = ", QkLoCh2[i], i);
		tester->DLog(AUTONUM,str, QkLoCh2[i],U_INT);
	}
	
	//CALCULATE QK VALUE FOR CH1 & CH2
	int qkDelayHiChan1 = getQkValue(QkHiCh1);
	int qkDelayLoChan1 = getQkValue(QkLoCh1);
	int qkDelayHiChan2 = getQkValue(QkHiCh2);
	int qkDelayLoChan2 = getQkValue(QkLoCh2);
	
	int qkChan1 = ((qkDelayHiChan1 << 8) & 0x00003F00) | (qkDelayLoChan1 & 0x0000003F);
	int qkChan2 = ((qkDelayHiChan2 << 8) & 0x00003F00) | (qkDelayLoChan2 & 0x0000003F);

	//dighsb->ReadRegister(slot, (DIGHSB_MEMDMA_DELAY + 0x00)  ,  &readStatus); //read back QKCAL
	str.Format("%s ","Chan1 Read New QKCAL After BoardInit");
	tester->DLog(AUTONUM,str,qkChan1,U_HEX16);
	fprintf(fileHandle,"\nNew QK chan1 after Init 0x%x\n",qkChan1);
	
	//dighsb->ReadRegister(slot, (DIGHSB_MEMDMA_DELAY + 0x80)  ,  &readStatus); //read back QKCAL
	str.Format("%s ","Chan2 Read New QKCAL After BoardInit");
	tester->DLog(AUTONUM,str,qkChan2,U_HEX16);
	fprintf(fileHandle,"\nNew QK chan2 after Init 0x%x\n",qkChan2);

	//LOAD VALUE QKCH1 AND QKCH2
	qkChan1 = qkChan1 | 0x8000;
	qkChan2 = qkChan2 | 0x8000;
	dighsb->WriteRegister(slot,CH1_QK_OVERRIDE, qkChan1); //LOAD QK ch1
	dighsb->WriteRegister(slot,CH2_QK_OVERRIDE, qkChan2); //LOAD QK ch2
	
	//TRIGGER TO LOAD QK CH1 & CH2 VALUE
	qkChan1 = qkChan1 | 0xC040;
	qkChan2 = qkChan2 | 0xC040;
	dighsb->WriteRegister(slot,CH1_QK_OVERRIDE, qkChan1); //LOAD QK ch1
	dighsb->WriteRegister(slot,CH2_QK_OVERRIDE, qkChan2); //LOAD QK ch2


	//RESET CH1 & CH2 QK OVERRIDE
	//dighsb->WriteRegister(slot,CH1_QK_OVERRIDE, 0x0000); //turn OFF override ch1
	//dighsb->WriteRegister(slot,CH2_QK_OVERRIDE, 0x0000); //turn OFF override ch2
	tester->WaitmSec(10);
	fclose(fileHandle);

}
//====================================================
int getQkValue(unsigned short *inputArray)
{
	STEPREG      delay           = 0;
    int          prevStartingTap = -1;
    USHORT       prevTapsLen     =  0;
    int          curStartingTap  = -1;
    USHORT       curTapsLen      =  0;     
    STEPREG      readDataMem;
	int i = 0;
	for(i = 0; i < MAX_DELAY_TAPS; i++)
    {
		if(inputArray[i] == 0x1)
        {
           curTapsLen++;
           if(curStartingTap == -1)
               curStartingTap = i;
               if(((i == MAX_DELAY_TAPS - 1) && (inputArray[i] == 1)) ||
                  ((i+1  < MAX_DELAY_TAPS) && (inputArray[i + 1] != 1)))
               {
                  if(curTapsLen >  prevTapsLen)
                  {
                      prevStartingTap = curStartingTap;
                      prevTapsLen = curTapsLen;
                  }
                  curStartingTap = -1;
                  curTapsLen     = 0;
               }                
        }
   }
   delay = prevStartingTap + prevTapsLen/2;
   return delay;	
}
//==============================================================================
/*
	unsigned int memTestReg = 0x181;
	
	unsigned int memEcho = 0x18c;
	unsigned int memDelay = 0x18d;
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	//int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");
	STEPREG chanAdrOffset = 0x0;

	STEPREG readDataMem;
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";

	}
	dighsb->WriteRegister(slot,memTestReg + chanAdrOffset,0x1234);
    dighsb->ReadRegister(slot,memTestReg + chanAdrOffset,&readDataMem);

    STEPREG i = 0;
	STEPREG echoClock[64];

	for (i = 0; i <= 63; i++)
	{
		echoClock[i] = 0;
	}

	for (i = 0; i <= 63; i++)
	{
		dighsb->WriteRegister(slot, (memDelay + chanAdrOffset), i);
		dighsb->ReadRegister(slot, (memEcho + chanAdrOffset), &readDataMem);
		echoClock[i] = readDataMem;
	}

	STEPREG bit = 0;
	STEPREG prev = 0;
    STEPREG curr = 0;
    STEPREG lo_to_hi = 0;
	STEPREG hi_to_lo = 0;
	STEPREG distance = 0;
	STEPREG delay = 0;

	for (bit = 1; bit <= 2 ; bit++)
	{
		prev = echoClock[0] & bit;
		for (i = 1 ; i <= 63 ; i++)
		{
			curr = echoClock[i] & bit;
			if ((lo_to_hi == 0) && (prev == 0) && (curr != 0))
			{
				lo_to_hi = i;
			}
			if ((hi_to_lo == 0) && (prev != 0) && (curr == 0))
			{
				hi_to_lo = i;
			}
			prev = curr;
		}
		
		distance = abs (lo_to_hi - hi_to_lo); 

		if ((lo_to_hi == 0) || (hi_to_lo == 0))
		{
			delay = 90;  // bad, did not find both transitions
		}
		else if ((distance < 18) || (distance > 30))
		{
			delay = 91;  // bad, distance between transitions is wrong
		}
		else if ((hi_to_lo < lo_to_hi) && (hi_to_lo >= 13))
		{
    		delay = hi_to_lo - 13;
		}
		else if ((hi_to_lo > lo_to_hi) && (lo_to_hi <= 51))
		{
    		delay = lo_to_hi + 12;
		}
		else
		{
			delay = 99;  // bad, unknown combination
		}

		str.Format("%s%s%d",chStr,"Qk Cal Delay - Bit 0x", bit);
		tester->DLog(AUTONUM,str,delay,0,63,U_INT);

		if  (bit == 1)
			dighsb->WriteRegister(slot,memDelay + chanAdrOffset, delay);
	}
	*/

//=================================================================
// Start writing your test function here.
//		
//	unsigned int memTestReg = 0x181;
//	
//	unsigned int memEcho = 0x18c;
//	unsigned int memDelay = 0x18d;
//	CString chStr;
//	CString str;
//	chStr = "Channel 1 ";
//	int slot = tester->GetModeVarInt("SLOT");
//	//int slot = tester->GetParmInt("SLOT");
//	//int slot = GetSlotNumber(DIGHSB);
//	//if ( !(slot && g_initialized) )
//    //return;
//	int chan = tester->GetParmInt("CHANNEL");
//	STEPREG chanAdrOffset = 0x0;
//
//	STEPREG readDataMem;
//	if (chan == 2)
//	{
//		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
//		chStr = "Channel 2 ";
//
//	}
//	dighsb->WriteRegister(slot,memTestReg + chanAdrOffset,0x1234);
//    dighsb->ReadRegister(slot,memTestReg + chanAdrOffset,&readDataMem);
//
//    STEPREG i = 0;
//	STEPREG echoClock[64];
//
//	for (i = 0; i <= 63; i++)
//	{
//		echoClock[i] = 0;
//	}
//
//	for (i = 0; i <= 63; i++)
//	{
//		dighsb->WriteRegister(slot, (memDelay + chanAdrOffset), i);
//		dighsb->ReadRegister(slot, (memEcho + chanAdrOffset), &readDataMem);
//		echoClock[i] = readDataMem;
//	}
//
//	STEPREG bit = 0;
//	STEPREG prev = 0;
//    STEPREG curr = 0;
//    STEPREG lo_to_hi = 0;
//	STEPREG hi_to_lo = 0;
//	STEPREG distance = 0;
//	STEPREG delay = 0;
//
//	for (bit = 1; bit <= 2 ; bit++)
//	{
//		prev = echoClock[0] & bit;
//		for (i = 1 ; i <= 63 ; i++)
//		{
//			curr = echoClock[i] & bit;
//			if ((lo_to_hi == 0) && (prev == 0) && (curr != 0))
//			{
//				lo_to_hi = i;
//			}
//			if ((hi_to_lo == 0) && (prev != 0) && (curr == 0))
//			{
//				hi_to_lo = i;
//			}
//			prev = curr;
//		}
//		
//		distance = abs (lo_to_hi - hi_to_lo); 
//
//		if ((lo_to_hi == 0) || (hi_to_lo == 0))
//		{
//			delay = 90;  // bad, did not find both transitions
//		}
//		else if ((distance < 18) || (distance > 30))
//		{
//			delay = 91;  // bad, distance between transitions is wrong
//		}
//		else if ((hi_to_lo < lo_to_hi) && (hi_to_lo >= 13))
//		{
//    		delay = hi_to_lo - 13;
//		}
//		else if ((hi_to_lo > lo_to_hi) && (lo_to_hi <= 51))
//		{
//    		delay = lo_to_hi + 12;
//		}
//		else
//		{
//			delay = 99;  // bad, unknown combination
//		}
//
//		str.Format("%s%s%d",chStr,"Qk Cal Delay - Bit 0x", bit);
//		tester->DLog(AUTONUM,str,delay,0,63,U_INT);
//
//		if  (bit == 1)
//			dighsb->WriteRegister(slot,memDelay + chanAdrOffset, delay);
//	}
//}