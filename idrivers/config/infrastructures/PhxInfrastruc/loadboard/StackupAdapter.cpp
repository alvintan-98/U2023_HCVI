/*************************************************************************\   
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/    
#include "StackupAdapter.h" // Assure can compile standalone.

using namespace LTXC;
using Phoenix::StackupAdapter;
using CommonSys::LoadBoard;
using CommonSys::LBEepSec;
using CommonSys::LBEepIdSec;
using CommonSys::LBEepScratchSec;
using CommonSys::LBEepHistSec;
using CommonSys::LBEepUserSec;
using CommonSys::LBEepCalSec;

//-----------------------------------------------------------------------------
StackupAdapter::StackupAdapter(
	const Core::InstrumentInfo &iInfo,
	LoadBoard::HwInterface &hwIf,
	const std::string &name,
	int eeId,
	int eeSize
)	: CommonSys::StackupAdapter(iInfo, name)
	, _i2cEepAddr(eeId)
	, _i2cEep(iInfo, name, hwIf.idI2c(), _i2cEepAddr, eeSize, LBEepSec::calcPageSize(eeSize), Core::I2C_Bus::S100k)
	, _i2cEepIdSec(new LBEepIdSec(_i2cEep, _i2cEepAddr))
	, _idEp(_i2cEepIdSec)
{
	_idEp.registerId(_modId);

	iInfo.getInstr().registerEeprom(*_i2cEepIdSec);

	LBEepSec *eepSec = new LBEepScratchSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		iInfo.getInstr().registerEeprom(*eepSec);
	}
	else {
		delete eepSec;
	}

	eepSec = new LBEepHistSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		_history = new Core::InstrumentHistory(eepSec);
		iInfo.getInstr().registerEeprom(*eepSec);
	} else {
		delete eepSec;
	}

	eepSec = new LBEepUserSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		_userData = eepSec;
		iInfo.getInstr().registerEeprom(*eepSec);
	} else {
		delete eepSec;
	}

	eepSec = new LBEepCalSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		_calStore = eepSec;
		iInfo.getInstr().registerEeprom(*eepSec);
	} else {
		delete eepSec;
	}
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

StackupAdapter::~StackupAdapter() 
{
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

Core::Eeprom *StackupAdapter::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_i2cEep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0;
}

void StackupAdapter::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not re-read the eeprom over and over
	if (hwc.isSimMode() || (_i2cEep.isAvailable(hwc) && _idEp.updateInstrId(hwc))) {
		_state = IsAlive;
		return;
	}
	_state = ConfigError; // No Eeprom or err updating ID, is an error for a Stackup Adapter
}

//--------------------------------------------------------------------------
