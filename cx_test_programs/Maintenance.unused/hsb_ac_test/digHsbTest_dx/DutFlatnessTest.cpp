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


extern "C" TESTAPP_API void DutFlatnessTest() 
{	
	char  fileSave[30];
	char  buff[128];
	char  promptBuff[128];
	unsigned int result = 0;

	int slot = GetSlotNumber(DIGHSB);
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	BOOL  dualChan  = tester->GetParmBool("DUAL_CHAN");
	BOOL  debug     = tester->GetParmBool("DEBUG"    );
	int chan = tester->GetParmInt("CHANNEL");
	double startFreq = 1e6* (tester->GetParmFloat("START_FREQ"));
	double stopFreq  = 1e6* (tester->GetParmFloat("STOP_FREQ"));
	double stepFreq  = 1e6* (tester->GetParmFloat("STEP_FREQ"));
	
	for(int i = 3 ; i<(VER_DUT -2) ; i++) //SE_B+ only
	{
		// Prompt User 
		sprintf(promptBuff, "Connect signal source to %s on channel %d",DUT_CONNECTION[i],chan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			sprintf(fileSave,"%s%s%s%s%d",strNote,DUT_CONNECTION[i],strName,"_ch",chan);
			DIGHSB_RANGE	 range   = DIGHSB_RANGE_875MV;//DIGHSB_RANGE_1_25V;   //gain x1
			DIGHSB_CONN_TYPE connect = DIGHSB_DUT_MAP[i];
			DIGHSB_FILTER digFilter  = DIGHSB_FILTER_BYPASS;
			dighsb->Connect(slot,1,connect,range,digFilter);//CONNECT TO TERMINATE SIGNAL TO 50 OHM SYS
			dighsb->Connect(slot,2,connect,range,digFilter);//CONNECT TO TERMINATE SIGNAL TO 50 OHM SYS
			FlatnessFunction(slot, chan, connect, range, startFreq, stopFreq, stepFreq, fileSave, dualChan, debug);
		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", DUT_CONNECTION[i], chan, slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}
	}

}
	

