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
// Module: GX1_CleanSuperSpeed.cpp
//
// Purpose: Clean up all super speed cal factors in the hardware.
//
// History:
//  08/24/2015
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_CleanSuperSpeed.h"
#include "utl_PinML.h"               							// for utl_IPinML
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "../common/GX1_DiagUtil.h"
#include "DcvDlogControl.h"
#include "genericDlog.h"
#include "check/GX1_Check_TestID_Registry.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace LTXC;
using namespace UTL;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;

LTXC::DCVAPI::DiagStatus GX1_CleanSuperSpeed::Execute(const utl_IPinML& iPins)
{
	GX::GXDigitalSupport &gx1SuppRef(GX::GXDigitalSupport::reference());
	// Log test title
	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Restore Normal Cal Mode"); 

	DcvDlogControl::SetStdfEnable(true);

	gx1SuppRef.updateCal(iPins, 1);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return DCVAPI::DIAGSTATUS_PASS;

};
