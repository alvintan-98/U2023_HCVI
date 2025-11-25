/*******************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*******************************************************************/
#include "RS_UpDownConverter.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/instrument/InstrumentId.h"

using namespace LTXC;
using Xseries::RS_UpDownConverter;

//--------------------------------------------------------------------------
namespace
{
}

//--------------------------------------------------------------------------
RS_UpDownConverter::RS_UpDownConverter(const Core::InstrumentInfo &iInfo, Core::I2C_Bus &clink, const std::string &sNum, int id):
    InstrumentModule(iInfo, getModName(id)),
    _usbCommLink(clink)
{
	Core::InstrumentId::Updater updater(_modId);
	updater.setSerialNum(sNum); // Insert serial num into the Id.
}

RS_UpDownConverter::~RS_UpDownConverter()
{
}

std::string RS_UpDownConverter::getModName(int modId)
{
	if ((modId >= 1) && (modId <= 4)) return ("RsUdc"+std::to_string(modId));
	return "NotValidId";
}

Core::Eeprom *RS_UpDownConverter::findEeprom(const std::string &name, std::string *nameList)
{
    return NULL; // No eeprom info for now.
    Cosmos::Token tok(name.c_str()); // Convert to token to make case-insensitive.
    //if (tok == "Id") return &_eep;
    if ((nameList!=NULL) && name.empty()) *nameList = "Id";
    return NULL;
}

bool RS_UpDownConverter::validId(Core::HWContext &hwc)
{
	return true; // No id for now.
}

bool RS_UpDownConverter::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	return true;
}

void RS_UpDownConverter::hwProbe(Core::HWContext &hwc)
{
    if (!validId(hwc)) 
		_state = NonExistent;
    else if (_state < Configured) 
		_state = Configured;
}

void RS_UpDownConverter::configFinalize(Core::HWContext &hwc, const Core::InstrumentConfig::ConfigMode cmode)
{
    if (!doesExist())
        return; // Do not redo if not existent.

    _state = IsAlive;
	return;

    _state = ConfigError; // Error reading ModuleID.
}

//--------------------------------------------------------------------------
