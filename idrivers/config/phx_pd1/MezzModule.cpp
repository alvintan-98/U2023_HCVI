/*************************************************************************\    
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "MezzModule.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using Phoenix::Pd2xMezzModule;

//--------------------------------------------------------------------------
Pd2xMezzModule::Pd2xMezzModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c):
	InstrumentModule(iInfo, "MezzModule"),
	_eep(iInfo, "MezzModule", i2c, 0, 8192),
	_idEp(new Core::EepromSection(_eep, "MezzId", IdStart, IdSize))
{ 
	_idEp.registerId(_modId);

	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "MezzMod-Scratch", ScratchStart, ScratchSize));
	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "MezzMod-Spare", SpareStart, _eep.getSize()-SpareStart));
}

Pd2xMezzModule::~Pd2xMezzModule()
{
}

Core::Eeprom *Pd2xMezzModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void Pd2xMezzModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo if not existent first time.
	if (_eep.isAvailable(hwc)) {
		_state = IsAlive;
		if (_idEp.updateInstrId(hwc)) return;
	}
	_state = ConfigError; // No Clock Module / ID, is an error for a valid THCTL.
}

//--------------------------------------------------------------------------
