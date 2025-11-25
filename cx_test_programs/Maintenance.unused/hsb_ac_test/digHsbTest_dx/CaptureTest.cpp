// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void CaptureTest() 
{
	//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	double sampleArray[2] = {102.4e6, 50.0e6};
	unsigned int i = 0;
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readData   = 0x0;
	STEPREG writeData  = 0x0000;

	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	
	double sampleFreq = 0.0;
	unsigned int startAdr = 0;
	STEPREG startAdrHi = 0x0000;
	STEPREG startAdrLo = 0x0000;
	
	unsigned int length = 0;
	// Tester, slot, channel orientation:
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote  = tester->GetModeVarString("NOTE");
	CString strName  = tester->GetParmString("TESTNAME");
	int slot		 = GetSlotNumber(DIGHSB);
	int digChan		 = tester->GetParmInt("DIG_CHANNEL");
	int awgChan		 = tester->GetParmInt("AWG_CHANNEL");
	int    N		 = tester->GetParmInt("NUMPOINTS");
	bool complexData = (tester->GetParmBool("COMPLEX")     != FALSE);
	bool dataSize    = (tester->GetParmBool("SIZE_32")     != FALSE);
	BOOL driver      =  tester->GetParmBool("DRIVER");
	BOOL synbus      = (tester->GetParmBool("SYN_TRIG");
	bool singleMode  = (tester->GetParmBool("SINGLE_MODE") != FALSE);
	
	int newFIRM      = 1;
	float tOut       = 100.0e-3;
	bool checkTimeout= true;
	// Board Init:
	//dighsb->BoardInit(slot);
	
	//---Set memoty for capture from DSP domain
 	STEPREG dig_chan_offset			= 0x00;
	STEPREG dig_mem_port_offset     = 0x104;
	if (digChan == 2)
	{
		chStr = "Channel 2 ";
		dig_mem_port_offset = 0x184;
		dig_chan_offset     = 0x080;
	}

	STEPREG readStatus = 0x0;
	int readStatusLimit = 0x0;
	int binRes = 100;

	//---Parameters:
	unsigned short *ReadwaveArray	= new unsigned short[N];
	int *ReadwaveArrayInt	= new int[N];
	int loopCount  = 0;
for(int index = 0; index<2; index++)
{
		sampleFreq = sampleArray[index];//102.4 MHz; //100 MHz; //104.8576 MHz;//
		
		N = (int)(sampleFreq/binRes);
		int totalCount = N;
		startAdr   = 0x000000;
		
		//---Calculate length to program MEMDMA registers base on data TYPE
		int dataType =  (int)complexData <<1;
		int modeBits = ((int)dataSize) | dataType; 

		//---Set offset and connection
		DIGHSB_OFFSET_TYPE offSetType = DIGHSB_OFFSET_GND;
		dighsb->SetOffsetReference(slot, digChan,offSetType,0.0);
		
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV;   //gain x1
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A;//    //DIGHSB_CONN_DUT_SE_P_A, DIGHSB_CONN_DUT_SE_N_A,  DIGHSB_CONN_DUT_DIFF_A,     
 		DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
		dighsb->Connect(slot, digChan, connect, range, filter);

	//---Select sampling clock:
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		
		tester->WaitmSec(20);

		//---Dlog Number of point capture
		str.Format("%s%s%d ",chStr,"Number of point N= ",N);
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		//---Read back QKCAL
		dighsb->ReadRegister(slot,  DIGHSB_MEMDMA_DELAY + dig_chan_offset,  &readStatus); //read back QKCAL
		str.Format("%s%s ",chStr,"Read DSPDMA status");
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);

		
		if (driver)
		{
			// Start collecting ADC samples (immediate PC trigger mode):
			dighsb->DefineWaveform(slot, digChan, "Wave",startAdr, (N), 1);
			dighsb->Start(slot, digChan, "Wave", false);
			tOut = ((float)N/sampleFreq) * 5.0;
			checkTimeout = (dighsb->Wait(slot, digChan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}
		}

		if ( !driver )
		{
			dighsb->DefineWaveform(slot, digChan, "Wave",startAdr, (N), 1);
			//---Reset MEMDMA--------------------------------------------------
			dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
			
			configMemAddr( slot, digChan, N, startAdr);
			
			dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_SRC + dig_chan_offset),  1);	//switch mux data DSP->MEM
			tester->WaitmSec(10);
			dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_WR + dig_chan_offset),   1); //Write Command

			//---Monitor and Dlog status of DSPDMA-----------------------------
			dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_STAT + dig_chan_offset,  &readStatus); //read back STATUS
			str.Format("%s%s ",chStr,"Read DSPDMA status");
			tester->DLog(AUTONUM,str,readStatus,U_HEX16);
			if(readStatus == 1) //reset DSPDMA 
			{
				//dighsb->WriteRegister(slot, DIGHSB_DSPDMA_RST + dig_chan_offset, 1); //RESET
			}

			//---Setup DSPDMA to get data from ADC then Xfer to MEMDMA
			configDSPDMA(slot, digChan, N, singleMode, modeBits, loopCount);
			//---Arm ADC-----------------------------------------
			dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + dig_chan_offset, 0); //ARM
		
		
			if(synbus)
			{
				//dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + dig_chan_offset, 2); //synbus trigger source enable
				dighsb->ConnectSyncTrigger(slot, digChan,DIGHSB_SYNC_SINGLESTEP, (SYNCBUS_LINE)(SYNCBUS_LINE_1));//only this option  
																										//can connect to syn trigger register
				//dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + dig_chan_offset, 1); //synbus trigger 1
				dighsb->Start(slot, digChan, "Wave", true);
				//use synbus to trigger
				unsigned int sbaSlot = SbaSlotForCageSlot(slot);
				unsigned int oviSlot = OviSlotForCageSlot(slot);
				sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));
				sba->WaitmSec(10);    
				//generate SSBA trigger
				sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));
				tOut = ((float)N/sampleFreq) * 5.0;
				checkTimeout = (dighsb->Wait(slot, digChan, tOut) != STISTATUS_OK);
				if(checkTimeout == true)
				{
					str.Format("%s%", "chan%d capture time out", digChan);
					tester->DLog(AUTONUM, str);
				}
			}
			else
			{	//CPU trigger

				if(singleMode == true)
				{
					int loopTrig = 0;
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_MODE+ dig_chan_offset, 1); //SINGLE MODE
					for(loopTrig = 0; loopTrig <length; loopTrig++)
					{
						dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //TRIG
					}
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_MODE+ dig_chan_offset, 0); //RESET SINGLE MODE
				}
				else
				{
						dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //TRIG
				}
			}
		}
		//---Monitor status before stop
		do 
		{
			dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_STAT + dig_chan_offset,  &readStatus); //read back DSPDMA status
		} while ((readStatus & 0x00f) != 0x1);
			
			//---Stop Capture-------------------------------
			dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP + dig_chan_offset, 1); //TRIG

			//---Read Data Back from Memory-----------------
			str.Format("%s%s",chStr,"---------------------------------------------------------");
			tester->DLog(AUTONUM,str);
			str.Format("%s%s",chStr,"******CAPTURE 10MHZ TONE*********");
			tester->DLog(AUTONUM,str);
			//dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
		
		if ( !driver )
		{
			//driver
			//dighsb->ReadBinary16BitDataByAddress(slot, digChan, startAdr, (totalCount), ReadwaveArray,complexData);
			/*
			dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RD + dig_chan_offset),   1);   //read command
			for (unsigned int n = 0; n < (N); n++)
			{
				dighsb->ReadRegister(slot,  0x104 + dig_chan_offset,  &readStatus); 
				ReadwaveArrayInt[n] = (int)(readStatus);
				if(ReadwaveArrayInt[n] > 0x7fff)
				{
					ReadwaveArrayInt[n]  = ReadwaveArrayInt[n] - 0x10000;
				}
							
				//value = ((float) (ReadwaveArrayInt[n] & 0x7fff)) / 8192.0;
				//if ((ReadwaveArrayInt[n] & 0x2000) != 0) { value = value - 2.0; }
				//fArray[n] = value;
			}*/
		}
		if (driver)
		{
			dighsb->SetCalType(slot, digChan,DIGHSB_NO_CAL);
			//dighsb->ReadByAddress(slot, digChan,0, N, fArray, NULL, 0,1);
			dighsb->ReadWaveform(slot, digChan, "Wave", fArray, NULL,  (N), startAdr, 1);
		}
		dighsb->ReadRegister(slot, (DIGHSB_MEMDMA_STAT + dig_chan_offset)  ,  &readStatus); //check memdma status
		if(readStatus != 0x8000)
		{
			str.Format("%s%s ",chStr,"Read memDMA STATUS after finish Burst Read from MEMPORT");
			tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		}
		//----Plot spectrum--------------------------------------------
		float *freqArray = new float[N/2];
		for(int j = 0; j<N/2; j++)
		{
			freqArray[j] = j*binRes;
		}
		
		bool rmsBool = false;
		float *MagTemp  = new float[N/2];  
		float *pwrSpec  = new float[N/2];
		LogdBm(N,50, fArray, MagTemp);
		
		double Ftone = 10 MHz;
		int toneBin  = CalculateBin(N, sampleFreq, &Ftone);
			
		float outSINAD_dB    = 0.0;
		float outSNHR_dB     = 0.0;
		float outSFDR_dB     = 0.0;
		float outTHD_dB      = 0.0;
		
		float ampLoLimit	= 5.0;		float ampUpLimit	= 10.0;
		float thdLoLimit	= -160.0;	float thdUpLimit	= -50.0;
		float sinadLoLimit  = 50.0;		float sinadUpLimit  = 160.0;
		float snhrLoLimit	= 50.0;		float snhrUpLimit	= 160.0;
		float sfdrLolimit	= 70.0;		float sfdrUpLimit	= 160.0;
		char tempChar3[550];
		AC(N, toneBin, fArray, sampleFreq, Ftone, outTHD_dB, outSINAD_dB, 
						outSNHR_dB, outSFDR_dB, pwrSpec, false, tempChar3);
		
		str.Format("%s%s%10.6f",chStr,"SAMPLING FREQ = ", sampleFreq/1e6);
		tester->DLog(AUTONUM,str);

		str.Format("%s%d%s%10.6f%s", "digChan", digChan, " THD   at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit, U_dB);
		str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SINAD at ", (Ftone/1e6), "MHz"); 
		tester->DLog(AUTONUM, str, outSINAD_dB, sinadLoLimit, sinadUpLimit, U_dB);
		str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SNHR  at ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrUpLimit, U_dB);
		str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SFDR  at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLolimit, sfdrUpLimit, U_dBc);
		
		delete []MagTemp;
		delete []freqArray;
		delete []pwrSpec;
		tester->WaitmSec(10);
	}

}
//=====================================================================================================
//=====================================================================================================
//=====================================================================================================
//=====================================================================================================
extern "C" TESTAPP_API void LoopTest() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
//================================================
	unsigned int length = 0;
	// Tester, slot, channel orientation:
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote  = tester->GetModeVarString("NOTE");
	CString strName  = tester->GetParmString("TESTNAME");
	int slot		 = GetSlotNumber(DIGHSB);
	int digChan		 = tester->GetParmInt("DIG_CHANNEL");
	int awgChan		 = tester->GetParmInt("AWG_CHANNEL");
	int binRes       = tester->GetParmInt("BIN_RES");
	bool complexData = (tester->GetParmBool("COMPLEX")     != FALSE);
	bool dataSize    = (tester->GetParmBool("SIZE_32")     != FALSE);
	BOOL driver      = tester->GetParmBool("DRIVER");
	BOOL synbus      = tester->GetParmBool("SYN_TRIG");
	bool singleMode  = (tester->GetParmBool("SINGLE_MODE") != FALSE);
	int loop		 = tester->GetParmInt("LOOP");
	int newFIRM      = 1;
	int count        = 0;
	bool checkTimeout= true;
	float tOut       = 50.0e-3;
	//--------------------------------------------------
	double sampleArray[2] = {102.4e6, 50.0e6};
	unsigned int i = 0;
	STEPREG chanAdrOffset = 0x0;	
	
	
	float value;
	CString str;
	double sampleFreq = 0.0;
	unsigned int startAdr = 0;
	
	//---Set memoty for capture from DSP domain
 	STEPREG dig_chan_offset		= 0x00;
	STEPREG dig_mem_port_offset = 0x104;
	if (digChan == 2)
	{
		dig_mem_port_offset = 0x184;
		dig_chan_offset     = 0x080;
	}

	STEPREG readStatus = 0x0;
	int readStatusLimit= 0x0;
	unsigned int N;
	//---Parameters:
	//unsigned short *ReadwaveArray	= new unsigned short[N];
	//int *ReadwaveArrayInt	= new int[N];
	int loopCount  = 0;
	
	for(int index = 0; index<2; index++)
	{
		sampleFreq = sampleArray[index];//102.4 MHz; //100 MHz; //104.8576 MHz;//
		
		N = (int)(sampleFreq/binRes);
		int totalCount = N;
		startAdr   = 0x000000;
		
		//---Calculate length to program MEMDMA registers base on data TYPE
		int dataType =  (int)complexData <<1;
		int modeBits = ((int)dataSize) | dataType; 
		 
 		//---Set offset and connection
		DIGHSB_OFFSET_TYPE offSetType = DIGHSB_OFFSET_GND;
		dighsb->SetOffsetReference(slot, digChan,offSetType,0.0);
		
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV;   //gain x1
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A;//    //DIGHSB_CONN_DUT_SE_P_A, DIGHSB_CONN_DUT_SE_N_A,  DIGHSB_CONN_DUT_DIFF_A,     
 		DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
		dighsb->Connect(slot, digChan, connect, range, filter);

		//---Select sampling clock:
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(20);

		//---Dlog Number of point capture
		str.Format("Chan.%d %s%d ",digChan,"Number of point N= ",N);
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		//---Read back QKCAL
		dighsb->ReadRegister(slot,  DIGHSB_MEMDMA_DELAY + dig_chan_offset,  &readStatus); //read back QKCAL
		str.Format("Chan.%d %s ",digChan,"Read QKCAL status");
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		
		if(!synbus )
		{
			// Start collecting ADC samples (immediate PC trigger mode):
			dighsb->DefineWaveform(slot, digChan, "Wave",startAdr, (N), 1);
			dighsb->Start(slot, digChan, "Wave", false);
			tOut = ((float)N/sampleFreq) * 5.0;
			checkTimeout = (dighsb->Wait(slot, digChan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}
		}

		if(synbus)
		{
			dighsb->DefineWaveform(slot, digChan, "Wave",startAdr, (N), loop, 1);
			dighsb->ConnectSyncTrigger(slot, digChan,DIGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1));//only this option  																		//can connect to syn trigger register
			dighsb->Start(slot, digChan, "Wave", true);
			//use synbus to trigger
			unsigned int sbaSlot = SbaSlotForCageSlot(slot);
			unsigned int oviSlot = OviSlotForCageSlot(slot);
			sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));
			sba->WaitmSec(10);    
			//generate SSBA trigger
			tOut = ((float)N/sampleFreq) * 10;
			if(loop>1)
			{
				for(count = 0; count<loop; count++)
				{
					sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));
					sba->WaitmSec(tOut * 1000);
					//wait for dsp dig timeout
					//do 
					//{
					//	dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_LOOP_CNT + dig_chan_offset,  &readStatus); //read back DSPDMA status
					//} while ((readStatus & 0x00f) != count+1);
				}
			}
		}

		//---wait for memory done
		tOut = ((float)N/sampleFreq) * 10;
		checkTimeout = (dighsb->Wait(slot, digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%%d", "chan%d capture time out at loop number", digChan, count);
			tester->DLog(AUTONUM, str);
		}

		//---Monitor status before stop
		do 
		{
			dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_STAT + dig_chan_offset,  &readStatus); //read back DSPDMA status
		} while ((readStatus & 0x00f) != 0x1);

		//---Read Data Back from Memory-----------------
		str.Format("Chan%d%s",digChan,"---READ BACK FROM MEM ALL DONE NOW DO CALCULATION----");
		tester->DLog(AUTONUM,str);
		str.Format("Chan.%d%s",digChan,"******CAPTURE 10MHZ TONE*********");
		tester->DLog(AUTONUM,str);
		
		dighsb->ReadWaveform(slot, digChan, "Wave", fArray, NULL,  0, startAdr, 1);
		//Read back memory status
		dighsb->ReadRegister(slot, (DIGHSB_MEMDMA_STAT + dig_chan_offset)  ,  &readStatus); //check memdma status
		if(readStatus != 0x8000)
		{
			str.Format("Chan.%d%s ", digChan,"Read memDMA STATUS after finish Burst Read from MEMPORT");
			tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		}

		//=====Slice fArray to plot spectrum================================
		float *freqArray = new float[N/2];
		for(int j = 0; j<(int)(N/2); j++) //get freqFreq in x axis
		{
			freqArray[j] = j*binRes;
		}

		int startDex = 0;
		int stopDex  = 0;
		int stepDex  = 1;
		for(int index = 1; index<=loop; index++)
		{
			float *timeArray = new float[N];
			startDex = stopDex;
			stopDex  = N*index; 
			float *MagTemp  = new float[N/2];  
			ArrayGetVals((N*loop), startDex, (stopDex-1), stepDex, fArray ,timeArray);
			LogdBm((N),50, timeArray ,MagTemp);
		
			//----Plot spectrum--------------------------------------------
			bool rmsBool = false;
			float *pwrSpec  = new float[N/2];
			
			double Ftone = 10 MHz;
			int toneBin  = CalculateBin(N, sampleFreq, &Ftone);
				
			float outSINAD_dB   = 0.0;
			float outSNHR_dB    = 0.0;
			float outSFDR_dB    = 0.0;
			float outTHD_dB     = 0.0;
			
			float ampLoLimit	= 5.0;		float ampUpLimit	= 10.0;
			float thdLoLimit	= -160.0;	float thdUpLimit	= -50.0;
			float sinadLoLimit  = 50.0;		float sinadUpLimit  = 160.0;
			float snhrLoLimit	= 50.0;		float snhrUpLimit	= 160.0;
			float sfdrLolimit	= 70.0;		float sfdrUpLimit	= 160.0;
			char tempChar3[550];
			AC(N, toneBin, timeArray, sampleFreq, Ftone, outTHD_dB, outSINAD_dB, 
							outSNHR_dB, outSFDR_dB, pwrSpec, false, tempChar3);
			
			str.Format("Chan.%d%s%10.6f loop %d",digChan,"SAMPLING FREQ = ", sampleFreq/1e6, index);
			tester->DLog(AUTONUM,str);

			str.Format("%s%d%s%10.6f%s", "digChan", digChan, " THD   at   ", (Ftone/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit, U_dB);
			str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SINAD at ", (Ftone/1e6), "MHz"); 
			tester->DLog(AUTONUM, str, outSINAD_dB, sinadLoLimit, sinadUpLimit, U_dB);
			str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SNHR  at ", (Ftone/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrUpLimit, U_dB);
			str.Format("%s%d%s%10.6f%s", "digChan", digChan, " SFDR  at   ", (Ftone/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLolimit, sfdrUpLimit, U_dBc);
			
			delete []MagTemp;
			delete []pwrSpec;
			delete []timeArray;
			tester->WaitmSec(10);
		}//endfor Index to break loop
		delete []freqArray;
	}//endfor sample clock
}//end test program
//========================================================================
//========================================================================
//========================================================================
//========================================================================
extern "C" TESTAPP_API void SingleStepTest() 
{
    unsigned int i = 0;
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy;
	STEPREG readData = 0x0;
	STEPREG writeData = 0x0000;
	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	
	double sampleFreq = 0.0;
	unsigned int startAdr = 0;
	STEPREG startAdrHi = 0x0000;
	STEPREG startAdrLo = 0x0000;
	
	unsigned int length = 0;
	STEPREG lengthHi    = 0x0000;
	STEPREG lengthLo    = 0x0000;
	STEPREG dsplengthHi = 0x0000;
	STEPREG dsplengthLo = 0x0000;

    // Tester, slot, channel orientation:
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote  = tester->GetModeVarString("NOTE");
	CString strName  = tester->GetParmString("TESTNAME");
	int slot		 = GetSlotNumber(DIGHSB);
	int digChan		 = tester->GetParmInt("DIG_CHANNEL");
	int awgChan		 = tester->GetParmInt("AWG_CHANNEL");

	int    N		 = tester->GetParmInt("NUMPOINTS");
	bool complexData = (tester->GetParmBool("COMPLEX")     != FALSE);
	bool dataSize    = (tester->GetParmBool("SIZE_32")     != FALSE);
	BOOL driver      = tester->GetParmBool("DRIVER");
	BOOL synbus      = tester->GetParmBool("SYN_TRIG");
	bool singleMode  = (tester->GetParmBool("SINGLE_MODE") != FALSE);
	// Board Init:
	//dighsb->BoardInit(slot);

	float current_limit = 30e-3f;
	float  ovi_volts    = 0.15;  
	unsigned int sbaSlot = SbaSlotForCageSlot(slot);
	unsigned int oviSlot = OviSlotForCageSlot(slot);


	//---Parameters:
	unsigned short *ReadwaveArray	= new unsigned short[N];
	int loopCount  = 0;
	int totalCount = N;
	sampleFreq = 104.8576 MHz;//102.4 MHz;
    startAdr   = 0x000000;
	
	//---Calculate length to program MEMDMA registers base on data TYPE
	int dataType =  (int)complexData <<1;
	int modeBits = ((int)dataSize) | dataType; 

	length     = N/4 - 1;
	int binRes = (int)(sampleFreq/N);
 
    startAdrHi  = ((STEPREG) ((startAdr & 0x7f0000) >> 16));
    startAdrLo  = ((STEPREG) ((startAdr & 0x00ffff)      ));
	lengthHi    = ((STEPREG) ((length & 0x7f0000) >> 16));
	lengthLo    = ((STEPREG) ((length & 0x00ffff)      ));
	
	dsplengthHi = ((STEPREG) ((N & 0x7f0000) >> 16));
	dsplengthLo = ((STEPREG) ((N & 0x00ffff)      ));
	
	//---Set 
 	STEPREG dig_chan_offset			= 0x00;
	STEPREG dig_mem_port_offset     = 0x104;
	if (digChan == 2)
	{
		chStr = "Channel 2 ";
		dig_mem_port_offset = 0x184;
		dig_chan_offset     = 0x080;
	}

	STEPREG readStatus = 0x0;
	int readStatusLimit = 0x0;

    //---Select sampling clock:
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	tester->WaitmSec(20);

	//---Set offset and connection
	DIGHSB_OFFSET_TYPE offSetType = DIGHSB_OFFSET_GND;
	dighsb->SetOffsetReference(slot, digChan,offSetType,0.0);

	// Connect DIGHSB Channel 1 to Analog Bus Line 1 x1 no filter
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_75V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A;//    //DIGHSB_CONN_DUT_SE_P_A, DIGHSB_CONN_DUT_SE_N_A,  DIGHSB_CONN_DUT_DIFF_A,     
 	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(slot, digChan, connect, range, filter);
	tester->WaitmSec(100);

	// Setup OVI to 0 Volts on CH 1  
	ovi->SetVoltage (oviSlot, OVI_CHAN1, 0.0f, current_limit, -current_limit, VI_RANGE_1A );
	// Gate On OVI
	ovi->GateOn(oviSlot);
	// Connect OVI Channel 1 to Analog Bus Line 1
	ovi->ConnectAnalog(oviSlot, OVI_CHAN1, OVI_LOCAL);
	// Connect OVI Local Ground Sense (otherwise ~25mV offset!!)
	ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);  

	//---Dlog Number of point capture
	str.Format("%s%s%d ",chStr,"Number of point N= ",N);
	tester->DLog(AUTONUM,str,readStatus,U_HEX16);
	
	if (driver)
	{
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->DefineWaveform(slot, digChan, "Wave",startAdr, N, 1);
		//dighsb->Start(slot, digChan, "Wave", false);
		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 5.0;
		bool checkTimeout = (dighsb->Wait(slot, digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%", "chan%d capture time out", digChan);
			tester->DLog(AUTONUM, str);
		}
	}

	if ( !driver )
	{
		//---Reset MEMDMA--------------------------------------------------
		dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
		
		configMemAddr( slot, digChan, length, startAdr);
		dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_SRC + dig_chan_offset),  1);				//switch mux data DSP->MEM
		tester->WaitmSec(10);
		dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_WR + dig_chan_offset),   1);             //Write Command

		//---Monitor and Dlog status of DSPDMA-----------------------------
		dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_STAT + dig_chan_offset,  &readStatus); //read back QKCAL
		str.Format("%s%s ",chStr,"Read DSPDMA status");
		tester->DLog(AUTONUM,str,readStatus,U_HEX16);
		if(readStatus == 1) //reset DSPDMA 
		{
			//dighsb->WriteRegister(slot, DIGHSB_DSPDMA_RST + dig_chan_offset, 1); //RESET
		}

		//---Setup DSPDMA to get data from ADC then Xfer to MEMDMA
		configDSPDMA(slot, digChan, length, singleMode, modeBits, loopCount);

		//---Arm ADC-----------------------------------------
		dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + dig_chan_offset, 0); //ARM
	    
		if(synbus)
		{
			dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + dig_chan_offset, 1); //synbus trigger source enable

			dighsb->ConnectSyncTrigger(slot, digChan,DIGHSB_SYNC_SINGLESTEP, (SYNCBUS_LINE)(SYNCBUS_LINE_1));//only this option  
																											//can connect to syn trigger register
			dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + dig_chan_offset, 1); //synbus trigger 1
			//use synbus to trigger
			sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));
			sba->WaitmSec(10);    
			//generate SSBA trigger
			sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1));

		}
		else
		{	//CPU trigger
			if(singleMode == true)
			{
				unsigned int loopTrig = 0;
				dighsb->WriteRegister(slot, DIGHSB_DSPDMA_MODE + dig_chan_offset, 1); //single mode
				for(loopTrig = 0; loopTrig <length; loopTrig++, ovi_volts+=0.05)
				{
				    // Setup OVI to Force Voltage on CH 1  
				    ovi->SetVoltage (oviSlot, OVI_CHAN1, ovi_volts, current_limit, -current_limit, VI_RANGE_1A);
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //TRIG
				}
				dighsb->WriteRegister(slot, DIGHSB_DSPDMA_MODE + dig_chan_offset, 1); //reset single mode
			}
			else
			{
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //TRIG
			}
		}
		//---Monitor status before stop
		do 
		{
			dighsb->ReadRegister(slot,  DIGHSB_DSPDMA_STAT + dig_chan_offset,  &readStatus); //read back DSPDMA status
		} while ((readStatus & 0x00f) != 0x0);
		
		//---Stop Capture-------------------------------
		dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_STOP + dig_chan_offset, 1); //TRIG

		//---Read Data Back from Memory-----------------
		str.Format("%s%s",chStr,"---------------------------------------------------------");
		tester->DLog(AUTONUM,str);
		str.Format("%s%s",chStr,"******BURST READ AFTER RESET MEMDMA*********");
		tester->DLog(AUTONUM,str);
		dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
	}
	if ( !driver )
	{
		dighsb->ReadBinary16BitDataByAddress(slot, digChan, startAdr, totalCount, ReadwaveArray,complexData);
		//---Convert to float-------------------------------
		for (int n = 0; n < N; n++)
		{
			value = ((float) (ReadwaveArray[n] & 0x7fff)) / 8192.0;
			if ((ReadwaveArray[n] & 0x2000) != 0) { value = value - 2.0; }
			fArray[n] = value;
		}
	}
	if (driver)
	{
		dighsb->SetCalType(slot, digChan,DIGHSB_NO_CAL);
		//dighsb->ReadByAddress(slot, digChan,0, N, fArray, NULL, 0,1);
		dighsb->ReadWaveform(slot, digChan, "Wave", fArray, NULL,  N, startAdr, 1);
	}

	//----Plot spectrum--------------------------------------------
	float *freqArray = new float[N/2];
	for(int j = 0; j<N/2; j++)
	{
		freqArray[j] = j*binRes;
	}
	
	float *MagTemp  = new float[N/2];  
	LogdBm(N,50, fArray, MagTemp);
	
	delete []MagTemp;
	delete []freqArray;
    tester->WaitmSec(10);
}





