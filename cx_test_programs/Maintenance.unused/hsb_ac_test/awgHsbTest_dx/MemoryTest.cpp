// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void countDownPattern(unsigned int numPoint, unsigned short *patternArray);

extern void DigHsbReadFromBus (UINT ,UINT ,ULONG ,ULONG ,USHORT *);
extern "C" TESTAPP_API void MemoryTest() 
{   // 
//{ TestScape Parameters Auto Generated
    int maxFailCount = GetParmInt ("FAIL COUNT");
 

// Start writing your test function here.

	int slot = GetSlotNumber(AWGHSB);
	if ( slot == 0 ){return;}

	int chan         = tester->GetParmInt("CHANNEL");
	BOOL DlogAll     = tester->GetParmBool("DLOG_ALL");
//	BOOL sixteenBits = tester->GetParmBool("Sixteen_Bits");
	bool complexData = tester->GetParmBool("Complex_Data") ? true : false;
//	BOOL inc  = tester->GetParmBool("INC");
	int COUNT = tester->GetParmInt("NUMPOINT");

	BOOL burstRead = tester->GetParmBool("BurstRead");//false;
	BOOL driver    = tester->GetParmBool("Driver");;
	
	int failCount = 0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	dStr  = "Single Read";

   	int N = 16*1024*1024;


	UINT ErrCount  = 0;
	UINT maxErr    = 4;


	
	unsigned int startAdr = 0;
    STEPREG startAdrHi = 0x0000;
	STEPREG startAdrLo = 0x0000;
	
	unsigned int length = 0;
	STEPREG lengthHi    = 0x0000;
	STEPREG lengthLo    = 0x0000;
	
	//N	= COUNT;
	unsigned short *writeArray		= new unsigned short[N];
	unsigned short *ReadwaveArray	= new unsigned short[N];
	unsigned short *CompwaveArray	= new unsigned short[N];
	
	unsigned long *waveArray32		= new unsigned long[N];
	unsigned long *ReadwaveArray32	= new unsigned long[N];
	unsigned long *CompwaveArray32	= new unsigned long[N];
	
	
	unsigned int k = 0;
	int readN      = N;
	length         = N/4 - 1;
 
    startAdrHi  = ((STEPREG) ((startAdr & 0x7f0000) >> 16));
    startAdrLo  = ((STEPREG) ((startAdr & 0x00ffff)      ));
	lengthHi    = ((STEPREG) ((length & 0x7f0000) >> 16));
	lengthLo    = ((STEPREG) ((length & 0x00ffff)      ));


	STEPREG readStatus = 0x0;
	STEPREG writeData  = 0x0;
	STEPREG readData  = 0x0;
	int totalCount = N;
    double sampleFreq = 75e6;
	awghsb->SetClock(slot,AWGHSB_CLKSEL_DDS, sampleFreq);

//----------------------------------------
	if(dighsb->ReadInterfaceFpgaRev(slot) >= 40) //new firmware
	{
		int readStatusLimitHI = 0x8204;
		int readStatusLimitLO = 0x8200;

		STEPREG awg_chan_offset = 0x000;
		STEPREG awg_mem_port_offset = 0x104;
		
		if (chan == 2)
		{
			chStr = "Channel 2 ";
			awg_chan_offset     = 0x080;
			awg_mem_port_offset = 0x184;
		}

		str.Format("%s%s%d ",chStr,"Number of point N= ",N);
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		awghsb->WriteRegister(slot, (AWGHSB_MEMDMA_RST + awg_chan_offset), 1); //resetmemDMA 	tester->WaitmSec(10);
		
		awghsb->ReadRegister(slot, (AWGHSB_MEMDMA_STAT + awg_chan_offset)  ,  &readStatus); //check memdma status
		str.Format("%s%s ",chStr,"Read memDMA status before write to MEM");
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);

		int n = 0;
		
		//create pattern--------------------------------------
		int address = 0;
		for(k = 0; k< (unsigned int)(totalCount/4); k++)
		{
			address = k * 4 ;
			writeArray[address +0] = address +0; //0x5555;						
			writeArray[address +1] = address +1; //0xFFFF;  
			writeArray[address +2] = address +2; //0x0000; 
			writeArray[address +3] = address +3; //0xAAAA;
		}		
		str.Format("%s%s 0x%x,0x%x,0x%x,0x%x",chStr,"----LOAD PATTERN--", writeArray[0],writeArray[1],writeArray[2],writeArray[3]);
		tester->DLog(AUTONUM,str);

		if (driver)



		{
			awghsb->Load16BitData(slot, chan, startAdr, totalCount, complexData, writeArray,  1); 	//use driver
		
		}


		if (burstRead)
		{
			//awghsb->DisableBurstRead(slot, chan);
			//1)set up burst len
			//2)Read Command mem read command
			//3)Burst read to memport 0x104 or 0x184
			str.Format("%s%s",chStr,"---------------------------------------------------------");
			tester->DLog(AUTONUM,str);
			str.Format("%s%s",chStr,"******BURST READ AFTER RESET MEMDMA*********");
			tester->DLog(AUTONUM,str);
			int stepAddress = 512*1024;
			for(int adr = 0; adr < totalCount; adr+=stepAddress)
			{
				startAdr = adr;
				//awghsb->AwgHsbRead16BitData(slot, chan, startAdr, (totalCount - adr), ReadwaveArray,complexData);
				awghsb->Read16BitData(slot, chan , startAdr, (totalCount - adr), ReadwaveArray,complexData);
				int startCount = 0; int stopCount = totalCount - adr;
				ErrCount = 0; //reset error count
				for(n = startCount; n<stopCount; n++)
				{
					CompwaveArray[n] = writeArray[n+adr] - ReadwaveArray[n];
					if(CompwaveArray[n] != 0x0)
					{
						str.Format("%s%s0x%x%s0x%x %s%d",chStr,"*WROTE =", writeArray[n], ",  *READ = ", ReadwaveArray[n], ", ReadCount = ", n );
						tester->DLog(AUTONUM,str,CompwaveArray[n],0x0000,0x0000,U_HEX16);	
						ErrCount++;
						if(ErrCount>maxErr)
						{
							tester->SetFailed(); 
							str.Format("%s","TOO MANY FAIL EXIT THIS TEST" );
							tester->DLog(AUTONUM,str);	
							break; //exit the test
						}
					}
				}
				awghsb->ReadRegister(slot, (AWGHSB_MEMDMA_STAT + awg_chan_offset)  ,  &readStatus); //check memdma status
				str.Format("%s%s ",chStr,"Read memDMA STATUS after finish Burst Read from MEMPORT");
				if(n == totalCount){readStatusLimitLO = readStatusLimitHI = 0x8000;}
				tester->DLog(AUTONUM,str,readStatus,readStatusLimitLO,readStatusLimitHI,U_HEX16);
			}
		}


		//----Reload different pattern-------------------------------------
		startAdr = address = 0;
		for(k = 0; k< (unsigned int)(totalCount/4); k++)
		{
			address = k * 4 ;
			writeArray[address +0] = 0xAAAA;						
			writeArray[address +1] = 0x0000;  
			writeArray[address +2] = 0x5555; 
			writeArray[address +3] = 0xFFFF;
		}	
		str.Format("%s%s 0x%x,0x%x,0x%x,0x%x",chStr,"----RELOAD DIFFERENT PATTERN--", writeArray[0],writeArray[1],writeArray[2],writeArray[3]);
		tester->DLog(AUTONUM,str);

		if (driver)
		{
			awghsb->Load16BitData(slot, chan, startAdr, totalCount, complexData, writeArray,  1); 	//use driver
		}
		
		if (burstRead)
		{
			str.Format("%s%s",chStr,"---------------------------------------------------------");
			tester->DLog(AUTONUM,str);
			str.Format("%s%s",chStr,"******BURST READ AFTER RESET MEMDMA*********");
			tester->DLog(AUTONUM,str);
			int stepAddress = (256*1024) + 4; //512*1024;
			for(int adr = 0; adr < totalCount; adr+=stepAddress)
			{
				startAdr = adr;
				//awghsb->ReadBinary16BitDataByAddress(slot, chan, startAdr, (totalCount - adr), ReadwaveArray,complexData);
				awghsb->Read16BitData(slot, chan , startAdr, (totalCount - adr), ReadwaveArray,complexData);
				int startCount = 0; int stopCount = totalCount - adr;
				ErrCount = 0; //reset error count
				for(n = startCount; n<stopCount; n++)
				{
					CompwaveArray[n] = writeArray[n+adr] - ReadwaveArray[n];
					if(CompwaveArray[n] != 0x0)
					{
						str.Format("%s%s0x%x%s0x%x %s%d",chStr,"*WROTE =", writeArray[n], ",  *READ = ", ReadwaveArray[n], ", ReadCount = ", n );
						tester->DLog(AUTONUM,str,CompwaveArray[n],0x0000,0x0000,U_HEX16);		
						ErrCount++;
						if(ErrCount>maxErr)
						{
							tester->SetFailed();
							str.Format("%s","TOO MANY FAIL EXIT THIS TEST" );
							tester->DLog(AUTONUM,str);	
							break; //exit the test
						}
					}
				}
				awghsb->ReadRegister(slot, (AWGHSB_MEMDMA_STAT + awg_chan_offset)  ,  &readStatus); //check memdma status
				str.Format("%s%s ",chStr,"Read memDMA STATUS after finish Burst Read from MEMPORT");
				if(n == totalCount){readStatusLimitLO = readStatusLimitHI = 0x8000;}
				tester->DLog(AUTONUM,str,readStatus,readStatusLimitLO,readStatusLimitHI,U_HEX16);
			}
			//--------Burst back small size
			str.Format("%s%s",chStr,"---------------------------------------------------------");
			tester->DLog(AUTONUM,str);
			str.Format("%s%s",chStr,"******BURST BACK SMALL SIZE*********");
			tester->DLog(AUTONUM,str);
			stepAddress = 4;
			for(unsigned int adr = 0; adr < 128; adr+=stepAddress)
			{
				startAdr = adr;
				//awghsb->ReadBinary16BitDataByAddress(slot, chan, startAdr, (totalCount - adr), ReadwaveArray,complexData);
				awghsb->Read16BitData(slot, chan , startAdr, (totalCount - adr), ReadwaveArray,complexData);
				int startCount = 0; int stopCount = totalCount - adr;
				ErrCount = 0; //reset error count
				for(n = startCount; n<stopCount; n++)
				{
					CompwaveArray[n] = writeArray[n+adr] - ReadwaveArray[n];
					if(CompwaveArray[n] != 0x0)
					{
						str.Format("%s%s0x%x%s0x%x %s%d",chStr,"*WROTE =", writeArray[n], ",  *READ = ", ReadwaveArray[n], ", ReadCount = ", n );
						tester->DLog(AUTONUM,str,CompwaveArray[n],0x0000,0x0000,U_HEX16);	
						ErrCount++;
						if(ErrCount>maxErr)
						{
							tester->SetFailed();
							str.Format("%s","TOO MANY FAIL EXIT THIS TEST" );
							tester->DLog(AUTONUM,str);	
							break;//exit the test
						}
					}
				}
				awghsb->ReadRegister(slot, (AWGHSB_MEMDMA_STAT + awg_chan_offset)  ,  &readStatus); //check memdma status
				str.Format("%s%s ",chStr,"Read memDMA STATUS after finish Burst Read from MEMPORT");
				if(n == totalCount){readStatusLimitLO = readStatusLimitHI = 0x8000;}
				tester->DLog(AUTONUM,str,readStatus,readStatusLimitLO,readStatusLimitHI,U_HEX16);
			}
		}
	}//end new firmware
	else //old firmware
	{
		N = 8*1024*1024;
		unsigned short *waveArray		= new unsigned short[N];
		if (chan == 2)
		{
			chStr = "Channel 2 ";
		}

		int k = 0;
		for(k = 0; k< N; k++)
		{
			if(k % 2 == 0)




			{
				waveArray[k] = 0x3555;  
			}
			else
			{
				waveArray[k] = 0x3AAA;
			}

		}
		awghsb->Load16BitData(slot, chan,0, N,0,waveArray, 1); 
		//awghsb->ReadBinary16BitDataByAddress(slot, chan, 0, N, ReadwaveArray,0);
		awghsb->Read16BitData(slot, chan , 0, N, ReadwaveArray,0);

		for(k = 0; k<N; k++)
		{
			CompwaveArray[k] = waveArray[k] - ReadwaveArray[k];
			if (DlogAll)
			{
				str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
				tester->DLog(AUTONUM,str,ReadwaveArray[k],waveArray[k],waveArray[k],U_HEX16);
				//tester->DLog(AUTONUM,str,readDataMem,0x1234,0x1234,U_HEX16);
				tester->DLog(AUTONUM,str,CompwaveArray[k],0x0000,0x0000,U_HEX16);
				if(CompwaveArray[k] != 0)
				{
					ErrCount++;
				}
				else;
			}
			else
			{
				if(CompwaveArray[k] != 0)
				{
					str.Format("%s%s0x%x ",chStr,"Memory Test - @ Addr: ", k);
					tester->DLog(AUTONUM,str,ReadwaveArray[k],waveArray[k] & 0xF,waveArray[k] & 0xF,U_HEX16);
					tester->DLog(AUTONUM,str,CompwaveArray[k],0x0000,0x0000,U_HEX16);
					ErrCount++;
				}
			}
		}
		str.Format("%s Fail Count", chStr);
		tester->DLog(AUTONUM,str,ErrCount,0,0,U_INT);
		delete [] waveArray;
	}//end old firmware
	delete [] writeArray;
	delete [] ReadwaveArray;
	delete [] CompwaveArray;
	delete [] waveArray32;
	delete [] ReadwaveArray32;
	delete [] CompwaveArray32;
}


//-----------------------------------------------------------------
void countDownPattern(unsigned int numPoint, unsigned short *patternArray)
{
	unsigned int numQuadWords = (unsigned int)(numPoint/4); //pattern counter 
	unsigned int i = 0;
	for(i = 0; i <numQuadWords; i++)
	{
		patternArray[i*4]   = 0xFFFF;						
		patternArray[i*4+1] = 0xFFFF - (numQuadWords - 1 - i);  //num quad -1
		patternArray[i*4+2] = 0x0000; 
		patternArray[i*4+3] = ~patternArray[i*4+1];
	}

}
	/*
///============================================================
//{ TestScape Parameters Auto Generated
    int maxFailCount = GetParmInt ("FAIL COUNT");
    BOOL  doubleRead = GetParmBool ("Double Read");
//} TestScape Parameters

// Start writing your test function here.
	//int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber(AWGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");
//	BOOL DlogAll = tester->GetParmBool("DLOG_ALL");
	int failCount = 0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	dStr  = "Single Read";

   	USHORT N = 1024;
	//ULONG N = 10;
	UINT StartAddr = 0;
	UINT ErrCount  = 0;
	
    unsigned short *ReadwaveArray	= new unsigned short[N];
    unsigned short *CompwaveArray	= new unsigned short[N];
	



}

*/

