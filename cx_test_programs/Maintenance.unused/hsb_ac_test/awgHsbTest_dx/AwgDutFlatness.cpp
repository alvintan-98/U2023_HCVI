// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern "C" TESTAPP_API void AwgDutFlatness() 
{	
	char  fileSave[256];
	char  buff[128];
	char  promptBuff[128];
	unsigned int result = 0;

	int awgSlot = GetSlotNumber(AWGHSB);
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	int awg_chan = tester->GetParmInt("CHANNEL");
	
	BOOL isSWG = AwgHsbIsSwgHsb(awgSlot);


	
	double startFreq ;
	double stopFreq  ;
	double stepFreq  ;
	
	int i = 0;
	for(i = 3 ; i<(VER_DUT -2) ; i++) //test dut se+/- and dut B
	{
		// Prompt User to Probe TP40
		//sprintf(promptBuff, "Connect signal source to %s on channel %d",DUT_CONNECTION[i],awg_chan);
		sprintf(promptBuff, "Connect Spectrum Analyzer to %s on channel %d",DUT_CONNECTION[i],awg_chan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			AWGHSB_CONN_TYPE connect = AWGHSB_DUT_MAP[i];//AWGHSB_CONN_DUT_DIFF_B;//


			for(int k = 0; k<4; k++)//start 2 for 50MHz filter; 3 STOP BEFORE 100MHz//for(int k = 0; k<4; k++)
			{
				AWGHSB_FILTER  filter    = AWG_FILTER_MAP[k];
				if(k == 2 && isSWG) //SWG 10MHz filter
				{
					filter = AWGHSB_FILTER_10MHZ;
					sprintf(fileSave,"%s_%s%s%s%s%d",strNote,DUT_CONNECTION[i],AWG_FILTERS[4],strName,"_ch",awg_chan);			
					startFreq = 1.0e6; stopFreq = 50.e6; stepFreq = 1.0e6;
				}
				else
				{
					sprintf(fileSave,"%s_%s%s%s%s%d",strNote,DUT_CONNECTION[i],AWG_FILTERS[k],strName,"_ch",awg_chan);			
					startFreq = 1e6*(tester->GetParmFloat("START_FREQ"));
					stopFreq  = 1e6*(tester->GetParmFloat("STOP_FREQ"));
					stepFreq  = 1e6*(tester->GetParmFloat("STEP_FREQ"));
				}
				AwgFilterRangeFlatness(awgSlot, awg_chan, connect,filter, startFreq, stopFreq, stepFreq, fileSave);
			}

		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", DUT_CONNECTION[i], awg_chan, awgSlot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}
	}
	awghsb->BoardInit(awgSlot, true, true);
}
	


