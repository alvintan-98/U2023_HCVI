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

extern "C" TESTAPP_API void Marker() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	
	CString strNote   = tester->GetModeVarString("NOTE");
	CString strName   = tester->GetParmString("TESTNAME");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	bool  extClk      = tester->GetParmBool("EXT_CLK");
	bool  SixteenBits = tester->GetParmBool("Sixteen_Bits");
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");
	
	
	int slot = GetSlotNumber(DIGHSB);
	int chan = tester->GetParmInt("CHANNEL");
 	int awgSlot = GetSlotNumber(AWGHSB);
	int awgChan = chan;
	STEPREG readValue = 1;
	float upLimit = 80;
	float loLimit = 57;
	float fundLoLimit = 8;
	float fundHiLimit = 12;
	float snhrHiLimit = 80.0;
	float snhrLoLimit = 50.0;

	unsigned int N = 1024;
	int M = 1; 

	double sampleFreq		= 102.4e6 ;
	unsigned int StartAdr	= 0x1000; // Set capture memory start address
	float OffsetVolts		= 0.0;
	float digRangeFloat		= 1.0; // RANGE_FLOAT_MAP[range];
	double inputFreq		= 101.0e3; 
	int utpCount			= 1;
	float outSNHR_dB		= 0.0; 
	bool rmsBool			= false;
	int tempN				= N;
	int numUTP				= 1;


	float *MagTemp;
	float *MagSpec;
	int testNum = 2048;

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
	
	double awgFs      = 245.76e6;

//Setup for Clock==========================================
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);

	if(extClk == true)
	{
		awgFs = sampleFreq;
		awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
		dighsb->SetSampleRate(slot, DIGHSB_CLKSEL_EXT_SYS, sampleFreq);//DecRatio);
		tester->WaitmSec(clockWait);
	}
	
//===SETUP AWGHSB===========================================
	//setup AWG to source waveform
	unsigned int awgN = (int)(awgFs / binResolution);

	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_COAX_USER;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 0.75;	
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	tester->WaitmSec(30);
	float  *waveform  = new float[awgN];
	int awgM = 3111;
	CosineGenLocal (awgN, awgM, 0.99, -90.0, waveform);
	double Ftone = CalculateFtone(awgN, awgM, awgFs);

	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	tester->WaitmSec(10);
	awghsb->LoadWaveform(awgSlot, awgChan, 0, awgN, 0 ,waveform, waveform);//overide function will load 
	tester->WaitmSec(700);														                                    //to chan1 or chan2
	//awghsb->Start(awgSlot, awgChan, 0, awgN, 1, false); //start wag on syn trigger
	awghsb->Start(awgSlot, awgChan, 0, awgN, 0, false); //start wag on syn trigger
	delete[] waveform;

//===DIGHSB==================================================
		// Select sampling clock:
		//sampleFreq = 75.0e6;//105e6; // sets the internal sample clock
		N = (int)(sampleFreq / binResolution);
		DIGHSB_OFFSET_TYPE OffsetType = DIGHSB_OFFSET_GND; //DIGHSB_OFFSET_DAC;
		dighsb->SetOffsetReference(slot, chan, OffsetType, OffsetVolts);//DIGHSB_OFFSET_DAC,0.0);
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;  //DIGHSB_RANGE_MAP[10];//  //gain x4 DIGHSB_RANGE_310MV; //
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_SE_P_B;////DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_COAX_SYS; //
		DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
		dighsb->Connect(slot,chan,connect,range,filter); // connect path to have 50ohm system terminate for signal
		//digRangeFloat = RANGE_FLOAT_MAP[range];
		tester->WaitmSec(connectWait);
	
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, SixteenBits );
	
		inputFreq = Ftone;
		M  = CalculateBin(N, sampleFreq, &inputFreq);
		tester->WaitmSec(10);
		
		//===MARKER EXPERIMENT=======================================
		static const UINT masterVI = 2;
		int masterVIp = 5;
		int masterVIn = 6;
		float Vhigh = 50.0 mA;
		float Vlow  = 0.0 V;
		float VclamHi = 3.0;
		ovi->BoardInit(masterVI);
	
		ovi->GateOn      (masterVI, masterVIp);
		ovi->SetRelays   (masterVI, masterVIp, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->Connect     (masterVI, masterVIp, OVI_REMOTE);

		ovi->GateOn      (masterVI, masterVIn);
		ovi->SetRelays   (masterVI, masterVIn, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		ovi->Connect     (masterVI, masterVIn, OVI_REMOTE);		
		//bring trigger down
		ovi->SetCurrent  (masterVI, masterVIp, Vhigh, VclamHi, -2.0, OVI_RANGE_50MA);
		ovi->SetVoltage  (masterVI, masterVIn, Vlow, 500 mA, -500 mA);

		dighsb->Start(slot, chan, "Wave", 0,0);
		//generate marker
		ovi->SetCurrent  (masterVI, masterVIn, Vhigh, VclamHi, -2.0, OVI_RANGE_50MA);

		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 1000.0;
		bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);


//===END OVI SETTING===========================================		
		bool DigOverange = (dighsb->GetOverRangeFlag(slot, chan) != FALSE);
		if(DigOverange == true)
		{
			str.Format("Channel%d OVER RANGE", chan);
			tester->DLog(AUTONUM, str);
		}

		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, "Wave",NULL, fArray);//, N, StartAdr, SixteenBits);
		}
		else
		{
			dighsb->ReadWaveform(slot, chan, "Wave",fArray, NULL);//, N, StartAdr, SixteenBits);
		}

		MagTemp  = new float[(int)N/2];
		LogdBm(N,50, fArray ,MagTemp);
		
		MagSpec  = new float[(int)(N/2)];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array 	
		outSNHR_dB     = SNHR (N, M, MagSpec, 1);   
		delete[] MagSpec;


		str.Format("Chan.%d%s%4.1f%s%", chan, "fundamental Power at ", (Ftone/1e6), "MHz ");
		tester->DLog(AUTONUM, str, MagTemp[M], fundLoLimit, fundHiLimit, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);

//===READ BACK MARKER REG======================================
		dighsb->ReadRegister(slot, (0x105 + dig_chan_offset),  &readValue); //Read marker
		dighsb->ReadRegister(slot, (0x105 + dig_chan_offset),  &readValue); //Read marker

		str.Format("Chan.%d %s", chan, "Marker Address ");
		tester->DLog(AUTONUM, str, readValue, StartAdr, 0xFFFF, U_HEX16);

		dighsb->ReadRegister(slot, (0x12B + dig_chan_offset),  &readValue); //Read marker
	
		str.Format("Chan.%d %s", chan, "Marker Counter ");
		tester->DLog(AUTONUM, str, readValue, 1, 512, U_INT);

		//Marker set Low
		/* use masterVI to drive the inputs  */
		ovi->SetVoltage  (masterVI, masterVIp, Vlow,  500 mA, -500 mA);
		ovi->SetCurrent  (masterVI, masterVIn, Vhigh, VclamHi, -2.0, OVI_RANGE_50MA);
		ovi->GateOff     (masterVI, masterVIp);
		ovi->GateOff     (masterVI, masterVIn);
		
		dighsb->Disconnect(slot, chan);
		delete []MagTemp;
}

