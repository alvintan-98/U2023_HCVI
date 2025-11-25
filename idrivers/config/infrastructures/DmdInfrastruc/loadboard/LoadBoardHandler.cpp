/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "LoadBoardHandler.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "GenericDmdLbrd.h"
#include <boost/lexical_cast.hpp>
#include "instrument_generic/generic/InstrumentHistory.h"

using namespace LTXC;
using Diamond::LoadBoardHandler;
using Diamond::LoadBoard;
using Diamond::LBEepSec;
using Diamond::LBEepIdSec;
using CommonSys::LoadBoardFactoryItf;

namespace {
	const std::string _lbrdRsrcName("LoadBoard");

	int debug_enable(0);
	void enable_debug() {
		const char *env(getenv("LTXC_DEBUG_LOADBOARDHANDLER"));
		if (env && *env) {
			debug_enable = atoi(env);
		}
	}

} // end unnamed namespace

//------------------------------------------------------------------------------

LoadBoardHandler::LoadBoardHandler(LoadBoard::HwInterface &hwIf):
	CommonSys::LoadBoardHandler(hwIf),
	_lbrdEep(_instrInfo, "LbrdId", hwIf.idI2c(), /*devId*/0),
	_lbrdIdEep(new LBEepIdSec(_lbrdEep))
{
	registerCore(_myBus, _lbrdIdEep, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
	_lbrdIdEep.registerId(_lbrdId);

	_myBus.registerEeprom(_lbrdEep); // Register the raw eeprom for debug access, incase needed.
	_myBus.finalizeConstruction(hwIf);
	enable_debug();
}

LoadBoardHandler::~LoadBoardHandler() 
{
}


//-----------------------------------------------------------------------------
// Provide capabilitity for un-installation and re-installation of the loadboard
void LoadBoardHandler::_setupLoadboard(Core::HWContext &hwc) 
{
	if (debug_enable) std::cout
		<< ".   Entering LoadBoardHandler::_setupLoadboard()"
		<< "\n.    Old LoadboardID            : " << _lbrdId << std::endl;

	bool somethingPresent = false; // true unless the head is bare (no LB or StackAdapter)

	bool lbSignal = LoadBoard::getHwInterface().isLbrdPresent(hwc);
	bool lbEepPresent(!hwc.isSimMode() && _lbrdEep.detect(hwc));
	bool lbPresent(lbSignal || lbEepPresent);
	somethingPresent |= lbPresent;

	// Check loadboard InstrumentId.
	const Core::InstrumentId oldId(_lbrdId);
	std::string description;
	bool hasId(true);
	if (lbEepPresent) {
		// There is an LB eeprom.
		// Copy it into _lbrdId (it may be garbage or blank)
		description = "Loadboard";
		_lbrdIdEep.updateInstrId(hwc);
	}
	else if (lbSignal) {
		// Loadboard exists but does not have an eeprom
		_lbrdId = nonEepromLbrd();
		hasId = false;
		description = "Loadboard has no Id Eeprom";
	}
	else if(_simLBInstrId) {
		_lbrdId = *_simLBInstrId;
		somethingPresent = true;
		description = "Simulating Loadboard";
	}
	else {
		_lbrdId = notPresentLbrd();
		hasId = false;
		description = "No Loadboard";
	}

	LoadBoardFactoryItf *factory = findLoadBoardFactory(_lbrdId);

	// This _lbrdId will become the new _userLbrd
	bool changed = false;
	changed = changed || (oldId.getFullVRev()         != _lbrdId.getFullVRev());
	changed = changed || (oldId.serialNum()           != _lbrdId.serialNum());
	changed = changed || (oldId.getFullName()         != _lbrdId.getFullName());
	changed = changed || (oldId.getSystemDriverName() != _lbrdId.getSystemDriverName());

	if (changed) {
		std::cout << "     Slot[" << getSlotId() << "]:" << description << " : ";
		if (hasId) {
			std::cout << _lbrdId << std::endl;
		} else {
			std::cout << _lbrdId.getName() << std::endl;
		}
	}

	if (debug_enable) {
		if (changed) {
			std::cout << ".    Loadboard state has changed" << std::endl;
		} else {
			std::cout << ".    Loadboard state has not changed" << std::endl;
		}
	}

	if (_userLbrd) {
		if (!changed) {
			_userLbrd->hwProbe(hwc); // Reprobe the loadboard.

			if (debug_enable) std::cout
				<< ".   End LoadBoardHandler::_setupLoadboard()" << std::endl;
			return;
		}
		delete _userLbrd;
		_userLbrd = 0;
	}

	// (re)Instantiate a LoadBoard, unless the head is completely bare
	LoadBoard *newLbrd(0);
	if (factory) {
		newLbrd = factory->create(_lbrdId, LoadBoard::getHwInterface());
		if (debug_enable && newLbrd) std::cout
			<< ".    Started Loadboard driver   : " << _lbrdId << std::endl;
	}
	if (!newLbrd && somethingPresent) {
		// Not a specialized loadboard (or failed to create one)
		if (debug_enable) std::cout
			<< ".    Using GenericLB driver for : " << _lbrdId << std::endl;
		newLbrd = new GenericDmdLbrd(_lbrdId, LoadBoard::getHwInterface());
	}

	Core::Resource lbrdRsrc(_lbrdRsrcName); // Get existing loadboard rsrcMask.
	Cosmos::BitMask lbrdMask(lbrdRsrc.constructMask());

	if (newLbrd) { // New loadboard driver, establish it as the userLoadboard.
		Core::TesterBus::InstrumentTable::getInstrumentTable().setShadowInstrInfo(_instrInfo, newLbrd);
		_userLbrd = newLbrd;
		_userLbrd->hwProbe(hwc);
		_userLbrd->hwConfig(hwc, Core::InstrumentConfig::Full);
		_userLbrd->instantiateDrivers();
	}

	if (somethingPresent)
		lbrdMask += getSlotId(); // Add our slotId (rsrc) to the loadboard RsrcMask.
	else lbrdMask -= getSlotId(); // Subtract our slotId (rsrc) from the loadboard RsrcMask.

	Core::ResourceManager::Reference().createResourceGroup(_lbrdRsrcName, lbrdMask);
	if (debug_enable) std::cout
		<< ".   End LoadBoardHandler::_setupLoadboard()" << std::endl;
}

//-----------------------------------------------------------------------------
// The only thing this adds to the base class, is the complaint for a missing eeprom
void LoadBoardHandler::selfInit(Core::HWContext& hwc) 
{
	if (!isConfigured()) return;
	CommonSys::LoadBoardHandler::selfInit(hwc);
}

//-----------------------------------------------------------------------------
