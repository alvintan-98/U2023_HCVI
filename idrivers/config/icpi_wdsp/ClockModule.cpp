//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ClockModule.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP_DIG
#include "ClockModule.h" // Assure can compile standalone.
// Core
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using WDSP_DIG::WdspClockModule;

//--------------------------------------------------------------------------
WdspClockModule::WdspClockModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c):
	InstrumentModule(iInfo, "ClkModule"),
	_eep(iInfo, "ClkModuleID", i2c, 0, 8192, 32),
	_idEp(new Core::EepromSection(_eep, "ClkId", IdStart, IdSize))
{ 
	_idEp.registerId(_modId);

	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "ClkMod-Scratch", ScratchStart, ScratchSize));
	iInfo.getInstr().registerEeprom
		(*new Core::EepromSection(_eep, "ClkMod-Spare", SpareStart, _eep.getSize()-SpareStart));
}

WdspClockModule::~WdspClockModule()
{
}

Core::Eeprom *WdspClockModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void WdspClockModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo if not existent first time.
	if (_eep.isAvailable(hwc)) {
		_state = IsAlive;
		if (_idEp.updateInstrId(hwc)) return;
	}
	_state = ConfigError; // No Clock Module / ID, is an error for a valid WDSP_DIG.
}

//--------------------------------------------------------------------------
