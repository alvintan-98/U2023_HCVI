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

extern "C" TESTAPP_API void DutAcSpecTest() 
{   // Channel 1
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	char  fileSave[40];
	char  buff[128];
	char  promptBuff[128];
	unsigned int result = 0;
	
	int slot = GetSlotNumber(DIGHSB);
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	int chan = tester->GetParmInt("CHANNEL");
	
	double startFreq = 500e3; 
	double stopFreq = 50e6;
	double stepFreq = 100e3;
    unsigned int N = 16*1024;
	double dds_fr_freq = 65.536e6;

	for(int i = 0 ; i<(VER_DUT -5) ; i++) //temporary not test dut se- and dut B
	{
		// Prompt User to Probe TP40
		sprintf(promptBuff, "Connect signal source to %s on channel %d",DUT_CONNECTION[i],chan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			sprintf(fileSave,"%s%d%s%s%s%d",strNote,SN,DUT_CONNECTION[i],strName,"_ch",chan);
			DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
			DIGHSB_CONN_TYPE connect = DIGHSB_DUT_MAP[i];
			//specify input frequency Array to use external filter		
			AcArrayTestFunction(slot, chan, connect, range, N, dds_fr_freq, inFreqArray,  fileSave); 
			//cal frequency Array base on start, stop and step Freq
			//AcTestFunction(slot, chan, connect, range, N, dds_fr_freq ,startFreq, stopFreq, stepFreq, fileSave);
		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", DUT_CONNECTION[i], chan, slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}

	}

}

