/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RF32_Interconnect.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using Phoenix::RF32_Interconnect;

//--------------------------------------------------------------------------
RF32_Interconnect::RF32_Interconnect(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c):
	InstrumentModule(iInfo, "RFAI"),
	_eep(iInfo, "RFAI", i2c, 0, 8192), // Eeprom is 8k size
	_idEp(new Core::EepromSection(_eep, "RFAI", IdStart, IdSize))
{ 
	_idEp.registerId(_modId);

	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "RFAI-Scratch", ScratchStart, ScratchSize));
	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "RFAI-Spare", SpareStart, _eep.getSize()-SpareStart));
}

RF32_Interconnect::~RF32_Interconnect()
{
}

bool RF32_Interconnect::validId(Core::HWContext &hwc)
{
	return _eep.isAvailable(hwc);
}

Core::Eeprom *RF32_Interconnect::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void RF32_Interconnect::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo if not existent first time.
	if (_eep.isAvailable(hwc)) {
		_state = IsAlive;
		if (_idEp.updateInstrId(hwc)) return;
	}
	_state = ConfigError; // No Interconnect Module / bad Id is an error for a valid RF32 system adapter.
}

//--------------------------------------------------------------------------
