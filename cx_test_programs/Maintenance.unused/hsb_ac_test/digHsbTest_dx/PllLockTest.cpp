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





extern "C" TESTAPP_API void PllLockTest() 
{
	//int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");
    unsigned int N = 320000;  // 4ms worth of samples at Fs = 80MHz
	double       clkFreqArray[3] = {40e6, 60e6, 80e6};
	double       lowerLimit[3]   = {0.45, 0.55, 0.65};
	double		 upperLimit[3]   = {0.55, 0.65, 0.75};

	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy;
	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double dds_fr_freq = 0.0 ;
	double inputFreq   = 10 MHz;
	UINT		oviSlot		= 2;
	UINT		oviChan		= 1; //channel1
    

	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select sampling clock:
	if (1) {
	 	dds_fr_freq = 80.000 MHz; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	// Fill up memory with data:
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L + chanAdrOffset, 0x1800); // 0.75 float const

	for (unsigned int Adr = 0; Adr <= N; Adr++)
	{
   		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0);

	}

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;    //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_ABUS_SE_P; //DIGHSB_CONN_ABUS_DIFF; //DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;   //DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	float voltP = 0.0;
	float voltM = 0.0;
	
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	//connect digitizer to analog channel1 on back plane
	dighsb->Connect(slot,chan,connect,range,filter);
	//dighsb->Connect(slot,chan,connect,range,filter);
	

    // Set capture memory start address:
	unsigned int StartAdr = 0x0000;
//=====================================================================
	// set up ovi on analog bus, ch 1
    ovi->ConnectAnalogBus(oviSlot,oviChan,VI_RELAY_CLOSE,VI_RELAY_FORCE);
	ovi->GateOn(oviSlot,oviChan);   
 	tester->WaitmSec(100);

	for(int clkIndex= 0; clkIndex<=2 ; clkIndex++)
	{	
		dds_fr_freq = clkFreqArray[clkIndex]; //select clock frequency  
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		tester->WaitmSec(10);

		// set up digitizer start when it recieve trigger on software
		dighsb->Start(slot,chan,StartAdr, (N+1),DIGHSB_TRIGGER_SW,FALSE);
	
		tester->ClearSequencer();						//clear sequencer memory
		tester->StartSequenceRecording("My_Sequence");	//begin record the sequence
   		
		ovi->SetVoltage (oviSlot, oviChan, 0.0 V, 20 mA, -20 mA);
		tester->SequenceWait(1e-3);

		dighsb->Trigger(slot,chan);		 	//record digitizer trigger in the sequencer

		tester->SequenceWait(1e-3);
		ovi->SetVoltage (oviSlot, oviChan, 1.0 V, 20 mA, -20 mA);
		tester->SequenceWait(2e-3); //upper pulse width
		
		ovi->SetVoltage (oviSlot, oviChan, 0.0 V, 20 mA, -20 mA);
		tester->SequenceWait(1e-3);
	
		tester->EndSequenceRecording(); 

		// here's where everything record in sequencer will start here.
 		tester->StartSequence("My_Sequence");
		tester->WaitForSequencer();
   		tester->ClearSequencer();  
	
//=====================================================================	
	// Start collecting ADC samples (immediate PC trigger mode):
	//dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(10);

		// Read out samples from memory:
		int i = 0;
		for (unsigned int Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
		{
   			fArray[i] = 00; //pre fill fArray with 0
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
			
			dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
			dighsb->ReadRegister (slot, DIGHSB_MEM_DATA_L + chanAdrOffset, &readDataMemLow);

			value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
			if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
			fArray[i] = value;
			i++;
		}

		// Normalize offset:
		double avg_lo = Mean (0, (1e-3 * dds_fr_freq), fArray );
		for (unsigned int j = 0; j < N; j++)
		{
			fArray[j] = fArray[j] - avg_lo;
		}

		// Normalize gain:
		double avg_hi = Mean ((2e-3 * dds_fr_freq), (3e-3 * dds_fr_freq), fArray );		
		for (unsigned int j = 0; j < N; j++)
		{
			fArray[j] = fArray[j] / avg_hi;
		}

		double rms = Rms(N, fArray);  //get RMS value of waveform has been capture 
		
		str.Format("%s%s%4.1f%s", chStr, "rms value at ", (dds_fr_freq/1e6), " MHz");
		tester->DLog(AUTONUM, str, rms, lowerLimit[clkIndex], upperLimit[clkIndex], U_mV);
	}

	tester->WaitmSec(1);	
}
