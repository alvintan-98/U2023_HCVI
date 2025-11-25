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
// Start writing your test function here.    
	bool  sixteenBits = false;//(tester->GetParmBool("Sixteen_Bits") != FALSE);
	int slot = GetSlotNumber(DIGHSB);
	int chan = tester->GetParmInt("CHANNEL");

	int indexStop    = 2048; //tester->GetParmInt("NUM_UTP");
	int testNum      = 32767;//tester->GetParmInt("TEST_NUM");
	int utpIndex     = 1; 
	int numUTP       = 512; 

	unsigned int    testPassed = 1;
	UINT            testNumber = g_dlogTestNum;
	char    buff[128],
            test_name_buff[128],
            slot_num_buff[32];
	
	STEPREG dig_chan_offset	= 0x00;
	if (chan == 2)
	{
		dig_chan_offset     = 0x080;
	}

   	// create dlog test name, comment, and dlog
	sprintf (test_name_buff, "DIGHSB UTPFIFO Test");
	sprintf (slot_num_buff, "DIGHSB in SLOT %d", slot);
	//tester->DLog(g_dlogTestNum++, test_name_buff, slot_num_buff);

	int N = 1024;
	double sampleFreq = 0.0 ;
	unsigned long *ReadwaveArray32	= new unsigned long[N];

	UINT StartAdr = 0;
	UINT ErrCount  = 0;

	sampleFreq = 75e6; // sets the internal sample clock
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	DIGHSB_OFFSET_TYPE OffsetType = DIGHSB_OFFSET_GND; 
	dighsb->SetOffsetReference(slot, chan, OffsetType, 0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; 
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;
	
	dighsb->Connect(slot,chan,connect,range,filter); // connect path to have 50ohm system terminate for signal
	tester->WaitmSec(5);
	
	dighsb->EnableUTPTestMode(slot, chan);
	
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	tester->WaitmSec(25);
	for(utpIndex = 2; utpIndex <=indexStop; utpIndex++)
	{
		numUTP = utpIndex;
		//write to test register
		dighsb->WriteRegister(slot, (DIGHSB_DSPDAT_REGTST + dig_chan_offset),   testNum);
	
		//---Define waveform----------------------------------------------
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, sixteenBits);
		tester->WaitmSec(1);
		//---Arm ADC and Start-----------------------------------------------
		dighsb->Start(slot, chan, "Wave", false, false, numUTP);

		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 10.0*numUTP;
		bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			sprintf (buff, "Channel%d capture time out", chan);
			tester->DLog(testNumber++, buff);
			exit(0);
		}
		bool DigOverange = (dighsb->GetOverRangeFlag(slot, chan) != FALSE);
		if(DigOverange == true)
		{
			sprintf (buff, "Channel%d over range", chan);
			tester->DLog(testNumber++, buff);
			exit(0);
		}
		
		unsigned long limit = (int)(testNum * numUTP /* *16 18msb aligned*/ * 32 /*32msb aligned*/ );
		unsigned short *ReadwaveArray16	    = new unsigned short[N];
		dighsb->ReadBinary16BitData(slot, chan, "Wave",ReadwaveArray16);//, ReadwaveArray16ch2);			
		ReadwaveArray32[0] = ((ReadwaveArray16[0] <<16) & 0xFFFF0000) | ReadwaveArray16[1];

		sprintf (test_name_buff, " UTPFIFO Test %d",slot, chan);
		sprintf(buff, "  UTP_AVERAGE_COUNT %d Chan %d", numUTP, chan);
		testPassed &= tester->DLog(testNumber++, buff, ReadwaveArray32[0], limit, limit, U_HEX32);
		delete[] ReadwaveArray16;
		
		tester->WaitmSec(1);
	}
  // clean up
	if (testPassed) 
    sprintf (buff,"DIGHSB UTPFIFO Test chan %d in SLOT %d PASSED",chan, slot);
	else 
	{
		//g_testPassed = false;
		tester->SetFailed();
		sprintf (buff,"DIGHSB UTPFIFO Test chan %d in SLOT %d FAILED",chan, slot);
	}
	tester->DLog(g_dlogTestNum, buff);
	dighsb->DisableUTPTestMode(slot, chan);
	dighsb->BoardInit(slot);
	delete[] ReadwaveArray32;
}
