/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_InitDacCtrl.cpp
//
// Purpose: Initialize DAC Control registers.
//
// History:
//  02/22/2016
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_InitDacCtrl.h"
#include "utl_PinML.h"               							// for utl_IPinML
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "../common/GX1_DiagUtil.h"
#include "genericDlog.h"
#include "check/GX1_Check_TestID_Registry.h"

using namespace LTXC;
using namespace UTL;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;

LTXC::DCVAPI::DiagStatus GX1_InitDacCtrl::Execute(const utl_IPinML& iPins)
{
	// Log test title
	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Init DAC Control"); 

	GX1DcvUtil::initDacCtrl(iPins, 0x5544);

	const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return DCVAPI::DIAGSTATUS_PASS;

};
