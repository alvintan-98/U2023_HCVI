/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "XseriesLoadBoardHandler.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "XseriesLoadBoard.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"

using namespace LTXC;
using Xseries::LoadBoardHandler;

namespace {
	const std::string _lbrdRsrcName("LoadBoard");

	int debug_enable(0);
        // Refactor with fix for SPR174079
	void enable_debug() {
	  debug_enable = Cosmos::EnvAccess::getInt("LTXC_DEBUG_LOADBOARDHANDLER", 0);
	}
        // SPR174079. If the MAIN LB EEPROM is invalid, set this ENV variable to 1
        // to prevent it from using the AUX EEPROM as the main ID
        int allowBlankMain =
	  Cosmos::EnvAccess::getInt("COHU_XS_ALLOW_BLANK_LBMAIN_EEPROM", 0);

	CommonSys::LoadBoard *_startupLbrd(0);

} // end unnamed namespace

//------------------------------------------------------------------------------

LoadBoardHandler::LoadBoardHandler(LoadBoard::HwInterface &hwIf)
	: CommonSys::LoadBoardHandler(hwIf)
	, _mainEep1(_instrInfo, "MainId", hwIf.idI2c(), /*devId*/0, 1024, Core::I2C_Bus::S100k)
	, _mainIdEep(new LBEepIdSec(_mainEep1, /*externAddr*/0), _lbrdId)
	, _mainEep2Addr(4)
	, _mainEep2(NULL)
	, _aux_Eep1(_instrInfo, "AuxId", hwIf.i2cBus(), /*devId*/0, 1024, Core::I2C_Bus::S100k)
	, _aux_IdEep(new LBEepIdSec(_aux_Eep1, /*externAddr*/0), _aux_Id)
	, _aux_Eep2Addr(4)
	, _aux_Eep2(NULL)
{
	registerCore(_myBus, _mainIdEep, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
	_mainIdEep.registerId(_lbrdId);
	_aux_IdEep.registerId(_aux_Id);

	_myBus.registerEeprom(_mainEep1); // Register the raw eeprom for debug access, incase needed.
	_myBus.finalizeConstruction(hwIf);
	enable_debug();
}

LoadBoardHandler::~LoadBoardHandler() 
{
}

//-----------------------------------------------------------------------------
// Provide capabilitity for un-installation and re-installation of the loadboard
// This function is more complicated than the Phoenix version, because the conventions
// are not always followed.
//
// Broken conventions:
//
// (1) The main eeprom should be on the loadboard,
//     and the aux eeprom should be on the adapter,
//     ... but no, sometimes it is the opposite
//     The algorithm creates a generic higher priority to "aux" for custom drivers,
//     and higher priority to "main" for generic drivers.
//
// (2) A loadboard should have one of the 2 (main/aux) eeproms,
//     but some loadboards (notably our own UILB's) have both main and aux,
//     making it look like there is both a loadboard and an adapter, when there really isn't.
//     Fortunately there is no harm done (unless someone mis-programs the aux eeprom)
//
// Comments:
// (a) Eeproms with bad checksums (or unrecognized format such as HFI loadboard)
//     are treated as blank.
// (b) 2 good eeproms on main look like 1 bad eeprom. Same for aux.
//     This can be caused by setting the Centaur switches to the wrong position.
//     It can't be detected by software.
//
//-------------------------------------------------------------------------
// Anticipated custom drivers include:
//   Loadboard driver (e.g. UILB),
//   Adapter driver (e.g. Centaur).
//
//-------------------------------------------------------------------------
// Rules:
//   A custom driver owns the responsibility to determine which (main or aux)
//   is connected to the loadboard, and which (the other) is connected to the adapter.
//   With no custom driver, no Adapter object will be created.
//
//-------------------------------------------------------------------------
// Algorithm:
// 1. A good aux eeprom with a custom driver
// 2. a good main eeprom with a custom driver
// 3. A good main eeprom with a generic Xseries::LoadBoard driver
// 4. A good aux eeprom with a generic Xseries::LoadBoard driver
// 5. A bad main eeprom with a generic Xseries::LoadBoard driver
// 6. A bad aux eeprom  with a generic Xseries::LoadBoard driver
// 7. a Simulated loadboard, start its driver (Custom or generic)
// 8. No eeproms therefore no loadboard

void LoadBoardHandler::instantiateDependencies(Core::InstrumentConfig::ConfigMode cmode, Core::InstrumentIDMap const &simIDs)
{
    if (_startupLbrd) return; // Only perform process once.
    CommonSys::LoadBoardHandler::instantiateDependencies(cmode, simIDs);  // Let baseclass setup the simId.
    _startupLbrd = detectLoadboard(Core::HWContext::getCurrentThreadHWContext(), true);
    if (_startupLbrd) {
        Core::TesterBus::InstrumentTable::getInstrumentTable().setShadowInstrInfo(_instrInfo, _startupLbrd);
        _startupLbrd->instantiateDependencies(cmode, simIDs); // Let startup version try to pick out simulation info.
        _userLbrd = 0; // Clear so baseClass does not try to use.  Its to early.
    }
}

void LoadBoardHandler::_setupLoadboard(Core::HWContext &hwc) 
{
	LoadBoard *newLbrd(_startupLbrd);
    bool wasPresent(_userLbrd != 0);

    if (newLbrd) 
        _startupLbrd = 0;
    else 
        newLbrd = detectLoadboard(hwc, false);

    Core::Resource lbrdRsrc(_lbrdRsrcName); // Get existing loadboard rsrcMask.
    Cosmos::BitMask lbrdMask(lbrdRsrc.constructMask());

	if (newLbrd) { // New loadboard driver, establish it as the userLoadboard.
		_userLbrd = newLbrd;

        Core::TesterBus::InstrumentTable::getInstrumentTable().setShadowInstrInfo(_instrInfo, newLbrd);
        _userLbrd->hwProbe(hwc);
        _userLbrd->hwConfig(hwc, Core::InstrumentConfig::Full);
        _userLbrd->instantiateDrivers();

        lbrdMask += getSlotId(); // Add our slotId (rsrc) to the loadboard RsrcMask.
    }
    else 
        if (!_userLbrd && wasPresent) // Loadboard was removed.
            lbrdMask -= getSlotId(); // Subtract our slotId (rsrc) from the loadboard RsrcMask.

    Core::ResourceManager::Reference().createResourceGroup(_lbrdRsrcName, lbrdMask);
	if (debug_enable) std::cout
		<< ".   End LoadBoardHandler::_setupLoadboard()" << std::endl;
}

CommonSys::LoadBoard *LoadBoardHandler::detectLoadboard(Core::HWContext &hwc, bool inSysStartup) 
{
	if (debug_enable) std::cout
		<< ".   Entering LoadBoardHandler::_setupLoadboard()"
		<< "\n.    Old Main ID            : " << _lbrdId
		<< "\n.    Old Aux ID             : " << _aux_Id << std::endl;

	bool somethingPresent = false; // true unless the head is bare (no LB or Adapter)
	bool lbSignal(false);
	std::string description("Loadboard");

    Cosmos::BitMask scanEepAddrs("0xa0, 0xa2..0xae");
	if (debug_enable) std::cout
		<< ".    LoadBoardHandler scanning main and aux for module addresses: " << scanEepAddrs << std::endl;
	Core::I2C_Bus &mainI2C(getHwInterface().idI2c());
	Core::I2C_Bus &aux_I2C(getHwInterface().i2cBus());
    Cosmos::BitMask availMainEepAddrs;
    Cosmos::BitMask availAux_EepAddrs;
	if (!hwc.isSimMode()) {

		// SPR 151127 - Don't try to read the eeprom if the I2C bus is dead.
		// This is because SDA stuck low looks the same as ACK, resulting in a bad read.

		mainI2C.init(hwc, Core::I2C_Bus::S100k);
		std::string i2cWhyFailed;
		if (mainI2C.hasError(hwc, &i2cWhyFailed)) {
			lbSignal = true; // I2C bus is shorted low, therefore a loadboard is installed
			std::cout << "     LoadBoard warning - " << i2cWhyFailed << std::endl;
		}
		else {
			Core::I2C_DeviceScanner(mainI2C).scan(hwc, scanEepAddrs, availMainEepAddrs);
		}

		aux_I2C.init(hwc, Core::I2C_Bus::S100k);
		if (aux_I2C.hasError(hwc, &i2cWhyFailed)) {
			lbSignal = true;
			std::cout << "     LoadBoard warning - " << i2cWhyFailed << std::endl;
		}
		else {
			Core::I2C_DeviceScanner(aux_I2C).scan(hwc, scanEepAddrs, availAux_EepAddrs);
		}

		if (availMainEepAddrs.any() || availAux_EepAddrs.any()) {
			somethingPresent = true;
			if (debug_enable) std::cout
				<< ".    LoadBoardHandler found I2C devices" << std::endl
				<< ".      at main I2C addresses: " << availMainEepAddrs << std::endl
				<< ".      and aux I2C addresses: " << availAux_EepAddrs << std::endl;
		} else {
			if (debug_enable) std::cout
				<< ".    LoadBoardHandler: No i2c eeproms found" << std::endl;
		}
	}

	// Save a copy of the old ID's for comparison, before (re-)reading the ID's
	const Core::InstrumentId oldAux_Id(_aux_Id);
	const Core::InstrumentId oldMainId(_lbrdId);

    CommonSys::LoadBoardFactoryItf *factory(NULL);
	bool aux_EepPresent(!hwc.isSimMode() && availAux_EepAddrs[0xA0]);
	bool aux_eeprom_good(false);
	if (aux_EepPresent) {
		aux_eeprom_good = _aux_IdEep.updateInstrId(hwc);
		if ( !aux_eeprom_good) {
			description = "Invalid Checksum";
			if (debug_enable) std::cout
				<< ".    LoadBoard warning: Invalid Checksum on " << aux_I2C.name() << " eeprom" << std::endl;
		}
		// (1) A good aux eeprom with a custom driver
		factory = findLoadBoardFactory(_aux_Id);
	}

	bool mainEepPresent(!hwc.isSimMode() && availMainEepAddrs[0xA0]);
	bool EepPresent(mainEepPresent || aux_EepPresent);
	bool lbPresent(lbSignal || EepPresent);
	somethingPresent |= lbPresent;

	bool main_eeprom_good(false);
	const Core::InstrumentId *newId = &_lbrdId;
	const Core::InstrumentId *oldId = &oldMainId;
	bool hasId(true);
	Core::I2C_Bus *i2c = &getHwInterface().idI2c();

	if (factory) {
		// 1. A good aux eeprom with a custom driver
		description = "Aux Loadboard Driver";
		newId = &_aux_Id;
		oldId = &oldAux_Id;
		i2c = &getHwInterface().i2cBus();
	}
	else if (mainEepPresent)
	{
		main_eeprom_good = _mainIdEep.updateInstrId(hwc);
		if ( !main_eeprom_good) {
			std::cout << "     LoadBoard warning: Invalid Checksum on " << mainI2C.name() << " eeprom" << std::endl;
			description = "Invalid Checksum";
		} else {
			factory = findLoadBoardFactory(_lbrdId);
			if (factory) {
				// 2. a good main eeprom with a custom driver
				description = "Loadboard Driver";
			}
		}
	}

	if (factory) {
		hasId = true;
	}
	else if (main_eeprom_good) {
		// 3. A good main eeprom with a generic Xseries::LoadBoard driver
	}
	else if (aux_eeprom_good && !allowBlankMain /* SPR174079*/) {
		// 4. A good aux eeprom with a generic Xseries::LoadBoard driver
		description = "Loadboard Aux";
		newId = &_aux_Id;
		oldId = &oldAux_Id;
		i2c = &getHwInterface().i2cBus();
	}
	else if (mainEepPresent) {
		// 5. A bad main eeprom with a generic Xseries::LoadBoard driver
		// ID name already set to "InvalidOr_BlankEeprom"
		_lbrdId = nonEepromLbrd();
		hasId = false;
	}
	else if (aux_EepPresent) {
		// 6. A bad aux eeprom  with a generic Xseries::LoadBoard driver
		// ID name already set to "InvalidOr_BlankEeprom"
		_lbrdId = nonEepromLbrd();
		hasId = false;
		newId = &_aux_Id;
		oldId = &oldAux_Id;
		i2c = &getHwInterface().i2cBus();
	}
	else if (lbSignal) {
		// Loadboard exists but does not have an eeprom
		description = "Loadboard has no Id Eeprom";
		_lbrdId = nonEepromLbrd();
		hasId = false;
	}
	else if(_simLBInstrId) {
		// 7. a Simulated loadboard, start its driver (Custom or generic)
		_lbrdId = *_simLBInstrId;
		somethingPresent = true;
		description = "Simulating Loadboard";
	}
	else {
		// 8. No eeproms therefore no loadboard
		_lbrdId = notPresentLbrd();
		hasId = false;
		description = "No Loadboard";
	}

	if (!factory) {
		factory = findLoadBoardFactory(_lbrdId);
	}
    if (inSysStartup && !factory) { // Do nothing if in startup and no Factory found. 
        _aux_Id = oldAux_Id; // This assures there is no change to prior startup sequence.
        _lbrdId = oldMainId; 
        return 0; 
    }
	// This newId will become the new _userLbrd
	bool changed = false;
	changed = changed || (oldId->getFullVRev()         != newId->getFullVRev());
	changed = changed || (oldId->serialNum()           != newId->serialNum());
	changed = changed || (oldId->getFullName()         != newId->getFullName());
	changed = changed || (oldId->getSystemDriverName() != newId->getSystemDriverName());

	if (changed) {
		std::cout << "     Slot[" << getSlotId() << "]: " << description << " : ";
		if (hasId) {
			std::cout << *newId << std::endl;
		} else {
			std::cout << newId->getFullName() << std::endl;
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
			return 0;
		}
		delete _userLbrd;
		_userLbrd = 0;
	}

	// At this point, the loadboard or adapter has changed
	// and the old driver has been deleted.
	// (re)Instantiate a LoadBoard, unless the head is completely bare
	LoadBoard *newLbrd(0);
	if (factory) {
		newLbrd = factory->create(*newId, getHwInterface());
		if (debug_enable && newLbrd) std::cout
			<< ".    Started Loadboard driver   : " << *newId << std::endl;
	}
    if (!inSysStartup) { // Skip local setup if in SysStartup, the full system sequence will be performed on the instrument.
        if (!newLbrd && somethingPresent) {
            if (debug_enable) 
                std::cout << ".    Using GenericLB driver for : " << *newId << std::endl;
            int eepSize = LBEepSec::determineSize(hwc, *i2c);
            if (eepSize < 256) eepSize = 256; // Always define IdEeprom if something present.
            newLbrd = new Xseries::LoadBoard(*newId, getHwInterface(), *i2c, eepSize);
        }
    }
    return newLbrd;
}

//-----------------------------------------------------------------------------
// The only thing this adds to the base class, is the complaint for a missing eeprom
void LoadBoardHandler::selfInit(Core::HWContext& hwc) 
{
	if (!isConfigured()) return;
	CommonSys::LoadBoardHandler::selfInit(hwc);
}

//-----------------------------------------------------------------------------
