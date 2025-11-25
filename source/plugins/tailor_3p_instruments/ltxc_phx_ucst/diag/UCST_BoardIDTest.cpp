/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: UCST_BoardIDTest.cpp
// Description:
//   Displays the Board ID and module ID.
//   Does not test anything (can't fail).
//
// History:
//   2015/05/20  Create
//
//////////////////////////////////////////////////////////////////////////////////////

#include "UCST_BoardIDTest.h"

#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"


#include "testerbus/manager/TesterBusIf.h"          // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"           // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"      // for InstrumentTable

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"

using namespace	LTXC;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

LTXC::DCVAPI::DiagStatus UCST_BoardIDTest::Execute(const utl_IPinML &iPins)
{
	DCVAPI::DLOG::DLogTestTitle("Board ID Chk", 10000, 20000);

	Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();

	std::set <int >slotsToTest;
	for (utl_IPinMLIter iPinsIter = iPins.Begin(); !iPinsIter.End(); iPinsIter++)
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
		DCVAPI::DLOG::DLogPassMessage(slot, -1, 0, NULL, NULL);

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
