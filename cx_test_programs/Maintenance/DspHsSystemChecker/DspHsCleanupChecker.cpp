// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "DspHsCommon.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE DspHsCleanupChecker() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot,
			digHsSlot;
	char	buff[128],
			test_name_buff[128],
			slot_num_buff[32];

	awgHsSlot = GetAwgHsSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (digHsSlot > 2) && Initialized()) {
		// Reset calibration state for AWGHS
		StiAwgHsBoard& awghsBoard = (StiAwgHsBoard&) *awghs->GetBoard(awgHsSlot);
		if (&awghsBoard && g_calState != CCV_NONE) 
		{
			awghsBoard.SetCalibrated(g_calState);
			g_calState = CCV_NONE;
		} // if &dighsBoard
		// Reset calibration state for DIGHS
		StiDigHsBoard& dighsBoard = (StiDigHsBoard&) *dighs->GetBoard(digHsSlot);
		if (&dighsBoard && g_calState != CCV_NONE) 
		{
			dighsBoard.SetCalibrated(g_calState);
			g_calState = CCV_NONE;
		} // if &dighsBoard
	}

	// Init DIGHS
	dighs->BoardInit(digHsSlot);

	// Init AWGHS
	awghs->BoardInit(awgHsSlot, TRUE, FALSE);
}

