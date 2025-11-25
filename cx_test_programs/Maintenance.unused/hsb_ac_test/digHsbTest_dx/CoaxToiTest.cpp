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




extern "C" TESTAPP_API void CoaxToiTest() 
{	
	int slot = GetSlotNumber(DIGHSB);
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	int chan = tester->GetParmInt("CHANNEL");
	char  fileSave[30];
	double startFreq = 10e6; 
	double stopFreq  = 30e6;
	double stepFreq  = 1e6;
	double offsetFreq = 500e3;
	int i = 0;
	int filterIndex = 0;
	for(i = 0 ; i<(VER_COAX - 1) ; i++) //temporary not test dut se- and dut B
	{
		for(filterIndex = 0; filterIndex<(VER_FILTERS-1); filterIndex++)
		{
			sprintf(fileSave,"%s%d%s%s%s%s%d",strNote,SN,COAX_CONNECTION[i],strName,FILTERS[filterIndex],"ch",chan);
			DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
			DIGHSB_CONN_TYPE connect = DIGHSB_COAX_MAP[i];
			DIGHSB_FILTER    filter  = FILTER_MAP[filterIndex];//DIGHSB_FILTER_40MHZ;//
			TOIFunction(slot, chan, connect, range, filter, startFreq, stopFreq, stepFreq, offsetFreq, fileSave);
		}
	}


}

