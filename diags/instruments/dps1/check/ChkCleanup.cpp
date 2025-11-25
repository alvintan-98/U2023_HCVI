/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: ChkCleanup.cpp
//
// Purpose: Reset the hardware after a reset or abort
//
//
//////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"               							// for utl_IPinML
#include "DPS1_Checker.h"                                      // Class definition (must be first #include)
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"

using namespace LTXC;
using namespace UTL;
using namespace DCV;

LTXC::DCVAPI::DiagStatus ChkCleanup::Execute(const utl_IPinML& iPins)
{

	bool	testPassed(true);
#if (0)
   	PinML 	allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());

	DcvDlogControl::SetStdfEnable(true);

	// TODO: Can we just write all 0's to the relay-control registers?

	DIGITAL.SetDriveMode(allPinlist, DIGITAL_DRV_MODE_OFF);
	VI.ForceV(allPinlist, 0.1);
	VI.Disconnect(allPinlist);
	DIGITAL.Disconnect(allPinlist, DIGITAL_DCL_TO_DUT);
	GX1DcvUtil::selectAdcMeasTarget(iPins, PpmuToAdc, NO_CONNECTION, PpmuToAdc, NO_CONNECTION);

	GX1DcvUtil::connectSpearGroupToCalBus(iPins, /*connect*/false);
	GX1DcvUtil::connectResistorToCalBus(
		iPins,
		ResistorHighConnect::CAL_RESISTOR_DISCONNECT,
		ResistorLowForce::OPEN_RLY,
		ResistorLowSense::OPEN_RLY | AdcLowSense::OPEN_RLY | CrmPower::CRM_OFF);

	GX1DcvUtil::connectCalBusToBackplane(iPins, GX1DcvUtil::CAL_BUS_DISCONNECT);

	// Disconnect all the instruments from the cal bus
	UTL_SYSTEM::DisconnectAll();
#endif

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end ChkCleanup::Execute(const utl_IPinML& iPins)
