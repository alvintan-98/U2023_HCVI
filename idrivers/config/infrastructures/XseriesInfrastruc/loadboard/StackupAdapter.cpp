/*************************************************************************\   
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/    
#include "StackupAdapter.h" // Assure can compile standalone.

using namespace LTXC;
using Xseries::StackupAdapter;
using CommonSys::LoadBoard;
using Xseries::LBEepSec;
using Xseries::LBEepIdSec;
using Xseries::LBEepScratchSec;
using Xseries::LBEepHistSec;
using Xseries::LBEepUserSec;
using Xseries::LBEepCalSec;

//-----------------------------------------------------------------------------
StackupAdapter::StackupAdapter(
	const Core::InstrumentInfo &iInfo,
	LoadBoard::HwInterface &hwIf,
	const std::string &name,
	Core::I2C_Bus &i2c,
	int eeSize
)	: CommonSys::StackupAdapter(iInfo, name)
	, _i2c(i2c)
	, _i2cEepAddr(0)
	, _i2cEep(iInfo, name, i2c, _i2cEepAddr, eeSize, Core::I2C_Bus::S100k)
	, _i2cEepIdSec(new LBEepIdSec(_i2cEep, _i2cEepAddr))
    , _idTrans(_i2cEepIdSec, _modId)
{
    _idTrans.registerId(_modId);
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
	if (hwc.isSimMode()) {
		_state = IsAlive;
		return;
	}
	if (_i2cEep.isAvailable(hwc)) {
		bool checksumOK = _idTrans.updateInstrId(hwc);
		if ( !checksumOK) {
			// SPR151127: this is not considered an error
			std::cout << "     LoadBoard warning: Invalid Checksum on " << _i2c.name() << " eeprom" << std::endl;
		}
		_state = IsAlive;
		return;
	}
	_state = ConfigError;
}

//--------------------------------------------------------------------------
