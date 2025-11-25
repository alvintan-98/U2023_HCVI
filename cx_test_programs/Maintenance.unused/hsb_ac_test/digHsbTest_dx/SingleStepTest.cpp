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
	bool    complexData = (tester->GetParmBool("COMPLEX")     != FALSE);
	bool    dataSize    = (tester->GetParmBool("SIZE_32")     != FALSE);
	BOOL    driver      = tester->GetParmBool("DRIVER");
	BOOL    synbus      = tester->GetParmBool("SYN_TRIG");
	bool    singleMode  = (tester->GetParmBool("SINGLE_MODE") != FALSE);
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
	
	if(driver)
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

	if( !driver )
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
				int loopTrig = 0;
				for(loopTrig = 0; loopTrig <length; loopTrig++, ovi_volts+=0.05)
				{
				    // Setup OVI to Force Voltage on CH 1  
				    ovi->SetVoltage (oviSlot, OVI_CHAN1, ovi_volts, current_limit, -current_limit, VI_RANGE_1A);
					dighsb->WriteRegister(slot, DIGHSB_DSPDMA_CPU_TRIG + dig_chan_offset, 0); //TRIG
				}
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
		for (unsigned int n = 0; n < N; n++)
		{
			value = ((float) (ReadwaveArray[n] & 0x7fff)) / 8192.0;
			if ((ReadwaveArray[n] & 0x2000) != 0) { value = value - 2.0; }
			fArray[n] = value;
		}
	}
	if(driver)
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
