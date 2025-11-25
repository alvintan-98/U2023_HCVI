/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/
#include "PluginModuleId.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "TailorInstrModule.h"

using namespace LTXC;
using Tailor::PluginId;

//--------------------------------------------------------------------------
PluginId::PluginId(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c, const std::string &modName):
	InstrumentModule(iInfo, modName),
	_eep(iInfo, modName, i2c, 0, TailorInstrModule::IdEepromSize, 32),
	_idEp(new Core::EepromSection(_eep, modName+"Id", TailorInstrModule::IdStart, TailorInstrModule::IdSize))
{ 
	_idEp.registerId(_modId);

    _state = Instanciated;
}

PluginId::~PluginId()
{
}

Core::Eeprom *PluginId::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void PluginId::setSimId(const Core::InstrumentId &id)
{
    _state = Configured; // ID set, set as configured.
    _modId = id; 
}

bool PluginId::validId(Core::HWContext &hwc) 
{
    if (_state > Instanciated) return true; // Once ID is set, it stays valid.
    if (hwc.isSimMode() || !_eep.isAvailable(hwc)) {
        _state = NonExistent;   // Sim mode ID not set or real mode NoID.  Module is non-existent.
        return false;
    }
    if (_idEp.updateInstrId(hwc)) {
        _state = Configured;
        return true;
    }
    _state = ConfigError; // Id eeprom exists but is invalid.
    return false;
}

void PluginId::hwProbe(Core::HWContext&) 
{
}

void PluginId::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != NonExistent) {
        _state = ConfigError; // To get here, the ID is valid but does not identify a valid TailorInstrModule factory type.

        int spareSize   = _eep.getSize() - TailorInstrModule::IdSize - TailorInstrModule::ScratchSize;
        int scratchStrt = _eep.getSize() - TailorInstrModule::ScratchSize;

        getInstrInfo().getInstr().registerEeprom
            (*new Core::EepromSection(_eep, getName()+"-Scratch", scratchStrt, TailorInstrModule::ScratchSize));
        getInstrInfo().getInstr().registerEeprom
            (*new Core::EepromSection(_eep, getName()+"-Spare", TailorInstrModule::IdSize, spareSize));
    }
}

//--------------------------------------------------------------------------
