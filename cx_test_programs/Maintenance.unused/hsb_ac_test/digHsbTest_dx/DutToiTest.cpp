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




extern "C" TESTAPP_API void DutToiTest() 
{	
	int slot = GetSlotNumber(DIGHSB);
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	int chan = tester->GetParmInt("CHANNEL");
	char  fileSave[30];
	double startFreq = 10e6; 
	double stopFreq  = 100e6;
	double stepFreq  = 1e6;
	double offsetFreq = 500e3;
	
	for(int i = 0 ; i<(VER_DUT -5) ; i++) //temporary not test dut se- and dut B
	{
		sprintf(fileSave,"%s%d%s%s%s%d",strNote,SN,DUT_CONNECTION[i],strName,"_ch",chan);
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
		DIGHSB_CONN_TYPE connect = DIGHSB_DUT_MAP[i];
		DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_40MHZ;//
		TOIFunction(slot, chan, connect, range, filter, startFreq, stopFreq, stepFreq, offsetFreq, fileSave);
	}

}

