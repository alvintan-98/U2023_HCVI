// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author          Description
//   031004   McFarland       New file, adapted from DigHsChecker.
//   090707   Pham/Kasiecki   Tam Pham coded test, Phil Kasiecki integrated it into the checker program
// --------------------------------------------------------------------------------------------------------------------
// Implementation:  The Factory Mode will check each of the 512K 27 bit words in the FIFO, assuming that this RAM is 
// addressable by the CPU.  The Normal Mode will produce a walking ones and zeros across the address and data lines, 
// checking all key interconnects.
//
// Objective:  A unit test period is the duration of a test pattern that is digitized in RAM.  Ensure that this RAM is functional.
//
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UINT TestUTPAvg(UINT slot, UINT channel);
#define TOTAL_DATALOG_DISPLAY 50

extern "C" TESTAPP_API CCV_STATE DIGHSB_UTPAvgTest() 
{  
  bool      testPassed = true;
  BOOL      testChan1;
  BOOL      testChan2;
  UINT      slot = GetSlotNumber();
  if (!g_initialized)
    return CCV_NOT_RUN;

  const char*     UTPTestName = "DIGHSB UTP Average Test";

  tester->DLogTestTitle(UTPTestName);

  dighsb->BoardInit(slot);
  WaitWithSlotWrite(20000, slot);

  //Make sure the firmware supports this
  if ((dighsb->ReadInterfaceFpgaRev(slot) < 54)&&(!tester->IsEmulating()))
  {
    tester->DLogTestMessage(1,"  UTP Average Test: Not Supported in This Firmware");
    return CCV_PASSED;
  }
 
  tester->DLogTestMessage(0,"   Expected Data Pattern= 0xFFFE0 * UTP_AVERAGE_COUNT(2~2048) ");
  tester->DLogTestMessage(0,"      ie: for UTP_AVERAGE_COUNT=2; Expected Data Pattern= 0xFFFE0 * 2 = 0x001fffc0 ");

  testChan1 = tester->GetGParmBool("TestChannel1");
  testChan2 = tester->GetGParmBool("TestChannel2");

  if (testChan1)
    testPassed &= TestUTPAvg(slot, DIGHSB_CHAN_1);
  if (testChan2)
    testPassed &= TestUTPAvg(slot, DIGHSB_CHAN_2);

  g_testPassed &= testPassed;
  return testPassed ? CCV_PASSED : CCV_FAILED;
}


UINT TestUTPAvg(UINT slot, UINT chan)
{
	bool  sixteenBits = false ;//tester->GetParmBool("Sixteen_Bits");

	int indexStop    = 2048; //tester->GetParmInt("NUM_UTP");
	int testNum      = 32767;//tester->GetParmInt("TEST_NUM");
	int utpIndex     = 1; 
	int numUTP       = 512; 
	int failCnt      = 0;
	bool isFail      = false;

	bool    testPassed = true;
	char    buff[128];

	STEPREG dig_chan_offset	= 0x00;
	if (chan == 2)
	{
		dig_chan_offset     = 0x080;
	}

	int N = 1024;
	double sampleFreq = 0.0 ;
	unsigned int *ReadwaveArray32	= new unsigned int[N];

	UINT StartAdr = 0;

	sampleFreq = 75e6; // sets the internal sample clock
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	DIGHSB_OFFSET_TYPE OffsetType = DIGHSB_OFFSET_GND; 
	dighsb->SetOffsetReference(slot, chan, OffsetType, 0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; 
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;

	dighsb->Connect(slot,chan,connect,range,filter); // connect path to have 50ohm system terminate for signal
	WaitWithSlotWrite(5000, slot);

	dighsb->EnableUTPTestMode(slot, chan);

	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	WaitWithSlotWrite(25000, slot);
	for(utpIndex = 2; utpIndex <=indexStop; utpIndex++)
	{
		numUTP = utpIndex;
		//write to test register
		dighsb->WriteRegister(slot, (DIGHSB_DSPDAT_REGTST + dig_chan_offset), testNum);

		//---Define waveform----------------------------------------------
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, sixteenBits);
		WaitWithSlotWrite(1000, slot);
		//---Arm ADC and Start-----------------------------------------------
		dighsb->Start(slot, chan, "Wave", false, false, numUTP);

		double tOut = 50.0e-3; //50ms
		tOut = ((double)N/sampleFreq) * 10.0*numUTP;
		BOOL checkTimeout = dighsb->Wait(slot, chan, (float)(tOut));
		if(checkTimeout)
		{
			sprintf (buff, "Channel %d capture time out", chan);
			tester->DLogFailMessage(slot, chan, DIGHSBCK_AUTONUM, buff, NULL);
			return false;
		}
		BOOL DigOverange = dighsb->GetOverRangeFlag(slot, chan);
		if(DigOverange)
		{
			sprintf (buff, "Channel %d over range", chan);
			tester->DLogFailMessage(slot, chan, DIGHSBCK_AUTONUM, buff, NULL);
			return false;
		}

		unsigned int limit = (int)(testNum * numUTP /* *16 18msb aligned*/ * 32 /*32msb aligned*/ );
		unsigned short *ReadwaveArray16	    = new unsigned short[N];
		dighsb->ReadBinary16BitData(slot, chan, "Wave",ReadwaveArray16);//, ReadwaveArray16ch2);			
		ReadwaveArray32[0] = ((ReadwaveArray16[0] <<16) & 0xFFFF0000) | ReadwaveArray16[1];

		isFail = ((int)ReadwaveArray32[0] != (int)limit);
    if (isFail){ // only datalog the fails
    failCnt++; 
    if ( failCnt>TOTAL_DATALOG_DISPLAY) // don't datalog more than 50 fails
      continue;
		sprintf(buff, "  UTP_AVERAGE_COUNT %d", numUTP);
		testPassed &= tester->DLog((numUTP == 2) ? abs(DIGHSBCK_AUTONUM) : DIGHSBCK_AUTONUM, buff, (int)ReadwaveArray32[0], (int)limit, (int)limit, U_HEX32, NULL, slot, chan);
    }
		delete[] ReadwaveArray16;

		WaitWithSlotWrite(1000, slot);
	}

	sprintf(buff, " Number of fails found in UTP_AVERAGE_COUNT (2-%d)", indexStop);
	testPassed &= tester->DLog(((numUTP == 2) ? abs(DIGHSBCK_AUTONUM-10) : (DIGHSBCK_AUTONUM-10)), buff, failCnt, 0, 0, U_INT, NULL, slot, chan);
	// Clean up
	dighsb->DisableUTPTestMode(slot, chan);
	dighsb->BoardInit(slot);
	delete[] ReadwaveArray32;

	return testPassed;
}
