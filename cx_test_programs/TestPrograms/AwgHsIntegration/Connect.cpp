// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "AwgHsIntegration.h"
#include "/testscape/source/idrivers/awghs/AwgHsIDriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

AWGHS_CONN_TYPE CONNECTION[AWGHS_CONN_LAST_ENUM] =
{
	AWGHS_CONN_DUT_SE_P_A,
	AWGHS_CONN_DUT_SE_N_A,
	AWGHS_CONN_DUT_DIFF_A,
	AWGHS_CONN_DUT_SE_P_B,
	AWGHS_CONN_DUT_SE_N_B,
	AWGHS_CONN_DUT_DIFF_B,
	AWGHS_CONN_ABUS_SE_P,
	AWGHS_CONN_ABUS_SE_N,
	AWGHS_CONN_ABUS_DIFF,
	AWGHS_CONN_CF_SE_P,
	AWGHS_CONN_CF_SE_N,
	AWGHS_CONN_CF_DIFF,
	AWGHS_CONN_COAX_SYS,
	AWGHS_CONN_COAX_USR,
	AWGHS_CONN_NONE
};


extern "C" TESTAPP_API void Connect() 
{   //Test Program Start 
    // Start writing your test program here.
	int i=0, j = AWGHS_CONN_NONE;
	BOOL		regBitTest=FALSE;
	UINT		slot,
				pin;
	AWGHS_CONN_TYPE connection;

	slot = GetSlot();
	if (tester->ParmExists("RegBitTest"))
		regBitTest = tester->GetParmBool("RegBitTest");

	if (tester->ParmExists("Channel"))
		pin = tester->GetParmBool("Channel");

	if (tester->ParmExists("Connection"))
		connection = (AWGHS_CONN_TYPE) tester->GetParmInt("Connection");

	if (regBitTest)
	{
		tester->TraceMode(TRACE_MODE_IMMEDIATE,(MESSAGE_FILTER_ALL|MESSAGE_FILTER_STEPBUS));
		awghs->Connect(slot,1,AWGHS_CONN_CF_DIFF);
		awghs->Connect(slot,AWGHS_CHAN_1,AWGHS_CONN_DUT_SE_P_A,AWGHS_RANGE_1V,AWGHS_FILTER_22MHZ);
		for (i=0;i<AWGHS_CONN_LAST_ENUM;i++)
		{
			AwgHsConnect(slot,AWGHS_CHAN_1,CONNECTION[i],AWGHS_RANGE_1V,AWGHS_FILTER_22MHZ);
			AwgHsConnect(slot,AWGHS_CHAN_2,CONNECTION[j%AWGHS_CONN_LAST_ENUM],AWGHS_RANGE_1V,AWGHS_FILTER_22MHZ);
			j++;
		}
		tester->TraceMode(TRACE_MODE_IMMEDIATE,MESSAGE_FILTER_ALL);
	}

	awghs->Connect(slot,pin,connection);

}

