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


extern "C" TESTAPP_API void AwgDutFlatnessTest() 
{	
	char  fileSave[30];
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
	
	for(int i = 0 ; i<(VER_DUT -5) ; i++) //temporary not test dut se- and dut B
	{
		// Prompt User to Probe TP40
		sprintf(promptBuff, "Connect signal source to %s on channel %d",DUT_CONNECTION[i],chan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			sprintf(fileSave,"%s%d%s%s%s%d",strNote,SN,DUT_CONNECTION[i],strName,"_ch",chan);
			AWGHSB_RANGE	 range     = AWGHSB_RANGE_1_25V;   //gain x1
			AWGHSB_CONN_TYPE connect = AWGHSB_DUT_MAP[i];
			FlatnessFunction(slot, chan, connect, range, startFreq, stopFreq, stepFreq, fileSave);
		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", DUT_CONNECTION[i], chan, slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}
	}

}
	

