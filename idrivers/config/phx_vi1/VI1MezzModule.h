#pragma once
/*************************************************************************\    
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  VI1x_Instrument Mezzanine_Module
 *    The config object for the MezzanineModule on the VI1x.
 *     This SW-module contains the ID access.
 *     The  HW-module contains the Force side relays (controlled via SMUX Fpga on the base board).
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

#define VI1MezzanineModuleName "VI1Mezz"

namespace LTXC
{
  namespace Phoenix {

    class VI1MezzanineModule : public Core::InstrumentModule {
    public:
      VI1MezzanineModule(Core::InstrumentInfo&, Core::I2C_Bus&);
      ~VI1MezzanineModule();

      const Core::InstrumentId &getId() const { return _modId; }
      Core::IdEeprom *findIdEeprom() { return &_idEp; }
      bool validId(Core::HWContext&) { return true; }

      Core::Eeprom *findEeprom(const std::string&, std::string*);
      void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
    private:
      enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
               IdStart=ScratchSize, SpareStart=IdStart+IdSize };

      Core::I2C_EepromT1 _eep;
      Core::IdEeprom     _idEp;
      Core::InstrumentId _modId;

      // Disallow copies of any kind.
      VI1MezzanineModule(VI1MezzanineModule const &) = delete;
      VI1MezzanineModule &operator=(VI1MezzanineModule const &) = delete;
    };
  }
}

