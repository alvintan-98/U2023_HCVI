/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: CLIPON_BoardIDTest.cpp
// Description:
//   Displays the Board ID and module ID.
//   Does not test anything (can't fail).
//
// History:
//   2015/05/20  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include "CLIPON_BoardIDTest.h"
#include "cstdio"
#include "UTLProperty.h"
#include "CLIPON_Check_TestID_Registry.h"

#include "genericDlog.h"                            // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"          // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"           // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "dev/Clipon_DcvUtil.h"

using namespace	LTXC;
using namespace	LTXC::Core;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

LTXC::DCVAPI::DiagStatus CLIPON_BoardIDTest::Execute(const utl_IPinML &iPins)
{
	DCV::GenericDlog::useRegistry(CLIPON_ck_Registry);
	DCV::GenericDlog::DLogTestTitle("Board ID Chk");

	Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();

	std::set <int >slotsToTest;
	utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
	Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
	for (utl_IPinMLIter iPinsIter = clipon_iPins.Begin(); !iPinsIter.End(); iPinsIter++)
	{
		int slotNum = (*iPinsIter).GetBoardSlot();
		slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
	}

	std::cout << std::endl;
	std::set <int > ::iterator slot_iter;
	for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
	{
		int slot = (*slot_iter++);
		// Set pass status (no Dataviewer output)
		DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		std::cout << *instr << std::endl << std::endl;;
		size_t  mod_count = instr->listModules().size();
		for (int m = 0; m < mod_count; m++)
		{
			if (instr->listModules()[m]->getName() == "CPIn")
			{
				continue;
			}

			if (instr->listModules()[m]->isAlive(hwc) == true)
			{
				instr->listModules()[m]->displayConfig(hwc, std::cout);
			}
		}

	} // slot loop
	std::cout << std::endl;

	return DCVAPI::DIAGSTATUS_DONE;
};
