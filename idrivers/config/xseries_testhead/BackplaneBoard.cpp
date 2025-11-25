/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BackplaneBoard.h" // 1st include to assure can compile standalone.
#include "xseries_initMgr/UTLXInit.h"
#include "testerbus/manager/InstrumentTable.h"
#include "config/xseries_ssba/SSBABoard.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"

using namespace LTXC;
using Xseries::BackplaneBoard;

using Xseries::SSBABoard;
using CommonSys::LoadBoard;

// Backplane registers for the Loadboard (slot 0,32,64,96) from 924-0033-00
#define DUT_BD_PROM1 0x008  // Main
#define DUT_BD_PROM2 0x009  // Aux

//-----------------------------------------------------------------------------
BackplaneBoard::BackplaneBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &bigBus)
	: InstrumentModule(iInfo, "Testhead")
	, _bigBus(bigBus)
	, _regBus(_bigBus)
	, _i2cBusMain(_serialBusMutex, DUT_BD_PROM1, "i2cMain", _bigBus)
	, _i2cBusAux(_serialBusMutex, DUT_BD_PROM2, "i2cAux", _bigBus)
{
	// int ssbaSlot = 1;
	// Core::Instrument &ssba = *Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ssbaSlot);
	_lbrdInterface.setParent(*this);
}

//-----------------------------------------------------------------------------
BackplaneBoard::~BackplaneBoard()
{
}


void BackplaneBoard::setLbrdHandler(Core::Instrument &inst)
{
	_lbrdInterface.setHandler(inst);
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void BackplaneBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 
	// TODO fill in if this instrument exists on DiamondX 
}

//-----------------------------------------------------------------------------
LoadBoard::HwInterface &BackplaneBoard::getLbrdIf()
{
	return _lbrdInterface;
}

//-----------------------------------------------------------------------
void BackplaneBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
}

//-----------------------------------------------------------------------
void BackplaneBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
}

//-----------------------------------------------------------------------
bool BackplaneBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	return true;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void BackplaneBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else {
		_state = ConfigError;
	}
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void BackplaneBoard::instantiateDrivers()
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the Testhead (may occur multiple times after power-on).
void BackplaneBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
void BackplaneBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool BackplaneBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void BackplaneBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void BackplaneBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
BackplaneBoard::LbrdIf::LbrdIf(): _parent(0)
{
}

BackplaneBoard::LbrdIf::~LbrdIf()
{
}

void BackplaneBoard::LbrdIf::setParent(BackplaneBoard &par)
{
	_parent = &par;
}

void BackplaneBoard::LbrdIf::setHandler(Core::Instrument &inst)
{
	_handler = &inst;
}

Core::Instrument &BackplaneBoard::LbrdIf::getHandler()
{
	if (_handler) return *_handler;
	COSMOS_THROW(Cosmos::RuntimeError,
				 "SSBA::lbrdGetHandler Handler instrument not initialized.",
				 (_parent->getIndexName()+"::"+_parent->getName()));
}

// For Xseries, there is no loadboard present signal
// Eeprom presence proves the loadboard is installed (same as Legacy Envision)
bool BackplaneBoard::LbrdIf::isLbrdPresent(Core::HWContext &hwc)
{
	if (hwc.isSimMode()) {
		return true;
	}
	Cosmos::BitMask scanEepAddrs("0xa0, 0xa2..0xae");
	Cosmos::BitMask availMainEepAddrs;
	Core::I2C_DeviceScanner(idI2c()).scan(hwc, scanEepAddrs, availMainEepAddrs);
	if (availMainEepAddrs.any()) {
		return true;
	}
	Cosmos::BitMask availAux_EepAddrs;
	Core::I2C_DeviceScanner(i2cBus()).scan(hwc, scanEepAddrs, availAux_EepAddrs);
	if (availAux_EepAddrs.any()) {
		return true;
	}
	return false;
}

bool BackplaneBoard::LbrdIf::isHvAuthorized(Core::HWContext &hwc)
{
	return isLbrdPowerOk(hwc);
}

// Returns true if OK
bool BackplaneBoard::LbrdIf::isLbrdPowerOk(Core::HWContext &hwc)
{
	// Power is controlled via the SSBABoard in slot 1
	int ssbaSlot(1);
	Core::RegisterBus &ssbaBigBus = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ssbaSlot)->getRegisterBusByName("BigBus");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(ssbaBigBus);
	int rslt(reg.read(SSBABoard::SSBA_BD_CSR));
	int mask(SSBABoard::DUT_SITE_OFF|SSBABoard::POWER_FAULT|SSBABoard::DUTPOWER_ENABLE);
	rslt &= mask;
	return (rslt == SSBABoard::DUTPOWER_ENABLE);
}

bool BackplaneBoard::LbrdIf::isLbrdPowerEnable(Core::HWContext &hwc)
{
	int ssbaSlot(1);
	Core::RegisterBus &ssbaBigBus = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ssbaSlot)->getRegisterBusByName("BigBus");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(ssbaBigBus);
	int rslt(reg.read(SSBABoard::SSBA_BD_CSR));
	rslt &= SSBABoard::DUTPOWER_ENABLE;
	return (rslt == SSBABoard::DUTPOWER_ENABLE);
}

bool BackplaneBoard::LbrdIf::isCalBusBusy(Core::HWContext &hwc)
{
    return false;
}

int BackplaneBoard::LbrdIf::lbrdPowerAvailable() const
{
	// +5, -5, +15, -15, +20V, 48V
	int avail ( LoadBoard::VP5p0 | LoadBoard::VN5p0 | LoadBoard::VP15p0 | LoadBoard::VN15p0 | LoadBoard::Bulk48);
	return avail;
}

bool BackplaneBoard::LbrdIf::lbrdPowerEnable(Core::HWContext &hwc, int pwrMask)
{
	int avail(lbrdPowerAvailable());
	int nonavail(pwrMask & ~avail);
	if (nonavail) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "Backplane::lbrdPowerEnable Non supported voltage requested",
					 (_parent->getIndexName()+"::"+_parent->getName()));
	}

	// There is only one enable register (all on, or all off).
	int allOn(pwrMask & avail);
	int enableBit = allOn ? SSBABoard::DUTPOWER_ENABLE : 0;
	
	int ssbaSlot(1);
	Core::RegisterBus &ssbaBigBus = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(ssbaSlot)->getRegisterBusByName("BigBus");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(ssbaBigBus);

	int pstat(reg.read(SSBABoard::SSBA_BD_CSR));
	int powerFault = (pstat & (SSBABoard::POWER_FAULT|SSBABoard::DUT_SITE_OFF));
	int prevEnable = (pstat & SSBABoard::DUTPOWER_ENABLE);

	pstat &= ~(SSBABoard::DUT_SITE_OFF|SSBABoard::POWER_FAULT|SSBABoard::DUTPOWER_ENABLE);
	pstat |= enableBit;

	bool changed((enableBit != prevEnable) || powerFault);
	if (changed) {
		reg.write(SSBABoard::SSBA_BD_CSR, pstat);
		Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
		Cosmos::MicroSecDelay::wait(50000);  // Wait 50ms sec for supplies to powerup.
	}

	return changed;
}

// Returns true if OK
bool BackplaneBoard::LbrdIf::lbrdPowerCheck(Core::HWContext &hwc, int pwrMask)
{
	int nonavail(pwrMask & ~lbrdPowerAvailable());
	if (nonavail) {
		COSMOS_THROW(Cosmos::RuntimeError, "SSBA::lbrdPowerCheck Non supported voltage requested", "");
	}

	return isLbrdPowerOk(hwc);
}

//-----------------------------------------------------------------------------------------
