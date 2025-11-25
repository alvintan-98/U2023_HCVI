//******************************************************************************
//
//  Module : EndState.cxx
//  Purpose: Source file for EndState
//
// Revision History:
//   20110707 - SPR 136087 vkurkchi
//      ovi->g_pmu and meterMan->g_dcv_meter conversion
//   20110622 SPR 135749 vkurkchi
//      test_method to testscape refactor
//******************************************************************************

// IMPORT LIBRARIES ************************************************************
#include "QfviCk.h"
#include "DcvPmu.h"
//------------------------------------------------------------------------------
// Initialize all Qfvi's in all slots prior to end-of-test or unload
CCV_STATE EndState( UINT Slot )
{
	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);
    TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
    if (this_type == TH_SLOT_QFVI)
	{
//		int sbaSlot = SbaSlotForCageSlot(Slot);
//        sba->BoardInit(sbaSlot);

        g_pmu->init(Slot);

		// SPR 122909 - Temporary delay between GateOff and BoardInit for R15.2.1
		qfvi->GateOff(Slot, 1);
		qfvi->GateOff(Slot, 2);
		qfvi->GateOff(Slot, 3);
		qfvi->GateOff(Slot, 4);

		// Re-Load pre-existing calibration factors
		StiQfviBoard *qfviBoard = (StiQfviBoard *) qfvi->GetBoard(Slot);
		if (qfviBoard)
		{
			qfviBoard->SetCalibrated(g_calState[Slot]);
		}

		qfvi->WaitWithSlotWrite(1000 * 30, Slot);

		qfvi->BoardInit(Slot); // Init all Qfvi slots
	}

	return CCV_PASSED;

}

