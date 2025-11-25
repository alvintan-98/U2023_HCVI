/*************************************************************************\    
* (c) Copyright 2017-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "VI1MezzModule.h" // Assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace LTXC;
using Phoenix::VI1MezzanineModule;

//--------------------------------------------------------------------------
VI1MezzanineModule::VI1MezzanineModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c)
  : InstrumentModule(iInfo, VI1MezzanineModuleName),
    _modId("LTXC", "PHX_" VI1MezzanineModuleName, "00.AC", "974-1743"),
    _eep(iInfo, VI1MezzanineModuleName, i2c, 1, 8192),
//    _idEp(new Core::EepromSection(_eep, VI1MezzanineModuleName "Id", IdStart, IdSize)),
    _idEp(new Core::EepromSection(_eep, "Id", IdStart, IdSize))
{ 
  _idEp.registerId(_modId);

  iInfo.getInstr().registerEeprom
    (*new Core::EepromSection(_eep, VI1MezzanineModuleName "-Scratch", ScratchStart, ScratchSize));
  iInfo.getInstr().registerEeprom
    (*new Core::EepromSection(_eep, VI1MezzanineModuleName "-Spare", SpareStart, _eep.getSize()-SpareStart));
}

VI1MezzanineModule::~VI1MezzanineModule()
{
}

Core::Eeprom *VI1MezzanineModule::findEeprom(const std::string &name, std::string *nameList)
{
  Cosmos::Token tok(name.c_str());
  if (tok == "Id")
    return &_eep;
  if (nameList && name.empty())
    *nameList = "Id";
  return 0; 
}

void VI1MezzanineModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured)
    return; // Do not redo if not existent first time.
  if (_eep.isAvailable(hwc)) {
    _state = IsAlive;
    if (_idEp.updateInstrId(hwc) || hwc.isSimMode())
      return;
  }
  _state = ConfigError; // No Mezzanine Module / ID, is an error for a valid VI1x (Instrument bringup does not require the module).
}

//--------------------------------------------------------------------------
