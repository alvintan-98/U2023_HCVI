/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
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
// History:
//  07/22/2013 Lew Mullen
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "utl_PinML.h"               							// for utl_IPinML
#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "../common/GX1_DiagUtil.h"
#include "DcvDlogControl.h"
#include "genericDlog.h"
#include "check/GX1_Check_TestID_Registry.h"

using namespace LTXC;
using namespace UTL;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;

LTXC::DCVAPI::DiagStatus ChkCleanup::Execute(const utl_IPinML& iPins)
{
	// Log test title
	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Clean Up"); 

   	PinML 	allPinlist = UTL_GetPinMLFromPgid(iPins.GetPgid());
	bool	testPassed(true);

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

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, groupRsrc);
	Core::Register &reg(hwc.getRegister());
	reg.setResource(groupRsrc);

	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		// reg.setResource(*sItr);
		// reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end ChkCleanup::TaskCleanup(const utl_IPinML& iPins)
