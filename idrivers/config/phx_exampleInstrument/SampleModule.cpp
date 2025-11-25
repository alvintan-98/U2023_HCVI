/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SampleModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;
using Phoenix::SampleInstr::PlugOnModule;

//--------------------------------------------------------------------------
namespace {
	enum {
		EepRawSize = 8192, // 24C64 is default device in AGILE
		ScratchStart =0,   // Put scratch first incase over-written.
		ScratchSize  =256, // Put scratch first incase over-written.
		IdStart = ScratchSize, // Id follows scratch space.
		IdSize  = 512,  // Id is given 512 bytes.
		SpareStart = IdStart + IdSize
	};

	// Make / hard code module name. 
	//  Assure name is unique for instrument.
	//  Best is a 4 to 8 character lenght to be simple.
	std::string determineName(Core::I2C_Bus &i2c, int i2cAddr) {
		std::stringstream mkname;
		mkname <<i2c.name()<<"_PlugOnMod"<<i2cAddr;
		return mkname.str();
	}
}

//--------------------------------------------------------------------------
PlugOnModule::PlugOnModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c, int i2cAddr):
	InstrumentModule(iInfo, determineName(i2c, i2cAddr)),
	_eep(iInfo, getName(), i2c, i2cAddr, EepRawSize, 32),
	_idEp(new Core::EepromSection(_eep, _eep.getName()+"-Id", IdStart, IdSize))
{ 
	_idEp.registerId(_modId);
}

PlugOnModule::~PlugOnModule()
{
}

Core::Eeprom *PlugOnModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

bool PlugOnModule::validId(Core::HWContext &hwc)
{
	return _eep.isAvailable(hwc);
}

void PlugOnModule::hwProbe(Core::HWContext &hwc)
{
	if (!validId(hwc)) _state = NonExistent;
	else {
		_state = Instanciated;
		getInstrInfo().getInstr().registerEeprom
			(*new Core::EepromSection(_eep, _eep.getName()+"-Scratch", ScratchStart, ScratchSize));
		getInstrInfo().getInstr().registerEeprom
			(*new Core::EepromSection(_eep, _eep.getName()+"-Spare", SpareStart, _eep.getSize()-SpareStart));
	}
}

void PlugOnModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state >= ConfigError) return; // Do not redo if not existent first time.

	_state = IsAlive;
	if (_idEp.updateInstrId(hwc)) return;

	_state = ConfigError; // Error reading ModuleID.
}

//--------------------------------------------------------------------------
