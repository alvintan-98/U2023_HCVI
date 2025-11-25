/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : CLIPON_DataBusTest.cpp
// Purpose: Check the integrity of the data bus among the IC chips.
// History: 04/02/2015 C. Lee  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "CLIPON_DataBusTest.h"					// for class definition.
#include "XDB/Phoenix/derived/registers/PHX_CLIPON.h"
#include "map"
#include "vector"
#include "genericDlog.h"						// for GenericDlog::
#include "CLIPON_Check_TestID_Registry.h"		// for CLIPON_ck_Registry
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h" // TesterBusIf
#include "core/testerbus/resource/RsrcItemIter.h"
#include "dev/Clipon_DcvUtil.h"

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace DCVAPI;
using namespace DCV;							// for GenericDlog::
using namespace LTXC::PHX_CLIPON::SEG1::COBT;


LTXC::DCVAPI::DiagStatus CLIPON_DataBusTest::Execute(const utl_IPinML& iPins)
{

	int		test_id = 0;
	bool	status  = true;
	bool	is_sim  = LTXC::Core::TesterBusIf().isSimMode();

	GenericDlog::useRegistry(CLIPON_ck_Registry);
	GenericDlog::DLogTestTitle("Data Path Chk");

	Core::Resource rsrc;
	Clipon_DcvUtil::getCliponTestPinsRsrc(iPins, rsrc);

	// Define HWContext and register once, before writing to registers.
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());

	unsigned int	data = 0;

	// Check SegBus
	for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr)
	{
		// Push resource into the hardware context for access.
		Core::HWContext::ResourcePusher pushit(hwc, *rItr);
		reg.setResource(hwc.getResource());

		//***************************************************************************************
		// Enable SEG_DIAG_FRC register to support diag mode
		//***************************************************************************************
		reg.write(SEG_DIAG_FRC, SEG_DIAG_FRC_EN_WE | (1 << SEG_DIAG_FRC_EN_OFFSET));

		reg.write(SEG_DIAG_FRC, SEG_DIAG_FRC_DATA_WE | (0x5555 << SEG_DIAG_FRC_DATA_OFFSET)	|
								SEG_DIAG_FRC_EVNT_WE | (0x05   << SEG_DIAG_FRC_EVNT_OFFSET)	|
								SEG_DIAG_FRC_FRM_WE  | (0x01   << SEG_DIAG_FRC_FRM_OFFSET)	|
								SEG_DIAG_FRC_CLK_WE  | (0x01   << SEG_DIAG_FRC_CLK_OFFSET));

		if (is_sim)
		{
			data = 0xAAAB7;
		}
		else
		{
			data = reg.read(SEG_DIAG_RB) & 0x01FFFFF;
		}

		bool check;
		int	 chan = rItr.getInstrRelativeId();
		int	 slot = rItr.getSlotId();

		check = GenericDlog::DLog(test_id + 0, "SEG_DIAG_FRC read back", data, 0xAAAB7, 0xAAAB7, U_HEX32,
												"", slot, chan);

		status &= check;

		reg.write(SEG_DIAG_FRC, SEG_DIAG_FRC_DATA_WE | (0xAAAA << SEG_DIAG_FRC_DATA_OFFSET)	|
								SEG_DIAG_FRC_EVNT_WE | (0x02   << SEG_DIAG_FRC_EVNT_OFFSET)	|
								SEG_DIAG_FRC_FRM_WE  | (0x00   << SEG_DIAG_FRC_FRM_OFFSET)	|
								SEG_DIAG_FRC_CLK_WE  | (0x00   << SEG_DIAG_FRC_CLK_OFFSET));

		data = 0;
		if (is_sim)
		{
			data = 0x155548;
		}
		else
		{
			data = reg.read(SEG_DIAG_RB) & 0x01FFFFF;
		}

		check = GenericDlog::DLog(test_id + 1, "SEG_DIAG_FRC read back", data, 0x155548, 0x155548, U_HEX32,
												"", slot, chan);

		status &= check;

		//**************************************************************
		// Restore the state of SEG_DIAG_FRC
		//**************************************************************
		reg.write(SEG_DIAG_FRC, SEG_DIAG_FRC_EN_WE);
	}

	return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

