/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Lew Mullen
// Module: Board_ID_Test.cpp
// Description:
//   Displays the Board ID.
//   Does not test anything (can't fail).
//
// History:
//   2013/03/08  Lew Mullen
//     Removed from diags/instruments/phx_common because it is not PHX-specific.
//     Added implementation.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "cstdio"
#include "UTLProperty.h"
#include "Board_ID_Test.h"

#include "genericDlog.h"                            // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"          // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"           // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"             // for InstrumentTable
#include "instrument_generic/generic/Instrument.h"  // for LTXC::Core::Resource
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace LTXC;


static DiagRegistry Board_ID_Registry[]
= {
   //////////////////////////////////////////////////////////////////////////
   // Description                                         First           Last+1
   // ------------------------------------------          -----           ------
   { "Board ID Chk",                                       1000,            2000 },
   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

// ======================================================================
// ========= Board_ID_Test
// ======================================================================

namespace {
	std::string formatRevNum(unsigned int revNum)
	{
		unsigned int major_mask = 0x00ff0000;
		unsigned int minor_mask = 0x0000ff00;
		unsigned int rev_mask   = 0x000000ff;
		std::stringstream str ;
		str <<  ((major_mask & revNum) >> 16 /* shift 2 byte*/);
		str << "." << ((minor_mask & revNum) >> 8 /* shift 1 byte*/ );
		str << "." << (rev_mask & revNum);
		return  str.str();
	}
}
DCVAPI::DiagStatus Board_ID_Test::Execute(const utl_IPinML &iPins)
{
	DCV::GenericDlog::useRegistry(Board_ID_Registry);
	DCV::GenericDlog::DLogTestTitle("Board ID Chk");

	Core::HWContext &hwc=Core::TesterBusIf().getThreadInfo().getHWContext();
	std::string nonExistentString = "NonExistent_Id";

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
		DCV::GenericDlog::DLogPassMessage(slot, -1, 0, NULL, NULL);

		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		std::cout << *instr << std::endl;
		std::string marketingNameString = instr->getMarketingName();
		
		typedef std::vector <Core::InstrumentModule *> InstrModList;
		const InstrModList& modList(instr->listModules());  // & questionable
		for (unsigned int m = 0; m < instr->listModules().size(); ++m){
			Core::InstrumentModule *mod(modList[m]);
			std::stringstream getIdSs;
			getIdSs << mod->getId();
			std::string getIdString = getIdSs.str();
			if ((getIdString.find(marketingNameString) == std::string::npos) & (getIdString.find(nonExistentString) == std::string::npos))
				std::cout << "Mod: " << mod->getId() << std::endl;
			if (mod && mod->doesExist()) {
				Core::FpgaList modFpgaList(mod->getFpgaList());
				Core::FpgaList::const_iterator fpgaIter;
				for(fpgaIter = modFpgaList.begin(); fpgaIter != modFpgaList.end(); fpgaIter++){
					Core::Fpga *fpga(*fpgaIter);
					std::string FpgaName(fpga->getName());
					int DesignRev(fpga->getDesignRev());
					std::cout << "Fpga name: " << FpgaName << ", design revision: " << formatRevNum(DesignRev) << std::endl;
				}
			}
		}
	} // slot loop
	std::cout << std::endl;

	return DCVAPI::DIAGSTATUS_DONE;
};

