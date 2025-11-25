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
// Module: GX1_EnableDutSafeMode.cpp
//
// Purpose: Enable/Disable Dut Safe Mode
//
// History:
//  01/08/2016 Cheng-Wei Lee
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1_Checker.h"                                        // Class definition (must be first #include)
#include "PinSupport.h"
#include "map"
#include "vector"
#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "GX1_Check_TestID_Registry.h"
#include "../common/GX1_DiagUtil.h"


using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCV::GX1;
using namespace PHX_GX1;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace LTXC::PHX_GX1::SEG1::STG;

LTXC::DCVAPI::DiagStatus GX1_EnableDutSafeMode::Execute(const utl_IPinML& iPins)
{
	// Log test title
	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Enable DUT safe mode"); 

	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE | DUT_CONNECT_SAFE_EN);
	}

	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// reg.setResource(*sItr);
		// reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return DCVAPI::DIAGSTATUS_PASS;
}

LTXC::DCVAPI::DiagStatus GX1_DisableDutSafeMode::Execute(const utl_IPinML& iPins)
{
	// Log test title
	GenericDlog::useRegistry(GX1_ck_Registry);
	GenericDlog::DLogTestTitle("Disable DUT safe mode"); 
	
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
	{
		Core::HWContext::ResourcePusher pushit(hwc, *segItr);
		reg.setResource(hwc.getResource());

		reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE);
	}

	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		// reg.setResource(*sItr);
		// reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);
		DCV::GenericDlog::DLogPassMessage(sItr.getSlotId(), 0, 0, "", "");  //For SMC+ status
	}

	return DCVAPI::DIAGSTATUS_PASS;
}
