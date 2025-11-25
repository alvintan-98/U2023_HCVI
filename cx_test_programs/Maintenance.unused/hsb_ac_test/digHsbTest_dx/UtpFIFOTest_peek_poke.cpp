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


extern "C" TESTAPP_API void UtpFIFOTest() 
{   // 
//{ TestScape Parameters Auto Generated
    
	int maxFailCount = GetParmInt ("FAIL COUNT");
	bool  sixteenBits = (tester->GetParmBool("Sixteen_Bits")  != FALSE);
	bool  trigger     = (tester->GetParmBool("TRIGGER")       != FALSE);
	BOOL  dualChan    = tester->GetParmBool("DUALCHAN");

// Start writing your test function here.
	int sbaSlot = 1;
	int slot = GetSlotNumber(DIGHSB);
	int chan = tester->GetParmInt("CHANNEL");
	bool utpTestMode  = (tester->GetParmBool("UTP_TEST_MODE") != FALSE);
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//1000;

	double inputFreq = (double)(tester->GetParmFloat("INPUT_FREQ"));
	double startFreq = (double)(tester->GetParmFloat("START_FREQ"));//50e6;
	double stopFreq  = (double)(tester->GetParmFloat("STOP_FREQ"));//105e6;
	double stepFreq  = (double)(tester->GetParmFloat("STEP_FREQ"));//501e3;
	int indexStop    = tester->GetParmInt("NUM_UTP");//1000;
	int testNum      = tester->GetParmInt("TEST_NUM");//1000;
	int utpIndex     = 1; 
	int numUTP       = 512; 

	int failCount = 0;
	CString chStr;
	CString str;
	chStr = "Channel_1 ";
		
	STEPREG dig_chan_offset			= 0x00;
	STEPREG dig_mem_port_offset     = 0x104;
	if (chan == 2)
	{
		chStr = "Channel 2 ";
		dig_chan_offset     = 0x080;
	}
	int memMode  = 1;
	int dataMode = 0;
	if (sixteenBits == false)
	{
		memMode  = 2;
		dataMode = 1;
	}
   	int N = 1024;//131072 ;//128k
	//int numUTP = 1024;
	//int testNum = 0xFFFF; //0x2000;//0x40; //8192; //0xFFFF;//1;//2048;
	double sampleFreq = 0.0 ;
	unsigned long *ReadwaveArray32	= new unsigned long[N];
	//unsigned short *ReadwaveArray16	= new unsigned short[N];

	UINT StartAdr = 0;
	UINT ErrCount  = 0;
	STEPREG readData;

	//dighsb->BoardInit(slot);
	dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x3); //DISable  DSP clock 
	dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x7); //Enable  DSP clock 

	sampleFreq = 75e6; // sets the internal sample clock
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	//dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	DIGHSB_OFFSET_TYPE OffsetType = DIGHSB_OFFSET_GND; //DIGHSB_OFFSET_DAC;
	dighsb->SetOffsetReference(slot, chan, OffsetType, 0.0);//DIGHSB_OFFSET_DAC,0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_400MV;//DIGHSB_RANGE_1_25V;  //DIGHSB_RANGE_MAP[10];//  //gain x4 DIGHSB_RANGE_310MV; //
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//////DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	//dighsb->Connect(slot,chan,connect,range,filter); // connect path to have 50ohm system terminate for signal
	dighsb->Connect(slot,1,connect,range,filter);
	dighsb->Connect(slot,2,connect,range,filter);
	tester->WaitmSec(10);
	int chanLoop = 1;
	int tempChan = chan;
	
	//dighsb->EnablePointClockDivider(slot, 1);
	//dighsb->EnablePointClockDivider(slot, 2);
	//dighsb->DisablePointClockDivider(slot,  1);
	//dighsb->DisablePointClockDivider(slot,  2);
for(sampleFreq = startFreq; sampleFreq>stopFreq ; sampleFreq = sampleFreq + stepFreq) 
{	
		if(utpTestMode == false)
		{
			N = (int) sampleFreq /binResolution; 
		}
		dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(25);
		for(utpIndex = 2; utpIndex <=indexStop; utpIndex++)
		{
			numUTP = utpIndex;
			if(dualChan){chanLoop = 2;} //setup both chan
			for(int chanIndex = 1; chanIndex <=chanLoop ; chanIndex++)
			{
				if(chanIndex == 1 && chan == 1) {dig_chan_offset = 0x0;}
				else {dig_chan_offset = 0x80; chan = 2;}

				//---Define waveform----------------------------------------------
				dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, sixteenBits);
				tester->WaitmSec(1);
				//dighsb->Start(slot, chan, "Wave", trigger, false, numUTP);
							
				//---Reset MEMDMA--------------------------------------------------
				dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
				
				//---Config Mem----------------------------------------------------
				configMemAddr( slot, chan, N*memMode, StartAdr); //N*2
				
				dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_SRC + dig_chan_offset),  1);	//switch mux data DSP->MEM
				tester->WaitmSec(10);
				dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_WR + dig_chan_offset),   1); //Write Command

				//---Setup DSPDMA to get data from ADC then Xfer to MEMDMA---------
				configDSPDMA(slot, chan, N, false, dataMode, 1);
				
				//---Setup Decimation-----------------------------------------------
				//---Using DDC_FIR-----------------------------------------------------
				//setup decimation FIR filter
				int DecRatio = 4;
				int decN = (int)(N/DecRatio);
				//dighsb->SetDecimationRatio(slot, chan, DecRatio);
				tester->WaitmSec(10);
				//---Config UTP-----------------------------------------------------
				if(numUTP >=2)
				{
					configUTP (slot, chan, (N), numUTP, utpTestMode); //config UTP
				}
				//write for point PCD
				int utpPCD = 0;
				dighsb->WriteRegister(slot, (0x16B + dig_chan_offset),  utpPCD); //Write Command
				//test reg
				dighsb->WriteRegister(slot, (DIGHSB_DSPDAT_REGTST + dig_chan_offset),   testNum); //Write Command
				chan = tempChan; //restore to start chan
			}
			//---Arm ADC and Start-----------------------------------------------
			if(trigger == true)  //syn trigger
			{
				if(dualChan){chanLoop = 2;} //setup both chan
				for(int chanIndex = 1; chanIndex <=chanLoop ; chanIndex++)
				{
					if(chanIndex == 1 && chan == 1) {dig_chan_offset = 0x0;}
					else {dig_chan_offset = 0x80;}
					//chan setup
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + dig_chan_offset, 2); //SYN ENA					tester->WaitmSec(5);
					tester->WaitmSec(5);
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_SEL_TRIG + dig_chan_offset, 2); //SYN ENA					tester->WaitmSec(5);
					tester->WaitmSec(5);
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + dig_chan_offset, 0); //ARM
					tester->WaitmSec(5);
				}
	
				sbaSlot = SbaSlotForCageSlot(slot);
				int synLine = 1;
				// setup sba
				sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
				sba->WaitmSec(10);    		
				//generate SSBA trigger
				sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
				tester->WaitmSec(500);
			}

			else //cpu trigger
			{
				if(dualChan)
				{
					//setup chan1
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM , 0); //ARM chan1
					tester->WaitmSec(5);
					
					//setup chan2
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + dig_chan_offset, 0); //ARM chan2
					tester->WaitmSec(5);
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SYN_ENA + dig_chan_offset, 0x10); //chan2 slave to chan1 trig
					tester->WaitmSec(5);
					dighsb->WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG , 0); //start on chan1
					tester->WaitmSec(10);
				}
				else
				{
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_ARM + dig_chan_offset, 0); //ARM
					tester->WaitmSec(5);
					dighsb->WriteRegister(slot,DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //start
					tester->WaitmSec(10);
				}
			}
			

			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 10.0*numUTP;
			bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("Channel%d capture time out", chan);
				tester->DLog(AUTONUM, str);
				exit(0);
			}
			bool DigOverange = dighsb->GetOverRangeFlag(slot, chan);
			if(DigOverange == true)
			{
				str.Format("Channel%d OVER RANGE", chan);
				tester->DLog(AUTONUM, str);
				exit(0);
			}
			
			if(utpTestMode == true)
			{
				unsigned long limit = (int)(testNum * numUTP /* *16 18msb aligned*/ * 32 /*32msb aligned*/ );
				unsigned short *ReadwaveArray16	= new unsigned short[N];
				dighsb->ReadBinary16BitData(slot, chan, "Wave",ReadwaveArray16);			
				//dighsb->ReadBinary32BitData(slot, chan, "Wave",ReadwaveArray32);			
				//dighsb->ReadWaveform(slot, chan, "Wave", fArray);
				ReadwaveArray32[0] = ((ReadwaveArray16[0] <<16) & 0xFFFF0000) | ReadwaveArray16[1];

				str.Format("%s%s%d%s%10.4f%s",chStr, "utpNum ",numUTP," Read32_at Fs=", (sampleFreq/1e6), "MHz");
				tester->DLog(AUTONUM,str,ReadwaveArray32[0], limit ,limit,U_HEX32);
				//str.Format("%s%s%d%s%10.4f%s",chStr, "utpNum ",numUTP," Read16_HI_at Fs=", (sampleFreq/1e6), "MHz");
				//tester->DLog(AUTONUM,str,ReadwaveArray16[0] , ((limit >>16)& 0x0000FFFF) ,((limit >>16)& 0x0000FFFF),U_HEX32);
				//str.Format("%s%s%d%s%10.4f%s",chStr, "utpNum ",numUTP," Read16_LO_at Fs=", (sampleFreq/1e6), "MHz");
				//tester->DLog(AUTONUM,str,ReadwaveArray16[1] , (limit& 0x0000FFFF) ,(limit& 0x0000FFFF),U_HEX32);
				
				if(dualChan)
				{
					//dighsb->ReadBinary32BitData(slot, 2, "Wave",ReadwaveArray32);			
					//str.Format("Channel_2%s%d%s%10.4f%s", "utpNum ",numUTP," Read32_at Fs=", (sampleFreq/1e6), "MHz");
					//tester->DLog(AUTONUM,str,ReadwaveArray32[0], limit ,limit,U_HEX32);
					dighsb->ReadBinary16BitData(slot, 2, "Wave",ReadwaveArray16);			
					ReadwaveArray32[0] = ((ReadwaveArray16[0] <<16) & 0xFFFF0000) | ReadwaveArray16[1];
					
					str.Format("Channel_2%s%d%s%10.4f%s", "utpNum ",numUTP," Read32_at Fs=", (sampleFreq/1e6), "MHz");
					tester->DLog(AUTONUM,str,ReadwaveArray32[0], limit ,limit,U_HEX32);
				
					//str.Format("Channel_2%s%d%s%10.4f%s", "utpNum ",numUTP," Read16_HI_at Fs=", (sampleFreq/1e6), "MHz");
					//tester->DLog(AUTONUM,str,ReadwaveArray16[0] , ((limit >>16)& 0x0000FFFF) ,((limit >>16)& 0x0000FFFF),U_HEX32);
					//str.Format("Channel_2%s%d%s%10.4f%s", "utpNum ",numUTP," Read16_LO_at Fs=", (sampleFreq/1e6), "MHz");
					//tester->DLog(AUTONUM,str,ReadwaveArray16[1] , (limit& 0x0000FFFF) ,(limit& 0x0000FFFF),U_HEX32);
				}
				delete[] ReadwaveArray16;
			}
			else
			{
				StiDigHsbBoard *board = NULL;
				(dighsb->GetBoard(slot))->SetCalibrated(CCV_NOT_RUN);
				dighsb->ReadWaveform(slot, chan, "Wave",fArray);//, N, StartAdr, SixteenBits);
				if(dualChan)
				{
					dighsb->ReadWaveform(slot, 2, "Wave",NULL,fArray2);//, N, StartAdr, SixteenBits);
				}
			}
			//int test = 0x7770;
			//test = ~(test);
			//test = test + 1;
			tester->WaitmSec(1);
		}
	}//end for loop
	dighsb->BoardInit(slot);
	delete[] ReadwaveArray32;
	
}
