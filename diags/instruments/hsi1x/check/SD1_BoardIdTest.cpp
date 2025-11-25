//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2017 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_BoardIdTest.cpp
// Description:
//   Implementation of check that displays the board ID and module ID.
//   NOTE: Does not test against any limits.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "SD1_BoardIdTest.h"
#include "cstdio"
#include "UTLProperty.h"
#include "SD1_Check_TestID_Registry.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource

//#include "dev/Clipon_DcvUtil.h"

using namespace LTXC;
using namespace LTXC::Core;

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

LTXC::DCVAPI::DiagStatus SD1_BoardIdTest::Execute(const utl_IPinML &iPins)
{
    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Board ID Chk");

    std::set <int> slotsToTest;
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
        DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);

	Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	std::cout << *instr << std::endl;
    } // slot loop
    std::cout << std::endl;

    return DCVAPI::DIAGSTATUS_DONE;
};
