/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ClockModule.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using Phoenix::ThctlClockModule;

//--------------------------------------------------------------------------
ThctlClockModule::ThctlClockModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c):
	InstrumentModule(iInfo, "ClkModule"),
	_eep(iInfo, "ClkModule", i2c, 0, 2048, Core::I2C_Bus::S400k),
	_idEp(new Core::EepromSection(_eep, "ClkId", IdStart, IdSize))
{ 
	_idEp.registerId(_modId);

	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "ClkMod-Scratch", ScratchStart, ScratchSize));
	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "ClkMod-Spare", SpareStart, _eep.getSize()-SpareStart));
}

ThctlClockModule::~ThctlClockModule()
{
}

Core::Eeprom *ThctlClockModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void ThctlClockModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo if not existent first time.
	if (_eep.isAvailable(hwc)) {
		_state = IsAlive;
		if (_idEp.updateInstrId(hwc)) return;
	}
	_state = ConfigError; // No Clock Module / ID, is an error for a valid THCTL.
}

//--------------------------------------------------------------------------
