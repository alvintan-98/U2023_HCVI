// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void TestAwgHs() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	awghs->BoardInit(8);
	awghs->Connect(8,1,AWGHS_CONN_DUT_SE_P_A);
	awghs->Connect(8,1,AWGHS_CONN_COAX_SYS);
	awghs->Disconnect(8,1);
	awghs->Connect(8,1,AWGHS_CONN_COAX_SYS);
	awghs->Connect(8,1,AWGHS_CONN_DUT_SE_P_A);
	awghs->SetOffset(8,1,0.5);
}

