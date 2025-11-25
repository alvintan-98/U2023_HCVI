//******************************************************************************
//
//  Module : qfvi_calvrf_EndState.cxx
//  Purpose: Source file for qfvi_calvrf_EndState
//
//******************************************************************************
// 20110527 - SPR 135355 vkurkchi
//    Qfvi test_method to testscape conversion
////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************
#include "IDrivers.h"
#include "DcvPmu.h"
#include "InitTester.h"         // for GetIDriverPointer()
#include "genericDlog.h"        // for GenericDlog

//------------------------------------------------------------------------------
// Initialize the Qfvi and the associated g_pmu end-of-test or unload
CCV_STATE QfviCalVrfFinalize( UINT Slot )
{
	int sbaSlot = SbaSlotForCageSlot(Slot);
	StiSba *sba = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
	sba->BoardInit(sbaSlot);
	if (g_pmu != NULL)
	{
		g_pmu->init(Slot);
	}
  
	// SPR 122909 - Temporary delay between GateOff and BoardInit for R15.2.1
	StiQfvi *qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);
	qfvi->GateOff(Slot, 1);
	qfvi->GateOff(Slot, 2);
	qfvi->GateOff(Slot, 3);
	qfvi->GateOff(Slot, 4);

	qfvi->WaitWithSlotWrite(1000 * 30, Slot);
	qfvi->BoardInit(Slot);

	// For last time calculation
	DCV::GenericDlog::DLogPassMessage(Slot, 0,0,"","");

	return CCV_PASSED;

} // QfviCalVrfFinalize

