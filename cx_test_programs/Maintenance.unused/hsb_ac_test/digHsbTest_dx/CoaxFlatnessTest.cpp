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

extern "C" TESTAPP_API void CoaxFlatnessTest() 
{	
	char  fileSave[40];
	char  buff[128];
	char  promptBuff[128];
	unsigned int result = 0;
	
	int slot = GetSlotNumber(DIGHSB);
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	BOOL  dualChan  = tester->GetParmBool("DUAL_CHAN");
	BOOL  debug		= tester->GetParmBool("DEBUG");
	int chan = tester->GetParmInt("CHANNEL");
	
	double startFreq = 500e3; 
	double stopFreq = 200e6;
	double stepFreq = 500e3;
	
	for(int i = 0 ; i<(VER_COAX -1) ; i++) //temporary not test cal coax
	{
		// Prompt User to Probe TP40
		sprintf(promptBuff, "Connect signal source to %s on channel %d",COAX_CONNECTION[i],chan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			sprintf(fileSave,"%s%d%s%s%s%d",strNote,SN,COAX_CONNECTION[i],strName,"_ch",chan);
			DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
			DIGHSB_CONN_TYPE connect = DIGHSB_COAX_MAP[i];
			FlatnessFunction(slot, chan, connect, range, startFreq, stopFreq, stepFreq, fileSave, dualChan, debug);
		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", COAX_CONNECTION[i], chan, slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}

	}

}
	
