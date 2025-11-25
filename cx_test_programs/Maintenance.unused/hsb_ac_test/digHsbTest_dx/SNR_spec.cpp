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



extern "C" TESTAPP_API void SNR_spec() 
{
	double sampleArray[2] = {105.0e6, 64.5e6};
	int freqArraySize = 2; 
    CString strNote   = tester->GetModeVarString("NOTE");
	CString strName   = tester->GetParmString("TESTNAME");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	BOOL  extClk      = tester->GetParmBool("EXT_CLK");
	bool  SixteenBits = (tester->GetParmBool("Sixteen_Bits") != FALSE);
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");
	
	int slot = GetSlotNumber(DIGHSB);
	int chan = tester->GetParmInt("CHANNEL");
	int awgSlot = 4; //delare variable  
 	char  promptBuff[128];
	char  buff[128];
	unsigned int result = 0;

	//sprintf(promptBuff, "Connect 50ohm termination to DUT_DIFF_B");
	//result = tester->PromptBox(promptBuff, PB_YESNO);//
	//if(result == PBR_YES)
	//{
		float upLimit = 80;
		float loLimit = 57;
		float fundLoLimit = -4;
		float fundHiLimit =  4;
		unsigned int N = (64 * 1024);

		CString chStr;
		CString str;
		chStr = "Channel_1 ";
		if (chan == 2) {chStr = "Channel_2 ";}

		double sampleFreq = 0.0 ;
		unsigned int StartAdr = 0x0000; // Set capture memory start address
		
		// Select sampling clock:
		if ( !extClk )
		{
			sampleFreq = 91e6; // sets the internal sample clock
			dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		} 
		else
		{
			awgSlot = GetSlotNumber(AWGHSB);
			dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  
		}

		dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND, 0.0);//DIGHSB_OFFSET_DAC,0.0);
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_MAP[13];//DIGHSB_RANGE_400MV;   //gain x4 DIGHSB_RANGE_310MV; //
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //
		DIGHSB_FILTER    filter  = DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
		dighsb->Connect(slot,chan,connect,range,filter); // connect path to have 50ohm system terminate for signal
		tester->WaitmSec(connectWait);
		
		double inputFreq  = 10e6; 
		int utpCount =	1;
		int index = 0;
		sampleFreq = 105e6;		
			N = (int) (sampleFreq /binResolution);

			dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
			tester->WaitmSec(clockWait);

			int M  = CalculateBin(N, sampleFreq, &inputFreq);
			dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, (int)(N*utpCount), 1);
			dighsb->Start(slot, chan, "Wave", 0,0);
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 100.0;
			bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("Channel%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}
			bool DigOverange = dighsb->GetOverRangeFlag(slot, chan);
			dighsb->Stop(slot, chan);
    
}
