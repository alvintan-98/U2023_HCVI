/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "LoadBoardHandler.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "GenericLoadBoard.h"
#include "StackupAdapter.h"
#include <boost/lexical_cast.hpp>
#include "instrument_generic/i2c/I2cDeviceScanner.h"

using namespace LTXC;
using Phoenix::LoadBoardHandler;
using Phoenix::LoadBoard;
using CommonSys::LBEepSec;
using CommonSys::LBEepIdSec;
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

	const Core::InstrumentId handlerNotAlive("LoadBoardHandler", "NotAlive", "00");

} // end unnamed namespace

//------------------------------------------------------------------------------

LoadBoardHandler::LoadBoardHandler(LoadBoard::HwInterface &hwIf):
	CommonSys::LoadBoardHandler(hwIf),
	_lbrdEep(_instrInfo, "LbrdId", hwIf.idI2c(), /*devId*/0, 65536, 32, Core::I2C_Bus::S400k),
	_lbrdIdEep(new LBEepIdSec(_lbrdEep, /*stackpos*/0))
{
    registerCore(_myBus, _lbrdIdEep, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
    _lbrdIdEep.registerId(_lbrdId);

	_myBus.registerEeprom(_lbrdEep); // Register the raw eeprom for debug access, incase needed.
	_myBus.finalizeConstruction(hwIf);
	enable_debug();

    if (hwIf.lbrdPowerAvailable() & NotAlive)
        _lbrdId = handlerNotAlive;
}

LoadBoardHandler::~LoadBoardHandler() 
{
}

//-----------------------------------------------------------------------------
// Provide capabilitity for un-installation and re-installation of the loadboard
void LoadBoardHandler::_setupLoadboard(Core::HWContext &hwc) 
{
    if (LoadBoard::getHwInterface().lbrdPowerAvailable() & LoadBoard::NotAlive) {
        if (debug_enable) {
            std::cout << "    LoadboardHandler is not alive";
            if ((_lbrdId.getFullName() != handlerNotAlive.getFullName()) && 
                (_lbrdId.getFullName() != LoadBoard::notPresentLbrd().getFullName()))
                std::cout<<", prior Loadboard: "<<_lbrdId.getFullName();
            if (_userLbrd) std::cout<<", "<<_userLbrd->getName()<<" driver disposed";
            std::cout << std::endl;
        }
        if (_userLbrd) {
            delete _userLbrd;
            _userLbrd = 0;
        }
        if (_lbrdId.getFullName() != LoadBoard::notPresentLbrd().getFullName())
            _lbrdId = handlerNotAlive; // Set to handler not alive indication.

        return;
    }

	if (debug_enable) std::cout
		<< ".   Entering LoadBoardHandler::_setupLoadboard()"
		<< "\n.    Old LoadboardID            : " << _lbrdId << std::endl;

	bool somethingPresent = false; // true unless the head is bare (no LB or StackAdapter)

    Cosmos::BitMask scanEepAddrs("0xa0, 0xa2..0xae");
	if (debug_enable) std::cout
		<< ".    LoadBoardHandler scanning idI2c for module addresses: " << scanEepAddrs << std::endl;
    Cosmos::BitMask availEepAddrs;
	if (!hwc.isSimMode()) {
		Core::I2C_DeviceScanner(getHwInterface().idI2c()).scan(hwc, scanEepAddrs, availEepAddrs);
		if (availEepAddrs.any()) {
			somethingPresent = true;
			if (debug_enable) std::cout
				<< ".    LoadBoardHandler found modules at I2C addresses: " << availEepAddrs << std::endl;
		} else {
			if (debug_enable) std::cout
				<< ".    LoadBoardHandler: No modules found" << std::endl;
		}
	}

	////////////////////////////////////////////////////////
	// Find the first specialized StackAdapter driver (== loadboard driver),
	// starting at the highest-numbered stackup.
	// The first specialized driver will be responsible for the entire stackup.

	LoadBoardFactoryItf *factory(NULL);
	Core::InstrumentId stackId;
	for (int eeNum = 7; availEepAddrs.any() && (eeNum >= 1); eeNum--) {
		int eepAddr = 0xa0 + (2*eeNum);
		if (!availEepAddrs[eepAddr]) {
			continue;
		}
		Core::I2C_EepromT1 rawEep(_instrInfo, "I2cCap", getHwInterface().idI2c(), eeNum, 65536, 32, Core::I2C_Bus::S400k);
		Core::IdEeprom stackIdEep(new LBEepIdSec(rawEep, eeNum));
		stackIdEep.registerId(stackId);
		stackIdEep.updateInstrId(hwc);
		factory = findLoadBoardFactory(stackId);
		if (factory) {
			// std::cout << "     Loaded Specialized driver for StackAdapter " << eeNum
			// 	<< "\n                                : " << stackId << std::endl;
			// Stop looking.  Only one specialized driver can be loaded
			break;
		}
	}

	bool lbSignal = LoadBoard::getHwInterface().isLbrdPresent(hwc);
	bool lbEepPresent(!hwc.isSimMode() && _lbrdEep.isAvailable(hwc));
	bool lbPresent(lbSignal || lbEepPresent);
	bool resourcePresent(somethingPresent || lbEepPresent);
	somethingPresent |= lbPresent;

	// Save a copy of the old ID for comparison, and (re-)read both ID's
	const Core::InstrumentId oldId(_lbrdId);
	std::string description;
	bool hasId(true);
	if (factory) {
		// Found a driver for one of the stackups
		description = "Loadboard Driver";
		_lbrdId = stackId;
	}
	else if (lbEepPresent) {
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
	else if (availEepAddrs.any())
	{
		_lbrdId = adapterWithNoLbrd();
		hasId = false;
		description = "Adapter with no Loadboard";
	}
	else if(_simLBInstrId) {
		_lbrdId = *_simLBInstrId;
		somethingPresent = true;
		resourcePresent = true;
		description = "Simulating Loadboard";
	}
	else {
		_lbrdId = notPresentLbrd();
		hasId = false;
		description = "No Loadboard";
	}

	if (!factory) {
		factory = findLoadBoardFactory(_lbrdId);
	}

	// This _lbrdId will become the new _userLbrd
	bool changed = false;
	changed = changed || (oldId.serialNum()           != _lbrdId.serialNum());
	changed = changed || (oldId.getFullVRev()         != _lbrdId.getFullVRev());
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
		int eeSize(65536);
		if (lbEepPresent) {
			eeSize = LBEepSec::determineSize(hwc, _lbrdEep);
		}
		if (debug_enable) std::cout
			<< ".    Using GenericLB driver for : " << _lbrdId << std::endl;
		newLbrd = new GenericLoadBoard(_lbrdId, LoadBoard::getHwInterface(), eeSize);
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

	if (resourcePresent)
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
