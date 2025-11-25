// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "AwgHsIntegration.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void SetOffsetReference() 
{   //Test Program Start 
    // Start writing your test program here.
	AWGHS_OFFSET_REF ch1OffRef,ch2OffRef;

	ch1OffRef = (AWGHS_OFFSET_REF) tester->GetParmInt("Chan1Offset");
	ch2OffRef = (AWGHS_OFFSET_REF) tester->GetParmInt("Chan2Offset");

	awghs->SetOffsetReference(GetSlot(),AWGHS_CHAN_1,ch1OffRef);
	awghs->SetOffsetReference(GetSlot(),AWGHS_CHAN_2,ch2OffRef);

}

