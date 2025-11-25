/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NightHawkNonCPLDModule.h" // 1st include to assure can compile standalone.

using namespace LTXC;
using namespace Core;

using ICpiSupport::NightHawkNonCPLDModule;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// class NightHawkNonCPLDModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkNonCPLDModule::NightHawkNonCPLDModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------

NightHawkNonCPLDModule::NightHawkNonCPLDModule(Core::InstrumentInfo& iInfo, const std::string &name, Phoenix::CpiIdEep::SecType section, Phoenix::CPInModule *cpiN) : 
	InstrumentModule(iInfo, name),
    _cpiN(cpiN),
    _section(section),
    _eep(&(cpiN->allocateIdSection(section))),
    _idEeprom(_eep)
{
    
	_idEeprom.registerId(_modId);
//    iInfo.getInstr().registerEeprom(*_eep);
    _state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkNonCPLDModule::~NightHawkNonCPLDModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
NightHawkNonCPLDModule::~NightHawkNonCPLDModule()
{
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkNonCPLDModule::validId
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
bool NightHawkNonCPLDModule::validId(Core::HWContext& hwc)
{
//	_state = IsAlive;
	return _cpiN->validId(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkNonCPLDModule::hwProbe
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkNonCPLDModule::hwProbe(Core::HWContext& hwc)
{

	if (!validId(hwc)) 
		_state = NonExistent;
	else
		_state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------
// NightHawkNonCPLDModule::configFinalize
//-------------------------------------------------------------------------------------------------------------------------------------------------------------
void NightHawkNonCPLDModule::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{

	// Do not redo if not existent first time.
//	if (_state >= ConfigError) //NonExistent =0, Instanciated = 1, ConfigError = 2, NeedsFpga =3, Configured = 4, IsAlive =5
//		return;

	_state = IsAlive;
	if (_idEeprom.updateInstrId(hwc)) 
		return;

	// Error reading ModuleID.
	_state = ConfigError;
}



Core::Eeprom *NightHawkNonCPLDModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return _eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}
